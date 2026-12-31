#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/sound.h"
/* Title menu: attract preview, disabled texture list, and main title menu loop. */


void disabled_load_grid_textures(void)
{
	/* Disabled loader: these names survive unreferenced in the object's .rdata
	   between the restart path's string and the switch tables. */
	return;
	load_file("\\GRID\\PSY.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\BG7.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\SKY.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\RED.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\HIRO.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\HIRO2.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\OKINA.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\KATAGIRI.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\PARK.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\LITE.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\LASTER.TIM;1", (u_long *)TIM_PSY_ADDR);
	load_file("\\GRID\\EARTH8.TIM;1", (u_long *)TIM_PSY_ADDR);
}

int run_title_attract_preview(int mode_arg, int idle)
{
    short mode = mode_arg;
	struct PLAYER_CONFIG config;
	struct DISPLAY_STATE state;
	GsRVIEW2 view;
	combined_input[0] = 1;
	active_player = 0;
	state = display_state;
	reset_display_state();
	view = resource_view;
	switch (mode) {
	case 0: case 1: case 2: case 3:
		cd_play(3);
		play_demo_sound_effect(mode + 25);
		init_tutorial_panel();
		config = mode_configs[mode];
		reset_mode_preset(mode);
		run_manual_mode_demo(mode);
		mode_configs[mode] = config;
		break;
	case 4:
		run_staff_roll();
		break;
	case 5:
		cd_play(4);
		attract_ranking();
		break;
	}
	cd_play(2);
	combined_input[0] = 0;
	display_state = state;
	init_menu_selection_actor(mode);
	link_menu_models();
	resource_view = view;
	GsSetRefView2(&resource_view);
	update_resource_lights();
	setup_menu_faces(mode, 0);
	position_menu_actor_at_selection(mode);
	return 0;
}

/* The highlighted title entry, the menu mode it is drawn in and the running rand() seed. */
static short title_selected = SELECT_FLAGS ? 1 : 0;
static short title_mode = 0;
static int title_seed = 0;
int title_initial;


/* Title menu loop: moves the selection between the linked mode models, starts the chosen mode
   (manual and options return here), falls into the attract preview after a long idle and
   keeps the CD audio state; returns the mode to run. */
