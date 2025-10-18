/* 参见 LICENSE 文件以获取版权和许可详情。 */

/* 外观设置 */
static const unsigned int borderpx  = 1;        /* 窗口边框像素大小 */
static const unsigned int snap      = 32;       /* 窗口吸附像素距离 */
static const int showbar            = 1;        /* 0 表示不显示状态栏 */
static const int topbar             = 1;        /* 0 表示状态栏在底部 */
static const char *fonts[]          = { "monospace:size=16" }; /* 状态栏字体 */
static const char dmenufont[]       = "monospace:size=16";    /* dmenu 字体 */
/* 颜色定义 */
static const char col_gray1[]       = "#222222";
static const char col_gray2[]       = "#444444";
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#ffffff";
static const char col_cyan[]        = "#37474F";
static const char col_border[]      = "#72bfff";
// 005577
static const unsigned int baralpha = 0xd0;
static const unsigned int borderalpha = OPAQUE;

/* 颜色方案 */
static const char *colors[][3]      = {
	/*               前景色      背景色      边框色   */
	[SchemeNorm] = { col_gray3, col_gray1, col_border }, /* 普通状态 */
	[SchemeSel]  = { col_gray4, col_cyan,  col_border  }, /* 选中状态 */
};

static const unsigned int alphas[][3]      = {
    /*               fg      bg        border*/
    [SchemeNorm] = { OPAQUE, baralpha, borderalpha },
	[SchemeSel]  = { OPAQUE, baralpha, borderalpha },
};

/* 工作区标签 */
static const char *tags[] = { "1", "2", "3" };

/* 窗口规则 */
static const Rule rules[] = {
	/* xprop(1) 命令可查看窗口属性：
	 *	WM_CLASS(STRING) = 实例名, 类名
	 *	WM_NAME(STRING) = 窗口标题
	 */
	/* 类名       实例名     标题       标签掩码       是否浮动     显示器 */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 }, /* Gimp 默认浮动 */
	{ "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 }, /* Firefox 默认在第9个工作区 */
};

/* 布局设置 */
static const float mfact     = 0.55; /* 主窗口区域占比 [0.05..0.95] */
static const int nmaster     = 1;    /* 主窗口区域的窗口数量 */
static const int resizehints = 1;    /* 1 表示在调整大小时遵循窗口大小提示 */
static const int lockfullscreen = 1; /* 1 表示强制焦点在全屏窗口上 */
static const int refreshrate = 120;  /* 窗口移动/调整大小时的刷新率(每秒) */

/* 布局定义 */
static const Layout layouts[] = {
	/* 符号       布局函数 */
	{ "[]=",      tile },    /* 第一个为默认布局(平铺) */
	{ "><>",      NULL },    /* 无布局函数表示浮动布局 */
	{ "[M]",      monocle }, /*  monocle(单窗口)布局 */
};

/* 按键定义 */
#define MODKEY Mod4Mask
/*
mod1 Alt
mod2 NumLock
mod4 Win(Super)
*/

/* 工作区快捷键宏定义 */
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	/* MOD + 数字键：切换到指定工作区 */ \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	/* MOD + Ctrl + 数字键：切换显示/隐藏指定工作区 */ \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	/* MOD + Shift + 数字键：将当前窗口移动到指定工作区 */ \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} }, \
	/* MOD + Ctrl + Shift + 数字键：切换当前窗口是否在指定工作区 */

/* 用于以 dwm-5.0 之前的方式执行 shell 命令的辅助宏 */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* 命令定义 */
static char dmenumon[2] = "0"; /* dmenucmd 的组成部分，在 spawn() 中操作 */

/* dmenu 启动命令（应用启动器） */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, 
	"-nb", col_gray1, "-nf", col_gray3, "-sb", col_cyan, "-sf", col_gray4, NULL };
	
static const char *termcmd[]  = { "st", NULL }; /* 终端启动命令 */

