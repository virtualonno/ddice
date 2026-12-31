/* Board limits, die-relative positioning and cell updates in definition order. */
#include "dd/player.h"
#include "dd/controls.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/sound.h"

static inline unsigned int held(int player, unsigned int mask)
{
	return players[player].history[0] & mask;
}

#define LIMIT(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define ABS(x) ((x) < 0 ? 0 - (x) : (x))
short player_target_angle[5];

/* Keep the player's horizontal position within the playable board limits. */
void clamp_player_to_board_bounds(int player)
{
	players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], 0, player_config->width * 1060 - 60);
	players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], 0, player_config->depth * 1060 - 60);
}

/* Keep the player at least 560 units inside each board edge. */
void clamp_player_to_inset_board_bounds(int player)
{
	players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], 560, player_config->width * 1060 - 560);
	players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], 560, player_config->depth * 1060 - 560);
}

/* Move one unit toward the cell center along an idle axis, preferring Z when both axes are idle. */
void nudge_player_toward_cell_center_on_idle_axis(int player)
{
	int center;
	if (!held(player, 0x1000) && !held(player, 0x4000)) {
		center = players[player].row * 1060 + 530;
		if (players[player].coordinate.coord.t[2] > center)
			players[player].coordinate.coord.t[2]--;
		else if (players[player].coordinate.coord.t[2] < center)
			players[player].coordinate.coord.t[2]++;
	} else if (!held(player, 0x2000) && !held(player, 0x8000)) {
		center = players[player].column * 1060 + 530;
		if (players[player].coordinate.coord.t[0] > center)
			players[player].coordinate.coord.t[0]--;
		else if (players[player].coordinate.coord.t[0] < center)
			players[player].coordinate.coord.t[0]++;
	}
}

/* Constrain the player to the supporting die and approach its top or ground height. Synchronize cell coordinates when the die is stationary. */
void adjust_player_position_to_die_or_ground(int player)
{
	int die = players[player].ridden_die_index;
	int x = dice_pool[die].coordinate.coord.t[0];
	int z = dice_pool[die].coordinate.coord.t[2];
	if (die >= 0) {
		players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], x - 500, x + 500);
		players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], z - 500, z + 500);
		if (players[player].coordinate.coord.t[1] > dice_pool[die].coordinate.coord.t[1] - 500) {
			players[player].coordinate.coord.t[1] = ginfo.mode == GAME_MODE_WARS ? players[player].coordinate.coord.t[1] - 200 : players[player].coordinate.coord.t[1] - 100;
			if (players[player].coordinate.coord.t[1] < dice_pool[die].coordinate.coord.t[1] - 500)
				players[player].coordinate.coord.t[1] = dice_pool[die].coordinate.coord.t[1] - 500;
		} else if (players[player].coordinate.coord.t[1] < dice_pool[die].coordinate.coord.t[1] - 500) {
			players[player].coordinate.coord.t[1] = ginfo.mode == GAME_MODE_WARS ? players[player].coordinate.coord.t[1] + 200 : players[player].coordinate.coord.t[1] + 100;
			if (players[player].coordinate.coord.t[1] > dice_pool[die].coordinate.coord.t[1] - 500)
				players[player].coordinate.coord.t[1] = dice_pool[die].coordinate.coord.t[1] - 500;
		}
		if (!dice_pool[die].state) {
			players[player].column = dice_pool[die].column;
			players[player].target_x = players[player].column;
			players[player].row = dice_pool[die].row;
			players[player].target_y = players[player].row;
		}
	} else {
		if (players[player].coordinate.coord.t[1] > 1000) {
			if (ginfo.mode == GAME_MODE_WARS)
				players[player].coordinate.coord.t[1] -= 200;
			else
				players[player].coordinate.coord.t[1] -= 100;
			if (players[player].coordinate.coord.t[1] < 1000)
				players[player].coordinate.coord.t[1] = 1000;
		} else if (players[player].coordinate.coord.t[1] < 1000) {
			if (ginfo.mode == GAME_MODE_WARS)
				players[player].coordinate.coord.t[1] += 200;
			else
				players[player].coordinate.coord.t[1] += 100;
			if (players[player].coordinate.coord.t[1] > 1000)
				players[player].coordinate.coord.t[1] = 1000;
		}
	}
}

/* Preserve the previous cell as the target before converting world coordinates to the current board cell. */
void update_player_cell_from_position(int player)
{
	int x = players[player].coordinate.coord.t[0] / 1060;
	int z = players[player].coordinate.coord.t[2] / 1060;
	players[player].target_x = players[player].column;
	players[player].target_y = players[player].row;
	players[player].column = x;
	players[player].row = z;
}


