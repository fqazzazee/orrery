// SPDX-License-Identifier: GPL-2.0-or-later
// What the app does to the Plasma desktop for the settings page's "Set up"
// rows (web/js/settings.js, _kdeSetUp): make Orrery the wallpaper, open
// Plasma's own settings, and keep the screen on.

#pragma once

#include <QObject>
#include <QQmlEngine>

class Desktop : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit Desktop(QObject *parent = nullptr);
    ~Desktop() override;

    // Orrery is the wallpaper of every desktop that plasmashell has.
    Q_INVOKABLE bool wallpaperInUse() const;
    Q_INVOKABLE bool useWallpaper();
    // A System Settings page: only "kcm_wallpaper" for now.
    Q_INVOKABLE bool openSystemSettings(const QString &module);
    // Starts the screensaver now, as orrery-idle would.
    Q_INVOKABLE bool startScreensaver();
    // Asks the session to keep the screen on, or lets it go.
    Q_INVOKABLE void keepScreenOn(bool on);
    // Quits this process.
    Q_INVOKABLE void quit();

private:
    QString evaluatePlasmaScript(const QString &script) const;
    uint m_inhibitCookie = 0;
};
