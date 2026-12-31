/* Older controller-query and pause-CD snapshot. */
#include "dd/menu_choices.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/state.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libetc.h>
#include <stdlib.h>
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/resource.h"
#include "dd/demo.h"

int is_demo_player_pad_available(short player)
{
	if ((tap_data0[1] >> 4) == 8 && !tap_data0[0] &&
	    (tap_data1[1] >> 4) == 8 && !tap_data1[0]) {
		if (player == 4)
			return !tap_data1[2];
		return !tap_data0[2 + player * 8];
	} else if ((tap_data0[1] >> 4) == 8 && !tap_data0[0]) {
		if (player == 4)
			return !tap_data1[0];
		return !tap_data0[2 + player * 8];
	} else if ((tap_data1[1] >> 4) == 8 && !tap_data1[0]) {
		if (player == 0)
			return !tap_data0[0];
		return !tap_data1[2 + (player - 1) * 8];
	} else {
		if (player == 0)
			return !tap_data0[0];
		if (player == 1)
			return !tap_data1[0];
	}
	return 0;
}

/* Cycle through available CD tracks and OFF, skipping excluded tracks for the current disc and applying pause volume. */
void select_demo_pause_cd_track(int player)
{
	if (demo_player_pad_just_pressed(player, 0x2000)) {
		play_demo_sound_effect(32);
		if (ginfo.cd_status < toc_count)
			ginfo.cd_status++;
		else
			ginfo.cd_status = 0;
		if (disk_type == DISC_TYPE_GAME) {
			if (ginfo.cd_status == 7)
				ginfo.cd_status = 8;
			if (ginfo.cd_status == 1)
				ginfo.cd_status = 2;
		}
		if (disk_type == DISC_TYPE_OTHER_CDROM && ginfo.cd_status == 1)
			ginfo.cd_status = 2;
	} else if (demo_player_pad_just_pressed(player, 0x8000)) {
		play_demo_sound_effect(32);
		if (ginfo.cd_status > 0)
			ginfo.cd_status--;
		else
			ginfo.cd_status = toc_count;
		if (ginfo.cd_status > toc_count)
			ginfo.cd_status = toc_count;
		if (disk_type == DISC_TYPE_GAME) {
			if (ginfo.cd_status == 7)
				ginfo.cd_status = 6;
			if (ginfo.cd_status == 1)
				ginfo.cd_status = 0;
		}
		if (disk_type == DISC_TYPE_OTHER_CDROM && ginfo.cd_status == 1)
			ginfo.cd_status = 0;
	} else {
		return;
	}
	cd_play(ginfo.cd_status);
	cd_set_vol(ginfo.cd_volume / 3);
}

/* DEMO pause trial */

int pause_menu_cursor = PAUSE_CANCEL;
int pause_cd_status[] = {0, 0};

/* Pause menu: a pad toggles the pause, the CD state is polled and the
   paused frame is redrawn with the menu or the camera legend. */
