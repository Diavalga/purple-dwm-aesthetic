/* See LICENSE file for copyright and license details. */

#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 2;        /* [BOLEH DIUBAH: tebal border jendela] */
static const unsigned int gappx     = 10;       /* [BOLEH DIUBAH: jarak/gap antar jendela] */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int vertpad            = 10;       /* [BOLEH DIUBAH: jarak bar dari atas layar] */
static const int sidepad            = 12;       /* [BOLEH DIUBAH: jarak bar dari kiri/kanan] */
static const int pill_gap           = 6;        /* [BOLEH DIUBAH: jarak antar blok pill di bar] */
static const char *fonts[]          = {
	"JetBrainsMono Nerd Font:size=11:antialias=true:autohint=true",
	"Noto Color Emoji:size=10"
};
static const char dmenufont[]       = "JetBrainsMono Nerd Font:size=11";


static const char col_base[]        = "#000000"; /* latar bar (transparan lewat alpha) */
static const char col_pill[]        = "#1e1233"; /* latar blok pill tidak aktif */
static const char col_surface[]     = "#2a1a47"; /* border tidak aktif & pill judul */
static const char col_text[]        = "#a896c9"; /* teks & ikon tag tidak aktif */
static const char col_purple[]      = "#7b2cbf"; /* latar tag aktif (ungu kontras) */
static const char col_accent[]      = "#9d4edd"; /* border window aktif */
static const char col_bright[]      = "#f0e6ff"; /* teks & ikon tag aktif */

static const unsigned int baralpha    = 0x00;    /* 0x00 = latar bar transparan penuh */
static const unsigned int borderalpha = OPAQUE;

static const char *colors[][3]      = {
	/*                fg          bg           border   */
	[SchemeNorm]  = { col_text,   col_base,    col_surface },
	[SchemeSel]   = { col_bright, col_purple,  col_accent  },
	[SchemePill]  = { col_text,   col_pill,    col_surface },
	[SchemeTitle] = { col_bright, col_surface, col_accent  },
};

static const unsigned int alphas[][3] = {
	/*                fg      bg        border     */
	[SchemeNorm]  = { OPAQUE, baralpha, borderalpha },
	[SchemeSel]   = { OPAQUE, OPAQUE,   borderalpha },
	[SchemePill]  = { OPAQUE, OPAQUE,   borderalpha },
	[SchemeTitle] = { OPAQUE, OPAQUE,   borderalpha },
};

/* === IKON TAG BULAT NERD FONT (BOLEH DIUBAH) === */
static const char *tags[] = { "󰆍", "󰖟", "", "󰉋", "󰎆", "󰭹", "󰕧", "󰒓", "󰄛" }; 

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   monitor */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 },
	{ "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 0 = tidak ada celah aneh di window tiled (st, dll.) */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "",      tile },    /* first entry is default */
	{ "",      NULL },    /* no layout function means floating behavior */
	{ "",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *termcmd[]  = { "st", NULL };
static const char *dmenucmd[] = { "rofi", "-show", "drun", NULL };
static const char *rofiwincmd[] = { "rofi", "-show", "window", NULL };
static const char *filemanager[] = { "pcmanfm", NULL };
static const char *clipcmd[] = { "clipmenu", NULL };

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_v,      spawn,          {.v = clipcmd } },
	{ MODKEY,                       XK_e,      spawn,          {.v = filemanager } },
	{ MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY|ShiftMask,             XK_w,      spawn,          {.v = rofiwincmd } },
	{ MODKEY|ShiftMask,             XK_e,      spawn,          SHCMD("~/.config/rofi/powermenu.sh") },
	{ MODKEY,                       XK_t,      spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_Return, zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY|ShiftMask,             XK_c,      killclient,     {0} },
	{ MODKEY|ShiftMask,             XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	
  TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)

  /* tombol fungsi */
	{ 0,                            XK_F1,     spawn,          SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle") },
	{ 0,                            XK_F2,     spawn,          SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-") },
	{ 0,                            XK_F3,     spawn,          SHCMD("wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 5%+") },
	{ 0,                            XK_F4,     spawn,          SHCMD("brightnessctl set 5%-") },
	{ 0,                            XK_F5,     spawn,          SHCMD("brightnessctl set 5%+") },
	{ 0,                            XK_F8,     spawn,          SHCMD("xrandr --output HDMI-A-0 --auto --same-as eDP") },
  { 0,                            XK_F11,    spawn,          SHCMD("rm -f /tmp/ss.png; scrot -s /tmp/ss.png && xclip -selection clipboard -t image/png -i /tmp/ss.png") },
	{ 0,                            XF86XK_AudioMute,          spawn, SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle") },
	{ 0,                            XF86XK_AudioLowerVolume,   spawn, SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-") },
	{ 0,                            XF86XK_AudioRaiseVolume,   spawn, SHCMD("wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 5%+") },
	{ 0,                            XF86XK_MonBrightnessDown,  spawn, SHCMD("brightnessctl set 5%-") },
	{ 0,                            XF86XK_MonBrightnessUp,    spawn, SHCMD("brightnessctl set 5%+") },
  { MODKEY|ShiftMask,             XK_s,      spawn,          SHCMD("rm -f /tmp/ss.png; scrot -s /tmp/ss.png && xclip -selection clipboard -t image/png -i /tmp/ss.png") },
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },

};

static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
