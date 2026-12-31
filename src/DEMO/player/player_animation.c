/* Die-carried motion and player action/animation state in definition order. */
#include "dd/player.h"
#include <stdlib.h>
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/sound.h"

/* Die states 1, 2, 3 and 4 carry the player along +Z, +X, -Z and -X respectively. Returns true for any positive supporting die state. */
static int apply_demo_die_motion_to_player(int player)
{
	int die = players[player].ridden_die_index;
	if (die < 0)
		return 0;
	if (demo_dice_pool[die].state <= DIE_STATE_STANDING)
		return 0;
	switch (demo_dice_pool[die].state) {
	case DIE_STATE_ROLL_DOWN: players[player].coordinate.coord.t[2] += display_state.speed / 2; break;
	case DIE_STATE_ROLL_UP: players[player].coordinate.coord.t[2] -= display_state.speed / 2; break;
	case DIE_STATE_ROLL_RIGHT: players[player].coordinate.coord.t[0] += display_state.speed / 2; break;
	case DIE_STATE_ROLL_LEFT: players[player].coordinate.coord.t[0] -= display_state.speed / 2; break;
	}
	return 1;
}

void set_player_animation(int player, int animation, int offset)
{
	players[player].animation = (animation + 1) * 1000 + offset;
}

/* Apply button-selected poses only when the player has neither directional input nor a timed animation. */
static void apply_demo_player_idle_button_poses(int player)
{
	if (!get_demo_player_masked_input(player, 0xf000) && !players[player].animation) {
		if (demo_player_input_has_all_buttons(player, 8))
			set_mime_filter_input(player, 6, 4096);
		if (demo_player_input_has_all_buttons(player, 4))
			set_mime_filter_input(player, 7, 4096);
		if (demo_player_input_has_all_buttons(player, 2))
			set_mime_filter_input(player, 8, 4096);
		if (demo_player_input_has_all_buttons(player, 1))
			set_mime_filter_input(player, 9, 4096);
		if (demo_player_input_has_all_buttons(player, 0x10))
			set_mime_filter_input(player, 11, 4096);
		if (demo_player_input_has_all_buttons(player, 0x40))
			set_mime_filter_input(player, 20, 4096);
		if (demo_player_input_has_all_buttons(player, 0x20))
			set_mime_filter_input(player, 16, 4096);
		if (demo_player_input_has_all_buttons(player, 0x80))
			set_mime_filter_input(player, 10, 4096);
		if (demo_player_input_has_all_buttons(player, 0x100))
			set_mime_filter_input(player, 19, 4096);
		if (demo_player_input_has_all_buttons(player, 0x800))
			set_mime_filter_input(player, 21, 4096);
	}
}

/* Drive the timed pose and advance its countdown twice in mode 2. Channels 6 through 10 also support phase-dependent motion and input cancellation. */
static void advance_timed_demo_player_animation(int player, int scale)
{
	int animation = players[player].animation / 1000 - 1;
	int phase = players[player].animation % 1000;
	int count = 22 - (scale - 1) * 5;
	int i;
	for (i = 0; i < count; i++) {
		if (i == animation)
			set_mime_filter_input(player, animation, scale << 12);
		else
			set_mime_filter_input(player, i, 0);
	}
	if (animation >= 6 && animation <= 10) {
		if (phase > 110)
			players[player].coordinate.coord.t[1] -= scale * 128;
		if (phase > 112)
			players[player].rotation.vy += scale * 512;
		if (phase < 100 && demo_get_player_pad_state(player))
			players[player].animation = 0;
	}
	if (!phase || players[player].animation < 1000)
		players[player].animation = 0;
	else
		players[player].animation--;
	if (ginfo.mode == GAME_MODE_WARS) {
		phase--;
		if (!phase || players[player].animation < 1000)
			players[player].animation = 0;
		else
			players[player].animation--;
	}
}

/* Reset all 22 player MIME filter inputs without changing the animation countdown. */
void clear_demo_player_mime_inputs(int player)
{
	int i;
	for (i = 0; i < 22; i++)
		set_mime_filter_input(player, i, 0);
}

