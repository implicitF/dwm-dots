# builds livewall, the video wallpaper player; make install puts it in ~/.local/bin
livewall: livewall.c
	$(CC) -std=c99 -D_DEFAULT_SOURCE -pedantic -Wall -Wextra -O2 -o $@ livewall.c -lX11 -lXext
install: livewall
	install -Dm755 livewall $(HOME)/.local/bin/livewall
.PHONY: install
