/* Manual menu: the manual entry list and its rules, game-mode, technique and tips pages, each a controller after its draw pass. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include <stdio.h>
#include <string.h>
#include "dd/font.h"
#include "dd/state.h"
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/dice.h"
#include "dd/tim_slots.h"
#include "dd/cd_api.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/resource.h"
#include "dd/sound.h"

#if DD_HAS_MULTI_LANGUAGE
#define DD_MANUAL_DECL_LABELS(a, b, c, d, e, f) typedef int dd_manual_no_labels_t
#define DD_MANUAL_DRAW_SELECTED_BEFORE(sel, n, ot) \
    (n) = (sel); \
    draw_scaled_text(-50, (n)*36-70+((n)==5?10:0), menu_text[(n)], 4915, 0, (ot), 4); \
    draw_scaled_text(-47, (n)*36-70+((n)==5?13:3), menu_text[(n)], 4915, 0, (ot), 7)
#define DD_MANUAL_DRAW_SELECTED_INLINE(n, labels, ot)
#define DD_RULES_DRAW_SELECTED_ITEM(i, num, labels, ot) \
    if ((unsigned)strlen(menu_text[6+(i)]) >= 14) { \
        draw_stretched_text(-50, (i)*36-60, menu_text[6+(i)], 4096, 4915, 0, (ot), 4); \
        draw_stretched_text(-47, (i)*36-57, menu_text[6+(i)], 4096, 4915, 0, (ot), 7); \
    } else if ((unsigned)strlen(menu_text[6+(i)]) >= 13) { \
        draw_stretched_text(-50, (i)*36-60, menu_text[6+(i)], 4505, 4915, 0, (ot), 4); \
        draw_stretched_text(-47, (i)*36-57, menu_text[6+(i)], 4505, 4915, 0, (ot), 7); \
    } else { \
        draw_scaled_text(-50, (i)*36-60, menu_text[6+(i)], 4915, 0, (ot), 4); \
        draw_scaled_text(-47, (i)*36-57, menu_text[6+(i)], 4915, 0, (ot), 7); \
    }
#define DD_RULES_DRAW_ITEM_NUMBER(i, num, ot)
#else
#define DD_MANUAL_DECL_LABELS(a, b, c, d, e, f) char labels[6][16] = { (a), (b), (c), (d), (e), (f) }
#define DD_MANUAL_DRAW_SELECTED_BEFORE(sel, n, ot)
#define DD_MANUAL_DRAW_SELECTED_INLINE(n, labels, ot) \
    draw_scaled_text(-50, (n)*36-70+((n)==5?10:0), (labels)[(n)], 4915, 0, (ot), 4); \
    draw_scaled_text(-47, (n)*36-70+((n)==5?13:3), (labels)[(n)], 4915, 0, (ot), 7)
#define DD_RULES_DRAW_SELECTED_ITEM(i, num, labels, ot) \
    draw_scaled_text(-50, (i)*36-60+((i)==5?10:0), (num), 4915, 0, (ot), 4); \
    draw_scaled_text(-47, (i)*36-60+((i)==5?13:3), (num), 4915, 0, (ot), 7); \
    draw_scaled_text(2, (i)*36-60+((i)==5?10:0), (labels)[(i)], 4915, 0, (ot), 4); \
    draw_scaled_text(5, (i)*36-60+((i)==5?13:3), (labels)[(i)], 4915, 0, (ot), 7)
#define DD_RULES_DRAW_ITEM_NUMBER(i, num, ot) \
    draw_scaled_text(-50, (i)*36-60+((i)==5?10:0), (num), 4096, 0, (ot), 5)
#endif

void draw_manual_menu(short selection, short under_construction, GsOT *ot)
{
    DD_MANUAL_DECL_LABELS("RULES","GAME MODE",DD_LABEL_TECHNIQUES,"TIPS",DD_LABEL_CREDITS,"EXIT");
    int r,g,b;
    short n;
    draw_scaled_effect_square(0,0,8192,128,ot);
    draw_scaled_text(DD_MANUAL_BANNER_X,DD_MANUAL_BANNER_Y,MENU_CAPTION(37, DD_MANUAL_BANNER_TEXT),DD_MANUAL_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"MANUAL",3276,r,g,b,ot);
    draw_oriented_indicator(-100,selection*36-70+(selection==5?10:0),ot,4096,1,active_player);
    DD_MANUAL_DRAW_SELECTED_BEFORE(selection, n, ot);
    for(n=0;n<6;n++) {
        if(n==selection) {
            DD_MANUAL_DRAW_SELECTED_INLINE(n, labels, ot);
        } else {
            draw_scaled_text(-50,n*36-70+(n==5?10:0),MENU_CAPTION(n, labels[n]),4096,0,ot,5);
        }
    }
    if(under_construction!=0) draw_scaled_text(-180,170,"NOW CONSTRUCTION",4096,0,ot,0);
}

int manual_menu(void)
{
    struct PLAYER_CONFIG saved_config;
    struct DISPLAY_STATE saved_display;
    short selection=MANUAL_RULES,under_construction=0;
    int result=0,buffer;
    saved_display=display_state;
    cd_play(3);
    init_tutorial_panel();
    for(;;) {
        if(!poll_game_continue()){result=2;break;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            under_construction=0;
            if(selection<MANUAL_RULES)selection=MANUAL_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            under_construction=0;
            if(selection>MANUAL_EXIT)selection=MANUAL_RULES;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case MANUAL_RULES:play_demo_sound_effect(33);result=rules_menu();break;
            case MANUAL_GAME_MODES:play_demo_sound_effect(33);result=game_mode_menu();break;
            case MANUAL_TECHNIQUES:play_demo_sound_effect(33);result=technique_menu();break;
            case MANUAL_TIPS:
                play_demo_sound_effect(33);
                saved_config=mode_configs[0];
                reset_mode_preset(GAME_MODE_TRIAL);
                result=tips_menu();
                mode_configs[0]=saved_config;
                break;
            case MANUAL_CREDITS:
                play_demo_sound_effect(33);
                run_staff_roll();
                if(first_player_holds_start_select())result=2;
                cd_play(3);
                break;
            case MANUAL_EXIT:
                play_demo_sound_effect(34);
                display_state=saved_display;
                load_tim((u_long *)TIM_PSY_ADDR);
                return 0;
            }
            set_menu_camera_front_view();
            update_resource_lights();
            set_player_flags(0x80000000,1);
        }
        if(result==2)break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_menu_faces_and_advance_color(4,&ordering_tables[buffer],buffer);
        draw_manual_menu(selection,under_construction,&ordering_tables[buffer]);
        present_frame_with_black_clear(&ordering_tables[buffer]);
    }
    display_state=saved_display;
    load_tim((u_long *)TIM_PSY_ADDR);
    return result;
}

static int draw_rules_menu(selection,ot,frame)
short selection;
GsOT *ot;
int frame;
{
    DD_MANUAL_DECL_LABELS("OPERATION","SCORE",DD_LABEL_FLOOR,"CHAIN","HAPPY ONE","EXIT");
    char number[16];
    int r,g,b;
    short i;
    draw_scaled_effect_square(0,0,8192,128,ot);
    draw_scaled_text(DD_MANUAL_BANNER_X,DD_MANUAL_BANNER_Y,MENU_CAPTION(37, DD_MANUAL_BANNER_TEXT),DD_MANUAL_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"MANUAL",3276,r,g,b,ot);
    draw_scaled_text(-62,-110,MENU_CAPTION(0, "RULES"),4915,0,ot,3);
    draw_scaled_text(-59,-107,MENU_CAPTION(0, "RULES"),4915,0,ot,7);
    draw_oriented_indicator(-100,selection*36-60+(selection==5?10:0),ot,4096,1,active_player);
    for(i=0;i<6;i++) {
        if(i==selection) {
            if(i==5) {
                draw_scaled_text(-50,i*36-60+(i==5?10:0),MENU_CAPTION(6+i, labels[i]),4915,0,ot,4);
                draw_scaled_text(-47,i*36-60+(i==5?13:3),MENU_CAPTION(6+i, labels[i]),4915,0,ot,7);
            } else {
                sprintf(number,"%d",i+1);
                DD_RULES_DRAW_SELECTED_ITEM(i, number, labels, ot);
            }
        } else {
            if(i==5) {
                draw_scaled_text(-50,i*36-60+(i==5?10:0),MENU_CAPTION(6+i, labels[i]),4096,0,ot,5);
            } else {
                sprintf(number,"%d",i+1);
                DD_RULES_DRAW_ITEM_NUMBER(i, number, ot);
                draw_scaled_text(DD_HAS_MULTI_LANGUAGE ? -50 : 2,i*36-60+(i==5?10:0),MENU_CAPTION(6+i, labels[i]),4096,0,ot,5);
            }
        }
    }
    for(i=0;i<5;i++) {
        if(player_values[i]) draw_pulsing_notice(-76,i*36-60,ot,2048,frame+i*8);
    }
}

/* Run the five-lesson rules submenu, chaining completed tutorials in sequence. */
int rules_menu(void)
{
    short selection=RULES_CONTROLS;
    int result=0,frame=0,buffer;
    struct PLAYER_CONFIG saved;
    reset_display_state();
    for(;;) {
        if(!poll_game_continue()){result=2;break;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            if(selection<RULES_CONTROLS)selection=RULES_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            if(selection>RULES_EXIT)selection=RULES_CONTROLS;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case RULES_CONTROLS:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_selected_manual_tutorial(LESSON_CONTROLS);
                selection=RULES_CONTROLS;
                if(result==-1)player_values[0]=1;
                if(!result) {
                    player_values[0]=1;
                    result=run_selected_manual_tutorial(LESSON_SCORE);
                    selection=RULES_SCORE;
                    if(result==-1)player_values[1]=1;
                    if(!result) {
                        player_values[1]=1;
                        result=run_selected_manual_tutorial(LESSON_FLOOR);
                        selection=RULES_FLOOR;
                        if(result==-1)player_values[2]=1;
                        if(!result) {
                            player_values[2]=1;
                            result=run_selected_manual_tutorial(LESSON_CHAIN);
                            selection=RULES_CHAIN;
                            if(result==-1)player_values[3]=1;
                            if(!result) {
                                player_values[3]=1;
                                result=run_selected_manual_tutorial(LESSON_HAPPY_ONE);
                                if(result==-1 || result==0) {
                                    player_values[4]=1;
                                    selection=RULES_EXIT;
                                } else selection=RULES_HAPPY_ONE;
                            }
                        }
                    }
                }
                mode_configs[0]=saved;
                break;
            case RULES_SCORE:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_selected_manual_tutorial(LESSON_SCORE);
                selection=RULES_SCORE;
                if(result==-1)player_values[1]=1;
                if(!result) {
                    player_values[1]=1;
                    result=run_selected_manual_tutorial(LESSON_FLOOR);
                    selection=RULES_FLOOR;
                    if(result==-1)player_values[2]=1;
                    if(!result) {
                        player_values[2]=1;
                        result=run_selected_manual_tutorial(LESSON_CHAIN);
                        selection=RULES_CHAIN;
                        if(result==-1)player_values[3]=1;
                        if(!result) {
                            player_values[3]=1;
                            result=run_selected_manual_tutorial(LESSON_HAPPY_ONE);
                            if(result==-1 || result==0) {
                                player_values[4]=1;
                                selection=RULES_EXIT;
                            } else selection=RULES_HAPPY_ONE;
                        }
                    }
                }
                mode_configs[0]=saved;
                break;
            case RULES_FLOOR:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_selected_manual_tutorial(LESSON_FLOOR);
                selection=RULES_FLOOR;
                if(result==-1)player_values[2]=1;
                if(!result) {
                    player_values[2]=1;
                    result=run_selected_manual_tutorial(LESSON_CHAIN);
                    selection=RULES_CHAIN;
                    if(result==-1)player_values[3]=1;
                    if(!result) {
                        player_values[3]=1;
                        result=run_selected_manual_tutorial(LESSON_HAPPY_ONE);
                        if(result==-1 || result==0) {
                            player_values[4]=1;
                            selection=RULES_EXIT;
                        } else selection=RULES_HAPPY_ONE;
                    }
                }
                mode_configs[0]=saved;
                break;
            case RULES_CHAIN:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_selected_manual_tutorial(LESSON_CHAIN);
                selection=RULES_CHAIN;
                if(result==-1)player_values[3]=1;
                if(!result) {
                    player_values[3]=1;
                    result=run_selected_manual_tutorial(LESSON_HAPPY_ONE);
                    if(result==-1 || result==0) {
                        player_values[4]=1;
                        selection=RULES_EXIT;
                    } else selection=RULES_HAPPY_ONE;
                }
                mode_configs[0]=saved;
                break;
            case RULES_HAPPY_ONE:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_selected_manual_tutorial(LESSON_HAPPY_ONE);
                if(result==-1 || result==0) {
                    player_values[4]=1;
                    selection=RULES_EXIT;
                } else selection=RULES_HAPPY_ONE;
                mode_configs[0]=saved;
                break;
            case RULES_EXIT:play_demo_sound_effect(34);return 1;
            default:play_demo_sound_effect(35);break;
            }
            set_menu_camera_front_view();
            update_resource_lights();
            set_player_flags(0x80000000,1);
        }
        if(result==2)break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_rules_menu(selection,&ordering_tables[buffer],frame);
        draw_menu_faces_and_advance_color(4,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        frame++;
    }
    return result;
}

