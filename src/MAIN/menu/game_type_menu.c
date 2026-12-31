/* Game-type menu matrices, selection and labels. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/controls.h"
#include "dd/font.h"
#include <string.h>
#include <sys/types.h>
#include <libetc.h>
#include <stdio.h>
#include "dd/state.h"
#include "dd/resource.h"
#include "dd/game_state.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/demo.h"

#if DD_HAS_MIDPOINT_TEXT
#define DD_GTYPE_DECL_TEXT() typedef int dd_gtype_no_text_t
#define DD_GTYPE_PREP_SELECT(text) ((void)0)
#define DD_GTYPE_DRAW_SELECT(text, x, y, ot, player) \
    if ((unsigned)strlen(MENU_CAPTION(103, "")) < 8) \
        draw_scaled_text((x),(y),MENU_CAPTION(103, ""),3276,0,(ot),(player)); \
    else if ((unsigned)strlen(MENU_CAPTION(103, "")) < 10) \
        draw_stretched_text((x),(y),MENU_CAPTION(103, ""),2184,3276,0,(ot),(player)); \
    else \
        draw_stretched_text((x),(y),MENU_CAPTION(103, ""),1638,3276,0,(ot),(player))
#define DD_GTYPE_DECL_SCALE() short scale
#define DD_GTYPE_SET_SCALE_SELECTED(sel, labels, scale) \
    (scale) = 2867; \
    if ((unsigned)strlen(MENU_CAPTION(68+(sel), (labels)[(sel)])) > 12) (scale) = 2606
#define DD_GTYPE_SET_SCALE_ITEM(idx, labels, scale) \
    if ((unsigned)strlen(MENU_CAPTION(68+(idx), (labels)[(idx)])) > 12) (scale) = 2606; \
    else (scale) = 2867
#define DD_GTYPE_DRAW_OPTION(x, y, text, scale, ot, color) \
    draw_stretched_text((x),(y),(text),(scale),2867,0,(ot),(color))
#else
#define DD_GTYPE_DECL_TEXT() char text[16]
#define DD_GTYPE_PREP_SELECT(text) sprintf((text),MENU_CAPTION(103, resource_player_select_label))
#define DD_GTYPE_DRAW_SELECT(text, x, y, ot, player) \
    draw_scaled_text((x),(y),(text),3276,0,(ot),(player))
#define DD_GTYPE_DECL_SCALE() typedef int dd_gtype_no_scale_t
#define DD_GTYPE_SET_SCALE_SELECTED(sel, labels, scale) ((void)0)
#define DD_GTYPE_SET_SCALE_ITEM(idx, labels, scale) ((void)0)
#define DD_GTYPE_DRAW_OPTION(x, y, text, scale, ot, color) \
    draw_scaled_text((x),(y),(text),2867,0,(ot),(color))
#endif

#if !DD_HAS_MULTI_LANGUAGE
#define DD_GTYPE_DECL_LABELS() char labels[4][16]={"ENDLESS","TIME LIMITED","EXHIBITION","EXIT"}
#else
#define DD_GTYPE_DECL_LABELS() typedef int dd_gtype_no_labels_t
#endif

short game_type_menu_init_flag = 1;

/* Refresh the world and each configured player's local-to-screen matrix for the menu scene. */
void update_menu_world_and_player_screen_matrices(void)
{
    int i;
    GsGetLs(&resource_world,&world_matrix);
    update_order_table_near_limit();
    update_order_table_far_limit();
    for(i=0;i<player_config->player_count;i++)
        GsGetLs(players[i].object.coord2,&players[i].screen);
    update_hud_projection();
}

