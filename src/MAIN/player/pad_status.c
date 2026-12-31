/* Controller connection queries, CD track selection, and pause menu. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/dice.h"
#include "dd/state.h"
#include "dd/sound.h"
#include <libetc.h>
#include <stdlib.h>
#include "dd/controls.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/resource.h"
/* Active-low button words, masked by the port and sub-controller status. */
int read_player_pad_buttons(void)
{
	int i;
	if ((tap_data0[1] >> 4) == 8) {
		for (i = 0; i < player_config->player_count; i++)
			players[i].history[0] =
				~(tap_data0[i * 8 + 4] << 8) & ~tap_data0[i * 8 + 5] &
				~tap_data0[i * 8 + 2] & ~(tap_data0[i * 8 + 2] << 8) &
				~tap_data0[0] & ~(tap_data0[0] << 8);
		if (player_config->player_count == 5)
			players[4].history[0] =
				~(tap_data1[2] << 8) & ~tap_data1[3] &
				~tap_data1[0] & ~(tap_data1[0] << 8);
	} else {
		players[0].history[0] =
			~(tap_data0[2] << 8) & ~tap_data0[3] &
			~tap_data0[0] & ~(tap_data0[0] << 8);
		players[1].history[0] =
			~(tap_data1[2] << 8) & ~tap_data1[3] &
			~tap_data1[0] & ~(tap_data1[0] << 8);
	}
	return (players[0].history[0] & 0x900) != 0x900;
}

int is_player_pad_connected(short player)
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

