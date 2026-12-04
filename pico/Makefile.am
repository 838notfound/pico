AUTOMAKE_OPTIONS = foreign no-dependencies

SUBDIRS = doc lib m4 po src

if USE_COLOR
SUBDIRS += syntax
endif

ACLOCAL_AMFLAGS = -I m4

showinfo:
	@ echo
	@ echo "  The global picorc file is: @sysconfdir@/picorc"
	@ echo "  Syntaxes get installed in: @PKGDATADIR@/"
	@ echo
