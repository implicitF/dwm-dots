/* The bar's modules: scripts in ~/.config/dwm/blocks. The first byte (1..7) tells dwm which one was
 * clicked; the same number is the signal: pkill -RTMIN+4 -x dwmblocks refreshes the volume at once. */
static const Block blocks[] = {
	{"\x07", "$HOME/.config/dwm/blocks/keys", 1, 7},
	/* id       command                                    every (s, 0 = only by signal)   signal */
	{"\x01", "$HOME/.config/dwm/blocks/system", 5, 1},
	{"\x02", "$HOME/.config/dwm/blocks/network", 5, 2},
	{"\x03", "$HOME/.config/dwm/blocks/brightness", 0, 3},
	{"\x04", "$HOME/.config/dwm/blocks/volume", 0, 4},
	{"\x05", "$HOME/.config/dwm/blocks/battery", 20, 5},
	{"\x06", "$HOME/.config/dwm/blocks/clock", 5, 6},
};

static char delim[] = "  ";
static unsigned int delimLen = 5;
