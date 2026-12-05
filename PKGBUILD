# Maintainer: Parth <838notfound at gmail dot com>
pkgname=pico-editor
pkgver=0.3.0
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
backup=('etc/picorc')
_gnulib_commit=d89ea630c1318a1a595aa3aff169586f4e626274
source=(
	"$pkgname-$pkgver.tar.gz::$url/archive/refs/tags/v$pkgver.tar.gz"
	"git+https://github.com/coreutils/gnulib.git#commit=$_gnulib_commit"
)
sha256sums=('e47072512cbaadda3ad28469d7406393b06563168889a10b69191156f0a7e3da'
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
