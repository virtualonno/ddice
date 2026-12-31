/* Preserve sticky input bits and the saved input of automated players. */
#include <string.h>
#include "dd/state.h"

int poll_game_continue_preserving_player_input(void)
{
	int flags[5], saved[5];
	int i, result;
	memset((unsigned char *)flags, 0, sizeof(flags));
	for (i = 0; i < player_config->player_count; i++)
		if (players[i].history[0] & 0x200)
			flags[i] = 1;
	for (i = 0; i < player_config->player_count; i++)
		saved[i] = players[i].history[0];
	result = poll_game_continue();
	for (i = 0; i < player_config->player_count; i++)
		if (players[i].cpu)
			players[i].history[0] = saved[i];
	for (i = 0; i < player_config->player_count; i++)
		if (flags[i])
			players[i].history[0] |= 0x200;
	if (!result)
		players[0].history[0] |= 0x900;
	return result;
}
