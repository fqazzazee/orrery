// SPDX-License-Identifier: GPL-2.0-or-later

#include "desktop.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QProcess>
#include <QStandardPaths>

namespace
{
const QString WallpaperPlugin = QStringLiteral("org.kde.orrery");
}

Desktop::Desktop(QObject *parent)
    : QObject(parent)
{
}

Desktop::~Desktop()
{
    keepScreenOn(false);
}

// plasmashell's scripting interface, the same one the Desktop Scripting
// console uses. Its answer is what the script print()s.
QString Desktop::evaluatePlasmaScript(const QString &script) const
{
    QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"), QStringLiteral("/PlasmaShell"),
                                                       QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    call << script;
    const QDBusReply<QString> reply = QDBusConnection::sessionBus().call(call, QDBus::Block, 5000);
    return reply.isValid() ? reply.value().trimmed() : QString();
}

bool Desktop::wallpaperInUse() const
{
    const QString answer = evaluatePlasmaScript(
        QStringLiteral("const ds = desktops(); print(ds.length > 0 && ds.every(d => d.wallpaperPlugin === '%1'))").arg(WallpaperPlugin));
    return answer == QLatin1String("true");
}

bool Desktop::useWallpaper()
{
    evaluatePlasmaScript(QStringLiteral("desktops().forEach(d => { d.wallpaperPlugin = '%1'; })").arg(WallpaperPlugin));
    return wallpaperInUse();
}

bool Desktop::lockScreenInUse() const
{
    const auto config = KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"));
    config->reparseConfiguration();
    return config->group(QStringLiteral("Greeter")).readEntry("WallpaperPlugin", QString()) == WallpaperPlugin;
}

// kscreenlocker_greet reads this each time the screen locks.
bool Desktop::useLockScreen()
{
    const auto config = KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"));
    KConfigGroup greeter = config->group(QStringLiteral("Greeter"));
    greeter.writeEntry("WallpaperPlugin", WallpaperPlugin, KConfig::Notify);
    return config->sync();
}

bool Desktop::openSystemSettings(const QString &module)
{
    static const QStringList allowed = {QStringLiteral("kcm_wallpaper"), QStringLiteral("kcm_screenlocker")};
    if (!allowed.contains(module))
        return false;
    const QString program = QStandardPaths::findExecutable(QStringLiteral("systemsettings"));
    return !program.isEmpty() && QProcess::startDetached(program, {module});
}

bool Desktop::startScreensaver()
{
    return QProcess::startDetached(QCoreApplication::applicationFilePath(), {QStringLiteral("--screensaver")});
}

void Desktop::keepScreenOn(bool on)
{
    auto bus = QDBusConnection::sessionBus();
    const QString service = QStringLiteral("org.freedesktop.ScreenSaver");
    const QString path = QStringLiteral("/org/freedesktop/ScreenSaver");
    if (on && !m_inhibitCookie) {
        QDBusMessage call = QDBusMessage::createMethodCall(service, path, service, QStringLiteral("Inhibit"));
        call << QStringLiteral("orrery") << QStringLiteral("Showing the solar system");
        const QDBusReply<uint> reply = bus.call(call, QDBus::Block, 2000);
        if (reply.isValid())
            m_inhibitCookie = reply.value();
    } else if (!on && m_inhibitCookie) {
        QDBusMessage call = QDBusMessage::createMethodCall(service, path, service, QStringLiteral("UnInhibit"));
        call << m_inhibitCookie;
        bus.call(call, QDBus::NoBlock);
        m_inhibitCookie = 0;
    }
}

void Desktop::quit()
{
    QCoreApplication::quit();
}
