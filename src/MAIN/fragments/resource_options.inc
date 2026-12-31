#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
#include "dd/controls.h"
#include "dd/font.h"
#include <string.h>
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include "dd/resource.h"
/* Versus-mode option menu, layout drawing, and camera animation. */

int run_resource_versus_settings(struct RESOURCE_CAMERA *camera,int frame);
int select_player_ai_id(int,int);
#if DD_HAS_PRESS_PROMPT
#endif
/* Private view of the existing player storage, also used by resource_join.c. */

static void refresh_resource_matrices(void)
{
 int i;
 GsGetLs(&resource_world,&world_matrix);
 update_order_table_near_limit();
 update_order_table_far_limit();
 for(i=0;i<player_config->player_count;i++)
  GsGetLs(players[i].object.coord2,&players[i].screen);
 update_hud_projection();
}

/* Selection 0 is VS MAN with independent difficulties, 1 is VS COM with shared difficulty, 2 opens settings, and 3 exits. Confirming either opponent starts play. */
int run_resource_versus_options(struct RESOURCE_CAMERA *camera)
{
 char text[16];
 int inactive[2];
 int frame=0;
 short selected=0;
 int both,buffer,i;
 inactive[0]=players[0].cpu;
 inactive[1]=players[1].cpu;
 if(players[active_player].cpu>0)
  active_player=!active_player;
 if(inactive[0]>0 || inactive[1]>0)
  selected=1;
 both=is_player_pad_connected(0)&is_player_pad_connected(1);
 if(!both)
  selected=1;
 set_resource_camera(-375,1650,530*player_config->width,1000,530*player_config->depth,
  23480+(player_config->width-8)*2600,&player_config->camera);
 refresh_resource_matrices();
 for(;;) {
  if(!poll_game_continue()) break;
  if(system_request==3) {
   system_request=0;
   break;
  }
  both=is_player_pad_connected(0)&is_player_pad_connected(1);
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL) && ginfo.stage==1) {
   play_demo_sound_effect(34);
   return 0;
  }
  if(player_pad_just_pressed(active_player,0x1000)) {
   play_demo_sound_effect(31);
   selected--;
   if(both) {
    if(selected<0) selected=3;
   } else {
    if(selected<=0) selected=3;
   }
   if(selected==0) {
    players[0].mode_counters[0]=players[1].mode_counters[0]=4;
    for(i=1;i<5;i++)
     players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=0;
    for(i=5;i<7;i++)
     players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=7;
   }
  } else if(player_pad_just_pressed(active_player,0x4000)) {
   play_demo_sound_effect(31);
   selected++;
   if(both) {
    if(selected>3) selected=0;
   } else {
    if(selected>3) selected=1;
   }
   if(selected==0) {
    players[0].mode_counters[0]=players[1].mode_counters[0]=4;
    for(i=1;i<5;i++)
     players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=0;
    for(i=5;i<7;i++)
     players[!active_player].mode_counters[i]=players[active_player].mode_counters[i]=7;
   }
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
   switch(selected) {
   case 0:
    if(inactive[!active_player]>0)
     players[0].wins=players[1].wins=0;
    play_demo_sound_effect(33);
    return 1;
   case 1:
    if(inactive[!active_player]==0)
     players[0].wins=players[1].wins=0;
    play_demo_sound_effect(33);
    return 1;
   case 2:
    play_demo_sound_effect(33);
    frame=run_resource_versus_settings(camera,frame);
    if(frame==-1) return 0;
    set_resource_camera(-375,1650,530*player_config->width,1000,530*player_config->depth,
     23480+(player_config->width-8)*2600,&player_config->camera);
    refresh_resource_matrices();
    if(inactive[!active_player]) selected=1;
    else selected=0;
    break;
   case 3:
    play_demo_sound_effect(34);
    return 0;
   }
  }
  if(!is_player_pad_connected(0) && !is_player_pad_connected(1)) {
   active_player=0;
  } else if(!both) {
   if(!is_player_pad_connected(active_player))
    active_player=!active_player;
   if(selected==0)
    selected=1;
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  switch(selected) {
  case 0:
   if(player_pad_just_pressed(0,0x2000) && players[0].mode_counters[0]!=6) {
    play_demo_sound_effect(32);
    players[0].mode_counters[0]++;
    players[0].mode_counters[players[0].mode_counters[0]]=0;
   } else if(player_pad_just_pressed(0,0x8000) && players[0].mode_counters[0]>=4) {
    play_demo_sound_effect(32);
    players[0].mode_counters[players[0].mode_counters[0]]=7;
    players[0].mode_counters[0]--;
   }
   if(player_pad_just_pressed(1,0x2000) && players[1].mode_counters[0]!=6) {
    play_demo_sound_effect(32);
    players[1].mode_counters[0]++;
    players[1].mode_counters[players[1].mode_counters[0]]=0;
   } else if(player_pad_just_pressed(1,0x8000) && players[1].mode_counters[0]>=4) {
    play_demo_sound_effect(32);
    players[1].mode_counters[players[1].mode_counters[0]]=7;
    players[1].mode_counters[0]--;
   }
   mode_configs[1].kind=(players[0].mode_counters[0]-3)*4+(players[1].mode_counters[0]+1)%4;
   layout_hud_slot_panels();
   players[active_player].cpu=0;
   players[!active_player].cpu=0;
   break;
  case 1:
   for(i=0;i<7;i++)
    players[!active_player].mode_counters[i]=players[active_player].mode_counters[i];
   if(player_pad_just_pressed(active_player,0x2000) && players[active_player].mode_counters[0]!=6) {
    play_demo_sound_effect(32);
    players[active_player].mode_counters[0]++;
    players[!active_player].mode_counters[0]++;
    players[active_player].mode_counters[players[active_player].mode_counters[0]]=0;
    players[!active_player].mode_counters[players[!active_player].mode_counters[0]]=0;
   } else if(player_pad_just_pressed(active_player,0x8000) && players[active_player].mode_counters[0]>=4) {
    play_demo_sound_effect(32);
    players[active_player].mode_counters[players[active_player].mode_counters[0]]=7;
    players[!active_player].mode_counters[players[!active_player].mode_counters[0]]=7;
    players[active_player].mode_counters[0]--;
    players[!active_player].mode_counters[0]--;
   }
   mode_configs[1].kind=(players[active_player].mode_counters[0]-3)*4+(players[!active_player].mode_counters[0]+1)%4;
   layout_hud_slot_panels();
   players[active_player].cpu=0;
   players[!active_player].cpu=select_player_ai_id(!active_player,players[active_player].wins-players[!active_player].wins);
   break;
  case 2:
  case 3:
   break;
  }
  set_resource_camera(-375,1650+(frame%4096)*2,530*player_config->width,1000,530*player_config->depth,
   23480+(player_config->width-8)*2600,&player_config->camera);
  if(selected==0) {
   if(players[!active_player].mode_counters[0]==3)
    draw_flashing_direction_highlights(!active_player*440-220,132,4096,6,&ordering_tables[buffer],frame,!active_player);
   else if(players[!active_player].mode_counters[0]==6)
    draw_flashing_direction_highlights(!active_player*440-220,132,4096,5,&ordering_tables[buffer],frame,!active_player);
   else
    draw_flashing_direction_highlights(!active_player*440-220,132,4096,0,&ordering_tables[buffer],frame,!active_player);
   if (SMALL_DIFFICULTY_LABELS) draw_centered_small_text(!active_player*440-298,180,MENU_CAPTION(106, 0),&ordering_tables[buffer],!active_player);
   else if (DD_HAS_MIDPOINT_TEXT) draw_scaled_text(!active_player*440-298,180,MENU_CAPTION(106, 0),2048,0,&ordering_tables[buffer],!active_player);
   else draw_centered_small_text(!active_player*440-304,132,MENU_CAPTION_EXT(106, "EASY      HARD"),&ordering_tables[buffer],!active_player);
  }
  if(selected==0 || selected==1) {
   if((inactive[!active_player]==0 && players[!active_player].cpu!=0) ||
      (inactive[!active_player]!=0 && players[!active_player].cpu==0)) {
    for(i=0;i<2;i++)
     draw_scaled_text(i*220-110,20,resource_zero,0x2000,0,&ordering_tables[buffer],i);
   } else {
    for(i=0;i<2;i++) {
     if(i==previous_active_player) {
      sprintf(text,resource_integer_format,players[i].wins);
      draw_scaled_text(i*220-110-(players[i].wins>=10?26:0),20,text,0x3000+rsin((frame%64)*64),0,&ordering_tables[buffer],i);
     } else {
      sprintf(text,resource_integer_format,players[i].wins);
      draw_scaled_text(i*220-110-(players[i].wins>=10?26:0),20,text,0x2000,0,&ordering_tables[buffer],i);
     }
    }
   }
   draw_scaled_text(-16,20,resource_vs,0x1555,0,&ordering_tables[buffer],5);
   if (SMALL_DIFFICULTY_LABELS) draw_centered_small_text(active_player*440-298,180,MENU_CAPTION(106, 0),&ordering_tables[buffer],active_player);
   else if (DD_HAS_MIDPOINT_TEXT) draw_scaled_text(active_player*440-298,180,MENU_CAPTION(106, 0),2048,0,&ordering_tables[buffer],active_player);
   else draw_centered_small_text(active_player*440-304,132,MENU_CAPTION_EXT(106, "EASY      HARD"),&ordering_tables[buffer],active_player);
   sprintf(text,resource_integer_format,players[0].mode_counters[0]);
   draw_scaled_text(-170,-164,text,0x1000,0,&ordering_tables[buffer],0);
   sprintf(text,resource_integer_format,players[1].mode_counters[0]);
   draw_scaled_text(170,-164,text,0x1000,0,&ordering_tables[buffer],1);
  }
  draw_resource_options(selected,&ordering_tables[buffer]);
  if(selected!=3) {
   sort_visible_player_models(&ordering_tables[buffer]);
   render_filtered_active_dice(&ordering_tables[buffer]);
   prepare_and_sort_board_squares(&ordering_tables[buffer]);
  } else {
   prepare_and_sort_board_squares(&ordering_tables[buffer]);
  }
  project_and_draw_visible_board_walls(&ordering_tables[buffer]);
  if(selected==0 || selected==1) {
   project_player_origins_to_screen();
   draw_setup_player_labels_and_indicators(&ordering_tables[buffer],frame);
  }
  if(selected!=3) {
   draw_hud_slot_dice(&ordering_tables[buffer]);
   draw_hud_clock(&ordering_tables[buffer],ot_limit);
   draw_hud_slot_panels(&ordering_tables[buffer]);
  }
  if (!DD_HAS_MIDPOINT_TEXT) sprintf(text,MENU_CAPTION(103, resource_player_select_label));
  if ((frame/30)&1) {
   if (!DD_HAS_MIDPOINT_TEXT)
       draw_scaled_text(active_player*440-270,60,text,3276,0,&ordering_tables[buffer],active_player);
   else if ((unsigned)strlen(MENU_CAPTION(103, text)) < 8)
       draw_scaled_text(active_player*440-270,60,MENU_CAPTION(103, text),3276,0,&ordering_tables[buffer],active_player);
   else if ((unsigned)strlen(MENU_CAPTION(103, text)) < 10)
       draw_stretched_text(active_player*440-270,60,MENU_CAPTION(103, text),2184,3276,0,&ordering_tables[buffer],active_player);
   else
       draw_stretched_text(active_player*440-270,60,MENU_CAPTION(103, text),1638,3276,0,&ordering_tables[buffer],active_player);
  }
  if(selected==0 || selected==1) {
   if((frame/60)&1) {
    if(players[active_player].mode_counters[0]==3)
     draw_flashing_direction_highlights(active_player*440-220,132,4096,6,&ordering_tables[buffer],frame,active_player);
    else if(players[active_player].mode_counters[0]==6)
     draw_flashing_direction_highlights(active_player*440-220,132,4096,5,&ordering_tables[buffer],frame,active_player);
    else
     draw_flashing_direction_highlights(active_player*440-220,132,4096,0,&ordering_tables[buffer],frame,active_player);
   } else {
    draw_flashing_direction_highlights(active_player*440-220,132,4096,1,&ordering_tables[buffer],frame,active_player);
   }
  } else {
   draw_flashing_direction_highlights(active_player*440-220,132,4096,1,&ordering_tables[buffer],frame,active_player);
  }
#if DD_HAS_PRESS_PROMPT
  draw_scaled_text(-45,208,MENU_CAPTION(37, resource_press_button),2457,0,&ordering_tables[buffer],5);
#endif
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(frame%60==0)
   play_demo_sound_effect(4);
 }
 return !player_input_has_all_buttons(0,0x900);
}