/* Play the confirmation sound and invert the player's toggle flag on confirm input. */
void toggle_player_flag_on_confirm_with_sound(int player)
{
	if (player_pad_just_pressed(player, DD_PAD_CONFIRM)) {
		play_demo_sound_at_player(32, ginfo.sound_volume, 0, player);
		players[player].show_player_label = !players[player].show_player_label;
	}
}

/* Apply eight-way movement and turn toward the requested facing. Opposite input can reverse the player's die within its timing window. */
void apply_player_directional_input_and_turn(int player)
{
	int speed = display_state.speed;
	int limit = (1060 / speed) * 3 / 5;
	int die = players[player].ridden_die_index;
	if (player_input_has_all_buttons(player, 0x1000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[2] += speed;
		player_target_angle[player] = 2048;
		if (die >= 0 && dice_pool[die].color == player && dice_pool[die].state == DIE_STATE_ROLL_UP && dice_pool[die].timer > -limit)
			dice_pool[die].state = DIE_STATE_ROLL_DOWN;
	} else if (player_input_has_all_buttons(player, 0x4000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[2] -= speed;
		player_target_angle[player] = 0;
		if (die >= 0 && dice_pool[die].color == player && dice_pool[die].state == DIE_STATE_ROLL_DOWN && dice_pool[die].timer < limit)
			dice_pool[die].state = DIE_STATE_ROLL_UP;
	}
	if (player_input_has_all_buttons(player, 0x2000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[0] += speed;
		if (player_input_has_all_buttons(player, 0x1000)) {
			player_target_angle[player] = 2560;
			players[player].step = speed - speed * 3 / 10;
			players[player].coordinate.coord.t[0] -= speed * 3 / 10;
			players[player].coordinate.coord.t[2] -= speed * 3 / 10;
		} else if (player_input_has_all_buttons(player, 0x4000)) {
			player_target_angle[player] = 3584;
			players[player].step = speed - speed * 3 / 10;
			players[player].coordinate.coord.t[0] -= speed * 3 / 10;
			players[player].coordinate.coord.t[2] += speed * 3 / 10;
		} else
			player_target_angle[player] = 3072;
		if (die >= 0 && dice_pool[die].color == player && dice_pool[die].state == DIE_STATE_ROLL_LEFT && dice_pool[die].timer > -limit)
			dice_pool[die].state = DIE_STATE_ROLL_RIGHT;
	} else if (player_input_has_all_buttons(player, 0x8000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[0] -= speed;
		if (player_input_has_all_buttons(player, 0x1000)) {
			player_target_angle[player] = 1536;
			players[player].step = speed - speed * 3 / 10;
			players[player].coordinate.coord.t[0] += speed * 3 / 10;
			players[player].coordinate.coord.t[2] -= speed * 3 / 10;
		} else if (player_input_has_all_buttons(player, 0x4000)) {
			player_target_angle[player] = 512;
			players[player].step = speed - speed * 3 / 10;
			players[player].coordinate.coord.t[0] += speed * 3 / 10;
			players[player].coordinate.coord.t[2] += speed * 3 / 10;
		} else
			player_target_angle[player] = 1024;
		if (die >= 0 && dice_pool[die].color == player && dice_pool[die].state == DIE_STATE_ROLL_RIGHT && dice_pool[die].timer < limit)
			dice_pool[die].state = DIE_STATE_ROLL_LEFT;
	}
	if (players[player].rotation.vy != player_target_angle[player]) {
		if (ABS(players[player].rotation.vy - player_target_angle[player]) == 4096)
			players[player].rotation.vy = 0;
		else {
			if (ABS(player_target_angle[player] - players[player].rotation.vy) > 2048) {
				if (player_target_angle[player] < players[player].rotation.vy)
					players[player].rotation.vy += ginfo.mode == GAME_MODE_WARS ? 512 : 256;
				else if (player_target_angle[player] > players[player].rotation.vy)
					players[player].rotation.vy -= ginfo.mode == GAME_MODE_WARS ? 512 : 256;
			} else {
				if (player_target_angle[player] < players[player].rotation.vy)
					players[player].rotation.vy -= ginfo.mode == GAME_MODE_WARS ? 512 : 256;
				else if (player_target_angle[player] > players[player].rotation.vy)
					players[player].rotation.vy += ginfo.mode == GAME_MODE_WARS ? 512 : 256;
			}
			if (players[player].rotation.vy < 0)
				players[player].rotation.vy += 4096;
			else if (players[player].rotation.vy > 4096)
				players[player].rotation.vy -= 4096;
		}
	}
}
