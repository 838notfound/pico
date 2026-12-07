# Maintainer: Parth <838notfound at gmail dot com>
pkgname=pico-editor
pkgver=0.3.1
pkgrel=1
pkgdesc="Pico editor clone with syntax highlighting, accent color config, and searchable command help"
arch=('x86_64')
url="https://github.com/838notfound/pico"
license=('GPL-3.0-or-later')
depends=('glibc' 'ncurses' 'file' 'sh' 'wayland' 'nano')
optdepends=(
	'wl-clipboard: Wayland system clipboard sync'
	'xclip: X11 system clipboard sync'
	'xsel: X11 system clipboard sync (fallback)'
)
makedepends=('git' 'groff' 'libx11' 'texinfo')
conflicts=('pico')
replaces=('pico')
options=('!debug')
backup=('etc/picorc')
_gnulib_commit=d89ea630c1318a1a595aa3aff169586f4e626274
source=(
	"$pkgname-$pkgver.tar.gz::$url/archive/refs/tags/v$pkgver.tar.gz"
	"git+https://github.com/coreutils/gnulib.git#commit=$_gnulib_commit"
)
sha256sums=('d009d694a7bf26092f27f06a8a881a0dbbbf869498623d0352cc4a0c8475c83b'
            'd0137624908373d4deaabcfaae4d241de8a99a9fab4aabd9734b4945dc94a98b')

prepare() {
	cd "$srcdir/pico-$pkgver/pico"
	rm -rf gnulib
	ln -s "$srcdir/gnulib" gnulib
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
	make
}

package() {
	cd "$srcdir/pico-$pkgver/pico"
	make DESTDIR="$pkgdir" install
	install -Dm644 doc/sample.picorc "$pkgdir/etc/picorc"
}
