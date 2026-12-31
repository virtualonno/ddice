/*
 * Boot logos and resource preload; the multilingual disc starts the language
 * selector before the opening movie, and runs in PAL even with the North America marker.
 */
#include "dd/state.h"
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libcd.h>
#include <libsnd.h>

#include "dd/paths.h"
#include "dd/timing.h"
#include "dd/tim_slots.h"
#include "dd/movie.h"
#include "dd/hud.h"
#if DD_HAS_THQ_512_INTRO
#include "dd/cd.h"
#endif

#if DD_HAS_SCE_SPLASH
/* This boot unit owns the TOC; only cd.c needs the game state. */
CdlLOC toc[100];
#endif

static char seq_table[SS_SEQ_TABSIZ * 0 * 0];

static void exit_boot(void);
static void snd_reset(void);
void snd_init(void);
#if DD_HAS_MULTI_LANGUAGE
void load_boot_graphics(void);
void load_boot_sound(void);
void show_e32(u_long *addr);

/*
 * Shared boot display and input storage laid out between the font sprite
 * and controller buffers: packet arenas, ordering tables, and world coordinate.
 */
SVECTOR world_angles;
PACKET packets[2][120000];
GsOT_TAG ordering_tags[2][1024];
GsOT ordering_tables[2];
struct DISPLAY_STATE display_state;
int health_pending[5];
GsSPRITE boot_font;
GsCOORDINATE2 resource_world;
u_char pad_input0[34], pad_input1[34];
#endif
void show_boot_splash(u_long *addr);
static void show_alea(u_long *addr);
void show_gcsp(u_long *addr);

static inline void boot_set_video_mode(void)
{
#if DD_VIDEO_PAL
	SetVideoMode(MODE_PAL);
#endif
}

static inline void boot_init_pad(void)
{
#if DD_HAS_MULTI_LANGUAGE
	InitPAD(pad_input0, 34, pad_input1, 34);
	StartPAD();
#endif
}

static inline void boot_load_and_show_logos(void)
{
#if DD_HAS_MULTI_LANGUAGE
	show_boot_splash((u_long *)BOOT_WARNING_ADDR);
	load_boot_graphics();
	show_alea((u_long *)BOOT_SPLASH_STAGE_ADDR);
	load_boot_sound();
	VSync(3);
#elif DD_HAS_SCE_SPLASH
	show_boot_splash((u_long *)BOOT_SPLASH_STAGE_ADDR);
	load_all();
	show_alea((u_long *)BOOT_SPLASH_STAGE_ADDR);
#else
	show_alea((u_long *)BOOT_SPLASH_STAGE_ADDR);
	load_all();
#endif
}

static inline void boot_show_post_audio_splash(void)
{
#if DD_HAS_MULTI_LANGUAGE
	show_e32((u_long *)BOOT_SPLASH_STAGE_ADDR);
#endif
}

int main(void)
{
	boot_set_video_mode();
	ResetCallback();
	boot_init_pad();
	VSync(3);
	cd_init();
	cd_check_toc();
	snd_reset();
	boot_load_and_show_logos();
	snd_init();
	boot_show_post_audio_splash();
	PadInit(0);
	exit_boot();
}

static void exit_boot(void)
{
	SsEnd();
	SsQuit();
	PadStop();
	ResetGraph(3);
	StopCallback();
	VSync(3);
	patch();
	LoadExec(DD_BOOT_NEXT, 0x801ffff8, 0x8000);
}

static void snd_reset(void)
{
	SsInit();
	SsStart();
	SsSetMVol(0, 0);
	SsEnd();
	SsQuit();
}

void snd_init(void)
{
	SsInit();
	SsVabOpenHead((u_char *)SPU_VAB_HEAD_ADDR, 0);
	SsVabTransBody((u_char *)SPU_VAB_BODY_STAGE_ADDR, 0);
	SsVabTransCompleted(SS_WAIT_COMPLETED);
	SsSetTableSize(seq_table, 0, 0);
	SsSetTickMode(SS_TICK240);
	SsStart();
	SsSetMVol(127, 127);
	SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
	SsSetSerialAttr(SS_SERIAL_A, SS_REV, SS_SOFF);
	cd_set_vol(100);
}

#if DD_HAS_MULTI_LANGUAGE
void show_e32(u_long *addr)
{
	DISPENV disp;
	GsIMAGE tim;
	RECT rect = {25, 108, 270, 40};
	RECT clr = {0, 0, 640, 240};

	load_file("\\TIM\\E32.TIM;1", addr);
	SetDefDispEnv(&disp, 0, 0, 320, 256);
	SetDispMask(0);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	PutDispEnv(&disp);
	VSync(4);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	GsGetTimInfo(addr + 1, &tim);
	LoadImage(&rect, tim.pixel);
	PutDispEnv(&disp);
	DrawSync(0);
	VSync(4);
	SetDispMask(1);
}
#endif

void show_boot_splash(u_long *addr)
{
	DISPENV disp;
	GsIMAGE tim;
	RECT rect = DD_BOOT_SPLASH_RECT;
	RECT clr = {0, 0, 640, 240};

	load_file(DD_BOOT_SPLASH_PATH, addr);
	ResetGraph(0);
	SetGraphDebug(0);
	SetDefDispEnv(&disp, 0, 0, 960, DD_BOOT_SPLASH_H);
#if DD_HAS_MULTI_LANGUAGE
	setRECT(&disp.screen, 0, 24, 0, 255);
#endif
	SetDispMask(0);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	PutDispEnv(&disp);
	VSync(DD_BOOT_SPLASH_VSYNC);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	GsGetTimInfo(addr + 1, &tim);
	LoadImage(&rect, tim.pixel);
	PutDispEnv(&disp);
	DrawSync(0);
	VSync(4);
	SetDispMask(1);
}

