#include "dd/menu_choices.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/demo.h"
int demo_game_type_init_flag = 1;
/* Dispatch mode 0 to Trial selection, 1 to the alternate selection and transition, 2 to player join, and 3 to stage selection. Restore the saved camera before returning. */
int run_resource_selection_for_mode(void)
{
 struct RESOURCE_CAMERA saved;
 char choices[5];
 unsigned char cancel;
 memset(choices,0,5);
 cancel=0;
 choices[0]=1;
 saved=player_config->camera;
 if(ginfo.mode!=GAME_MODE_PUZZLE) cd_mute();
 demo_set_effect_fade_direction(1);
 switch(ginfo.mode) {
 case GAME_MODE_TRIAL:
  if(!select_game_type(&saved)) {
   cancel=1;
   player_config->kind=0;
  } else play_game_type_camera_transition(rand()%2,&saved);
  break;
 case GAME_MODE_BATTLE:
  if(!select_alternate_resource_mode(&saved)) cancel=1;
  else animate_resource_camera_transition(rand()%2,&saved);
  break;
 case GAME_MODE_WARS:
  if(game_menu_active) start_demo_left_sound_voice(5,ginfo.sound_volume);
  if(!show_resource_join(&saved,choices)) cancel=1;
  else {
   fade_out_demo_paired_sound_voices(ginfo.sound_volume,600);
   player_config->camera=saved;
   update_resource_matrices();
   finish_resource_join(&saved,choices);
  }
  break;
 case GAME_MODE_PUZZLE:
  if(!select_resource_stage(&saved)) cancel=1;
  break;
 }
 if(cancel) VSync(0);
 stop_demo_left_sound_voice();
 player_config->camera=saved;
 update_resource_matrices();
 demo_update_order_table_near_limit();
 demo_update_order_table_far_limit();
 if(cancel || demo_player_input_has_all_buttons(0,0x900)) return 0;
 GsGetLws(players[0].object.coord2,&players[0].world,&players[0].screen);
 GsSetLsMatrix(&players[0].screen);
 update_hud_projection_and_scale();
 if(ginfo.mode!=GAME_MODE_PUZZLE) cd_play(ginfo.cd_status);
 return 1;
}

/* Approach the saved camera over 240 frames, optionally cutting to four views of the active player. Pad input can skip the transition. */
int play_game_type_camera_transition(int style,struct RESOURCE_CAMERA *camera)
{
    int frame,buffer;
    GsOT *ot;
    if(ginfo.stage>=2) return 1;
    reset_actor_vertex_mime_block(player_config->offset,20);
    reset_actor_vertex_mime_block(player_config->offset+1,20);
    for(frame=0;frame<240;frame++) {
        if(!poll_demo_pads() || demo_player_pad_just_pressed(active_player,0x820)) break;
        if(player_config->kind==2 && demo_any_player_pad_just_pressed(0x820)) break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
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
        sort_demo_dice_with_state_lighting(ot);
        project_and_sort_all_board_cells(ot);
        demo_project_and_draw_visible_board_walls(ot);
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,ot);GsDrawOt(ot);
    }
    return !demo_player_input_has_all_buttons(0,0x900);
}

/* Refresh the resource world and first player's transforms, leaving the player's screen matrix active. */
void refresh_resource_world_and_first_player_matrices(void)
{
    struct PLAYER_STATE *p;
    GsGetLs(&resource_world,&world_matrix);
    demo_update_order_table_near_limit();
    demo_update_order_table_far_limit();
    p=players;
    GsGetLws(p->object.coord2,&p->world,&p->screen);
    GsSetLsMatrix(&p->screen);
    update_hud_projection_and_scale();
}

