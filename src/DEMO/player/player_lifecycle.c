#include "dd/player.h"
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/resource.h"
#include "dd/sound.h"
#include "dd/demo.h"

/* Re-enter an available board cell without changing the shared layouts. */

void demo_reenter_player_on_available_die(int player)
{
    int i,x,y;
    if(player_config->kind==1)return;
    if(ginfo.active_players==1)ginfo.active_players=2;
    ginfo.high=0;
    player_config->kind=2;
    for(i=0;i<player_config->object_count;i++) {
        if(demo_dice_pool[i].state==DIE_STATE_STANDING && find_active_player_on_die(i)<0) {
            demo_reset_player_at_board_cell(player,demo_dice_pool[i].column,demo_dice_pool[i].row);
            return;
        }
    }
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value==0) {
            for(i=0;i<player_config->object_count;i++)if(demo_dice_pool[i].state==DIE_STATE_UNUSED)break;
            demo_reset_player_at_board_cell(player,x,y);
            demo_spawn_recorded_die(i,x,y,random_resource_orientation(0));
            return;
        }
    }
}

/* Advance the removal spin until the model is hidden. Return one on subsequent frames and allow mode-specific button sounds. */
int update_demo_player_removal_animation(int player)
{
    if(players[player].object.attribute&0x80000000) {
        if(demo_player_pad_just_pressed(player,0x20) && ginfo.mode==GAME_MODE_WARS)
            play_demo_sound_at_player(48,ginfo.sound_volume/2,99,player);
        else if(demo_player_pad_just_pressed(player,0x40) && ginfo.mode==GAME_MODE_WARS)
            play_demo_sound_at_player(59,ginfo.sound_volume/2,99,player);
        return 1;
    }
    players[player].coordinate.coord.t[1]-=50;
    players[player].rotation.vy+=64;
    if(players[player].coordinate.coord.t[1]<-5000)
        players[player].object.attribute|=0x80000000;
    demo_apply_rotation_to_coordinate(&players[player].rotation,&players[player].coordinate,DIE_STATE_STANDING);
    return 0;
}

void eliminate_player(int player)
{
    play_demo_sound_at_player(60, ginfo.sound_volume * 2 / 3, 99, player);
    players[player].column = players[player].row = -1;
    players[player].target_x = players[player].target_y = -1;
    players[player].active = 0;
    players[player].object.attribute |= 0x40000000;
    ginfo.active_players--;
}

/* Apply a die event to other unmounted players at a board cell. */

void apply_demo_die_impact_to_ground_players(int entity,int x,int y)
{
    int i,same,action,amount,other;
    int face=demo_dice_pool[entity].orientation_code/1000;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 && i!=demo_dice_pool[entity].color && players[i].ridden_die_index<0) {
            same=players[i].column==x && players[i].row==y;
            if(same) {
                if(players[demo_dice_pool[entity].color].ridden_die_index==entity) {
                    set_player_animation(i,14,15);
                    play_demo_sound_at_player(58,ginfo.sound_volume,99,i);
                } else play_demo_sound_at_player(54,ginfo.sound_volume,99,i);
                if(demo_dice_pool[entity].model_index!=DIE_MODEL_HAZARD)start_front_digit_effect(entity,face,240,i);
                if(demo_dice_pool[entity].model_index==DIE_MODEL_HAZARD)eliminate_player(i);
                else if(ginfo.mode==GAME_MODE_WARS)health_pending[i]-=face;
                else if(ginfo.mode==GAME_MODE_BATTLE) {
                    action=find_player_face_slot(i,face);
                    if(action) {
                        start_player_slot_alert_and_sound(i,action);
                        other=!i;
                        amount=reserve_player_face_slot(other,face);
                        if(amount)post_or_retarget_player_slot_message(entity,face,amount,other);
                        players[i].mode_counters[action]=0;
                    }
                }
            }
        }
    }
}

