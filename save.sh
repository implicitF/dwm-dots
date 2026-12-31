#!/bin/bash
# save.sh          copies the desktop as it is on this computer into this repository
# save.sh HOST     the same from another computer, over ssh
# Only what is listed here is read. Look at `git diff` afterwards, then commit and push.
set -euo pipefail; cd "$(dirname "$(readlink -f "$0")")"

home=(.config/dwm .xinitrc .local/src/dwm-flexipatch .local/src/dwmblocks .local/src/livewall .local/share/applications/t14-\*.desktop
  .config/gtk-3.0/{gtk.css,settings.ini} .config/gtk-4.0/{gtk.css,settings.ini} .config/btop/btop.conf .config/cava/config
  .config/fastfetch/config.jsonc .config/starship.toml .config/mpd/mpd.conf .config/ncmpcpp/config .config/newsboat/{config,urls}
  .config/calcurse/{conf,keys} .config/nvim/init.lua .config/yazi .config/xdg-desktop-portal/dwm-portals.conf)
system=(usr/local/bin/t14-dwm usr/local/share/xsessions/dwm.desktop etc/X11/xorg.conf.d/40-t14-touchpad.conf
  etc/portage/{package.use,package.mask}/t14-dwm etc/portage/package.accept_keywords/t14-terminal-apps
  etc/portage/{patches,savedconfig}/x11-misc/dmenu-\* etc/portage/{patches,savedconfig}/x11-terms/st-\*)
# left out: old copies, built programs, videos (large, and not all may be passed on), and the sources' own
# .gitignore files, which would hide config.h, patches.h and blocks.h from this repository
skip=(--exclude='*.bak*' --exclude='*.old*' --exclude='*.o' --exclude='*.mp4' --exclude='*.webm' --exclude='*.mkv' --exclude=.gitignore --exclude=.git
  --exclude=src/dwm-flexipatch/dwm --exclude=src/dwmblocks/dwmblocks --exclude=src/livewall/livewall)

get() { # FOLDER BASE FILES...: the files under BASE, as a tar
  local folder=$1 base=$2; shift 2
  local cmd="cd $base && tar cf - ${skip[*]@Q} $*"
  mkdir -p "$new/$folder"
  if [[ $host ]]; then ssh -o BatchMode=yes "$host" "bash -c ${cmd@Q}"; else bash -c "$cmd"; fi | tar xf - -C "$new/$folder"
}
host=${1:-}; new=$(mktemp -d ./.new.XXXXXX); trap 'rm -rf "$new"' EXIT
get home '"$HOME"' "${home[@]}"
get system / "${system[@]}"

# paths of this one computer and user
sed -i -E 's#=/home/[^/]+/#=@HOME@/#' "$new"/home/.local/share/applications/*.desktop
sed -i -E 's#[a-z0-9]{8}\.default-release#PROFILE.default-release#g' "$new/home/.config/dwm/README.md"
me=$(if [[ $host ]]; then ssh -o BatchMode=yes "$host" 'echo "$HOME"'; else echo "$HOME"; fi)
if grep -rnIF "$me" "$new"; then echo "These lines name the home folder, so nothing was saved."; exit 1; fi

for d in home system; do rm -rf "./${d:?}"; mv "$new/$d" "./$d"; done
git add -A; git status --short; echo "Saved. Now: git diff --cached, git commit, git push"
