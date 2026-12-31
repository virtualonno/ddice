#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/state.h"
#include <libetc.h>
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/font.h"
#include <string.h>
#include "dd/effects.h"
#include <stdio.h>
#include "dd/dice.h"
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/card.h"
#include "dd/sound.h"

/* Five speed notches, with a special step at each end. */
enum { SPEED_STEP = SPEED_MIN / 5, SPEED_LIMIT = 2 * SPEED_MIN - 1 };

#if DD_HAS_MULTI_LANGUAGE
#define DD_OPTION_DECL_LABELS() typedef int dd_option_no_labels_t
#define DD_OPTION_DRAW_SELECTED_BEFORE(sel, n, ot) \
    (n) = (sel); \
    if ((unsigned)strlen(menu_text[38+(n)]) >= 14) { \
        draw_stretched_text(-60,(n)*36-60+((n)==4?10:0),menu_text[38+(n)],4096,4915,0,(ot),4); \
        draw_stretched_text(-57,(n)*36-60+((n)==4?13:3),menu_text[38+(n)],4505,4915,0,(ot),7); \
    } else if ((unsigned)strlen(menu_text[38+(n)]) >= 13) { \
        draw_stretched_text(-60,(n)*36-60+((n)==4?10:0),menu_text[38+(n)],4505,4915,0,(ot),4); \
        draw_stretched_text(-57,(n)*36-60+((n)==4?13:3),menu_text[38+(n)],4505,4915,0,(ot),7); \
    } else { \
        draw_scaled_text(-60,(n)*36-60+((n)==4?10:0),menu_text[38+(n)],4915,0,(ot),4); \
        draw_scaled_text(-57,(n)*36-60+((n)==4?13:3),menu_text[38+(n)],4915,0,(ot),7); \
    }
#define DD_OPTION_DRAW_SELECTED_INLINE(n, labels, ot) ((void)0)
#define DD_CONFIG_DECL_LABELS() typedef int dd_config_no_labels_t
#define DD_CONFIG_DRAW_SELECTED_BEFORE(sel, i, ot) \
    (i) = (sel); \
    draw_scaled_text(-60,(i)*36-40+((i)==3?10:0)+((i)>=2?36:0),menu_text[51+(i)],4915,0,(ot),4); \
    draw_scaled_text(-57,(i)*36-40+((i)==3?13:3)+((i)>=2?36:0),menu_text[51+(i)],4915,0,(ot),7)
#define DD_CONFIG_DRAW_SELECTED_INLINE(i, labels, ot) ((void)0)
#else
#define DD_OPTION_DECL_LABELS() char labels[5][16] = {"RANKING","MEMORY CARD","CONFIG","SOUND","EXIT"}
#define DD_OPTION_DRAW_SELECTED_BEFORE(sel, n, ot) ((void)0)
#define DD_OPTION_DRAW_SELECTED_INLINE(n, labels, ot) \
    draw_scaled_text(-50,(n)*36-60+((n)==4?10:0),(labels)[(n)],4915,0,(ot),4); \
    draw_scaled_text(-47,(n)*36-60+((n)==4?13:3),(labels)[(n)],4915,0,(ot),7)
#define DD_CONFIG_DECL_LABELS() char labels[4][16] = {"GALLERY","SPEED","ADJUST","EXIT"}
#define DD_CONFIG_DRAW_SELECTED_BEFORE(sel, i, ot)
#define DD_CONFIG_DRAW_SELECTED_INLINE(i, labels, ot) \
    draw_scaled_text(-50,(i)*36-40+((i)==3?10:0),(labels)[(i)],4915,0,(ot),4); \
    draw_scaled_text(-47,(i)*36-40+((i)==3?13:3),(labels)[(i)],4915,0,(ot),7)
#endif

#if DD_HAS_PRESS_PROMPT
#define DD_OPTION_DRAW_SAVE_SHADOW(ot) \
    draw_scaled_text(-47,-37,MENU_CAPTION(43, "SAVE"),4915,0,(ot),7)
#define DD_CONFIG_DRAW_BANNER(sel, ot) \
    if((sel)!=1) draw_scaled_text(DD_OPTION_BANNER_X,DD_OPTION_BANNER_Y,MENU_CAPTION(37, DD_OPTION_BANNER_TEXT),DD_OPTION_BANNER_SCALE,0,(ot),5)
#else
#define DD_OPTION_DRAW_SAVE_SHADOW(ot)
#define DD_CONFIG_DRAW_BANNER(sel, ot) \
    draw_scaled_text(DD_OPTION_BANNER_X,DD_OPTION_BANNER_Y,MENU_CAPTION(37, DD_OPTION_BANNER_TEXT),DD_OPTION_BANNER_SCALE,0,(ot),5)
#endif

#if DD_TITLE_XI
#define DD_SOUND_DRAW_BANNER(ot) \
    draw_scaled_text(DD_OPTION_BANNER_X,DD_OPTION_BANNER_Y,MENU_CAPTION(37, DD_OPTION_BANNER_TEXT),DD_OPTION_BANNER_SCALE,0,(ot),5)
#else
#define DD_SOUND_DRAW_BANNER(ot)
#endif

#if DD_SINGLE_SOUND_BALANCE
/* Each channel spans half the slider. Both at full volume puts the
 * cursor at the centre, x = 120. */
