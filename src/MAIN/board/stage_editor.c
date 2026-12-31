/* Puzzle stage editor controls, board preview, and saving. */
#include <rand.h>
#include "dd/menus.h"
#include <sys/types.h>
#include <libetc.h>
#include <libsnd.h>
#include "dd/state.h"
#include "dd/effects.h"
#include "dd/hud.h"
#include "dd/resource.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/sound.h"
#include "dd/demo.h"
int effect_camera_velocity=0;
int effect_inactivity_ticks=0;
#define RESTART_EFFECT_STAGE() { demo_init_game_round(3);set_player_pad_history_bits(active_player,1,256);clear_player_pad_bits(active_player,256);run_game_mode_setup();project_board_cells();return -1; }



int handle_puzzle_stage_selection_and_camera_rotation(void)
{
    int i,side;
    GsOT *ot;
    side=active_player;
    link_player_die_display_model(side);
    if(ginfo.frame<5) effect_inactivity_ticks=300;
    else if(get_player_pad_state(active_player)) effect_inactivity_ticks=0;
    else effect_inactivity_ticks++;
    if(effect_inactivity_ticks>=300) {
        set_player_animation(active_player,20,1);
        effect_inactivity_ticks=300;
    }
    if(ginfo.stage>0) {
        if(player_pad_just_pressed(side,1) && ginfo.stage>=2 && display_state.enabled[ginfo.stage-2]) {
            stop_all_spu_voices();
            for(i=0;i<24;i++) SsUtSetVVol(i,0,0);
            play_demo_sound_effect(32);
            ginfo.stage--;
            RESTART_EFFECT_STAGE();
        }
        if(player_pad_just_pressed(side,2) && ginfo.stage<100 && display_state.enabled[ginfo.stage]) {
            stop_all_spu_voices();
            for(i=0;i<24;i++) SsUtSetVVol(i,0,0);
            play_demo_sound_effect(32);
            ginfo.stage++;
            RESTART_EFFECT_STAGE();
        }
    } else if(ginfo.stage<0) {
        if(player_pad_just_pressed(side,1) && ginfo.stage<-1) {
            stop_all_spu_voices();
            play_demo_sound_effect(32);
            ginfo.stage++;
            RESTART_EFFECT_STAGE();
        }
        if(player_pad_just_pressed(side,2) && ginfo.stage>=-999) {
            stop_all_spu_voices();
            play_demo_sound_effect(32);
            ginfo.stage--;
            RESTART_EFFECT_STAGE();
        }
    }
    if(player_pad_just_pressed(side,4)||player_pad_just_pressed(side,8)) play_demo_sound_effect(11);
    if(player_input_has_all_buttons(side,12)) {
        if(effect_camera_velocity>=0) {
            if(effect_camera_velocity>=2048) effect_camera_velocity=2048;
            else effect_camera_velocity+=64;
        } else {
            if(effect_camera_velocity<=-2048) effect_camera_velocity=-2048;
            else effect_camera_velocity-=64;
        }
    } else if(player_input_has_all_buttons(side,4)) {
        if(effect_camera_velocity>=1024) {
            if(effect_camera_velocity<1089) effect_camera_velocity=1024;
            else effect_camera_velocity-=64;
        } else effect_camera_velocity+=64;
    } else if(player_input_has_all_buttons(side,8)) {
        if(effect_camera_velocity<=-1024) {
            if(effect_camera_velocity>=-1088) effect_camera_velocity=-1024;
            else effect_camera_velocity+=64;
        } else effect_camera_velocity-=64;
    } else {
        if(effect_camera_velocity>64) effect_camera_velocity-=64;
        else if(effect_camera_velocity<-64) effect_camera_velocity+=64;
        else if(effect_camera_velocity) effect_camera_velocity=0;
        else return 0;
    }
    player_config->camera.yaw+=effect_camera_velocity;
    resource_view.vpx=resource_view.vrx+(player_config->camera.distance*rcos(player_config->camera.pitch)/4096)*rsin(player_config->camera.yaw)/4096;
    resource_view.vpy=resource_view.vry+player_config->camera.distance*rsin(player_config->camera.pitch)/4096;
    resource_view.vpz=resource_view.vrz+(player_config->camera.distance*rcos(player_config->camera.pitch)/4096)*rcos(player_config->camera.yaw)/4096;
    GsSetRefView2L(&resource_view);
    update_resource_lights();
    position_and_scale_player_die_display(active_player);
    player_config->camera.yaw-=effect_camera_velocity;
    side=GsGetActiveBuff();
    GsSetWorkBase(packets[side]);
    ot=&ordering_tables[side];
    GsClearOt(0,0,ot);
    sort_visible_player_models(ot);
    render_all_active_dice(ot);
    draw_player_die_displays(side);
    project_and_sort_all_board_cells(ot);
    project_and_draw_visible_board_walls(ot);
    player_config->draw_overlay(ot);
    player_config->draw(ot);
    VSync(0);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSortClear(0,0,0,ot);
    GsDrawOt(ot);
    ginfo.frame++;
    return -1;
}

