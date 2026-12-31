/* Board limits, die-relative positioning and cell updates in definition order. */
#include "dd/player.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/sound.h"

static inline unsigned int held(int player, unsigned int mask)
{
	return players[player].history[0] & mask;
}

#define LIMIT(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define ABS(x) ((x) < 0 ? 0 - (x) : (x))
short player_target_angle[5];

void clamp_demo_player_to_board(int player)
{
	players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], 0, player_config->width * 1060 - 60);
	players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], 0, player_config->depth * 1060 - 60);
}

void clamp_demo_player_to_inset_board(int player)
{
	players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], 560, player_config->width * 1060 - 560);
	players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], 560, player_config->depth * 1060 - 560);
}

void nudge_demo_player_toward_cell_center_on_idle_axis(int player)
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

void adjust_demo_player_position_to_die_or_ground(int player)
{
	int die = players[player].ridden_die_index;
	int x = demo_dice_pool[die].coordinate.coord.t[0];
	int z = demo_dice_pool[die].coordinate.coord.t[2];
	if (die >= 0) {
		players[player].coordinate.coord.t[0] = LIMIT(players[player].coordinate.coord.t[0], x - 500, x + 500);
		players[player].coordinate.coord.t[2] = LIMIT(players[player].coordinate.coord.t[2], z - 500, z + 500);
		if (players[player].coordinate.coord.t[1] > demo_dice_pool[die].coordinate.coord.t[1] - 500) {
			players[player].coordinate.coord.t[1] = ginfo.mode == GAME_MODE_WARS ? players[player].coordinate.coord.t[1] - 200 : players[player].coordinate.coord.t[1] - 100;
			if (players[player].coordinate.coord.t[1] < demo_dice_pool[die].coordinate.coord.t[1] - 500)
				players[player].coordinate.coord.t[1] = demo_dice_pool[die].coordinate.coord.t[1] - 500;
		} else if (players[player].coordinate.coord.t[1] < demo_dice_pool[die].coordinate.coord.t[1] - 500) {
			players[player].coordinate.coord.t[1] = ginfo.mode == GAME_MODE_WARS ? players[player].coordinate.coord.t[1] + 200 : players[player].coordinate.coord.t[1] + 100;
			if (players[player].coordinate.coord.t[1] > demo_dice_pool[die].coordinate.coord.t[1] - 500)
				players[player].coordinate.coord.t[1] = demo_dice_pool[die].coordinate.coord.t[1] - 500;
		}
		if (!demo_dice_pool[die].state) {
			players[player].column = demo_dice_pool[die].column;
			players[player].target_x = players[player].column;
			players[player].row = demo_dice_pool[die].row;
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

void update_demo_player_cell_from_position(int player)
{
	int x = players[player].coordinate.coord.t[0] / 1060;
	int z = players[player].coordinate.coord.t[2] / 1060;
	players[player].target_x = players[player].column;
	players[player].target_y = players[player].row;
	players[player].column = x;
	players[player].row = z;
}


void handle_demo_player_toggle_input_and_sound(int player)
{
	if (demo_player_pad_just_pressed(player, 0x20)) {
		play_demo_sound_effect(32);
		players[player].show_player_label = !players[player].show_player_label;
	}
}

void apply_demo_player_directional_input_and_turn(int player)
{
	int speed = display_state.speed;
	int limit = (1060 / speed) * 3 / 5;
	int die = players[player].ridden_die_index;
	if (demo_player_input_has_all_buttons(player, 0x1000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[2] += speed;
		player_target_angle[player] = 2048;
		if (die >= 0 && demo_dice_pool[die].color == player && demo_dice_pool[die].state == DIE_STATE_ROLL_UP && demo_dice_pool[die].timer > -limit)
			demo_dice_pool[die].state = DIE_STATE_ROLL_DOWN;
	} else if (demo_player_input_has_all_buttons(player, 0x4000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[2] -= speed;
		player_target_angle[player] = 0;
		if (die >= 0 && demo_dice_pool[die].color == player && demo_dice_pool[die].state == DIE_STATE_ROLL_DOWN && demo_dice_pool[die].timer < limit)
			demo_dice_pool[die].state = DIE_STATE_ROLL_UP;
	}
	if (demo_player_input_has_all_buttons(player, 0x2000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[0] += speed;
		if (demo_player_input_has_all_buttons(player, 0x1000)) {
			player_target_angle[player] = 2560;
			players[player].step = speed * 7 / 10;
			players[player].coordinate.coord.t[0] -= speed * 3 / 10;
			players[player].coordinate.coord.t[2] -= speed * 3 / 10;
		} else if (demo_player_input_has_all_buttons(player, 0x4000)) {
			player_target_angle[player] = 3584;
			players[player].step = speed * 7 / 10;
			players[player].coordinate.coord.t[0] -= speed * 3 / 10;
			players[player].coordinate.coord.t[2] += speed * 3 / 10;
		} else
			player_target_angle[player] = 3072;
		if (die >= 0 && demo_dice_pool[die].color == player && demo_dice_pool[die].state == DIE_STATE_ROLL_LEFT && demo_dice_pool[die].timer > -limit)
			demo_dice_pool[die].state = DIE_STATE_ROLL_RIGHT;
	} else if (demo_player_input_has_all_buttons(player, 0x8000)) {
		players[player].step = speed;
		players[player].coordinate.coord.t[0] -= speed;
		if (demo_player_input_has_all_buttons(player, 0x1000)) {
			player_target_angle[player] = 1536;
			players[player].step = speed * 7 / 10;
			players[player].coordinate.coord.t[0] += speed * 3 / 10;
			players[player].coordinate.coord.t[2] -= speed * 3 / 10;
		} else if (demo_player_input_has_all_buttons(player, 0x4000)) {
			player_target_angle[player] = 512;
			players[player].step = speed * 7 / 10;
			players[player].coordinate.coord.t[0] += speed * 3 / 10;
			players[player].coordinate.coord.t[2] += speed * 3 / 10;
		} else
			player_target_angle[player] = 1024;
		if (die >= 0 && demo_dice_pool[die].color == player && demo_dice_pool[die].state == DIE_STATE_ROLL_RIGHT && demo_dice_pool[die].timer < limit)
			demo_dice_pool[die].state = DIE_STATE_ROLL_LEFT;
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