/* Selections 0-3 are Endless, Time Limited, Exhibition and Exit. Exhibition requires both pads; confirming a game returns 1, while Exit or Cancel returns 0. */
int run_game_type_menu(struct RESOURCE_CAMERA *camera)
{
    short selected=player_config->kind;
    int frame,enabled,buffer,first,last;
    GsOT *ot,*footer_ot;
    DD_GTYPE_DECL_TEXT();
    set_resource_camera(-375,1650,player_config->width*530,424,player_config->depth*530,8480,&player_config->camera);
    frame=0;
    update_menu_world_and_player_screen_matrices();
    enabled=is_player_pad_connected(0)&is_player_pad_connected(1);
    if(!enabled && player_config->kind==2) {
        player_config->kind=0;
        demo_init_game_round(0);
        ginfo.stage--;
        selected=TRIAL_MENU_ENDLESS;
    }
    for(;;) {
        GAMESTATE *state=&ginfo;
        u_long ot_base=(u_long)ordering_tables;
        u_long tag_base;
        if(!poll_game_continue()) break;
        if(system_request==3) {system_request=0;break;}
        enabled=is_player_pad_connected(0)&is_player_pad_connected(1);
        if(!is_player_pad_connected(0) && !is_player_pad_connected(1)) {
            selected=TRIAL_MENU_EXIT;
            active_player=0;
            player_config->kind=0;
        } else if(!enabled) {
            if(!is_player_pad_connected(active_player)) {
                active_player=!active_player;
                demo_init_game_round(0);
                state->stage--;
            }
            if(selected==TRIAL_MENU_EXHIBITION) {
                player_config->kind=0;
                demo_init_game_round(0);
                state->stage--;
                selected=TRIAL_MENU_ENDLESS;
            }
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);return 0;}
        if(player_pad_just_pressed(active_player,0x1000)) {
            play_demo_sound_effect(31);
            selected--;
            if(selected<TRIAL_MENU_ENDLESS) selected=TRIAL_MENU_EXIT;
            if(selected<TRIAL_MENU_EXIT) player_config->kind=selected;
            else player_config->kind=0;
            if(!enabled) {
                if(!is_player_pad_connected(active_player)) active_player=!active_player;
                if(selected==TRIAL_MENU_EXHIBITION) {selected=TRIAL_MENU_TIME_LIMIT;player_config->kind=1;}
            }
            demo_init_game_round(0);state->stage--;
        } else if(player_pad_just_pressed(active_player,0x4000)) {
            play_demo_sound_effect(31);
            selected++;
            if(selected>TRIAL_MENU_EXIT) selected=TRIAL_MENU_ENDLESS;
            if(selected<TRIAL_MENU_EXIT) player_config->kind=selected;
            else player_config->kind=0;
            if(!enabled) {
                if(!is_player_pad_connected(active_player)) active_player=!active_player;
                if(selected==TRIAL_MENU_EXHIBITION) {selected=TRIAL_MENU_EXIT;player_config->kind=0;}
            }
            demo_init_game_round(0);state->stage--;
        }
        set_actor_animation_scale(player_config->offset,20,4096);
        set_actor_animation_scale(player_config->offset+1,20,4096);
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            switch(selected) {
            case TRIAL_MENU_ENDLESS:play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_TIME_LIMIT:player_config->kind=selected;play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_EXHIBITION:player_config->kind=selected;play_demo_sound_effect(33);return 1;
            case TRIAL_MENU_EXIT:play_demo_sound_effect(34);return 0;
            }
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot=(GsOT *)(buffer*sizeof(GsOT)+ot_base);
        GsClearOt(0,0,ot);
        set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,424,player_config->depth*530,8480,&player_config->camera);
        draw_game_type_menu_options(selected,ot);
        if(selected!=TRIAL_MENU_EXIT) sort_player_models_at_fixed_depth(ot,buffer);
        render_filtered_active_dice(ot);
        if(selected==TRIAL_MENU_TIME_LIMIT) {
            if(active_player==0) {draw_upper_hud_label(90 - (DD_HAS_MIDPOINT_TEXT ? ((unsigned)strlen(MENU_CAPTION(90, resource_time_label))-4)*6 : 0),MENU_CAPTION(90, resource_time_label),ot,5);draw_hud_time_to_ot(112,ot);}
            if(active_player==1) {draw_upper_hud_label(-150 - (DD_HAS_MIDPOINT_TEXT ? ((unsigned)strlen(MENU_CAPTION(90, resource_time_label))-4)*6 : 0),MENU_CAPTION(90, resource_time_label),ot,5);draw_hud_time_to_ot(-128,ot);}
            draw_upper_hud_label(201,MENU_CAPTION(81, resource_record_label),ot,5);
            draw_six_hud_digits_to_ot(186,-180,state->high,ot,5);
        } else if(selected==TRIAL_MENU_ENDLESS) {
            draw_upper_hud_label(201,MENU_CAPTION(81, resource_record_label),ot,5);
            draw_six_hud_digits_to_ot(186,-180,state->high,ot,5);
        }
        DD_GTYPE_PREP_SELECT(text);
        if((frame/30)&1) {
            DD_GTYPE_DRAW_SELECT(text, active_player*420-260, 60, (GsOT *)(buffer*sizeof(GsOT)+ot_base), active_player);
        }
        footer_ot=(GsOT *)(buffer*sizeof(GsOT)+ot_base);
        {
            int player=active_player;
            draw_flashing_direction_highlights(player*420-210,132,4096,1,footer_ot,frame,player);
            frame++;
        }
        DD_DRAW_PRESS_PROMPT(footer_ot, resource_press_button);
        tag_base=(u_long)ordering_tags;
        first=ot_first;
        last=ot_limit-1;
        catPrim((GsOT_TAG *)(buffer*4096+tag_base+1021*4),getaddr((GsOT_TAG *)(buffer*4096+first*4+tag_base)));
        catPrim((GsOT_TAG *)(buffer*4096+last*4+tag_base),getaddr((GsOT_TAG *)(buffer*4096+tag_base+4)));
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,footer_ot);GsDrawOt(footer_ot);
    }
    return !player_input_has_all_buttons(0,0x900);
}