static inline int balance_x(void)
{
    int effects = display_state.se_volume * 64 / 87;
    int music = display_state.bgm_volume / 2 - 120;
    return effects - music;
}
#define DD_SOUND_DECL_LABELS() char labels[DD_SOUND_MENU_COUNT][16]={"BALANCE","BGM","SE","EXIT"}
#define DD_SOUND_DRAW_SELECTED_SLIDER(i, frame, ot) \
    if((i)==0) { \
        if(player_input_has_all_buttons(active_player,0x8000)||player_input_has_all_buttons(active_player,0x2000)) { \
            int scale = rsin((frame)%128*32)/2+6144; \
            submit_hud_trail_sprite_at_position(balance_x(),-4,scale,(frame)*2048,(ot),4,0); \
        } \
        draw_pulsing_notice(balance_x(),-4,(ot),2730,60); \
        if(player_input_has_all_buttons(active_player,0x8000)) { \
            draw_scaled_text(220,-4,"SE",2867,0,(ot),5); \
            draw_scaled_text(-24,-4,"BGM",3686,0,(ot),3); \
        } else if(player_input_has_all_buttons(active_player,0x2000)) { \
            draw_scaled_text(220,-4,"SE",3686,0,(ot),3); \
            draw_scaled_text(-20,-4,"BGM",2867,0,(ot),5); \
        } else { \
            draw_scaled_text(220,-4,"SE",2867,0,(ot),5); \
            draw_scaled_text(-20,-4,"BGM",2867,0,(ot),5); \
        } \
    }
#define DD_SOUND_DRAW_SLIDERS_FOOTER(selected, i, ot) \
    if((selected)==0) draw_scaled_text(120,DD_SOUND_DEFAULT_Y,MENU_CAPTION(64, "= DEFAULT"),3276,0,(ot),5); \
    else { \
        draw_scaled_text(-20,-4,"BGM",2867,0,(ot),6); \
        draw_scaled_text(220,-4,"SE",2867,0,(ot),6); \
        draw_pulsing_notice(balance_x(),-4,(ot),2730,60); \
    } \
    for((i)=-64;(i)<=64;(i)+=16) draw_scaled_text((i)+123,-10,"[",2867,0,(ot),6); \
    draw_scaled_text(126,-16,"[",4915,0,(ot),6)
#define DD_SOUND_HANDLE_RIGHT(selected, frame, track, se) \
    if((selected)==SOUND_ROW_MUSIC_VOLUME && (frame)%3==0) { \
        if(display_state.se_volume>=87) { \
            display_state.bgm_volume-=4; \
            if(display_state.bgm_volume<0) display_state.bgm_volume=0; \
            cd_set_vol(display_state.bgm_volume); \
            ginfo.cd_volume=display_state.bgm_volume; \
        } else { \
            display_state.se_volume+=3; \
            if(display_state.se_volume>87) display_state.se_volume=87; \
            ginfo.sound_volume=display_state.se_volume; \
        } \
    } else if((selected)==DD_SOUND_ROW_BGM && player_pad_just_pressed(active_player,0x2000) && disk_type) { \
        if((track)<toc_count) (track)++;else {(track)=2;if(disk_type==DISC_TYPE_AUDIO)(track)=1;} \
        play_demo_sound_effect(32);cd_play((track)); \
    } else if((selected)==DD_SOUND_ROW_SE && player_pad_just_pressed(active_player,0x2000)) { \
        if((se)<71) (se)++;else (se)=0; \
        stop_all_spu_voices();play_demo_sound_effect((se)); \
    }
#define DD_SOUND_HANDLE_LEFT(selected, frame, track, se) \
    if((selected)==SOUND_ROW_MUSIC_VOLUME && (frame)%3==0) { \
        if(display_state.bgm_volume>=128) { \
            display_state.se_volume-=3; \
            if(display_state.se_volume<0) display_state.se_volume=0; \
            ginfo.sound_volume=display_state.se_volume; \
        } else { \
            display_state.bgm_volume+=4; \
            if(display_state.bgm_volume>128) display_state.bgm_volume=128; \
            cd_set_vol(display_state.bgm_volume); \
            ginfo.cd_volume=display_state.bgm_volume; \
        } \
    } else if((selected)==DD_SOUND_ROW_BGM && player_pad_just_pressed(active_player,0x8000) && disk_type) { \
        if((track)>=2) (track)--;else (track)=toc_count; \
        if(disk_type!=DISC_TYPE_AUDIO && (track)==1) (track)=toc_count; \
        play_demo_sound_effect(32);cd_play((track)); \
    } else if((selected)==DD_SOUND_ROW_SE && player_pad_just_pressed(active_player,0x8000)) { \
        if((se)>0) (se)--;else (se)=71; \
        stop_all_spu_voices();play_demo_sound_effect((se)); \
    }
#define DD_SOUND_CONFIRM_SWITCH(selected, track, se) \
    switch(selected) { \
    case DD_SOUND_ROW_BGM: \
        if(disk_type) {play_demo_sound_effect(32);cd_play(track);} \
        break; \
    case SOUND_ROW_MUSIC_VOLUME: \
    case DD_SOUND_ROW_SE: \
        stop_all_spu_voices();play_demo_sound_effect(se);break; \
    case DD_SOUND_ROW_EXIT: \
        stop_all_spu_voices();play_demo_sound_effect(34);goto finish; \
    }
#define DD_SOUND_HANDLE_DEFAULT(selected) \
    if(player_pad_just_pressed(active_player,DD_PAD_ALT) && (selected)==SOUND_ROW_MUSIC_VOLUME) { \
        ginfo.cd_volume=display_state.bgm_volume=128; \
        ginfo.sound_volume=display_state.se_volume=87; \
        play_demo_sound_effect(32);cd_set_vol(display_state.bgm_volume); \
    }
