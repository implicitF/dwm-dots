#!/bin/bash
# ~/.xinitrc: the dwm session. The login screen starts it (dwm); `startx` from a text console works too.
# What each part is for: ~/.config/dwm/README.md
D=$HOME/.config/dwm; cd "$HOME"
[ -d /etc/X11/xinit/xinitrc.d ] && for f in /etc/X11/xinit/xinitrc.d/?*.sh; do [ -x "$f" ] && . "$f"; done

# --- environment ---
case :$PATH: in *":$D/bin:"*) ;; *) export PATH=$D/bin:$HOME/.local/bin:$PATH ;; esac
export XDG_CURRENT_DESKTOP=dwm XDG_SESSION_DESKTOP=dwm XDG_SESSION_TYPE=x11
export GDK_BACKEND=x11 QT_QPA_PLATFORM=xcb
export XCURSOR_THEME=Adwaita XCURSOR_SIZE=30 _JAVA_AWT_WM_NONREPARENTING=1 MOZ_USE_XINPUT2=1
# systemd already runs the session bus that sound and portals use; a second one only where there is none
if [ -z "$DBUS_SESSION_BUS_ADDRESS" ]; then
  if [ -S "$XDG_RUNTIME_DIR/bus" ]; then export DBUS_SESSION_BUS_ADDRESS=unix:path=$XDG_RUNTIME_DIR/bus
  else exec dbus-run-session -- "$0" "$@"; fi
fi

# --- keyring: the login has unlocked it; this makes its services available ---
eval "$(gnome-keyring-daemon --start --components=secrets,pkcs11 2>/dev/null)"
dbus-update-activation-environment --systemd DISPLAY XAUTHORITY XDG_CURRENT_DESKTOP XDG_SESSION_TYPE XCURSOR_THEME XCURSOR_SIZE

# --- screen, keyboard, look ---
autorandr --change --default default >/dev/null 2>&1
xrandr --dpi 120; xrdb -merge "$D/Xresources"
xset r rate 300 40; xset s 600 60; xset dpms 900 900 900      # lock after 10 min, screen off after 15
xsetroot -cursor_name left_ptr
"$D/bin/wallpaper" start

# --- background programs, stopped again at log out ---
P=(); run() { command -v "$1" >/dev/null || return; "$@" >/dev/null 2>&1 & P+=($!); }
run "$D/bin/effects"
run dunst -config "$D/dunstrc"
run xsettingsd -c "$D/xsettingsd.conf"
run /usr/libexec/polkit-gnome-authentication-agent-1
run xss-lock --transfer-sleep-lock -- "$D/bin/lock" --nofork
run playerctld
run udiskie --tray
run nm-applet
run blueman-applet
run redshift -c "$D/redshift.conf"
CM_SELECTIONS=clipboard CM_MAX_CLIPS=100 run clipmenud      # history lives in memory only, gone after a restart
run dwmblocks
(sleep 6; pkill -RTMIN+4 -x -u "$UID" dwmblocks) &   # sound starts a little later than the bar: read the volume again

/usr/local/bin/dwm 2>"$XDG_RUNTIME_DIR/dwm.log"
kill "${P[@]}" 2>/dev/null; pkill -x -u "$UID" dwmblocks   # also a bar that `rebuild` started
