// SPDX-License-Identifier: GPL-2.0-or-later

#include "screenlock.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>

namespace
{
const QString Service = QStringLiteral("org.freedesktop.ScreenSaver");
const QString Path = QStringLiteral("/ScreenSaver");
}

ScreenLock::ScreenLock(QObject *parent)
    : QObject(parent)
    , m_locked(askLocked())
{
    QDBusConnection::sessionBus().connect(Service, Path, Service, QStringLiteral("ActiveChanged"), this, SLOT(onActiveChanged(bool)));
}

bool ScreenLock::isLocked() const
{
    return m_locked;
}

bool ScreenLock::askLocked()
{
    const QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("GetActive"));
    const QDBusReply<bool> reply = QDBusConnection::sessionBus().call(call, QDBus::Block, 2000);
    return reply.isValid() && reply.value();
}

void ScreenLock::onActiveChanged(bool active)
{
    if (active == m_locked)
        return;
    m_locked = active;
    Q_EMIT lockedChanged();
}