static int draw_game_mode_menu(short selection, GsOT *ot, int frame)
{
#if !DD_HAS_MULTI_LANGUAGE
    char labels[5][16] = {"TRIAL","BATTLE","WARS","PUZZLE","EXIT"};
#endif
    int r,g,b;
    short i;
    draw_scaled_effect_square(0,0,8192,128,ot);
    draw_scaled_text(DD_MANUAL_BANNER_X,DD_MANUAL_BANNER_Y,MENU_CAPTION(37, DD_MANUAL_BANNER_TEXT),DD_MANUAL_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"MANUAL",3276,r,g,b,ot);
    draw_scaled_text(-125,-110,MENU_CAPTION(1, "GAME MODE"),4915,0,ot,3);
    draw_scaled_text(-122,-107,MENU_CAPTION(1, "GAME MODE"),4915,0,ot,7);
    draw_oriented_indicator(-100,selection*36-50+(selection==4?10:0),ot,4096,1,active_player);
    for(i=0;i<5;i++) {
        if(i==selection) {
            draw_scaled_text(-50,i*36-50+(i==4?10:0),MENU_CAPTION(12+i, labels[i]),4915,0,ot,4);
            draw_scaled_text(-47,i*36-50+(i==4?13:3),MENU_CAPTION(12+i, labels[i]),4915,0,ot,7);
        } else {
            draw_scaled_text(-50,i*36-50+(i==4?10:0),MENU_CAPTION(12+i, labels[i]),4096,0,ot,5);
        }
    }
    for(i=0;i<4;i++) {
        if(player_values[i+5]) draw_pulsing_notice(-76,i*36-50,ot,2048,frame+i*8);
    }
}