static void show_alea(u_long *addr)
{
	DISPENV disp;
	GsIMAGE tim;
	RECT rect = {128, DD_ALEA_Y, 400, 38};
	RECT clr = {0, 0, 640, 240};

	load_file("\\TIM\\ALEA.TIM;1", addr);
#if DD_VIDEO_PAL
	SetDefDispEnv(&disp, 0, 0, 960, 256);
#else
	ResetGraph(0);
	SetGraphDebug(0);
	SetDefDispEnv(&disp, 0, 0, 960, 240);
#endif
#if !DD_HAS_SCE_SPLASH
	SetDispMask(0);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	PutDispEnv(&disp);
	VSync(4);
#endif
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	GsGetTimInfo(addr + 1, &tim);
	LoadImage(&rect, tim.pixel);
	PutDispEnv(&disp);
	VSync(4);
	SetDispMask(1);
}

void show_gcsp(u_long *addr)
{
	DISPENV disp;
	GsIMAGE tim;
	RECT rect = {128, 96, 400, 38};
	RECT clr = {0, 0, 640, 240};

	cd_init();
	cd_check_toc();
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_file("\\TIM\\GCSP.TIM;1", addr);
	while (CdControlB(CdlSetmode, (u_char *)(CdlModeDA | CdlModeRept), 0) != 1)
		;
	ResetGraph(0);
	SetGraphDebug(0);
	SetDefDispEnv(&disp, 0, 0, 960, DD_VIDEO_PAL ? 256 : 240);
	ClearImage(&clr, 0, 0, 0);
	DrawSync(0);
	GsGetTimInfo(addr + 1, &tim);
	LoadImage(&rect, tim.pixel);
	PutDispEnv(&disp);
	VSync(4);
	SetDispMask(1);
}

#if DD_HAS_MULTI_LANGUAGE
/*
 * Thirty-one consecutive empty entry points retained before the font setup.
 */
void boot_noop_01(void) {}
void boot_noop_02(void) {}
void boot_noop_03(void) {}
void boot_noop_04(void) {}
void boot_noop_05(void) {}
void boot_noop_06(void) {}
void boot_noop_07(void) {}
void boot_noop_08(void) {}
void boot_noop_09(void) {}
void boot_noop_10(void) {}
void boot_noop_11(void) {}
void boot_noop_12(void) {}
void boot_noop_13(void) {}
void boot_noop_14(void) {}
void boot_noop_15(void) {}
void boot_noop_16(void) {}
void boot_noop_17(void) {}
void boot_noop_18(void) {}
void boot_noop_19(void) {}
void boot_noop_20(void) {}
void boot_noop_21(void) {}
void boot_noop_22(void) {}
void boot_noop_23(void) {}
void boot_noop_24(void) {}
void boot_noop_25(void) {}
void boot_noop_26(void) {}
void boot_noop_27(void) {}
void boot_noop_28(void) {}
void boot_noop_29(void) {}
void boot_noop_30(void) {}
void boot_noop_31(void) {}

void setup_boot_font(u_short tpage)
{
	boot_font.w = 24;
	boot_font.h = 32;
	boot_font.tpage = tpage;
	boot_font.cx = 864;
	boot_font.cy = 253;
	boot_font.mx = 12;
	boot_font.my = 16;
	boot_font.scalex = ONE;
	boot_font.scaley = ONE;
	boot_font.rotate = 0;
}

void init_boot_display(int width, int height)
{
	RECT rect = {0, 0, 640, 511};
	RECT clip = {0, 2, 640, 509};

	ResetGraph(0);
	if (height == 511) {
		GsInitGraph(width, height, 5, 0, 0);
		GsDISPENV.screen.x = 0;
		GsDISPENV.screen.y = 24;
		GsDISPENV.screen.w = 0;
		GsDISPENV.screen.h = 256;
		GsSetClip2D(&clip);
		GsDefDispBuff(0, 0, 0, 0);
	} else {
		GsInitGraph(width, height, 4, 0, 0);
		GsDefDispBuff(0, 0, 0, height);
	}
	GsInit3D();
	tims_all();
	ClearImage2(&rect, 0, 0, 0);
	SetDispMask(0);
}

u_long padread(void)
{
	return ~(pad_input0[2] << 8) & ~pad_input0[3] &
	       ~pad_input0[0] & ~(pad_input0[0] << 8);
}

/* Local language selector; multilingual boot chains to the dedicated selector
 * overlay instead. The chosen language word survives LoadExec in the corner of VRAM. */
void select_boot_language(void)
{
	int i;
	u_long language[16];
	RECT rect = DD_LANGUAGE_RECT;

	for (i = 15; i >= 0; i--)
		language[i] = 0;
	while (!language[0]) {
		VSync(0);
		if (padread() & PADLup)
			language[0] = DD_LANGUAGE_UK;
		if (padread() & PADLright)
			language[0] = DD_LANGUAGE_FR;
		if (padread() & PADLdown)
			language[0] = DD_LANGUAGE_DE;
		if (padread() & PADLleft)
			language[0] = DD_LANGUAGE_IT;
		if (padread() & PADRright)
			language[0] = DD_LANGUAGE_SP;
	}
	LoadImage(&rect, language);
	DrawSync(0);
}
#endif