#else
#if !DD_HAS_MULTI_LANGUAGE
#define DD_SOUND_DECL_LABELS() char labels[DD_SOUND_MENU_COUNT][16]={"BGM VOL","SE VOL","BGM","SE","EXIT"}
#else
#define DD_SOUND_DECL_LABELS() typedef int dd_sound_no_labels_t
#endif
#define DD_SOUND_DRAW_SELECTED_SLIDER(i, frame, ot) \
    if((i)==0) { \
        if(player_input_has_all_buttons(active_player,0x8000)||player_input_has_all_buttons(active_player,0x2000)) \
            submit_hud_trail_sprite_at_position(display_state.bgm_volume+56,-14,rsin((frame)%128*32)/2+6144,(frame)*2048,(ot),4,0); \
        draw_pulsing_notice(display_state.bgm_volume+56,-14,(ot),2730,60); \
        draw_scaled_text(220,-14,MENU_CAPTION(61, "MAX"),2867,0,(ot),5); \
        draw_scaled_text(-20,-14,MENU_CAPTION(62, "MIN"),2867,0,(ot),5); \
    } else if((i)==1) { \
        if(player_input_has_all_buttons(active_player,0x8000)||player_input_has_all_buttons(active_player,0x2000)) \
            submit_hud_trail_sprite_at_position(display_state.se_volume*128/87+56,58,rsin((frame)%128*32)/2+6144,(frame)*2048,(ot),4,0); \
        draw_pulsing_notice(display_state.se_volume*128/87+56,58,(ot),2730,60); \
        draw_scaled_text(220,58,MENU_CAPTION(61, "MAX"),2867,0,(ot),5); \
        draw_scaled_text(-20,58,MENU_CAPTION(62, "MIN"),2867,0,(ot),5); \
    }
#define DD_SOUND_DRAW_SLIDERS_FOOTER(selected, i, ot) \
    if((selected)==0 || (selected)==1) draw_scaled_text(120,DD_SOUND_DEFAULT_Y,MENU_CAPTION(64, "= DEFAULT"),3276,0,(ot),5); \
    if((selected)!=0) { \
        draw_scaled_text(-20,-14,MENU_CAPTION(62, "MIN"),2867,0,(ot),6); \
        draw_scaled_text(220,-14,MENU_CAPTION(61, "MAX"),2867,0,(ot),6); \
        draw_pulsing_notice(display_state.bgm_volume+56,-14,(ot),2730,60); \
    } \
    if((selected)!=1) { \
        draw_scaled_text(-20,58,MENU_CAPTION(62, "MIN"),2867,0,(ot),6); \
        draw_scaled_text(220,58,MENU_CAPTION(61, "MAX"),2867,0,(ot),6); \
        draw_pulsing_notice(display_state.se_volume*128/87+56,58,(ot),2730,60); \
    } \
    for((i)=-64;(i)<=64;(i)+=16) draw_scaled_text((i)+123,-20,"[",2867,0,(ot),6); \
    for((i)=-64;(i)<=64;(i)+=16) draw_scaled_text((i)+123,52,"[",2867,0,(ot),6)
#define DD_SOUND_HANDLE_RIGHT(selected, frame, track, se) \
    if((selected)==SOUND_ROW_MUSIC_VOLUME && !((frame)&1)) { \
        display_state.bgm_volume+=2; \
        if(display_state.bgm_volume>128) display_state.bgm_volume=128; \
        cd_set_vol(display_state.bgm_volume); \
        ginfo.cd_volume=display_state.bgm_volume; \
    } \
    if((selected)==SOUND_ROW_EFFECT_VOLUME && !((frame)&1)) { \
        display_state.se_volume++; \
        if(display_state.se_volume>87) display_state.se_volume=87; \
        ginfo.sound_volume=display_state.se_volume; \
    } else if((selected)==DD_SOUND_ROW_BGM && player_pad_just_pressed(active_player,0x2000) && disk_type) { \
        if((track)<toc_count) (track)++;else {(track)=2;if(disk_type==DISC_TYPE_AUDIO)(track)=1;} \
        play_demo_sound_effect(32);cd_play((track)); \
    } else if((selected)==DD_SOUND_ROW_SE && player_pad_just_pressed(active_player,0x2000)) { \
        if((se)<71) (se)++;else (se)=0; \
        stop_all_spu_voices();play_demo_sound_effect((se)); \
    }
#define DD_SOUND_HANDLE_LEFT(selected, frame, track, se) \
    if((selected)==SOUND_ROW_MUSIC_VOLUME && !((frame)&1)) { \
        display_state.bgm_volume-=2; \
        if(display_state.bgm_volume<0) display_state.bgm_volume=0; \
        cd_set_vol(display_state.bgm_volume); \
        ginfo.cd_volume=display_state.bgm_volume; \
    } else if((selected)==SOUND_ROW_EFFECT_VOLUME && !((frame)&1)) { \
        display_state.se_volume--; \
        if(display_state.se_volume<0) display_state.se_volume=0; \
        ginfo.sound_volume=display_state.se_volume; \
    } else if((selected)==DD_SOUND_ROW_BGM && player_pad_just_pressed(active_player,0x8000) && disk_type) { \
        if((track)>=2) (track)--;else (track)=toc_count; \
        if(disk_type!=DISC_TYPE_AUDIO && (track)==1) (track)=toc_count; \
        play_demo_sound_effect(32);cd_play((track)); \
    } else if((selected)==DD_SOUND_ROW_SE && player_pad_just_pressed(active_player,0x8000)) { \
        if((se)>0) (se)--;else (se)=71; \
        stop_all_spu_voices();play_demo_sound_effect((se)); \
    }
