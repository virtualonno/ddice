/* Relocation of owned dice and the die already occupying a destination. */
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/sound.h"

static void demo_move_die_to_die(int target, int n)
{
    int x,y;
    x=demo_dice_pool[n].column;
    y=demo_dice_pool[n].row;
    board_squares[y][x].value-=demo_dice_pool[n].orientation_code;
    board_squares[y][x].dice=-1;
    x=demo_dice_pool[target].column;
    y=demo_dice_pool[target].row;
    board_squares[y][x].value+=demo_dice_pool[n].orientation_code;
    board_squares[y][x].dice=n;
    demo_dice_pool[n].column=x;
    demo_dice_pool[n].row=y;
    demo_dice_pool[n].coordinate.coord.t[0]=demo_dice_pool[n].column*1060+530;
    demo_dice_pool[n].coordinate.coord.t[2]=demo_dice_pool[n].row*1060+530;
    assign_die_to_visible_demo_players_at_cell(n,x,y);
}

void demo_reposition_die(int n, int x, int y, int value)
{
    int owner,other;
    owner=demo_dice_pool[n].color;
    other=board_squares[y][x].dice;
    if(players[owner].ridden_die_index==n || demo_dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) demo_play_die_relocation_sound(n,owner);
    else stop_demo_tracked_die_sound(n);
    if(ginfo.mode==GAME_MODE_PUZZLE) {
        if(players[owner].mode_counters[7]>0) {
            players[owner].mode_counters[7]--;
            switch(players[owner].mode_counters[7]) {
            case 1: play_demo_sound_effect(69);break;
            case 2: play_demo_sound_effect(70);break;
            case 3: play_demo_sound_effect(71);break;
            }
        }
    } else players[owner].mode_counters[7]++;
    if(other>=0 && n!=other) {
        if(demo_dice_pool[other].state==DIE_STATE_FALLING) demo_move_die_to_die(n,other);
        else if(demo_dice_pool[other].state==DIE_STATE_SINKING) {
            if(ginfo.mode==GAME_MODE_WARS && demo_dice_pool[other].orientation_code>2000 && demo_dice_pool[other].chain_extension_count!=0)
                spawn_die_score_or_damage_popups(n,(demo_dice_pool[other].orientation_code/1000)*(demo_dice_pool[other].chain_extension_count+1),demo_dice_pool[other].color,owner);
            remove_board_die_with_effects(other);
        }
    }
    if(players[owner].ridden_die_index>=0) demo_step_player_toward_target_axis(owner,demo_dice_pool[n].state);
    place_die_at_cell(n,x,y,value);
    update_visible_players_on_relocated_die(n);
    apply_demo_die_impact_to_ground_players(n,x,y);
    demo_resolve_die_group_at_cell(owner,x,y);
}
