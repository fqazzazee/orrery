// SPDX-License-Identifier: GPL-2.0-or-later

#include "orrery.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLoggingCategory>
#include <QProcess>
#include <QSaveFile>
#include <QStandardPaths>

Q_LOGGING_CATEGORY(ORRERY, "org.kde.orrery")

namespace
{
// A value as JSON text: wrapping it in an array lets QJsonDocument write
// numbers, strings and booleans as well as objects.
QString toJsonText(const QJsonValue &value)
{
    if (value.isUndefined() || value.isNull())
        return QStringLiteral("null");
    const QByteArray array = QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact);
    return QString::fromUtf8(array.mid(1, array.size() - 2));
}

// JSON text from the page back into a value; undefined if it is not JSON.
QJsonValue fromJsonText(const QString &json)
{
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson("[" + json.toUtf8() + "]", &error);
    if (error.error != QJsonParseError::NoError || !doc.isArray() || doc.array().size() != 1)
        return QJsonValue(QJsonValue::Undefined);
    return doc.array().first();
}
}

Orrery *Orrery::instance()
{
    static Orrery *shared = new Orrery;
    return shared;
}

Orrery *Orrery::create(QQmlEngine *, QJSEngine *)
{
    Orrery *shared = instance();
    // Every engine in the process gets this one; none of them owns it.
    QJSEngine::setObjectOwnership(shared, QJSEngine::CppOwnership);
    return shared;
}

Orrery::Orrery(QObject *parent)
    : QObject(parent)
{
    QDir().mkpath(QFileInfo(filePath()).absolutePath());
    m_values = read();
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, &Orrery::reload);
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, &Orrery::reload);
    watch();
}

QString Orrery::version() const
{
    return QStringLiteral(ORRERY_VERSION);
}

QUrl Orrery::pageUrl() const
{
    QString dir = qEnvironmentVariable("ORRERY_APP_DIR");
    if (dir.isEmpty())
        dir = QStringLiteral(ORRERY_APP_DIR);
    // Installed somewhere else than it was built for (a relocated prefix):
    // look where the data directories say.
    if (!QFileInfo::exists(dir + QStringLiteral("/web/index.html"))) {
        const QString found = QStandardPaths::locate(QStandardPaths::GenericDataLocation,
                                                     QStringLiteral("orrery/app"), QStandardPaths::LocateDirectory);
        if (!found.isEmpty())
            dir = found;
    }
    return QUrl::fromLocalFile(dir + QStringLiteral("/web/index.html"));
}

QString Orrery::filePath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/orrery/settings.json");
}

QJsonObject Orrery::read() const
{
    QFile file(filePath());
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError) {
        qCWarning(ORRERY) << "settings unreadable, starting afresh:" << error.errorString();
        return {};
    }
    return doc.object();
}

QString Orrery::settingsJson() const
{
    return QString::fromUtf8(QJsonDocument(m_values).toJson(QJsonDocument::Compact));
}

QString Orrery::setting(const QString &key) const
{
    return toJsonText(m_values.value(key));
}

void Orrery::save(const QString &key, const QString &json, const QString &origin)
{
    const QJsonValue value = fromJsonText(json);
    if (value.isUndefined())
        return;
    if (m_values.value(key) == value)
        return;
    if (value.isNull())
        m_values.remove(key);
    else
        m_values.insert(key, value);
    write();
    Q_EMIT settingChanged(key, toJsonText(value), origin.isEmpty() ? QStringLiteral("local") : origin);
}

void Orrery::write()
{
    const QByteArray text = QJsonDocument(m_values).toJson(QJsonDocument::Indented);
    QSaveFile file(filePath());
    if (!file.open(QIODevice::WriteOnly)) {
        qCWarning(ORRERY) << "settings not saved:" << file.errorString();
        return;
    }
    file.write(text);
    if (!file.commit()) {
        qCWarning(ORRERY) << "settings not saved:" << file.errorString();
        return;
    }
    m_lastWritten = text;
    // A save replaces the file, which a watcher on the old one loses.
    watch();
}

void Orrery::watch()
{
    const QString dir = QFileInfo(filePath()).absolutePath();
    if (!m_watcher.directories().contains(dir))
        m_watcher.addPath(dir);
    if (QFileInfo::exists(filePath()) && !m_watcher.files().contains(filePath()))
        m_watcher.addPath(filePath());
}

// Another process saved: tell the pages about each key that changed.
void Orrery::reload()
{
    watch();
    QFile file(filePath());
    QByteArray text;
    if (file.open(QIODevice::ReadOnly))
        text = file.readAll();
    else if (QFileInfo::exists(filePath()))
        return;     // mid-replace: the next event brings it
    if (text == m_lastWritten)
        return;
    QJsonObject fresh;
    if (!text.isEmpty()) {
        QJsonParseError error;
        const QJsonDocument doc = QJsonDocument::fromJson(text, &error);
        if (error.error != QJsonParseError::NoError)
            return;     // half written: the next event brings the rest
        fresh = doc.object();
    }
    m_lastWritten = text;
    const QJsonObject old = m_values;
    m_values = fresh;
    for (auto it = fresh.constBegin(); it != fresh.constEnd(); ++it) {
        if (old.value(it.key()) != it.value())
            Q_EMIT settingChanged(it.key(), toJsonText(it.value()), QString());
    }
    for (auto it = old.constBegin(); it != old.constEnd(); ++it) {
        if (!fresh.contains(it.key()))
            Q_EMIT settingChanged(it.key(), QStringLiteral("null"), QString());
    }
}

QString Orrery::shimSource() const
{
    QFile file(QStringLiteral(":/org/kde/orrery/shim.js"));
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return QString::fromUtf8(file.readAll());
}

bool Orrery::openUrl(const QString &url)
{
    const QUrl u(url);
    if (!u.isValid() || (u.scheme() != QLatin1String("https") && u.scheme() != QLatin1String("http")))
        return false;
    return QDesktopServices::openUrl(u);
}

bool Orrery::startApp(const QStringList &arguments)
{
    // The prefix this was built for first (a ~/.local install is often not
    // on the session's PATH), then the PATH.
    const QString prefixBin = QStringLiteral(ORRERY_APP_DIR) + QStringLiteral("/../../../bin");
    QString program = QStandardPaths::findExecutable(QStringLiteral("orrery"), {QDir::cleanPath(prefixBin)});
    if (program.isEmpty())
        program = QStandardPaths::findExecutable(QStringLiteral("orrery"));
    if (program.isEmpty()) {
        qCWarning(ORRERY) << "the orrery app is not installed";
        return false;
    }
    return QProcess::startDetached(program, arguments);
}
