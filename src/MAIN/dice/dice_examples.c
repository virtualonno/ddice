/* Interactive dice examples shown inside the in-game manual. */
#include "dd/menu_choices.h"
#include "dd/resource.h"
#include "dd/dice.h"
#include <sys/types.h>
#include <libetc.h>
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
#include "dd/demo.h"

/* Private views of the existing player and render-cell storage. */

static int run_dice_opposite_faces_tutorial(void);
static int run_dice_slide_tutorial(void);

int show_dice_examples(int page)
{
	int ret = 0;

	demo_select_mode_and_init_scene(0);
	set_effect_fade_direction(1);
	player_config->mode = 0;
	demo_init_game_round(0);
	switch (page) {
	case EXAMPLE_OPPOSITE_FACES:
		ret = run_dice_opposite_faces_tutorial();
		break;
	case EXAMPLE_SLIDE:
		ret = run_dice_slide_tutorial();
		break;
	}
	if (ret == -2) return 2;
	return ret;
}

static int run_dice_opposite_faces_tutorial(void)
{
 short input[251]={
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,
  0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,1,1,0,0,0,0,2,2,0,0,0,0,4,4,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,2,2,0,-1
 };
 short pieces[20][3]={
  {3,3,1230},{1,1,5640},{1,2,5410},{2,1,5130},{2,2,5360},
  {4,4,4560},{5,4,4620},{5,3,4210},{3,3,1230},{1,2,6450},
  {1,4,6320},{0,3,6240},{0,4,6530},{0,2,6450},{1,2,6450},
  {1,4,6320},{0,3,6240},{0,4,6530},{0,2,6450},{3,3,1230}
 };
#if DD_HAS_KANJI_KROM
 char images[11][DD_TUTORIAL_MSG_LEN]={
     /* ダイスのオモテとウラの目は　　　足すといつでも「７」になります */
     "\x83\x5f\x83\x43\x83\x58\x82\xcc\x83\x49\x83\x82\x83\x65\x82\xc6"
     "\x83\x45\x83\x89\x82\xcc\x96\xda\x82\xcd\x81\x40\x81\x40\x81\x40"
     "\x91\xab\x82\xb7\x82\xc6\x82\xa2\x82\xc2\x82\xc5\x82\xe0\x81\x75"
     "\x82\x56\x81\x76\x82\xc9\x82\xc8\x82\xe8\x82\xdc\x82\xb7",
     /* つまり１のウラは６、２のウラは５３のウラは４です */
     "\x82\xc2\x82\xdc\x82\xe8\x82\x50\x82\xcc\x83\x45\x83\x89\x82\xcd"
     "\x82\x55\x81\x41\x82\x51\x82\xcc\x83\x45\x83\x89\x82\xcd\x82\x54"
     "\x82\x52\x82\xcc\x83\x45\x83\x89\x82\xcd\x82\x53\x82\xc5\x82\xb7",
     /* このことから、見えていない面の　目を知ることができます */
     "\x82\xb1\x82\xcc\x82\xb1\x82\xc6\x82\xa9\x82\xe7\x81\x41\x8c\xa9"
     "\x82\xa6\x82\xc4\x82\xa2\x82\xc8\x82\xa2\x96\xca\x82\xcc\x81\x40"
     "\x96\xda\x82\xf0\x92\x6d\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5"
     "\x82\xab\x82\xdc\x82\xb7",
     /* この場合、２の反対側は５ですし、３の反対側は４です */
     "\x82\xb1\x82\xcc\x8f\xea\x8d\x87\x81\x41\x82\x51\x82\xcc\x94\xbd"
     "\x91\xce\x91\xa4\x82\xcd\x82\x54\x82\xc5\x82\xb7\x82\xb5\x81\x41"
     "\x82\x52\x82\xcc\x94\xbd\x91\xce\x91\xa4\x82\xcd\x82\x53\x82\xc5"
     "\x82\xb7",
     /* 例えばこんなときには、　　　　　左手前に倒せばいいと分かります */
     "\x97\xe1\x82\xa6\x82\xce\x82\xb1\x82\xf1\x82\xc8\x82\xc6\x82\xab"
     "\x82\xc9\x82\xcd\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8d\xb6\x8e\xe8\x91\x4f\x82\xc9\x93\x7c\x82\xb9\x82\xce\x82\xa2"
     "\x82\xa2\x82\xc6\x95\xaa\x82\xa9\x82\xe8\x82\xdc\x82\xb7",
     /* 試してみてください　　　　　　　（○ボタンで次の説明に進みます） */
     "\x8e\x8e\x82\xb5\x82\xc4\x82\xdd\x82\xc4\x82\xad\x82\xbe\x82\xb3"
     "\x82\xa2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8e\x9f\x82\xcc"
     "\x90\xe0\x96\xbe\x82\xc9\x90\x69\x82\xdd\x82\xdc\x82\xb7\x81\x6a",
     /* また、同じ方向にダイスを　　　　２マス転がすと */
     "\x82\xdc\x82\xbd\x81\x41\x93\xaf\x82\xb6\x95\xfb\x8c\xfc\x82\xc9"
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\x51\x83\x7d\x83\x58\x93\x5d\x82\xaa\x82\xb7\x82\xc6",
     /* このようにウラの目を出すことが　できます */
     "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x83\x45\x83\x89\x82\xcc"
     "\x96\xda\x82\xf0\x8f\x6f\x82\xb7\x82\xb1\x82\xc6\x82\xaa\x81\x40"
     "\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 例えば１に乗っていて　　　　　　２つ先で６を出したい場合 */
     "\x97\xe1\x82\xa6\x82\xce\x82\x50\x82\xc9\x8f\xe6\x82\xc1\x82\xc4"
     "\x82\xa2\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\x51\x82\xc2\x90\xe6\x82\xc5\x82\x55\x82\xf0\x8f\x6f\x82\xb5"
     "\x82\xbd\x82\xa2\x8f\xea\x8d\x87",
     /* ２回転がすと、ちょうど６になり　目をつなげることができます */
     "\x82\x51\x89\xf1\x93\x5d\x82\xaa\x82\xb7\x82\xc6\x81\x41\x82\xbf"
     "\x82\xe5\x82\xa4\x82\xc7\x82\x55\x82\xc9\x82\xc8\x82\xe8\x81\x40"
     "\x96\xda\x82\xf0\x82\xc2\x82\xc8\x82\xb0\x82\xe9\x82\xb1\x82\xc6"
     "\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 試してみてください　　　　　　　（○ボタンで終わります） */
     "\x8e\x8e\x82\xb5\x82\xc4\x82\xdd\x82\xc4\x82\xad\x82\xbe\x82\xb3"
     "\x82\xa2\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8f\x49\x82\xed"
     "\x82\xe8\x82\xdc\x82\xb7\x81\x6a",
 };
#else
 char images[11][DD_TUTORIAL_MSG_LEN]={
     "096","097","098","099","100","101","102","103","104","105","106"
 };
#endif
 struct RESOURCE_CAMERA old;
 int piece=0,index=0,frame=0,paused=0,result=0;
 int buffer,i,r,g,b;
 player_config->theme=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 initialize_manual_demo_scene(0,3,3);
 old=player_config->camera;
 while(1) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame>2) {
   play_demo_sound_effect(34);result=frame;VSync(0);break;
  }
  if(frame==DD_CUE(1200)) break;
  if(!paused) index=advance_demo_input_script(active_player,input,index,DD_CUE(24));
  clear_player_pad_bits(0,DD_PAD_CONFIRM);
  clear_player_pad_bits(1,DD_PAD_CONFIRM);
  if(frame<DD_CUE(240)) update_all_player_actions();
  if(frame==0) {
   place_die_with_orientation(piece,pieces[piece][0],pieces[piece][1],pieces[piece][2]);piece++;
  }
  if(frame>DD_CUE(240) && frame<DD_CUE(1200)) {
   dice_pool[0].depth[0]=-1;
   dice_pool[0].rotation.vx+=2*(1024/VIDEO_HZ);
   dice_pool[0].rotation.vy+=1024/VIDEO_HZ;
   demo_apply_rotation_to_coordinate(&dice_pool[0].rotation,&dice_pool[0].coordinate,dice_pool[0].state);
   {
    /* Triangular camera motion about frame 720. */
    int t=frame-DD_CUE(720);
    player_config->camera.distance=old.distance-(t>=0?DD_CUE(1200)-frame:DD_CUE(480)-(-t))*16;
   }
   update_resource_view(player_config->width,player_config->depth,&player_config->camera);
   GsSetRefView2L(&resource_view);
   GsGetLws(dice_pool[0].object.coord2,&dice_pool[0].world,&dice_pool[0].screen);
  }
  if(frame==DD_CUE(1199)) {
   dice_pool[0].rotation.vx=0;
   dice_pool[0].rotation.vy=0;
   dice_pool[0].depth[0]=-1;
   demo_apply_rotation_to_coordinate(&dice_pool[0].rotation,&dice_pool[0].coordinate,dice_pool[0].state);
   player_config->camera.distance=old.distance;
   update_resource_view(player_config->width,player_config->depth,&player_config->camera);
   GsSetRefView2L(&resource_view);
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  render_all_active_dice(&ordering_tables[buffer]);
  if(frame<DD_CUE(240)) {
   sort_all_board_cells(&ordering_tables[buffer]);
   draw_cached_board_walls(&ordering_tables[buffer]);
  }
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) {
   load_help_message(images[frame/DD_CUE(600)],0);
   if(paused) frame++;
  }
  draw_manual_message_panel(MENU_CAPTION(34, "    SEVEN"),&ordering_tables[buffer],HELP_PANEL_TOP);
  if(paused) {
   draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  } else {
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  }
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  if(!paused) frame++;
 }
 stop_all_spu_voices();
 index=50;
 player_config->camera.distance=old.distance;
 update_resource_view(player_config->width,player_config->depth,&player_config->camera);
 GsSetRefView2L(&resource_view);
 demo_init_game_round(0);
 piece=1;
 player_config->theme=0;
 paused=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 frame=0;
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 place_die_at_cell(0,3,3,1230);
 reset_player_at_board_cell(active_player,3,3);
 {
  int pad=active_player;
  players[!pad].active=0;
  players[!pad].object.attribute|=0x80000000;
 }
 while(!result) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);result=frame+DD_CUE(1200);VSync(0);break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && paused) {play_demo_sound_effect(33);VSync(0);break;}
  if(frame==DD_CUE(1800)) paused=1;
  else if(frame==DD_CUE(60)) set_player_animation(active_player,16,120);
  else if(frame==DD_CUE(700)) set_player_animation(active_player,7,60);
  else if(frame==DD_CUE(970)) set_player_animation(active_player,7,60);
  else if(frame==DD_CUE(1400)) set_player_animation(active_player,6,120);
  if(!paused) index=advance_demo_input_script(active_player,input,index,DD_CUE(24));
  if(frame==0) players[active_player].history[0]=24576;
  clear_player_pad_bits(0,DD_PAD_CONFIRM);
  clear_player_pad_bits(1,DD_PAD_CONFIRM);
  update_all_player_actions();
  if(frame==DD_CUE(1200) || frame==DD_CUE(1210) || frame==DD_CUE(1220) || frame==DD_CUE(1230) ||
     frame==DD_CUE(1760) || frame==DD_CUE(1770) || frame==DD_CUE(1780) || frame==DD_CUE(1790)) {
   place_die_with_orientation(piece,pieces[piece][0],pieces[piece][1],pieces[piece][2]);piece++;
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  if(frame>DD_CUE(60)) sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) {
   load_help_message(images[(frame+DD_CUE(1200))/DD_CUE(600)],0);
   if(paused) frame++;
  }
  draw_manual_message_panel(MENU_CAPTION(34, "    SEVEN"),&ordering_tables[buffer],HELP_PANEL_TOP);
  if(paused) {
   draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  } else {
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  }
  if(frame>DD_CUE(600) && frame<DD_CUE(900)) {
   draw_menu_direction_indicator(-90,40,4096,DIR_DOWN,&ordering_tables[buffer],frame/30%2,4);
   draw_menu_direction_indicator(0,-40,4096,DIR_UP,&ordering_tables[buffer],frame/30%2,4);
  }
  if(frame>DD_CUE(900) && frame<DD_CUE(1200)) {
   draw_menu_direction_indicator(-100,-40,4096,DIR_RIGHT,&ordering_tables[buffer],frame/30%2,4);
   draw_menu_direction_indicator(-10,40,4096,DIR_LEFT,&ordering_tables[buffer],frame/30%2,4);
  }
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  if(!paused) frame++;
 }
 stop_all_spu_voices();
 index=150;
 demo_init_game_round(0);
 piece=9;
 player_config->theme=0;
 paused=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 frame=0;
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 place_die_at_cell(0,3,3,1230);
 reset_player_at_board_cell(active_player,3,3);
 {
  int pad=active_player;
  players[!pad].active=0;
  players[!pad].object.attribute|=0x80000000;
 }
 r=board_squares[0][0].small.r0;
 g=board_squares[0][0].small.g0;
 b=board_squares[0][0].small.b0;
 while(!result) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);result=frame+DD_CUE(3600);VSync(0);break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && paused) {play_demo_sound_effect(33);VSync(0);break;}
  if(frame==DD_CUE(2400)) paused=1;
  else if(frame==DD_CUE(630) || frame==DD_CUE(690)) set_player_animation(active_player,11,40);
  if(!paused) index=advance_demo_input_script(active_player,input,index,DD_CUE(24));
  clear_player_pad_bits(0,DD_PAD_CONFIRM);
  clear_player_pad_bits(1,DD_PAD_CONFIRM);
  update_all_player_actions();
  if(frame==DD_CUE(1200) || frame==DD_CUE(1210) || frame==DD_CUE(1220) || frame==DD_CUE(1230) || frame==DD_CUE(1240) ||
     frame==DD_CUE(2340) || frame==DD_CUE(2350) || frame==DD_CUE(2360) || frame==DD_CUE(2370) || frame==DD_CUE(2380) || frame==DD_CUE(2390)) {
   place_die_with_orientation(piece,pieces[piece][0],pieces[piece][1],pieces[piece][2]);piece++;
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) {
   load_help_message(images[(frame+DD_CUE(3600))/DD_CUE(600)],0);
   if(paused) frame++;
  }
  draw_manual_message_panel(MENU_CAPTION(34, "    SEVEN"),&ordering_tables[buffer],HELP_PANEL_TOP);
  if(paused) draw_scaled_text(48,160,MENU_CAPTION(36, ";^< EXIT"),4096,0,&ordering_tables[buffer],5);
  else draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),4096,0,&ordering_tables[buffer],5);
  if(frame==DD_CUE(1400)) {
   setRGB0(&board_squares[3][1].small,255,160,255);
  }
  if(frame==DD_CUE(1900)) {
   setRGB0(&board_squares[3][1].small,r,g,b);
  }
  if(frame>DD_CUE(1400) && frame<DD_CUE(1800))
   draw_menu_direction_indicator(-150,-60,4096,DIR_RIGHT,&ordering_tables[buffer],frame/30%2,4);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  if(!paused) frame++;
 }
 stop_all_spu_voices();
 setRGB0(&board_squares[3][1].small,r,g,b);
 if(result==-2) return -2;
 if(!(result && result<DD_CUE(6000))) return 0;
 return 1;
}