/* Draw the four game-type choices and active player's cursor, marking Exhibition unavailable unless both controllers are connected. */
void draw_game_type_menu_options(short selected,GsOT *ot)
{
    DD_GTYPE_DECL_LABELS();
    int enabled=is_player_pad_connected(0)&is_player_pad_connected(1);
    short i;
    int normal=selected*26+90,y;
    DD_GTYPE_DECL_SCALE();
    draw_oriented_indicator(-105,selected>=3?normal+6:normal,ot,2730,1,active_player);
    DD_GTYPE_SET_SCALE_SELECTED(selected, labels, scale);
    y=normal-3;
    if(selected==3) y=normal+3;
    DD_GTYPE_DRAW_OPTION(-85,y,MENU_CAPTION(68+selected, labels[selected]),scale,ot,5);
    DD_GTYPE_DRAW_OPTION(-82,selected==3?normal+6:normal,MENU_CAPTION(68+selected, labels[selected]),scale,ot,7);
    for(i=0;i<4;i++) {
        if(i!=selected) {
            DD_GTYPE_SET_SCALE_ITEM(i, labels, scale);
            if(i==2 && !enabled) {
                DD_GTYPE_DRAW_OPTION(-85,142,MENU_CAPTION(68+(DD_HAS_MIDPOINT_TEXT?2:i), labels[2]),scale,ot,7);
            }
            normal=i*26+90;
            y=normal;
            if(i==3) y=normal+6;
            DD_GTYPE_DRAW_OPTION(-85,y,MENU_CAPTION(68+i, labels[i]),scale,ot,6);
            y=normal+1;
            if(i==3) y=normal+7;
            DD_GTYPE_DRAW_OPTION(-84,y,MENU_CAPTION(68+i, labels[i]),scale,ot,7);
        }
    }
    draw_fading_cursor_box(-130,70,260,124,ot);
}

#if !DD_HAS_MULTI_LANGUAGE
char resource_time_label[] = "TIME";
char resource_record_label[] = "RECORD";
char resource_player_select_label[] = "SELECT";
#if DD_HAS_PRESS_PROMPT
char resource_press_button[] = "PRESS ;";
#endif
#endif
short game_type_labels_init_flag = 1;
