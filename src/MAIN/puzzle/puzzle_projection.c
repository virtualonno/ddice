/* Dice relocation, rolling, and contact resolution on the board. */
#include "dd/dice.h"
#include "dd/state.h"
#include <libgte.h>
#include "dd/player.h"
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/sound.h"
static int try_slide_ice_die_chain(int, int, int, int);
void start_die_push(int, int, int);
static void relocate_die_onto_die_cell(int, int);

static int cancel_die_roll_to_origin(int);
static void finish_die_move_at_cell(int, int, int, int);

static void relocate_die_onto_die_cell(int target, int n)
{
    int x,y;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    board_squares[y][x].value-=dice_pool[n].orientation_code;
    board_squares[y][x].dice=-1;
    x=dice_pool[target].column;
    y=dice_pool[target].row;
    board_squares[y][x].value+=dice_pool[n].orientation_code;
    board_squares[y][x].dice=n;
    dice_pool[n].column=x;
    dice_pool[n].row=y;
    dice_pool[n].coordinate.coord.t[0]=dice_pool[n].column*1060+530;
    dice_pool[n].coordinate.coord.t[2]=dice_pool[n].row*1060+530;
    attach_players_at_cell_to_die(n,x,y);
}

static void finish_die_move_at_cell(int n, int x, int y, int value)
{
    int owner,other;
    owner=dice_pool[n].color;
    other=board_squares[y][x].dice;
    if(players[owner].ridden_die_index==n || dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) play_die_sound_for_player(n,owner);
    else stop_tracked_die_sound(n);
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
        if(dice_pool[other].state==DIE_STATE_FALLING) relocate_die_onto_die_cell(n,other);
        else if(dice_pool[other].state==DIE_STATE_SINKING) {
            if(ginfo.mode==GAME_MODE_WARS && dice_pool[other].orientation_code>2000 && dice_pool[other].chain_extension_count!=0)
                dispatch_die_score_or_damage_popups(n,dice_pool[other].face*(dice_pool[other].chain_extension_count+1),dice_pool[other].color,owner);
            remove_die_from_board_with_sound_cleanup(other);
        }
    }
    if(players[owner].ridden_die_index>=0) step_player_along_direction(owner,dice_pool[n].state);
    place_die_at_cell(n,x,y,value);
    process_active_die_riders(n);
    apply_die_impact_to_ground_players(n,x,y);
    resolve_dice_group_match(owner,x,y);
}

static int cancel_die_roll_to_origin(int n)
{
    int x,y;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    if(ginfo.mode==GAME_MODE_PUZZLE) players[dice_pool[n].color].mode_counters[7]++;
    switch(dice_pool[n].state) {
    case DIE_STATE_ROLL_DOWN:
        dice_pool[n].rotation.vx=dice_pool[n].roll_start_angle;
        board_squares[y-1][x].value-=2;
        finish_die_move_at_cell(n,x,y,dice_pool[n].orientation_code);break;
    case DIE_STATE_ROLL_UP:
        dice_pool[n].rotation.vx=dice_pool[n].roll_start_angle;
        board_squares[y+1][x].value-=2;
        finish_die_move_at_cell(n,x,y,dice_pool[n].orientation_code);break;
    case DIE_STATE_ROLL_RIGHT:
        dice_pool[n].rotation.vz=dice_pool[n].roll_start_angle;
        board_squares[y][x-1].value-=2;
        finish_die_move_at_cell(n,x,y,dice_pool[n].orientation_code);break;
    case DIE_STATE_ROLL_LEFT:
        dice_pool[n].rotation.vz=dice_pool[n].roll_start_angle;
        board_squares[y][x+1].value-=2;
        finish_die_move_at_cell(n,x,y,dice_pool[n].orientation_code);break;
    }
    return 2;
}

