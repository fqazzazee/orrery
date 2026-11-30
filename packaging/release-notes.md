Orrery, a live, OLED-black solar system as your wallpaper, ready for extensions.gnome.org.

## What's new in 1.7.0

**Orrery for KDE Plasma.** The whole orrery on Plasma 6, with the same cards, timeline, stories and settings as the Windows and Android apps:

- **A live wallpaper you can click.** Pick Orrery under **Desktop and Wallpaper**, then click a planet, a moon or a spacecraft on the desktop for its card. Desktop icons, selecting them and the right-click menu work as before. It can draw the lock screen too.
- **An app** with everything to explore: zoom, turn, fly in to a planet and scrub the timeline.
- **A screensaver** on every screen when the computer sits idle, after the minutes you choose. Any key or mouse movement ends it. It waits while a video plays or something else keeps the screen on, and on battery unless you allow it.
- **A panel widget**, in the panel or the system tray, to open the app or the screensaver and change the wallpaper's clock, speed, tour and cards.

The wallpaper, the widget, the app and the screensaver share one set of settings, in `~/.config/orrery/settings.json`.

## Install

**GNOME (48, 49, 50, 51)** — pick the package for your distribution, install it, then log out and back in and turn on Orrery in Extensions:

| Distribution | File | Command |
|---|---|---|
| Fedora, RHEL, openSUSE | `gnome-shell-extension-orrery-1.7.0-1.noarch.rpm` | `sudo dnf install ./gnome-shell-extension-orrery-1.7.0-1.noarch.rpm` (openSUSE: `sudo zypper install ./…`) |
| Debian 13+, Ubuntu 25.04+, Pop!_OS, Mint | `gnome-shell-extension-orrery_1.7.0-1_all.deb` | `sudo apt install ./gnome-shell-extension-orrery_1.7.0-1_all.deb` |
| Arch, Manjaro, EndeavourOS | `gnome-shell-extension-orrery-1.7.0-1-any.pkg.tar.zst` | `sudo pacman -U gnome-shell-extension-orrery-1.7.0-1-any.pkg.tar.zst` |
| Any distribution, just for you | `orrery@fqazzazee.github.io.shell-extension.zip` | `gnome-extensions install orrery@fqazzazee.github.io.shell-extension.zip` |

**KDE Plasma 6 (x86_64)** — install `orrery-kde`, log out and back in, then pick **Orrery** under **Desktop and Wallpaper**, and add the **Orrery** widget to your panel:

| Distribution | File | Command |
|---|---|---|
| Fedora | `orrery-kde-1.7.0-1.x86_64.rpm` | `sudo dnf install ./orrery-kde-1.7.0-1.x86_64.rpm` |
| Debian 13+, Kubuntu 25.04+, KDE neon | `orrery-kde_1.7.0-1_amd64.deb` | `sudo apt install ./orrery-kde_1.7.0-1_amd64.deb` |
| Arch, Manjaro, EndeavourOS, CachyOS | `orrery-kde-1.7.0-1-x86_64.pkg.tar.zst` | `sudo pacman -U orrery-kde-1.7.0-1-x86_64.pkg.tar.zst` |

The screensaver is off until you turn it on in Orrery's settings, under **Screensaver**.

**XFCE, Cinnamon, MATE, Budgie, LXQt, Sway, Hyprland and others** (and KDE, for a still picture) — install `orrery-wallpaper` (same three formats), then:

- `systemctl --user enable --now orrery-wallpaper` keeps your wallpaper showing the solar system as it is right now, redrawn every 10 minutes.
- `systemctl --user enable --now orrery-wallpaper-live` instead runs an animated background on Wayland compositors with layer-shell (Sway, Hyprland, niri, labwc, river, Wayfire, COSMIC).
- Or run `orrery-wallpaper render picture.png` for a single picture. `orrery-wallpaper --help` lists the options.

**Windows 10 and 11** — the app, a screensaver and a live wallpaper in one.

| File | What it is |
|---|---|
| `Orrery-1.7.0-win-x64-setup.exe` | The installer, just for you, no admin rights. It can make Orrery your screensaver and start the live wallpaper with Windows. |
| `Orrery-1.7.0-win-x64.zip` | The same, to unzip anywhere and run `Orrery.exe`. |
| `Orrery-1.7.0-lively.zip` | The live wallpaper for [Lively Wallpaper](https://www.rocksdanister.com/lively/): drag it into Lively. |

The `-arm64` files are for Arm PCs, and `SHA256SUMS-windows` checks them. They are not signed yet, so SmartScreen may stop the installer: click **More info**, then **Run anyway**.

`orrery-1.7.0.tar.gz` is the source, `PKGBUILD` and the `.spec` files build the packages, and `SHA256SUMS` checks the downloads.

## What it does

- Planets in their real positions, turned the way they really face, spinning at their relative speeds; the 22 biggest moons; Ceres, Vesta, Halley's Comet and 3I/ATLAS; the Lagrange points and Jupiter's Trojans.
- 64 spacecraft on paths fitted to NASA JPL's real trajectories, from Mariner 2 and the Voyagers to Psyche, Juice, Europa Clipper and Dragonfly flying their planned routes into the 2030s, 29 missions to the Moon, and the telescopes at L1 and L2.
- Click anything for a card of live facts; double-click a planet to fly in to its moons, satellites and landers; scroll out to the heliopause, the Oort cloud and the nearest stars, with the Voyagers' paths marked to 40,000 AD.
- Stories that follow one mission from launch to the end, tours past every planet, a timeline to scrub through history, a panel to show and hide things and missions, a sunlight view that can follow your charger, generated ambient music, the solar system in the Activities overview, and a screensaver that can play any of it.
- OLED care throughout: pure black, pixel shift, dimming when idle, pausing behind windows and on battery.