/* Update each visible player attached to the relocated die. */
void update_visible_players_on_relocated_die(int entity)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].ridden_die_index == entity && players[i].active != 0) adjust_demo_player_position_to_die_or_ground(i);
}

/* States 1, 2, 3 and 4 place the owner on the negative Z, negative X, positive Z and positive X sides respectively. Other players are displaced to the opposite side with extra clearance. */
void position_player_by_moving_die(int entity, int player)
{
    if (demo_dice_pool[entity].color == player) {
        switch (demo_dice_pool[entity].state) {
        case DIE_STATE_ROLL_DOWN: players[player].coordinate.coord.t[2] = demo_dice_pool[entity].coordinate.coord.t[2] - 531; break;
        case DIE_STATE_ROLL_UP: players[player].coordinate.coord.t[2] = demo_dice_pool[entity].coordinate.coord.t[2] + 530; break;
        case DIE_STATE_ROLL_RIGHT: players[player].coordinate.coord.t[0] = demo_dice_pool[entity].coordinate.coord.t[0] - 531; break;
        case DIE_STATE_ROLL_LEFT: players[player].coordinate.coord.t[0] = demo_dice_pool[entity].coordinate.coord.t[0] + 530; break;
        }
    } else {
        switch (demo_dice_pool[entity].state) {
        case DIE_STATE_ROLL_DOWN: players[player].coordinate.coord.t[2] = demo_dice_pool[entity].coordinate.coord.t[2] + 530 + display_state.speed; break;
        case DIE_STATE_ROLL_UP: players[player].coordinate.coord.t[2] = -(display_state.speed + 530) + demo_dice_pool[entity].coordinate.coord.t[2] - 1; break;
        case DIE_STATE_ROLL_RIGHT: players[player].coordinate.coord.t[0] = demo_dice_pool[entity].coordinate.coord.t[0] + 530 + display_state.speed; break;
        case DIE_STATE_ROLL_LEFT: players[player].coordinate.coord.t[0] = -(display_state.speed + 530) + demo_dice_pool[entity].coordinate.coord.t[0] - 1; break;
        }
    }
}

/* Check players alongside a moving die. */
#define DIE_ABS(x) ((x)<0?-(x):(x))

void resolve_moving_die_contacts(int entity)
{
    int i, distance, limit;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0) {
            if(demo_dice_pool[entity].color==i) {
                if(demo_dice_pool[entity].model_index!=DIE_MODEL_ICE)position_player_by_moving_die(entity,i);
            } else if(players[i].ridden_die_index<0) {
                if(demo_dice_pool[entity].state==DIE_STATE_ROLL_DOWN || demo_dice_pool[entity].state==DIE_STATE_ROLL_UP) {
                    if(players[i].column==demo_dice_pool[entity].column) {
                        distance=players[i].row-demo_dice_pool[entity].row;
                        if(DIE_ABS(distance)<2) {
                            limit=display_state.speed+530;
                            distance=players[i].coordinate.coord.t[2]-demo_dice_pool[entity].coordinate.coord.t[2];
                            if(DIE_ABS(distance)<limit)position_player_by_moving_die(entity,i);
                        }
                    }
                } else {
                    if(players[i].row==demo_dice_pool[entity].row) {
                        distance=players[i].column-demo_dice_pool[entity].column;
                        if(DIE_ABS(distance)<2) {
                            limit=display_state.speed+530;
                            distance=players[i].coordinate.coord.t[0]-demo_dice_pool[entity].coordinate.coord.t[0];
                            if(DIE_ABS(distance)<limit)position_player_by_moving_die(entity,i);
                        }
                    }
                }
            }
        }
    }
}

/* Set or clear the requested object attribute bits for every configured player. */
void set_player_flags(unsigned int mask, int set)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (set) players[i].object.attribute |= mask;
        else players[i].object.attribute &= ~mask;
    }
}
