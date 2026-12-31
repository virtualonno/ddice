/* Game mode selection and preset configuration screens. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/menus.h"
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <libetc.h>
#include "dd/state.h"
#include "dd/controls.h"
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"

int run_game_mode_setup(void)
{
    struct RESOURCE_CAMERA saved;
    char choices[5];
    unsigned char cancel;
    int i;
    memset(choices,0,5);
    cancel=0;
    choices[0]=1;
    saved=player_config->camera;
    if(ginfo.mode!=GAME_MODE_PUZZLE) cd_mute();
    set_effect_fade_direction(1);
    switch(ginfo.mode) {
    case GAME_MODE_TRIAL:
        if(!run_game_type_menu(&saved)) {
            cancel=1;
            player_config->kind=0;
        } else play_game_type_camera_intro(rand()%2,&saved);
        break;
    case GAME_MODE_BATTLE:
        if(!run_resource_versus_options(&saved)) cancel=1;
        else play_round_intro_camera_sweep(rand()%2,&saved);
        break;
    case GAME_MODE_WARS:
        if(game_menu_active) start_left_sound_voice(5,ginfo.sound_volume);
        if(!show_resource_join(&saved,choices)) cancel=1;
        else {
            fade_out_paired_sound_voices(ginfo.sound_volume,600);
            player_config->camera=saved;
            update_resource_matrices();
            finish_resource_join(&saved,choices);
            if(first_player_holds_start_select()) cancel=1;
        }
        break;
    case GAME_MODE_PUZZLE:
        if(!select_resource_stage(&saved)) cancel=1;
        break;
    }
    if(cancel) VSync(0);
    stop_left_sound_voice();
    player_config->camera=saved;
    update_resource_matrices();
    update_order_table_near_limit();
    update_order_table_far_limit();
    if(cancel || player_input_has_all_buttons(0,0x900)) return 0;
    for(i=0;i<player_config->player_count;i++)
        GsGetLs(players[i].object.coord2,&players[i].screen);
    update_hud_projection();
    if(ginfo.mode!=GAME_MODE_PUZZLE) cd_play(ginfo.cd_status);
    return 1;
}

int play_game_type_camera_intro(int style,struct RESOURCE_CAMERA *camera)
{
    int frame,buffer;
    GsOT *ot;
    if(ginfo.stage>=2) return 1;
    reset_actor_vertex_mime_block(player_config->offset,20);
    reset_actor_vertex_mime_block(player_config->offset+1,20);
    for(frame=0;frame<240;frame++) {
        if(!poll_game_continue() || player_pad_just_pressed(active_player,DD_PAD_START_CONFIRM)) break;
        if(player_config->kind==2 && any_player_pad_just_pressed(DD_PAD_START_CONFIRM)) break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        if(style) {
            if(frame>=44 && frame<53)
                set_resource_camera(-256,0,players[active_player].coordinate.coord.t[0],players[active_player].coordinate.coord.t[1]-600,players[active_player].coordinate.coord.t[2],6000,&player_config->camera);
            else if(frame>=92 && frame<101)
                set_resource_camera(-256,1024,players[active_player].coordinate.coord.t[0],players[active_player].coordinate.coord.t[1]-600,players[active_player].coordinate.coord.t[2],6000,&player_config->camera);
            else if(frame>=140 && frame<149)
                set_resource_camera(-256,3072,players[active_player].coordinate.coord.t[0],players[active_player].coordinate.coord.t[1]-600,players[active_player].coordinate.coord.t[2],6000,&player_config->camera);
            else if(frame>=188 && frame<197)
                set_resource_camera(-256,2048,players[active_player].coordinate.coord.t[0],players[active_player].coordinate.coord.t[1]-600,players[active_player].coordinate.coord.t[2],6000,&player_config->camera);
            else {
                set_resource_camera(camera->pitch-652*(240-frame)*(240-frame)/57600,camera->yaw-3232*(240-frame)*(240-frame)/57600,camera->x,camera->y,camera->z,camera->distance+(240-frame)*(240-frame)*27160/57600,&player_config->camera);
            }
        } else {
            set_resource_camera(camera->pitch,camera->yaw-3232*(240-frame)*(240-frame)/57600,camera->x,camera->y,camera->z,camera->distance+(240-frame)*(240-frame)*27160/57600,&player_config->camera);
        }
        ot=&ordering_tables[buffer];
        sort_visible_player_models(ot);
        render_all_active_dice(ot);
        project_and_sort_all_board_cells(ot);
        project_and_draw_visible_board_walls(ot);
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,ot);GsDrawOt(ot);
    }
    return !player_input_has_all_buttons(0,0x900);
}
