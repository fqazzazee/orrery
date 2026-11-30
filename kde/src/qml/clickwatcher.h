// SPDX-License-Identifier: GPL-2.0-or-later
// Watches a window for clicks without taking part in them.
//
// The Plasma desktop's icon view sits above the wallpaper and takes every
// press. A Qt Quick item or pointer handler above it, even one that only
// watches, joins the delivery of the press and spoils the icon view's
// rubber band selection. An event filter on the window sees each press and
// release first and lets them through untouched.

#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QPointF>
#include <QPointer>
#include <QQmlEngine>
#include <QQuickWindow>

class ClickWatcher : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // The window to watch; usually Window.window of the item using this.
    Q_PROPERTY(QQuickWindow *window READ window WRITE setWindow NOTIFY windowChanged)
    Q_PROPERTY(bool enabled READ isEnabled WRITE setEnabled NOTIFY enabledChanged)

public:
    explicit ClickWatcher(QObject *parent = nullptr);
    ~ClickWatcher() override;

    QQuickWindow *window() const;
    void setWindow(QQuickWindow *window);
    bool isEnabled() const;
    void setEnabled(bool enabled);

Q_SIGNALS:
    void windowChanged();
    void enabledChanged();
    // A left click that did not move: where, in the window's coordinates.
    void clicked(qreal x, qreal y);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QPointer<QQuickWindow> m_window;
    bool m_enabled = true;
    bool m_down = false;
    QPointF m_pressAt;
    QElapsedTimer m_pressTime;
};
