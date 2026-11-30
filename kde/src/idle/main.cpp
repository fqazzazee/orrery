// SPDX-License-Identifier: GPL-2.0-or-later
// orrery-idle: starts Orrery's screensaver when the session sits idle.
//
// Plasma 6 has no screensaver of its own, only the lock screen, so this
// small helper (no web view, no QML) waits for the idle time the settings
// page sets ("dream/start-minutes") and starts `orrery --screensaver`. It
// holds off, as the GNOME extension does (lib/screensaver.js), while
//   - the screensaver is off ("dream/start"),
//   - something asks to keep the screen on (a video, a presentation),
//   - the screen is locked,
//   - the computer runs on battery, unless "dream/on-battery" says so.
// When held off by one of those, it looks again every few seconds for as
// long as the session stays idle.
//
// It starts with the session (org.kde.orrery.idle.desktop) and does nothing
// while the screensaver is off.

#include "../app/screenlock.h"
#include "../qml/orrery.h"

#include <KIdleTime>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDBusVariant>
#include <QFileInfo>
#include <QLoggingCategory>
#include <QProcess>
#include <QStandardPaths>
#include <QTimer>

Q_LOGGING_CATEGORY(IDLE, "org.kde.orrery.idle")

namespace
{
constexpr int RetryMs = 5000;

bool settingTrue(const QString &key)
{
    return Orrery::instance()->setting(key) == QLatin1String("true");
}

int startMinutes()
{
    bool ok = false;
    const int minutes = Orrery::instance()->setting(QStringLiteral("dream/start-minutes")).toInt(&ok);
    return ok ? qBound(1, minutes, 120) : 10;
}

// Something holds the screen on: PowerDevil counts the inhibitions of
// org.freedesktop.ScreenSaver and org.freedesktop.PowerManagement alike.
bool inhibited()
{
    const QString service = QStringLiteral("org.freedesktop.PowerManagement");
    const QDBusMessage call = QDBusMessage::createMethodCall(service, QStringLiteral("/org/freedesktop/PowerManagement/Inhibit"),
                                                             QStringLiteral("org.freedesktop.PowerManagement.Inhibit"), QStringLiteral("HasInhibit"));
    const QDBusReply<bool> reply = QDBusConnection::sessionBus().call(call, QDBus::Block, 2000);
    return reply.isValid() && reply.value();
}

bool onBattery()
{
    const QString service = QStringLiteral("org.freedesktop.UPower");
    QDBusMessage call = QDBusMessage::createMethodCall(service, QStringLiteral("/org/freedesktop/UPower"),
                                                       QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("Get"));
    call << service << QStringLiteral("OnBattery");
    const QDBusReply<QDBusVariant> reply = QDBusConnection::systemBus().call(call, QDBus::Block, 2000);
    return reply.isValid() && reply.value().variant().toBool();
}

bool screensaverRunning()
{
    return QDBusConnection::sessionBus().interface()->isServiceRegistered(QStringLiteral("org.kde.orrery-screensaver"));
}

QString appProgram()
{
    // Beside this one first: a checkout's build, or a relocated prefix.
    const QString beside = QCoreApplication::applicationDirPath() + QStringLiteral("/orrery");
    if (QFileInfo(beside).isExecutable())
        return beside;
    return QStandardPaths::findExecutable(QStringLiteral("orrery"));
}
}

class IdleWatch : public QObject
{
public:
    IdleWatch()
    {
        connect(KIdleTime::instance(), &KIdleTime::timeoutReached, this, [this](int id) {
            if (id == m_timeout)
                onIdle();
        });
        connect(KIdleTime::instance(), &KIdleTime::resumingFromIdle, this, [this] {
            m_idle = false;
            m_retry.stop();
        });
        connect(Orrery::instance(), &Orrery::settingChanged, this, [this](const QString &key) {
            if (key.startsWith(QLatin1String("dream/start")))
                arm();
        });
        m_retry.setInterval(RetryMs);
        connect(&m_retry, &QTimer::timeout, this, &IdleWatch::tryStart);
        arm();
    }

private:
    // A timeout for the minutes set, or none while the screensaver is off.
    void arm()
    {
        if (m_timeout >= 0)
            KIdleTime::instance()->removeIdleTimeout(m_timeout);
        m_timeout = -1;
        m_retry.stop();
        if (!settingTrue(QStringLiteral("dream/start"))) {
            qCInfo(IDLE) << "the screensaver is off";
            return;
        }
        const int minutes = startMinutes();
        m_timeout = KIdleTime::instance()->addIdleTimeout(minutes * 60 * 1000);
        qCInfo(IDLE) << "starts after" << minutes << "minutes idle";
    }

    void onIdle()
    {
        m_idle = true;
        KIdleTime::instance()->catchNextResumeEvent();
        tryStart();
    }

    void tryStart()
    {
        if (!m_idle)
            return;
        QString held;
        if (!settingTrue(QStringLiteral("dream/start")))
            return;
        if (ScreenLock::askLocked())
            held = QStringLiteral("the screen is locked");
        else if (inhibited())
            held = QStringLiteral("something keeps the screen on");
        else if (!settingTrue(QStringLiteral("dream/on-battery")) && onBattery())
            held = QStringLiteral("on battery");
        else if (screensaverRunning())
            return;
        if (!held.isEmpty()) {
            if (!m_retry.isActive())
                qCInfo(IDLE) << "holding off:" << held;
            m_retry.start();
            return;
        }
        m_retry.stop();
        const QString program = appProgram();
        if (program.isEmpty()) {
            qCWarning(IDLE) << "the orrery app is not installed";
            return;
        }
        qCInfo(IDLE) << "starting the screensaver";
        QProcess::startDetached(program, {QStringLiteral("--screensaver")});
    }

    int m_timeout = -1;
    bool m_idle = false;
    QTimer m_retry;
};

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("orrery-idle"));
    app.setOrganizationDomain(QStringLiteral("kde.org"));

    // One per session.
    if (!QDBusConnection::sessionBus().registerService(QStringLiteral("org.kde.orrery-idle"))) {
        qCInfo(IDLE) << "already running";
        return 0;
    }

    IdleWatch watch;
    return app.exec();
}
