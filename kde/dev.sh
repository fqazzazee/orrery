#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Builds Orrery for KDE from this checkout and installs it into ~/.local, for
# trying it in your own Plasma session without packages or root.
#
#   kde/dev.sh            build, install, and restart plasmashell to load it
#   kde/dev.sh --no-restart
#   kde/dev.sh --uninstall
#
# plasmashell only looks for QML modules in ~/.local if QML_IMPORT_PATH says
# so: the first run adds that to ~/.config/plasma-workspace/env/ (read at
# login) and to the running session.
set -euo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=$ROOT/build-kde
PREFIX=$HOME/.local
ENV_FILE=$HOME/.config/plasma-workspace/env/orrery-dev.sh

if [[ ${1:-} == --uninstall ]]; then
    if [[ -f $BUILD/install_manifest.txt ]]; then
        xargs -d '\n' rm -fv < "$BUILD/install_manifest.txt"
    fi
    pkill -x orrery-idle 2>/dev/null || true
    rm -fv "$ENV_FILE" "$HOME/.config/autostart/org.kde.orrery.idle.desktop"
    echo "Uninstalled. Log out and back in to drop QML_IMPORT_PATH from the session."
    exit 0
fi

cmake -B "$BUILD" -S "$ROOT/kde" -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_BUILD_TYPE=Debug -Wno-author >/dev/null
cmake --build "$BUILD" -j"$(nproc)"
cmake --install "$BUILD" >/dev/null

QMLDIR=$(grep -o "$PREFIX/[^ ]*/qml/org/kde/orrery" "$BUILD/install_manifest.txt" | head -1)
QMLDIR=${QMLDIR%/org/kde/orrery}
if [[ ! -f $ENV_FILE ]]; then
    mkdir -p "$(dirname "$ENV_FILE")"
    printf 'export QML_IMPORT_PATH="%s${QML_IMPORT_PATH:+:$QML_IMPORT_PATH}"\n' "$QMLDIR" > "$ENV_FILE"
    echo "Added $ENV_FILE"
fi
current=$(systemctl --user show-environment | sed -n 's/^QML_IMPORT_PATH=//p')
if [[ ":$current:" != *":$QMLDIR:"* ]]; then
    systemctl --user set-environment QML_IMPORT_PATH="$QMLDIR${current:+:$current}"
fi

# The idle helper starts with the session. A ~/.local install's autostart
# folder is not one the session reads, so it goes in ~/.config/autostart,
# with the full path (~/.local/bin is often not on the session's PATH).
AUTOSTART=$HOME/.config/autostart/org.kde.orrery.idle.desktop
sed "s|^Exec=orrery-idle|Exec=$PREFIX/bin/orrery-idle|" "$ROOT/kde/data/org.kde.orrery.idle.desktop" > "$AUTOSTART"
pkill -x orrery-idle 2>/dev/null || true
setsid -f "$PREFIX/bin/orrery-idle" >/dev/null 2>&1 < /dev/null

echo "Installed into $PREFIX"
if [[ ${1:-} != --no-restart ]]; then
    # plasmashell keeps QML and native plugins it has loaded: restart it to
    # pick up the new ones. Windows stay open.
    systemctl --user restart plasma-plasmashell
    echo "Restarted plasmashell"
fi
