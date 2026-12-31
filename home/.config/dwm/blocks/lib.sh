# Tokyo Night colours for the bar modules (status2d codes) and one helper
blue='#7aa2f7' purple='#bb9af7' cyan='#7dcfff' green='#9ece6a' yellow='#e0af68' red='#f7768e' dim='#565f89'
R=${XDG_RUNTIME_DIR:-/run/user/$UID}
seg() { printf '^c%s^%b ^d^%s' "$1" "$2" "$3"; }   # colour, icon, text