int update_and_draw_demo_pause_menu(int paused)
{
	int i, j, active;
	GsDOBJ2 *q;
	MATRIX light;

	for (i = 0; i < player_config->player_count; i++) {
		if (demo_player_pad_just_pressed(i, 0x800) && !players[i].cpu &&
		    (players[i].active > 0 || ginfo.mode == GAME_MODE_WARS) &&
		    abs(player_config->mode * 3600 - ginfo.frame) >= 10) {
			if (!paused) {
				paused = i + 1;
				demo_set_effect_fade_direction(1);
				cd_set_vol(ginfo.cd_volume / 3);
				mute_demo_tracked_sound_voices();
				play_demo_sound_effect(35);
			} else if (paused == i + 1) {
				paused = 0;
				demo_set_effect_fade_direction(0);
				cd_set_vol(ginfo.cd_volume);
				restore_demo_tracked_sound_volumes();
				play_demo_sound_effect(35);
			}
		}
	}
	if (!paused) {
		pause_menu_cursor = PAUSE_CANCEL;
		system_request = 0;
		return 0;
	}
	if (ginfo.mode != GAME_MODE_WARS)
		pause_cd_status[0] = cd_status();
	if (!pause_cd_status[0] && pause_cd_status[1] == 1) {
		toc_count = cd_check_toc();
		if (disk_type && toc_count)
			cd_set_da();
	}
	if (pause_cd_status[0] != 2)
		pause_cd_status[1] = pause_cd_status[0];
	if (pause_menu_cursor == PAUSE_BGM)
		select_demo_pause_cd_track(paused - 1);
	if (system_request == 2) {
		if (!control_resource_camera(paused - 1))
			system_request = 0;
		update_hud_projection_and_scale();
	} else if (demo_player_pad_just_pressed(paused - 1, 0x1000)) {
		pause_menu_cursor--;
		if (pause_menu_cursor < PAUSE_CANCEL)
			pause_menu_cursor = PAUSE_CANCEL;
		else
			play_demo_sound_effect(31);
	} else if (demo_player_pad_just_pressed(paused - 1, 0x4000)) {
		pause_menu_cursor++;
		if (pause_menu_cursor >= 5)
			pause_menu_cursor = PAUSE_EXIT;
		else
			play_demo_sound_effect(31);
	} else if (demo_player_pad_just_pressed(paused - 1, 0x20)) {
		switch (pause_menu_cursor) {
		case PAUSE_CANCEL:
			play_demo_sound_effect(34);
			pause_menu_cursor = PAUSE_CANCEL;
			cd_set_vol(ginfo.cd_volume);
			restore_demo_tracked_sound_volumes();
			demo_set_player_pad_history_bits(paused - 1, 1, 0x20);
			return 0;
		case PAUSE_BGM:
			break;
		case PAUSE_CAMERA:
			play_demo_sound_effect(33);
			if (ginfo.mode == GAME_MODE_PUZZLE) {
				play_demo_sound_effect(33);
				cd_set_vol(ginfo.cd_volume);
				VSync(0);
				system_request = 5;
				return 0;
			}
			system_request = 2;
			break;
		case PAUSE_RESTART:
			cd_set_vol(ginfo.cd_volume);
			system_request = 3;
			if (ginfo.mode == GAME_MODE_TRIAL)
				active_player = paused - 1;
			return 0;
		case PAUSE_EXIT:
			if (ginfo.mode == GAME_MODE_TRIAL)
				active_player = paused - 1;
			cd_set_vol(ginfo.cd_volume);
			restore_demo_tracked_sound_volumes();
			play_demo_sound_effect(34);
			VSync(0);
			system_request = 4;
			return 0;
		}
	} else if (demo_player_pad_just_pressed(paused - 1, 0x40)) {
		play_demo_sound_effect(34);
		pause_menu_cursor = PAUSE_CANCEL;
		cd_set_vol(ginfo.cd_volume);
		restore_demo_tracked_sound_volumes();
		return 0;
	}

	active = GsGetActiveBuff();
	GsSetWorkBase(demo_packets[active]);
	GsClearOt(0, 0, &ordering_tables[active]);
	sort_visible_player_models(&ordering_tables[active]);
	for (j = 0; j < player_config->object_count; j++) {
		if (demo_dice_pool[j].state >= DIE_STATE_FALLING)
			GsGetLs(demo_dice_pool[j].object.coord2, &demo_dice_pool[j].screen);
	}
	if (ginfo.mode == GAME_MODE_PUZZLE) {
		for (j = 0; j < player_config->object_count; j++) {
			if (demo_dice_pool[j].state != DIE_STATE_UNUSED) {
				set_demo_die_ambient_by_index(j);
				q = &demo_dice_pool[j].object;
				light = demo_dice_pool[j].world;
				GsSetLightMatrix2(&light);
				GsSetLsMatrix(&demo_dice_pool[j].screen);
				draw_all_textured_die_faces(q, &ordering_tables[active], 4, j);
			}
		}
	} else {
		for (i = 0; i < player_config->player_count; i++) {
			if (players[i].active > 0 && players[i].ridden_die_index >= 0) {
				set_demo_die_ambient_by_index(j = players[i].ridden_die_index);
				q = &demo_dice_pool[j].object;
				light = demo_dice_pool[j].world;
				GsSetLightMatrix2(&light);
				GsSetLsMatrix(&demo_dice_pool[j].screen);
				draw_all_textured_die_faces(q, &ordering_tables[active], 4, j);
			}
		}
	}
	for (j = 0; j < player_config->object_count; j++)
		demo_dice_pool[j].depth[0] = -1;
	if (ginfo.mode != GAME_MODE_WARS)
		demo_draw_player_die_displays(active);
	project_and_sort_demo_board_tiles(&ordering_tables[active]);
	demo_project_and_draw_visible_board_walls(&ordering_tables[active]);
	if (system_request == 2)
		draw_camera_legend(&ordering_tables[active], paused - 1);
	else
		draw_demo_pause_menu(&ordering_tables[active], pause_menu_cursor, paused - 1);
	player_config->draw_overlay(&ordering_tables[active]);
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsSortClear(0, 0, 0, &ordering_tables[active]);
	GsDrawOt(&ordering_tables[active]);
	return paused;
}

