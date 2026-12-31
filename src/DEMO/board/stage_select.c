/* Older stage-selection loop, random-stage controls and preview camera. */
#include "dd/resource.h"
#include "dd/dice.h"
#include <stdlib.h>
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
#include "dd/demo.h"

void draw_stage_select(int frame, int blink, GsOT *ot);

/* Run the puzzle stage-selection screen with live 3D board preview and completion counters. */
int select_resource_stage(struct RESOURCE_CAMERA *camera)
{
 struct RESOURCE_CAMERA old;
 char text[16];
 int frame=0;
 char moved=0;
 char column=1;
 char blink=1;
 int i,previous,buffer,remaining,x;
 old=player_config->camera;
 demo_init_player_die_displays();
 demo_link_player_die_display_model(0);
 demo_position_and_scale_player_die_display(0);
 for(i=0;i<100;i++)
  if(display_state.enabled[i]==1) blink=0;
 set_resource_camera(-1024,1638,camera->x+2500,camera->y,camera->z-2500,camera->distance*3,&old);
 init_progress_particles();
 remaining=1000-count_puzzles_above_status(0);
 count_puzzles_above_status(1);
 while(1) {
  if(frame==0 && demo_player_pad_just_released(active_player,0x100)) break;
  if(system_request==3) {system_request=0;break;}
  if(!poll_demo_pads()) break;
  if(moved==0) {
   if(demo_player_pad_just_pressed(active_player,0x40)) {
    if(system_request!=5) {play_demo_sound_effect(34);return 0;}
    system_request=0;
   }
   if(demo_player_pad_just_pressed(active_player,0x20)) {
    if(ginfo.stage==0) {play_demo_sound_effect(34);return 0;}
    play_demo_sound_effect(33);
    break;
   }
  }
  moved=0;
  if(demo_player_pad_just_pressed(active_player,0x1000) && ginfo.stage>0) {
   moved=1;
   ginfo.stage-=10;
   if(ginfo.stage<=0) {column=ginfo.stage+10;ginfo.stage=0;}
   play_demo_sound_effect(31);
  } else if(demo_player_pad_just_pressed(active_player,0x4000) && ginfo.stage>=0) {
   moved=1;
   if(ginfo.stage==0) ginfo.stage=column;
   else ginfo.stage+=10;
   if(ginfo.stage>100 || display_state.enabled[ginfo.stage-1]==0) ginfo.stage-=10;
   else play_demo_sound_effect(31);
  } else if(demo_player_pad_just_pressed(active_player,0x8000) && (previous=ginfo.stage)>0) {
   ginfo.stage--;
   moved=1;
   if(display_state.enabled[ginfo.stage-1]==0 || ginfo.stage<=0) ginfo.stage=previous;
   else play_demo_sound_effect(31);
  } else if(demo_player_pad_just_pressed(active_player,0x2000) && (previous=ginfo.stage)>0) {
   moved=1;
   ginfo.stage++;
   if(ginfo.stage>100 || display_state.enabled[ginfo.stage-1]==0) ginfo.stage=previous;
   else play_demo_sound_effect(31);
  } else if(demo_player_pad_just_pressed(active_player,0x8000) && ginfo.stage==0 && blink) {
   moved=1;
   ginfo.stage=-(rand()%1000+1);
   play_demo_sound_effect(31);
  } else if(demo_player_pad_just_pressed(active_player,0x2000)) {
   if(ginfo.stage<0) {moved=1;ginfo.stage=0;play_demo_sound_effect(31);}
  } else if(ginfo.stage<0) {
   if(demo_player_input_has_all_buttons(active_player,0x1000) && ginfo.stage<-1 && (frame&3)==0) {
    ginfo.stage++;moved=1;
   } else if(demo_player_input_has_all_buttons(active_player,0x4000) && ginfo.stage>-1000 && (frame&3)==0) {
    ginfo.stage--;moved=1;
   } else if(demo_player_pad_just_pressed(active_player,0x8000)) {
    play_demo_sound_effect(31);
    srand(frame);
    moved=1;
    ginfo.stage=-(rand()%1000+1);
   } else if(demo_player_pad_just_released(active_player,0x100)) {
    play_demo_sound_effect(32);ginfo.stage=-1;moved=1;
   }
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(demo_packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  if(ginfo.stage) {
   if(moved) {
    setup_demo_puzzle_stage_preview(ginfo.stage);
    *camera=player_config->camera;
    set_resource_camera(-1024,1638,camera->x+2500,camera->y,camera->z-2500,camera->distance*3,&old);
   }
   sort_visible_player_models(&ordering_tables[buffer]);
   sort_demo_dice_by_cached_depth(&ordering_tables[buffer]);
   project_and_sort_all_board_cells(&ordering_tables[buffer]);
   demo_draw_puzzle_stage_and_selection_hud(&ordering_tables[buffer]);
   draw_scaled_palette_text(-232,-180,"STEP",0xaaa,0,&ordering_tables[buffer],5);
   sprintf(text,"%2d",players[active_player].mode_counters[7]);
   draw_scaled_palette_text(players[active_player].mode_counters[7]>=10?-234:-260,-134,text,0x2000,0,&ordering_tables[buffer],5);
   if(ginfo.stage>0 && (display_state.enabled[ginfo.stage-1]<0 || display_state.enabled[ginfo.stage-1]==2)) {
    draw_scaled_palette_text(-252,-90,resource_record_label,0xaaa,0,&ordering_tables[buffer],5);
    if(display_state.enabled[ginfo.stage-1]==2) {
     sprintf(text,"%2d",players[active_player].mode_counters[7]);
     draw_scaled_palette_text(players[active_player].mode_counters[7]>=10?-234:-260,-44,text,0x2000,0,&ordering_tables[buffer],5);
    } else {
     sprintf(text,"%2d",players[active_player].mode_counters[7]+display_state.enabled[ginfo.stage-1]);
     draw_scaled_palette_text(players[active_player].mode_counters[7]+display_state.enabled[ginfo.stage-1]>=10?-234:-260,-50,text,0x2000,0,&ordering_tables[buffer],3);
    }
   } else if(ginfo.stage<0) {
    if(progress_particle_total<0) {
     draw_scaled_palette_text(-232,-84,"REST",0xaaa,0,&ordering_tables[buffer],5);
     sprintf(text,resource_integer_format,remaining);
     draw_scaled_palette_text((remaining<1000?-229:-242)+(remaining<100?13:0)+(remaining<10?13:0),-50,text,0x1000,0,&ordering_tables[buffer],5);
    } else {
     draw_scaled_palette_text(-290,-84,"CONGRATULATIONS",0x800,0,&ordering_tables[buffer],4);
     sprintf(text,resource_integer_format,progress_particle_total);
     draw_pulsing_notice(-240,-50,&ordering_tables[buffer],0xc00,frame);
     draw_scaled_palette_text((progress_particle_total<1000?-200:-210)+(progress_particle_total<100?10:0)+(progress_particle_total<10?10:0),-50,text,0xc00,0,&ordering_tables[buffer],5);
    }
   }
  }
  draw_stage_select(frame,blink,&ordering_tables[buffer]);
  VSync(0);ResetGraph(1);GsSwapDispBuff();frame++;
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
 }
finish:
 show_stage_title_popup(ginfo.stage);
 transition_resource_camera(camera,&old);
 return !demo_player_input_has_all_buttons(0,0x900);
}

void draw_pulsing_split_font_glyph(int,int,int,GsOT *,int,int);
void draw_shaded_scaled_palette_text(int, int, char *, int, int, GsOT *, int);

void draw_stage_select(int frame,int blink,GsOT *ot)
{
 char text[16];
 int i,x,row;
 draw_scaled_palette_text(-114,-180,"STAGE SELECT",0xccc,0,ot,4);
 if(ginfo.stage<0)
  draw_pulsing_split_font_glyph(78,-28,0x7000,ot,active_player,frame);
 else if(ginfo.stage==0)
  draw_pulsing_split_font_glyph(194,-28,0x5000,ot,active_player,frame);
 else if(ginfo.stage==100)
  draw_pulsing_split_font_glyph(234,191,0x3000,ot,active_player,frame);
 else
  draw_pulsing_split_font_glyph((ginfo.stage-1)%10*52-234,(ginfo.stage-1)/10*21+2,0x2000,ot,active_player,frame);
 if(ginfo.stage<0) {
  draw_shaded_scaled_palette_text(14,-28,"RANDOM",0x1000,159+rsin(frame%128*32)/128,ot,5);
  draw_shaded_scaled_palette_text(170,-28,"EXIT",0xaaa,128,ot,5);
 } else if(ginfo.stage==0) {
  if(blink)
   draw_shaded_scaled_palette_text(34,-28,"RANDOM",0xaaa,128,ot,5);
  draw_shaded_scaled_palette_text(157,-28,"EXIT",0x1000,159+rsin(frame%128*32)/128,ot,5);
 } else {
  if(blink)
   draw_shaded_scaled_palette_text(34,-28,"RANDOM",0xaaa,128,ot,5);
  draw_shaded_scaled_palette_text(170,-28,"EXIT",0xaaa,128,ot,5);
 }
 if(ginfo.stage>0) {
  x=(ginfo.stage-1)%10*52-247;
  if(ginfo.stage==100) x-=13;
  sprintf(text,"%02d",ginfo.stage);
  if(display_state.enabled[ginfo.stage-1]==2)
   draw_shaded_scaled_palette_text(x,(ginfo.stage-1)/10*21+2,text,0x1000,159+rsin(frame%128*32)/128,ot,4);
  else if(display_state.enabled[ginfo.stage-1]==1)
   draw_shaded_scaled_palette_text(x,(ginfo.stage-1)/10*21+2,text,0x1000,159+rsin(frame%128*32)/128,ot,6);
  else if(display_state.enabled[ginfo.stage-1]<0)
   draw_shaded_scaled_palette_text(x,(ginfo.stage-1)/10*21+2,text,0x1000,159+rsin(frame%128*32)/128,ot,3);
 }
 for(i=0;i<100;i++) {
  if(i!=ginfo.stage-1) {
   x=i%10*52-250;
   if(display_state.enabled[i]==2) draw_two_colored_hud_digits_to_ot(x,i/10*21-8,i+1,ot,4);
   else if(display_state.enabled[i]==1) draw_two_colored_hud_digits_to_ot(x,i/10*21-8,i+1,ot,6);
   else if(display_state.enabled[i]<0) draw_two_colored_hud_digits_to_ot(x,i/10*21-8,i+1,ot,3);
   if(display_state.enabled[i]) row=i/10;
  }
 }
 for(i=0;i<100;i++)
  if(display_state.enabled[i]<0) draw_clamped_pulsing_notice(i%10*52-234,i/10*21+2,ot,0x1000,frame);
 if(ginfo.stage!=100) {
  if(display_state.enabled[99]<0) draw_three_hud_digits_to_ot(200,181,100,ot,3);
  else if(display_state.enabled[99]==2) draw_three_hud_digits_to_ot(200,181,100,ot,4);
  else if(display_state.enabled[99]==1) draw_three_hud_digits_to_ot(200,181,100,ot,6);
 }
 demo_draw_fading_cursor_box(-268,-12,536,row*21+30,ot);
}

int demo_draw_scrolling_front_gauge_message(GsOT *);

int transition_resource_camera(struct RESOURCE_CAMERA *from,struct RESOURCE_CAMERA *to)
{
 int i=0;
 int distance=to->distance;
 int yaw=to->yaw;
 int x=to->x;
 int z=to->z;
 int buffer;
 int running=1;
 while(running) {
  if((running=poll_demo_pads())) {
  if(i<30)
   set_resource_camera(-1024+i*i*(from->pitch+1024)/1800,
    yaw-(yaw-from->yaw)*i/30,
    x-(x-from->x)*i/30,
    from->y,
    z-(z-from->z)*i/30,
    distance-(distance-from->distance)*i/30,to);
  else
   set_resource_camera(from->pitch+(from->pitch+1024)*(60-i)*(i-60)/1800,
    from->yaw,from->x,from->y,from->z,from->distance,to);
  i++;
  demo_clear_player_pad_bits(active_player,0xf020);
  update_demo_players_motion_and_animation();
  demo_update_dice_by_state();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(demo_packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  sort_demo_dice_by_cached_depth(&ordering_tables[buffer]);
  project_and_sort_all_board_cells(&ordering_tables[buffer]);
  demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
  demo_draw_puzzle_stage_and_selection_hud(&ordering_tables[buffer]);
  demo_draw_scrolling_front_gauge_message(&ordering_tables[buffer]);
  VSync(0);
  ResetGraph(1);
  GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  running=i<60;
  } else break;
 }
 return running;
}

void set_resource_camera(int pitch,int yaw,int x,int y,int z,int distance,struct RESOURCE_CAMERA *c)
{
 c->pitch=pitch; c->yaw=yaw; c->x=x; c->y=y; c->z=z; c->distance=distance;
 update_resource_view(player_config->width,player_config->depth,c);
 GsSetRefView2L(&resource_view);
}


void update_resource_matrices(void)
{
 int i;
 update_resource_view(player_config->width,player_config->depth,&player_config->camera);
 GsSetRefView2L(&resource_view);
 for(i=0;i<player_config->object_count;i++)
  if(demo_dice_pool[i].state>=DIE_STATE_FALLING)
   GsGetLs(demo_dice_pool[i].object.coord2,&demo_dice_pool[i].screen);
 demo_init_player_die_displays();
 GsGetLs(&resource_world,&world_matrix);
 demo_initialize_board_wall_geometry();
}


int random_resource_orientation(int n)
{
 int table[4][6] = {
  {1230,2140,3120,4150,5130,6240},
  {1350,2310,3260,4210,5360,6320},
  {1420,2460,3510,4560,5410,6450},
  {1540,2630,3650,4620,5640,6530}
 };
 int a;
 if(n==0) {
  a=rand();
  return table[a%4][rand()%6];
 } else if(n>0) {
  if(n<7) return table[rand()%4][n-1];
  else if(rand()%100 < n/6*10)
   return random_resource_orientation(n%6==0?6:n%6);
  else return random_resource_orientation(n%6==0?-6:-n%6);
 } else if(n==-1) {
  a=rand();
  return table[a%4][rand()%5+1];
 } else if(n==-6) {
  a=rand();
  return table[a%4][rand()%5];
 } else if(n>=-5) {
  a=rand()%5;
  return table[rand()%4][a < -n-1 ? a : a+1];
 } else {
  if(rand()%100 < -n/6*10)
   return random_resource_orientation(n%6==0?-6:n%6);
  else return random_resource_orientation(n%6==0?6:-n%6);
 }
}

int roll_resource_die(int n,int direction)
{
 int a,b,c,t;
 a=n/1000; n-=a*1000;
 b=n/100; n-=b*100;
 c=n/10;
 t=a;
 switch(direction) {
 case DIR_DOWN: a=b; b=7-t; break;
 case DIR_RIGHT: t=c; c=a; a=7-t; break;
 case DIR_UP: t=b; b=a; a=7-t; break;
 case DIR_LEFT: a=c; c=7-t; break;
 default: return 0;
 }
 return a*1000+b*100+c*10;
}

int turn_resource_die(int n,int direction)
{
 int a,b,c,t;
 a=n/1000; n-=a*1000;
 b=n/100; n-=b*100;
 c=n/10;
 t=b;
 switch(direction) {
 case DIE_TURN_NEGATIVE_QUARTER: b=7-c; c=t; break;
 case DIE_TURN_HALF: c=7-c; b=7-b; break;
 case DIE_TURN_POSITIVE_QUARTER: t=c; c=7-b; b=t; break;
 default: return 0;
 }
 return a*1000+b*100+c*10;
}

void resource_die_angles(int n,SVECTOR *v)
{
 int a,b,c;
 a=n/1000; n-=a*1000;
 b=n/100; n-=b*100;
 c=n/10;
 switch(c) {
 case DIE_FACE_ONE: v->vz=1024; v->vy=0; break;
 case DIE_FACE_TWO: v->vy=-1024; v->vz=0; break;
 case DIE_FACE_THREE: v->vy=0; v->vz=0; break;
 case DIE_FACE_FOUR: v->vz=2048; v->vy=0; break;
 case DIE_FACE_FIVE: v->vy=1024; v->vz=0; break;
 case DIE_FACE_SIX: v->vz=3072; v->vy=0; break;
 default: return;
 }
 if((a==1 && v->vz!=2048) || b==2) v->vx=0;
 else if(a==2 || (b==6 && v->vz!=2048)) v->vx=3072;
 else if((a==6 && v->vz!=2048) || b==5) v->vx=2048;
 else v->vx=1024;
}

void resource_die_angles_alt(int n,SVECTOR *v)
{
 int a,b,c;
 a=n/1000; n-=a*1000;
 b=n/100; n-=b*100;
 c=n/10;
 switch(b) {
 case 1: v->vx=1024; v->vy=0; break;
 case 2: v->vx=0; v->vy=0; break;
 case 3: v->vy=1024; v->vx=0; break;
 case 4: v->vy=-1024; v->vx=0; break;
 case 5: v->vx=2048; v->vy=0; break;
 case 6: v->vx=3072; v->vy=0; break;
 }
 if((a==1 && v->vx!=2048) || c==3) v->vz=0;
 else if(a==4 || (c==1 && v->vx!=2048)) v->vz=1024;
 else if((a==6 && v->vx!=2048) || c==4) v->vz=2048;
 else v->vz=3072;
}

int resource_angles_die(int x,int y,int z)
{
 int table[4][6] = {
  {1230,4210,6240,3260,1350,1420},
  {5130,5410,5640,5360,4150,3120},
  {6530,3510,1540,4560,6450,6320},
  {2630,2310,2140,2460,3650,4620}
 };
 if(y==0) {
  if(z==0) return table[x/1024][0];
  else if(z==1024) return table[x/1024][1];
  else if(z==2048) return table[x/1024][2];
  else return table[x/1024][3];
 } else if(y>0) return table[x/1024][4];
 else if(y<0) return table[x/1024][5];
}

int resource_face_die(int n)
{
 int table[4][6] = {
  {1230,4210,6240,3260,1350,1420},
  {5130,5410,5640,5360,4150,3120},
  {6530,3510,1540,4560,6450,6320},
  {2630,2310,2140,2460,3650,4620}
 };
 int i,j;
 n*=100;
 for(i=0;i<4;i++)
  for(j=0;j<6;j++)
   if(table[i][j]-n>0 && table[i][j]-n<100) return table[i][j];
 return 0;
}

int resource_die_face(int x,int y)
{
 int n=resource_die_orientation(x,y);
 if(n) return n/1000;
 return 0;
}

int resource_die_orientation(int x,int y)
{
 int n;
 if(board_cell_in_bounds(x,y)==0) n=0;
 else n=board_squares[y][x].value;
 return n;
}

void add_resource_die_orientation(int x,int y,int n)
{
 if(board_squares[y][x].dice<0 || n>=1230)
  board_squares[y][x].value=n;
 else board_squares[y][x].value+=n;
}
