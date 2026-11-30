// SPDX-License-Identifier: GPL-2.0-or-later
// Orrery as the Plasma wallpaper, and on the lock screen, which draws with
// the desktop's wallpaper plugin.
//
// The desktop's icon view (Folder View) sits above the wallpaper and takes
// every click, so a ClickWatcher watches the desktop window's clicks
// without taking part in them: icons, rubber band selection and the desktop
// menu work as before. A click on empty desktop is handed to the page as a
// tap, which brings up a card for whatever is there, as on Windows
// (Wallpaper.cs) and Android.

import QtQuick
import QtQuick.Window
import org.kde.plasma.plasmoid
import org.kde.orrery

WallpaperItem {
    id: root

    // kscreenlocker_greet draws the lock screen with this same plugin.
    readonly property bool onLockScreen: Qt.application.name === "kscreenlocker_greet"

    OrreryView {
        id: page
        anchors.fill: parent
        surface: root.onLockScreen ? "lock" : "wallpaper"
        status: ({wallpaper: !root.onLockScreen, lock: root.onLockScreen})
        actions: ({})
    }

    // True if (x, y), in the window, is on something of the desktop's own:
    // an icon, a label, a widget on the desktop. Empty desktop is the
    // containment's background and its view's empty space.
    function onDesktopItem(x, y) {
        const containment = root.parent;
        if (!containment)
            return false;
        let item = containment;
        for (;;) {
            const p = item.mapFromItem(null, x, y);
            let child = null;
            // childAt ignores invisible children but not this wallpaper:
            // look past it, it is what is under every other item.
            for (let i = item.children.length - 1; i >= 0; i--) {
                const c = item.children[i];
                if (c === root || !c.visible || !c.enabled)
                    continue;
                const q = c.mapFromItem(null, x, y);
                if (q.x >= 0 && q.y >= 0 && q.x < c.width && q.y < c.height) {
                    child = c;
                    break;
                }
            }
            if (!child)
                break;
            // An icon delegate in Folder View has these.
            if (child.hasOwnProperty("isDir") || child.hasOwnProperty("selected") && child.hasOwnProperty("index"))
                return true;
            // A widget sitting on the desktop.
            if (child.hasOwnProperty("applet") && child.applet)
                return true;
            item = child;
        }
        return false;
    }

    ClickWatcher {
        window: root.Window.window
        enabled: !root.onLockScreen
        onClicked: (x, y) => {
            if (root.onDesktopItem(x, y))
                return;
            const w = root.mapFromItem(null, x, y);
            if (w.x < 0 || w.y < 0 || w.x > root.width || w.y > root.height)
                return;
            page.send("tap", JSON.stringify({x: w.x, y: w.y}));
        }
    }

    Component.onCompleted: {
        // A click shows a card only with fact cards on, and the page keeps
        // them off the wallpaper by default, as Android does. Here clicking
        // the desktop is the point, so they start on; the user can still
        // turn them off.
        if (!onLockScreen && Orrery.setting("wallpaper/show-facts") === "null")
            Orrery.save("wallpaper/show-facts", "true");
    }
}
