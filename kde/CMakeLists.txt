# SPDX-License-Identifier: GPL-2.0-or-later
# Orrery for KDE Plasma: a live wallpaper you can click, a panel widget, and
# an app that doubles as the screensaver. Every part shows the same page as
# Orrery for Windows and Android (../windows/web), which draws with the
# extension's own lib/ modules.
#
#   cmake -B build -S kde -DCMAKE_INSTALL_PREFIX=/usr && cmake --build build
#   sudo cmake --install build
#
# For development, kde/dev.sh installs into ~/.local instead.

cmake_minimum_required(VERSION 3.22)

# The version is the extension's, from ../metadata.json.
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/../metadata.json" ORRERY_METADATA)
string(JSON ORRERY_VERSION GET "${ORRERY_METADATA}" "version-name")

project(orrery-kde VERSION ${ORRERY_VERSION} LANGUAGES CXX)

set(QT_MIN_VERSION 6.6)
set(KF_MIN_VERSION 6.0)

find_package(ECM ${KF_MIN_VERSION} REQUIRED NO_MODULE)
list(APPEND CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(FeatureSummary)
include(ECMQmlModule)

find_package(Qt6 ${QT_MIN_VERSION} REQUIRED COMPONENTS Core Gui Widgets Qml Quick DBus WebEngineQuick WebChannel)
find_package(KF6 ${KF_MIN_VERSION} REQUIRED COMPONENTS Config CoreAddons DBusAddons I18n IdleTime)
find_package(Plasma REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The page and the lib/ modules it imports, laid out as the page expects:
# app/web/... imports ../../lib/*.js.
set(ORRERY_APP_DIR ${KDE_INSTALL_DATADIR}/orrery/app)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../windows/web DESTINATION ${ORRERY_APP_DIR})
install(FILES
    ../lib/astro.js ../lib/bodies.js ../lib/facts.js ../lib/lunar.js ../lib/missions.js
    ../lib/moon-missions.js ../lib/render.js ../lib/satellites.js ../lib/tour.js ../lib/waypoints.js
    DESTINATION ${ORRERY_APP_DIR}/lib)

add_subdirectory(src/qml)
add_subdirectory(src/app)
add_subdirectory(src/idle)

install(FILES data/org.kde.orrery.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES data/org.kde.orrery.idle.desktop DESTINATION ${KDE_INSTALL_AUTOSTARTDIR})
install(FILES ../docs/icon.svg DESTINATION ${KDE_INSTALL_FULL_ICONDIR}/hicolor/scalable/apps RENAME orrery.svg)

plasma_install_package(plasma/wallpaper org.kde.orrery wallpapers wallpaper)
plasma_install_package(plasma/applet org.kde.orrery.panel plasmoids applet)

feature_summary(WHAT ALL INCLUDE_QUIET_PACKAGES FATAL_ON_MISSING_REQUIRED_PACKAGES)
