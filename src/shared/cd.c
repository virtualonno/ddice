/* CD-ROM control, CD-DA volume, and disc asset preloading. */
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include <libcd.h>
#include <stdio.h>

#include "dd/paths.h"
#include "dd/tim_slots.h"
#include "dd/cd.h"

#if DD_VIDEO_PAL
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
/* Tentative definition retaining the 400-byte mode-config storage interval
 * after ginfo across both the PAL boot executable and the main game module. */
struct PLAYER_CONFIG mode_configs[4];
#endif

int disk_type = DISC_TYPE_NONE;
int toc_count = 0;
u_char disc_mode;
static int cd_tracks[] = {2, 0};

void cd_init(void)
{
	while (CdInit() != 1)
		;
	CdSetDebug(0);
}

void cd_set_vol(vol)
short vol;
{
	atv.val0 = vol;
	atv.val2 = vol;
	atv.val1 = 0;
	atv.val3 = 0;
	CdMix(&atv);
}

void cd_fade(int step)
{
	int vol;

	if (atv.val0 || atv.val2) {
		vol = ginfo.cd_volume - step;
		vol = vol < 0 ? 0 : vol > ginfo.cd_volume ? ginfo.cd_volume : vol;
		cd_set_vol(vol);
	}
}

void cd_set_vol2(short left, short right)
{
	atv.val0 = left;
	atv.val2 = right;
	atv.val1 = 0;
	atv.val3 = 0;
	CdMix(&atv);
}

int cd_check_toc(void)
{
	CdlFILE fp;
	int n;

	cd_disk_check();
	if (disk_type) {
		n = CdGetToc(toc);
		if (n == 0)
			printf("No TOC found: please use CD-DA disc...\n");
		return n;
	}
	return 0;
}

void cd_disk_check(void)
{
	CdlFILE fp;
	CdlFILE *found;
	int type;

	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	while (CdDiskReady(0) != CdlComplete)
		;
	type = CdGetDiskType();
	if (type == CdlCdromFormat) {
		found = CdSearchFile(&fp, DD_DISC_BOOT_FIRST);
		while (found == (CdlFILE *)-1)
			found = CdSearchFile(&fp, DD_DISC_BOOT);
		if (found)
			disk_type = DISC_TYPE_GAME;
		else
			disk_type = DISC_TYPE_OTHER_CDROM;
	} else if (type == CdlStatNoDisk)
		disk_type = DISC_TYPE_NONE;
	else
		disk_type = DISC_TYPE_AUDIO;
}

int cd_status(void)
{
	int stat;

	stat = CdDiskReady(1);
	if (stat & CdlStatStandby)
		return 0;
	if (stat & CdlStatShellOpen) {
		disk_type = DISC_TYPE_NONE;
		toc_count = 0;
		ginfo.cd_status = 0;
		return 1;
	}
	if (stat & (CdlStatSeekError | CdlStatError))
		return 2;
	return 0;
}

void cd_set_da(void)
{
	disc_mode = CdlModeDA | CdlModeRept;
	while (CdControl(CdlSetmode, &disc_mode, 0) != 1)
		;
}

void cd_play(int track_arg)
{
	short track = track_arg;
	if (disk_type) {
		cd_tracks[0] = track;
		cd_tracks[1] = 0;
		if (track == 0) {
			CdPlay(0, cd_tracks, 0);
			cd_set_vol(0);
		} else {
			CdPlay(2, cd_tracks, 0);
			cd_set_vol(ginfo.cd_volume);
		}
	}
}

void cd_play_file(char *name)
{
	CdlFILE fp;
	u_char param;

	CdSearchFile(&fp, name);
	param = CdlModeDA | CdlModeAP;
	while (CdControlB(CdlSetmode, &param, 0) != 1)
		;
	while (CdControl(CdlPlay, (u_char *)&fp.pos, 0) != 1)
		;
}

void cd_mute(void)
{
	cd_set_vol(0);
}

void cd_pause(void)
{
	while (CdControlB(CdlPause, 0, 0) != 1)
		;
	CdFlush();
}

int cd_boot_a(void)
{
	int n;

	cd_init();
	n = cd_check_toc();
	load_all();
	return n;
}

int cd_boot_b(void)
{
	int n;

	cd_init();
	n = cd_check_toc();
	load_snd_cd();
	return n;
}

void cd_boot_c(short vol)
{
	cd_init();
	toc_count = cd_check_toc();
	cd_set_vol(vol);
	cd_set_da();
}

void load_tmd(void)
{
	load_file("\\TMD\\DICE.TMD;1", (u_long *)TMD_DICE_ADDR);
	load_file("\\TMD\\CAT0.VDF;1", (u_long *)VDF_CAT0_ADDR);
	load_file("\\TMD\\MENU.TMD;1", (u_long *)TMD_MENU_ADDR);
}

