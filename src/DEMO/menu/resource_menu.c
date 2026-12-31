#include "dd/menu_choices.h"
#include "dd/menus.h"
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/demo.h"
int demo_resource_menu_init_flag = 1;

/* The Battle menu previews changes directly on the two players. Keep the
 * original CPU flags so switching opponents only clears the win tally on
 * confirmation. With one pad the human-vs-human row is unavailable. */
int select_alternate_resource_mode(struct RESOURCE_CAMERA *camera)
{
    int frame,enabled,buffer,i;
    short selected;
    char text[16];
    int inactive[2];
    frame=0;
    inactive[0]=players[0].cpu;
    inactive[1]=players[1].cpu;
    selected=BATTLE_MENU_TWO_PLAYERS;
    if(players[active_player].cpu>0) active_player=!active_player;
    if(inactive[0]>0 || inactive[1]>0) selected=BATTLE_MENU_CPU;
    enabled=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
    if(!enabled) selected=BATTLE_MENU_CPU;
    set_resource_camera(-375,1650,player_config->width*530,1000,player_config->depth*530,23480+(player_config->width-8)*2600,&player_config->camera);
    GsGetLs(&resource_world,&world_matrix);
    demo_update_order_table_near_limit();
    demo_update_order_table_far_limit();
    GsGetLws(players[0].object.coord2,&players[0].world,&players[0].screen);
    GsSetLsMatrix(&players[0].screen);
    update_hud_projection_and_scale();
    for(;;) {
        if(!poll_demo_pads()) break;
        if(system_request==3) {system_request=0;break;}
        enabled=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
        if(demo_player_pad_just_pressed(active_player,0x40) && ginfo.stage==1) {
            play_demo_sound_effect(34);
            return 0;
        }
        if(demo_player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selected--;
            if(enabled) {
                if(selected<BATTLE_MENU_TWO_PLAYERS) selected=BATTLE_MENU_EXIT;
            } else {
                if(selected<=BATTLE_MENU_TWO_PLAYERS) selected=BATTLE_MENU_EXIT;
            }
            if(selected==BATTLE_MENU_TWO_PLAYERS) {
                players[0].mode_counters[0]=players[1].mode_counters[0]=4;
                for(i=1;i<5;i++)
                    players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=0;
                for(i=5;i<7;i++)
                    players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=7;
            }
        } else if(demo_player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selected++;
            if(enabled) {
                if(selected>=4) selected=BATTLE_MENU_TWO_PLAYERS;
            } else {
                if(selected>=4) selected=BATTLE_MENU_CPU;
            }
            if(selected==BATTLE_MENU_TWO_PLAYERS) {
                players[0].mode_counters[0]=players[1].mode_counters[0]=4;
                for(i=1;i<5;i++)
                    players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=0;
                for(i=5;i<7;i++)
                    players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=7;
            }
        }
        if(demo_player_pad_just_pressed(active_player,0x20)) {
            switch(selected) {
            case BATTLE_MENU_TWO_PLAYERS:
                if(inactive[!active_player]>0)
                    players[0].wins=players[1].wins=0;
                play_demo_sound_effect(33);
                return 1;
            case BATTLE_MENU_CPU:
                if(inactive[!active_player]==0)
                    players[0].wins=players[1].wins=0;
                play_demo_sound_effect(33);
                return 1;
            case BATTLE_MENU_SETTINGS:
                play_demo_sound_effect(33);
                /* Practice shares the board and view. Rebuild the preview's
                 * projection and depth limits before drawing the menu again. */
                frame=show_resource_practice_settings(camera,frame);
                if(frame==-1) return 0;
                set_resource_camera(-375,1650,player_config->width*530,1000,player_config->depth*530,23480+(player_config->width-8)*2600,&player_config->camera);
                GsGetLs(&resource_world,&world_matrix);
                demo_update_order_table_near_limit();
                demo_update_order_table_far_limit();
                GsGetLws(players[0].object.coord2,&players[0].world,&players[0].screen);
                GsSetLsMatrix(&players[0].screen);
                update_hud_projection_and_scale();
                selected=inactive[!active_player]!=0;
                break;
            case BATTLE_MENU_EXIT:
                play_demo_sound_effect(34);
                return 0;
            }
        }
        if(!is_demo_player_pad_available(0) && !is_demo_player_pad_available(1)) {
            active_player=0;
        } else if(!enabled) {
            if(!is_demo_player_pad_available(active_player))
                active_player=!active_player;
            if(!selected) selected=BATTLE_MENU_CPU;
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        /* Two humans adjust their own slots; against the CPU the active
         * pad sets both sides. A slot value of seven hides it. */
        switch(selected) {
        case BATTLE_MENU_TWO_PLAYERS:
            if(demo_player_pad_just_pressed(0,0x2000) && players[0].mode_counters[0]!=6) {
                play_demo_sound_effect(32);
                players[0].mode_counters[0]++;
                players[0].mode_counters[players[0].mode_counters[0]]=0;
            }
            else if(demo_player_pad_just_pressed(0,0x8000) && players[0].mode_counters[0]>=4) {
                play_demo_sound_effect(32);
                players[0].mode_counters[players[0].mode_counters[0]]=7;
                players[0].mode_counters[0]--;
            }
            if(demo_player_pad_just_pressed(1,0x2000) && players[1].mode_counters[0]!=6) {
                play_demo_sound_effect(32);
                players[1].mode_counters[0]++;
                players[1].mode_counters[players[1].mode_counters[0]]=0;
            }
            else if(demo_player_pad_just_pressed(1,0x8000) && players[1].mode_counters[0]>=4) {
                play_demo_sound_effect(32);
                players[1].mode_counters[players[1].mode_counters[0]]=7;
                players[1].mode_counters[0]--;
            }
            mode_configs[1].kind=(players[0].mode_counters[0]-3)*4+(players[1].mode_counters[0]+1)%4;
            layout_hud_slot_panels();
            players[active_player].cpu=0;
            players[!active_player].cpu=0;
            break;
        case BATTLE_MENU_CPU:
            for(i=0;i<7;i++)
                players[!active_player].mode_counters[i]=players[active_player].mode_counters[i];
            if(demo_player_pad_just_pressed(active_player,0x2000) && players[active_player].mode_counters[0]!=6) {
                play_demo_sound_effect(32);
                players[active_player].mode_counters[0]++;
                players[!active_player].mode_counters[0]++;
                players[active_player].mode_counters[players[active_player].mode_counters[0]]=0;
                players[!active_player].mode_counters[players[!active_player].mode_counters[0]]=0;
            } else if(demo_player_pad_just_pressed(active_player,0x8000) && players[active_player].mode_counters[0]>=4) {
                play_demo_sound_effect(32);
                players[active_player].mode_counters[players[active_player].mode_counters[0]]=7;
                players[!active_player].mode_counters[players[!active_player].mode_counters[0]]=7;
                players[active_player].mode_counters[0]--;
                players[!active_player].mode_counters[0]--;
            }
            mode_configs[1].kind=(players[active_player].mode_counters[0]-3)*4+(players[!active_player].mode_counters[0]+1)%4;
            layout_hud_slot_panels();
            players[active_player].cpu=0;
            players[!active_player].cpu=select_demo_ai_id(!active_player,players[active_player].wins-players[!active_player].wins);
            break;
        case BATTLE_MENU_SETTINGS:
            break;
        }
        set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,1000,player_config->depth*530,23480+(player_config->width-8)*2600,&player_config->camera);
        if(selected==BATTLE_MENU_TWO_PLAYERS) {
            if(players[!active_player].mode_counters[0]==3)
                demo_draw_flashing_direction_highlights(!active_player*440-220,132,4096,6,&ordering_tables[buffer],frame,!active_player);
            else if(players[!active_player].mode_counters[0]==6)
                demo_draw_flashing_direction_highlights(!active_player*440-220,132,4096,5,&ordering_tables[buffer],frame,!active_player);
            else
                demo_draw_flashing_direction_highlights(!active_player*440-220,132,4096,0,&ordering_tables[buffer],frame,!active_player);
            draw_small_palette_text(!active_player*440-304,132,"EASY      HARD",&ordering_tables[buffer],!active_player);
        }
        if(selected==BATTLE_MENU_TWO_PLAYERS || selected==BATTLE_MENU_CPU) {
            if((inactive[!active_player]==0 && players[!active_player].cpu!=0) ||
               (inactive[!active_player]!=0 && players[!active_player].cpu==0)) {
                for(i=0;i<2;i++)
                    draw_scaled_palette_text(i*220-110,20,resource_zero,0x2000,0,&ordering_tables[buffer],i);
            } else {
                for(i=0;i<2;i++) {
                    if(i==previous_active_player) {
                        sprintf(text,resource_integer_format,players[i].wins);
                        draw_scaled_palette_text(i*220-110-(players[i].wins>=10?26:0),20,text,0x3000+rsin((frame%64)*64),0,&ordering_tables[buffer],i);
                    } else {
                        sprintf(text,resource_integer_format,players[i].wins);
                        draw_scaled_palette_text(i*220-110-(players[i].wins>=10?26:0),20,text,0x2000,0,&ordering_tables[buffer],i);
                    }
                }
            }
            draw_scaled_palette_text(-16,20,resource_vs,0x1555,0,&ordering_tables[buffer],5);
            draw_small_palette_text(active_player*440-304,132,"EASY      HARD",&ordering_tables[buffer],active_player);
            sprintf(text,resource_integer_format,players[0].mode_counters[0]);
            draw_scaled_palette_text(-170,-164,text,0x1000,0,&ordering_tables[buffer],0);
            sprintf(text,resource_integer_format,players[1].mode_counters[0]);
            draw_scaled_palette_text(170,-164,text,0x1000,0,&ordering_tables[buffer],1);
        }
        draw_resource_options(selected,&ordering_tables[buffer]);
        if(selected!=BATTLE_MENU_EXIT) {
            sort_visible_player_models(&ordering_tables[buffer]);
            sort_demo_player_associated_dice(&ordering_tables[buffer]);
            project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        } else {
            project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        }
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if(selected==BATTLE_MENU_TWO_PLAYERS || selected==BATTLE_MENU_CPU) {
            project_player_origins_to_screen();
            draw_demo_player_labels_and_blink_com(&ordering_tables[buffer],frame);
        }
        if(selected!=BATTLE_MENU_EXIT) {
            draw_hud_slot_dice_and_advance_counters(&ordering_tables[buffer]);
            demo_draw_hud_clock(&ordering_tables[buffer],ot_limit);
            demo_draw_hud_slot_panels(&ordering_tables[buffer]);
        }
        sprintf(text,resource_select_prompt);
        if((frame/30)&1)
            draw_scaled_palette_text(active_player*440-270,60,text,3276,0,&ordering_tables[buffer],active_player);
        if(selected==BATTLE_MENU_TWO_PLAYERS || selected==BATTLE_MENU_CPU) {
            if((frame/60)&1) {
                if(players[active_player].mode_counters[0]==3)
                    demo_draw_flashing_direction_highlights(active_player*440-220,132,4096,6,&ordering_tables[buffer],frame,active_player);
                else if(players[active_player].mode_counters[0]==6)
                    demo_draw_flashing_direction_highlights(active_player*440-220,132,4096,5,&ordering_tables[buffer],frame,active_player);
                else
                    demo_draw_flashing_direction_highlights(active_player*440-220,132,4096,0,&ordering_tables[buffer],frame,active_player);
            } else {
                demo_draw_flashing_direction_highlights(active_player*440-220,132,4096,1,&ordering_tables[buffer],frame,active_player);
            }
        } else {
            demo_draw_flashing_direction_highlights(active_player*440-220,132,4096,1,&ordering_tables[buffer],frame,active_player);
        }
        frame++;
        ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
        ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0,0,0,&ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if(frame%60==0) play_demo_sound_effect(4);
    }
    return !demo_player_input_has_all_buttons(0,0x900);
}

