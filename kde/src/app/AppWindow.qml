// SPDX-License-Identifier: GPL-2.0-or-later
// The app: the whole orrery in a window, with its controls and settings,
// as Orrery.exe is on Windows. F11 or the page's own button for full screen.

import QtQuick
import QtQuick.Window
import org.kde.orrery
import org.kde.orrery.app

Window {
    id: window

    // A settings page to open on: "" for the menu, a page's id, or
    // undefined for none.
    property var settingsPage

    width: Math.min(1440, Screen.desktopAvailableWidth * 0.8)
    height: Math.min(900, Screen.desktopAvailableHeight * 0.8)
    minimumWidth: 480
    minimumHeight: 360
    visible: true
    color: "black"
    title: "Orrery"

    property bool fullscreen: false
    property int restoreVisibility: Window.Windowed

    function setFullscreen(on) {
        if (on === fullscreen)
            return;
        fullscreen = on;
        if (on) {
            restoreVisibility = visibility === Window.Maximized ? Window.Maximized : Window.Windowed;
            visibility = Window.FullScreen;
        } else {
            visibility = restoreVisibility;
        }
    }

    // What the settings page shows as in use.
    function refreshStatus() {
        page.status = {
            wallpaper: Desktop.wallpaperInUse(),
            lock: Desktop.lockScreenInUse(),
            dream: Orrery.setting("dream/start") === "true",
        };
    }

    // Another `orrery` was started: come forward, on the settings it asked for.
    function activate(settings) {
        if (settings !== undefined && settings !== null)
            page.send("settings", JSON.stringify(String(settings)));
        raise();
        requestActivate();
    }

    OrreryView {
        id: page
        anchors.fill: parent
        focus: true
        surface: "app"
        query: window.settingsPage !== undefined && window.settingsPage !== null
            ? "settings=" + encodeURIComponent(window.settingsPage) : ""
        actions: ({
            exit: true,
            immersive: true,
            keepScreenOn: true,
            useWallpaper: true,
            wallpaperSettings: true,
            useLockScreen: true,
            lockSettings: true,
            previewScreensaver: true,
        })

        onHostCall: (action, arg) => {
            switch (action) {
            case "exit":
                // Escape with nothing open: leave full screen. The window stays.
                window.setFullscreen(false);
                break;
            case "immersive":
                window.setFullscreen(arg === "true");
                break;
            case "keepScreenOn":
                Desktop.keepScreenOn(arg === "true");
                break;
            case "useWallpaper":
                Desktop.useWallpaper();
                break;
            case "wallpaperSettings":
                Desktop.openSystemSettings("kcm_wallpaper");
                break;
            case "useLockScreen":
                Desktop.useLockScreen();
                break;
            case "lockSettings":
                Desktop.openSystemSettings("kcm_screenlocker");
                break;
            case "previewScreensaver":
                Desktop.startScreensaver();
                break;
            }
            statusTimer.restart();
        }
    }

    // Plasma takes a moment to switch: look again shortly after each change.
    Timer {
        id: statusTimer
        interval: 700
        onTriggered: window.refreshStatus()
    }

    Shortcut {
        sequence: "F11"
        context: Qt.WindowShortcut
        onActivated: window.setFullscreen(!window.fullscreen)
    }

    onActiveChanged: {
        page.send("visible", "true");
        if (active)
            refreshStatus();
    }
    onVisibilityChanged: {
        if (visibility !== Window.FullScreen)
            fullscreen = false;
        page.send("visible", visibility === Window.Minimized || visibility === Window.Hidden ? "false" : "true");
    }

    Component.onCompleted: refreshStatus()
    onClosing: Desktop.keepScreenOn(false)
}
