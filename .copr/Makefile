outdir ?= .

.PHONY: srpm

srpm:
	$(eval VERSION := $(shell awk '/^Version:/ {print $$2; exit}' pico-editor.spec))
	git archive --format=tar.gz --prefix="pico-$(VERSION)/" HEAD > "/tmp/pico-editor-$(VERSION).tar.gz"
	rpmbuild -bs pico-editor.spec \
		--define "_sourcedir /tmp" \
		--define "_srcrpmdir $(outdir)"
	rm -f "/tmp/pico-editor-$(VERSION).tar.gz"
