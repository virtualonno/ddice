/* Debug view controls and camera legend overlay. */
#include "dd/resource.h"
#include "dd/controls.h"
#include "dd/locale.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
int resource_projection = 1000;

/* Apply pad-controlled viewpoint, pan, projection and roll adjustments to the resource view. */
void control_resource_view(int pad)
{
 if (player_input_has_all_buttons(pad, 0x100)) {
  init_resource_view();
  resource_projection = 1000;
 }
 if (player_input_has_all_buttons(pad, 0xc)) resource_view.vpy -= 32;
 else if (player_input_has_all_buttons(pad, 3)) resource_view.vpy += 32;
 if (player_input_has_all_buttons(pad, 5)) resource_view.vpx -= 32;
 else if (player_input_has_all_buttons(pad, 10)) resource_view.vpx += 32;
 if (player_input_has_all_buttons(pad, 0x1000)) {
  resource_view.vpy += 16;
  resource_view.vry += 16;
 } else if (player_input_has_all_buttons(pad, 0x4000)) {
  resource_view.vpy -= 16;
  resource_view.vry -= 16;
 }
 if (player_input_has_all_buttons(pad, 0x8000)) {
  resource_view.vpx += 16;
  resource_view.vrx += 16;
 } else if (player_input_has_all_buttons(pad, 0x2000)) {
  resource_view.vpx -= 16;
  resource_view.vrx -= 16;
 }
 if (player_input_has_all_buttons(pad, DD_PAD_ALT)) GsSetProjection(resource_projection += 4);
 else if (player_input_has_all_buttons(pad, DD_PAD_CANCEL)) GsSetProjection(resource_projection -= 4);
 if (player_input_has_all_buttons(pad, DD_PAD_AUX)) resource_view.rz += 256;
 else if (player_input_has_all_buttons(pad, DD_PAD_CONFIRM)) resource_view.rz -= 256;
 GsSetRefView2L(&resource_view);
}


/* Adjust the camera and return zero on cancel. Board widths 6, 7, 8, 9 and 11 set minimum distances of 10896, 11024, 13200, 13968 and 17216 respectively; other widths use 10000. All widths cap distance at 45000. */
int control_resource_camera(int pad)
{
 if (player_input_has_all_buttons(pad,0x1000)) player_config->camera.pitch += 16;
 else if (player_input_has_all_buttons(pad,0x4000)) player_config->camera.pitch -= 16;
 if (player_input_has_all_buttons(pad,0x8000)) player_config->camera.yaw += 16;
 else if (player_input_has_all_buttons(pad,0x2000)) player_config->camera.yaw -= 16;
 if (player_input_has_all_buttons(pad,DD_PAD_ALT)) player_config->camera.distance -= 128;
 if (player_input_has_all_buttons(pad,DD_PAD_AUX)) player_config->camera.distance += 128;
 if (player_pad_just_pressed(pad,0x100)) {
  play_demo_sound_effect(32);
  resource_view_front(ginfo.mode, &player_config->camera);
  resource_view.rz=0;
  resource_view.super=0;
 }
 player_config->camera.pitch = player_config->camera.pitch < -500 ? -500 : player_config->camera.pitch > -80 ? -80 : player_config->camera.pitch;
 player_config->camera.yaw = player_config->camera.yaw < 1600 ? 1600 : player_config->camera.yaw > 2500 ? 2500 : player_config->camera.yaw;
 switch (player_config->width) {
 case 6: player_config->camera.distance = player_config->camera.distance < 10896 ? 10896 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 case 7: player_config->camera.distance = player_config->camera.distance < 11024 ? 11024 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 case 8: player_config->camera.distance = player_config->camera.distance < 13200 ? 13200 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 case 9: player_config->camera.distance = player_config->camera.distance < 13968 ? 13968 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 case 11: player_config->camera.distance = player_config->camera.distance < 17216 ? 17216 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 default: player_config->camera.distance = player_config->camera.distance < 10000 ? 10000 : player_config->camera.distance > 45000 ? 45000 : player_config->camera.distance; break;
 }
 update_resource_view(player_config->width, player_config->depth, &player_config->camera);
 GsSetRefView2L(&resource_view);
 if (ginfo.mode != GAME_MODE_WARS) {
  position_and_scale_player_die_display(0);
  position_and_scale_player_die_display(1);
 }
 update_order_table_near_limit();
 update_order_table_far_limit();
 if (player_pad_just_pressed(pad,DD_PAD_CANCEL)) {
  play_demo_sound_effect(34);
  return 0;
 }
 return 1;
}

unsigned int get_masked_player_input(int, unsigned int);

/* Draw camera control rows 0-4 in order: angle, zoom in, zoom out, restore defaults and exit. Highlight the first four according to current pad input. */
void draw_camera_legend(GsOT *buffer, int pad)
{
#if DD_HAS_MULTI_LANGUAGE
 char labels[7][16] = DD_CAMERA_LABELS;
#define CAMERA_TITLE labels[5]
#define SELECT_LABEL labels[6]
#else
 char labels[5][16] = {"ANGLE", "ZOOM a", "ZOOM \\", "DEFAULT", "EXIT"};
#define CAMERA_TITLE "CAMERA"
#define SELECT_LABEL "SELECT"
#endif
 short i=0;
 short x=-14, y=-32;
 for (;i<5;i++) {
  char *symbol;
  switch (i) {
  case 0:
   if (get_masked_player_input(pad,0xf000))
    draw_scaled_font_text(x, y+26*i+(i>=4?10:-2), labels[i],0xb33,buffer,pad);
   else
    draw_scaled_font_text(x, y+26*i+(i>=4?10:-2), labels[i],0xb33,buffer,6);
   draw_scaled_font_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,buffer,7);
   draw_flashing_direction_highlights(-70,y+26*i+(i<4?-4:8),0x555,-1,buffer,30,pad);
   break;
  case 1:
   if (player_input_has_all_buttons(pad,DD_PAD_ALT))
    draw_scaled_text(x, y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_text(x, y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   draw_scaled_text(-70,y+26*i+(i>=4?12:0),"=",0xe66,0,buffer,5);
   break;
  case 2:
   if (player_input_has_all_buttons(pad,DD_PAD_AUX))
    draw_scaled_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   draw_scaled_text(-70,y+26*i+(i>=4?12:0),">",0xe66,0,buffer,5);
   break;
  case 3:
   if (player_input_has_all_buttons(pad,0x100))
    draw_scaled_font_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,buffer,pad);
   else
    draw_scaled_font_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,buffer,6);
   draw_scaled_font_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,buffer,7);
   draw_scaled_font_text(-98,y+26*i+(i>=4?11:-1),symbol=SELECT_LABEL,0x800,buffer,5);
   draw_scaled_font_text(-97,y+26*i+(i>=4?12:0),symbol,0x800,buffer,7);
   break;
  case 4:
   draw_scaled_text(-70,y+26*i+(i>=4?12:0),"<",0xe66,0,buffer,5);
   draw_scaled_font_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,buffer,6);
   draw_scaled_font_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,buffer,7);
   break;
  }
 }
 draw_scaled_font_text(-68,-90,CAMERA_TITLE,0x1000,buffer,5);
 draw_scaled_font_text(-67,-89,CAMERA_TITLE,0x1000,buffer,6);
 draw_scaled_font_text(-66,-88,CAMERA_TITLE,0x1000,buffer,7);
 draw_fading_cursor_box(-104,-52,DD_CAMERA_BOX_WIDTH,160,buffer);
#undef CAMERA_TITLE
#undef SELECT_LABEL
}
