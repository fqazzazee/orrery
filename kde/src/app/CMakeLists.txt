# SPDX-License-Identifier: GPL-2.0-or-later
# orrery: the app and the screensaver.

qt_add_executable(orrery main.cpp desktop.cpp desktop.h screenlock.cpp screenlock.h)
qt_add_qml_module(orrery
    URI org.kde.orrery.app
    VERSION 1.0
    QML_FILES AppWindow.qml Screensaver.qml
)

target_compile_definitions(orrery PRIVATE ORRERY_VERSION="${PROJECT_VERSION}")
target_link_libraries(orrery PRIVATE
    Qt6::Widgets Qt6::Quick Qt6::Qml Qt6::DBus Qt6::WebEngineQuick
    KF6::ConfigCore KF6::CoreAddons KF6::DBusAddons KF6::I18n
)

install(TARGETS orrery ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