void draw_demo_pause_menu(GsOT *buffer, int selected_arg, int pad_arg)
{
    unsigned char selected = selected_arg;
    short pad = pad_arg;
	char labels[5][16] = {"CANCEL", "BGM", "CAMERA", "RESTART", "EXIT"};
	short i;
	short x = -48, y = -32;
	if (ginfo.mode == GAME_MODE_PUZZLE)
		draw_oriented_indicator(-66, y + 26 * selected + (selected >= 2 ? 10 : 0), buffer, 0xaaa, 1, pad);
	else
		draw_oriented_indicator(-66, y + 26 * selected + (selected >= 3 ? 10 : 0), buffer, 0xaaa, 1, pad);
	for (i = 0; i < 5; i++) {
		if (i == selected) {
			if (i == 2 && ginfo.mode == GAME_MODE_PUZZLE) {
				draw_scaled_palette_text(x, y + 26 * i + (i >= 2 ? 7 : -3), "STAGE", 0xccc, 0, buffer, 5);
				draw_scaled_palette_text(x + 3, y + 26 * i + (i >= 2 ? 10 : 0), "STAGE", 0xccc, 0, buffer, 7);
			} else {
				draw_scaled_palette_text(x, y + 26 * i + (i >= 3 ? 7 : -3), labels[i], 0xccc, 0, buffer, 5);
				draw_scaled_palette_text(x + 3, y + 26 * i + (i >= 3 ? 10 : 0), labels[i], 0xccc, 0, buffer, 7);
			}
			if (i == 1) {
				if (ginfo.cd_status == 0)
					draw_scaled_palette_text(x + 80, y + 26, "OFF", 0xb33, 0, buffer, 3);
				else
					draw_scaled_hud_digits_to_ot(x + 80, y + 26, ginfo.cd_status, 2, buffer, 3, 0x1000);
			}
		} else {
			if (i == 2 && ginfo.mode == GAME_MODE_PUZZLE) {
				draw_scaled_palette_text(x, y + 26 * i + (i >= 2 ? 10 : 0), "STAGE", 0xb33, 0, buffer, 6);
				draw_scaled_palette_text(x + 1, y + 26 * i + (i >= 2 ? 11 : 1), "STAGE", 0xb33, 0, buffer, 7);
			} else {
				draw_scaled_palette_text(x, y + 26 * i + (i >= 3 ? 10 : 0), labels[i], 0xb33, 0, buffer, 6);
				draw_scaled_palette_text(x + 1, y + 26 * i + (i >= 3 ? 11 : 1), labels[i], 0xb33, 0, buffer, 7);
			}
		}
	}
	if (selected != 1) {
		if (ginfo.cd_status == 0)
			draw_scaled_palette_text(x + 80, y + 26, "OFF", 0xb33, 0, buffer, 6);
		else
			draw_scaled_hud_digits_to_ot(x + 80, y + 26, ginfo.cd_status, 2, buffer, 6, 0x1000);
	}
	demo_draw_pause_label_and_box(0, -90, buffer, 0x1000, 0x1000, 0, 128);
}