#define DD_SOUND_CONFIRM_SWITCH(selected, track, se) \
    switch(selected) { \
    case DD_SOUND_ROW_BGM: \
        if(disk_type) {play_demo_sound_effect(32);cd_play(track);} \
        break; \
    case SOUND_ROW_MUSIC_VOLUME: \
    case SOUND_ROW_EFFECT_VOLUME: \
    case DD_SOUND_ROW_SE: \
        stop_all_spu_voices();play_demo_sound_effect(se);break; \
    case DD_SOUND_ROW_EXIT: \
        stop_all_spu_voices();play_demo_sound_effect(34);goto finish; \
    }
#define DD_SOUND_HANDLE_DEFAULT(selected) \
    if(player_pad_just_pressed(active_player,DD_PAD_ALT) && (selected)==SOUND_ROW_MUSIC_VOLUME) { \
        ginfo.cd_volume=display_state.bgm_volume=128; \
        play_demo_sound_effect(32);cd_set_vol(display_state.bgm_volume); \
    } \
    if(player_pad_just_pressed(active_player,DD_PAD_ALT) && (selected)==SOUND_ROW_EFFECT_VOLUME) { \
        ginfo.sound_volume=display_state.se_volume=87; \
        play_demo_sound_effect(32); \
    }
#endif

/* Option menu: its draw pass, the controller and the interactive ranking screen. */

static void draw_option_menu(short selection, short under_construction, GsOT *ot)
{
    DD_OPTION_DECL_LABELS();
    int r,g,b;
    short n;
    draw_scaled_text(DD_OPTION_BANNER_X,DD_OPTION_BANNER_Y,MENU_CAPTION(37, DD_OPTION_BANNER_TEXT),DD_OPTION_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"OPTION",3276,r,g,b,ot);
    draw_scaled_effect_square(0,0,8192,100,ot);
    draw_oriented_indicator(-100,selection*36-60+(selection==4?10:0),ot,4096,1,active_player);
    DD_OPTION_DRAW_SELECTED_BEFORE(selection, n, ot);
    for(n=0;n<5;n++) {
        if(n==selection) {
            DD_OPTION_DRAW_SELECTED_INLINE(n, labels, ot);
        } else {
            draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -60 : -50,n*36-60+(n==4?10:0),MENU_CAPTION(38+n, labels[n]),4096,0,ot,5);
        }
    }
    if(under_construction!=0) draw_scaled_text(-140,160,"NOW CONSTRUCTION",4096,0,ot,0);
}

void option_menu(void)
{
    short selection,construction,r,g,b;
    int i,buffer;
    construction=selection=OPTION_RANKINGS;
    cd_play(4);
    ginfo.cd_status=4;
    while(poll_game_continue()) {
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            construction=0;
            if(selection<OPTION_RANKINGS) selection=OPTION_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            construction=0;
            if(selection>=5) selection=OPTION_RANKINGS;
        } else if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case OPTION_RANKINGS: play_demo_sound_effect(33);ranking_menu();break;
            case OPTION_MEMORY_CARD:
                for(i=0;i<2;i++) {
                    buffer=GsGetActiveBuff();
                    GsSetWorkBase(packets[buffer]);
                    GsClearOt(0,0,&ordering_tables[buffer]);
                    draw_scaled_effect_square(0,0,8192,128,&ordering_tables[buffer]);
                    draw_scaled_text(DD_OPTION_BANNER_X,DD_OPTION_BANNER_Y,MENU_CAPTION(37, DD_OPTION_BANNER_TEXT),DD_OPTION_BANNER_SCALE,0,&ordering_tables[buffer],5);
                    draw_scaled_text(-100,-100,MENU_CAPTION(39, "MEMORY CARD"),4096,0,&ordering_tables[buffer],0);
                    compute_menu_cycling_rgb(&r,&g,&b);
                    draw_scaled_text_rgb(-256,-40,"OPTION",3276,r,g,b,&ordering_tables[buffer]);
                    draw_oriented_indicator(-90,-40,&ordering_tables[buffer],4096,1,active_player);
                    draw_scaled_text(-50,-40,MENU_CAPTION(43, "SAVE"),4915,0,&ordering_tables[buffer],4);
                    DD_OPTION_DRAW_SAVE_SHADOW(&ordering_tables[buffer]);
                    draw_scaled_text(-50,-4,MENU_CAPTION(44, "LOAD"),4096,0,&ordering_tables[buffer],5);
                    draw_scaled_text(-50,42,MENU_CAPTION(45, "EXIT"),4096,0,&ordering_tables[buffer],5);
                    draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
                    present_frame_with_black_clear(&ordering_tables[buffer]);
                }
                play_demo_sound_effect(33);
                refresh_persistent_data_and_gallery_unlocks();
                run_options_card_menu();
                refresh_persistent_data_and_gallery_unlocks();
                break;
            case OPTION_CONFIG: play_demo_sound_effect(33);config_menu();break;
            case OPTION_SOUND: play_demo_sound_effect(33);sound_menu();break;
            case OPTION_EXIT: play_demo_sound_effect(34);return;
            default: play_demo_sound_effect(35);construction=1;break;
            }
            if(first_player_holds_start_select()) break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);return;}
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_option_menu(selection,construction,&ordering_tables[buffer]);
        draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
    }
}

