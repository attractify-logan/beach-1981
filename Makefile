BASE_REV := a40f9e8d9f907b8fb741e09f60bc1379c7a21ae1
PY := .base/.venv/bin/python
BUILD := $(PY) .base/tools/build.py app
HOST := app/build/host
.PHONY: all setup firmware host web test play manual
all: test web firmware

setup:
	@test -d .base || (git clone --no-checkout https://github.com/charlesvestal/fm1-base.git .base && git -C .base checkout --detach $(BASE_REV))
	@test "$$(git -C .base rev-parse HEAD)" = "$(BASE_REV)"
	git -C .base submodule update --init --recursive
	.base/tools/setup_toolchain.sh --only jieli,ac79-sdk,python,zig,fm1-reader

app/tables.h: waves.py
	$(PY) waves.py > $@.new && mv $@.new $@

app/splash.h: splash.py app/lights.png app/zebra.png app/splash.png
	$(PY) splash.py > $@.new && mv $@.new $@

firmware host web: app/tables.h app/splash.h

firmware:
	$(BUILD)

ifeq ($(shell uname -s),Darwin)
host: export SDKROOT := $(shell xcrun --sdk macosx --show-sdk-path)
endif
host:
	$(BUILD) --host

web:
	$(BUILD) --web
	# fm1-base uses the package name, not the display title, in the emulator page.
	sed 's/Beach1981/Beach, 1981/g' app/build/emu/index.html > app/build/emu/index.html.new
	mv app/build/emu/index.html.new app/build/emu/index.html
	cp web/* app/build/
	cp -R app/web/words app/build/

play: web
	$(PY) -m http.server 1981 --bind 127.0.0.1 --directory app/build

manual: manual/Beach-1981.pdf

manual/Beach-1981.pdf: manual/README.md manual/print.css manual/fm1.png manual/keyboard.png
	@mkdir -p app/build
	pandoc -f gfm -t html5 --syntax-highlighting=none $< -o app/build/manual.html
	weasyprint -e utf-8 -u "$(CURDIR)/manual/" -s manual/print.css app/build/manual.html $@

test: host
	$(HOST)/beach1981_host tests/panel.txt $(HOST)
	$(PY) tests/audio.py $(HOST)/beach1981_host
