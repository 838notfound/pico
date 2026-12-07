%global debug_package %{nil}

Name:           pico-editor
Version:        0.3.3
Release:        1%{?dist}
Summary:        Lightweight Pico editor clone with syntax highlighting and searchable command help
License:        GPL-3.0-or-later
URL:            https://github.com/838notfound/pico
Source0:        %{url}/archive/refs/tags/v%{version}.tar.gz#/%{name}-%{version}.tar.gz

BuildRequires:  autoconf
BuildRequires:  automake
BuildRequires:  file-devel
BuildRequires:  gcc
BuildRequires:  groff
BuildRequires:  libX11-devel
BuildRequires:  make
BuildRequires:  ncurses-devel
BuildRequires:  pkgconf-pkg-config
BuildRequires:  texinfo
BuildRequires:  wayland-devel
BuildRequires:  zlib-devel

Requires:       nano
Recommends:     wl-clipboard
Recommends:     xclip
Recommends:     xsel
Conflicts:      pico

%description
Lightweight Pico editor clone with barless full-screen UI, default
/usr/share/nano syntax highlighting, accent color configuration, clipboard sync,
and a searchable command help table.

%prep
%autosetup -n pico-%{version}

%build
cd pico
if [ ! -x configure ]; then
    ./autogen.sh
fi
%configure --enable-utf8
%make_build

%install
cd pico
%make_install
install -Dm644 doc/sample.picorc %{buildroot}%{_sysconfdir}/picorc

%files
%{_bindir}/pico
%{_bindir}/rpico
%config(noreplace) %{_sysconfdir}/picorc
%{_mandir}/man1/pico.1*
%{_mandir}/man1/rpico.1*
%{_mandir}/man5/picorc.5*
