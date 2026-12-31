#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/menus.h"


int check_demo_solo_completion(void)
{
    if(ginfo.dice_count==player_config->object_count && demo_count_dice_in_state(0)==player_config->object_count)return 1;
    return 0;
}

int check_demo_two_player_result(void)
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

int resolve_demo_two_player_winner_index(void)
{
    int a=0,b=0,i,result;
    result=check_demo_two_player_result();
    if(--result<0) {
        for(i=1;i<=players[0].mode_counters[0];i++)
            if(players[0].mode_counters[i]>0)a+=players[0].mode_counters[i];
        for(i=1;i<=players[1].mode_counters[0];i++)
            if(players[1].mode_counters[i]>0)b+=players[1].mode_counters[i];
        if(a>b)result=0;
        else if(a<b)result=1;
        else if(a==b)result=-1;
    }
    return result;
}

int check_demo_two_of_each_face_result(void)
{
    int a=0,b=0,i;
    for(i=1;i<7;i++) {
        if(players[0].mode_counters[i]==2)a++;
        if(players[1].mode_counters[i]==2)b++;
    }
    if(a==6 && b==a)return -1;
    else if(a==6)return 1;
    else if(b==6)return 2;
    return 0;
}

/* Return the remaining player's one-based index once fewer than two remain. */
int check_demo_last_player_standing(void)
{
    int count=0,last=0,i;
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