int game_mode_menu(void)
{
    int frame=0;
    short selection=MANUAL_MODE_TRIAL;
    int result=0,buffer;
    struct PLAYER_CONFIG saved;
    reset_display_state();
    for(;;) {
        if(!poll_game_continue()){result=2;break;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            if(selection<MANUAL_MODE_TRIAL)selection=MANUAL_MODE_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            if(selection>MANUAL_MODE_EXIT)selection=MANUAL_MODE_TRIAL;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case MANUAL_MODE_TRIAL:
                play_demo_sound_effect(25);
                saved=mode_configs[0];
                reset_mode_preset(GAME_MODE_TRIAL);
                result=run_manual_mode_demo(GAME_MODE_TRIAL);
                if(!result)player_values[5]=1;
                mode_configs[0]=saved;
                break;
            case MANUAL_MODE_BATTLE:
                play_demo_sound_effect(26);
                saved=mode_configs[1];
                reset_mode_preset(GAME_MODE_BATTLE);
                result=run_manual_mode_demo(GAME_MODE_BATTLE);
                if(!result)player_values[6]=1;
                mode_configs[1]=saved;
                break;
            case MANUAL_MODE_WARS:
                play_demo_sound_effect(27);
                saved=mode_configs[2];
                reset_mode_preset(GAME_MODE_WARS);
                result=run_manual_mode_demo(GAME_MODE_WARS);
                if(!result)player_values[7]=1;
                mode_configs[2]=saved;
                break;
            case MANUAL_MODE_PUZZLE:
                play_demo_sound_effect(28);
                saved=mode_configs[3];
                reset_mode_preset(GAME_MODE_PUZZLE);
                result=run_manual_mode_demo(GAME_MODE_PUZZLE);
                if(!result)player_values[8]=1;
                mode_configs[3]=saved;
                break;
            case MANUAL_MODE_EXIT:play_demo_sound_effect(34);return 1;
            default:play_demo_sound_effect(35);break;
            }
            set_menu_camera_front_view();
            update_resource_lights();
            set_player_flags(0x80000000,1);
        }
        if(result==2)break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_game_mode_menu(selection,&ordering_tables[buffer],frame);
        draw_menu_faces_and_advance_color(4,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        frame++;
    }
    return result;
}