/* Select Trial game type (ENDLESS, TIME LIMITED, EXHIBITION, EXIT) into player_config->kind. */
int select_game_type(struct RESOURCE_CAMERA *camera)
{
    short selected=player_config->kind;
    int frame,enabled,buffer,first,last;
    GsOT *ot,*footer_ot;
    char text[16];
    frame=0;
    set_resource_camera(-375,1650,player_config->width*530,424,player_config->depth*530,8480,&player_config->camera);
    refresh_resource_world_and_first_player_matrices();
    enabled=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
    if(!enabled && player_config->kind==2) {
        player_config->kind=0;
        demo_init_game_round(0);
        ginfo.stage--;
        selected=TRIAL_MENU_ENDLESS;
    }
    for(;;) {
        GAMESTATE *state=&ginfo;
        u_long ot_base=(u_long)ordering_tables;
        u_long tag_base=(u_long)ordering_tags;
        if(!poll_demo_pads()) break;
        if(system_request==3) {system_request=0;break;}
        enabled=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
        if(!is_demo_player_pad_available(0) && !is_demo_player_pad_available(1)) {
            selected=TRIAL_MENU_EXIT;
            active_player=0;
            player_config->kind=0;
        } else if(!enabled) {
            if(!is_demo_player_pad_available(active_player)) {
                active_player=!active_player;
                demo_init_game_round(0);
                state->stage--;
            }
            if(selected==TRIAL_MENU_EXHIBITION) {
                player_config->kind=0;
                demo_init_game_round(0);
                state->stage--;
                selected=TRIAL_MENU_ENDLESS;
            }
        }
        if(demo_player_pad_just_pressed(active_player,0x40)) {play_demo_sound_effect(34);return 0;}
        if(demo_player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selected--;
            if(selected<TRIAL_MENU_ENDLESS) selected=TRIAL_MENU_EXIT;
            if(selected<TRIAL_MENU_EXIT) player_config->kind=selected;
            else player_config->kind=0;
            if(!enabled) {
                if(!is_demo_player_pad_available(active_player)) active_player=!active_player;
                if(selected==TRIAL_MENU_EXHIBITION) {selected=TRIAL_MENU_TIME_LIMIT;player_config->kind=1;}
            }
            demo_init_game_round(0);state->stage--;
        } else if(demo_player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selected++;
            if(selected>TRIAL_MENU_EXIT) selected=TRIAL_MENU_ENDLESS;
            if(selected<TRIAL_MENU_EXIT) player_config->kind=selected;
            else player_config->kind=0;
            if(!enabled) {
                if(!is_demo_player_pad_available(active_player)) active_player=!active_player;
                if(selected==TRIAL_MENU_EXHIBITION) {selected=TRIAL_MENU_EXIT;player_config->kind=0;}
            }
            demo_init_game_round(0);state->stage--;
        }
        set_actor_animation_scale(player_config->offset,20,4096);
        set_actor_animation_scale(player_config->offset+1,20,4096);
        if(demo_player_pad_just_pressed(active_player,0x20)) {
            switch(selected) {
            case TRIAL_MENU_ENDLESS:play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_TIME_LIMIT:player_config->kind=selected;play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_EXHIBITION:player_config->kind=selected;play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_EXIT:play_demo_sound_effect(34);return 0;
            }
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        ot=(GsOT *)(buffer*sizeof(GsOT)+ot_base);
        GsClearOt(0,0,ot);
        set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,424,player_config->depth*530,8480,&player_config->camera);
        draw_game_type_labels_and_indicator(selected,ot);
        if(selected!=TRIAL_MENU_EXIT) sort_demo_players_beyond_ot_limit(ot,buffer);
        sort_demo_player_associated_dice(ot);
        if(selected==TRIAL_MENU_TIME_LIMIT) {
            if(active_player==0) {draw_upper_hud_label(90,resource_time_label,ot,5);draw_short_game_clock(112,ot);}
            if(active_player==1) {draw_upper_hud_label(-150,resource_time_label,ot,5);draw_short_game_clock(-128,ot);}
            draw_upper_hud_label(201,resource_record_label,ot,5);
            draw_six_hud_digits_to_ot(186,-180,state->high,ot,5);
        } else if(selected==TRIAL_MENU_ENDLESS) {
            draw_upper_hud_label(201,resource_record_label,ot,5);
            draw_six_hud_digits_to_ot(186,-180,state->high,ot,5);
        }
        sprintf(text,resource_select_prompt);
        if((frame/30)&1) {
            int player=active_player;
            draw_scaled_palette_text(player*420-260,60,text,3276,0,(GsOT *)(buffer*sizeof(GsOT)+ot_base),player);
        }
        /* Recompute OT pointer so local-alloc keeps footer_ot in s0 through GsSortClear/GsDrawOt. */
        footer_ot=(GsOT *)(buffer*sizeof(GsOT)+ot_base);
        {
            int player=active_player;
            demo_draw_flashing_direction_highlights(player*420-210,132,4096,1,footer_ot,frame,player);
            frame++;
        }
        first=ot_first;
        last=ot_limit-1;
        catPrim((GsOT_TAG *)(buffer*4096+tag_base+1021*4),getaddr((GsOT_TAG *)(buffer*4096+first*4+tag_base)));
        catPrim((GsOT_TAG *)(buffer*4096+last*4+tag_base),getaddr((GsOT_TAG *)(buffer*4096+tag_base+4)));
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,footer_ot);GsDrawOt(footer_ot);
    }
    return !demo_player_input_has_all_buttons(0,0x900);
}

/* Draw the game-type menu and active-player cursor. Rows 0-3 are Endless, Time Limited, Exhibition and Exit. */
void draw_game_type_labels_and_indicator(short selected,GsOT *ot)
{
    char labels[4][16]={"ENDLESS","TIME LIMITED","EXHIBITION","EXIT"};
    int enabled=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
    short i;
    int normal=selected*26+90,y;
    draw_oriented_indicator(-105,selected>=3?normal+6:normal,ot,2730,1,active_player);
    y=normal-3;
    if(selected==3) y=normal+3;
    draw_scaled_palette_text(-85,y,labels[selected],2867,0,ot,5);
    draw_scaled_palette_text(-82,selected==3?normal+6:normal,labels[selected],2867,0,ot,7);
    for(i=0;i<4;i++) {
        if(i!=selected) {
            if(i==2 && !enabled) draw_scaled_palette_text(-85,142,labels[2],2867,0,ot,7);
            normal=i*26+90;
            y=normal;
            if(i==3) y=normal+6;
            draw_scaled_palette_text(-85,y,labels[i],2867,0,ot,6);
            y=normal+1;
            if(i==3) y=normal+7;
            draw_scaled_palette_text(-84,y,labels[i],2867,0,ot,7);
        }
    }
    demo_draw_fading_cursor_box(-130,70,260,124,ot);
}

char resource_time_label[] = "TIME";
char resource_record_label[] = "RECORD";
char resource_select_prompt[] = "SELECT";
