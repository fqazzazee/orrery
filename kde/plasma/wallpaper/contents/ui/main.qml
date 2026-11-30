// SPDX-License-Identifier: GPL-2.0-or-later
// Orrery as the Plasma wallpaper.
//
// The lock screen draws with the wallpaper plugin set for it too, in
// kscreenlocker_greet. That process never sets up Qt WebEngine, so the page
// cannot run there: importing org.kde.orrery alone makes the greeter crash
// on every lock. So this file imports nothing of Orrery's, shows black on
// the lock screen, and loads the desktop part (Desktop.qml) only in
// plasmashell.

import QtQuick
import org.kde.plasma.plasmoid

WallpaperItem {
    id: root

    readonly property bool onLockScreen: Qt.application.name === "kscreenlocker_greet"

    Rectangle {
        anchors.fill: parent
        color: "black"
    }

    Loader {
        anchors.fill: parent
        active: !root.onLockScreen
        source: "Desktop.qml"
        onLoaded: item.wallpaper = root
    }
}
