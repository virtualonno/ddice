#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/dice.h"


int check_trial_stage_completion(void)
{
    if (ginfo.dice_count == player_config->object_count &&
        count_dice_in_state(0) == player_config->object_count)
        return 1;
    return 0;
}

int determine_two_player_round_result(void)
{
    int a=0,b=0,i;
    for(i=1;i<7;i++) {
        if(players[0].mode_counters[i]>0)a++;
        if(players[1].mode_counters[i]>0)b++;
    }
    if(ginfo.active_players==1) {
        if(players[1].active<=0 && (players[1].object.attribute&0x80000000))return 1;
        if(players[0].active<=0 && (players[0].object.attribute&0x80000000))return 2;
    } else if(a==6 || b==6) {
        if(a==6 && b==6)return -1;
        else if(a==6)return 1;
        else if(b==6)return 2;
    }
    return 0;
}

