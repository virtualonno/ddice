/* Dice and control reference pages for the in-game manual. */
#include "dd/state.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
#include "dd/demo.h"
#include "dd/resource.h"
#include "dd/dice.h"
#include <stdlib.h>
#include <sys/types.h>
#include <libetc.h>
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/manual_text.h"
#include "dd/font.h"
void render_five_rotated_dice(GsOT *);
void draw_manual_line(int, int, int, GsOT *);
static int show_dice_manual(void);
static int show_key_manual(void);

int show_manual(int page)
{
 int ret=0;
 initialize_hud_and_menu_effects();
 switch(page) {
 case 0: ret=show_dice_manual(); break;
 case 1: ret=show_key_manual(); break;
 }
 if(ret==-2) return 2;
 return 1;
}

static int show_dice_manual(void)
{
 int ret;
 int i;
 int buffer;
 load_help_message(DD_DICE_HELP_0,0);
 load_help_message(DD_DICE_HELP_1,32);
 load_help_message(DD_DICE_HELP_2,64);
 load_help_message(DD_DICE_HELP_3,96);
 load_help_message(DD_DICE_HELP_4,128);
 demo_select_mode_and_init_scene(0);
 select_resource_view(0,3,&mode_configs[0].camera);
 ret=0;
 if(player_config->camera.yaw<0) player_config->camera.yaw=player_config->camera.yaw%4096+4096;
 else player_config->camera.yaw%=4096;
 resource_view.vrx=player_config->camera.x;
 resource_view.vry=player_config->camera.y;
 resource_view.vrz=player_config->camera.z;
 resource_view.vpx=resource_view.vrx+player_config->camera.distance*rcos(player_config->camera.pitch)/4096*rsin(player_config->camera.yaw)/4096;
 resource_view.vpy=resource_view.vry+player_config->camera.distance*rsin(player_config->camera.pitch)/4096;
 resource_view.vpz=resource_view.vrz+player_config->camera.distance*rcos(player_config->camera.pitch)/4096*rcos(player_config->camera.yaw)/4096;
 GsSetRefView2(&resource_view);
 update_resource_lights();
 demo_init_game_round(0);
 for(i=0;i<5;i++) {
  dice_pool[i].model_index=i+5;
  link_pool_die_model(i);
  dice_pool[i].coordinate.coord.t[0]=-1250;
  dice_pool[i].coordinate.coord.t[1]=4000;
  dice_pool[i].coordinate.coord.t[2]=6200-i*1400;
  dice_pool[i].rotation.vx=rand()%4096;
  dice_pool[i].rotation.vy=rand()%4096;
  dice_pool[i].rotation.vz=rand()%4096;
 }
 while(1) {
  if(!poll_game_continue()) { ret=-2; break; }
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);ret=1;VSync(0);break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
   play_demo_sound_effect(33);VSync(0);break;
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  for(i=0;i<5;i++) {
   dice_pool[i].rotation.vx+=42;
   dice_pool[i].rotation.vy+=25;
  }
  render_five_rotated_dice(&ordering_tables[buffer]);
  draw_scaled_effect_square(0,0,0x2000,DD_MANUAL_BG_SHADE,&ordering_tables[buffer]);
  draw_scaled_text(-260,-180,"MANUAL",0x1000,0,&ordering_tables[buffer],0);
  draw_scaled_text(-47,-180,MENU_CAPTION(20, "DICE"),0x1333,0,&ordering_tables[buffer],3);
#if DD_HAS_KANJI_KROM
  draw_scaled_text(-179,-134,"NORMAL",0xccc,0,&ordering_tables[buffer],5);
  draw_scaled_text(-179,-66,"WOOD",0xccc,0,&ordering_tables[buffer],5);
  draw_scaled_text(-179,2,"ICE",0xccc,0,&ordering_tables[buffer],5);
  draw_scaled_text(-179,70,"STONE",0xccc,0,&ordering_tables[buffer],5);
  draw_scaled_text(-179,138,"IRON",0xccc,0,&ordering_tables[buffer],5);
  draw_centered_small_text(-79,-66,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),&ordering_tables[buffer],4);
  draw_centered_small_text(-79,138,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),&ordering_tables[buffer],4);