void ranking_menu(void)
{
 char text[24];
 int r,g,b;
 int buffer,i;
 int frame=0,page=0;
 while(poll_game_continue()) {
  if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
   play_demo_sound_effect(34);
   while(player_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {
    poll_game_continue();
    VSync(0);
   }
   break;
  }
  if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
   play_demo_sound_effect(33);
   page++;
   if(page>=3) page=0;
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  draw_scaled_effect_square(0,0,8192,100,&ordering_tables[buffer]);
  draw_scaled_text(-78,-160,MENU_CAPTION(38, "RANKING"),4096,0,&ordering_tables[buffer],5);
  compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
  draw_scaled_text_rgb(-256,-40,"OPTION",3276,r,g,b,&ordering_tables[buffer]);
  if(page==0) draw_scaled_text(-96,-120,MENU_CAPTION(46, "ENDLESS"),3072,0,&ordering_tables[buffer],0);
  else if(page==1) draw_scaled_text(-96,-120,MENU_CAPTION(47, "TIME LIMITED"),3072,0,&ordering_tables[buffer],1);
  else {
   draw_scaled_text(-96,-120,MENU_CAPTION(48, "CHAIN RANKING"),3072,0,&ordering_tables[buffer],2);
   draw_scaled_text(-96,60,MENU_CAPTION(49, "MCS RANKING"),3072,0,&ordering_tables[buffer],3);
  }
  if(page<2) {
   for(i=0;i<8;i++) {
    sprintf(text,"%2d",i+1);
    draw_scaled_text(-120,-80+i*30,text,3686,0,&ordering_tables[buffer],page);
    sprintf(text,"%2d %06d %s",i+1,display_state.records[page][i].score,display_state.records[page][i].name);
    draw_scaled_text(-120,-80+i*30,text,3686,0,&ordering_tables[buffer],5);
    if(page==0) {
     format_packed_result_grades(text,display_state.times[i]);
     set_font_color_and_transparency(0,128,0);
     draw_scaled_palette_font_glyph(224,-80+i*30,text[0],3276,&ordering_tables[buffer]);
     set_font_color_and_transparency(2,128,0);
     draw_scaled_palette_font_glyph(248,-80+i*30,text[1],3276,&ordering_tables[buffer]);
     set_font_color_and_transparency(3,128,0);
     draw_scaled_palette_font_glyph(272,-80+i*30,text[2],3276,&ordering_tables[buffer]);
    }
   }
   if(page==0) {
    sprintf(text,"       %2d %s",display_state.records[2][6].score,display_state.records[2][6].name);
    draw_scaled_text(-96,-60+i*30,MENU_CAPTION(50, "LEVEL"),3413,0,&ordering_tables[buffer],4);
    draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -94 : -120,-60+i*30,text,3686,0,&ordering_tables[buffer],5);
    draw_pulsing_notice(-120,180,&ordering_tables[buffer],2048,frame);
   }
  } else {
   draw_pulsing_notice(-120,100,&ordering_tables[buffer],2048,frame);
   for(i=0;i<6;i++) {
    if(i<3) {
     sprintf(text,"%2d",i+1);
     draw_scaled_text(-120,-80+i*30,text,3686,0,&ordering_tables[buffer],2);
     sprintf(text,"%2d%3d    %s",i+1,display_state.records[page][i].score,display_state.records[page][i].name);
     draw_scaled_text(-120,-80+i*30,text,3686,0,&ordering_tables[buffer],5);
     draw_scaled_text(-8,-75+i*30,MENU_CAPTION(9, "CHAIN"),2048,0,&ordering_tables[buffer],5);
    } else {
     sprintf(text,"%2d",i-2);
     draw_scaled_text(-120,10+i*30,text,3686,0,&ordering_tables[buffer],3);
     sprintf(text,"%2d %05d %s",i-2,display_state.records[page][i].score,display_state.records[page][i].name);
     draw_scaled_text(-120,10+i*30,text,3686,0,&ordering_tables[buffer],5);
    }
   }
  }
  draw_pulsing_notice(-120,-80,&ordering_tables[buffer],2048,frame);
  draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -200 : -256,DD_HAS_MULTI_LANGUAGE ? 230 : 140,MENU_CAPTION(23, "; NEXT"),3072,0,&ordering_tables[buffer],3);
  draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? 50 : -256,DD_HAS_MULTI_LANGUAGE ? 230 : 180,MENU_CAPTION(24, "< EXIT"),3072,0,&ordering_tables[buffer],3);
  draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
  frame+=2;
  present_frame_with_black_clear(&ordering_tables[buffer]);
 }
}