static int draw_technique_menu(short selection, GsOT *ot, int frame)
{
#if !DD_HAS_MULTI_LANGUAGE
    char labels[3][16] = {"SEVEN","SLIDE","EXIT"};
#endif
    int r,g,b;
    short i;
    draw_scaled_effect_square(0,0,8192,128,ot);
    draw_scaled_text(DD_MANUAL_BANNER_X,DD_MANUAL_BANNER_Y,MENU_CAPTION(37, DD_MANUAL_BANNER_TEXT),DD_MANUAL_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"MANUAL",3276,r,g,b,ot);
    draw_scaled_text(-109,-110,MENU_CAPTION(2, DD_LABEL_TECHNIQUES),4915,0,ot,3);
    draw_scaled_text(-106,-107,MENU_CAPTION(2, DD_LABEL_TECHNIQUES),4915,0,ot,7);
    draw_oriented_indicator(-100,selection*36-40+(selection==2?10:0),ot,4096,1,active_player);
    for(i=0;i<3;i++) {
        if(i==selection) {
            draw_scaled_text(-50,i*36-40+(i==2?10:0),MENU_CAPTION(17+i, labels[i]),4915,0,ot,4);
            draw_scaled_text(-47,i*36-40+(i==2?13:3),MENU_CAPTION(17+i, labels[i]),4915,0,ot,7);
        } else {
            draw_scaled_text(-50,i*36-40+(i==2?10:0),MENU_CAPTION(17+i, labels[i]),4096,0,ot,5);
        }
    }
    for(i=0;i<2;i++) {
        if(player_values[i+9]) draw_pulsing_notice(-76,i*36-40,ot,2048,frame+i*8);
    }
}

