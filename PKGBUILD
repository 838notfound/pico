# Maintainer: Parth
pkgname=pico
pkgver=0.2.0.r1.g3c7f25d
pkgrel=1
pkgdesc="Pico editor clone with system clipboard sync and paged Escape commands"
arch=('x86_64')
url="https://pico-editor.org/"
license=('GPL-3.0-or-later')
depends=('ncurses' 'file' 'sh' 'zlib' 'wayland')
optdepends=(
	'wl-clipboard: Wayland system clipboard sync'
	'xclip: X11 system clipboard sync'
	'xsel: X11 system clipboard sync (fallback)'
)
makedepends=('git' 'groff' 'texinfo')
backup=('etc/picorc')

pkgver() {
	local ver
	if ver=$(git -C "$startdir" describe --long --tags 2>/dev/null); then
		printf '%s\n' "$ver" | sed 's/^v//;s/\([^-]*-g\)/r\1/;s/-/./g'
	elif git -C "$startdir" rev-parse --verify HEAD >/dev/null 2>&1; then
		printf '0.2.0.r%s.g%s\n' "$(git -C "$startdir" rev-list --count HEAD)" "$(git -C "$startdir" rev-parse --short HEAD)"
	else
		echo "0.2.0"
	fi
}

prepare() {
	rm -rf "$srcdir/$pkgname"
	cp -a "$startdir/pico" "$srcdir/$pkgname"
	cd "$srcdir/$pkgname"
	if [ -f Makefile ]; then
		make distclean
	fi
	if [ ! -x configure ]; then
		./autogen.sh
	fi
}

build() {
	cd "$srcdir/$pkgname"
	./configure \
		--prefix=/usr \
		--sysconfdir=/etc \
		--enable-utf8
	make
}

package() {
	cd "$srcdir/$pkgname"
	make DESTDIR="$pkgdir" install
	install -Dm644 doc/sample.picorc "$pkgdir/etc/picorc"
}