void draw_resource_options(short selected,GsOT *buffer)
{
 char labels[4][16]={"VS MAN","VS COM","SETTING","EXIT"};
 int both;
 short i;
 both=is_demo_player_pad_available(0)&is_demo_player_pad_available(1);
 draw_oriented_indicator(-95,90+26*selected+(selected>=2?6:0),buffer,0xaaa,1,active_player);
 draw_scaled_palette_text(-75,87+26*selected+(selected>=2?6:0),labels[selected],0xe66,0,buffer,5);
 draw_scaled_palette_text(-72,90+26*selected+(selected>=2?6:0),labels[selected],0xe66,0,buffer,7);
 for(i=0;i<4;i++) {
  if(i!=selected) {
   if(i==0 && both==0) {
    draw_scaled_palette_text(-75,90,labels[i],0xb33,0,buffer,7);
    draw_scaled_palette_text(-74,91,labels[i],0xb33,0,buffer,7);
   } else {
    draw_scaled_palette_text(-75,90+26*i+(i>=2?6:0),labels[i],0xb33,0,buffer,6);
    draw_scaled_palette_text(-74,91+26*i+(i>=2?6:0),labels[i],0xb33,0,buffer,7);
   }
  }
 }
 demo_draw_fading_cursor_box(-120,70,240,124,buffer);
}

