/* Pad sampling and per-player input history for attract mode. */
#include "dd/player.h"
#include <sys/types.h>
#include <libetc.h>
#include <libtap.h>
#include <string.h>
#include "dd/state.h"
#include "dd/demo.h"


void init_demo_multitap(void)
{
	InitTAP(tap_data0, 34, tap_data1, 34);
	StartTAP();
}

void advance_demo_player_input_history(int player)
{
	int i;
	for (i = 49; i > 0; i--)
		players[player].history[i] = players[player].history[i - 1];
	players[player].history[0] = 0;
}

void rewind_demo_player_input_history(int player)
{
	int i;
	for (i = 1; i < 50; i++)
		players[player].history[i - 1] = players[player].history[i];
}

void clear_demo_previous_player_input(int player)
{
	players[player].history[1] = 0;
}

void clear_demo_all_players_current_input(void)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] = 0;
}

void clear_demo_older_player_input_history(int player)
{
	int i;
	for (i = 2; i < 50; i++)
		players[player].history[i] = 0;
}

int demo_input_state_has_all_buttons(unsigned int state, unsigned int mask)
{
	return (state & mask) == mask;
}

int demo_player_input_has_all_buttons(int player, unsigned int mask)
{
	return demo_input_state_has_all_buttons(players[player].history[0], mask);
}

/* The original leaves the accumulated state uninitialized in both scans. */
int demo_aggregate_input_has_all_buttons(unsigned int mask)
{
	int i;
	unsigned int state;
	for (i = 0; i < player_config->player_count; i++)
		state |= players[i].history[0];
	return demo_input_state_has_all_buttons(state, mask);
}

int demo_player_input_frame_has_all_buttons(int player, int frame, unsigned int mask)
{
	return demo_input_state_has_all_buttons(players[player].history[frame], mask);
}



unsigned int mask_demo_input_state(unsigned int state, unsigned int mask)
{
	return state & mask;
}

unsigned int get_demo_player_masked_input(int player, unsigned int mask)
{
	return mask_demo_input_state(players[player].history[0], mask);
}

int get_demo_player_pad_hold_frames(int player, unsigned int mask)
{
	int i;
	for (i = 1; i < 50; i++) {
		if (!demo_player_input_frame_has_all_buttons(player, i, mask))
			break;
	}
	return i;
}

int demo_get_player_pad_state(int player)
{
	return (unsigned short)players[player].history[0];
}

unsigned short get_demo_aggregate_current_input(void)
{
	int i;
	unsigned int state;
	for (i = 0; i < player_config->player_count; i++)
		state |= players[i].history[0];
	return state;
}

