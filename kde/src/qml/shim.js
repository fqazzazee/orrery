// SPDX-License-Identifier: GPL-2.0-or-later
// window.OrreryHost for the page (web/js/host.js) in a KDE OrreryView.
//
// The page calls its host synchronously, as Android's WebView bridge and
// Windows' WebView2 host objects allow. Qt WebEngine's only bridge, the
// QWebChannel, is asynchronous, so this keeps what the page reads here:
// the settings and the status arrive with the page (window.__orreryBoot,
// set just before this runs) and stay current through window.__orreryKde,
// and what the page tells the host goes over the channel. call() answers at
// once from the actions this surface says it has.

(function () {
    'use strict';
    const boot = window.__orreryBoot;
    delete window.__orreryBoot;
    if (!boot)
        return;

    const settings = boot.settings ?? {};
    let status = boot.status ?? {};
    const queue = [];
    let host = null;

    const send = (kind, a = '', b = '') => {
        if (host)
            host.post(kind, String(a), String(b));
        else
            queue.push([kind, String(a), String(b)]);
    };

    // qt.webChannelTransport turns up before or after this runs, depending
    // on Qt's version: try now and again once the page has loaded.
    const connect = () => {
        if (host || !window.QWebChannel || !window.qt?.webChannelTransport)
            return;
        new QWebChannel(qt.webChannelTransport, channel => {
            host = channel.objects.orreryHost;
            for (const message of queue.splice(0))
                host.post(...message);
        });
    };
    connect();
    document.addEventListener('DOMContentLoaded', connect);
    window.addEventListener('load', connect);

    window.OrreryPlatform = 'kde';
    window.OrreryHost = {
        settings: () => JSON.stringify(settings),
        save(key, json) {
            let value;
            try {
                value = JSON.parse(json);
            } catch {
                return;
            }
            if (value === null)
                delete settings[key];
            else
                settings[key] = value;
            send('save', key, json);
        },
        surface: () => boot.surface,
        status: () => JSON.stringify(status),
        // 'no' if this surface cannot; else its answer, or 'ok'.
        call(action, arg) {
            const answer = boot.actions?.[action];
            if (answer === undefined || answer === false)
                return 'no';
            send('call', action, arg);
            return typeof answer === 'string' ? answer : 'ok';
        },
        ready() {
            send('ready');
        },
    };

    // What the view calls (OrreryView.qml).
    window.__orreryKde = {
        setting(key, value) {
            if (value === null)
                delete settings[key];
            else
                settings[key] = value;
            window.orrery?.fromHost('setting', {key, value});
        },
        status(fresh) {
            status = fresh ?? {};
        },
    };
})();