int technique_menu(void)
{
    int frame=0;
    short selection=TECHNIQUE_OPPOSITE_FACES;
    int result=0,buffer;
    struct PLAYER_CONFIG saved;
    reset_display_state();
    for(;;) {
        if(!poll_game_continue()){result=2;break;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            if(selection<TECHNIQUE_OPPOSITE_FACES)selection=TECHNIQUE_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            if(selection>TECHNIQUE_EXIT)selection=TECHNIQUE_OPPOSITE_FACES;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case TECHNIQUE_OPPOSITE_FACES:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=show_dice_examples(EXAMPLE_OPPOSITE_FACES);
                if(!result)player_values[9]=1;
                mode_configs[0]=saved;
                break;
            case TECHNIQUE_SLIDE:
                play_demo_sound_effect(33);
                saved=mode_configs[0];
                reset_display_state();
                reset_mode_preset(GAME_MODE_TRIAL);
                result=show_dice_examples(EXAMPLE_SLIDE);
                if(!result)player_values[10]=1;
                mode_configs[0]=saved;
                break;
            case TECHNIQUE_EXIT:play_demo_sound_effect(34);return 1;
            default:play_demo_sound_effect(35);break;
            }
            set_menu_camera_front_view();
            update_resource_lights();
            set_player_flags(0x80000000,1);
        }
        if(result==2)break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_technique_menu(selection,&ordering_tables[buffer],frame);
        draw_menu_faces_and_advance_color(4,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        frame++;
    }
    return result;
}