static void center_puzzle_camera_on_dice(void)
{
    int i,x=0,z=0;
    for(i=0;i<ginfo.dice_count;i++) {
        x+=dice_pool[i].coordinate.coord.t[0];
        z+=dice_pool[i].coordinate.coord.t[2];
    }
    player_config->camera.x=x/ginfo.dice_count;
    player_config->camera.z=z/ginfo.dice_count;
    update_resource_view(player_config->width,player_config->depth,&player_config->camera);
    GsSetRefView2(&resource_view);
    for(i=0;i<ginfo.dice_count;i++) GsGetLws(dice_pool[i].object.coord2,&dice_pool[i].world,&dice_pool[i].screen);
    GsGetLws(players[0].object.coord2,&players[0].world,&players[0].screen);
    GsGetLs(&resource_world,&world_matrix);
    init_player_die_displays();
}

static void set_fixed_puzzle_camera_center(void)
{
    int i;
    player_config->camera.x=3180;
    player_config->camera.z=3180;
    update_resource_view(player_config->width,player_config->depth,&player_config->camera);
    GsSetRefView2(&resource_view);
    for(i=0;i<ginfo.dice_count;i++) GsGetLws(dice_pool[i].object.coord2,&dice_pool[i].world,&dice_pool[i].screen);
    GsGetLws(players[0].object.coord2,&players[0].world,&players[0].screen);
    GsGetLs(&resource_world,&world_matrix);
    init_player_die_displays();
}

void place_puzzle_stage_die(int x, int y, int orientation, int kind)
{
    int i;
    if(board_squares[y][x].value==0) {
        for(i=0;i<player_config->object_count;i++) if(dice_pool[i].state==DIE_STATE_UNUSED) break;
        dice_pool[i].column=x;
        dice_pool[i].row=y;
        dice_pool[i].orientation_code=orientation;
        dice_pool[i].model_index=kind;
        link_pool_die_model(i);
        dice_pool[i].object.coord2=&dice_pool[i].coordinate;
        GsInitCoordinate2(0,dice_pool[i].object.coord2);
        dice_pool[i].color=-1;
        dice_pool[i].chain_extension_count=0;
        dice_pool[i].flash=0;
        dice_pool[i].timer=0;
        dice_pool[i].roll_start_angle=0;
        board_squares[y][x].value=orientation;
        board_squares[y][x].dice=i;
        dice_pool[i].state=DIE_STATE_FALLING;
        dice_pool[i].coordinate.coord.t[0]=x*1060+530;
        dice_pool[i].coordinate.coord.t[1]=1500;
        dice_pool[i].coordinate.coord.t[2]=y*1060+530;
        dice_pool[i].rotation.vx=0;
        dice_pool[i].rotation.vy=0;
        dice_pool[i].rotation.vz=0;
        dice_pool[i].timer=0;
        dice_pool[i].flash=0;
        dice_pool[i].object.attribute|=0x50000000;
        resource_die_angles(orientation,&dice_pool[i].rotation);
        demo_apply_rotation_to_coordinate(&dice_pool[i].rotation,&dice_pool[i].coordinate,DIE_STATE_STANDING);
        GsGetLws(dice_pool[i].object.coord2,&dice_pool[i].world,&dice_pool[i].screen);
        decode_die_orientation(&dice_pool[i]);
        ginfo.dice_count++;
    }
}
void block_empty_board_cell(int x, int y)
{
    if(board_squares[y][x].dice<0) board_squares[y][x].value=4;
}

void unblock_empty_board_cell(int x, int y)
{
    if(board_squares[y][x].dice<0) board_squares[y][x].value=0;
}

void block_all_empty_board_cells(void)
{
    int x,y;
    for(y=0;y<player_config->depth;y++)
        for(x=0;x<player_config->width;x++) block_empty_board_cell(x,y);
}

void set_puzzle_player_start_and_steps(int x, int y, int steps)
{
    reset_player_at_board_cell(active_player,x,y);
    players[active_player].mode_counters[7]=steps;
}