/* Three-page attract ranking display. */
void attract_ranking(void)
{
 char text[24];
 int r,g,b;
 int frame=0,page=0;
 int buffer,i;
 while(poll_game_continue()) {
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);break;}
  if(frame>1000) {
   frame=0;page++;
   if(page>=3) break;
  } else if(page==2 && frame>900) cd_fade(frame-900);
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  draw_scaled_effect_square(0,0,8192,100,&ordering_tables[buffer]);
  draw_scaled_text(-78,-160,MENU_CAPTION(38, "RANKING"),4096,0,&ordering_tables[buffer],5);
  compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
  if(page==0) draw_scaled_text(-52,-120,MENU_CAPTION(46, "ENDLESS"),3072,0,&ordering_tables[buffer],0);
  else if(page==1) draw_scaled_text(-104,-120,MENU_CAPTION(47, "TIME LIMITED"),3072,0,&ordering_tables[buffer],1);
  else {
   draw_scaled_text(-112,-120,MENU_CAPTION(48, "CHAIN RANKING"),3072,0,&ordering_tables[buffer],2);
   draw_scaled_text(-94,60,MENU_CAPTION(49, "MCS RANKING"),3072,0,&ordering_tables[buffer],3);
  }
  if(page<2) {
   for(i=0;i<8;i++) {
    sprintf(text,"%2d",i+1);
    draw_scaled_text(page==0?-180:-160,-80+i*30,text,3686,0,&ordering_tables[buffer],page);
    sprintf(text,"%2d %06d %s",i+1,display_state.records[page][i].score,display_state.records[page][i].name);
    draw_scaled_text(page==0?-180:-160,-80+i*30,text,3686,0,&ordering_tables[buffer],5);
    if(page==0) {
     format_packed_result_grades(text,display_state.times[i]);
     set_font_color_and_transparency(0,128,0);
     draw_scaled_palette_font_glyph(164,-80+i*30,text[0],3276,&ordering_tables[buffer]);
     set_font_color_and_transparency(2,128,0);
     draw_scaled_palette_font_glyph(188,-80+i*30,text[1],3276,&ordering_tables[buffer]);
     set_font_color_and_transparency(3,128,0);
     draw_scaled_palette_font_glyph(212,-80+i*30,text[2],3276,&ordering_tables[buffer]);
    }
   }
   if(page==0) {
    sprintf(text,"       %2d %s",display_state.records[2][6].score,display_state.records[2][6].name);
    draw_scaled_text(-156,-60+i*30,MENU_CAPTION(50, "LEVEL"),3413,0,&ordering_tables[buffer],4);
    draw_scaled_text(-180,-60+i*30,text,3686,0,&ordering_tables[buffer],5);
    draw_pulsing_notice(-180,180,&ordering_tables[buffer],2048,frame);
    draw_pulsing_notice(-180,-80,&ordering_tables[buffer],2048,frame);
   } else draw_pulsing_notice(-160,-80,&ordering_tables[buffer],2048,frame);
  } else {
   draw_pulsing_notice(-150,-80,&ordering_tables[buffer],2048,frame);
   draw_pulsing_notice(-150,100,&ordering_tables[buffer],2048,frame);
   for(i=0;i<6;i++) {
    if(i<3) {
     sprintf(text,"%2d",i+1);
     draw_scaled_text(-150,-80+i*30,text,3686,0,&ordering_tables[buffer],2);
     sprintf(text,"%2d%3d    %s",i+1,display_state.records[page][i].score,display_state.records[page][i].name);
     draw_scaled_text(-150,-80+i*30,text,3686,0,&ordering_tables[buffer],5);
     draw_scaled_text(-38,-75+i*30,MENU_CAPTION(9, "CHAIN"),2048,0,&ordering_tables[buffer],5);
    } else {
     sprintf(text,"%2d",i-2);
     draw_scaled_text(-150,10+i*30,text,3686,0,&ordering_tables[buffer],3);
     sprintf(text,"%2d %05d %s",i-2,display_state.records[page][i].score,display_state.records[page][i].name);
     draw_scaled_text(-150,10+i*30,text,3686,0,&ordering_tables[buffer],5);
    }
   }
  }
  frame+=2;
  present_frame_with_black_clear(&ordering_tables[buffer]);
 }
}

void draw_config_menu(short selection, short construction, int *digits, GsOT *ot)
{
    DD_CONFIG_DECL_LABELS();
    int r,g,b;
    short i,j;
    draw_scaled_effect_square(0,0,8192,100,ot);
    DD_CONFIG_DRAW_BANNER(selection, ot);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"OPTION",3276,r,g,b,ot);
    draw_scaled_text(-65,-100,MENU_CAPTION(40, "CONFIG"),4096,0,ot,0);
    draw_oriented_indicator(-100,selection*36-40+(selection==3?10:0)+(DD_HAS_MULTI_LANGUAGE && selection>=2?36:0),ot,4096,1,active_player);
    DD_CONFIG_DRAW_SELECTED_BEFORE(selection, i, ot);
    for(i=0;i<4;i++) {
        if(i==selection) {
            DD_CONFIG_DRAW_SELECTED_INLINE(i, labels, ot);
        } else {
            draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -60 : -50,i*36-40+(i==3?10:0)+(DD_HAS_MULTI_LANGUAGE && i>=2?36:0),MENU_CAPTION(51+i, labels[i]),4096,0,ot,5);
        }
        if(i==1) {
            if(display_state.speed>=SPEED_DEFAULT) draw_shaded_notice(DD_HAS_MULTI_LANGUAGE?0:110,i*36-(DD_HAS_MULTI_LANGUAGE?6:38),ot,3584,!DD_HAS_MULTI_LANGUAGE || i==selection ? 180 : 90);
            j=2;
            if(display_state.speed>=6*SPEED_STEP) do {
                draw_shaded_notice((j-1)*37+(DD_HAS_MULTI_LANGUAGE?0:110),i*36-(DD_HAS_MULTI_LANGUAGE?6:38),ot,3584,!DD_HAS_MULTI_LANGUAGE || i==selection ? 180 : 90);
                j++;
            } while(display_state.speed>=(j-1)*SPEED_STEP+SPEED_MIN);
            for(j=0;j<5;j++) {
                if(j==2 && (digits[0]>=3 || digits[1]>=3 || digits[2]>=3)) break;
                if(j==3 && (digits[0]>=2 || digits[1]>=2 || digits[2]>=2)) break;
                if(j==4 && (digits[0]>0 || digits[1]>0 || digits[2]>0)) break;
                draw_shaded_notice(j*37+(DD_HAS_MULTI_LANGUAGE?0:110),i*36-(DD_HAS_MULTI_LANGUAGE?6:38),ot,3584,24);
            }
        }
    }
    if(construction!=0) draw_scaled_text(-140,160,"NOW CONSTRUCTION",4096,0,ot,0);
}