int demo_player_pad_just_pressed(int player, unsigned int mask)
{
	return !(players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

int demo_any_player_pad_just_pressed(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (demo_player_pad_just_pressed(i, mask))
			return 1;
	return 0;
}

int demo_player_pad_held(int player, unsigned int mask)
{
	return (players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

int demo_any_player_pad_held(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (demo_player_pad_held(i, mask))
			return 1;
	return 0;
}

int demo_player_pad_just_released(int player, unsigned int mask)
{
	return (players[player].history[1] & mask) &&
	       !(players[player].history[0] & mask);
}

int demo_any_player_pad_just_released(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		if (demo_player_pad_just_released(i, mask))
			return 1;
	return 0;
}

int demo_player_pad_repressed_after_one_frame(int player, unsigned int mask)
{
	return (players[player].history[2] & mask) &&
	       !(players[player].history[1] & mask) &&
	       (players[player].history[0] & mask);
}

void demo_set_player_pad_bits(int player, unsigned int mask)
{
	players[player].history[0] |= mask;
}

void demo_set_player_pad_history_bits(int player, int frame, unsigned int mask)
{
	players[player].history[frame] |= mask;
}

void demo_set_all_players_pad_bits(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] |= mask;
}

void demo_clear_player_pad_bits(int player, unsigned int mask)
{
	players[player].history[0] &= ~mask;
}

void demo_clear_player_pad_history_bits(int player, int frame, unsigned int mask)
{
	players[player].history[frame] &= ~mask;
}

void demo_clear_all_players_pad_bits(unsigned int mask)
{
	int i;
	for (i = 0; i < player_config->player_count; i++)
		players[i].history[0] &= ~mask;
}

/* Per-frame pad read through the multitap buffers into each player's
 * direction word; the demo build also masks out the four shoulder buttons. */
int poll_demo_pads(void)
{
	int i;

	for (i = 0; i < player_config->player_count; i++)
		advance_demo_player_input_history(i);
	if ((tap_data0[1] >> 4) == 8 && (tap_data1[1] >> 4) == 8 &&
		!tap_data0[0] && !tap_data1[0]) {
		for (i = 0; i < player_config->player_count; i++) {
			if ((tap_data0[3 + i * 8] >> 4) != 1)
				players[i].history[0] = 
					~((tap_data0[4 + i * 8] << 8) | tap_data0[5 + i * 8]) &
					~tap_data0[2 + i * 8] & ~(tap_data0[2 + i * 8] << 8) & ~0x200;
			else
				players[i].history[0] = 0;
		}
		if ((tap_data1[3] >> 4) != 1)
			players[4].history[0] = 
				~((tap_data1[4] << 8) | tap_data1[5]) &
					~tap_data1[2] & ~(tap_data1[2] << 8) & ~0x200;
		else
			players[4].history[0] = 0;
	} else if ((tap_data0[1] >> 4) == 8 && !tap_data0[0]) {
		for (i = 0; i < player_config->player_count; i++) {
			if ((tap_data0[3 + i * 8] >> 4) != 1)
				players[i].history[0] = 
					~((tap_data0[4 + i * 8] << 8) | tap_data0[5 + i * 8]) &
					~tap_data0[2 + i * 8] & ~(tap_data0[2 + i * 8] << 8) & ~0x200;
			else
				players[i].history[0] = 0;
		}
		if (!tap_data1[0] && (tap_data1[1] >> 4) != 1)
			players[4].history[0] = 
				~((tap_data1[2] << 8) | tap_data1[3]) & ~0x200;
		else
			players[4].history[0] = 0;
	} else if ((tap_data1[1] >> 4) == 8 && !tap_data1[0]) {
		if (!tap_data0[0] && (tap_data0[1] >> 4) != 1)
			players[0].history[0] = 
				~((tap_data0[2] << 8) | tap_data0[3]) & ~0x200;
		else
			players[0].history[0] = 0;
		for (i = 0; i < player_config->player_count - 1; i++) {
			if (!tap_data1[2 + i * 8] && (tap_data1[3 + i * 8] >> 4) != 1)
				players[i + 1].history[0] = 
					~((tap_data1[4 + i * 8] << 8) | tap_data1[5 + i * 8]) &
					~tap_data1[2 + i * 8] & ~(tap_data1[2 + i * 8] << 8) & ~0x200;
			else
				players[i + 1].history[0] = 0;
		}
	} else {
		if (!tap_data0[0] && (tap_data0[1] >> 4) != 1)
			players[0].history[0] = 
				~((tap_data0[2] << 8) | tap_data0[3]) & ~0x200;
		else
			players[0].history[0] = 0;
		if (!tap_data1[0] && (tap_data1[1] >> 4) != 1)
			players[1].history[0] = 
				~((tap_data1[2] << 8) | tap_data1[3]) & ~0x200;
		else
			players[1].history[0] = 0;
	}
#if !DD_FACE_BUTTON_SKIP
	demo_clear_all_players_pad_bits(PADRup);
	demo_clear_all_players_pad_bits(PADRdown);
	demo_clear_all_players_pad_bits(PADRleft);
	demo_clear_all_players_pad_bits(PADRright);
#endif
	demo_clear_all_players_pad_bits(PADL1);
	demo_clear_all_players_pad_bits(PADL2);
	demo_clear_all_players_pad_bits(PADR1);
	demo_clear_all_players_pad_bits(PADR2);
	return !demo_player_input_has_all_buttons(0, PADLleft);
}

int poll_demo_pads_preserving_automated_input_and_motion_flags(void)
{
	int flags[5], saved[5];
	int i, result;
	memset((unsigned char *)flags, 0, sizeof(flags));
	for (i = 0; i < player_config->player_count; i++)
		if (players[i].history[0] & 0x200)
			flags[i] = 1;
	for (i = 0; i < player_config->player_count; i++)
		saved[i] = players[i].history[0];
	result = poll_demo_pads();
	for (i = 0; i < player_config->player_count; i++)
		if (players[i].cpu)
			players[i].history[0] = saved[i];
	for (i = 0; i < player_config->player_count; i++)
		if (flags[i])
			players[i].history[0] |= 0x200;
	return result;
}

/* Direct pad reader; direction is the input word at player offset 0xc4. */
int poll_demo_pads_direct(void)
{
	int i;
	if ((tap_data0[1] >> 4) == 8) {
		for (i = 0; i < player_config->player_count; i++)
			players[i].history[0] =
				~((tap_data0[4 + i * 8] << 8) | tap_data0[5 + i * 8]) &
				~tap_data0[2 + i * 8] & ~(tap_data0[2 + i * 8] << 8) &
				~tap_data0[0] & ~(tap_data0[0] << 8);
		if (player_config->player_count == 5)
			players[4].history[0] =
				~((tap_data1[2] << 8) | tap_data1[3]) &
				~tap_data1[0] & ~(tap_data1[0] << 8);
	} else {
		players[0].history[0] =
			~((tap_data0[2] << 8) | tap_data0[3]) &
			~tap_data0[0] & ~(tap_data0[0] << 8);
		players[1].history[0] =
			~((tap_data1[2] << 8) | tap_data1[3]) &
			~tap_data1[0] & ~(tap_data1[0] << 8);
	}
	return !demo_player_input_has_all_buttons(0, 0x900);
}