void load_dice(void)
{
	load_file("\\DICE\\C1.TIM;1", (u_long *)TIM_DICE_C1_ADDR);
	load_file("\\DICE\\C2.TIM;1", (u_long *)TIM_DICE_C2_ADDR);
	load_file("\\DICE\\C3.TIM;1", (u_long *)TIM_DICE_C3_ADDR);
	load_file("\\DICE\\C4.TIM;1", (u_long *)TIM_DICE_C4_ADDR);
	load_file("\\DICE\\C5.TIM;1", (u_long *)TIM_DICE_C5_ADDR);
	load_file("\\DICE\\C6.TIM;1", (u_long *)TIM_DICE_C6_ADDR);
	load_file("\\DICE\\W1.TIM;1", (u_long *)TIM_DICE_W1_ADDR);
	load_file("\\DICE\\W2.TIM;1", (u_long *)TIM_DICE_W2_ADDR);
	load_file("\\DICE\\I1.TIM;1", (u_long *)TIM_DICE_I1_ADDR);
	load_file("\\DICE\\I2.TIM;1", (u_long *)TIM_DICE_I2_ADDR);
	load_file("\\DICE\\S1.TIM;1", (u_long *)TIM_DICE_S1_ADDR);
	load_file("\\DICE\\S2.TIM;1", (u_long *)TIM_DICE_S2_ADDR);
	load_file("\\DICE\\T1.TIM;1", (u_long *)TIM_DICE_T1_ADDR);
	load_file("\\DICE\\T2.TIM;1", (u_long *)TIM_DICE_T2_ADDR);
}

void load_grid(void)
{
	load_file("\\GRID\\GRID0.TIM;1", (u_long *)TIM_GRID0_ADDR);
	load_file("\\GRID\\GRID1.TIM;1", (u_long *)TIM_GRID1_ADDR);
	load_file("\\GRID\\GRID2.TIM;1", (u_long *)TIM_GRID2_ADDR);
	load_file("\\GRID\\GRID3.TIM;1", (u_long *)TIM_GRID3_ADDR);
	load_file("\\GRID\\GRID4.TIM;1", (u_long *)TIM_GRID4_ADDR);
	load_file("\\GRID\\GRID5.TIM;1", (u_long *)TIM_GRID5_ADDR);
	load_file("\\GRID\\GRID6.TIM;1", (u_long *)TIM_GRID6_ADDR);
	load_file("\\GRID\\GRID7.TIM;1", (u_long *)TIM_GRID7_ADDR);
	load_file("\\GRID\\GRID8.TIM;1", (u_long *)TIM_GRID8_ADDR);
	load_file("\\GRID\\GRID9.TIM;1", (u_long *)TIM_GRID9_ADDR);
	load_file("\\GRID\\PSY.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\GALLERY.TIM;1", (u_long *)TIM_GALLERY_ADDR);
}

void load_tims(void)
{
	load_file("\\TIM\\ALL.TIM;1", (u_long *)TIM_ALL_ADDR);
	load_file("\\TIM\\AQUI.TIM;1", (u_long *)TIM_AQUI_ADDR);
	load_file("\\TIM\\ATTACKB.TIM;1", (u_long *)TIM_ATTACKB_ADDR);
	load_file("\\TIM\\BACK.TIM;1", (u_long *)TIM_BACK_ADDR);
	load_file("\\TIM\\FONTS.TIM;1", (u_long *)TIM_FONTS_ADDR);
	load_file("\\TIM\\HEAL1.TIM;1", (u_long *)TIM_HEAL1_ADDR);
	load_file("\\TIM\\HEAL2.TIM;1", (u_long *)TIM_HEAL2_ADDR);
	load_file("\\TIM\\LOGO.TIM;1", (u_long *)TIM_LOGO_ADDR);
	load_file(DD_TIM_MENU_PATH, (u_long *)TIM_MENU_ADDR);
	load_file("\\TIM\\SPARK.TIM;1", (u_long *)TIM_SPARK_ADDR);
	load_file("\\TIM\\STAFF.TIM;1", (u_long *)TIM_STAFF_ADDR);
	load_file(DD_TIM_TITLE_PATH, (u_long *)TIM_TITLE_ADDR);
}

void load_snd(void)
{
	load_file("\\SND\\PSYFORP.VH;1", (u_long *)SPU_VAB_HEAD_ADDR);
	load_file("\\SND\\PSYFORP.VB;1", (u_long *)SPU_VAB_BODY_STAGE_ADDR);
}

void load_all(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_tmd();
	load_dice();
	load_grid();
	load_tims();
	load_snd();
}

void load_file(char *name, u_long *addr)
{
	int ret = -1;

	do {
		while (CdReadFile(name, addr, 0) == 0)
			;
		while (ret) {
			ret = CdReadSync(1, 0);
			VSync(0);
		}
	} while (ret == -1);
}

void load_snd_cd(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_file("\\SND\\PSYFORP.VH;1", (u_long *)SPU_VAB_HEAD_ADDR);
	load_file("\\SND\\PSYFORP.VB;1", (u_long *)SPU_VAB_BODY_STAGE_ADDR);
}

#if DD_HAS_MULTI_LANGUAGE
/* The selector and the game reuse the same two image slots. */
void load_language_tims(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_file("\\TIM\\FLAG.TIM;1", (u_long *)TIM_MENU_ADDR);
#if DD_HAS_LANGUAGE_BOOT
	load_file("\\TIM\\LANGS.TIM;1", (u_long *)TIM_TITLE_ADDR);
#endif
}

void load_menu_tims(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_file("\\TIM\\MENU.TIM;1", (u_long *)TIM_MENU_ADDR);
#if DD_HAS_LANGUAGE_BOOT
	load_file("\\TIM\\TITLE.TIM;1", (u_long *)TIM_TITLE_ADDR);
#endif
}

#if DD_HAS_LANGUAGE_BOOT
void load_boot_graphics(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_tmd();
	load_dice();
	load_grid();
	load_tims();
}

void load_boot_sound(void)
{
	while (CdControlB(CdlSetmode, (u_char *)CdlModeSpeed, 0) != 1)
		;
	VSync(3);
	load_snd();
}
#endif
#endif
