/*
 * Shared Sony STR streaming movie player used by the movie (with intro sequence)
 * and title (attract loop only) executables, parameterized by DD_MOVIE_INTRO_BLOCK.
 */
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libpress.h>
#include <libsnd.h>

#include "dd/controls.h"
#include "dd/paths.h"
#include "dd/timing.h"
#include "dd/tim_slots.h"
#include "dd/movie.h"

#define IS_RGB24	1
#define PPW		3/2
#define DCT_MODE	3
#define WAIT_TIME	0x800000
#define RING_SIZE	32
#define VLC_BUFF_SIZE	640/2*256

static int StrWidth = 0;
static int StrHeight = 0;
short vab = 0;
u_long StartFrame = 0;
u_long EndFrame = 0;

static char seq_table[SS_SEQ_TABSIZ * 0 * 0];
static int Rewind_Switch;
static DECENV dec;
static u_long Ring_Buff[RING_SIZE * SECTOR_SIZE];
static u_long vlcbuf_front[VLC_BUFF_SIZE];
static u_long vlcbuf_back[VLC_BUFF_SIZE];
static u_short imgbuf_front[16 * PPW * 240];
static u_short imgbuf_back[16 * PPW * 240];
#if DD_HAS_THQ_512_INTRO
static u_short imgbuf_interlaced_front[16 * PPW * 512];
static u_short imgbuf_interlaced_back[16 * PPW * 512];
#endif
char padbuf_port_a[34];
char padbuf_port_b[34];
char padbuf_spare_input[34];
CdlATV atv;

#if DD_HAS_THQ_512_INTRO
void strSetDefDecEnvInterlaced(DECENV *env, int x0, int y0, int x1, int y1);
void strInitInterlaced(CdlLOC *loc, void (*callback)(void));
void strCallbackInterlaced(void);
void strNextVlcInterlaced(DECENV *env);
u_long *strNextInterlaced(DECENV *env);
void strSyncInterlaced(DECENV *env, int mode);
void strKickCDInterlaced(CdlLOC *loc);
#endif

u_long padread(void)
{
	u_long x = padbuf_port_a[3] | padbuf_port_a[2] << 8;
	u_long y = padbuf_port_a[0] << 8;

	return ~((padbuf_port_a[0] | x) | y);
}

int main(void)
{
	int skip = 0, game = 0, retry, ret;
	short movie_no;
	DD_MOVIE_DECL_LANGUAGE();

	DD_MOVIE_SET_VIDEO_MODE();
	ResetCallback();
	VSync(3);
	snd_init();
	InitPAD(padbuf_port_a, 34, padbuf_port_b, 34);
	StartPAD();
	ResetGraph(0);
	SetGraphDebug(0);
	while (CdInit() != 1)
		;
	CdSetDebug(0);
	snd_set();
	DD_MOVIE_LOAD_LANGUAGE();
	movie_no = DD_MOVIE_NO;

	DD_MOVIE_INTRO_BLOCK(skip, retry, ret, movie_no);

	skip = 0;
	while (!skip && !game) {
		do {
			retry = 0;
			ret = play_standard_movie((u_char *)"\\STR\\START1.STR;1", DD_END_START);
			if (ret == 1)
				game = 1;
			if (ret == 3)
				retry = 1;
		} while (retry);
		if (!game) {
			do {
				DD_MOVIE_PLAY_ATTRACT(movie_no, ret);
				if (ret == 1)
					retry = 0;
				else if (ret == 3)
					retry = 1;
				else {
					skip = 1;
					retry = 0;
				}
			} while (retry && !game);
		}
	}

	SsEnd();
	SsQuit();
	StopPAD();
	ResetGraph(3);
	StopCallback();
	VSync(3);
	patch();
	if (game) {
		DD_MOVIE_EXEC_MAIN();
	} else {
		switch (movie_no % 4) {
		case ATTRACT_LAUNCH_DEMO1:
			LoadExec("cdrom:\\DEMO1.EXE;1", 0x801ffff8, 0x8000);
			break;
		case ATTRACT_LAUNCH_DEMO2:
			LoadExec("cdrom:\\DEMO2.EXE;1", 0x801ffff8, 0x8000);
			break;
		case ATTRACT_LAUNCH_DEMO3:
			LoadExec("cdrom:\\DEMO3.EXE;1", 0x801ffff8, 0x8000);
			break;
		case ATTRACT_LAUNCH_DEMO4:
			LoadExec("cdrom:\\DEMO4.EXE;1", 0x801ffff8, 0x8000);
			break;
		}
	}
}