void config_menu(void)
{
    short selected,construction;
    int i,best;
    int digits[3];
    int buffer;
    construction=selected=CONFIG_GALLERY;
    if(display_state.speed>=2*SPEED_MIN)
        display_state.speed/=2;
    for(best=i=0;i<8;i++)
        if(get_packed_result_grade_tier(display_state.times[i])>get_packed_result_grade_tier(display_state.times[best]))
            best=i;
    digits[0]=display_state.times[best]/100;
    digits[1]=(display_state.times[best]-digits[0]*100)/10;
    digits[2]=display_state.times[best]-digits[0]*100-digits[1]*10;
    while(poll_game_continue()) {
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            while(player_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {
                poll_game_continue();
                VSync(0);
            }
            break;
        }
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selected--;
            construction=0;
            if(selected<CONFIG_GALLERY) selected=CONFIG_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selected++;
            construction=0;
            if(selected>=4) selected=CONFIG_GALLERY;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selected) {
            case CONFIG_GALLERY: play_demo_sound_effect(33);run_gallery_menu();break;
            case CONFIG_SPEED: break;
            case CONFIG_SCREEN: play_demo_sound_effect(33);adjust_screen();break;
            case CONFIG_EXIT: play_demo_sound_effect(34);goto finish;
            default:play_demo_sound_effect(35);construction=1;break;
            }
            if(first_player_holds_start_select()) break;
        }
        if(player_pad_just_pressed(active_player,0x2000) && selected==CONFIG_SPEED && display_state.speed<SPEED_LIMIT) {
            if(display_state.speed==SPEED_MIN) display_state.speed=SPEED_DEFAULT;
            else if(display_state.speed==SPEED_DEFAULT) display_state.speed=6*SPEED_STEP;
            else if(display_state.speed==8*SPEED_STEP) display_state.speed=SPEED_LIMIT;
            else display_state.speed+=SPEED_STEP;
            display_state.speed=display_state.speed<SPEED_MIN?SPEED_MIN:display_state.speed>SPEED_LIMIT?SPEED_LIMIT:display_state.speed;
            if(display_state.speed>=(DD_VIDEO_PAL?6:7)*SPEED_STEP && (digits[0]>=3 || digits[1]>=3 || digits[2]>=3))
                display_state.speed=6*SPEED_STEP;
            else if(display_state.speed>=(DD_VIDEO_PAL?7:8)*SPEED_STEP && (digits[0]>=2 || digits[1]>=2 || digits[2]>=2))
                display_state.speed=7*SPEED_STEP;
            else if(display_state.speed>=SPEED_LIMIT && (digits[0]>0 || digits[1]>0 || digits[2]>0))
                display_state.speed=8*SPEED_STEP;
            else play_demo_sound_effect(32);
            display_state.speed=display_state.speed<SPEED_MIN?SPEED_MIN:display_state.speed>SPEED_LIMIT?SPEED_LIMIT:display_state.speed;
        } else if(player_pad_just_pressed(active_player,0x8000) && selected==CONFIG_SPEED && display_state.speed>SPEED_MIN) {
            play_demo_sound_effect(32);
            if(display_state.speed==SPEED_DEFAULT) display_state.speed=SPEED_MIN;
            else if(display_state.speed==6*SPEED_STEP) display_state.speed=SPEED_DEFAULT;
            else if(display_state.speed==SPEED_LIMIT) display_state.speed=8*SPEED_STEP;
            else display_state.speed-=SPEED_STEP;
            display_state.speed=display_state.speed<SPEED_MIN?SPEED_MIN:display_state.speed>SPEED_LIMIT?SPEED_LIMIT:display_state.speed;
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_config_menu(selected,construction,digits,&ordering_tables[buffer]);
        draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
    }
finish:;
}

/* Draw the sound test controls and either a combined balance slider or separate music and effects sliders. */
static void draw_sound_menu(short selected,GsOT *ot,int frame)
{
    DD_SOUND_DECL_LABELS();
    int r,g,b;
    short i;
    draw_scaled_effect_square(0,0,8192,100,ot);
    DD_SOUND_DRAW_BANNER(ot);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"OPTION",3276,r,g,b,ot);
    draw_scaled_text(-52,-100,MENU_CAPTION(41, "SOUND"),4096,0,ot,0);
    draw_oriented_indicator(-100,DD_SOUND_ROW(selected)+(selected==DD_SOUND_ROW_EXIT?10:0),ot,4096,1,active_player);
    if(!disk_type) draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -60 : -50,DD_SOUND_BGM_Y,MENU_CAPTION(55+DD_SOUND_ROW_BGM, labels[DD_SOUND_ROW_BGM]),4096,0,ot,7);
    for(i=0;i<DD_SOUND_MENU_COUNT;i++) {
        int selected_scale = 4915;
        if(i==DD_SOUND_ROW_SE) draw_scaled_text(50,DD_SOUND_BGM_Y,MENU_CAPTION(60, "NO "),2867,0,ot,!disk_type?7:5);
        if(i==DD_SOUND_ROW_EXIT) draw_scaled_text(50,DD_SOUND_SE_Y,MENU_CAPTION(60, "NO "),2867,0,ot,5);
        if(i==selected) {
            draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -60 : -50,DD_SOUND_ROW(i)+(i==DD_SOUND_ROW_EXIT?10:0),MENU_CAPTION(55+i, labels[i]),selected_scale,0,ot,4);
            draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -57 : -47,DD_SOUND_ROW(i)+(i==DD_SOUND_ROW_EXIT?13:3),MENU_CAPTION(55+i, labels[i]),selected_scale,0,ot,7);
            DD_SOUND_DRAW_SELECTED_SLIDER(i, frame, ot);
        } else draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -60 : -50,DD_SOUND_ROW(i)+(i==DD_SOUND_ROW_EXIT?10:0),MENU_CAPTION(55+i, labels[i]),4096,0,ot,5);
    }
    if(selected!=DD_SOUND_ROW_EXIT) draw_scaled_text(120,DD_SOUND_TEST_Y,MENU_CAPTION(63, "; TEST"),3276,0,ot,5);
    DD_SOUND_DRAW_SLIDERS_FOOTER(selected, i, ot);
}

