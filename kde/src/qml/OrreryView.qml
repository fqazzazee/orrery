// SPDX-License-Identifier: GPL-2.0-or-later
// One Orrery page: the wallpaper's, the lock screen's, the app's or the
// screensaver's. It loads the installed page from file:// (Qt WebEngine lets
// local pages load local ES modules) and gives it window.OrreryHost through
// shim.js, with the settings every KDE part of Orrery shares.

import QtQuick
import QtWebEngine
import QtWebChannel
import org.kde.orrery

WebEngineView {
    id: view

    // app, wallpaper, lock or dream: which of the page's surfaces this is.
    required property string surface
    // Extra URL parameters, as "settings=dream".
    property string query: ""
    // What the page may ask of this surface: action -> true, or the answer
    // to hand back. "open" (a link) is always there.
    property var actions: ({})
    // What the settings page shows: version, platform, and whether Orrery
    // is the wallpaper and the screensaver.
    property var status: ({})

    // An action from the page that is in `actions`.
    signal hostCall(string action, string arg)
    // The page has drawn its first frame (Host.ready()).
    signal pageReady()

    // Tells this view's own saves apart from everyone else's.
    readonly property string origin: surface + "-" + Math.random().toString(36).slice(2)
    readonly property string appRoot: {
        const page = Orrery.pageUrl.toString();
        return page.slice(0, page.lastIndexOf("/web/") + 1);
    }

    // window.orrery.fromHost(type, data): data is JSON text.
    function send(type, json) {
        runJavaScript(`window.orrery && window.orrery.fromHost(${JSON.stringify(type)}, ${json})`);
    }

    function bootScript() {
        const boot = {
            surface: view.surface,
            settings: JSON.parse(Orrery.settingsJson()),
            status: Object.assign({version: Orrery.version, platform: "kde"}, view.status),
            actions: Object.assign({open: true}, view.actions),
        };
        return `window.__orreryBoot = ${JSON.stringify(boot)};\n${Orrery.shimSource()}`;
    }

    // The settings arrive with each load, so the script is made afresh
    // whenever they change.
    function refreshScripts() {
        userScripts.collection = [
            {
                name: "qwebchannel",
                sourceUrl: Qt.resolvedUrl("qrc:///qtwebchannel/qwebchannel.js"),
                injectionPoint: WebEngineScript.DocumentCreation,
                worldId: WebEngineScript.MainWorld,
            },
            {
                name: "orrery-host",
                sourceCode: bootScript(),
                injectionPoint: WebEngineScript.DocumentCreation,
                worldId: WebEngineScript.MainWorld,
            },
        ];
    }

    backgroundColor: "black"
    settings.localContentCanAccessFileUrls: true
    settings.localContentCanAccessRemoteUrls: false
    settings.playbackRequiresUserGesture: false
    settings.showScrollBars: false
    settings.focusOnNavigationEnabled: false

    webChannel: WebChannel {
        registeredObjects: [hostObject]
    }

    QtObject {
        id: hostObject
        WebChannel.id: "orreryHost"

        function post(kind, a, b) {
            switch (kind) {
            case "save":
                Orrery.save(a, b, view.origin);
                break;
            case "call":
                if (a === "open")
                    Orrery.openUrl(b);
                else if (view.actions[a] !== undefined && view.actions[a] !== false)
                    view.hostCall(a, b);
                break;
            case "ready":
                view.pageReady();
                break;
            }
        }
    }

    Connections {
        target: Orrery
        function onSettingChanged(key, json, origin) {
            view.refreshScripts();
            if (origin !== view.origin)
                view.runJavaScript(`window.__orreryKde && window.__orreryKde.setting(${JSON.stringify(key)}, ${json})`);
        }
    }

    onStatusChanged: {
        refreshScripts();
        const fresh = Object.assign({version: Orrery.version, platform: "kde"}, status);
        runJavaScript(`window.__orreryKde && window.__orreryKde.status(${JSON.stringify(fresh)})`);
    }
    onActionsChanged: refreshScripts()

    // Only the page's own files load here: links go to the browser.
    onNavigationRequested: request => {
        const url = request.url.toString();
        if (url.startsWith(appRoot))
            return;
        request.reject();
        Orrery.openUrl(url);
    }
    onNewWindowRequested: request => Orrery.openUrl(request.requestedUrl.toString())

    onRenderProcessTerminated: (status, code) => {
        console.warn(`Orrery: the ${surface} page's renderer stopped (${status}, ${code}); reloading`);
        reloadTimer.start();
    }
    Timer {
        id: reloadTimer
        interval: 1000
        onTriggered: view.reload()
    }

    onJavaScriptConsoleMessage: (level, message, line, source) => {
        if (level >= WebEngineView.WarningMessageLevel)
            console.warn(`Orrery ${surface}: ${message} (${source}:${line})`);
    }

    Component.onCompleted: {
        refreshScripts();
        url = Orrery.pageUrl.toString() + "?surface=" + surface + (query ? "&" + query : "");
    }
}
