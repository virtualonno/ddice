/* Consecutive board-camera and placement controls; original TU extends further. */
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/resource.h"
#include <libetc.h>
#include "dd/main_config.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/menus.h"

/* Render the puzzle camera and help box transition, reversing it when opening is zero. Modes 0 and 2 use the standard slide, 1 uses a 400-unit slide, and 3 offsets the box left. */
void animate_puzzle_camera_and_help_box(int opening,int mode)
{
    int frame,t,i,buffer;
    for(frame=0;frame<120;frame+=2) {
        t=frame;
        if(opening==0) t=120-frame;
        switch(mode) {
        case GAME_MODE_TRIAL:
            player_config->camera.distance=17840+t*20;
            player_config->camera.x=player_config->width*530+t*6;
            player_config->camera.z=player_config->depth*530+t*6;
            break;
        case GAME_MODE_BATTLE:
            player_config->camera.distance=18480+t*25;
            player_config->camera.x=player_config->width*530+t*16;
            player_config->camera.z=player_config->depth*530-t*4;
            break;
        case GAME_MODE_WARS:
            player_config->camera.distance=24640+t*28;
            player_config->camera.x=player_config->width*530+t*8;
            player_config->camera.z=player_config->depth*530+t*16;
            break;
        case GAME_MODE_PUZZLE:
            player_config->camera.distance=13872+t*28;
            player_config->camera.x=player_config->width*530-t*6;
            player_config->camera.z=player_config->depth*530-t*6;
            break;
        }
        update_resource_view(player_config->width,player_config->depth,&player_config->camera);
        GsSetRefView2L(&resource_view);
        for(i=0;i<player_config->object_count;i++)
            if(dice_pool[i].state>=DIE_STATE_FALLING) GsGetLs(dice_pool[i].object.coord2,&dice_pool[i].screen);
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        render_board_dice_and_player_highlights(&ordering_tables[buffer]);
        project_and_sort_all_board_cells(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        switch(mode) {
        case GAME_MODE_TRIAL: draw_fading_cursor_box(0,t*DD_HELP_BOX_SLIDE/120-300,DD_HELP_BOX_W,DD_HELP_BOX_H,&ordering_tables[buffer]); break;
        case GAME_MODE_BATTLE: draw_fading_cursor_box(0,t*400/120-300,DD_HELP_BOX_W,DD_HELP_BOX_H,&ordering_tables[buffer]); break;
        case GAME_MODE_WARS: draw_fading_cursor_box(0,t*DD_HELP_BOX_SLIDE/120-300,DD_HELP_BOX_W,DD_HELP_BOX_H,&ordering_tables[buffer]); break;
        case GAME_MODE_PUZZLE: draw_fading_cursor_box(-280,t*DD_HELP_BOX_SLIDE/120-300,DD_HELP_BOX_W,DD_HELP_BOX_H,&ordering_tables[buffer]); break;
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0,0,0,&ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
}
/* Apply the fixed puzzle view and refresh visible dice matrices. Modes 0-3 select positive diagonal, positive X/negative Z, distant positive diagonal, and negative diagonal offsets respectively. */
void set_puzzle_camera_preset(int mode)
{
    int i;
    switch(mode) {
    case GAME_MODE_TRIAL:
        player_config->camera.distance=20240;
        player_config->camera.x=player_config->width*530+720;
        player_config->camera.z=player_config->depth*530+720;
        break;
    case GAME_MODE_BATTLE:
        player_config->camera.distance=21480;
        player_config->camera.x=player_config->width*530+1920;
        player_config->camera.z=player_config->depth*530-480;
        break;
    case GAME_MODE_WARS:
        player_config->camera.distance=27760;
        player_config->camera.x=player_config->width*530+960;
        player_config->camera.z=player_config->depth*530+960;
        break;
    case GAME_MODE_PUZZLE:
        player_config->camera.distance=17232;
        player_config->camera.x=player_config->width*530-720;
        player_config->camera.z=player_config->depth*530-720;
        break;
    }
    update_resource_view(player_config->width,player_config->depth,&player_config->camera);
    GsSetRefView2L(&resource_view);
    for(i=0;i<player_config->object_count;i++)
        if(dice_pool[i].state>=DIE_STATE_FALLING) GsGetLs(dice_pool[i].object.coord2,&dice_pool[i].screen);
}
/* Skip states -4, -3 and 0; update state -2 separately, sinking dice at -1, and movement directions 1-4. Apply rotation using the resulting state. */
void update_demo_dice_motion(void)
{
    int i;
    for(i=0;i<player_config->object_count;i++) {
        switch(dice_pool[i].state) {
        case DIE_STATE_ABSENT: case DIE_STATE_UNUSED: case DIE_STATE_STANDING: continue;
        case DIE_STATE_FALLING: update_falling_die(i); break;
        case DIE_STATE_SINKING: update_sinking_die(i); break;
        case DIE_STATE_ROLL_DOWN: dispatch_die_movement(i,DIR_DOWN); break;
        case DIE_STATE_ROLL_UP: dispatch_die_movement(i,DIR_UP); break;
        case DIE_STATE_ROLL_RIGHT: dispatch_die_movement(i,DIR_RIGHT); break;
        case DIE_STATE_ROLL_LEFT: dispatch_die_movement(i,DIR_LEFT); break;
        }
        demo_apply_rotation_to_coordinate(&dice_pool[i].rotation,&dice_pool[i].coordinate,dice_pool[i].state);
    }
}
/* Populate the die pool and board squares from ordered placement triples before initializing round players. */
void place_manual_demo_dice(struct BOARD_TRIPLE *table, int count_arg)
{
    short count = count_arg;
    int i;
    demo_clear_all_board_cells();
    for(i=0;i<count;i++) {
        int x=table[i].x,y=table[i].y,value=table[i].value;
        dice_pool[i].orientation_code=value;
        board_squares[y][x].value=value;
        board_squares[y][x].dice=i;
        dice_pool[i].column=x;
        dice_pool[i].row=y;
    }
    initialize_round_dice_pool();
    initialize_round_players();
}
