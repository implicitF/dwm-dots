# dwm-dots

My dwm desktop for Gentoo, in Tokyo Night colours: dwm with a status bar, matte glass windows, light animations and photo or video wallpapers. It comes from a ThinkPad T14 Gen 3 (AMD).

## Install or rebuild it

```sh
git clone https://github.com/implicitF/dwm-dots.git
cd dwm-dots
./install.sh
```

Run it as your normal user. It installs the [packages](packages.txt), copies the settings, and builds dwm, the bar and the wallpaper player. It asks for your password where it needs root, and shows the packages before it installs them. A file of yours that is different is kept in `~/.local/state/dwm-dots/` before it is replaced.

Then log out and choose **dwm**, or run `startx` from a text console. `Super + F1` shows all keys.

- `./install.sh --no-packages` leaves Portage alone.
- `HOME=/tmp/h DESTDIR=/tmp/d ./install.sh` is a trial run that changes nothing on your system.

## Change something

1. Change it on your computer, not in this folder. dwm's keys and colours are in `~/.local/src/dwm-flexipatch/config.h`.
2. Run `~/.config/dwm/bin/rebuild`. It builds dwm, the bar, `dmenu` and `st`, and restarts dwm with your windows still open.
3. Save it here:

   ```sh
   ./save.sh          # from this computer
   ./save.sh HOST     # or from another one, over ssh
   git diff --cached
   git commit -m "What changed" && git push
   ```

`save.sh` reads only the files that are listed in it, and stops if one of them names your home folder.

## What is where

| Folder | What it is |
|---|---|
| [`home/.config/dwm`](home/.config/dwm) | the desktop's scripts, bar modules, effects and wallpapers. Its [README](home/.config/dwm/README.md) lists every key and file |
| `home/.local/src/dwm-flexipatch` | dwm 6.8 with [dwm-flexipatch](https://github.com/bakkeby/dwm-flexipatch) at 904d6da. The settings are in `config.h` and `patches.h` |
| `home/.local/src/dwmblocks` | the bar, [dwmblocks](https://github.com/torrinfail/dwmblocks) at 8cedd22 with its signals fixed. The modules are in `blocks.h` |
| `home/.local/src/livewall` | plays a video as the wallpaper |
| `system/etc/portage` | settings and patches for `st` 0.9.3 and `dmenu` 5.4, which Portage builds. Newer versions are masked, because the patches fit these |
| `home/.xinitrc`, `system/usr/local` | start the session |
| the rest of `home/.config` | GTK colours and the terminal programs in the `Super + A` menu |

## Not included

- **Video wallpapers.** They are large, and some may not be passed on. [`credits.txt`](home/.config/dwm/wallpapers/credits.txt) says where they come from. Any `.mp4` in `~/.config/dwm/wallpapers` shows up in the menu.
- **[yazi](https://github.com/sxyazi/yazi) and [pipes.sh](https://github.com/pipeseroni/pipes.sh)**, for the file manager and one of the animations. Put them in `~/.local/bin`.
- **The [adw-gtk3](https://github.com/lassekongo83/adw-gtk3) theme** for GTK 3 programs. It goes in `~/.themes`.
- **The login screen, fingerprint login and the Firefox theme**, which the desktop's own README mentions.

## On another computer

- The bar's battery module expects `BAT0` and `AC`, and its temperature is that of an AMD processor (`k10temp`). Change them in `home/.config/dwm/blocks`.
- Wallpapers and lock screen pictures are made for 1920x1200, and `.xinitrc` sets 120 dpi.
- `dwm` is built with `-march=native`, so build it on the computer that will use it.

## Credits

dwm-flexipatch and dwmblocks keep their own licences, in their folders. The photos are by the people named in [`credits.txt`](home/.config/dwm/wallpapers/credits.txt) and [`wallpaper-credit.txt`](home/.config/dwm/wallpaper-credit.txt), most under Creative Commons licences.