void start_die_push(int n, int owner, int direction)
{
    int x,y;
    if(dice_pool[n].model_index==DIE_MODEL_STEP) step_player_along_direction(owner,direction);
    else {
        x=dice_pool[n].column;
        y=dice_pool[n].row;
        dice_pool[n].state=direction;
        dice_pool[n].timer=0;
        dice_pool[n].orientation_code=board_squares[y][x].value;
        dice_pool[n].color=owner;
        if(direction==DIR_DOWN || direction==DIR_UP) {
            resource_die_angles(board_squares[y][x].value,&dice_pool[n].rotation);
            dice_pool[n].roll_start_angle=dice_pool[n].rotation.vx;
        } else if(direction==DIR_RIGHT || direction==DIR_LEFT) {
            resource_die_angles_alt(board_squares[y][x].value,&dice_pool[n].rotation);
            dice_pool[n].roll_start_angle=dice_pool[n].rotation.vz;
        }
        board_squares[y][x].value=1;
        switch(direction) {
        case DIR_DOWN: board_squares[y+1][x].value+=2;break;
        case DIR_UP: board_squares[y-1][x].value+=2;break;
        case DIR_RIGHT: board_squares[y][x+1].value+=2;break;
        case DIR_LEFT: board_squares[y][x-1].value+=2;break;
        }
        if(players[owner].ridden_die_index!=n && dice_pool[n].model_index!=DIE_MODEL_QUICK_PUSH) play_tracked_sound_at_die_position(15,ginfo.sound_volume,0,n);
        if(players[owner].column==x && players[owner].row==y) play_demo_sound_at_player(61,ginfo.sound_volume,99,owner);
        if(players[owner].ridden_die_index>=0 && dice_pool[players[owner].ridden_die_index].state==DIE_STATE_SINKING && dice_pool[n].model_index!=DIE_MODEL_ICE && dice_pool[n].model_index!=DIE_MODEL_QUICK_PUSH)
            players[owner].ridden_die_index=-1;
    }
}
int interpolate_die_roll_axis_pos(int x, int y)
{
    int row;
    row=x*1060/(1060/display_state.speed)+530;
    return row+y*1060;
}
int interpolate_die_roll_height(int x)
{
    int step,s;
    step=1060/display_state.speed;
    s=csin((x>=0 ? 4096*x : -4096*x)/4/step+512);
    return 1000-s*1000/csqrt(8192);
}
int interpolate_die_roll_angle(int x, int y)
{
    return x*1024/(1060/display_state.speed)+y;
}

int move_current_or_type6_die_up_down(int n, int step)
{
    int x,y;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    dice_pool[n].timer+=step;
    if(dice_pool[n].timer==0) return cancel_die_roll_to_origin(n);
    if(dice_pool[n].timer>1060/display_state.speed) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x,y+1,roll_resource_die(dice_pool[n].orientation_code,DIR_DOWN));
        return 0;
    } else if(dice_pool[n].timer<-(1060/display_state.speed)) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x,y-1,roll_resource_die(dice_pool[n].orientation_code,DIR_UP));
        return 0;
    } else {
        dice_pool[n].coordinate.coord.t[2]=interpolate_die_roll_axis_pos(dice_pool[n].timer,y);
        dice_pool[n].coordinate.coord.t[1]=interpolate_die_roll_height(dice_pool[n].timer);
        dice_pool[n].rotation.vx=interpolate_die_roll_angle(-dice_pool[n].timer,dice_pool[n].roll_start_angle);
        return step;
    }
}

int move_current_or_type6_die_right_left(int n, int step)
{
    int x,y;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    dice_pool[n].timer+=step;
    if(dice_pool[n].timer==0) return cancel_die_roll_to_origin(n);
    if(dice_pool[n].timer>1060/display_state.speed) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x+1,y,roll_resource_die(dice_pool[n].orientation_code,DIR_RIGHT));
        return 0;
    } else if(dice_pool[n].timer<-(1060/display_state.speed)) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x-1,y,roll_resource_die(dice_pool[n].orientation_code,DIR_LEFT));
        return 0;
    } else {
        dice_pool[n].coordinate.coord.t[0]=interpolate_die_roll_axis_pos(dice_pool[n].timer,x);
        dice_pool[n].coordinate.coord.t[1]=interpolate_die_roll_height(dice_pool[n].timer);
        dice_pool[n].rotation.vz=interpolate_die_roll_angle(dice_pool[n].timer,dice_pool[n].roll_start_angle);
        return step;
    }
}

void try_push_die_or_neighbor(int n, int x, int y, int direction)
{
    switch(direction) {
    case DIR_DOWN:
        if(y<player_config->depth-1 && board_squares[y+1][x].value==0 && dice_pool[n].state==DIE_STATE_STANDING) {
            start_die_push(n,dice_pool[n].color,DIR_DOWN);return;
        }
        if(y<player_config->depth-2) {
            n=board_squares[y+1][x].dice;
            if(n>=0 && board_squares[y+2][x].value==0 && dice_pool[n].state==DIE_STATE_STANDING)
                start_die_push(n,dice_pool[n].color,direction);
        }
        break;
    case DIR_UP:
        if(y>0 && board_squares[y-1][x].value==0 && dice_pool[n].state==DIE_STATE_STANDING) {
            start_die_push(n,dice_pool[n].color,DIR_UP);return;
        }
        if(y>=2) {
            n=board_squares[y-1][x].dice;
            if(n>=0 && board_squares[y-2][x].value==0 && dice_pool[n].state==DIE_STATE_STANDING)
                start_die_push(n,dice_pool[n].color,direction);
        }
        break;
    case DIR_RIGHT:
        if(x<player_config->width-1 && board_squares[y][x+1].value==0 && dice_pool[n].state==DIE_STATE_STANDING) {
            start_die_push(n,dice_pool[n].color,DIR_RIGHT);return;
        }
        if(x<player_config->width-2) {
            n=board_squares[y][x+1].dice;
            if(n>=0 && board_squares[y][x+2].value==0 && dice_pool[n].state==DIE_STATE_STANDING)
                start_die_push(n,dice_pool[n].color,direction);
        }
        break;
    case DIR_LEFT:
        if(x>0 && board_squares[y][x-1].value==0 && dice_pool[n].state==DIE_STATE_STANDING) {
            start_die_push(n,dice_pool[n].color,DIR_LEFT);return;
        }
        if(x>=2) {
            n=board_squares[y][x-1].dice;
            if(n>=0 && board_squares[y][x-2].value==0 && dice_pool[n].state==DIE_STATE_STANDING)
                start_die_push(n,dice_pool[n].color,direction);
        }
        break;
    }
    play_demo_sound_at_player(18,ginfo.sound_volume,0,dice_pool[n].color);
}

