# SPDX-License-Identifier: GPL-2.0-or-later
# org.kde.orrery: what every KDE part of Orrery shares. The Orrery singleton
# (settings, links, where the page is) and OrreryView, the page itself.

ecm_add_qml_module(orreryqml URI org.kde.orrery GENERATE_PLUGIN_SOURCE DEPENDENCIES QtQuick QtWebEngine QtWebChannel)

target_sources(orreryqml PRIVATE orrery.cpp orrery.h clickwatcher.cpp clickwatcher.h)
ecm_target_qml_sources(orreryqml SOURCES OrreryView.qml)

# The shim the page gets as window.OrreryHost, read by Orrery.shimSource().
qt_add_resources(orreryqml "orrery-shim" PREFIX "/org/kde/orrery" FILES shim.js)

target_compile_definitions(orreryqml PRIVATE
    ORRERY_VERSION="${PROJECT_VERSION}"
    ORRERY_APP_DIR="${CMAKE_INSTALL_PREFIX}/${ORRERY_APP_DIR}"
)

target_link_libraries(orreryqml PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick)

ecm_finalize_qml_module(orreryqml DESTINATION ${KDE_INSTALL_QMLDIR})