/* 快捷键列表 */
static const Key keys[] = {
	/* 修饰键组合                   按键        功能            参数 */
	{ MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } }, /* MOD + p：启动 dmenu */
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } },  /* MOD + Shift + 回车：启动终端 */
	{ MODKEY,                       XK_b,      togglebar,      {0} },              /* MOD + b：显示/隐藏状态栏 */
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },       /* MOD + j：焦点切换到下一个窗口 */
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },       /* MOD + k：焦点切换到上一个窗口 */
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },       /* MOD + i：增加主窗口数量 */
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },       /* MOD + d：减少主窗口数量 */
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },     /* MOD + h：减少主窗口区域占比 */
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },     /* MOD + l：增加主窗口区域占比 */
	{ MODKEY,                       XK_Return, zoom,           {0} },              /* MOD + 回车：将当前窗口设为主窗口 */
	{ MODKEY,                       XK_Tab,    view,           {0} },              /* MOD + Tab：切换到上一个工作区 */
	{ MODKEY|ShiftMask,             XK_c,      killclient,     {0} },              /* MOD + Shift + c：关闭当前窗口 */
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} }, /* MOD + t：切换到平铺布局 */
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[1]} }, /* MOD + f：切换到浮动布局 */
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} }, /* MOD + m：切换到单窗口布局 */
	{ MODKEY,                       XK_space,  setlayout,      {0} },              /* MOD + 空格：循环切换布局 */
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },              /* MOD + Shift + 空格：切换窗口浮动状态 */
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },      /* MOD + 0：显示所有工作区 */
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },      /* MOD + Shift + 0：将窗口标记到所有工作区 */
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },       /* MOD + ,：切换到上一个显示器 */
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },       /* MOD + .：切换到下一个显示器 */
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },       /* MOD + Shift + ,：将窗口移动到上一个显示器 */
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },       /* MOD + Shift + .：将窗口移动到下一个显示器 */
	/* 工作区快捷键（由 TAGKEYS 宏生成） */
	TAGKEYS(                        XK_1,                      0)  /* 工作区 1 快捷键 */
	TAGKEYS(                        XK_2,                      1)  /* 工作区 2 快捷键 */
	TAGKEYS(                        XK_3,                      2)  /* 工作区 3 快捷键 */
	TAGKEYS(                        XK_4,                      3)  /* 工作区 4 快捷键 */
	TAGKEYS(                        XK_5,                      4)  /* 工作区 5 快捷键 */
	TAGKEYS(                        XK_6,                      5)  /* 工作区 6 快捷键 */
	TAGKEYS(                        XK_7,                      6)  /* 工作区 7 快捷键 */
	TAGKEYS(                        XK_8,                      7)  /* 工作区 8 快捷键 */
	TAGKEYS(                        XK_9,                      8)  /* 工作区 9 快捷键 */
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },              /* MOD + Shift + q：退出 dwm */
};

/* 鼠标按钮定义 */
/* 点击区域可以是：ClkTagBar(标签栏)、ClkLtSymbol(布局符号)、ClkStatusText(状态文本)、
   ClkWinTitle(窗口标题)、ClkClientWin(客户端窗口)、ClkRootWin(根窗口) */
static const Button buttons[] = {
	/* 点击区域            事件掩码      鼠标按钮        功能            参数 */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },          /* 点击布局符号：循环切换布局 */
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} }, /* 右键点击布局符号：切换到单窗口布局 */
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },          /* 中键点击窗口标题：将窗口设为主窗口 */
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },    /* 中键点击状态栏：启动终端 */
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },          /* MOD + 左键拖动：移动窗口 */
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },          /* MOD + 中键：切换浮动状态 */
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },          /* MOD + 右键：调整窗口大小 */
	{ ClkTagBar,            0,              Button1,        view,           {0} },          /* 左键点击标签：切换到该工作区 */
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },          /* 右键点击标签：显示/隐藏该工作区 */
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },          /* MOD + 左键点击标签：将当前窗口移动到该工作区 */
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },          /* MOD + 右键点击标签：切换当前窗口是否在该工作区 */
};
