# SPDX-License-Identifier: GPL-2.0-or-later
# orrery-idle: starts the screensaver when the session sits idle. It shares
# the settings code with the QML module and the lock watch with the app.

add_executable(orrery-idle main.cpp
    ../qml/orrery.cpp ../qml/orrery.h
    ../app/screenlock.cpp ../app/screenlock.h)

target_compile_definitions(orrery-idle PRIVATE
    ORRERY_VERSION="${PROJECT_VERSION}"
    ORRERY_APP_DIR="${CMAKE_INSTALL_PREFIX}/${ORRERY_APP_DIR}"
)
target_link_libraries(orrery-idle PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::DBus KF6::IdleTime)

install(TARGETS orrery-idle ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
