#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"

int check_six_face_tally_winner(void)
{
    int first=0,second=0,i;
    for(i=1;i<7;i++) {
        if(players[0].mode_counters[i]==2)
            first++;
        if(players[1].mode_counters[i]==2)
            second++;
    }
    if(first==6)
        return first==second ? -1 : 1;
    return second==6 ? 2 : 0;
}

/* Return the surviving player's one-based index, or zero while contested. */
int check_last_surviving_player(void)
{
    int count=0, last=0, i;
    if(ginfo.active_players>=2)return 0;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 || !(players[i].object.attribute&0x80000000)) {
            count++;
            last=i;
        }
    }
    if(count<2)return last+1;
    return 0;
}



int check_round_end_and_update_player_audio(void)
{
    int count=count_dice_in_state(-1)+count_dice_in_state(-3);
    if(count==player_config->object_count)return 1;
    if(players[active_player].object.attribute&0x80000000)return 1;
    if(!players[active_player].mode_counters[7] && players[active_player].active>0)eliminate_player(active_player);
    return 0;
}