void draw_puzzle_stage_code_and_status(int stage, GsOT *ot)
{
    char text[4];
    int i,digit;
    if(stage>=0) stage--;
    else stage=-stage-1;
    for(i=0;i<3;i++) {
        if(i==0) digit=stage/100;
        else if(i==1) digit=(stage-digit*100)/10;
        else if(i==2) digit=stage%100-digit*10;
        switch(digit) {
        case 0: text[i]='A';break;
        case 1: text[i]='B';break;
        case 2: text[i]='C';break;
        case 3: text[i]='D';break;
        case 4: text[i]='E';break;
        case 5: text[i]='F';break;
        case 6: text[i]='G';break;
        case 7: text[i]='H';break;
        case 8: text[i]='I';break;
        case 9: text[i]='J';break;
        }
    }
    text[3]=0;
    switch(get_puzzle_status(-stage-1)) {
    case PUZZLE_STATUS_UNCLEARED: draw_scaled_text(180,-140,text,3072,0,ot,5);break;
    case PUZZLE_STATUS_CLEARED: draw_scaled_text(180,-140,text,3072,0,ot,4);break;
    case PUZZLE_STATUS_ONE_MARK:
        draw_scaled_text(180,-140,text,3072,0,ot,4);
        draw_pulsing_notice(239,-150,ot,2048,60);
        break;
    case PUZZLE_STATUS_TWO_MARKS:
        draw_scaled_text(180,-140,text,3072,0,ot,4);
        draw_pulsing_notice(239,-135,ot,2048,60);
        draw_pulsing_notice(239,-150,ot,2048,60);
        break;
    }
}

void generate_random_puzzle_stage(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    int i,steps;
    srand(stage);
    demo_clear_all_board_cells();
    for(y=0;y<height;y++) for(x=0;x<width;x++)
        if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
    for(i=0;i<player_config->initial_dice;i++) {
        x=rand()%(player_config->width-2)+1;
        y=rand()%(player_config->depth-2)+1;
        if(rand()%2) steps=5;
        else {
            if(i==0 && stage%10==0) steps=rand()%4+6;
            else steps=rand()%4+5;
        }
        if(board_squares[y][x].value==0) place_puzzle_stage_die(x,y,random_resource_orientation(0),steps);
        else i--;
    }
    set_puzzle_player_start_and_steps(x,y,20);
    set_effect_selection_goal(i,i,0);
}

void initialize_puzzle_stage(int stage)
{
    int i;
    demo_clear_all_board_cells();
    for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
    ginfo.dice_count=0;
    effect_camera_velocity=0;
    if(stage<0) generate_random_puzzle_stage(-stage);
    else {
        switch((stage-1)/10) {
        case PUZZLE_GROUP_STAGES_1_TO_10: setup_puzzle_stages_1_to_10(stage%10);break;
        case PUZZLE_GROUP_STAGES_11_TO_20: setup_puzzle_stages_11_to_20(stage%10);break;
        case PUZZLE_GROUP_STAGES_21_TO_30: setup_puzzle_stages_21_to_30(stage%10);break;
        case PUZZLE_GROUP_STAGES_31_TO_40: setup_puzzle_stages_31_to_40(stage%10);break;
        case PUZZLE_GROUP_STAGES_41_TO_50: setup_puzzle_stages_41_to_50(stage%10);break;
        case PUZZLE_GROUP_STAGES_51_TO_60: setup_puzzle_stages_51_to_60(stage%10);break;
        case PUZZLE_GROUP_STAGES_61_TO_70: setup_puzzle_stages_61_to_70(stage%10);break;
        case PUZZLE_GROUP_STAGES_71_TO_80: setup_puzzle_stages_71_to_80(stage%10);break;
        case PUZZLE_GROUP_STAGES_81_TO_90: setup_puzzle_stages_81_to_90(stage%10);break;
        case PUZZLE_GROUP_STAGES_91_TO_100: setup_puzzle_stages_91_to_100(stage%10);break;
        default: generate_random_puzzle_stage(stage);break;
        }
    }
    if(stage==0) {
        demo_clear_all_board_cells();
        for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
        ginfo.dice_count=0;
        place_puzzle_stage_die(3,3,1230,5);
        set_puzzle_player_start_and_steps(3,3,20);
    }
    link_player_die_display_model(0);
    if(ginfo.stage<0) player_config->theme=rand()%20;
    else player_config->theme=(ginfo.stage-1)/10+9;
    init_board_geometry_and_theme(player_config->width,player_config->depth);
    if(ginfo.stage>0) center_puzzle_camera_on_dice();
    else set_fixed_puzzle_camera_center();
}
