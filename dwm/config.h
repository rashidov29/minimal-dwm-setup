static const int refreshrate        = 60;
static const int showbar            = 1;
static const int topbar             = 0;
static const int vertpad            = 8;
static const int sidepad            = 32;

static const char *fonts[]          = { "Cozette Vector:pixelsize=16" };
static const char dmenufont[]       = "Cozette Vector:pixelsize=16";

static const char col_bg[]          = "#000000";
static const char col_title_norm[]  = "#17231d";
static const char col_sel_bg[]      = "#9fc08c";
static const char col_sel_fg[]      = "#0e1613";
static const char col_border[]      = "#30443a";
static const char col_sel_border[]  = "#9fc08c";
static const char col_border_outer[]     = "#000000";
static const char col_border_inner[]     = "#30443a";
static const char col_sel_border_outer[] = "#000000";
static const char col_sel_border_inner[] = "#9fc08c";
static const char col_borderbar[]   = "#5c7068";
static const char col_sep[]         = "#5c7068";
static const char col_pas_fg[]      = "#82978a";
static const char col_fg[]          = "#dce5de";

static const char *colors[][3] = {
    [SchemeNorm]      = { col_fg,     col_bg,         col_border },
    [SchemeSel]       = { col_sel_fg, col_sel_bg,     col_sel_border },
    [SchemePas]       = { col_pas_fg, col_bg,         col_border },
    [SchemeTitle]     = { col_sel_fg, col_sel_bg,     col_sel_border },
    [SchemeTitleNorm] = { col_pas_fg, col_title_norm, col_border },
    [SchemeSep]       = { col_sep,    col_bg,         col_border },
};

static const char *tags[] = {
    "tty", "www", "src", "doc", "irc",
    "mus", "sys", "gfx", "tmp"
};

static const Rule rules[] = {
    /* class           instance  title  tags mask  isfloating  isterminal  noswallow  monitor */
    { "Gimp",          NULL,     NULL,  0,         1,          0,          0,         -1 },
    { "Firefox",       NULL,     NULL,  1 << 8,    0,          0,          0,         -1 },
    { "St",            NULL,     NULL,  0,         0,          1,          0,         -1 },
    { "st-256color",   NULL,     NULL,  0,         0,          1,          0,         -1 },
    { "XTerm",         NULL,     NULL,  0,         0,          1,          0,         -1 },
};

static const unsigned int borderpx = 4;
static const unsigned int outerborderpx = 3;
static const unsigned int innerborderpx = 1;
static const unsigned int snap = 32;
static const int swallowfloating = 0;
static const unsigned int gappx = 16;
static const unsigned int barborderpx = 1;

static const float mfact = 0.55;
static const int nmaster = 1;
static const int resizehints = 0;
static const int lockfullscreen = 1;

static const Layout layouts[] = {
    { "[]=", tile },
    { "><>", NULL },
    { "[M]", monocle },
};

#define MODKEY Mod4Mask