static int run_dice_slide_tutorial(void)
{
 short input[351]={
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,4,4,4,2,2,2,2,2,
  2,4,4,4,4,2,0,0,0,0,2,2,1,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,1,
  0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,2,2,2,1,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,3,2,2,1,1,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,2,3,3,3,4,4,1,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,1,4,4,4,3,0,0,0,0,
  0,0,0,0,0,0,0,0,1,0,-1,
 };
 short pieces[41][3]={
  {3,1,1230},{3,2,2630},{2,2,4620},{5,3,4560},{6,3,4560},{6,2,4620},{3,3,3510},{6,3,3260},{6,4,3650},{5,4,4560},
  {2,1,4560},{3,1,4560},{4,1,4620},{4,2,6450},{0,0,6450},{0,1,6320},{0,2,6240},{0,3,6530},{0,4,6450},{5,3,5130},
  {6,3,5360},{5,4,5130},{6,4,5640},{1,3,5410},{3,3,5130},{3,0,5130},{3,1,5360},{4,0,5640},{4,1,5410},{4,3,4560},
  {3,1,6450},{3,2,6320},{2,3,6240},{2,1,6530},{2,2,6450},{1,0,1540},{2,1,1420},{3,0,1230},{3,1,1350},{4,0,1540},
  {2,2,1420}
 };
#if DD_HAS_KANJI_KROM
 char images[15][DD_DICE_SLIDE_MSG_LEN]={
     /* ２の目に注目してください */
     "\x82\x51\x82\xcc\x96\xda\x82\xc9\x92\x8d\x96\xda\x82\xb5\x82\xc4"
     "\x82\xad\x82\xbe\x82\xb3\x82\xa2",
     /* このように転がすと、　　　　　　横の面はずっと２のままです */
     "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x93\x5d\x82\xaa\x82\xb7"
     "\x82\xc6\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x89\xa1\x82\xcc\x96\xca\x82\xcd\x82\xb8\x82\xc1\x82\xc6\x82\x51"
     "\x82\xcc\x82\xdc\x82\xdc\x82\xc5\x82\xb7",
     /* これをうまく使うと、目を変えずに位置だけずらすことができます */
     "\x82\xb1\x82\xea\x82\xf0\x82\xa4\x82\xdc\x82\xad\x8e\x67\x82\xa4"
     "\x82\xc6\x81\x41\x96\xda\x82\xf0\x95\xcf\x82\xa6\x82\xb8\x82\xc9"
     "\x88\xca\x92\x75\x82\xbe\x82\xaf\x82\xb8\x82\xe7\x82\xb7\x82\xb1"
     "\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* このような場面で　　　　　　　　２の隣に２をつけたい時は・・・ */
     "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc8\x8f\xea\x96\xca\x82\xc5"
     "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\x51\x82\xcc\x97\xd7\x82\xc9\x82\x51\x82\xf0\x82\xc2\x82\xaf"
     "\x82\xbd\x82\xa2\x8e\x9e\x82\xcd\x81\x45\x81\x45\x81\x45",
     /* まず一度倒して２を横にします */
     "\x82\xdc\x82\xb8\x88\xea\x93\x78\x93\x7c\x82\xb5\x82\xc4\x82\x51"
     "\x82\xf0\x89\xa1\x82\xc9\x82\xb5\x82\xdc\x82\xb7",
     /* そして１マス転がして　　　　　　もとの２の目に戻します */
     "\x82\xbb\x82\xb5\x82\xc4\x82\x50\x83\x7d\x83\x58\x93\x5d\x82\xaa"
     "\x82\xb5\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\xe0\x82\xc6\x82\xcc\x82\x51\x82\xcc\x96\xda\x82\xc9\x96\xdf"
     "\x82\xb5\x82\xdc\x82\xb7",
     /* 今度は４でやってみます。　　　　このマスに４を持っていきたいとき */
     "\x8d\xa1\x93\x78\x82\xcd\x82\x53\x82\xc5\x82\xe2\x82\xc1\x82\xc4"
     "\x82\xdd\x82\xdc\x82\xb7\x81\x42\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\xb1\x82\xcc\x83\x7d\x83\x58\x82\xc9\x82\x53\x82\xf0\x8e\x9d"
     "\x82\xc1\x82\xc4\x82\xa2\x82\xab\x82\xbd\x82\xa2\x82\xc6\x82\xab",
     /* やはり一度倒して４を横にします */
     "\x82\xe2\x82\xcd\x82\xe8\x88\xea\x93\x78\x93\x7c\x82\xb5\x82\xc4"
     "\x82\x53\x82\xf0\x89\xa1\x82\xc9\x82\xb5\x82\xdc\x82\xb7",
     /* やはり一度倒して４を横にします */
     "\x82\xe2\x82\xcd\x82\xe8\x88\xea\x93\x78\x93\x7c\x82\xb5\x82\xc4"
     "\x82\x53\x82\xf0\x89\xa1\x82\xc9\x82\xb5\x82\xdc\x82\xb7",
     /* このスライドテクニックを　　　　使うことで */
     "\x82\xb1\x82\xcc\x83\x58\x83\x89\x83\x43\x83\x68\x83\x65\x83\x4e"
     "\x83\x6a\x83\x62\x83\x4e\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8e\x67\x82\xa4\x82\xb1\x82\xc6\x82\xc5",
     /* 直線上の好きな位置に目を　　　　持っていくことができます */
     "\x92\xbc\x90\xfc\x8f\xe3\x82\xcc\x8d\x44\x82\xab\x82\xc8\x88\xca"
     "\x92\x75\x82\xc9\x96\xda\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xad\x82\xb1\x82\xc6\x82\xaa"
     "\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 直線上の好きな位置に目を　　　　持っていくことができます */
     "\x92\xbc\x90\xfc\x8f\xe3\x82\xcc\x8d\x44\x82\xab\x82\xc8\x88\xca"
     "\x92\x75\x82\xc9\x96\xda\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xad\x82\xb1\x82\xc6\x82\xaa"
     "\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 直線上の好きな位置に目を　　　　持っていくことができます */
     "\x92\xbc\x90\xfc\x8f\xe3\x82\xcc\x8d\x44\x82\xab\x82\xc8\x88\xca"
     "\x92\x75\x82\xc9\x96\xda\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xad\x82\xb1\x82\xc6\x82\xaa"
     "\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 直線上の好きな位置に目を　　　　持っていくことができます */
     "\x92\xbc\x90\xfc\x8f\xe3\x82\xcc\x8d\x44\x82\xab\x82\xc8\x88\xca"
     "\x92\x75\x82\xc9\x96\xda\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xad\x82\xb1\x82\xc6\x82\xaa"
     "\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* では、試してみてください　　　　（○ボタンで終わります） */
     "\x82\xc5\x82\xcd\x81\x41\x8e\x8e\x82\xb5\x82\xc4\x82\xdd\x82\xc4"
     "\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8f\x49\x82\xed"
     "\x82\xe8\x82\xdc\x82\xb7\x81\x6a",
 };
#else
 char images[15][DD_DICE_SLIDE_MSG_LEN]={
     "107","108","109","110","111","112","113","114","114","115","116","116","116","116","117"
 };
#endif
 struct RESOURCE_CAMERA old;
 int piece=0,index=0,frame=0,paused=0,result=0;
 int buffer,i,r,g,b;
 result=0;
 index=0;
 player_config->theme=0;
 piece=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 initialize_manual_demo_scene(0,3,3);
 old=player_config->camera;
 player_config->theme=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 frame=0;
 initialize_board_wall_geometry();
 demo_clear_all_board_cells();
 paused=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(active_player,3,1);
 r=board_squares[0][0].small.r0;
 g=board_squares[0][0].small.g0;
 b=board_squares[0][0].small.b0;
 while(!result) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame>2) {
   play_demo_sound_effect(34);result=frame;VSync(0);break;
  }
  if(frame==DD_CUE(5400)) break;
  else if(frame==DD_CUE(220)) set_player_animation(active_player,7,100);
  else if(frame==DD_CUE(1700)) set_player_animation(active_player,10,120);
  if(!paused) index=advance_demo_input_script(active_player,input,index,DD_CUE(24));
  clear_player_pad_bits(0,DD_PAD_CONFIRM);
  clear_player_pad_bits(1,DD_PAD_CONFIRM);
  if(frame==DD_CUE(1500)) players[active_player].history[0]=0x8000;
  update_all_player_actions();
  if(frame==0 || frame==DD_CUE(1400) || frame==DD_CUE(1450) ||
     frame==DD_CUE(3600) || frame==DD_CUE(3610) || frame==DD_CUE(3620)) {
   place_die_with_orientation(piece,pieces[piece][0],pieces[piece][1],pieces[piece][2]);piece++;
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) {
   load_help_message(images[frame/DD_CUE(600)],0);
   if(paused) frame++;
  }
  draw_manual_message_panel(MENU_CAPTION(35, "    SLIDE"),&ordering_tables[buffer],HELP_PANEL_TOP);
  if(paused) {
   draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  } else {
   draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  }
  if(frame==DD_CUE(1900)) {
   setRGB0(&board_squares[2][4].small,255,255,160);
  }
  if(frame==DD_CUE(3400)) {
   setRGB0(&board_squares[2][4].small,r,g,b);
  }
  if(frame==DD_CUE(3800)) {
   setRGB0(&board_squares[2][5].small,160,255,255);
  }
  if(frame==DD_CUE(4700)) {
   setRGB0(&board_squares[2][5].small,r,g,b);
  }
  if(frame>DD_CUE(200) && frame<DD_CUE(600))
   draw_menu_direction_indicator(-160,80,4096,DIR_DOWN,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(1900) && frame<DD_CUE(2500))
   draw_menu_direction_indicator(-20,10,4096,DIR_UP,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(2600) && frame<DD_CUE(3200))
   draw_menu_direction_indicator(-72,124,4096,DIR_DOWN,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(3800) && frame<DD_CUE(4200))
   draw_menu_direction_indicator(-20,70,4096,DIR_RIGHT,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(4200) && frame<DD_CUE(4500))
   draw_menu_direction_indicator(-200,60,4096,DIR_DOWN,&ordering_tables[buffer],frame/30%2,4);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  if(!paused) frame++;
 }
 stop_all_spu_voices();
 index=225;
 piece=6;
 setRGB0(&board_squares[2][4].small,r,g,b);
 setRGB0(&board_squares[2][5].small,r,g,b);
 demo_init_game_round(0);
 player_config->theme=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 paused=0;
 initialize_board_wall_geometry();
 demo_clear_all_board_cells();
 frame=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(active_player,3,3);
 {
  int pad=active_player;
  players[!pad].active=0;
  players[!pad].object.attribute|=0x80000000;
 }
 r=board_squares[0][0].small.r0;
 g=board_squares[0][0].small.g0;
 b=board_squares[0][0].small.b0;
 while(!result) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);result=frame+DD_CUE(5400);VSync(0);break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && paused) {play_demo_sound_effect(33);VSync(0);break;}
  if(frame==DD_CUE(3000)) paused=1;
  else if(frame==DD_CUE(400)) set_player_animation(active_player,16,60);
  else if(frame==DD_CUE(1100)) set_player_animation(active_player,6,120);
  else if(frame==DD_CUE(1800)) set_player_animation(active_player,7,120);
  else if(frame==DD_CUE(2500)) set_player_animation(active_player,8,120);
  else if(frame==DD_CUE(2999)) set_player_animation(active_player,9,120);
  if(!paused) index=advance_demo_input_script(active_player,input,index,DD_CUE(24));
  if(frame==0) players[active_player].history[0]=24576;
  clear_player_pad_bits(0,DD_PAD_CONFIRM);
  clear_player_pad_bits(1,DD_PAD_CONFIRM);
  update_all_player_actions();
  if(frame==0 || frame==DD_CUE(900) || frame==DD_CUE(910) || frame==DD_CUE(920) ||
     frame==DD_CUE(1600) || frame==DD_CUE(1610) || frame==DD_CUE(1620) || frame==DD_CUE(1630) ||
     frame==DD_CUE(2400) || frame==DD_CUE(2410) || frame==DD_CUE(2420) || frame==DD_CUE(2430) || frame==DD_CUE(2440) ||
     frame==DD_CUE(2900) || frame==DD_CUE(2910) || frame==DD_CUE(2920) || frame==DD_CUE(2930) || frame==DD_CUE(2940)) {
   place_die_with_orientation(piece,pieces[piece][0],pieces[piece][1],pieces[piece][2]);piece++;
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  if(frame>DD_CUE(180)) sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) {
   load_help_message(images[(frame+DD_CUE(5400))/DD_CUE(600)],0);
   if(paused) frame++;
  }
  draw_manual_message_panel(MENU_CAPTION(35, "    SLIDE"),&ordering_tables[buffer],HELP_PANEL_TOP);
  if(paused) draw_scaled_text(48,160,MENU_CAPTION(36, ";^< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  else draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(400) && frame<(DD_VIDEO_PAL ? DD_CUE(900) : 901)) {
   for(i=0;i<7;i++) {
    if(frame/30%2) {
     setRGB0(&board_squares[3][i].small,160,160,255);
     setRGB0(&board_squares[i][3].small,160,160,255);
    } else {
     setRGB0(&board_squares[3][i].small,r,g,b);
     setRGB0(&board_squares[i][3].small,r,g,b);
    }
   }
  }
  if(frame==DD_CUE(1100)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[3][i].small,160,160,255);
  }
  if(frame==DD_CUE(1600)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[3][i].small,r,g,b);
  }
  if(frame==DD_CUE(1800)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[i][5].small,160,255,255);
  }
  if(frame==DD_CUE(2300)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[i][5].small,r,g,b);
  }
  if(frame==DD_CUE(2500)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[2][i].small,255,160,255);
  }
  if(frame==DD_CUE(2800)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[2][i].small,r,g,b);
  }
  if(frame==DD_CUE(2999)) {
   for(i=0;i<7;i++) setRGB0(&board_squares[3][i].small,160,255,160);
  }
  if(frame>DD_CUE(1200) && frame<DD_CUE(1500))
   draw_menu_direction_indicator(10,40,4096,DIR_RIGHT,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(1800) && frame<DD_CUE(2100))
   draw_menu_direction_indicator(-20,100,4096,DIR_UP,&ordering_tables[buffer],frame/30%2,4);
  if(frame>DD_CUE(2400) && frame<DD_CUE(2600))
   draw_menu_direction_indicator(-140,-5,4096,DIR_UP,&ordering_tables[buffer],frame/30%2,4);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  if(!paused) frame++;
 }
 stop_all_spu_voices();
 if(result==-2) return -2;
 if(!(result && result<DD_CUE(8400))) return 0;
 return 1;
}