#endif
  draw_manual_line(-192,-118,0,&ordering_tables[buffer]);
  draw_manual_line(-192,-50,32,&ordering_tables[buffer]);
  draw_manual_line(-192,18,64,&ordering_tables[buffer]);
  draw_manual_line(-192,86,96,&ordering_tables[buffer]);
  draw_manual_line(-192,154,128,&ordering_tables[buffer]);
  draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? 20 : 110, DD_HAS_MULTI_LANGUAGE ? 215 : -180,
               MENU_CAPTION(36, ";^< EXIT"),0x1000,0,&ordering_tables[buffer],5);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 stop_all_spu_voices();
 return ret;
}

static int show_key_manual(void)
{
 int ret=0;
 int i;
 int buffer;
 load_help_message(DD_KEY_HELP_0,0);
 load_help_message(DD_KEY_HELP_1,32);
 load_help_message(DD_KEY_HELP_2,64);
 load_help_message(DD_KEY_HELP_3,96);
 load_help_message(DD_KEY_HELP_4,128);
 load_help_message(DD_KEY_HELP_5,160);
 load_help_message(DD_KEY_HELP_6,192);
 load_help_message(DD_KEY_HELP_7,224);
 while(1) {
  if(!poll_game_continue()) { ret=-2; break; }
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);ret=1;VSync(0);break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
   play_demo_sound_effect(33);VSync(0);break;
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  draw_scaled_effect_square(0,0,0x2000,DD_MANUAL_BG_SHADE,&ordering_tables[buffer]);
  draw_scaled_text(-260,-180,"MANUAL",0x1000,0,&ordering_tables[buffer],0);
  draw_scaled_text(-31,-180,MENU_CAPTION(21, "KEY"),0x1333,0,&ordering_tables[buffer],3);
  for(i=0;i<8;i++)
   draw_manual_line(DD_HAS_MULTI_LANGUAGE ? -272 : -256,-140+i*38+(i>=4?16:0),i*32,&ordering_tables[buffer]);
  if (DD_HAS_MULTI_LANGUAGE && !SMALL_KEY_LABELS) {
   draw_scaled_text(31,-10,GALLERY_CAPTION(0, "      1P ONLY"),2048,0,&ordering_tables[buffer],4);
   draw_scaled_text(31,44,GALLERY_CAPTION(1, "TRIAL AND PUZZLE"),2048,0,&ordering_tables[buffer],4);
   draw_scaled_text(31,82,GALLERY_CAPTION(2, "WARS MODE ONLY"),2048,0,&ordering_tables[buffer],4);
   draw_scaled_text(31,120,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),2048,0,&ordering_tables[buffer],4);
   draw_scaled_text(31,DD_MANUAL_KEY_Y5,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),2048,0,&ordering_tables[buffer],4);
  } else {
   draw_centered_small_text(SMALL_KEY_LABELS ? 31 : DD_MANUAL_KEY_X1,-10,GALLERY_CAPTION(0, "      1P ONLY"),&ordering_tables[buffer],4);
   draw_centered_small_text(SMALL_KEY_LABELS ? 31 : DD_MANUAL_KEY_X2,44,GALLERY_CAPTION(1, "TRIAL AND PUZZLE"),&ordering_tables[buffer],4);
   draw_centered_small_text(SMALL_KEY_LABELS ? 31 : DD_MANUAL_KEY_X3,82,GALLERY_CAPTION(2, "WARS MODE ONLY"),&ordering_tables[buffer],4);
   draw_centered_small_text(SMALL_KEY_LABELS ? 31 : DD_MANUAL_KEY_X2,120,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),&ordering_tables[buffer],4);
   draw_centered_small_text(SMALL_KEY_LABELS ? 31 : DD_MANUAL_KEY_X2,DD_MANUAL_KEY_Y5,GALLERY_CAPTION(3, "PUZZLE MODE ONLY"),&ordering_tables[buffer],4);
  }
  draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? 20 : 110, DD_HAS_MULTI_LANGUAGE ? 215 : -180,
               MENU_CAPTION(36, ";^< EXIT"),0x1000,0,&ordering_tables[buffer],5);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
 stop_all_spu_voices();
 return ret;
}