/* Apply volume changes immediately, preview tracks and effects, and refresh CD audio availability after a disc status change. */
void sound_menu(void)
{
    int se=0;
    int track=ginfo.cd_status;
    short selected=SOUND_ROW_MUSIC_VOLUME;
    DD_SOUND_FRAME_TYPE frame=0;
    int status[2]={0,0};
    int buffer;
    for(;;) {
        ginfo.cd_status=track;
        if(!poll_game_continue()) break;
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            if(--selected<SOUND_ROW_MUSIC_VOLUME) selected=DD_SOUND_ROW_EXIT;
            if(!disk_type && selected==DD_SOUND_ROW_BGM) selected=DD_SOUND_ROW_BGM-1;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            if(++selected>=DD_SOUND_MENU_COUNT) selected=SOUND_ROW_MUSIC_VOLUME;
            if(!disk_type && selected==DD_SOUND_ROW_BGM) selected=DD_SOUND_ROW_SE;
        }
        if(player_input_has_all_buttons(active_player,0x2000)) {
            DD_SOUND_HANDLE_RIGHT(selected, frame, track, se);
        }
        if(player_input_has_all_buttons(active_player,0x8000)) {
            DD_SOUND_HANDLE_LEFT(selected, frame, track, se);
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            DD_SOUND_CONFIRM_SWITCH(selected, track, se);
        }
        DD_SOUND_HANDLE_DEFAULT(selected);
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            stop_all_spu_voices();play_demo_sound_effect(34);
            while(player_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {poll_game_continue();VSync(0);}
            goto finish;
        }
        if(selected==DD_SOUND_ROW_BGM && !disk_type) selected=DD_SOUND_ROW_SE;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_sound_menu(selected,&ordering_tables[buffer],frame);
        if(!disk_type)
            draw_scaled_number(100,DD_SOUND_BGM_Y,0,2,&ordering_tables[buffer],7,0x1000);
        else
            draw_scaled_number(100,DD_SOUND_BGM_Y,track,2,&ordering_tables[buffer],selected==DD_SOUND_ROW_BGM?3:6,0x1000);
        draw_scaled_number(100,DD_SOUND_SE_Y,se,2,&ordering_tables[buffer],selected==DD_SOUND_ROW_SE?3:6,0x1000);
        draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        frame++;
        status[0]=cd_status();
        if(!status[0] && status[1]==1) {
            toc_count=cd_check_toc();
            if(disk_type && toc_count) cd_set_da();
        }
        if(status[0]!=2) status[1]=status[0];
    }
    stop_all_spu_voices();
finish:;
}

/* Preview the bounded display origin on the board, reset it on Select, and restore the previous camera on exit. */
void adjust_screen(void)
{
    struct RESOURCE_CAMERA old=player_config->camera;
    int frame,buffer,i,j;
    init_resource_view();
    frame=0;
    player_config->kind=0;
    load_full_board_texture(player_config->width,player_config->depth);
    while(poll_game_continue()) {
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_input_has_all_buttons(active_player,0x1000))
            display_state.height--;
        else if(player_input_has_all_buttons(active_player,0x4000))
            display_state.height++;
        if(player_input_has_all_buttons(active_player,0x8000))
            display_state.width--;
        else if(player_input_has_all_buttons(active_player,0x2000))
            display_state.width++;
        if(player_pad_just_pressed(active_player,0x100)) {
            play_demo_sound_effect(32);
            display_state.width=320;
            display_state.height=240;
        }
        display_state.width=display_state.width<280?280:
            display_state.width>360?360:display_state.width;
        display_state.height=display_state.height<200?200:
            display_state.height>280?280:display_state.height;
        GsSetOrign(display_state.width,display_state.height);
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        for(i=0;i<player_config->depth;i++)
            for(j=0;j<player_config->width;j++)
                GsSortPoly(&board_squares[i][j].surface.large,&ordering_tables[buffer],board_squares[i][j].depth);
        GsSortPoly(&effect_wall_textures[0],&ordering_tables[buffer],ot_limit+1);
        GsSortPoly(&effect_wall_textures[1],&ordering_tables[buffer],ot_limit+1);
        (*player_config->draw_overlay)(&ordering_tables[buffer]);
        draw_flashing_direction_highlights(0,0,0x1000,2,&ordering_tables[buffer],frame++,active_player);
        draw_scaled_text(-154,-85,MENU_CAPTION(65, "ADJUST SCREEN"),0x1000,0,&ordering_tables[buffer],active_player);
        draw_scaled_text(-118,75,"SELECT",0xccc,0,&ordering_tables[buffer],4);
        draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? 27 : -118,75,MENU_CAPTION(66, "       DEFAULT"),0xccc,0,&ordering_tables[buffer],5);
        draw_scaled_text(-118,120,MENU_CAPTION(67, "     < EXIT"),0xccc,0,&ordering_tables[buffer],5);
        draw_scaled_text(-116,77,"SELECT",0xccc,0,&ordering_tables[buffer],7);
        draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? 29 : -116,77,MENU_CAPTION(66, "       DEFAULT"),0xccc,0,&ordering_tables[buffer],7);
        draw_scaled_text(-116,122,MENU_CAPTION(67, "     < EXIT"),0xccc,0,&ordering_tables[buffer],7);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0,0,0,&ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
    player_config->camera=old;
    set_menu_camera_front_view();
}
