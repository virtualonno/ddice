/* Multitap and controller input-history polling and edge-detection helpers. */
#include "dd/config.h"
#include "dd/player.h"
#include <sys/types.h>
#include <libtap.h>
#include "dd/state.h"


void init_multitap_input(void)
{
	InitTAP(tap_data0, 34, tap_data1, 34);
	StartTAP();
}

void advance_player_input_history(int player)
{
	int i;
	for (i = 49; i > 0; i--)
		players[player].history[i] = players[player].history[i - 1];
	players[player].history[0] = 0;
}

void rewind_player_input_history(int player)
{
	int i;
	for (i = 1; i < 50; i++)
		players[player].history[i - 1] = players[player].history[i];
}

void clear_previous_player_input(int player)
{
	players[player].history[1] = 0;
}

void clear_all_players_current_input(void)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] = 0;
}

void clear_older_player_input_history(int player)
{
	int i;
	for (i = 2; i < 50; i++)
		players[player].history[i] = 0;
}

int input_state_has_all_buttons(unsigned int state, unsigned int mask)
{
	return (state & mask) == mask;
}

int player_input_has_all_buttons(int player, unsigned int mask)
{
	return input_state_has_all_buttons(players[player].history[0], mask);
}

/* The original leaves the accumulated state uninitialized in both scans. */
int aggregate_input_has_all_buttons(unsigned int mask)
{
	int i;
	unsigned int state;
	for (i = 0; i < player_config->player_count; i++)
		state |= players[i].history[0];
	return input_state_has_all_buttons(state, mask);
}

int player_input_frame_has_all_buttons(int player, int frame, unsigned int mask)
{
	return input_state_has_all_buttons(players[player].history[frame], mask);
}

int player_or_combined_input_has_all_buttons(int player, unsigned int mask)
{
	if (!combined_input[0]) {
		if (player_input_has_all_buttons(player, mask))
			return 1;
	} else {
		if (player_input_has_all_buttons(0, mask) || player_input_has_all_buttons(1, mask))
			return 1;
	}
	return 0;
}

int first_player_holds_start_select(void)
{
	return player_input_has_all_buttons(0, 0x900);
}

int player_holds_parity_shoulder_chord(int player)
{
	if (player % 2 == 0 && player_input_has_all_buttons(player, 11) &&
	    !(players[player].history[0] & 4))
		return 1;
	if (player / 2 * 2 == player - 1 && player_input_has_all_buttons(player, 13) &&
	    !(players[player].history[0] & 2))
		return 1;
	return 0;
}

unsigned int mask_input_state(unsigned int state, unsigned int mask)
{
	return state & mask;
}

unsigned int get_masked_player_input(int player, unsigned int mask)
{
	return mask_input_state(players[player].history[0], mask);
}

int get_player_button_hold_frames(int player, unsigned int mask)
{
	int i;
	for (i = 1; i < 50; i++) {
		if (!player_input_frame_has_all_buttons(player, i, mask))
			break;
	}
	return i;
}

int get_player_pad_state(int player)
{
	return (unsigned short)players[player].history[0];
}

unsigned short get_combined_pad_state(void)
{
	int i;
	unsigned int state;
	for (i = 0; i < player_config->player_count; i++)
		state |= players[i].history[0];
	return state;
}

