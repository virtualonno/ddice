/* Debug camera controls for attract-mode resource views. */
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
int resource_projection = 1000;

void control_resource_view(int pad)
{
 if (demo_player_input_has_all_buttons(pad, 0x100)) {
  init_resource_view();
  resource_projection = 1000;
 }
 if (demo_player_input_has_all_buttons(pad, 0xc)) resource_view.vpy -= 32;
 else if (demo_player_input_has_all_buttons(pad, 3)) resource_view.vpy += 32;
 if (demo_player_input_has_all_buttons(pad, 5)) resource_view.vpx -= 32;
 else if (demo_player_input_has_all_buttons(pad, 10)) resource_view.vpx += 32;
 if (demo_player_input_has_all_buttons(pad, 0x1000)) {
  resource_view.vpy += 16;
  resource_view.vry += 16;
 } else if (demo_player_input_has_all_buttons(pad, 0x4000)) {
  resource_view.vpy -= 16;
  resource_view.vry -= 16;
 }
 if (demo_player_input_has_all_buttons(pad, 0x8000)) {
  resource_view.vpx += 16;
  resource_view.vrx += 16;
 } else if (demo_player_input_has_all_buttons(pad, 0x2000)) {
  resource_view.vpx -= 16;
  resource_view.vrx -= 16;
 }
 if (demo_player_input_has_all_buttons(pad, 0x10)) GsSetProjection(resource_projection += 4);
 else if (demo_player_input_has_all_buttons(pad, 0x40)) GsSetProjection(resource_projection -= 4);
 if (demo_player_input_has_all_buttons(pad, 0x80)) resource_view.rz += 256;
 else if (demo_player_input_has_all_buttons(pad, 0x20)) resource_view.rz -= 256;
 GsSetRefView2L(&resource_view);
}


int control_resource_camera(int pad)
{
 if (demo_player_input_has_all_buttons(pad,0x1000)) player_config->camera.pitch += 16;
 else if (demo_player_input_has_all_buttons(pad,0x4000)) player_config->camera.pitch -= 16;
 if (demo_player_input_has_all_buttons(pad,0x8000)) player_config->camera.yaw += 16;
 else if (demo_player_input_has_all_buttons(pad,0x2000)) player_config->camera.yaw -= 16;
 if (demo_player_input_has_all_buttons(pad,0x10)) player_config->camera.distance -= 128;
 if (demo_player_input_has_all_buttons(pad,0x80)) player_config->camera.distance += 128;
 if (demo_player_pad_just_pressed(pad,0x100)) {
  play_demo_sound_effect(32);
  resource_view_front(ginfo.mode, &player_config->camera);
  resource_view.rz=0;
  resource_view.super=0;
 }
 player_config->camera.pitch = player_config->camera.pitch < -500 ? -500 : player_config->camera.pitch > -80 ? -80 : player_config->camera.pitch;
 player_config->camera.yaw = player_config->camera.yaw < 1600 ? 1600 : player_config->camera.yaw > 2500 ? 2500 : player_config->camera.yaw;
 update_resource_view(player_config->width, player_config->depth, &player_config->camera);
 GsSetRefView2L(&resource_view);
 if (ginfo.mode != GAME_MODE_WARS) {
  demo_position_and_scale_player_die_display(0);
  demo_position_and_scale_player_die_display(1);
 }
 demo_update_order_table_near_limit();
 demo_update_order_table_far_limit();
 if (demo_player_pad_just_pressed(pad,0x40)) {
  play_demo_sound_effect(34);
  return 0;
 }
 return 1;
}

unsigned int get_demo_player_masked_input(int, unsigned int);

/* The older camera legend: every label goes through the seven-argument text
   routine, and the zoom keys are 0x10 and 0x80. */
void draw_camera_legend(GsOT *buffer, int pad)
{
 char labels[5][16] = {"ANGLE", "ZOOM a", "ZOOM \\", "DEFAULT", "EXIT"};
 short i=0;
 short x=-14, y=-32;
 for (;i<5;i++) {
  char *symbol;
  switch (i) {
  case 0:
   if (get_demo_player_masked_input(pad,0xf000))
    draw_scaled_palette_text(x, y+26*i+(i>=4?10:-2), labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_palette_text(x, y+26*i+(i>=4?10:-2), labels[i],0xb33,0,buffer,6);
   draw_scaled_palette_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   demo_draw_flashing_direction_highlights(-70,y+26*i+(i<4?-4:8),0x555,-1,buffer,30,pad);
   break;
  case 1:
   if (demo_player_input_has_all_buttons(pad,0x10))
    draw_scaled_palette_text(x, y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_palette_text(x, y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_palette_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   draw_scaled_palette_text(-70,y+26*i+(i>=4?12:0),"=",0xe66,0,buffer,5);
   break;
  case 2:
   if (demo_player_input_has_all_buttons(pad,0x80))
    draw_scaled_palette_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_palette_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_palette_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   draw_scaled_palette_text(-70,y+26*i+(i>=4?12:0),">",0xe66,0,buffer,5);
   break;
  case 3:
   if (demo_player_input_has_all_buttons(pad,0x100))
    draw_scaled_palette_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,pad);
   else
    draw_scaled_palette_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_palette_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   draw_scaled_palette_text(-98,y+26*i+(i>=4?11:-1),symbol="SELECT",0x800,0,buffer,5);
   draw_scaled_palette_text(-97,y+26*i+(i>=4?12:0),symbol,0x800,0,buffer,7);
   break;
  case 4:
   draw_scaled_palette_text(-70,y+26*i+(i>=4?12:0),"<",0xe66,0,buffer,5);
   draw_scaled_palette_text(x,y+26*i+(i>=4?10:-2),labels[i],0xb33,0,buffer,6);
   draw_scaled_palette_text(x+2,y+26*i+(i>=4?12:0),labels[i],0xb33,0,buffer,7);
   break;
  }
 }
 draw_scaled_palette_text(-68,-90,"CAMERA",0x1000,0,buffer,5);
 draw_scaled_palette_text(-67,-89,"CAMERA",0x1000,0,buffer,6);
 draw_scaled_palette_text(-66,-88,"CAMERA",0x1000,0,buffer,7);
 demo_draw_fading_cursor_box(-104,-52,210,160,buffer);
}
