#include "dd/menu_choices.h"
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
int demo_player_join_init_flag = 1;
/* Older player-entry menu and preview refresh. */

static void refresh_join_matrices(void)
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

/* Run the player-entry screen, toggling CPU/human seats and launching settings or match start. */
int show_resource_join(struct RESOURCE_CAMERA *camera,char *ready)
{
 char text[16];
 char letters[5][5]={"E","N","T","R","Y"};
 int heights[5];
 int selected=JOIN_ROW_FIGHT;
 int i,j,buffer;
 u_long frame;
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 frame=0;
 for(i=0;i<player_config->player_count;i++) players[i].object.attribute=64;
 switch(game_menu_active) {
 case JOIN_KEEP_SEATS: return 1;
 case JOIN_NEW_MATCH:
  for(i=0;i<player_config->player_count;i++) {
   if(i==active_player) {
    ready[i]=1;
    players[active_player].cpu=0;
   } else {
    ready[i]=0;
    players[i].cpu=1;
   }
  }
  break;
 case JOIN_AFTER_RESULTS:
  for(i=0;i<player_config->player_count;i++) {
   if(players[i].cpu==0) ready[i]=1;
   else ready[i]=0;
  }
  break;
 }
 for(i=0;i<player_config->player_count;i++) {
  players[i].coordinate.coord.t[1]=-8000;
  set_actor_animation_scale(i+player_config->offset,12,4096);
 }
 set_resource_camera(-375,1752,530*player_config->width,349,530*player_config->depth,
  24640+(player_config->width-11)*2600,&player_config->camera);
 refresh_join_matrices();
 for(;;) {
  if(!poll_demo_pads()) break;
  if(demo_player_pad_just_pressed(active_player,0x40)) {play_demo_sound_effect(34);return 0;}
  else if(demo_player_pad_just_pressed(active_player,0x1000)) {
   play_demo_sound_effect(31);
   if(--selected<JOIN_ROW_FIGHT) selected=JOIN_ROW_EXIT;
  } else if(demo_player_pad_just_pressed(active_player,0x4000)) {
   play_demo_sound_effect(31);
   if(++selected>JOIN_ROW_EXIT) selected=JOIN_ROW_FIGHT;
  } else if(demo_player_pad_just_pressed(active_player,0x20)) {
   switch(selected) {
   case JOIN_ROW_FIGHT:
    play_demo_sound_effect(33);
    for(j=0;j<player_config->player_count;j++) players[j].rotation.vy=0;
    return 1;
   case JOIN_ROW_SETTINGS:
    play_demo_sound_effect(33);
    for(j=0;j<player_config->player_count;j++) heights[j]=players[j].coordinate.coord.t[1];
    frame=show_resource_join_settings(camera,frame);
    for(j=0;j<player_config->player_count;j++) players[j].coordinate.coord.t[1]=heights[j];
    if(frame==-1) return 0;
    set_resource_camera(-375,1752,530*player_config->width,349,530*player_config->depth,
     24640+(player_config->width-11)*2600,&player_config->camera);
    refresh_join_matrices();
    selected=JOIN_ROW_FIGHT;
    break;
   case JOIN_ROW_EXIT: play_demo_sound_effect(34);return 0;
   }
  }
  buffer=!buffer;
  GsSetWorkBase(demo_packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  set_resource_camera(-375,1752+rsin((frame*8)&4095)/8,530*player_config->width,349,530*player_config->depth,
   24640+(player_config->width-11)*2600,&player_config->camera);
  update_resource_join(ready);
  for(j=0;j<player_config->player_count;j++)
   demo_apply_rotation_to_coordinate(&players[j].rotation,&players[j].coordinate,DIE_STATE_STANDING);
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsDrawOt(&ordering_tables[!buffer]);
  if(!poll_demo_pads()) break;
  if(demo_player_pad_just_pressed(active_player,0x40)) {play_demo_sound_effect(34);return 0;}
  else if(demo_player_pad_just_pressed(active_player,0x1000)) {
   play_demo_sound_effect(31);
   if(--selected<JOIN_ROW_FIGHT) selected=JOIN_ROW_EXIT;
  } else if(demo_player_pad_just_pressed(active_player,0x4000)) {
   play_demo_sound_effect(31);
   if(++selected>JOIN_ROW_EXIT) selected=JOIN_ROW_FIGHT;
  } else if(demo_player_pad_just_pressed(active_player,0x20)) {
   switch(selected) {
   case JOIN_ROW_FIGHT: demo_clear_player_pad_bits(active_player,0x20);break;
   case JOIN_ROW_SETTINGS: demo_clear_player_pad_bits(active_player,0x20);break;
   case JOIN_ROW_EXIT: play_demo_sound_effect(34);return 0;
   }
  }
  set_resource_camera(-375,1752+rsin((frame*8)&4095)/8,530*player_config->width,349,530*player_config->depth,
   24640+(player_config->width-11)*2600,&player_config->camera);
  frame++;
  update_resource_join(ready);
  sort_visible_player_models(&ordering_tables[buffer]);
  sort_demo_player_associated_dice(&ordering_tables[buffer]);
  project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
  demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
  if(selected!=JOIN_ROW_EXIT) demo_draw_hud_clock(&ordering_tables[buffer],ot_limit);
  draw_resource_join(selected,&ordering_tables[buffer]);
  for(i=0;i<5;i++) {
   int brightness=rsin(((frame-10*i)%128)*32);
   draw_scaled_rgb_text(-50+34*i,-130,letters[i],5120,brightness/128+96,brightness/128+96,brightness/128+96,&ordering_tables[buffer]);
  }
  for(i=0;i<player_config->player_count;i++) {
   if(players[i].coordinate.coord.t[1]!=0) {
    if((long)players[i].object.attribute<0) {
     sprintf(text,"%dP",i+1);
     draw_large_hud_text(-152+60*i,-186,text,&ordering_tables[buffer],i);
    } else {
     sprintf(text,resource_integer_format,i+1);
     draw_scaled_palette_text(players[i].coordinate.coord.t[1]/800+60*i-130,-170,text,
      -(players[i].coordinate.coord.t[1]*4096)/8000,0,&ordering_tables[buffer],i);
     draw_scaled_palette_text(60*i-players[i].coordinate.coord.t[1]/800-126,-170,"P",
      -(players[i].coordinate.coord.t[1]*4096)/8000,0,&ordering_tables[buffer],i);
    }
   }
  }
  draw_scaled_palette_text(-92,-130,";",5120+rsin(((frame+10)%64)*64)/4,0,&ordering_tables[buffer],5);
  project_player_origins_to_screen();
  draw_demo_player_labels_and_blink_com(&ordering_tables[buffer],30);
  sprintf(text,"%dP",active_player+1);
  if((frame/30)&1) draw_large_hud_text(-224,64,text,&ordering_tables[buffer],active_player);
  sprintf(text,resource_select_prompt);
  if((frame/30)&1) draw_scaled_palette_text(-248,190,text,3276,0,&ordering_tables[buffer],active_player);
  demo_draw_flashing_direction_highlights(-200,140,4096,1,&ordering_tables[buffer],frame++,active_player);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 player_config->camera=*camera;
 return !demo_player_input_has_all_buttons(0,0x900);
}

void update_resource_join(char *ready)
{
 int i;
 for(i=0;i<player_config->player_count;i++) {
  if(ready[i]) {
   if(players[i].coordinate.coord.t[1]<0) {
    players[i].coordinate.coord.t[1]+=100;
    if(players[i].coordinate.coord.t[1]==0) players[i].coordinate.coord.t[1]++;
    players[i].object.attribute=64;
    players[i].rotation.vy+=512;
   }
  } else {
   players[i].coordinate.coord.t[1]-=100;
   players[i].rotation.vy-=512;
  }
  if(players[i].coordinate.coord.t[1] < -8000) {
   players[i].object.attribute=0x80000040;
   players[i].coordinate.coord.t[1]=-8000;
   players[i].rotation.vy=0;
  } else if(players[i].coordinate.coord.t[1]>0) {
   players[i].coordinate.coord.t[1]=0;
   set_actor_animation_scale(i+player_config->offset,i+6,4096);
   players[i].rotation.vy=0;
  }
  if(i!=active_player) {
   if(!ready[i] && demo_player_pad_just_pressed(i,0x820)) {
    players[i].cpu=0;
    set_actor_animation_scale(i+player_config->offset,12,4096);
    ready[i]=1;
    players[i].object.attribute=64;
    play_demo_sound_at_player(48,ginfo.sound_volume,99,i);
   } else if(ready[i] && demo_player_pad_just_pressed(i,0x40)) {
    players[i].cpu=1;
    ready[i]=0;
    set_actor_animation_scale(i+player_config->offset,12,4096);
    players[i].object.attribute|=0x40000000;
    play_demo_sound_effect(34);
   }
  }
 }
}

/* The caller passes a promoted int; the drawing index is narrowed here. */
void draw_resource_join(selected,ot)
short selected;
GsOT *ot;
{
 char labels[3][18]={"FIGHT","SETTING","EXIT"};
 char text[10];
 short i;
 draw_oriented_indicator(-85,110+26*selected+(selected?6:0),ot,0xaaa,1,active_player);
 draw_scaled_palette_text(-65,110+26*selected+(selected?3:-3),labels[selected],0xe66,0,ot,5);
 draw_scaled_palette_text(-62,110+26*selected+(selected?6:0),labels[selected],0xe66,0,ot,7);
 if(selected==0) {
  draw_scaled_palette_text(-65,107,"     @",0xe66,0,ot,5);
  draw_scaled_palette_text(-62,110,"     @",0xe66,0,ot,7);
 }
 for(i=0;i<3;i++) {
  if(i!=selected) {
   draw_scaled_palette_text(-65,110+26*i+(i?6:0),labels[i],0xb33,0,ot,6);
   draw_scaled_palette_text(-64,110+26*i+(i==0?1:7),labels[i],0xb33,0,ot,7);
  }
 }
 if(selected!=2) {
  draw_scaled_palette_text(161,100,"MATCHES",0x800,0,ot,5);
  sprintf(text,resource_integer_format,mode_configs[2].kind);
  draw_scaled_palette_text(200,150,text,0x2000,0,ot,5);
 }
 demo_draw_fading_cursor_box(-110,90,220,100,ot);
}

int finish_resource_join(struct RESOURCE_CAMERA *camera,char *ready)
{
 int i,ret;
 if(game_menu_active==JOIN_KEEP_SEATS) {
  wait_resource_join();
  assign_demo_multiplayer_ai_ids();
  ret=1;
 } else {
  if(!(ready[0]&ready[1]&ready[2]&ready[3]&ready[4])) {
   for(i=0;i<player_config->player_count;i++) {
    if(ready[i]) players[i].cpu=0;
    else {
     players[i].cpu=1;
     players[i].object.attribute=0x40000040;
    }
   }
   show_player_join_landing_animation(ready);
  } else demo_project_board_cells();
  stop_demo_left_sound_voice();
  wait_resource_join();
  assign_demo_multiplayer_ai_ids();
  game_menu_active=JOIN_KEEP_SEATS;
  ret=!demo_player_input_has_all_buttons(0,0x900);
 }
 return ret;
}

void wait_resource_join(void)
{
 int done;
 int i;
 int buffer;
 play_demo_sound_effect(0);
 done=0;
 for(i=0;i<player_config->player_count;i++) {
  set_actor_animation_scale(i+player_config->offset,0,4096);
  players[i].object.attribute=64;
  players[i].coordinate.coord.t[1]=0;
  players[i].rotation.vy=0;
  demo_apply_rotation_to_coordinate(&players[i].rotation,&players[i].coordinate,DIE_STATE_STANDING);
 }
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 while(!done) {
  if(!poll_demo_pads()) break;
  for(i=0;i<player_config->player_count;i++)
   if(demo_player_pad_just_pressed(i,0xf820) && players[i].cpu==0) done=1;
  demo_clear_all_players_pad_bits(16);
  buffer=!buffer;
  GsSetWorkBase(demo_packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(!poll_demo_pads()) break;
  for(i=0;i<player_config->player_count;i++)
   if(demo_player_pad_just_pressed(i,0xf820) && players[i].cpu==0) done=1;
  demo_clear_all_players_pad_bits(16);
  sort_visible_player_models(&ordering_tables[buffer]);
  sort_demo_dice_by_cached_depth(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  demo_draw_cached_board_walls(&ordering_tables[buffer]);
  player_config->draw_overlay(&ordering_tables[buffer]);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 for(i=0;i<player_config->player_count;i++)
  reset_actor_vertex_mime_block(i+player_config->offset,0);
}
