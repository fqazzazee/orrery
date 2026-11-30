// SPDX-License-Identifier: GPL-2.0-or-later
// The screensaver: the "dream" page full screen on every screen, until any
// key, click, wheel or mouse movement, which it swallows so it cannot land
// in the app underneath. It also ends when the screen locks: Plasma's own
// lock still comes on its own timer, as GNOME's does over the extension's.

import QtQuick
import QtQuick.Window
import org.kde.orrery
import org.kde.orrery.app

QtObject {
    id: saver

    // A twitch of the mouse as the screens fade in is not someone back.
    readonly property int graceMs: 1200
    readonly property real moveSlop: 12
    property bool ending: false

    function end(why) {
        if (ending)
            return;
        ending = true;
        console.info("Orrery screensaver: ending,", why);
        Desktop.quit();
    }

    property Timer grace: Timer {
        interval: saver.graceMs
        running: true
    }

    property Connections locked: Connections {
        target: ScreenLock
        function onLockedChanged() {
            if (ScreenLock.locked)
                saver.end("the screen locked");
        }
    }

    property Instantiator screens: Instantiator {
        model: Qt.application.screens

        delegate: Window {
            id: w
            required property var modelData

            screen: modelData
            x: modelData.virtualX
            y: modelData.virtualY
            width: modelData.width
            height: modelData.height
            color: "black"
            flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
            visibility: Window.FullScreen
            title: "Orrery screensaver"

            OrreryView {
                id: page
                anchors.fill: parent
                surface: "dream"
                actions: ({exit: true, immersive: true, keepScreenOn: true})
                onHostCall: action => {
                    if (action === "exit")
                        saver.end("the page");
                }
                opacity: 0
                Behavior on opacity {
                    NumberAnimation {
                        duration: 1500
                        easing.type: Easing.InOutQuad
                    }
                }
                onPageReady: opacity = 1
                // Shown anyway if the page never says.
                Timer {
                    interval: 4000
                    running: true
                    onTriggered: page.opacity = 1
                }
            }

            // Above the page: it takes every input, so none reaches the page
            // or anything under it, and ends the screensaver.
            MouseArea {
                id: catcher
                anchors.fill: parent
                hoverEnabled: true
                acceptedButtons: Qt.AllButtons
                cursorShape: Qt.BlankCursor
                property point first: Qt.point(-1, -1)

                onPressed: saver.end("a click")
                onWheel: saver.end("the wheel")
                onPositionChanged: mouse => {
                    if (saver.grace.running || first.x < 0) {
                        first = Qt.point(mouse.x, mouse.y);
                        return;
                    }
                    if (Math.abs(mouse.x - first.x) + Math.abs(mouse.y - first.y) > saver.moveSlop)
                        saver.end("the mouse");
                }
            }

            Item {
                anchors.fill: parent
                focus: true
                Keys.onPressed: event => {
                    event.accepted = true;
                    saver.end("a key");
                }
            }

            Component.onCompleted: {
                show();
                requestActivate();
            }
        }
    }
}
