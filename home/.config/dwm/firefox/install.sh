# sudo sh ~/.config/dwm/firefox/install.sh : see-through web pages. Undo: remove the files it lists.
# Works for the compiled Firefox (/usr/lib64/firefox) and the prebuilt one (/opt/firefox).
S=$(dirname "$0"); n=0
for F in /usr/lib64/firefox /opt/firefox; do
  [ -x "$F/firefox" ] || continue
  install -m644 "$S/glass.cfg" "$F/glass.cfg" && install -D -m644 "$S/glass-pref.js" "$F/defaults/pref/glass-pref.js" || exit 1
  ls "$F/glass.cfg" "$F/defaults/pref/glass-pref.js"; n=1
done
[ $n = 1 ] || { echo "No Firefox found."; exit 1; }
