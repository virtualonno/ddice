#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"


int update_demo_puzzle_result(void)
{
    int count=demo_count_dice_in_state(-1)+demo_count_dice_in_state(-3);
    if(count==player_config->object_count)return 1;
    if(players[active_player].object.attribute&0x80000000)return 1;
    if(!players[active_player].mode_counters[7] && players[active_player].active>0)eliminate_player(active_player);
    return 0;
}