#define TAGKEYS(KEY,TAG) \
    { MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
    { MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

static char dmenumon[2] = "0";

static const char *dmenucmd[] = {
    "dmenu_run",
    "-b",
    "-m", dmenumon,
    "-fn", dmenufont,
    "-nb", col_bg,
    "-nf", col_fg,
    "-sb", col_sel_bg,
    "-sf", col_sel_fg,
    NULL
};

static const char *termcmd[] = {
    "st",
    NULL
};

static const char *xtermcmd[] = {
    "xterm",
    "-fa", "undefined medium",
    "-fs", "9",
    "-bg", "#0e1613",
    "-fg", "#dce5de",
    "-cr", "#9fc08c",
    "-geometry", "100x30",
    "-xrm", "XTerm*termName: xterm-256color",
    "-xrm", "XTerm*saveLines: 2000",
    "-xrm", "XTerm*scrollBar: false",
    "-xrm", "XTerm*rightScrollBar: false",
    "-xrm", "XTerm*bellIsUrgent: true",
    "-xrm", "XTerm*utf8: 1",
    "-xrm", "XTerm*locale: true",
    "-xrm", "XTerm*selectToClipboard: true",
    "-xrm", "XTerm*trimSelection: true",
    "-xrm", "XTerm*renderFont: true",
    "-xrm", "XTerm*antialias: true",
    "-xrm", "XTerm*cursorColor: #9fc08c",
    "-xrm", "XTerm*highlightColor: #30443a",
    "-xrm", "XTerm*highlightTextColor: #dce5de",
    "-xrm", "XTerm*pointerColorBackground: #0e1613",
    "-xrm", "XTerm*pointerColorForeground: #9fc08c",
    "-xrm", "XTerm*color0: #0e1613",
    "-xrm", "XTerm*color1: #d9603f",
    "-xrm", "XTerm*color2: #9fc08c",
    "-xrm", "XTerm*color3: #d7b45a",
    "-xrm", "XTerm*color4: #5fc9b0",
    "-xrm", "XTerm*color5: #8eaaa0",
    "-xrm", "XTerm*color6: #6b887b",
    "-xrm", "XTerm*color7: #dce5de",
    "-xrm", "XTerm*color8: #5c7068",
    "-xrm", "XTerm*color9: #df785c",
    "-xrm", "XTerm*color10: #abc89a",
    "-xrm", "XTerm*color11: #d98e5a",
    "-xrm", "XTerm*color12: #5fc9b0",
    "-xrm", "XTerm*color13: #e0c36a",
    "-xrm", "XTerm*color14: #8ed6c8",
    "-xrm", "XTerm*color15: #ffffff",
    "-xrm", "XTerm*colorBD: #ffffff",
    "-xrm", "XTerm*colorUL: #9fc08c",
    "-xrm", "XTerm*colorBDMode: true",
    "-xrm", "XTerm*colorULMode: true",
    "-xrm", "XTerm*selectToClipboard: true",
    "-xrm", "*VT100*translations: #override \n\
Ctrl Shift <Key>C: copy-selection(SELECT) \n\
Ctrl <Key>v: insert-selection(SELECT) \n\
Ctrl <Key>c: send-signal(INT) \n\
Ctrl Shift <Key>V: insert-selection(SELECT)",
    "-e", "mksh",
    NULL
};

static const char *browser[] = {
    "icecat",
    NULL
};

static const char *filemgr[] = {
    "xfe",
    NULL
};

static const char *chat[] = {
    "nixGL",
    "fluffychat",
    NULL
};

static const char *wallpaper[] = {
    "/bin/sh",
    "-c",
    "~/.wallpaper.sh &",
    NULL
};

static void
togglemonocle(const Arg *arg)
{
    if (selmon->lt[selmon->sellt]->arrange == monocle)
        setlayout(&(Arg){ .v = &layouts[0] });
    else
        setlayout(&(Arg){ .v = &layouts[2] });
}

#include "movestack.c"

static const Key keys[] = {
    { 0,                            XK_Print,  spawn,          SHCMD("$HOME/.local/bin/screenshot.sh") },
    { MODKEY,                       XK_d,      spawn,          {.v = dmenucmd} },
    { MODKEY,                       XK_w,      spawn,          {.v = browser} },
    { MODKEY,                       XK_n,      spawn,          {.v = filemgr} },
    { MODKEY,                       XK_e,      spawn,          {.v = chat} },
    { MODKEY,                       XK_t,      spawn,          {.v = termcmd} },
    { MODKEY,                       XK_Return, spawn,          {.v = termcmd} },
    { MODKEY,                       XK_z,      spawn,          {.v = wallpaper} },
    { MODKEY,                       XK_b,      togglebar,      {0} },
    { MODKEY,                       XK_j,      focusstack,     {.i = +1} },
    { MODKEY,                       XK_k,      focusstack,     {.i = -1} },
    { MODKEY,                       XK_i,      incnmaster,     {.i = +1} },
    { MODKEY,                       XK_u,      incnmaster,     {.i = -1} },
    { MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
    { MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
    { MODKEY|ShiftMask,             XK_j,      movestack,      {.i = +1} },
    { MODKEY|ShiftMask,             XK_k,      movestack,      {.i = -1} },
    { MODKEY|ShiftMask,             XK_h,      movemaster,     {.i = -1} },
    { MODKEY|ShiftMask,             XK_l,      movemaster,     {.i = +1} },
    { MODKEY|ShiftMask,             XK_Return, zoom,           {0} },
    { MODKEY,                       XK_Tab,    view,           {0} },
    { MODKEY,                       XK_q,      killclient,     {0} },
    { MODKEY|ShiftMask,             XK_t,      setlayout,      {.v = &layouts[0]} },
    { MODKEY,                       XK_f,      togglemonocle,  {0} },
    { MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
    { MODKEY,                       XK_space,  setlayout,      {0} },
    { MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
    { MODKEY,                       XK_0,      view,           {.ui = ~0} },
    { MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0} },
    { MODKEY,                       XK_comma,  focusmon,       {.i = -1} },
    { MODKEY,                       XK_period, focusmon,       {.i = +1} },
    { MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1} },
    { MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1} },
    { MODKEY,                       XK_minus,  setgaps,        {.i = -1} },
    { MODKEY,                       XK_equal,  setgaps,        {.i = +1} },
    { MODKEY|ShiftMask,             XK_equal,  setgaps,        {.i = 0} },

    { MODKEY,                       XK_1,      view,           {.ui = 1 << 0} },
    { MODKEY|ControlMask,           XK_1,      toggleview,     {.ui = 1 << 0} },
    { MODKEY|ShiftMask,             XK_1,      tag,            {.ui = 1 << 0} },
    { MODKEY|ControlMask|ShiftMask, XK_1,      toggletag,      {.ui = 1 << 0} },

    { MODKEY,                       XK_2,      view,           {.ui = 1 << 1} },
    { MODKEY|ControlMask,           XK_2,      toggleview,     {.ui = 1 << 1} },
    { MODKEY|ShiftMask,             XK_2,      tag,            {.ui = 1 << 1} },
    { MODKEY|ControlMask|ShiftMask, XK_2,      toggletag,      {.ui = 1 << 1} },

    { MODKEY,                       XK_3,      view,           {.ui = 1 << 2} },
    { MODKEY|ControlMask,           XK_3,      toggleview,     {.ui = 1 << 2} },
    { MODKEY|ShiftMask,             XK_3,      tag,            {.ui = 1 << 2} },
    { MODKEY|ControlMask|ShiftMask, XK_3,      toggletag,      {.ui = 1 << 2} },

    { MODKEY,                       XK_4,      view,           {.ui = 1 << 3} },
    { MODKEY|ControlMask,           XK_4,      toggleview,     {.ui = 1 << 3} },
    { MODKEY|ShiftMask,             XK_4,      tag,            {.ui = 1 << 3} },
    { MODKEY|ControlMask|ShiftMask, XK_4,      toggletag,      {.ui = 1 << 3} },

    { MODKEY,                       XK_5,      view,           {.ui = 1 << 4} },
    { MODKEY|ControlMask,           XK_5,      toggleview,     {.ui = 1 << 4} },
    { MODKEY|ShiftMask,             XK_5,      tag,            {.ui = 1 << 4} },
    { MODKEY|ControlMask|ShiftMask, XK_5,      toggletag,      {.ui = 1 << 4} },

    { MODKEY,                       XK_6,      view,           {.ui = 1 << 5} },
    { MODKEY|ControlMask,           XK_6,      toggleview,     {.ui = 1 << 5} },
    { MODKEY|ShiftMask,             XK_6,      tag,            {.ui = 1 << 5} },
    { MODKEY|ControlMask|ShiftMask, XK_6,      toggletag,      {.ui = 1 << 5} },

    { MODKEY,                       XK_7,      view,           {.ui = 1 << 6} },
    { MODKEY|ControlMask,           XK_7,      toggleview,     {.ui = 1 << 6} },
    { MODKEY|ShiftMask,             XK_7,      tag,            {.ui = 1 << 6} },
    { MODKEY|ControlMask|ShiftMask, XK_7,      toggletag,      {.ui = 1 << 6} },

    { MODKEY,                       XK_8,      view,           {.ui = 1 << 7} },
    { MODKEY|ControlMask,           XK_8,      toggleview,     {.ui = 1 << 7} },
    { MODKEY|ShiftMask,             XK_8,      tag,            {.ui = 1 << 7} },
    { MODKEY|ControlMask|ShiftMask, XK_8,      toggletag,      {.ui = 1 << 7} },

    { MODKEY,                       XK_9,      view,           {.ui = 1 << 8} },
    { MODKEY|ControlMask,           XK_9,      toggleview,     {.ui = 1 << 8} },
    { MODKEY|ShiftMask,             XK_9,      tag,            {.ui = 1 << 8} },
    { MODKEY|ControlMask|ShiftMask, XK_9,      toggletag,      {.ui = 1 << 8} },

    { MODKEY|ShiftMask,             XK_e,      quit,           {0} },
};

static const Button buttons[] = {
    { ClkLtSymbol,   0,      Button1, setlayout,      {0} },
    { ClkLtSymbol,   0,      Button3, setlayout,      {.v = &layouts[2]} },
    { ClkWinTitle,   0,      Button2, zoom,           {0} },
    { ClkStatusText, 0,      Button2, spawn,          {.v = termcmd} },
    { ClkClientWin,  MODKEY, Button1, movemouse,      {0} },
    { ClkClientWin,  MODKEY, Button2, togglefloating, {0} },
    { ClkClientWin,  MODKEY, Button3, resizemouse,    {0} },
    { ClkTagBar,     0,      Button1, view,           {0} },
    { ClkTagBar,     0,      Button3, toggleview,     {0} },
    { ClkTagBar,     MODKEY, Button1, tag,            {0} },
    { ClkTagBar,     MODKEY, Button3, toggletag,      {0} },
};
