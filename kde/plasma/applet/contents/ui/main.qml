// SPDX-License-Identifier: GPL-2.0-or-later
// Orrery's icon in the panel or the system tray, as the GNOME extension has
// its panel button and Windows its tray icon. The popup opens the app and
// the screensaver, and changes what the live wallpaper shows: its clock,
// its tour and its cards. Those are the wallpaper's own settings
// ("wallpaper/…"), in the file every KDE part of Orrery shares, so the
// wallpaper follows at once.

import QtQuick
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.extras as PlasmaExtras
import org.kde.plasma.plasmoid
import org.kde.orrery

PlasmoidItem {
    id: root

    // A setting's value, or the page's default for it (web/js/store.js).
    function value(key, fallback) {
        const json = Orrery.setting(key);
        if (json === "null")
            return fallback;
        try {
            return JSON.parse(json);
        } catch (e) {
            return fallback;
        }
    }
    function set(key, v) {
        Orrery.save(key, JSON.stringify(v));
    }

    // Re-read whenever any setting changes, here or in the app.
    property int revision: 0
    Connections {
        target: Orrery
        function onSettingChanged() {
            root.revision++;
        }
    }

    readonly property string mode: (revision, value("wallpaper/mode", "replay"))
    readonly property real daysPerSecond: (revision, value("wallpaper/days-per-second", 8))
    readonly property string tour: (revision, value("wallpaper/tour", "off"))
    readonly property bool cards: (revision, value("wallpaper/show-facts", false))
    readonly property bool screensaverOn: (revision, value("dream/start", false))

    switchWidth: Kirigami.Units.gridUnit * 14
    switchHeight: Kirigami.Units.gridUnit * 12
    toolTipMainText: "Orrery"
    toolTipSubText: mode === "live"
        ? i18n("The solar system as it is now")
        : i18n("Replaying the space age, %1 days a second", daysPerSecond)
    Plasmoid.icon: "orrery"
    Plasmoid.status: PlasmaCore.Types.ActiveStatus

    Plasmoid.contextualActions: [
        PlasmaCore.Action {
            text: i18n("Open Orrery")
            icon.name: "orrery"
            onTriggered: Orrery.startApp()
        },
        PlasmaCore.Action {
            text: i18n("Start the Screensaver")
            icon.name: "preferences-desktop-screensaver"
            onTriggered: Orrery.startApp(["--screensaver"])
        },
        PlasmaCore.Action {
            text: i18n("Orrery Settings…")
            icon.name: "configure"
            onTriggered: Orrery.startApp(["--settings"])
        }
    ]

    fullRepresentation: PlasmaExtras.Representation {
        id: popup
        Layout.minimumWidth: Kirigami.Units.gridUnit * 18
        Layout.preferredWidth: Kirigami.Units.gridUnit * 20
        Layout.minimumHeight: (header ? header.implicitHeight : 0) + content.implicitHeight + Kirigami.Units.largeSpacing * 3
        Layout.preferredHeight: Layout.minimumHeight
        collapseMarginsHint: true

        header: PlasmaExtras.PlasmoidHeading {
            RowLayout {
                anchors.fill: parent
                Kirigami.Heading {
                    Layout.fillWidth: true
                    level: 1
                    text: "Orrery"
                }
                PlasmaComponents.ToolButton {
                    icon.name: "configure"
                    display: PlasmaComponents.AbstractButton.IconOnly
                    text: i18n("Orrery Settings…")
                    onClicked: {
                        Orrery.startApp(["--settings"]);
                        root.expanded = false;
                    }
                    PlasmaComponents.ToolTip.text: text
                    PlasmaComponents.ToolTip.visible: hovered
                }
            }
        }

        ColumnLayout {
            id: content
            anchors.fill: parent
            anchors.margins: Kirigami.Units.largeSpacing
            spacing: Kirigami.Units.smallSpacing

            RowLayout {
                Layout.fillWidth: true
                PlasmaComponents.Button {
                    Layout.fillWidth: true
                    icon.name: "orrery"
                    text: i18n("Explore")
                    onClicked: {
                        Orrery.startApp();
                        root.expanded = false;
                    }
                }
                PlasmaComponents.Button {
                    Layout.fillWidth: true
                    icon.name: "preferences-desktop-screensaver"
                    text: i18n("Screensaver")
                    onClicked: {
                        root.expanded = false;
                        Orrery.startApp(["--screensaver"]);
                    }
                }
            }

            Kirigami.Heading {
                Layout.topMargin: Kirigami.Units.largeSpacing
                level: 4
                text: i18n("On the desktop")
            }

            PlasmaComponents.TabBar {
                Layout.fillWidth: true
                currentIndex: root.mode === "live" ? 1 : 0
                PlasmaComponents.TabButton {
                    text: i18n("Replay history")
                    onClicked: root.set("wallpaper/mode", "replay")
                }
                PlasmaComponents.TabButton {
                    text: i18n("Live")
                    onClicked: root.set("wallpaper/mode", "live")
                }
            }

            RowLayout {
                Layout.fillWidth: true
                enabled: root.mode === "replay"
                PlasmaComponents.Label {
                    text: i18n("Speed")
                }
                PlasmaComponents.Slider {
                    id: speed
                    Layout.fillWidth: true
                    // Days a second, on a log scale: 0.5 to 400.
                    from: Math.log(0.5)
                    to: Math.log(400)
                    value: Math.log(root.daysPerSecond)
                    onMoved: speedLabel.text = root.speedText(Math.exp(value))
                    onPressedChanged: {
                        if (!pressed)
                            root.set("wallpaper/days-per-second", root.roundSpeed(Math.exp(value)));
                    }
                }
                PlasmaComponents.Label {
                    id: speedLabel
                    Layout.minimumWidth: Kirigami.Units.gridUnit * 4
                    horizontalAlignment: Text.AlignRight
                    text: root.speedText(root.daysPerSecond)
                }
            }

            RowLayout {
                Layout.fillWidth: true
                PlasmaComponents.Label {
                    text: i18n("Tour")
                }
                PlasmaComponents.ComboBox {
                    Layout.fillWidth: true
                    // Its implicit width depends on the popup's: a set width
                    // keeps the layout from asking for it.
                    Layout.preferredWidth: Kirigami.Units.gridUnit * 10
                    textRole: "text"
                    valueRole: "value"
                    // "One story" picks its mission in the app's settings.
                    model: [
                        {value: "off", text: i18n("Off")},
                        {value: "planets", text: i18n("Planet flybys")},
                        {value: "stories", text: i18n("Every story")},
                        {value: "mission", text: i18n("One story")},
                    ]
                    // count: look again once the model is there.
                    currentIndex: (count, Math.max(0, indexOfValue(root.tour)))
                    onActivated: root.set("wallpaper/tour", currentValue)
                }
            }

            PlasmaComponents.Switch {
                Layout.fillWidth: true
                text: i18n("Cards when I click the desktop")
                checked: root.cards
                onToggled: root.set("wallpaper/show-facts", checked)
            }

            Kirigami.Heading {
                Layout.topMargin: Kirigami.Units.largeSpacing
                level: 4
                text: i18n("Screensaver")
            }

            PlasmaComponents.Switch {
                Layout.fillWidth: true
                text: i18n("Start after %1 minutes idle", (root.revision, root.value("dream/start-minutes", 10)))
                checked: root.screensaverOn
                onToggled: root.set("dream/start", checked)
            }
        }
    }

    function roundSpeed(v) {
        return v < 2 ? Math.round(v * 2) / 2 : v < 20 ? Math.round(v) : Math.round(v / 5) * 5;
    }
    function speedText(v) {
        return i18n("%1 d/s", roundSpeed(v));
    }
}