/* Draw the four versus menu entries and selection indicator, dimming VS MAN when both controllers are not available. */
void draw_resource_options(short selected,GsOT *buffer)
{
#if !DD_HAS_MULTI_LANGUAGE
 char labels[4][16]={"VS MAN","VS COM","SETTING","EXIT"};
#endif
 int both;
 short i;
 both=is_player_pad_connected(0)&is_player_pad_connected(1);
 draw_oriented_indicator(-95,90+26*selected+(selected>=2?6:0),buffer,0xaaa,1,active_player);
 if (DD_HAS_MIDPOINT_TEXT && (unsigned)strlen(MENU_CAPTION(72+selected, labels[selected])) >= 10) {
  draw_stretched_text(-75,87+26*selected+(selected>=2?6:0),MENU_CAPTION(72+selected, labels[selected]),3276,0xe66,0,buffer,5);
  draw_stretched_text(-72,90+26*selected+(selected>=2?6:0),MENU_CAPTION(72+selected, labels[selected]),3276,0xe66,0,buffer,7);
 } else {
  draw_scaled_text(-75,87+26*selected+(selected>=2?6:0),MENU_CAPTION(72+selected, labels[selected]),0xe66,0,buffer,5);
  draw_scaled_text(-72,90+26*selected+(selected>=2?6:0),MENU_CAPTION(72+selected, labels[selected]),0xe66,0,buffer,7);
 }
 for(i=0;i<4;i++) {
  if(i!=selected) {
   if(i==0 && both==0) {
    draw_scaled_text(-75,90,MENU_CAPTION(72+i, labels[i]),0xb33,0,buffer,7);
    draw_scaled_text(-74,91,MENU_CAPTION(72+i, labels[i]),0xb33,0,buffer,7);
   } else {
    draw_scaled_text(-75,90+26*i+(i>=2?6:0),MENU_CAPTION(72+i, labels[i]),0xb33,0,buffer,6);
    draw_scaled_text(-74,91+26*i+(i>=2?6:0),MENU_CAPTION(72+i, labels[i]),0xb33,0,buffer,7);
   }
  }
 }
 draw_fading_cursor_box(-120,70,240,124,buffer);
}

int play_round_intro_camera_sweep(int page,struct RESOURCE_CAMERA *c)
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
  if(!poll_game_continue()) break;
  if(ginfo.stage>=3) break;
  if(any_player_pad_just_pressed(DD_PAD_START_CONFIRM)) break;
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  switch(page) {
  case 0:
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
  case 2:
   pitch+=3;
   if(pitch>c->pitch) pitch=c->pitch;
   yaw-=11;
   if(yaw<c->yaw) yaw=c->yaw;
   set_resource_camera(pitch,yaw,c->x,c->y,c->z,c->distance,&player_config->camera);
   break;
  case 1:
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
  render_all_active_dice(&ordering_tables[buffer]);
  project_and_sort_all_board_cells(&ordering_tables[buffer]);
  project_and_draw_visible_board_walls(&ordering_tables[buffer]);
  VSync(0);ResetGraph(1);angle+=4096;GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 return !player_input_has_all_buttons(0,0x900);
}

char resource_zero[] = "0";
char resource_integer_format[] = "%d";
char resource_vs[] = "VS";
