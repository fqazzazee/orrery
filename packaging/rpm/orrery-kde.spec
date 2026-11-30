# Fedora and other rpm distros with Plasma 6. Built by packaging/build.sh.
Name:           orrery-kde
Version:        @VERSION@
Release:        1%{?dist}
Summary:        Live solar system for KDE Plasma: a wallpaper you can click, an app, a screensaver and a panel widget
License:        GPL-2.0-or-later
URL:            https://github.com/fqazzazee/orrery
Source0:        orrery-%{version}.tar.gz
# No debuginfo or debugsource packages in the release.
%global debug_package %{nil}

# Qt WebEngine is only built for these.
ExclusiveArch:  x86_64 aarch64

BuildRequires:  cmake
BuildRequires:  gcc-c++
BuildRequires:  extra-cmake-modules
BuildRequires:  qt6-qtbase-devel
BuildRequires:  qt6-qtdeclarative-devel
BuildRequires:  qt6-qtwebengine-devel
BuildRequires:  qt6-qtwebchannel-devel
# libplasma's CMake config needs KConfig's, which libplasma-devel does not pull in.
BuildRequires:  kf6-kconfig-devel
BuildRequires:  kf6-kcoreaddons-devel
BuildRequires:  kf6-kdbusaddons-devel
BuildRequires:  kf6-ki18n-devel
BuildRequires:  kf6-kidletime-devel
BuildRequires:  libplasma-devel

Requires:       qt6-qtwebengine
Requires:       qt6-qtwebchannel
Requires:       kf6-kirigami
Requires:       plasma-workspace

%description
Orrery for KDE Plasma 6: the solar system as it is right now, or replaying
the space age, with the planets turned the way they really face, their
moons, and the spacecraft on their real paths.

- A live wallpaper: click a planet or a spacecraft on the desktop for a
  card.
- An app with the whole orrery to explore: zoom, turn, fly in, scrub the
  timeline.
- A screensaver that starts when the computer sits idle.
- A panel widget to open them and change what the wallpaper shows.

%prep
%autosetup -n orrery-%{version}

%build
%cmake -S kde -DCMAKE_BUILD_TYPE=Release
%cmake_build

%install
%cmake_install

%files
%license LICENSE
%doc README.md
%{_bindir}/orrery
%{_bindir}/orrery-idle
%{_qt6_qmldir}/org/kde/orrery/
%{_datadir}/orrery/
%{_datadir}/plasma/wallpapers/org.kde.orrery/
%{_datadir}/plasma/plasmoids/org.kde.orrery.panel/
%{_datadir}/applications/org.kde.orrery.desktop
%{_datadir}/icons/hicolor/scalable/apps/orrery.svg
%config(noreplace) %{_sysconfdir}/xdg/autostart/org.kde.orrery.idle.desktop

%changelog
* @DATE@ Fadi Q <fadi.qazzazee@gmail.com> - @VERSION@-1
- Release @VERSION@
