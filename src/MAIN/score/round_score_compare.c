#include "dd/state.h"
#include "dd/board.h"
#include "dd/menus.h"
int determine_round_winner_with_count_tiebreak(void)
{
	int first = 0, second = 0;
	int result=determine_two_player_round_result();
	int i;
	if (--result < 0) {
		for (i = 1; i <= players[0].mode_counters[0]; i++)
			if (players[0].mode_counters[i] > 0)
				first += players[0].mode_counters[i];
		for (i = 1; i <= players[1].mode_counters[0]; i++)
			if (players[1].mode_counters[i] > 0)
				second += players[1].mode_counters[i];
		if (first > second)
			result = 0;
		else if (first < second)
			result = 1;
		else if (first == second)
			result = -1;
	}
	return result;
}