void snd_init(void)
{
	SsInitHot();
	vab = SsVabOpenHead((u_char *)SPU_VAB_HEAD_ADDR, 0);
	SsVabFakeBody(0);
	SsSetTableSize(seq_table, 0, 0);
	SsSetTickMode(SS_TICK240);
	SsStart();
	SsSetMVol(127, 127);
}

void snd_set(void)
{
	SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
	SsSetSerialAttr(SS_SERIAL_A, SS_REV, SS_SOFF);
	cd_set_vol(127);
}

void cd_set_vol(int vol)
{
	atv.val0 = vol;
	atv.val2 = vol;
	atv.val1 = 0;
	atv.val3 = 0;
	CdMix(&atv);
}

int play_standard_movie(u_char *name, u_long end)
{
	DISPENV disp;
	DRAWENV draw;
	CdlFILE file;
	int id;
	int ret = 0;

	EndFrame = end;
	if (CdSearchFile(&file, (char *)name) == 0)
		return 0;
	cd_set_vol(127);
	strSetDefDecEnv(&dec, 0, 0, 0, 240);
	strInit(&file.pos, strCallback);
	strNextVlc(&dec);
	Rewind_Switch = 0;
	while (1) {
		DecDCTin(dec.vlcbuf[dec.vlcid], DCT_MODE);
		DecDCTout((u_long *)dec.imgbuf[dec.imgid], dec.slice.w * dec.slice.h / 2);
		strNextVlc(&dec);
		strSync(&dec, 0);
		VSync(4);
		id = dec.rectid ? 0 : 1;
		SetDefDispEnv(&disp, 0, id * 240, 320 * PPW, 240);
#if DD_VIDEO_PAL
		setRECT(&disp.screen, 0, 28, 0, 240);
#endif
		disp.isrgb24 = IS_RGB24;
		disp.disp.w = disp.disp.w * 2 / 3;
		PutDispEnv(&disp);
		SetDispMask(1);
		if (Rewind_Switch == 1)
			break;
		if (DD_MOVIE_SKIP_PRESSED(end)) {
			cd_set_vol(0);
			ret = 1;
			SsUtKeyOn(vab, 2, 8, 61, 59, 64, 64);
			break;
		}
		if (padread() & PADLright) {
			cd_set_vol(0);
			SsUtKeyOn(vab, 2, 7, 60, 59, 64, 64);
			ret = 2;
			break;
		}
		if (padread() & PADLleft) {
			cd_set_vol(0);
			ret = 3;
			SsUtKeyOn(vab, 2, 7, 60, 59, 64, 64);
			break;
		}
	}
	DecDCToutCallback(0);
	StUnSetRing();
	while (CdControlB(CdlPause, 0, 0) != 1)
		;
	if (Rewind_Switch == 0) {
		if (ret == 1)
			return 1;
		if (ret == 2)
			return 2;
		if (ret == 3)
			return 3;
		return 0;
	}
	if (ret == 1)
		return 1;
	if (ret == 2)
		return 2;
	if (ret == 3)
		return 3;
	return 0;
}

void strSetDefDecEnv(DECENV *env, int x0, int y0, int x1, int y1)
{
	env->vlcbuf[0] = vlcbuf_front;
	env->vlcbuf[1] = vlcbuf_back;
	env->vlcid = 0;
	env->imgbuf[0] = imgbuf_front;
	env->imgbuf[1] = imgbuf_back;
	env->imgid = 0;
	env->rect[0].x = x0;
	env->rect[0].y = y0;
	env->rect[1].x = x1;
	env->rect[1].y = y1;
	env->rectid = 0;
	env->slice.x = x0;
	env->slice.y = y0;
	env->slice.w = 16 * PPW;
	env->isdone = 0;
}

void strInit(CdlLOC *loc, void (*callback)(void))
{
	DecDCTReset(0);
	DecDCToutCallback(callback);
	StSetRing(Ring_Buff, RING_SIZE);
	StSetStream(IS_RGB24, StartFrame, 0xffffffff, 0, 0);
	strKickCD(loc);
}

