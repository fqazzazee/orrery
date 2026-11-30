# Orrery

A live solar system as your wallpaper. Every planet sits where it really is, and the spacecraft of the space age fly the paths they really flew. It's all drawn on pure black for OLED screens.

**[The project page](https://fqazzazee.github.io/orrery/)** shows it moving: up close, from afar, and everything between.

Also on Android, as an app, a live wallpaper and a screensaver: **[Orrery for Android](https://github.com/fqazzazee/orrery-android)**. On KDE Plasma, as a live wallpaper you can click, an app, a screensaver and a panel widget: **[Orrery for KDE Plasma](#kde-plasma)**. And on Windows, as an app, a screensaver and a live wallpaper: **[Orrery for Windows](#windows)**.

[![GNOME Shell 48–51](https://img.shields.io/badge/GNOME%20Shell-48%20%C2%B7%2049%20%C2%B7%2050%20%C2%B7%2051-4A86CF?logo=gnome&logoColor=white)](#install)
[![GJS](https://img.shields.io/badge/GJS-ES%20modules-F7DF1E?logo=javascript&logoColor=black)](https://gjs.guide)
[![NASA JPL data](https://img.shields.io/badge/orbits-NASA%20JPL-0B3D91)](https://ssd.jpl.nasa.gov)
[![OLED black](https://img.shields.io/badge/background-%23000000-000000)](#power-and-oled-care)

[![Fedora](https://img.shields.io/badge/Fedora-rpm-51A2DA?logo=fedora&logoColor=white)](#install)
[![Debian and Ubuntu](https://img.shields.io/badge/Debian%20%7C%20Ubuntu-deb-A81D33?logo=debian&logoColor=white)](#install)
[![Arch](https://img.shields.io/badge/Arch-pkg-1793D1?logo=archlinux&logoColor=white)](#install)
[![KDE Plasma 6](https://img.shields.io/badge/KDE%20Plasma-6-1D99F3?logo=kde&logoColor=white)](#kde-plasma)
[![XFCE, Sway, Hyprland](https://img.shields.io/badge/also-XFCE%20%C2%B7%20Sway%20%C2%B7%20Hyprland-555555)](#other-desktops)
[![Android 8+](https://img.shields.io/badge/Android-8%2B-3DDC84?logo=android&logoColor=white)](#android)
[![Windows 10 and 11](https://img.shields.io/badge/Windows-10%20%C2%B7%2011-0078D4)](#windows)
[![Latest release](https://img.shields.io/github/v/release/fqazzazee/orrery?color=FFC46B)](https://github.com/fqazzazee/orrery/releases/latest)

[![License: GPL-2.0-or-later](https://img.shields.io/badge/license-GPL--2.0--or--later-61AFEF)](LICENSE)
[![Buy me a coffee](https://img.shields.io/badge/Buy%20me%20a%20coffee-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/fqazzazee)

<img alt="Orrery replaying 2025 at sixty days a second: the planets turning around the Sun, the spacecraft's trails in color, and a card popping up for each event" src="docs/media/hero.webp">

## What it does

An orrery is the old clockwork model of the solar system. This one runs on real astronomy. The planets follow NASA JPL's orbits and turn the way they really face, so Earth's day side matches the time on screen. Over a hundred spacecraft and telescopes, from Mariner 2 in 1962 and the Apollo flights to Dragonfly on its way to Titan, follow paths fitted to JPL's record of where they went. The ones still flying follow their published plans.

Leave it running and it shows the solar system right now. Or play with it:

- **Click anything** for a card of live facts. It shows how far away it is, how long its light and radio take to reach us, what the trip would take, and trivia about each world.
- **Double-click a planet** to fly in to its moons, satellites and landers.
- **Scroll out** past the Voyagers to the heliopause, the Oort cloud and the nearest stars.
- **Drag the timeline** through sixty years of launches and flybys, and on to the missions still to come.

<table>
  <tr>
    <td width="50%"><img alt="A pinned card for Jupiter, expanded to its full sheet of facts" src="docs/screenshots/card-jupiter.webp"></td>
    <td width="50%"><img alt="Voyager 2 a few days before its Neptune flyby in August 1989, its card listing every encounter" src="docs/screenshots/voyager2.webp"></td>
  </tr>
  <tr>
    <td><b>A card for everything.</b> Planets, moons, comets, Lagrange points and spacecraft each have a sheet of live numbers and stories.</td>
    <td><b>Every encounter, one click away.</b> Here is Voyager 2 four days before Neptune, the only visit any spacecraft has made there.</td>
  </tr>
</table>

### Up close

Double-click a planet, scroll the wheel over it, or press the zoom button on its card. The planet fills the screen, with its moons where they really are and the satellites and spacecraft circling it.

<img alt="Flying in from the whole solar system to Saturn and its moons" src="docs/media/flyin.webp">

<table>
  <tr>
    <td width="33%"><img alt="Earth up close with the ISS, Hubble, GPS and Starlink satellites, the geostationary belt and the Moon" src="docs/screenshots/earth-iss.webp"></td>
    <td width="33%"><img alt="Mars up close with Phobos, Deimos and its orbiters" src="docs/screenshots/mars.webp"></td>
    <td width="33%"><img alt="Jupiter up close with its four big moons and Juno" src="docs/screenshots/jupiter.webp"></td>
  </tr>
  <tr>
    <td><b>Earth</b>: the ISS, Hubble, GPS, Starlink, the geostationary belt, the Moon, and the telescopes at L1 and L2</td>
    <td><b>Mars</b>: Phobos and Deimos, ten orbiters past and present, and the rovers' landing sites</td>
    <td><b>Jupiter</b>: Io, Europa, Ganymede and Callisto where they really are, and Juno looping over the poles</td>
  </tr>
</table>

### From afar

Scroll down on the desktop to pull back. You pass Neptune and the Kuiper belt, the termination shock and the heliopause, and rings for a light-day, a light-month and a light-year. Then come the Oort cloud's trillions of comets, and Alpha Centauri. The Voyagers, the Pioneers and New Horizons fly out along dashed paths marked with the years they get there, out to 40,000 AD.

<img alt="Pulling back from the planets past the heliopause and the Oort cloud to the nearest stars" src="docs/media/zoomout.webp">

### Everywhere on the desktop

The Activities overview and workspace switches show the solar system, still moving. The timeline's buttons pause and play, change the speed, stop the spin, play music, show and hide things, and open the settings.

**Screensaver:** turn it on in the preferences and the solar system fills every monitor when the computer sits idle. It can show the wallpaper as it is, fly past the planets, play every mission's story or loop one, and draw its own choice of things. Any key or mouse movement ends it. It runs on AC unless you allow battery, waits while a video, Caffeine or a fullscreen app keeps the screen on, and leaves locking and sleep to GNOME.

<table>
  <tr>
    <td width="50%"><img alt="The show-and-hide panel open on the desktop, with chips for orbits, names, moons and every mission" src="docs/screenshots/panel.webp"></td>
    <td width="50%"><img alt="The sunlight view, coloring the plane of the planets by how much sunlight falls there" src="docs/screenshots/sunlight.webp"></td>
  </tr>
  <tr>
    <td><b>Show and hide</b> orbits, names, moons, trails and every mission, one at a time or all at once.</td>
    <td><b>Sunlight view</b>, from white-hot near the Sun to Neptune's 1.5 W/m². It can follow your charger.</td>
  </tr>
</table>

<img alt="Opening the Activities overview: the solar system keeps moving in the workspace cards and behind the app grid" src="docs/media/overview.webp">

### Everything, in detail

- **Real positions.** Planets sit where they really were (or are) on the date shown, from NASA JPL's orbital elements (good from 1800 to 2050).
- **3D look.** You see the system from an angle. Each planet is a lit sphere with a sharp day/night line, turning on its real axis: Uranus rolls on its side, and Saturn's rings tilt the way they really do.
- **Relative speeds.** Planets orbit at their true relative speeds. They also spin at their true speeds relative to each other, on a slower clock so Jupiter's 10-hour day does not blur.
- **The space age, replayed, and what is coming.**
  - **Flown:** 21 spacecraft fly the gravity assists they really flew, on the real dates: Mariner 10, Pioneer 10 and 11, both Voyagers, Giotto, Galileo, Ulysses, Cassini, Rosetta, MESSENGER, New Horizons, Dawn, Juno, Hayabusa2, OSIRIS-REx/APEX, Parker Solar Probe, BepiColombo, Solar Orbiter, DART and Lucy.
  - **Orbiters, landers and comet chasers:** 35 more, from Mariner 2, the Veneras and the Vikings to Magellan, NEAR, Stardust, Deep Impact, the Mars rovers, MRO, MAVEN, Hope, Tianwen-1 and Perseverance, on paths fitted to JPL Horizons.
  - **To the Moon:** 29 missions, from Luna 9 and Apollo 8 to Chang'e 6, Blue Ghost and Artemis II. They fly in Earth's close-up: free returns around the far side, lunar orbits, landings and liftoffs, CAPSTONE's halo orbit and the long looping routes of GRAIL, Danuri and SLIM.
  - **Planned:** missions on their way fly their planned routes into the 2030s: Psyche, Juice, Europa Clipper, Hera, Tianwen-2, ESCAPADE, MMX and Dragonfly.
  - **At L1 and L2:** telescopes and Sun-watchers sit there: SOHO, WMAP, Herschel, Planck, Gaia, JWST, Euclid, Aditya-L1, IMAP, Roman and PLATO.
  - A card pops up at each launch, flyby and arrival.
- **Stories and tours.**
  - Press **▶ Story** on a mission's card to follow only that spacecraft from launch to the end. It cruises between encounters, flies in to each planet it passes to watch the swing-by up close, and heads out past the planets with the Voyagers. A bar at the top steps back and forward or exits.
  - The panel's **Tours** fly past every planet in turn, or play every mission's story one after another.
  - **Automatic tour** (in the preferences) starts planet flybys, every story, or one mission's story after the desktop has sat untouched for a few minutes, and stops as soon as you're back.
- **Moons, asteroids, comets and Lagrange points.**
  - The 22 biggest moons circle their planets on a squeezed scale (our Moon where it really is, at its real phase).
  - Ceres and Vesta have their own orbits.
  - Halley's Comet and the interstellar comet 3I/ATLAS grow tails near the Sun.
  - The asteroids and comets missions visit (Gaspra, Ida, Eros, Itokawa, Tempel 1, Bennu, Ryugu, Didymos, the Lucy Trojans, Arrokoth and more) appear while the craft are there.
  - Markers show the Sun–Earth Lagrange points, and a swarm of dots shows Jupiter's Trojans.
- **Fact cards.** Live numbers for the date on screen: distance from the Sun and from Earth, light and radio delay, orbital speed right now, and how long the trip would take by car, airliner or spacecraft. They rotate with trivia about each world.
- **Live mode.** Shows the solar system right now. Voyager 1 is about 172 AU out and nearing one light-day from Earth.
- **Up close.**
  - Double-click a planet, scroll the wheel over it, or press the zoom button on its card to fly in. The planet fills the middle, turned the way it really faces, with its moons where they really are (from JPL Horizons).
  - **Earth:** the ISS, Hubble, Tiangong, the GPS and Starlink constellations and the geostationary belt, with the Moon, L1 and L2 farther out.
  - **Moon missions** fly out to the Moon and back, with landers sitting where they touched down.
  - **Flybys:** craft passing a planet swing by on the curve that really bent their course; Voyager 1 skims Jupiter at about 5 of its radii.
  - **Elsewhere:** Mars's orbiters and rovers, Venus's orbiters and Venera landers, Juno at Jupiter, Cassini at Saturn and BepiColombo at Mercury.
  - **Scale:** true near the planet, logarithmic farther out.
  - **Time:** runs at the planet's own pace, a thousand or so times real speed, with the clock in UTC. Pause it and the date holds while the moons and satellites keep circling (as long as the spin is on).
- **From afar.**
  - Scroll the wheel down on the desktop, or use the zoom-out button, to pull back past the planets. You pass the termination shock and the heliopause, rings for one light-day, -week, -month and -year, the Kuiper belt, Sedna and Eris, the inner and outer Oort cloud, and the nearest stars.
  - The Voyagers, the Pioneers and New Horizons fly out along dashed paths marked with the years they get there, out to 40,000 AD.
  - The scale eases to logarithmic as the camera pulls back and rises. Time speeds up gently as you pull back, from the planets' own pace to about 30 times that at the nearest stars. The timeline reaches to 2500.
- **Interactive.**
  - Point at anything to trace it; click to pin a card that follows it with live numbers. Expand the card for the full, scrolling sheet.
  - **A planet's sheet:** where it is in Earth's sky, its next opposition, its season and how long the trip takes. Then its orbit, gravity, air, magnetism, insides and moons, how it was found and named, who visited, and every bit of trivia.
  - **Moons, comets, asteroids and Lagrange points** have their own sheets; L1 and L2 list the telescopes there.
  - **A spacecraft's card** lists its encounters (clicking one jumps there), its mass and power, what it is known for and where it went.
  - Links in a card open the moon, planet or spacecraft they name.
  - Right-click still opens the usual desktop menu.
- **Timeline.**
  - A scrubber with a tick for every launch, flyby and arrival, out to the planned ones in the 2030s. Drag or scroll it to move through time, and click a tick to jump to that event.
  - **Controls:** play/pause, slower/faster and **Now**. Click the playhead (or middle-click anywhere on the bar) to pause or play. At the end come zoom, the planets' spin, the ☀ sunlight view, the speaker (it steps the music through its modes) and the list button that opens the panel.
  - **Placement:** top or bottom, centered or in a corner; whatever shares its corner moves aside.
  - It appears when the pointer is on the desktop and fades away after a few seconds.
- **Show and hide from the desktop.**
  - The list button on the timeline opens a panel. It starts with the tours and the modes: **Music** and **Animation** (each Muted or Paused, Background only, or Continuous). Then come chips for orbits, names, stars, belts, moons, comets, Lagrange points, trails and fact cards, and for every spacecraft, Moon mission and telescope.
  - Each group has **All** and **None**, and a switch hides or shows all missions at once.
  - **Settings…** in the panel opens the preferences.
- **Music.** A slow ambient piece made up as it plays (drifting chords, a low drone, soft bells in long echoes), or your own music from a folder, shuffled. The speaker on the timeline steps through **Muted**, **Background only** (it fades out while windows cover the desktop) and **Continuous**. It always stops when the screen locks.
- **In the overview too.** The Activities overview shows the solar system in its workspace cards and, dimmed, behind the app grid; workspaces slide by with it when you switch.
- **Sunlight view.**
  - The ☀ button colors the plane of the planets by how much sunlight falls there, from white-hot near the Sun through Earth's 1,361 W/m² to Neptune's 1.5. It adds labeled contours and the habitable zone.
  - Planets show their sunlight in W/m², and spacecraft as a multiple of Earth's: Parker Solar Probe takes 473 times Earth's sunlight at its closest.
  - It can switch itself on while the charger is connected, or while on battery.

## Status

Stable: [v1.7.0](https://github.com/fqazzazee/orrery/releases/tag/v1.7.0) is the latest release.

- **GNOME:** tested in a real GNOME Shell on 48, 49, 50 and 51, each in a container, both from source and from the installed RPM and DEB packages.
- **KDE Plasma:** new. Built and tried on Plasma 6.8 on Wayland, with Folder View's desktop icons. Its packages are built on Fedora, Debian 13 and Arch, for x86_64.
- **Other desktops:** the `orrery-wallpaper` companion's live background is tested in Sway, and its pictures render on Fedora, Debian and Arch.
- **Windows:** new, and built and tried on Windows 11. The downloads are not signed yet.
- **Mission dates:** dates after today are the published plans, and may change.

### Planned

**Orrery on macOS, as a web wallpaper.** The page that Orrery for Android and [Orrery for Windows](#windows) show already runs in a browser, cards, timeline and all. Next:

1. A package for [Plash](https://sindresorhus.com/plash), which shows web pages as the macOS wallpaper, as there is one for Lively Wallpaper on Windows.
2. The same page running live on the [project page](https://fqazzazee.github.io/orrery/).

The GNOME extension stays the main version, and both will share the same astronomy and mission code.

## Install

From the [latest release](https://github.com/fqazzazee/orrery/releases/latest). Orrery runs on **GNOME 48, 49, 50 and 51**.

```bash
v=1.7.0   # the release's version
url=https://github.com/fqazzazee/orrery/releases/download/v$v
# Fedora, RHEL, openSUSE (zypper install works the same)
sudo dnf install $url/gnome-shell-extension-orrery-$v-1.noarch.rpm
# Debian 13+, Ubuntu 25.04+, Pop!_OS, Mint
curl -LO $url/gnome-shell-extension-orrery_${v}-1_all.deb
sudo apt install ./gnome-shell-extension-orrery_${v}-1_all.deb
# Arch, Manjaro, EndeavourOS
curl -LO $url/gnome-shell-extension-orrery-$v-1-any.pkg.tar.zst
sudo pacman -U gnome-shell-extension-orrery-$v-1-any.pkg.tar.zst
# Any distribution, just for you
curl -LO $url/orrery@fqazzazee.github.io.shell-extension.zip
gnome-extensions install orrery@fqazzazee.github.io.shell-extension.zip
```

Log out and back in, then turn on **Orrery** in Extensions (or `gnome-extensions enable orrery@fqazzazee.github.io`). Settings are in the extension's preferences, or behind the gear on the timeline.

Each release lists its files' SHA-256 sums in `SHA256SUMS`. With it beside your downloads, `sha256sum -c --ignore-missing SHA256SUMS` checks them.

From a checkout, `make link` symlinks it into `~/.local/share/gnome-shell/extensions`.

The scene covers the main monitor. The others get a solar system of their own (starting at the same date, and explored separately), a copy of the main one, or the plain wallpaper, under Content › Interaction › Other monitors. The overview and workspace switches show live copies of them. If you would rather see your wallpaper there, turn that off under Content › Interaction.

Clicks reach the scene wherever no window covers the desktop. A desktop-icons extension draws a window over the whole desktop, which takes those clicks instead.

### KDE Plasma

**Orrery for KDE Plasma** is the whole thing on Plasma 6, with the same page, cards, timeline, stories and settings as the Windows and Android apps:

- **A live wallpaper you can click.** Click a planet, a moon or a spacecraft on the desktop and its card comes up. Your desktop icons, selecting them, and the desktop's right-click menu all work as before.
- **An app** with the whole orrery to explore: scroll to zoom, drag to turn, double-click a planet to fly in, and scrub the timeline. F11 makes it full screen.
- **A screensaver** on every screen when the computer sits idle. Any key or mouse movement ends it. It waits while a video plays or something else keeps the screen on, and on battery unless you say otherwise. Plasma still locks the screen on its own timer.
- **A panel widget**, in the panel or the system tray, to open the app or the screensaver and change what the wallpaper shows: replay or live, the speed, a tour, and the cards.

From the [latest release](https://github.com/fqazzazee/orrery/releases/latest), for Plasma 6 on x86_64:

```bash
v=1.7.0   # the release's version
url=https://github.com/fqazzazee/orrery/releases/download/v$v
# Fedora (Plasma 6)
sudo dnf install $url/orrery-kde-$v-1.x86_64.rpm
# Debian 13+, Kubuntu 25.04+, KDE neon
curl -LO $url/orrery-kde_${v}-1_amd64.deb
sudo apt install ./orrery-kde_${v}-1_amd64.deb
# Arch, Manjaro, EndeavourOS, CachyOS
curl -LO $url/orrery-kde-$v-1-x86_64.pkg.tar.zst
sudo pacman -U orrery-kde-$v-1-x86_64.pkg.tar.zst
```

Then log out and back in, and:

1. **The wallpaper:** right-click the desktop, choose **Desktop and Wallpaper**, and pick **Orrery** as the wallpaper type. Or open **Orrery** from the app menu and, in its settings, choose **Live wallpaper › Use Orrery**.
2. **The panel widget:** right-click the panel, choose **Add Widgets**, and drag **Orrery** onto it. It can also live in the system tray, under the tray's **Configure System Tray › Entries**.
3. **The screensaver:** in Orrery's settings, under **Screensaver**, turn on **Start when idle** and choose the minutes. **Try it › Start** shows it now.

Orrery doesn't draw Plasma's lock screen: the lock screen can't run the web view Orrery draws with, so keep another wallpaper there.

Orrery keeps its settings in `~/.config/orrery/settings.json`, shared by the wallpaper, the widget, the app and the screensaver. The wallpaper starts with its fact cards on, since clicking for them is the point. The widget's **Cards when I click the desktop** turns them off.

Building it yourself, and trying a checkout in your own session with `kde/dev.sh`, is described under [Development](#development).

### Other desktops

GNOME Shell extensions only run in GNOME Shell, and [KDE Plasma](#kde-plasma) has its own version. For **XFCE, Cinnamon, MATE, Budgie, LXQt, Sway, Hyprland** and the rest, there is `orrery-wallpaper`, in the same three package formats. It draws the same solar system, without the clicking. It works on KDE Plasma too, if you would rather have a still picture.

<img alt="The picture orrery-wallpaper draws: the solar system on 24 October 2026, with the mission list and a fact card" src="docs/screenshots/other-desktops.webp">

- **A wallpaper that keeps up:** `systemctl --user enable --now orrery-wallpaper` keeps the wallpaper showing the solar system as it is right now, redrawn every 10 minutes.
  - It is set with your desktop's own tool: `plasma-apply-wallpaperimage`, `xfconf-query`, `gsettings`, `swaymsg`, `hyprpaper`, `swaybg` or `feh`.
  - Some desktops do not start systemd's graphical session (XFCE, MATE, LXQt). There, copy `/usr/share/orrery-wallpaper/autostart/orrery-wallpaper.desktop` to `~/.config/autostart/` instead.
- **An animated background:** `systemctl --user enable --now orrery-wallpaper-live` runs one on Wayland compositors with layer-shell (Sway, Hyprland, niri, labwc, river, Wayfire, COSMIC). It needs `gtk4-layer-shell`.
- **One picture:** `orrery-wallpaper render picture.png [--date 1989-08-25] [--size 3840x2160]` draws it. `orrery-wallpaper --help` lists the rest.

### Android

**[Orrery for Android](https://github.com/fqazzazee/orrery-android)** brings the same solar system, missions and cards to phones and tablets, with a touch interface: tap for a card, double-tap a planet to fly in, pinch out to the Oort cloud. It runs as an app, a live wallpaper for the home and lock screens, and a screensaver while charging.

Download the APK from its [latest release](https://github.com/fqazzazee/orrery-android/releases/latest) and open it on the phone. It needs Android 8 or later, is about 300 KB, and asks for no permissions.

### Windows

**Orrery for Windows** shows the same page as the Android app: the cards, the timeline, the stories and the settings. It comes as three things in one:

- **An app**, with the timeline, the panel and the settings. F11 makes it full screen.
- **A screensaver** on every screen, with its own settings in Windows' Screen Saver Settings.
- **A live wallpaper** behind your desktop icons, with a tray icon.

From the [latest release](https://github.com/fqazzazee/orrery/releases/latest), on Windows 10 or 11 (x64 or Arm):

- **`Orrery-1.7.0-win-x64-setup.exe`** installs it just for you, with no admin rights. It can make Orrery your screensaver and start the live wallpaper with Windows. The settings page has the same switches later on.
- **`Orrery-1.7.0-win-x64.zip`** is the same, to unzip anywhere and run `Orrery.exe`. Right-click `Orrery.scr` and choose **Install** to use it as the screensaver.
- **`Orrery-1.7.0-lively.zip`** is for [Lively Wallpaper](https://www.rocksdanister.com/lively/): drag it into Lively's window.

The `-arm64` files are for Arm PCs. Orrery needs the Microsoft Edge WebView2 Runtime, which comes with Windows 11; the installer fetches it if it is missing. `SHA256SUMS-windows` checks the downloads.

The downloads are not signed yet, so Windows SmartScreen may say it "protected your PC". Click **More info**, then **Run anyway**. For the zip, you can instead right-click it, open **Properties** and tick **Unblock** before unzipping.

Building it yourself is described in [`windows/README.md`](windows/README.md).

## Power and OLED care

- **Stops when hidden:** with **Background only** animation (the default), it stops whenever maximized or fullscreen windows or the overview hide the desktop. **Continuous** keeps it going behind windows, and **Paused** keeps a still picture that only moves while the pointer is on the desktop. The panel on the timeline switches between the three. Nothing runs behind the lock screen.
- **See-through apps:** pick apps, like a transparent terminal, and choose what carries on behind their windows: the animation, the music, or both.
- **Several monitors:** it only stops once every monitor showing the solar system is hidden.
- **Little redrawing:**
  - Planets move by translation, not relayout.
  - Each layer only redraws when it changes by most of a pixel.
  - The bands on Jupiter and Saturn are drawn once and reused.
- **True black:** night sides, glows and cards all fade to `#000000`.
- **Pixel shift** slowly drifts the whole scene by a few pixels to spread wear.
- **Pause once windows cover** a set share of the desktop, not only when one is maximized.
- **Battery saver:** on battery or in Power Saver mode, the frame rate drops and the planets stop spinning.
- **Slow down when still:** with time paused and nothing spinning, it runs at 5 frames per second until the pointer moves.
- **Dim after** a few idle minutes: the scene fades to a lower brightness and 10 frames per second. It comes back the moment you move the mouse.
- **Quiet timeline:** it only lights up while you use it.
- **Save more** by lowering **Frames per second** and **Brightness**.

## How the paths are built

**Lambert legs.** Each leg between two encounters is the orbit that joins the two bodies' real positions on those dates (Lambert's problem). The path is exact at every encounter.

**Waypoints.** Some craft fired their engines between encounters: the ion-driven Dawn, Psyche and BepiColombo, or long loops like Ulysses's. For them, waypoints from NASA JPL's Horizons trajectories keep the path to the one the craft really flew. `tools/fit-waypoints.py` compares every mission with Horizons. It adds waypoints until the model stays within 4% of the distance from the Sun.

**Resonant loops.** Some legs leave a planet and return to it after a whole number of its years, like Parker's Venus loops and Galileo's two-year loop. Any orbit with a matching period would fit these, so they use the craft's known number of laps and its perihelion instead.

**Leaving the planets.** The Pioneers and Voyagers head out in their real directions at their real speeds.

**Squeezed distances.** Distances are compressed (square root by default) so that Mercury and Neptune fit on one screen.

## Development

```sh
make test                    # unit tests for the orbital math, every mission path and every card (gjs only)
make test-shell RELEASE=45   # run it in a real GNOME Shell 51 in a container (44: GNOME 50, 43: 49;
                             #   DISTRO=debian RELEASE=trixie: 48), and report any JavaScript error
make dist                    # build the zip and the rpm, deb and Arch packages into dist/, KDE's included (podman or docker)
tools/fit-waypoints.py [id]  # refit mission waypoints against JPL Horizons (needs network)
```

To release, push a tag like `v1.7.0` that matches `version-name` in `metadata.json`. GitHub Actions then builds every package, the Windows zips, installers and Lively package included, and a last job with the only write access publishes them as a release.

The Windows app lives in [`windows/`](windows); `windows/build.ps1` builds its packages into `dist/windows/` (see [`windows/README.md`](windows/README.md)).

Orrery for KDE Plasma lives in [`kde/`](kde). It needs CMake, extra-cmake-modules, Qt 6 with WebEngine and WebChannel, KDE Frameworks 6 (Config, CoreAddons, DBusAddons, I18n, IdleTime) and libplasma:

```sh
kde/dev.sh                   # build it, install it into ~/.local and restart plasmashell to load it
kde/dev.sh --uninstall       # take it out again
cmake -B build -S kde -DCMAKE_INSTALL_PREFIX=/usr && cmake --build build && sudo cmake --install build
```

It shows the same page as the Windows app (`windows/web`, drawn with `lib/`): `kde/src/qml` is the QML module that holds the page and the shared settings, `kde/src/app` the app and the screensaver, `kde/src/idle` the helper that starts the screensaver, and `kde/plasma` the wallpaper and the panel widget.

The project page lives in [`docs/`](docs). Its screenshots and clips were recorded from the extension itself, running in a headless GNOME Shell.

## Contributing

Bug reports and ideas are welcome in [issues](https://github.com/fqazzazee/orrery/issues). If you want to add a mission, open an issue first, with its JPL Horizons ID if it has one.

## Support

If it made you look up from your work and wonder where Voyager is now, you can [buy me a coffee ☕](https://buymeacoffee.com/fqazzazee).

## License

Orrery is free software under the GPL-2.0-or-later ([`LICENSE`](LICENSE)), as GNOME Shell's own license asks of its extensions.

The planets' orbits come from NASA JPL's approximate orbital elements. The asteroid and comet orbits come from JPL's Small-Body Database. The spacecraft paths are checked against JPL Horizons.