int player_pad_just_pressed(int player, unsigned int mask)
{
	return !(players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

int any_player_pad_just_pressed(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (player_pad_just_pressed(i, mask))
			return 1;
	return 0;
}

int player_or_combined_pad_just_pressed(int player, unsigned int mask)
{
	if (!combined_input[0]) {
		if (player_pad_just_pressed(player, mask))
			return 1;
	} else {
		if (player_pad_just_pressed(0, mask) || player_pad_just_pressed(1, mask))
			return 1;
	}
	return 0;
}

int player_pad_held(int player, unsigned int mask)
{
	return (players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

int any_player_pad_held(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (player_pad_held(i, mask))
			return 1;
	return 0;
}

int player_pad_just_released(int player, unsigned int mask)
{
	return (players[player].history[1] & mask) &&
	       !(players[player].history[0] & mask);
}

int any_player_pad_just_released(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (player_pad_just_released(i, mask))
			return 1;
	return 0;
}

int player_pad_repressed_after_one_frame(int player, unsigned int mask)
{
	return (players[player].history[2] & mask) &&
	       !(players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

void set_player_pad_bits(int player, unsigned int mask)
{
	players[player].history[0] |= mask;
}

void set_player_pad_history_bits(int player, int frame, unsigned int mask)
{
	players[player].history[frame] |= mask;
}

void set_all_players_pad_bits(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] |= mask;
}

void clear_player_pad_bits(int player, unsigned int mask)
{
	players[player].history[0] &= ~mask;
}

void clear_player_pad_history_bits(int player, int frame, unsigned int mask)
{
	players[player].history[frame] &= ~mask;
}

void clear_all_players_pad_bits(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] &= ~mask;
}

/* Poll both ports after advancing each player's input history. */
int poll_game_continue(void)
{
	int i;

	for (i = 0; i < player_config->player_count; i++)
	advance_player_input_history(i);
	if ((tap_data0[1] >> 4) == 8 && (tap_data1[1] >> 4) == 8 &&
		!tap_data0[0] && !tap_data1[0]) {
		for (i = 0; i < player_config->player_count; i++) {
			if ((tap_data0[3 + i * 8] >> 4) != 1)
				players[i].history[0] = 
					~(tap_data0[4 + i * 8] << 8) &
					~tap_data0[5 + i * 8] & ~tap_data0[2 + i * 8] & ~(tap_data0[2 + i * 8] << 8) & ~0x200;
			else
				players[i].history[0] = 0;
			if ((tap_data0[3 + i * 8] >> 4) == 5) {
				players[i].history[0] = (players[i].history[0] & 0xff61) |
					((~tap_data0[5 + i * 8] >> 1) & 8) | ((~tap_data0[5 + i * 8] << 1) & 0x10) |
					((~tap_data0[5 + i * 8] >> 6) & 2) | (((unsigned char)~tap_data0[5 + i * 8] << 1) & 4) |
					((~tap_data0[5 + i * 8] << 5) & 0x80);
			}
		}
		if ((tap_data1[3] >> 4) != 1)
			players[4].history[0] = 
				~(tap_data1[4] << 8) &
				~tap_data1[5] & ~tap_data1[2] & ~(tap_data1[2] << 8) & ~0x200;
		else
			players[4].history[0] = 0;
		if ((tap_data1[3] >> 4) == 5) {
			players[4].history[0] = (players[4].history[0] & 0xff61) |
				((~tap_data1[5] >> 1) & 8) | ((~tap_data1[5] << 1) & 0x10) |
				((~tap_data1[5] >> 6) & 2) | (((unsigned char)~tap_data1[5] << 1) & 4) |
				((~tap_data1[5] << 5) & 0x80);
		}
	} else if ((tap_data0[1] >> 4) == 8 && !tap_data0[0]) {
		for (i = 0; i < player_config->player_count; i++) {
			if ((tap_data0[3 + i * 8] >> 4) != 1)
				players[i].history[0] = 
					~(tap_data0[4 + i * 8] << 8) &
					~tap_data0[5 + i * 8] & ~tap_data0[2 + i * 8] & ~(tap_data0[2 + i * 8] << 8) & ~0x200;
			else
				players[i].history[0] = 0;
			if ((tap_data0[3 + i * 8] >> 4) == 5) {
				players[i].history[0] = (players[i].history[0] & 0xff61) |
					((~tap_data0[5 + i * 8] >> 1) & 8) | ((~tap_data0[5 + i * 8] << 1) & 0x10) |
					((~tap_data0[5 + i * 8] >> 6) & 2) | (((unsigned char)~tap_data0[5 + i * 8] << 1) & 4) |
					((~tap_data0[5 + i * 8] << 5) & 0x80);
			}
		}
		if (!tap_data1[0] && (tap_data1[1] >> 4) != 1)
			players[4].history[0] = 
				~(tap_data1[2] << 8) &
				~tap_data1[3] & ~0x200;
		else
			players[4].history[0] = 0;
		if ((tap_data1[1] >> 4) == 5) {
			players[4].history[0] = (players[4].history[0] & 0xff61) |
				((~tap_data1[3] >> 1) & 8) | ((~tap_data1[3] << 1) & 0x10) |
				((~tap_data1[3] >> 6) & 2) | (((unsigned char)~tap_data1[3] << 1) & 4) |
				((~tap_data1[3] << 5) & 0x80);
		}
	} else if ((tap_data1[1] >> 4) == 8 && !tap_data1[0]) {
		if (!tap_data0[0] && (tap_data0[1] >> 4) != 1)
			players[0].history[0] = 
				~(tap_data0[2] << 8) &
				~tap_data0[3] & ~0x200;
		else
			players[0].history[0] = 0;
		if ((tap_data0[1] >> 4) == 5) {
			players[0].history[0] = (players[0].history[0] & 0xff61) |
				((~tap_data0[3] >> 1) & 8) | ((~tap_data0[3] << 1) & 0x10) |
				((~tap_data0[3] >> 6) & 2) | (((unsigned char)~tap_data0[3] << 1) & 4) |
				((~tap_data0[3] << 5) & 0x80);
		}
		for (i = 0; i < player_config->player_count - 1; i++) {
			if (!tap_data1[2 + i * 8] && (tap_data1[3 + i * 8] >> 4) != 1)
				players[i + 1].history[0] = 
					~(tap_data1[4 + i * 8] << 8) &
					~tap_data1[5 + i * 8] & ~tap_data1[2 + i * 8] & ~(tap_data1[2 + i * 8] << 8) & ~0x200;
			else
				players[i + 1].history[0] = 0;
			if ((tap_data1[3 + i * 8] >> 4) == 5) {
				players[i + 1].history[0] = (players[i + 1].history[0] & 0xff61) |
					((~tap_data1[5 + i * 8] >> 1) & 8) | ((~tap_data1[5 + i * 8] << 1) & 0x10) |
					((~tap_data1[5 + i * 8] >> 6) & 2) | (((unsigned char)~tap_data1[5 + i * 8] << 1) & 4) |
					((~tap_data1[5 + i * 8] << 5) & 0x80);
			}
		}
	} else {
		if (!tap_data0[0] && (tap_data0[1] >> 4) != 1)
			players[0].history[0] = 
				~(tap_data0[2] << 8) &
				~tap_data0[3] & ~0x200;
		else
			players[0].history[0] = 0;
		if ((tap_data0[1] >> 4) == 5) {
			players[0].history[0] = (players[0].history[0] & 0xff61) |
				((~tap_data0[3] >> 1) & 8) | ((~tap_data0[3] << 1) & 0x10) |
				((~tap_data0[3] >> 6) & 2) | (((unsigned char)~tap_data0[3] << 1) & 4) |
				((~tap_data0[3] << 5) & 0x80);
		}
		if (!tap_data1[0] && (tap_data1[1] >> 4) != 1)
			players[1].history[0] = 
				~(tap_data1[2] << 8) &
				~tap_data1[3] & ~0x200;
		else
			players[1].history[0] = 0;
		if ((tap_data1[1] >> 4) == 5) {
			players[1].history[0] = (players[1].history[0] & 0xff61) |
				((~tap_data1[3] >> 1) & 8) | ((~tap_data1[3] << 1) & 0x10) |
				((~tap_data1[3] >> 6) & 2) | (((unsigned char)~tap_data1[3] << 1) & 4) |
				((~tap_data1[3] << 5) & 0x80);
		}
	}
#if DD_PAL_ATTRACT
	clear_all_players_pad_bits(4);
	clear_all_players_pad_bits(1);
	clear_all_players_pad_bits(8);
	clear_all_players_pad_bits(2);
	return !player_input_has_all_buttons(0, 0x8000);
#else
	return !player_input_has_all_buttons(0, 0x900);
#endif
}