void strCallback(void)
{
	RECT snap_rect;
	int id;

	if (StCdIntrFlag) {
		StCdInterrupt();
		StCdIntrFlag = 0;
	}
	id = dec.imgid;
	snap_rect = dec.slice;
	dec.imgid = dec.imgid ? 0 : 1;
	dec.slice.x += dec.slice.w;
	if (dec.slice.x < dec.rect[dec.rectid].x + dec.rect[dec.rectid].w) {
		DecDCTout((u_long *)dec.imgbuf[dec.imgid], dec.slice.w * dec.slice.h / 2);
	} else {
		dec.isdone = 1;
		dec.rectid = dec.rectid ? 0 : 1;
		dec.slice.x = dec.rect[dec.rectid].x;
		dec.slice.y = dec.rect[dec.rectid].y;
	}
	LoadImage(&snap_rect, (u_long *)dec.imgbuf[id]);
}

void strNextVlc(DECENV *env)
{
	int cnt = WAIT_TIME;
	u_long *next;

	while ((next = strNext(env)) == 0) {
		if (--cnt == 0)
			return;
	}
	env->vlcid = env->vlcid ? 0 : 1;
	DecDCTvlc(next, env->vlcbuf[env->vlcid]);
	StFreeRing(next);
	return;
}

u_long *strNext(DECENV *env)
{
	u_long *addr;
	StHEADER *sector;
	int cnt = WAIT_TIME;

	while (StGetNext((u_long **)&addr, (u_long **)&sector)) {
		if (--cnt == 0)
			return 0;
	}
	if (sector->frameCount >= EndFrame) {
		cd_set_vol(0);
		Rewind_Switch = 1;
	}
	if (StrWidth != sector->width || StrHeight != sector->height) {
		RECT rect;
		setRECT(&rect, 0, 0, 320 * PPW, 240 * 2);
		ClearImage(&rect, 0, 0, 0);
		StrWidth = sector->width;
		StrHeight = sector->height;
	}
	env->rect[0].w = env->rect[1].w = StrWidth * PPW;
	env->rect[0].h = env->rect[1].h = StrHeight;
	env->slice.h = StrHeight;
	return addr;
}

void strSync(DECENV *env, int mode)
{
	volatile u_long cnt = WAIT_TIME;

	while (env->isdone == 0) {
		if (--cnt == 0) {
			env->isdone = 1;
			env->rectid = env->rectid ? 0 : 1;
			env->slice.x = env->rect[env->rectid].x;
			env->slice.y = env->rect[env->rectid].y;
		}
	}
	env->isdone = 0;
}

void strKickCD(CdlLOC *loc)
{
	u_char param;

	param = CdlModeSpeed;
loop:
	while (CdControl(CdlSetloc, (u_char *)loc, 0) == 0)
		;
	while (CdControl(CdlSetmode, &param, 0) == 0)
		;
	VSync(3);
	if (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0)
		goto loop;
}

#if DD_HAS_THQ_512_INTRO
/* 512-line interlaced STR movie player for the publisher intro. */

int play_interlaced_movie(u_char *name, u_long end)
{
	DISPENV disp;
	DRAWENV draw;
	CdlFILE file;
	int ret = 0;

	EndFrame = end;
	if (CdSearchFile(&file, (char *)name) == 0)
		return 0;
	cd_set_vol(127);
	strSetDefDecEnvInterlaced(&dec, 0, 0, 0, 512);
	strInitInterlaced(&file.pos, strCallbackInterlaced);
	strNextVlcInterlaced(&dec);
	Rewind_Switch = 0;
	while (1) {
		DecDCTin(dec.vlcbuf[dec.vlcid], DCT_MODE);
		DecDCTout((u_long *)dec.imgbuf[dec.imgid], dec.slice.w * dec.slice.h / 2);
		strNextVlcInterlaced(&dec);
		strSyncInterlaced(&dec, 0);
		VSync(4);
		SetDefDispEnv(&disp, 0, 0, 640 * PPW, 512);
		disp.isrgb24 = IS_RGB24;
		disp.disp.w = disp.disp.w * 2 / 3;
		PutDispEnv(&disp);
		SetDispMask(1);
		if (Rewind_Switch == 1)
			break;
		if (end != DD_END_START ? (padread() & (PADstart | PADRup | PADRright | PADRdown | PADRleft)) : (padread() & PADstart)) {
			cd_set_vol(0);
			ret = 1;
			SsUtKeyOn(vab, 2, 8, 61, 59, 64, 64);
			break;
		}
		if (padread() & PADLright) {
			cd_set_vol(0);
			SsUtKeyOn(vab, 2, 7, 60, 59, 64, 64);
			ret = 2;
			break;
		}
		if (padread() & PADLleft) {
			cd_set_vol(0);
			ret = 3;
			SsUtKeyOn(vab, 2, 7, 60, 59, 64, 64);
			break;
		}
	}
	SetDispMask(0);
	DecDCToutCallback(0);
	StUnSetRing();
	while (CdControlB(CdlPause, 0, 0) != 1)
		;
	if (Rewind_Switch == 0) {
		if (ret == 1)
			return 1;
		if (ret == 2)
			return 2;
		if (ret == 3)
			return 3;
		return 0;
	}
	if (ret == 1)
		return 1;
	if (ret == 2)
		return 2;
	if (ret == 3)
		return 3;
	return 0;
}