int run_title_menu(void)
{
	int cd_state[2];
	int i, buffer, idle, frame;
	short mode, puzzle;
	GsOT *ot;
	GAMESTATE *state = &ginfo;
	idle = frame = 0;
	memset((unsigned char *)cd_state, 0, 8);
	game_menu_active = JOIN_NEW_MATCH;
	previous_active_player = 255;
	if (state->stage == 0) {
		puzzle = 1;
		title_initial = 10;
	} else
		puzzle = 1;
	init_menu_selection_actor(title_selected);
	init_display_ordering_tables();
	initialize_hud_and_menu_effects();
	init_gameplay_hud_effects_and_audio();
	load_menu_tim();
	link_menu_models();
	set_menu_camera_front_view();
	update_resource_lights();
	setup_menu_faces(title_selected, title_mode);
	position_menu_actor_at_selection(title_selected);
	VSync(0);
	ot_limit = 0;
	configure_tim_sprite(1, GetTPage(0, 0, 768, 256), DD_VIDEO_PAL ? 768 : 0,
		DD_VIDEO_PAL ? 507 : 492, 0, 0, 10240, DD_VIDEO_PAL ? 8439 : 7040, 0);
	animate_menu_return_and_unfold(title_selected, title_mode);
	ginfo.frame = 0;
	for (;;) {
		srand(title_seed++);
		if ((unsigned)title_seed > 60000) title_seed = 0;
		poll_game_continue();
		if (any_player_pad_just_pressed(0x2000)) {
			for (i = 0; i < 6; i++) {
				if (menu_models[i].hinge == 1 && menu_models[i].parent == title_selected) {
					play_demo_sound_effect(31);
					title_selected = i;
					setup_menu_faces(i, title_mode);
					break;
				}
			}
		} else if (any_player_pad_just_pressed(0x8000)) {
			for (i = 0; i < 6; i++) {
				if (menu_models[i].hinge == 3 && menu_models[i].parent == title_selected) {
					play_demo_sound_effect(31);
					title_selected = i;
					setup_menu_faces(i, title_mode);
					break;
				}
			}
		}
		if (any_player_pad_just_pressed(0x4000)) {
			for (i = 0; i < 6; i++) {
				if (menu_models[i].hinge == 2 && menu_models[i].parent == title_selected) {
					play_demo_sound_effect(31);
					title_selected = i;
					setup_menu_faces(i, title_mode);
					break;
				}
			}
		} else if (any_player_pad_just_pressed(0x1000)) {
			for (i = 0; i < 6; i++) {
				if (menu_models[i].hinge == 4 && menu_models[i].parent == title_selected) {
					play_demo_sound_effect(31);
					title_selected = i;
					setup_menu_faces(i, title_mode);
					break;
				}
			}
		}
		if (player_pad_just_pressed(0, DD_PAD_START_CONFIRM) || player_pad_just_pressed(1, DD_PAD_START_CONFIRM)) {
			for (i = 0; i < 5; i++)
				if (player_pad_just_pressed(i, DD_PAD_START_CONFIRM)) break;
			play_demo_sound_effect(33);
			active_player = i;
			idle = 0;
			animate_menu_selection_fold_and_label_descent(title_selected, title_mode);
			mode = confirm_title_menu_selection(title_selected, puzzle);
			if (SELECT_FLAGS) return mode;
			if (mode == 3) cd_play(12);
			if (mode == 4) {
				setup_menu_faces(4, 0);
				animate_menu_fold_and_zoom(4, 32);
				menu_models[4].pivot.coord.t[0] = -350;
				menu_models[4].pivot.coord.t[1] = -1750;
				menu_models[4].pivot.coord.t[2] = 0;
				manual_menu();
				init_menu_selection_actor(title_selected);
				frame = 0;
				set_menu_camera_front_view();
				update_resource_lights();
				setup_menu_faces(title_selected, title_mode);
				animate_menu_return_and_unfold(title_selected, title_mode);
				ginfo.frame = 0;
			} else if (mode == 5) {
				setup_menu_faces(5, 0);
				animate_menu_fold_and_zoom(5, 32);
				menu_models[5].pivot.coord.t[0] = -350;
				menu_models[5].pivot.coord.t[1] = -1750;
				menu_models[5].pivot.coord.t[2] = 0;
				option_menu();
				frame = 0;
				set_menu_camera_front_view();
				update_resource_lights();
				setup_menu_faces(title_selected, title_mode);
				animate_menu_return_and_unfold(title_selected, title_mode);
				ginfo.frame = 0;
			} else
				return mode;
		}
		if (!SELECT_FLAGS && (get_player_pad_state(0) || get_player_pad_state(1)))
			idle = 0;
		else if (!SELECT_FLAGS && idle++ >= 11900) {
			idle = run_title_attract_preview(title_selected, idle);
			ginfo.frame = idle;
		}
		buffer = GsGetActiveBuff();
		GsSetWorkBase(packets[buffer]);
		GsClearOt(0, 0, &ordering_tables[buffer]);
		ot = &ordering_tables[buffer];
		draw_title_mode_caption(title_selected, ot, frame);
		frame++;
		draw_menu_faces_and_advance_color(title_selected, ot, buffer);
		draw_tim_sprite_with_intensity(ot, 128);
		VSync(0);
		ResetGraph(1);
		GsSwapDispBuff();
		GsSortClear(0, 0, 0, ot);
		GsDrawOt(ot);
		if (frame == 20) cd_play(2);
		if (!DD_HAS_MULTI_LANGUAGE) cd_state[0] = cd_status();
		if (cd_state[0] == 0 && cd_state[1] == 1) {
			if (!DD_HAS_MULTI_LANGUAGE) toc_count = cd_check_toc();
			if (disk_type && toc_count) cd_set_da();
		}
		if (cd_state[0] != 2) cd_state[1] = cd_state[0];
	}
}