int animate_resource_camera_transition(int page,struct RESOURCE_CAMERA *c)
{
 int old_x,old_z;
 int frame,angle;
 int pitch,yaw,x,y,z;
 int buffer;
 if(ginfo.stage>=2) return 1;
 play_demo_sound_effect(0);
 old_x=players[0].coordinate.coord.t[0];
 old_z=players[0].coordinate.coord.t[2];
 pitch=c->pitch-651;
 yaw=c->yaw+2400;
 for(frame=0,angle=0;frame<240;frame++) {
  if(!poll_demo_pads()) break;
  if(ginfo.stage>=3) break;
  if(demo_any_player_pad_just_pressed(0x820)) break;
  buffer=GsGetActiveBuff();
  GsSetWorkBase(demo_packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  switch(page) {
  case CAMERA_TRANSITION_ORBIT:
   pitch=c->pitch*(rcos(angle/120)+4096)/8192;
   y=c->y-600*rsin(angle/240)/4096*rsin(angle/240)/4096;
   if(frame<120) {
    yaw=c->yaw+4096+(rcos(angle/240)-4096)/4;
    x=c->x+(c->x-old_x)*(rcos(angle/120)-4096)/8192;
    z=c->z+(c->z-old_z)*(rcos(angle/120)-4096)/8192;
   } else {
    yaw=c->yaw+4096+(4096-rcos(angle/240))/4;
    x=c->x-(c->x-old_x)*(rcos(angle/120)-4096)/8192;
    z=c->z-(c->z-old_z)*(rcos(angle/120)-4096)/8192;
   }
   set_resource_camera(pitch,yaw,x,y,z,c->distance-(c->distance-5000)*rsin(angle/240)/4096*rsin(angle/240)/4096,&player_config->camera);
   break;
  case CAMERA_TRANSITION_SETTLE:
   pitch+=3;
   if(pitch>c->pitch) pitch=c->pitch;
   yaw-=11;
   if(yaw<c->yaw) yaw=c->yaw;
   set_resource_camera(pitch,yaw,c->x,c->y,c->z,c->distance,&player_config->camera);
   break;
  case CAMERA_TRANSITION_DOLLY:
   if(frame<30)
    set_resource_camera(frame*6-375,1650,c->x,c->y,c->z,26000-(2*frame)*(500-frame*8),&player_config->camera);
   else if(frame<60)
    set_resource_camera(frame*6-375,1650,c->x,c->y-(frame-30)*16,c->z,10400,&player_config->camera);
   else {
    /* Clamp the clock at the phase start before interpolation. */
    int elapsed=frame<60?0:frame-60;
    if(frame<150)
     set_resource_camera(-15+elapsed*(c->pitch+15)/180,1650+(c->yaw+2446)*elapsed*elapsed/16200,c->x,c->y-480+elapsed*480/180,c->z,10400+elapsed*(c->distance-10400)/180,&player_config->camera);
    else if(frame<240)
     set_resource_camera(-15+elapsed*(c->pitch+15)/180,c->yaw+(c->yaw+2446)*(240-frame)*(frame-240)/16200,c->x,c->y-480+elapsed*480/180,c->z,10400+elapsed*(c->distance-10400)/180,&player_config->camera);
   }
   break;
  }
  sort_visible_player_models(&ordering_tables[buffer]);
  sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
  project_and_sort_all_board_cells(&ordering_tables[buffer]);
  demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
  VSync(0);ResetGraph(1);angle+=4096;GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 return !demo_player_input_has_all_buttons(0,0x900);
}

/* Labels shared with the stage-select and join screens. */

char resource_zero[] = "0";
char resource_integer_format[] = "%d";
char resource_vs[] = "VS";
