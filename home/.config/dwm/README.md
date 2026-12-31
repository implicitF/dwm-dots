# dwm on the T14 (Tokyo Night)

Set up 2026-12-29. Log in and pick **dwm** (F3 at the login screen lists the desktops).

## Keys

Super is the Windows key. The **keys** button in the bar or `Super + F1` opens a cheat sheet (`cheatsheet.txt`).

| Key | What it does |
|---|---|
| `Super + Enter` | terminal |
| `Super + Space` or the bar's first button | app launcher with icons and search (right click: terminal programs) |
| `Super + D` | run any command |
| `Super + grave` | drop-down terminal (key under Esc) |
| `Super + W` | browser |
| `Super + E` | files |
| `Super + N` | networks |
| `Super + A` | menu of the terminal programs |
| `Super + Y` | files in the terminal (yazi) |
| `Super + C` | music player (ncmpcpp) |
| `Super + Shift + A` | animated wallpapers on or off (they only play with the charger in) |
| `Super + ]` / `Super + [` | next / previous wallpaper: videos when animated is on, photos when it is off |
| `Super + Shift + W` | wallpaper menu with all of them |
| `Super + V` | clipboard history |
| `Super + Shift + N` | night light off or on |
| `Super + Shift + M` | bring back a missed notification |
| `Super + X` | power menu |
| `Super + P` | power mode: eco, balanced, performance |
| `Super + Ctrl + L` | lock |
| `Print` | screenshot, whole screen |
| `Shift + Print` | screenshot of an area |
| `Super + Shift + S` | screenshot of an area |
| `Volume, mute, mic keys` | sound, with a pop-up |
| `Brightness keys` | screen, with a pop-up |
| `Play, next, previous keys` | music and video |
| `Super + Q` | close the window |
| `Super + F` | full screen |
| `Super + Shift + Space` | float or tile this window |
| `Super + Down/Up` | other window (also J/K) |
| `Super + Shift + Down/Up` | move the window (also J/K) |
| `Super + Shift + Enter` | make it the main window |
| `Super + Left/Right` | change the split (also H/L) |
| `Super + I` | more main windows |
| `Super + Shift + I` | fewer main windows |
| `Super + T` | tiled |
| `Super + M` | one window at a time |
| `Super + Shift + F` | all floating |
| `Super + B` | hide or show the bar |
| `Super + G` | gaps on or off |
| `Super + -` / `Super + =` | smaller or larger gaps |
| `Super + 1..9` | go to a workspace |
| `Super + Shift + 1..9` | send window to workspace |
| `Super + Ctrl + 1..9` | also show that workspace |
| `Super + Tab` | previous workspace |
| `Super + 0` | show every window |
| `Super + , / .` | other screen |
| `Super + Shift + , / .` | send window to that screen |
| `Super + left drag` | move a window |
| `Super + right drag` | resize a window |
| `Super + Ctrl + R` | restart dwm, keep windows |
| `Super + Shift + E` | log out |

In the terminal: the mouse wheel or `Shift + Page Up/Down` scrolls back (2000 lines),
`Ctrl + Shift + C/V` copies and pastes.

## The bar

Left: workspaces (blue = shown), layout, window title. Right: modules, then the tray.

| Module | Signal | Click |
|---|---|---|
| keyboard layout, Caps Lock | 7 | cheat sheet |
| processor, temperature, memory | 1 | `btop` |
| network, VPN | 2 | left: `nmtui`, right: connection editor |
| brightness | 3 | click: night light, wheel: brighter or darker |
| volume | 4 | left: mute, right: mixer, wheel: louder or quieter |
| battery, power mode | 5 | left: power mode, right: power menu |
| clock | 6 | left: calendar, right: missed notifications |

`pkill -RTMIN+4 -x dwmblocks` refreshes one module at once (here the volume).

## Files

