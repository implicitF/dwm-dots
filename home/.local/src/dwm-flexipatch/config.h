/* dwm on the T14: Tokyo Night. dwm-flexipatch; the patches are chosen in patches.h.
 * Every key is listed in ~/.config/dwm/README.md. Build and install: ~/.config/dwm/bin/rebuild */
#include <X11/XF86keysym.h>

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }
#define CMD(...) { .v = (const char*[]){ __VA_ARGS__, NULL } }
static const unsigned int borderpx = 2;
static const unsigned int snap = 24;
static const int swallowfloating = 0;
static const unsigned int gappih = 10;
static const unsigned int gappiv = 10;
static const unsigned int gappoh = 10;
static const unsigned int gappov = 10;
static const int smartgaps_fact = 1;
static const int showbar = 1;
static const int topbar = 1;
static const int bar_height = 34;
static const int vertpad = 10;
static const int sidepad = 10;
static const int statusmon = 'A';
static const unsigned int systrayspacing = 6;
static const int showsystray = 1;
static int tagindicatortype = INDICATOR_NONE;
static int tiledindicatortype = INDICATOR_NONE;
static int floatindicatortype = INDICATOR_NONE;
static const char buttonbar[] = "\uf30d";   /* the launcher button: Gentoo logo */
static const char *fonts[] = { "JetBrains Mono:size=10:weight=medium", "Symbols Nerd Font:size=11", "Noto Sans CJK JP:size=10" };
static char c000000[] = "#000000";
static char normfgcolor[] = "#c0caf5";
static char normbgcolor[] = "#1a1b26";
static char normbordercolor[] = "#292e42";
static char normfloatcolor[] = "#292e42";
static char selfgcolor[] = "#1a1b26";
static char selbgcolor[] = "#7aa2f7";
static char selbordercolor[] = "#7aa2f7";
static char selfloatcolor[] = "#bb9af7";
static char titlenormfgcolor[] = "#565f89";
static char titlenormbgcolor[] = "#1a1b26";
static char titlenormbordercolor[] = "#292e42";
static char titlenormfloatcolor[] = "#292e42";
static char titleselfgcolor[] = "#c0caf5";
static char titleselbgcolor[] = "#1a1b26";
static char titleselbordercolor[] = "#7aa2f7";
static char titleselfloatcolor[] = "#7aa2f7";
static char tagsnormfgcolor[] = "#565f89";
static char tagsnormbgcolor[] = "#1a1b26";
static char tagsnormbordercolor[] = "#292e42";
static char tagsnormfloatcolor[] = "#292e42";
static char tagsselfgcolor[] = "#1a1b26";
static char tagsselbgcolor[] = "#7aa2f7";
static char tagsselbordercolor[] = "#7aa2f7";
static char tagsselfloatcolor[] = "#7aa2f7";
static char hidnormfgcolor[] = "#565f89";
static char hidselfgcolor[] = "#7aa2f7";   /* only the launcher button uses this one */
static char hidnormbgcolor[] = "#1a1b26";
static char hidselbgcolor[] = "#1a1b26";
static char urgfgcolor[] = "#f7768e";
static char urgbgcolor[] = "#1a1b26";
static char urgbordercolor[] = "#f7768e";
static char urgfloatcolor[] = "#f7768e";
static char *colors[][ColCount] = {
 [SchemeNorm] = { normfgcolor, normbgcolor, normbordercolor, normfloatcolor },
 [SchemeSel] = { selfgcolor, selbgcolor, selbordercolor, selfloatcolor },
 [SchemeTitleNorm] = { titlenormfgcolor, titlenormbgcolor, titlenormbordercolor, titlenormfloatcolor },
 [SchemeTitleSel] = { titleselfgcolor, titleselbgcolor, titleselbordercolor, titleselfloatcolor },
 [SchemeTagsNorm] = { tagsnormfgcolor, tagsnormbgcolor, tagsnormbordercolor, tagsnormfloatcolor },
 [SchemeTagsSel] = { tagsselfgcolor, tagsselbgcolor, tagsselbordercolor, tagsselfloatcolor },
 [SchemeHidNorm] = { hidnormfgcolor, hidnormbgcolor, c000000, c000000 },
 [SchemeHidSel] = { hidselfgcolor, hidselbgcolor, c000000, c000000 },
 [SchemeUrg] = { urgfgcolor, urgbgcolor, urgbordercolor, urgfloatcolor },
};
const char *spcmd1[] = {"st", "-n", "spterm", "-g", "110x30", NULL };
static Sp scratchpads[] = {
   {"spterm", spcmd1},
};
static char *tagicons[][NUMTAGS] =
{
 [DEFAULT_TAGS] = { "一", "二", "三", "四", "五", "六", "七", "八", "九" },
 [ALTERNATIVE_TAGS] = { "A", "B", "C", "D", "E", "F", "G", "H", "I" },
 [ALT_TAGS_DECORATION] = { "<1>", "<2>", "<3>", "<4>", "<5>", "<6>", "<7>", "<8>", "<9>" },
};
static const Rule rules[] = {
 RULE(.wintype = WTYPE "DIALOG", .isfloating = 1, .iscentered = 1)
 RULE(.wintype = WTYPE "UTILITY", .isfloating = 1)
 RULE(.wintype = WTYPE "TOOLBAR", .isfloating = 1)
 RULE(.wintype = WTYPE "SPLASH", .isfloating = 1)
 /* swallow: a program started from a terminal takes the terminal's place while it runs */
 RULE(.class = "st-256color", .isterminal = 1)
 RULE(.instance = "st-float", .isfloating = 1, .iscentered = 1)
 RULE(.instance = "spterm", .tags = SPTAG(0), .isfloating = 1, .iscentered = 1)
 RULE(.class = "pavucontrol", .isfloating = 1, .iscentered = 1)
 RULE(.class = "Blueman-manager", .isfloating = 1, .iscentered = 1)
 RULE(.class = "Nm-connection-editor", .isfloating = 1, .iscentered = 1)
 RULE(.class = "Polkit-gnome-authentication-agent-1", .isfloating = 1, .iscentered = 1)
 RULE(.title = "Picture-in-Picture", .tags = 0, .isfloating = 1)
 RULE(.title = "Event Tester", .noswallow = 1)
};
static const BarRule barrules[] = {
 { -1, 0, BAR_ALIGN_LEFT, width_stbutton, draw_stbutton, click_stbutton, NULL, "launcher" },
 { -1, 0, BAR_ALIGN_LEFT, width_tags, draw_tags, click_tags, hover_tags, "tags" },
 { 0, 0, BAR_ALIGN_RIGHT, width_systray, draw_systray, click_systray, NULL, "systray" },
 { -1, 0, BAR_ALIGN_LEFT, width_ltsymbol, draw_ltsymbol, click_ltsymbol, NULL, "layout" },
 { statusmon, 0, BAR_ALIGN_RIGHT, width_status2d, draw_status2d, click_statuscmd, NULL, "status2d" },
 { -1, 0, BAR_ALIGN_NONE, width_wintitle, draw_wintitle, click_wintitle, NULL, "wintitle" },
};
static const float mfact = 0.55;
static const int nmaster = 1;
static const int resizehints = 0;
static const int lockfullscreen = 1;
static const int refreshrate = 60;
static const Layout layouts[] = {
 {  "[]=", tile },
 { "><>", NULL },
 { "[M]", monocle },
};
#define MODKEY Mod4Mask   /* Super */
#define DO(what) { .v = (const char*[]){ "/bin/sh", "-c", "exec \"$HOME/.config/dwm/bin/\"" what, NULL } }
#define TAGKEYS(KEY,TAG) { MODKEY, KEY, view, {.ui = 1 << TAG} }, { MODKEY|ControlMask, KEY, toggleview, {.ui = 1 << TAG} }, { MODKEY|ShiftMask, KEY, tag, {.ui = 1 << TAG} }, { MODKEY|ControlMask|ShiftMask, KEY, toggletag, {.ui = 1 << TAG} },
static char dmenumon[8];
static const char *dmenucmd[] = { "dmenu_run", "-i", "-m", dmenumon, "-p", "run", NULL };
static const char *termcmd[] = { "st", NULL };
/* a click on a bar module: the number is the module's signal in dwmblocks/blocks.h */
static const StatusCmd statuscmds[] = {
	{ "exec $HOME/.config/dwm/bin/click system", 1 },
	{ "exec $HOME/.config/dwm/bin/click network", 2 },
	{ "exec $HOME/.config/dwm/bin/click brightness", 3 },
	{ "exec $HOME/.config/dwm/bin/click volume", 4 },
	{ "exec $HOME/.config/dwm/bin/click battery", 5 },
	{ "exec $HOME/.config/dwm/bin/click clock", 6 },
	{ "exec $HOME/.config/dwm/bin/keys", 7 },
};
static const char *statuscmd[] = { "/bin/sh", "-c", NULL, NULL };
static const Key keys[] = {
	/* programs */
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_d,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_space,  spawn,          DO("launcher") },
	{ MODKEY,                       XK_grave,  togglescratch,  {.ui = 0 } },
	{ MODKEY|ShiftMask,             XK_w,      spawn,          DO("wallpaper menu") },
	{ MODKEY|ShiftMask,             XK_a,      spawn,          DO("wallpaper toggle") },
	{ MODKEY,                       XK_bracketright, spawn,    DO("wallpaper next") },
	{ MODKEY,                       XK_bracketleft,  spawn,    DO("wallpaper prev") },
	{ MODKEY,                       XK_w,      spawn,          SHCMD("exec firefox") },
	{ MODKEY,                       XK_e,      spawn,          SHCMD("exec thunar") },
	{ MODKEY,                       XK_a,      spawn,          DO("apps") },
	{ MODKEY,                       XK_y,      spawn,          DO("apps files") },
	{ MODKEY,                       XK_c,      spawn,          DO("apps music") },
	{ MODKEY,                       XK_n,      spawn,          DO("click network") },
	{ MODKEY,                       XK_x,      spawn,          DO("powermenu") },
	{ MODKEY,                       XK_p,      spawn,          DO("powermode menu") },
	{ MODKEY,                       XK_v,      spawn,          DO("clip") },
	{ MODKEY|ShiftMask,             XK_n,      spawn,          DO("nightlight") },
	{ MODKEY|ShiftMask,             XK_m,      spawn,          SHCMD("exec dunstctl history-pop") },
	{ MODKEY,                       XK_F1,     spawn,          DO("keys") },
	{ MODKEY|ControlMask,           XK_l,      spawn,          SHCMD("loginctl lock-session") },
	{ 0,                            XK_Print,  spawn,          DO("shot screen") },
	{ ShiftMask,                    XK_Print,  spawn,          DO("shot area") },
	{ MODKEY|ShiftMask,             XK_s,      spawn,          DO("shot area") },
	/* laptop keys */
	{ 0, XF86XK_AudioRaiseVolume,              spawn,          DO("volume up") },
	{ 0, XF86XK_AudioLowerVolume,              spawn,          DO("volume down") },
	{ 0, XF86XK_AudioMute,                     spawn,          DO("volume mute") },
	{ 0, XF86XK_AudioMicMute,                  spawn,          DO("volume mic") },
	{ 0, XF86XK_MonBrightnessUp,               spawn,          DO("brightness up") },
	{ 0, XF86XK_MonBrightnessDown,             spawn,          DO("brightness down") },
	{ 0, XF86XK_AudioPlay,                     spawn,          DO("media toggle") },
	{ 0, XF86XK_AudioNext,                     spawn,          DO("media next") },
	{ 0, XF86XK_AudioPrev,                     spawn,          DO("media prev") },
	/* windows */
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY,                       XK_f,      togglefullscreen, {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_Down,   focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_Up,     focusstack,     {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_j,      movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,      movestack,      {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_Down,   movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Up,     movestack,      {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_Return, zoom,           {0} },
	/* layout */
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_Left,   setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_Right,  setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_i,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY|ShiftMask,             XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_g,      togglegaps,     {0} },
	{ MODKEY,                       XK_minus,  incrgaps,       {.i = -2 } },
	{ MODKEY,                       XK_equal,  incrgaps,       {.i = +2 } },
	/* workspaces and screens */
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~SPTAGMASK } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~SPTAGMASK } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(XK_1, 0) TAGKEYS(XK_2, 1) TAGKEYS(XK_3, 2) TAGKEYS(XK_4, 3) TAGKEYS(XK_5, 4)
	TAGKEYS(XK_6, 5) TAGKEYS(XK_7, 6) TAGKEYS(XK_8, 7) TAGKEYS(XK_9, 8)
	/* dwm itself */
	{ MODKEY|ControlMask,           XK_r,      quit,           {1} },   /* restart, windows stay */
	{ MODKEY|ShiftMask,             XK_e,      quit,           {0} },   /* log out */
};
static const Button buttons[] = {
 { ClkButton, 0, Button1, spawn, DO("launcher") },
 { ClkButton, 0, Button3, spawn, DO("apps") },
 { ClkLtSymbol, 0, Button1, setlayout, {0} },
 { ClkLtSymbol, 0, Button3, setlayout, {.v = &layouts[2]} },
 { ClkWinTitle, 0, Button2, zoom, {0} },
 { ClkStatusText, 0, Button1, spawn, {.v = statuscmd } },
 { ClkStatusText, 0, Button2, spawn, {.v = statuscmd } },
 { ClkStatusText, 0, Button3, spawn, {.v = statuscmd } },
 { ClkStatusText, 0, Button4, spawn, {.v = statuscmd } },
 { ClkStatusText, 0, Button5, spawn, {.v = statuscmd } },
 { ClkClientWin, MODKEY, Button1, movemouse, {0} },
 { ClkClientWin, MODKEY, Button2, togglefloating, {0} },
 { ClkClientWin, MODKEY, Button3, resizemouse, {0} },
 { ClkTagBar, 0, Button1, view, {0} },
 { ClkTagBar, 0, Button3, toggleview, {0} },
 { ClkTagBar, MODKEY, Button1, tag, {0} },
 { ClkTagBar, MODKEY, Button3, toggletag, {0} },
};