static int try_slide_ice_die_chain(int owner, int x, int y, int direction)
{
    int n;
    if(direction==DIR_DOWN || direction==DIR_UP) {
        if(y==0 || y==player_config->depth-1) return 0;
    }
    if(direction==DIR_RIGHT || direction==DIR_LEFT) {
        if(x==0 || x==player_config->width-1) return 0;
    }
    n=board_squares[y][x].dice;
    if(n>=0) {
        if(dice_pool[n].model_index!=DIE_MODEL_ICE || dice_pool[n].state!=DIE_STATE_STANDING) return 0;
    }
    if(board_squares[y][x].value%10!=0) return 0;
    switch(direction) {
    case DIR_DOWN:
        if(board_squares[y+1][x].value==0) {
            start_die_push(n,owner,DIR_DOWN);
            return ++dice_pool[n].timer;
        } else try_slide_ice_die_chain(owner,x,y+1,DIR_DOWN);
        break;
    case DIR_UP:
        if(board_squares[y-1][x].value==0) {
            start_die_push(n,owner,DIR_UP);
            return --dice_pool[n].timer;
        } else try_slide_ice_die_chain(owner,x,y-1,DIR_UP);
        break;
    case DIR_RIGHT:
        if(board_squares[y][x+1].value==0) {
            start_die_push(n,owner,DIR_RIGHT);
            return ++dice_pool[n].timer;
        } else try_slide_ice_die_chain(owner,x+1,y,DIR_RIGHT);
        break;
    case DIR_LEFT:
        if(board_squares[y][x-1].value==0) {
            start_die_push(n,owner,DIR_LEFT);
            return --dice_pool[n].timer;
        } else try_slide_ice_die_chain(owner,x-1,y,DIR_LEFT);
        break;
    }
    play_demo_sound_at_player(18,ginfo.sound_volume,0,dice_pool[n].color);
}
int move_other_die_up_down(int n, int step)
{
    int x,y;
    dice_pool[n].timer+=step;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    if(dice_pool[n].model_index!=DIE_MODEL_ICE) set_player_pad_bits(dice_pool[n].color,512);
    if(dice_pool[n].timer>1060/display_state.speed) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x,y+1,dice_pool[n].orientation_code);
        if(dice_pool[n].model_index==DIE_MODEL_ICE) try_slide_ice_die_chain(dice_pool[n].color,x,y+1,DIR_DOWN);
        return 0;
    } else if(dice_pool[n].timer<-(1060/display_state.speed)) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x,y-1,dice_pool[n].orientation_code);
        if(dice_pool[n].model_index==DIE_MODEL_ICE) try_slide_ice_die_chain(dice_pool[n].color,x,y-1,DIR_UP);
        return 0;
    } else {
        dice_pool[n].coordinate.coord.t[2]=interpolate_die_roll_axis_pos(dice_pool[n].timer,y);
        resolve_moving_die_contacts(n);
        return step;
    }
}

int move_other_die_right_left(int n, int step)
{
    int x,y;
    dice_pool[n].timer+=step;
    x=dice_pool[n].column;
    y=dice_pool[n].row;
    if(dice_pool[n].model_index!=DIE_MODEL_ICE) set_player_pad_bits(dice_pool[n].color,512);
    if(dice_pool[n].timer>1060/display_state.speed) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x+1,y,dice_pool[n].orientation_code);
        if(dice_pool[n].model_index==DIE_MODEL_ICE) try_slide_ice_die_chain(dice_pool[n].color,x+1,y,DIR_RIGHT);
        return 0;
    } else if(dice_pool[n].timer<-(1060/display_state.speed)) {
        clear_board_cell(x,y);
        finish_die_move_at_cell(n,x-1,y,dice_pool[n].orientation_code);
        if(dice_pool[n].model_index==DIE_MODEL_ICE) try_slide_ice_die_chain(dice_pool[n].color,x-1,y,DIR_LEFT);
        return 0;
    } else {
        dice_pool[n].coordinate.coord.t[0]=interpolate_die_roll_axis_pos(dice_pool[n].timer,x);
        resolve_moving_die_contacts(n);
        return step;
    }
}
