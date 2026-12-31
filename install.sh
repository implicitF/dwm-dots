#!/bin/bash
# install.sh                 puts this desktop on a Gentoo computer, or brings it back to what is in this repository
# install.sh --no-packages   the same without installing packages
# Run it as your normal user; it asks for your password where it needs root. A file of yours that is
# different is kept in ~/.local/state/dwm-dots/DATE before it is replaced.
# For a trial run that touches nothing real:  HOME=/tmp/h DESTDIR=/tmp/d ./install.sh
set -euo pipefail; cd "$(dirname "$(readlink -f "$0")")"
[[ $EUID != 0 ]] || { echo "Run this as your normal user, not as root."; exit 1; }
packages=yes; case ${1:-} in "") ;; --no-packages) packages= ;; *) sed -n '2,6s/^# //p' "$0"; exit 2 ;; esac
D=${DESTDIR:-}; [[ ! $D ]] || packages=
root() { if [[ $D ]]; then "$@"; else sudo "$@"; fi; }
old=$HOME/.local/state/dwm-dots/$(date +%Y%m%d-%H%M%S); changed=0; tmp=$(mktemp); trap 'rm -f "$tmp"' EXIT

put() { # AS FILE TARGET: installs FILE as TARGET, if it is different, and keeps the one that was there
	local as=$1 file=$2 to=$3 mode=644; [[ ! -x $file ]] || mode=755
	sed "s#@HOME@#$HOME#g" "$file" > "$tmp"; [[ $file == *.desktop ]] && file=$tmp
	! cmp -s "$file" "$to" || { [[ $mode == 644 || -x $to ]] && return 1; }
	if [[ -e $to ]]; then mkdir -p "$old/$(dirname "${to#/}")" && cp -L "$to" "$old/${to#/}" || { echo "$to could not be kept, so it was not replaced."; exit 1; }; fi
	"$as" install -D -m "$mode" "$file" "$to" || { echo "$to could not be written."; exit 1; }
	changed=$((changed + 1)); echo "  $to"
}

for d in package.use package.mask package.accept_keywords; do
	[[ ! -f $D/etc/portage/$d ]] || { echo "/etc/portage/$d is a file here. Make it a folder first (and put the file in it), then run this again."; exit 1; }
done
echo "== settings of the system"; terminal=
while IFS= read -r -d '' f; do ! put root "$f" "$D/${f#system/}" || { [[ $f != */portage/* ]] || terminal=yes; }; done < <(git ls-files -z system)

if [[ $packages ]]; then
	echo "== packages"
	mapfile -t list < <(grep -vE '^(#|$)' packages.txt)
	there=; [[ ! -d $(echo /var/db/pkg/x11-terms/st-[0-9]*) ]] || there=yes
	sudo emerge --ask --noreplace "${list[@]}"
	# st and dmenu have their settings built in
	[[ ! $terminal || ! $there ]] || sudo emerge --oneshot --usepkg=n --getbinpkg=n x11-misc/dmenu x11-terms/st
fi

echo "== your settings"
while IFS= read -r -d '' f; do put command "$f" "$HOME/${f#home/}" || :; done < <(git ls-files -z home)
[[ -e $HOME/.Xresources || -L $HOME/.Xresources ]] || ln -s .config/dwm/Xresources "$HOME/.Xresources"

echo "== dwm, the bar and the wallpaper player"
for p in dwm-flexipatch dwmblocks livewall; do
	s=$HOME/.local/src/$p; rm -f "$s"/*.o "$s/${p%-flexipatch}"; make -C "$s" > "$tmp" 2>&1 || { cat "$tmp"; echo "$p could not be built."; exit 1; }
	echo "  $p built"
done
root install -D -m 755 "$HOME/.local/src/dwm-flexipatch/dwm" "$D/usr/local/bin/dwm"
root install -D -m 755 "$HOME/.local/src/dwmblocks/dwmblocks" "$D/usr/local/bin/dwmblocks"
install -D -m 755 "$HOME/.local/src/livewall/livewall" "$HOME/.local/bin/livewall"

echo; echo "Done, $changed files were new or different."; [[ ! -d $old ]] || echo "Your files from before are in $old"
echo "Log out and choose dwm, or run startx. If you are in dwm now, Super+Ctrl+R loads the new one."
