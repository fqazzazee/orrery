// SPDX-License-Identifier: GPL-2.0-or-later
// Whether the session's screen is locked, from org.freedesktop.ScreenSaver
// (kscreenlocker in a Plasma session).

#pragma once

#include <QObject>
#include <QQmlEngine>

class ScreenLock : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool locked READ isLocked NOTIFY lockedChanged)

public:
    explicit ScreenLock(QObject *parent = nullptr);

    bool isLocked() const;
    // Asks the session now, without waiting for a signal.
    static bool askLocked();

Q_SIGNALS:
    void lockedChanged();

private Q_SLOTS:
    void onActiveChanged(bool active);

private:
    bool m_locked = false;
};