| File | What it is |
|---|---|
| `~/.config/mozilla/firefox/PROFILE.default-release/chrome/`, `user.js` | Firefox in the same look; `--tn-glass` in `userChrome.css` sets how see-through it is |
| `~/.config/dwm/bin/lock` | lock screen: password, or touch the fingerprint reader (5 tries, then password only) |
| `/etc/pam.d/greetd` | login screen: password, or Enter on an empty one and then a finger |
| `~/.config/mimeapps.list` | which program opens which file |
| `~/.config/xdg-desktop-portal/dwm-portals.conf` | GTK open and save windows |
| `~/.xinitrc` | starts everything, then dwm |
| `~/.config/dwm/blocks/` | the bar modules (one script each, `lib.sh` has the colours) |
| `~/.config/dwm/bin/volume`, `brightness` | the laptop keys and their pop-ups |
| `~/.config/dwm/bin/powermode` | power mode, remembered separately for charger and battery |
| `~/.config/dwm/bin/clip`, `nightlight` | clipboard history (`clip clear` empties it), night light (times in `redshift.conf`) |
| `~/.config/dwm/bin/launcher`, `launcher.rasi` | the app launcher (rofi) and its look |
| `~/.local/share/applications/t14-*.desktop` | the terminal programs' entries in the launcher |
| `~/.config/dwm/bin/apps` | the terminal programs menu; `apps showcase` lays out a screenshot scene |
| `~/.config/dwm/bin/media` | play, next and previous keys: browser or player first, else mpd |
| `~/.config/{yazi,nvim,mpd,ncmpcpp,cava,newsboat,calcurse,fastfetch}`, `starship.toml` | the terminal programs' settings |
| `~/.local/bin/{yazi,ya}`, `pipes.sh` | yazi and the pipes animation, from GitHub (not in Gentoo, so world-update does not update them) |
| `~/.config/dwm/picom.conf`, `grain.glsl` | the matte glass and the animations. `strength` = how frosted, `duration` = how long (seconds). No blur: set `blur-background = false` everywhere (not `method = "none"`, that crashed picom). Afterwards run `effects restart` |
| `/etc/portage/savedconfig/x11-terms/st-0.9.3` | the terminal; `alpha` is how solid its background is (then `emerge -1 x11-terms/st`) |
| `~/.config/dwm/bin/wallpaper`, `wallpapers/` | wallpaper menu; put your own .mp4, .jpg or .png in the folder and it shows up; `credits.txt` says who made what |
| `~/.local/src/livewall` | the video wallpaper player (`make install`) |
| `~/.config/dwm/bin/shot` | screenshots, saved in `~/Pictures/Screenshots` and copied |
| `~/.config/dwm/bin/powermenu`, `lock`, `keys`, `click` | power menu, lock screen, key list, clicks on the bar |
| `~/.config/dwm/cheatsheet.txt` | the cheat sheet's text |
| `~/.config/dwm/bin/rebuild` | builds and installs dwm, dwmblocks, dmenu and st, then restarts dwm and the bar |
| `~/.config/dwm/picom.conf`, `dunstrc`, `Xresources`, `xsettingsd.conf` | effects, notifications, scaling, program theme |
| `~/.config/dwm/wallpaper.png`, `lock.png` | first wallpaper and spare lock screen (photo by Kakidai, see `wallpaper-credit.txt`) |
| `~/.config/dwm/bin/lockpic` | the lock screen shows the current wallpaper, blurred and darker; pictures are kept in `~/.cache/dwm/lock` |
| `~/.local/src/dwm-flexipatch/config.h` | dwm: keys, colours, rules (`patches.h`: which patches are on) |
| `~/.local/src/dwmblocks/blocks.h` | which modules run, and how often |
| `/etc/portage/savedconfig/x11-terms/st-0.9.3`, `x11-misc/dmenu-5.4` | terminal and menu; after a change run `rebuild` |
| `/etc/portage/patches/x11-terms/st-0.9.3/` | st's scrollback patch |
| `~/.themes/adw-gtk3*`, `~/.config/gtk-3.0/gtk.css`, `gtk-4.0/gtk.css` | Tokyo Night for GTK programs |
| `/usr/local/libexec/t14-greeter` | the login screen's colours |
| `~/.Xresources` | link to `~/.config/dwm/Xresources` |
| `/etc/X11/xorg.conf.d/40-t14-touchpad.conf` | touchpad |
| `/etc/greetd/t14-plasma.toml`, `/usr/local/share/xsessions/dwm.desktop` | login screen |

## Good to know

- dwm (dwm-flexipatch 904d6da) and dwmblocks (8cedd22, with its signal handling fixed) aren't Gentoo
  packages, so `world-update` doesn't update them. st and dmenu are held at the versions their settings fit.
- dwm patches on: systray, pertag, attachbottom, swallow, togglefullscreen, scratchpads, status2d,
  statuscmd, vanitygaps, barpadding, bar height, center, movestack, restartsig, seamless restart.
- Files changed outside this folder (login screen, `/etc/pam.d/greetd`) have a `.bak` copy next to them.
- The "T14 desktop" window on the main PC works with dwm too, while someone is logged in.
- `autorandr --save NAME` remembers a screen setup; it is chosen again when that screen is plugged in.

## See-through web pages (Firefox)

Dark pages are clear glass; light pages get a frosted white sheet so their text stays readable.
`Ctrl + Alt + G` in Firefox makes the site you are on solid, or glass again; it remembers (`glass.solid` in `about:config`).

- `~/.config/dwm/firefox/glass.cfg` does the work; how solid the white sheet is: `PAPER` near the top.
- After changing it, or if a Firefox update removes it: `sudo sh ~/.config/dwm/firefox/install.sh`, then restart Firefox.
- Switch it off: delete `glass.cfg` and `defaults/pref/glass-pref.js` in `/usr/lib64/firefox` (compiled Firefox; the prebuilt one is in `/opt/firefox`), and put `chrome/userChrome.css.bak` back.
