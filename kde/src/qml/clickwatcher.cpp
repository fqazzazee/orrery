// SPDX-License-Identifier: GPL-2.0-or-later

#include "clickwatcher.h"

#include <QGuiApplication>
#include <QMouseEvent>
#include <QStyleHints>
#include <QTouchEvent>

namespace
{
// Longer than this is a press and hold, not a click.
constexpr qint64 ClickMs = 600;
}

ClickWatcher::ClickWatcher(QObject *parent)
    : QObject(parent)
{
}

ClickWatcher::~ClickWatcher()
{
    if (m_window)
        m_window->removeEventFilter(this);
}

QQuickWindow *ClickWatcher::window() const
{
    return m_window;
}

void ClickWatcher::setWindow(QQuickWindow *window)
{
    if (m_window == window)
        return;
    if (m_window)
        m_window->removeEventFilter(this);
    m_window = window;
    m_down = false;
    if (m_window)
        m_window->installEventFilter(this);
    Q_EMIT windowChanged();
}

bool ClickWatcher::isEnabled() const
{
    return m_enabled;
}

void ClickWatcher::setEnabled(bool enabled)
{
    if (m_enabled == enabled)
        return;
    m_enabled = enabled;
    m_down = false;
    Q_EMIT enabledChanged();
}

bool ClickWatcher::eventFilter(QObject *watched, QEvent *event)
{
    if (watched != m_window || !m_enabled)
        return false;

    const int slop = QGuiApplication::styleHints()->startDragDistance();
    auto press = [this](QPointF at) {
        m_down = true;
        m_pressAt = at;
        m_pressTime.start();
    };
    auto release = [this, slop](QPointF at) {
        if (!m_down)
            return;
        m_down = false;
        if ((at - m_pressAt).manhattanLength() <= slop && m_pressTime.elapsed() <= ClickMs)
            Q_EMIT clicked(at.x(), at.y());
    };

    switch (event->type()) {
    case QEvent::MouseButtonPress: {
        auto *e = static_cast<QMouseEvent *>(event);
        if (e->button() == Qt::LeftButton && e->buttons() == Qt::LeftButton)
            press(e->scenePosition());
        else
            m_down = false;     // another button joined in: not a click
        break;
    }
    case QEvent::MouseMove: {
        auto *e = static_cast<QMouseEvent *>(event);
        if (m_down && (e->scenePosition() - m_pressAt).manhattanLength() > slop)
            m_down = false;
        break;
    }
    case QEvent::MouseButtonRelease: {
        auto *e = static_cast<QMouseEvent *>(event);
        if (e->button() == Qt::LeftButton)
            release(e->scenePosition());
        break;
    }
    case QEvent::TouchBegin: {
        auto *e = static_cast<QTouchEvent *>(event);
        if (e->points().size() == 1)
            press(e->points().first().scenePosition());
        else
            m_down = false;
        break;
    }
    case QEvent::TouchUpdate: {
        auto *e = static_cast<QTouchEvent *>(event);
        if (m_down && (e->points().size() != 1 || (e->points().first().scenePosition() - m_pressAt).manhattanLength() > slop))
            m_down = false;
        break;
    }
    case QEvent::TouchEnd: {
        auto *e = static_cast<QTouchEvent *>(event);
        if (e->points().size() == 1)
            release(e->points().first().scenePosition());
        break;
    }
    case QEvent::TouchCancel:
    case QEvent::FocusOut:
        m_down = false;
        break;
    default:
        break;
    }
    // Never takes the event: the desktop handles it as if this were not here.
    return false;
}
