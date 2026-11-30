// SPDX-License-Identifier: GPL-2.0-or-later
// The wallpaper's page in Desktop and Wallpaper. Orrery's settings live in
// the app, shared with the screensaver, so this opens them there: this
// dialog may run in System Settings, which has no web view to show them in.

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.orrery

ColumnLayout {
    id: root
    spacing: Kirigami.Units.largeSpacing

    QQC2.Label {
        Layout.fillWidth: true
        wrapMode: Text.Wrap
        text: i18nd("plasma_wallpaper_org.kde.orrery",
                    "Click a planet or a spacecraft on the desktop for a card. To fly around the solar system, open Orrery from its panel widget or the app menu.")
    }

    QQC2.Button {
        icon.name: "configure"
        text: i18nd("plasma_wallpaper_org.kde.orrery", "Wallpaper Settings…")
        onClicked: {
            if (!Orrery.startApp(["--settings", "wallpaper"]))
                missing.visible = true;
        }
    }

    Kirigami.InlineMessage {
        id: missing
        Layout.fillWidth: true
        type: Kirigami.MessageType.Warning
        text: i18nd("plasma_wallpaper_org.kde.orrery", "The Orrery app is not installed, so its settings cannot open.")
    }

    Item {
        Layout.fillHeight: true
    }
}