void strSetDefDecEnvInterlaced(DECENV *env, int x0, int y0, int x1, int y1)
{
	env->vlcbuf[0] = vlcbuf_front;
	env->vlcbuf[1] = vlcbuf_back;
	env->vlcid = 0;
	env->imgbuf[0] = imgbuf_interlaced_front;
	env->imgbuf[1] = imgbuf_interlaced_back;
	env->imgid = 0;
	env->rect[0].x = x0;
	env->rect[0].y = y0;
	env->rect[1].x = x1;
	env->rect[1].y = y1;
	env->rectid = 0;
	env->slice.x = x0;
	env->slice.y = y0;
	env->slice.w = 16 * PPW;
	env->isdone = 0;
}

void strInitInterlaced(CdlLOC *loc, void (*callback)(void))
{
	DecDCTReset(0);
	DecDCToutCallback(callback);
	StSetRing(Ring_Buff, RING_SIZE);
	StSetStream(IS_RGB24, StartFrame, 0xffffffff, 0, 0);
	strKickCDInterlaced(loc);
}

void strCallbackInterlaced(void)
{
	RECT snap_rect;
	int id;

	if (StCdIntrFlag) {
		StCdInterrupt();
		StCdIntrFlag = 0;
	}
	id = dec.imgid;
	snap_rect = dec.slice;
	dec.imgid = dec.imgid ? 0 : 1;
	dec.slice.x += dec.slice.w;
	if (dec.slice.x < dec.rect[dec.rectid].x + dec.rect[dec.rectid].w) {
		DecDCTout((u_long *)dec.imgbuf[dec.imgid], dec.slice.w * dec.slice.h / 2);
	} else {
		dec.isdone = 1;
		dec.rectid = dec.rectid ? 0 : 1;
		dec.slice.x = dec.rect[dec.rectid].x;
		dec.slice.y = dec.rect[dec.rectid].y;
	}
	LoadImage(&snap_rect, (u_long *)dec.imgbuf[id]);
}

void strNextVlcInterlaced(DECENV *env)
{
	int cnt = WAIT_TIME;
	u_long *next;

	while ((next = strNextInterlaced(env)) == 0) {
		if (--cnt == 0)
			return;
	}
	env->vlcid = env->vlcid ? 0 : 1;
	DecDCTvlc(next, env->vlcbuf[env->vlcid]);
	StFreeRing(next);
	return;
}

u_long *strNextInterlaced(DECENV *env)
{
	u_long *addr;
	StHEADER *sector;
	int cnt = WAIT_TIME;

	while (StGetNext((u_long **)&addr, (u_long **)&sector)) {
		if (--cnt == 0)
			return 0;
	}
	if (sector->frameCount >= EndFrame) {
		cd_set_vol(0);
		Rewind_Switch = 1;
	}
	if (StrWidth != sector->width || StrHeight != sector->height) {
		RECT rect;
		setRECT(&rect, 0, 0, 640 * PPW, 512 * 2);
		ClearImage(&rect, 0, 0, 0);
		StrWidth = sector->width;
		StrHeight = sector->height;
	}
	env->rect[0].w = env->rect[1].w = StrWidth * PPW;
	env->rect[0].h = env->rect[1].h = StrHeight;
	env->slice.h = StrHeight;
	return addr;
}

void strSyncInterlaced(DECENV *env, int mode)
{
	volatile u_long cnt = WAIT_TIME;

	while (env->isdone == 0) {
		if (--cnt == 0) {
			env->isdone = 1;
			env->rectid = env->rectid ? 0 : 1;
			env->slice.x = env->rect[env->rectid].x;
			env->slice.y = env->rect[env->rectid].y;
		}
	}
	env->isdone = 0;
}

void strKickCDInterlaced(CdlLOC *loc)
{
	u_char param;

	param = CdlModeSpeed;
loop:
	while (CdControl(CdlSetloc, (u_char *)loc, 0) == 0)
		;
	while (CdControl(CdlSetmode, &param, 0) == 0)
		;
	VSync(3);
	if (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0)
		goto loop;
}
#endif /* DD_HAS_THQ_512_INTRO */
