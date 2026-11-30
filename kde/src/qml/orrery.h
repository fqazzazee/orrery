// SPDX-License-Identifier: GPL-2.0-or-later
// What every KDE part of Orrery shares, one per process: the settings, as one
// JSON object in ~/.config/orrery/settings.json (as Windows keeps them in
// %APPDATA%\Orrery\settings.json and Android in its SharedPreferences), the
// page's address, and the few things the page may ask the desktop to do.
//
// The wallpaper and the panel widget live in plasmashell, the app and the
// screensaver in their own processes, so the file is watched and each
// change, from here or from elsewhere, comes out of settingChanged.

#pragma once

#include <QFileSystemWatcher>
#include <QJsonObject>
#include <QObject>
#include <QQmlEngine>
#include <QUrl>

class Orrery : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(QUrl pageUrl READ pageUrl CONSTANT)

public:
    // The one instance in this process, whichever QML engine asks.
    static Orrery *create(QQmlEngine *, QJSEngine *);
    static Orrery *instance();

    QString version() const;
    // file:///…/orrery/app/web/index.html. ORRERY_APP_DIR overrides where
    // app/ is, to run from a checkout.
    QUrl pageUrl() const;

    // Every setting, as JSON text.
    Q_INVOKABLE QString settingsJson() const;
    // One setting's value as JSON text, "null" if unset.
    Q_INVOKABLE QString setting(const QString &key) const;
    // json: the value as JSON text, "null" removes the key. origin: who
    // saved it, handed back in settingChanged so a page can skip its own.
    Q_INVOKABLE void save(const QString &key, const QString &json, const QString &origin = QString());

    // The script that gives the page window.OrreryHost (shim.js).
    Q_INVOKABLE QString shimSource() const;

    // Opens an http or https link in the browser. False for anything else.
    Q_INVOKABLE bool openUrl(const QString &url);

    // Starts the orrery app with these arguments ("--screensaver", …),
    // detached. False if it is not installed.
    Q_INVOKABLE bool startApp(const QStringList &arguments = {});

Q_SIGNALS:
    // key: the setting; json: its value as JSON text, "null" when removed.
    // origin: what save() was given, empty for a change from another process.
    void settingChanged(const QString &key, const QString &json, const QString &origin);

private:
    explicit Orrery(QObject *parent = nullptr);
    QString filePath() const;
    QJsonObject read() const;
    void write();
    void reload();
    void watch();

    QJsonObject m_values;
    QByteArray m_lastWritten;
    QFileSystemWatcher m_watcher;
};
