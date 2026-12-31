/* Die-carried motion and player action/animation state in definition order. */
#include "dd/player.h"
#include <stdlib.h>
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/sound.h"

/* Die states 1, 2, 3 and 4 carry the player along +Z, +X, -Z and -X respectively. Returns nonzero for any positive supporting die state. */
static int move_player_with_rolling_die(int player)
{
	int die = players[player].ridden_die_index;
	if (die < 0 || dice_pool[die].state <= DIE_STATE_STANDING)
		return 0;
	switch (dice_pool[die].state) {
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

/* Select the first matching button pose only when no direction or timed animation is active. */
static void apply_idle_player_button_poses(int player)
{
	if (!get_masked_player_input(player, 0xf000) && !players[player].animation) {
		if (player_input_has_all_buttons(player, DD_PAD_CONFIRM))
			set_mime_filter_input(player, 16, 4096);
		else if (player_input_has_all_buttons(player, 8))
			set_mime_filter_input(player, 6, 4096);
		else if (player_input_has_all_buttons(player, 4))
			set_mime_filter_input(player, 7, 4096);
		else if (player_input_has_all_buttons(player, 2))
			set_mime_filter_input(player, 8, 4096);
		else if (player_input_has_all_buttons(player, 1))
			set_mime_filter_input(player, 9, 4096);
		else if (player_input_has_all_buttons(player, DD_PAD_AUX))
			set_mime_filter_input(player, 10, 4096);
		else if (player_input_has_all_buttons(player, DD_PAD_ALT))
			set_mime_filter_input(player, 11, 4096);
		else if (player_input_has_all_buttons(player, DD_PAD_CANCEL))
			set_mime_filter_input(player, 20, 4096);
		else if (player_input_has_all_buttons(player, 0x100))
			set_mime_filter_input(player, 19, 4096);
		else if (player_input_has_all_buttons(player, 0x800))
			set_mime_filter_input(player, 21, 4096);
	}
}

/* Apply the timed MIME pose and advance its countdown twice in mode 2. Poses 6 through 10 allow input cancellation below phase 100. */
static void advance_timed_player_animation(int player, int scale)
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
		if (phase < 100 && get_player_pad_state(player))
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

/* Clear all player pose inputs without changing the timed animation countdown. */
void clear_player_mime_filter_inputs(int player)
{
	int i;
	for (i = 0; i < 22; i++)
		set_mime_filter_input(player, i, 0);
}

/* Blend action, movement and idle poses each frame; stagger vertex rebuilds across players unless the mode requires immediate updates. */
static void update_player_mime_animation(int player)
{
	int die;
	int scale = 1;
	if (ginfo.mode == GAME_MODE_WARS)
		scale = 2;
	if (players[player].animation)
		advance_timed_player_animation(player, scale);
	else
		clear_player_mime_filter_inputs(player);
	if (ginfo.mode != GAME_MODE_WARS)
		apply_idle_player_button_poses(player);
	if (players[player].ridden_die_index < 0 &&
	    (die = board_cell_die_index(players[player].column, players[player].row)) >= 0 &&
	    !dice_pool[die].state) {
		set_mime_filter_input(player, 14, 4096);
	} else if (player_input_frame_has_all_buttons(player, 2, 0x200) &&
	           (players[player].ridden_die_index < 0 || (dice_pool[players[player].ridden_die_index].object.attribute & 0x40000000))) {
		if (ginfo.frame % 24 < 12)
			set_mime_filter_input(player, 4, scale * 4096 * 6 / 5);
		else
			set_mime_filter_input(player, 5, scale * 4096 * 6 / 5);
	} else if (get_masked_player_input(player, 0xf000) && !player_input_has_all_buttons(player, 0x200)) {
		if (ginfo.frame % 24 < 6)
			set_mime_filter_input(player, 0, scale * 4096 * 7 / 5);
		else if (ginfo.frame % 24 < 12)
			set_mime_filter_input(player, 1, scale * 4096 * 7 / 5);
		else if (ginfo.frame % 24 < 18)
			set_mime_filter_input(player, 2, scale * 4096 * 7 / 5);
		else
			set_mime_filter_input(player, 3, scale * 4096 * 7 / 5);
	} else if ((ginfo.frame + player * 10) % 32 < 16) {
		if (players[player].animation || (ginfo.active_players < 3 && get_player_pad_state(player)))
			set_mime_filter_input(player, 15, scale * 2048);
		else
			set_mime_filter_input(player, 15, scale * 4096);
	}
	if (!player_config->mode)
		update_mime_blend_weights(player, ginfo.frame);
	else
		update_mime_blend_weights(player, player_config->mode * 3600 - ginfo.frame);
	if (ginfo.mode == GAME_MODE_PUZZLE || (ginfo.mode == GAME_MODE_TRIAL && ginfo.active_players == 1))
		rebuild_actor_mime_vertices(player + player_config->offset);
	else if (ginfo.frame % player_config->player_count == player)
		rebuild_actor_mime_vertices(player + player_config->offset);
}

/* Advance one player's movement and animation, returning one for an active human player and zero otherwise. */
static int update_player_movement_and_actions(int player)
{
	if (players[player].active <= 0) {
		update_player_removal_animation(player);
		return 0;
	}
	move_player_with_rolling_die(player);
	apply_player_directional_input_and_turn(player);
	if (player_pad_just_pressed(player, DD_PAD_CONFIRM)) {
		play_demo_sound_at_player(32, ginfo.sound_volume, 0, player);
		players[player].show_player_label = !players[player].show_player_label;
	}
	clamp_player_to_board_bounds(player);
	update_player_cell_from_position(player);
	resolve_player_cell_movement(player);
	adjust_player_position_to_die_or_ground(player);
	update_player_mime_animation(player);
	return !players[player].cpu;
}

/* Update all players and apply the mode 2 speed override when no active human players remain. */
void update_all_player_actions(void)
{
	int count = 0;
	int dir = ginfo.active_players == 1 ? 0 : rand() % 2;
	int i;
	if (dir) {
		for (i = 0; i < player_config->player_count; i++)
			count += update_player_movement_and_actions(i);
	} else {
		for (i = player_config->player_count - 1; i >= 0; i--)
			count += update_player_movement_and_actions(i);
	}
	if (ginfo.mode != GAME_MODE_WARS) {
		for (i = 0; i < player_config->player_count; i++) {
			if (players[i].active > 0)
				apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate);
		}
	}
	if (ginfo.mode == GAME_MODE_WARS && !count) {
		if (aggregate_input_has_all_buttons(DD_PAD_CANCEL)) {
			for (i = 0; i < player_config->player_count; i++) {
				if (!players[i].cpu && player_input_has_all_buttons(i, DD_PAD_CANCEL)) {
					display_state.speed = 4 * (2 * SPEED_MIN - 1);
					break;
				}
			}
			if (i >= player_config->player_count)
				display_state.speed = saved_speed;
		} else {
			display_state.speed = saved_speed;
		}
	}
}
