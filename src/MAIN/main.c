/* Main game storage, in the common block following the frame loop. */
#include "dd/state.h"
#include "dd/dice.h"

int title_initial;
GsOT sub_tables[2], ordering_tables[2];
struct PLAYER_STATE players[5];
MATRIX world_matrix;
int score_pending[5];
char tap_data0[34], tap_data1[34];
struct DICE_MODEL dice_pool[100];