/* Blend action and movement poses each frame, staggering actor vertex rebuilds according to game mode and player index. */
static void update_demo_player_mime_animation(int player)
{
	int die;
	int scale = 1;
	if (ginfo.mode == GAME_MODE_WARS)
		scale = 2;
	if (players[player].animation)
		advance_timed_demo_player_animation(player, scale);
	else
		clear_demo_player_mime_inputs(player);
	if (ginfo.mode != GAME_MODE_WARS)
		apply_demo_player_idle_button_poses(player);
	if (players[player].ridden_die_index < 0 &&
	    (die = demo_board_cell_die_index(players[player].column, players[player].row)) >= 0 &&
	    !demo_dice_pool[die].state) {
		set_mime_filter_input(player, 14, 4096);
	} else if (demo_player_input_frame_has_all_buttons(player, 2, 0x200) &&
	           (players[player].ridden_die_index < 0 || (demo_dice_pool[players[player].ridden_die_index].object.attribute & 0x40000000))) {
		if (ginfo.frame % 24 < 12)
			set_mime_filter_input(player, 4, scale * 4096 * 6 / 5);
		else
			set_mime_filter_input(player, 5, scale * 4096 * 6 / 5);
	} else if (get_demo_player_masked_input(player, 0xf000) && !demo_player_input_has_all_buttons(player, 0x200)) {
		if (ginfo.frame % 24 < 6)
			set_mime_filter_input(player, 0, scale * 4096 * 7 / 5);
		else if (ginfo.frame % 24 < 12)
			set_mime_filter_input(player, 1, scale * 4096 * 7 / 5);
		else if (ginfo.frame % 24 < 18)
			set_mime_filter_input(player, 2, scale * 4096 * 7 / 5);
		else
			set_mime_filter_input(player, 3, scale * 4096 * 7 / 5);
	} else if ((ginfo.frame + player * 10) % 32 < 16) {
		if (players[player].animation || (ginfo.active_players < 3 && demo_get_player_pad_state(player)))
			set_mime_filter_input(player, 15, scale * 2048);
		else
			set_mime_filter_input(player, 15, scale * 4096);
	}
	if (!player_config->mode)
		update_mime_blend_weights(player, ginfo.frame);
	else
		update_mime_blend_weights(player, player_config->mode * 3600 - ginfo.frame);
	if (scale == 2) {
		if (ginfo.frame % player_config->player_count == player)
			rebuild_actor_mime_vertices(player + player_config->offset);
		else if ((ginfo.frame + 1) % player_config->player_count == player)
			rebuild_actor_mime_vertices(player + player_config->offset);
	} else if (ginfo.mode == GAME_MODE_PUZZLE || (ginfo.mode == GAME_MODE_TRIAL && ginfo.active_players == 1))
		rebuild_actor_mime_vertices(player + player_config->offset);
	else if (ginfo.frame % player_config->player_count == player)
		rebuild_actor_mime_vertices(player + player_config->offset);
}

/* Advance removal animations or resolve active players' die motion, pad input and grid movement before updating their poses and rotations. */
void update_demo_players_motion_and_animation(void)
{
    int count=0,i;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active<=0)update_demo_player_removal_animation(i);
        else {
            if(!players[i].cpu)count++;
            apply_demo_die_motion_to_player(i);
            apply_demo_player_directional_input_and_turn(i);
            if(demo_player_pad_just_pressed(i,0x20)) {
                play_demo_sound_effect(32);
                players[i].show_player_label=!players[i].show_player_label;
            }
            clamp_demo_player_to_board(i);
            update_demo_player_cell_from_position(i);
            demo_resolve_player_grid_motion(i);
            adjust_demo_player_position_to_die_or_ground(i);
            update_demo_player_mime_animation(i);
            demo_apply_rotation_to_coordinate(&players[i].rotation,&players[i].coordinate,DIE_STATE_STANDING);
        }
    }
    if(ginfo.mode==GAME_MODE_WARS && !count) {
        if(demo_aggregate_input_has_all_buttons(0x40)) {
            for(i=0;i<player_config->player_count;i++) {
                if(!players[i].cpu && demo_player_input_has_all_buttons(i,0x40)) {
                    display_state.speed=396;
                    break;
                }
            }
            if(i>=player_config->player_count)display_state.speed=saved_speed;
        } else display_state.speed=saved_speed;
    }
}
