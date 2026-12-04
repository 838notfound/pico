#!/bin/bash

VERSION="9.3"

./configure -C --enable-tiny &&  make &&  ./configure -C &&

echo "Running autogen..." &&  ./autogen.sh &&
rm -v -f m4/*.m4~ *.asc *.sig *.gz *.xz &&

echo "Rebuilding..." &&  make &&
po/update_linguas.sh &&

make distcheck &&  make dist-xz &&

git add po/*.po po/pico.pot po/LINGUAS &&
git commit -m "$(git log -1 --grep 'po: up' | grep o: | sed 's/^    //')" &&

gpg -a -b pico-$VERSION.tar.gz &&
gpg -a -b pico-$VERSION.tar.xz &&
gpg --verify pico-$VERSION.tar.gz.asc &&
gpg --verify pico-$VERSION.tar.xz.asc &&

git tag -u B8E1961F -a v$VERSION -m "the pico $VERSION release" &&

make pdf &&  rm -rf doc/pico.t2p &&
scp doc/pico.pdf bens@wh0rd.org:pico.pdf &&
scp doc/cheatsheet.html bens@wh0rd.org:cheatsheet.html &&

for file in pico-$VERSION.tar.*z*; do scp $file bens@wh0rd.org:$file; done &&

gnupload --to ftp.gnu.org:pico  pico-$VERSION.tar.*z &&

echo "Tarballs have been rolled and uploaded."