static int draw_tips_menu(short selection, GsOT *ot, int frame)
{
#if !DD_HAS_MULTI_LANGUAGE
    char labels[3][16] = {"DICE","KEY","EXIT"};
#endif
    int r,g,b;
    short i;
    draw_scaled_effect_square(0,0,8192,128,ot);
    draw_scaled_text(DD_MANUAL_BANNER_X,DD_MANUAL_BANNER_Y,MENU_CAPTION(37, DD_MANUAL_BANNER_TEXT),DD_MANUAL_BANNER_SCALE,0,ot,5);
    compute_menu_cycling_rgb((short *)&r,(short *)&g,(short *)&b);
    draw_scaled_text_rgb(-256,-40,"MANUAL",3276,r,g,b,ot);
    draw_scaled_text(-47,-110,MENU_CAPTION(3, "TIPS"),4915,0,ot,3);
    draw_scaled_text(-44,-107,MENU_CAPTION(3, "TIPS"),4915,0,ot,7);
    draw_oriented_indicator(-100,selection*36-40+(selection==2?10:0),ot,4096,1,active_player);
    for(i=0;i<3;i++) {
        if(i==selection) {
            draw_scaled_text(-50,i*36-40+(i==2?10:0),MENU_CAPTION(20+i, labels[i]),4915,0,ot,4);
            draw_scaled_text(-47,i*36-40+(i==2?13:3),MENU_CAPTION(20+i, labels[i]),4915,0,ot,7);
        } else {
            draw_scaled_text(-50,i*36-40+(i==2?10:0),MENU_CAPTION(20+i, labels[i]),4096,0,ot,5);
        }
    }
    for(i=0;i<2;i++) {
        if(player_values[i+11]) draw_pulsing_notice(-76,i*36-40,ot,2048,frame+i*8);
    }
}

int tips_menu(void)
{
    int frame=0;
    short selection=TIPS_DICE;
    int result=0,buffer;
    struct PLAYER_CONFIG saved;
    reset_display_state();
    for(;;) {
        if(!poll_game_continue()){result=2;break;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selection--;
            if(selection<TIPS_DICE)selection=TIPS_EXIT;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selection++;
            if(selection>TIPS_EXIT)selection=TIPS_DICE;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selection) {
            case TIPS_DICE:
                play_demo_sound_effect(33);
                result=show_manual(0);
                player_values[11]=1;
                break;
            case TIPS_KEY:
                play_demo_sound_effect(33);
                result=show_manual(1);
                player_values[12]=1;
                break;
            case TIPS_EXIT:play_demo_sound_effect(34);return 1;
            default:play_demo_sound_effect(35);break;
            }
            set_menu_camera_front_view();
            update_resource_lights();
            set_player_flags(0x80000000,1);
        }
        if(result==2)break;
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_tips_menu(selection,&ordering_tables[buffer],frame);
        draw_menu_faces_and_advance_color(4,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        frame++;
    }
    return result;
}