/* Cycle the BGM selection with left or right, skipping unavailable tracks and treating zero as off. */
static void update_pause_cd_track_selection(int player)
{
	if (!disk_type) {
		ginfo.cd_status = 0;
		return;
	}
	if (player_pad_just_pressed(player, 0x2000)) {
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
	} else if (player_pad_just_pressed(player, 0x8000)) {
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

void draw_pause_menu_options(GsOT *, int, int);
#if !DD_DIRECT_PAUSE_EXIT
int confirm_pause_menu_exit(int pad);
#endif

int pause_menu_cursor = PAUSE_CANCEL;
int pause_cd_status[] = {0, 0};

/* Return the one-based pause owner while paused, or zero when leaving pause. Rows 0–4 are cancel, BGM, camera (stage in mode 3), restart and exit. */
int update_and_draw_pause_menu(int paused)
{
	int i, j, active;
	GsDOBJ2 *q;
	MATRIX light;

	for (i = 0; i < player_config->player_count; i++) {
		if (player_pad_just_pressed(i, 0x800) && !players[i].cpu &&
		    (players[i].active > 0 || ginfo.mode == GAME_MODE_WARS) &&
		    abs(player_config->mode * 3600 - ginfo.frame) >= 10) {
			if (!paused) {
				paused = i + 1;
				set_effect_fade_direction(1);
				cd_set_vol(ginfo.cd_volume / 3);
				mute_sound_loops_and_die_voices();
				play_demo_sound_effect(35);
			} else if (paused == i + 1) {
				paused = 0;
				set_effect_fade_direction(0);
				cd_set_vol(ginfo.cd_volume);
				restore_sound_loop_and_die_volumes();
				play_demo_sound_effect(35);
			}
		}
	}
	if (!paused) {
		pause_menu_cursor = PAUSE_CANCEL;
		system_request = 0;
		return 0;
	}
	if (system_request != 2) {
		if (!disk_type)
			ginfo.cd_status = 0;
		pause_cd_status[0] = cd_status();
		if (!pause_cd_status[0] && pause_cd_status[1] == 1) {
			toc_count = cd_check_toc();
			if (disk_type && toc_count)
				cd_set_da();
		}
		if (pause_cd_status[0] != 2)
			pause_cd_status[1] = pause_cd_status[0];
		if (pause_menu_cursor == PAUSE_BGM)
			update_pause_cd_track_selection(paused - 1);
	}
	if (system_request == 2) {
		if (!control_resource_camera(paused - 1))
			system_request = 0;
		project_board_cells();
		for (j = 0; j < player_config->object_count; j++) {
			if (dice_pool[j].state >= DIE_STATE_FALLING)
				GsGetLs(dice_pool[j].object.coord2, &dice_pool[j].screen);
		}
		for (i = 0; i < player_config->player_count; i++)
			GsGetLs(players[i].object.coord2, &players[i].screen);
		update_hud_projection();
	} else if (player_pad_just_pressed(paused - 1, 0x1000)) {
		pause_menu_cursor--;
		if (pause_menu_cursor < PAUSE_CANCEL)
			pause_menu_cursor = PAUSE_CANCEL;
		else
			play_demo_sound_effect(31);
	} else if (player_pad_just_pressed(paused - 1, 0x4000)) {
		pause_menu_cursor++;
		if (pause_menu_cursor >= 5)
			pause_menu_cursor = PAUSE_EXIT;
		else
			play_demo_sound_effect(31);
	} else if (player_pad_just_pressed(paused - 1, DD_PAD_CONFIRM)) {
		switch (pause_menu_cursor) {
		case PAUSE_CANCEL:
			play_demo_sound_effect(34);
			pause_menu_cursor = PAUSE_CANCEL;
			cd_set_vol(ginfo.cd_volume);
			restore_sound_loop_and_die_volumes();
			set_player_pad_history_bits(paused - 1, 1, DD_PAD_CONFIRM);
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
			restore_sound_loop_and_die_volumes();
			play_demo_sound_effect(34);
#if DD_DIRECT_PAUSE_EXIT
			VSync(0);
			system_request = 4;
			return 0;
#else
			if (confirm_pause_menu_exit(paused - 1)) {
				if (DD_HAS_PAUSE_MENU_TEXT) {
					active = GsGetActiveBuff();
					GsSetWorkBase(packets[active]);
					GsClearOt(0, 0, &ordering_tables[active]);
				} else VSync(0);
				system_request = 4;
				return 0;
			}
			break;
#endif
		}
	} else if (player_pad_just_pressed(paused - 1, DD_PAD_CANCEL)) {
		play_demo_sound_effect(34);
		pause_menu_cursor = PAUSE_CANCEL;
		cd_set_vol(ginfo.cd_volume);
		restore_sound_loop_and_die_volumes();
		return 0;
	}

	active = GsGetActiveBuff();
	GsSetWorkBase(packets[active]);
	GsClearOt(0, 0, &ordering_tables[active]);
	sort_player_models_with_cached_matrices(&ordering_tables[active]);
	if (ginfo.mode == GAME_MODE_PUZZLE) {
		for (j = 0; j < player_config->object_count; j++) {
			if (dice_pool[j].state != DIE_STATE_UNUSED) {
				set_die_ambient_by_index(j);
				q = &dice_pool[j].object;
				light = dice_pool[j].world;
				GsSetLightMatrix2(&light);
				GsSetLsMatrix(&dice_pool[j].screen);
				draw_full_die_model(q, &ordering_tables[active], 4, j);
			}
		}
	} else {
		for (i = 0; i < player_config->player_count; i++) {
			if (players[i].active > 0 && players[i].ridden_die_index >= 0) {
				set_die_ambient_by_index(j = players[i].ridden_die_index);
				q = &dice_pool[j].object;
				light = dice_pool[j].world;
				if (player_config->theme == 19) {
					demo_apply_rotation_to_coordinate(&dice_pool[j].rotation, &dice_pool[j].coordinate, dice_pool[j].state);
					GsGetLs(q->coord2, &dice_pool[j].screen);
				}
				GsSetLightMatrix2(&light);
				GsSetLsMatrix(&dice_pool[j].screen);
				draw_full_die_model(q, &ordering_tables[active], 4, j);
			}
		}
	}
	for (j = 0; j < player_config->object_count; j++)
		dice_pool[j].depth[0] = -1;
	if (ginfo.mode != GAME_MODE_WARS)
		draw_player_die_displays(active);
	sort_board_squares(&ordering_tables[active]);
	project_and_draw_visible_board_walls(&ordering_tables[active]);
	if (system_request == 2)
		draw_camera_legend(&ordering_tables[active], paused - 1);
	else
		draw_pause_menu_options(&ordering_tables[active], pause_menu_cursor, paused - 1);
	clear_all_players_pad_bits(DD_PAD_ALT);
	player_config->draw_overlay(&ordering_tables[active]);
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsSortClear(0, 0, 0, &ordering_tables[active]);
	GsDrawOt(&ordering_tables[active]);
	return paused;
}

void draw_pause_menu_options(GsOT *buffer, int selected_arg, int pad_arg)
{
    unsigned char selected = selected_arg;
    short pad = pad_arg;
#if DD_HAS_MULTI_LANGUAGE
	char localized_labels[7][16] = DD_PAUSE_LABELS;
#define PAUSE_LABEL(i) localized_labels[i]
#define STAGE_LABEL localized_labels[5]
#define OFF_LABEL localized_labels[6]
#else
	char labels[5][16] = {"CANCEL", "BGM", "CAMERA", "RESTART", "EXIT"};
#define PAUSE_LABEL(i) labels[i]
#define STAGE_LABEL "STAGE"
#define OFF_LABEL "OFF"
#endif
	short i;
	short x = -48, y = -32;
	if (ginfo.mode == GAME_MODE_PUZZLE)
		draw_oriented_indicator(-66, y + 26 * selected + (selected >= 2 ? 10 : 0), buffer, 0xaaa, 1, pad);
	else
		draw_oriented_indicator(-66, y + 26 * selected + (selected >= 3 ? 10 : 0), buffer, 0xaaa, 1, pad);
	for (i = 0; i < 5; i++) {
		if (i == selected) {
			if (i == 2 && ginfo.mode == GAME_MODE_PUZZLE) {
				draw_scaled_font_text(x, y + 26 * i + (i >= 2 ? 7 : -3), STAGE_LABEL, 0xccc, buffer, 5);
				draw_scaled_font_text(x + 3, y + 26 * i + (i >= 2 ? 10 : 0), STAGE_LABEL, 0xccc, buffer, 7);
			} else {
				draw_scaled_font_text(x, y + 26 * i + (i >= 3 ? 7 : -3), PAUSE_LABEL(i), 0xccc, buffer, 5);
				draw_scaled_font_text(x + 3, y + 26 * i + (i >= 3 ? 10 : 0), PAUSE_LABEL(i), 0xccc, buffer, 7);
			}
			if (i == 1) {
				if (ginfo.cd_status == 0)
					draw_scaled_font_text(x + 80, y + 26, OFF_LABEL, 0xb33, buffer, 3);
				else
					draw_scaled_number(x + 80, y + 26, ginfo.cd_status, 2, buffer, 3, 0x1000);
			}
		} else {
			if (i == 2 && ginfo.mode == GAME_MODE_PUZZLE) {
				draw_scaled_font_text(x, y + 26 * i + (i >= 2 ? 10 : 0), STAGE_LABEL, 0xb33, buffer, 6);
				draw_scaled_font_text(x + 1, y + 26 * i + (i >= 2 ? 11 : 1), STAGE_LABEL, 0xb33, buffer, 7);
			} else {
				draw_scaled_font_text(x, y + 26 * i + (i >= 3 ? 10 : 0), PAUSE_LABEL(i), 0xb33, buffer, 6);
				draw_scaled_font_text(x + 1, y + 26 * i + (i >= 3 ? 11 : 1), PAUSE_LABEL(i), 0xb33, buffer, 7);
			}
		}
	}
	if (selected != 1) {
		if (ginfo.cd_status == 0)
			draw_scaled_font_text(x + 80, y + 26, OFF_LABEL, 0xb33, buffer, 6);
		else
			draw_scaled_number(x + 80, y + 26, ginfo.cd_status, 2, buffer, 6, 0x1000);
	}
#if DD_HAS_PAUSE_MENU_TEXT
	draw_large_hud_text(-65, -106, menu_text[112], buffer, 5);
	draw_large_hud_text(-64, -105, menu_text[112], buffer, 6);
	draw_large_hud_text(-63, -104, menu_text[112], buffer, 7);
	/* kept: dead coordinate writes preserve register allocation on the pause-box tail */
	{
		int width, box_width, panel_width, box_x, box_y;
		if (ginfo.mode == GAME_MODE_PUZZLE) { width = DD_PAUSE_STAGE_WIDTH; box_x = 1; }
		else { width = DD_PAUSE_WIDTH; box_x = 2; }
		box_width = width;
		box_y = box_x;
		if (buffer) { box_x = box_y + 3; box_y = box_x + 3; }
		else { box_x = box_y + 4; box_y = box_x + 4; }
		panel_width = box_width;
		if (buffer) { box_x = box_y + 5; box_y = box_x + 5; }
		else { box_x = box_y + 6; box_y = box_x + 6; }
		draw_fading_cursor_box(-89, -52, panel_width, 160, buffer);
	}
#else
	draw_pause_label_and_box(0, -90, buffer, 0x1000, 0x1000, 0, 128);
#endif
#undef PAUSE_LABEL
#undef STAGE_LABEL
#undef OFF_LABEL
}

#if !DD_DIRECT_PAUSE_EXIT
int confirm_pause_menu_exit(int pad)
{
	int active;
	active = GsGetActiveBuff();
	GsSetWorkBase(packets[active]);
	GsClearOt(0, 0, &ordering_tables[active]);
	sort_player_models_with_cached_matrices(&ordering_tables[active]);
	draw_scaled_text(-143, 5, MENU_CAPTION_EXT(154, "REALLY EXIT?"), 0x1000, 0, &ordering_tables[active], 0);
	draw_scaled_text(-104, 45, MENU_CAPTION_EXT(155, ";YES  <NO"), 0x1000, 0, &ordering_tables[active], 5);
	draw_fading_cursor_box(-165, -25, 330, 100, &ordering_tables[active]);
	draw_fading_cursor_box(-165, -25, 330, 100, &ordering_tables[active]);
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsDrawOt(&ordering_tables[active]);
	active = GsGetActiveBuff();
	GsSetWorkBase(packets[active]);
	GsClearOt(0, 0, &ordering_tables[active]);
	sort_player_models_with_cached_matrices(&ordering_tables[active]);
	draw_scaled_text(-143, 5, MENU_CAPTION_EXT(154, "REALLY EXIT?"), 0x1000, 0, &ordering_tables[active], 0);
	draw_scaled_text(-104, 45, MENU_CAPTION_EXT(155, ";YES  <NO"), 0x1000, 0, &ordering_tables[active], 5);
	draw_fading_cursor_box(-165, -25, 330, 100, &ordering_tables[active]);
	draw_fading_cursor_box(-165, -25, 330, 100, &ordering_tables[active]);
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsDrawOt(&ordering_tables[active]);
	while (1) {
		poll_game_continue();
		if (player_pad_just_pressed(pad, DD_PAD_CANCEL)) {
			play_demo_sound_effect(34);
			return 0;
		}
		if (player_pad_just_pressed(pad, DD_PAD_CONFIRM)) {
			play_demo_sound_effect(34);
			return 1;
		}
		VSync(0);
	}
}
#endif
