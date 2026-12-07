# Maintainer: Parth <838notfound at gmail dot com>
pkgname=pico-editor
pkgver=0.3.3
pkgrel=1
pkgdesc="Lightweight Pico editor clone with syntax highlighting, accent color config, and searchable command help"
arch=('x86_64')
url="https://github.com/838notfound/pico"
license=('GPL-3.0-or-later')
depends=('glibc' 'ncurses' 'file' 'sh' 'wayland' 'nano')
optdepends=(
	'wl-clipboard: Wayland system clipboard sync'
	'xclip: X11 system clipboard sync'
	'xsel: X11 system clipboard sync (fallback)'
)
makedepends=('groff' 'libx11' 'texinfo')
conflicts=('pico')
replaces=('pico')
options=('!debug')
backup=('etc/picorc')
source=("$pkgname-$pkgver.tar.gz::$url/archive/refs/tags/v$pkgver.tar.gz")
sha256sums=('b2fd1647fda8479f3263bd57e602026d4730c53522f9360e868aa1cf3364334b')

prepare() {
	cd "$srcdir/pico-$pkgver/pico"
	if [ ! -x configure ]; then
		./autogen.sh
	fi
}

build() {
	cd "$srcdir/pico-$pkgver/pico"
	./configure \
		--prefix=/usr \
		--sysconfdir=/etc \
		--enable-utf8
	make -j"$(nproc)"
}

package() {
	cd "$srcdir/pico-$pkgver/pico"
	make DESTDIR="$pkgdir" install
	install -Dm644 doc/sample.picorc "$pkgdir/etc/picorc"
}
