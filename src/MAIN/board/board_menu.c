/* Consecutive practice labels and result animation; enclosing original TU remains under study. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include <stdio.h>
#include "dd/board.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/dice.h"
#include <libetc.h>
#include "dd/controls.h"
#include "dd/font.h"
#include <string.h>
#include "dd/resource.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/sound.h"

#if DD_HAS_MIDPOINT_TEXT
#define DD_BMENU_PREP_SETTING(text) ((void)0)
#define DD_BMENU_DRAW_SETTING(x, text, threshold, ot, player) \
    if ((unsigned)strlen(MENU_CAPTION(77, (text))) < (threshold)) \
        draw_scaled_text((x), 160, MENU_CAPTION(77, (text)), 3276, 0, (ot), (player)); \
    else if ((unsigned)strlen(MENU_CAPTION(77, (text))) < 10) \
        draw_stretched_text((x), 160, MENU_CAPTION(77, (text)), 2548, 3276, 0, (ot), (player)); \
    else \
        draw_stretched_text((x), 160, MENU_CAPTION(77, (text)), 1911, 3276, 0, (ot), (player))
#else
#define DD_BMENU_PREP_SETTING(text) sprintf((text), MENU_CAPTION(77, "SETTING"))
#define DD_BMENU_DRAW_SETTING(x, text, threshold, ot, player) \
    draw_scaled_text((x), 160, (text), 3276, 0, (ot), (player))
#endif

short versus_time_setting=1;

/* Run the versus settings menu with a live board preview. Return the updated frame count or -1 if play is interrupted. */
int run_resource_versus_settings(struct RESOURCE_CAMERA *camera,int frame)
{
    char text[16];
    int buffer;
    short selected=PRACTICE_ROW_TIME;
    set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,
        (player_config->width-8)*200+3000,player_config->depth*530,
        ((player_config->width-8)*2000+18480)*2,&player_config->camera);
    update_menu_world_and_player_screen_matrices();
    for(;;) {
        if(system_request==3) {system_request=0;return frame;}
        if(!poll_game_continue()) return -1;
        if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
            if(selected==PRACTICE_ROW_EXIT) {play_demo_sound_effect(34);break;}
        }
        if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);return frame;}
        if(player_pad_just_pressed(active_player,4096)) {
            play_demo_sound_effect(31);
            selected--;if(selected<PRACTICE_ROW_TIME)selected=PRACTICE_ROW_EXIT;
        } else if(player_pad_just_pressed(active_player,16384)) {
            play_demo_sound_effect(31);
            selected++;if(selected>PRACTICE_ROW_EXIT)selected=PRACTICE_ROW_TIME;
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        switch(selected) {
        case PRACTICE_ROW_TIME:
            if(player_pad_just_pressed(active_player,8192)) {
                versus_time_setting++;
                if(versus_time_setting>2)versus_time_setting=2;
                else play_demo_sound_effect(32);
                apply_round_time_setting(versus_time_setting,1);
            } else if(player_pad_just_pressed(active_player,32768)) {
                versus_time_setting--;
                if(versus_time_setting<0)versus_time_setting=0;
                else play_demo_sound_effect(32);
                apply_round_time_setting(versus_time_setting,1);
            }
            break;
        case PRACTICE_ROW_DICE:
            if(player_pad_just_pressed(active_player,8192)) {
                cycle_board_dice_model(1);play_demo_sound_effect(32);
            } else if(player_pad_just_pressed(active_player,32768)) {
                cycle_board_dice_model(-1);play_demo_sound_effect(32);
            } else if(player_input_has_all_buttons(active_player,256)) cycle_board_dice_model(1);
            break;
        case PRACTICE_ROW_FIELD:
            if(player_pad_just_pressed(active_player,8192)) {
                if(player_config->width<7) {
                    play_demo_sound_effect(32);
                    player_config->width+=2;player_config->depth+=2;
                    player_config->width=player_config->width<6?6:player_config->width>8?8:player_config->width;
                    player_config->depth=player_config->depth<6?6:player_config->depth>8?8:player_config->depth;
                    player_config->object_count=player_config->width*player_config->depth/2;
                    ginfo.dice_count=player_config->initial_dice=player_config->object_count*2/3;
                    if(player_config->width==8) {player_config->object_count=36;ginfo.dice_count=player_config->initial_dice=20;}
                    else if(player_config->width==6) {player_config->object_count=24;ginfo.dice_count=player_config->initial_dice=14;}
                    camera->pitch=-375;camera->yaw=1650;camera->y=424;
                    camera->x=player_config->width*530;camera->z=player_config->depth*530;
                    set_camera_reference_z_for_board_width(camera);init_round_board();initialize_round_dice_pool();initialize_round_players();initialize_board_wall_geometry();
                }
            } else if(player_pad_just_pressed(active_player,32768)) {
                if(player_config->width>7) {
                    play_demo_sound_effect(32);
                    player_config->width-=2;player_config->depth-=2;
                    player_config->width=player_config->width<6?6:player_config->width>8?8:player_config->width;
                    player_config->depth=player_config->depth<6?6:player_config->depth>8?8:player_config->depth;
                    player_config->object_count=player_config->width*player_config->depth/2;
                    ginfo.dice_count=player_config->initial_dice=player_config->object_count*2/3;
                    if(player_config->width==8) {player_config->object_count=32;ginfo.dice_count=player_config->initial_dice=20;}
                    else if(player_config->width==6) {player_config->object_count=22;ginfo.dice_count=player_config->initial_dice=14;}
                    camera->pitch=-375;camera->yaw=1650;camera->y=424;
                    camera->x=player_config->width*530;camera->z=player_config->depth*530;
                    set_camera_reference_z_for_board_width(camera);init_round_board();initialize_round_dice_pool();initialize_round_players();initialize_board_wall_geometry();
                }
            }
            if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
                player_config->theme++;
                if((unsigned)player_config->theme>=20)player_config->theme=0;
                player_config->theme=(unsigned)player_config->theme<20?player_config->theme:19;
                ((void (*)(int, int, int))init_board_geometry_and_theme)(player_config->width,player_config->depth,player_config->theme);
                initialize_board_wall_geometry();play_demo_sound_effect(32);
            }
            break;
        }
        set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,
            (player_config->width-8)*200+3000,player_config->depth*530,
            ((player_config->width-8)*2000+18480)*2,&player_config->camera);
        if(selected==PRACTICE_ROW_EXIT)sort_visible_player_models(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_DICE)render_all_active_dice(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_DICE)project_and_sort_all_board_cells(&ordering_tables[buffer]);
        else prepare_and_sort_board_squares(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_TIME)draw_hud_clock(&ordering_tables[buffer],ot_limit);
        draw_versus_settings_menu(selected,&ordering_tables[buffer]);
        if(selected!=PRACTICE_ROW_EXIT) {
            sprintf(text,MENU_CAPTION_EXT(136, "%dP"),active_player+1);
            if ((frame / 30) & 1) {
                draw_scaled_text(active_player*400-212,40,text,4096,0,&ordering_tables[buffer],active_player);
            }
            DD_BMENU_PREP_SETTING(text);
            if ((frame / 30) & 1) {
                DD_BMENU_DRAW_SETTING(active_player*400-260, text, 8, &ordering_tables[buffer], active_player);
            }
        }
        if(selected==PRACTICE_ROW_TIME) {
            if(versus_time_setting==0)draw_flashing_direction_highlights(active_player*400-200,100,4096,6,&ordering_tables[buffer],frame,active_player);
            else if(versus_time_setting==2)draw_flashing_direction_highlights(active_player*400-200,100,4096,5,&ordering_tables[buffer],frame,active_player);
            else draw_flashing_direction_highlights(active_player*400-200,100,4096,0,&ordering_tables[buffer],frame,active_player);
        } else if(selected==PRACTICE_ROW_DICE)draw_flashing_direction_highlights(active_player*400-200,100,4096,0,&ordering_tables[buffer],frame,active_player);
        else if(selected==PRACTICE_ROW_FIELD) {
            if(player_config->width==6)draw_flashing_direction_highlights(active_player*400-200,100,4096,6,&ordering_tables[buffer],frame,active_player);
            else draw_flashing_direction_highlights(active_player*400-200,100,4096,5,&ordering_tables[buffer],frame,active_player);
        }
        if(selected==PRACTICE_ROW_FIELD) {
            draw_scaled_text(active_player==0?140:-260,76,"  ;",4096,0,&ordering_tables[buffer],5);
            draw_scaled_text(active_player==0?140:-260,120,MENU_CAPTION(101, "CHANGE"),3276,0,&ordering_tables[buffer],4);
            draw_scaled_text(active_player==0?140:-260,150,MENU_CAPTION(102, "   GRID"),3276,0,&ordering_tables[buffer],4);
        }
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        frame++;
        if(frame%60==0)play_demo_sound_effect(4);
    }
    return frame;
}

/* Draw the versus settings list and show the current dice model or field details for the highlighted row. */
void draw_versus_settings_menu(short selected,GsOT *ot)
{
#if !DD_HAS_MULTI_LANGUAGE
    char labels[4][16]={"TIME","DICE","FIELD","EXIT"};
#endif
    char text[16];
    int i,base,normal,y;
    if(selected==1) {
        switch(player_config->model) {
        case DIE_MODEL_STANDARD: sprintf(text,MENU_CAPTION(96, board_normal_text)); break;
        case DIE_MODEL_ICE: sprintf(text,MENU_CAPTION(97, board_ice_text)); break;
        case DIE_MODEL_HAZARD: sprintf(text,MENU_CAPTION(98, board_stone_text)); break;
        default: sprintf(text,board_empty_text); break;
        }
        draw_scaled_text(player_config->model==5?-65:-52,-150,text,4096,0,ot,5);
    }
    if(selected==2) {
        if(player_config->depth==8) draw_scaled_text(-78,-150,MENU_CAPTION(99, board_regular_text),4096,0,ot,5);
        else draw_scaled_text(-52,-150,MENU_CAPTION(100, board_small_text),4096,0,ot,5);
        sprintf(text,MENU_CAPTION_EXT(137, board_number_format),player_config->theme+1);
        draw_scaled_text(active_player==0?140:-244,20,text,4096,0,ot,5);
    }
    base=selected*26;
    normal=base+70;
    draw_oriented_indicator(-85,selected==3?base+76:normal,ot,2730,1,active_player);
    y=base+67;
    if(selected==3) y=base+73;
    draw_scaled_text(-65,y,MENU_CAPTION(85+selected, labels[selected]),3686,0,ot,5);
    draw_scaled_text(-62,selected==3?base+76:normal,MENU_CAPTION(85+selected, labels[selected]),3686,0,ot,7);
    for(i=0;i<4;i++) {
        if(i!=selected) {
            base=i*26;
            y=base+70;
            if(i==4) y=base+76;
            draw_scaled_text(-65,y,MENU_CAPTION(85+i, labels[i]),2867,0,ot,6);
            y=base+71;
            if(i==4) y=base+77;
            draw_scaled_text(-64,y,MENU_CAPTION(85+i, labels[i]),2867,0,ot,7);
        }
    }
    draw_fading_cursor_box(-110,50,220,120,ot);
}

#if !DD_HAS_MULTI_LANGUAGE
char board_normal_text[]="NORMAL";
char board_ice_text[]=" ICE";
char board_stone_text[]="STONE";
#endif
char board_empty_text[]="";
#if !DD_HAS_MULTI_LANGUAGE
char board_regular_text[]="REGULAR";
char board_small_text[]="SMALL";
#endif
#if !DD_HAS_MIDPOINT_TEXT
char board_number_format[]="NO[%d";
#endif

/* Animate players landing on the join board, then highlight flagged players while the COMPUTER caption flashes. */
void animate_resource_join_players(char *winner)
{
    int i,frame,buffer;
    GsSwapDispBuff();
    buffer=GsGetActiveBuff();
    project_board_cells();
    update_order_table_near_limit();
    update_order_table_far_limit();
    update_menu_world_and_player_screen_matrices();
    for(i=0;i<player_config->player_count;i++)
        if(players[i].coordinate.coord.t[1]==0) reset_actor_vertex_mime_block(i+player_config->offset,i+6);
    frame=0;
    do {
        if(!poll_game_continue() || any_player_pad_just_pressed(DD_PAD_START_CONFIRM)) break;
        buffer=!buffer;
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,(&ordering_tables[buffer]));
        if(frame<101) {
            for(i=0;i<player_config->player_count;i++) {
                if(winner[i]) {
                    if(players[i].coordinate.coord.t[1]<0) {
                        players[i].coordinate.coord.t[1]+=200;
                        if(players[i].coordinate.coord.t[1]==0) players[i].coordinate.coord.t[1]=1;
                    }
                } else if(players[i].coordinate.coord.t[1]<0) {
                    players[i].coordinate.coord.t[1]=frame*80-8000;
                    if(players[i].coordinate.coord.t[1]==0) players[i].coordinate.coord.t[1]=1;
                }
                if(players[i].coordinate.coord.t[1]>0) {
                    players[i].coordinate.coord.t[1]=0;
                    players[i].rotation.vy=0;
                    reset_actor_vertex_mime_block(i+player_config->offset,12);
                } else if(players[i].coordinate.coord.t[1]<0) players[i].rotation.vy+=512;
                apply_rotation_to_coordinate(&players[i].rotation,&players[i].coordinate);
            }
        } else {
            for(i=0;i<player_config->player_count;i++) if(winner[i]) {
                submit_hud_trail_sprite_for_player(8192+rsin((frame%128)*32),frame*2048,(&ordering_tables[buffer]),i,0);
                submit_hud_trail_sprite_for_player(8192,0,(&ordering_tables[buffer]),i,0);
            }
        }
        project_player_origins_to_screen();
        draw_setup_player_labels_and_indicators((&ordering_tables[buffer]),frame);
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
        if(!poll_game_continue()) break;
        if(any_player_pad_just_pressed(DD_PAD_START_CONFIRM)) clear_all_players_pad_bits(DD_PAD_START_CONFIRM);
        sort_visible_player_models((&ordering_tables[buffer]));
        render_board_dice_and_player_highlights((&ordering_tables[buffer]));
        sort_all_board_cells((&ordering_tables[buffer]));
        draw_cached_board_walls((&ordering_tables[buffer]));
        frame++;
        player_config->draw_overlay((&ordering_tables[buffer]));
        if(frame%60>30) draw_scaled_text(-70,-180,MENU_CAPTION(108, "COMPUTER"),2730,0,(&ordering_tables[buffer]),5);
        {
            u_long tags=(u_long)ordering_tags;
            int first=ot_first,last=ot_limit-1;
            catPrim((GsOT_TAG *)(buffer*4096+tags+1021*4),getaddr((GsOT_TAG *)(buffer*4096+first*4+tags)));
            catPrim((GsOT_TAG *)(buffer*4096+last*4+tags),getaddr((GsOT_TAG *)(buffer*4096+tags+4)));
        }
        VSync(0);
        frame++;
        ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,(&ordering_tables[buffer]));
        GsDrawOt((&ordering_tables[buffer]));
    } while(frame<182);
}

static short match_time=1;

/* Board options input: adjusts the highlighted setting and returns the time setting. */
static short handle_match_settings_input(struct RESOURCE_CAMERA *camera, int selected, short value)
{
    char text[8]; /* Unused local buffer that preserves the original stack frame size. */
    switch (selected) {
    case MATCH_ROW_MATCHES:
        if (player_pad_just_pressed(active_player, 8192)) {
            mode_configs[2].kind++;
            if (mode_configs[2].kind > 5) mode_configs[2].kind = 5;
            else play_demo_sound_effect(32);
        } else if (player_pad_just_pressed(active_player, 32768)) {
            mode_configs[2].kind--;
            if (mode_configs[2].kind < 1) mode_configs[2].kind = 1;
            else play_demo_sound_effect(32);
        }
        break;
    case MATCH_ROW_TIME:
        if (player_pad_just_pressed(active_player, 8192)) {
            value++;
            if (value > 2) value = 2;
            else play_demo_sound_effect(32);
            apply_round_time_setting(value, 2);
        } else if (player_pad_just_pressed(active_player, 32768)) {
            value--;
            if (value < 0) value = 0;
            else play_demo_sound_effect(32);
            apply_round_time_setting(value, 2);
        }
        break;
    case MATCH_ROW_DICE:
        if (player_pad_just_pressed(active_player, 8192)) {
            cycle_board_dice_model(1); play_demo_sound_effect(32);
        } else if (player_pad_just_pressed(active_player, 32768)) {
            cycle_board_dice_model(-1); play_demo_sound_effect(32);
        } else if (player_input_has_all_buttons(active_player, 256)) cycle_board_dice_model(1);
        break;
    case MATCH_ROW_FIELD:
        if (player_pad_just_pressed(active_player, 8192)) {
            if (player_config->width < 10) {
                play_demo_sound_effect(32);
                player_config->width += 2; player_config->depth += 2;
                player_config->width = player_config->width < 9 ? 9 : player_config->width > 11 ? 11 : player_config->width;
                player_config->depth = player_config->depth < 9 ? 9 : player_config->depth > 11 ? 11 : player_config->depth;
                ginfo.dice_count = player_config->initial_dice = player_config->object_count = player_config->width * player_config->depth / 2;
                if (player_config->width == 11) ginfo.dice_count = player_config->object_count = player_config->initial_dice = 55;
                else if (player_config->width == 9) ginfo.dice_count = player_config->object_count = player_config->initial_dice = 40;
                camera->pitch = -375; camera->yaw = 1752; camera->y = 349;
                camera->x = player_config->width * 530; camera->z = player_config->depth * 530;
                set_camera_reference_z_for_board_width(camera); init_round_board(); initialize_round_dice_pool(); initialize_round_players(); initialize_board_wall_geometry();
            }
        } else if (player_pad_just_pressed(active_player, 32768)) {
            if (player_config->width > 10) {
                play_demo_sound_effect(32);
                player_config->width -= 2; player_config->depth -= 2;
                player_config->width = player_config->width < 9 ? 9 : player_config->width > 11 ? 11 : player_config->width;
                player_config->depth = player_config->depth < 9 ? 9 : player_config->depth > 11 ? 11 : player_config->depth;
                ginfo.dice_count = player_config->initial_dice = player_config->object_count = player_config->width * player_config->depth / 2;
                if (player_config->width == 11) ginfo.dice_count = player_config->object_count = player_config->initial_dice = 55;
                else if (player_config->width == 9) ginfo.dice_count = player_config->object_count = player_config->initial_dice = 40;
                camera->pitch = -375; camera->yaw = 1752; camera->y = 349;
                camera->x = player_config->width * 530; camera->z = player_config->depth * 530;
                set_camera_reference_z_for_board_width(camera); init_round_board(); initialize_round_dice_pool(); initialize_round_players(); initialize_board_wall_geometry();
            }
        }
        if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM)) {
            player_config->theme++;
            if ((unsigned)player_config->theme >= 9) player_config->theme = 0;
            player_config->theme = (unsigned)player_config->theme < 9 ? player_config->theme : 8;
            ((void (*)(int, int, int))init_board_geometry_and_theme)(player_config->width, player_config->depth, player_config->theme);
            initialize_board_wall_geometry(); play_demo_sound_effect(32);
        }
        break;
    case MATCH_ROW_GAUGE:
        if (player_pad_just_pressed(active_player, 8192)) {
            if (display_state.ready) play_demo_sound_effect(32);
            display_state.ready = 0;
            init_hud_clock_sprites(ginfo.mode);
        } else if (player_pad_just_pressed(active_player, 32768)) {
            if (!display_state.ready) play_demo_sound_effect(32);
            display_state.ready = 1;
            init_hud_clock_sprites(ginfo.mode);
        }
        break;
    }
    return value;
}

/* Match options menu: two frames per pass, returns the frame count or -1 on reset. */
int show_resource_join_settings(struct RESOURCE_CAMERA *camera, int frame)
{
    char text[32];
    int i, buffer;
    int selected = MATCH_ROW_MATCHES, done = 0;
    GsSwapDispBuff();
    buffer = GsGetActiveBuff();
    set_resource_camera(-375, rsin((frame * 8) % 4096) / 8 + 1752, player_config->width * 530,
        (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
        ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
    update_menu_world_and_player_screen_matrices();
    ot_limit = 2;
    do {
        if (!poll_game_continue()) { frame = -1; break; }
        if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) && selected == MATCH_ROW_EXIT) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (player_pad_just_pressed(active_player, 4096)) {
            play_demo_sound_effect(31);
            selected--;
            if (selected < MATCH_ROW_MATCHES) selected = MATCH_ROW_EXIT;
        } else if (player_pad_just_pressed(active_player, 16384)) {
            play_demo_sound_effect(31);
            selected++;
            if (selected > MATCH_ROW_EXIT) selected = MATCH_ROW_MATCHES;
        }
        match_time = handle_match_settings_input(camera, selected, match_time);
        buffer = !buffer;
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        set_resource_camera(-375, rsin((frame * 8) % 4096) / 8 + 1752, player_config->width * 530,
            (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
            ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
        VSync(0); ResetGraph(1); GsSwapDispBuff();
        GsDrawOt(buffer ? &ordering_tables[0] : &ordering_tables[1]);
        if (!poll_game_continue()) { frame = -1; break; }
        if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) && selected == MATCH_ROW_EXIT) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (player_pad_just_pressed(active_player, 4096)) {
            play_demo_sound_effect(31);
            selected--;
            if (selected < MATCH_ROW_MATCHES) selected = MATCH_ROW_EXIT;
        } else if (player_pad_just_pressed(active_player, 16384)) {
            play_demo_sound_effect(31);
            selected++;
            if (selected > MATCH_ROW_EXIT) selected = MATCH_ROW_MATCHES;
        }
        match_time = handle_match_settings_input(camera, selected, match_time);
        set_resource_camera(-375, rsin((frame * 8) % 4096) / 8 + 1752, player_config->width * 530,
            (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
            ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
        frame++;
        if (selected == MATCH_ROW_DICE || selected == MATCH_ROW_EXIT) {
            for (i = 0; i < player_config->object_count - 15; i++)
                if (dice_pool[i].state >= DIE_STATE_FALLING) GsGetLs(dice_pool[i].object.coord2, &dice_pool[i].screen);
            render_menu_dice_and_reset_depths(&ordering_tables[buffer]);
            prepare_and_sort_board_squares(&ordering_tables[buffer]);
        } else prepare_and_sort_board_squares(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (selected == MATCH_ROW_TIME || selected == MATCH_ROW_EXIT) draw_hud_clock(&ordering_tables[buffer], ot_limit);
        if (selected == MATCH_ROW_GAUGE || selected == MATCH_ROW_EXIT) {
            if (display_state.ready) draw_status_wheel(&ordering_tables[buffer], ot_first, 0);
            else draw_status_panels(&ordering_tables[buffer], ot_first, 0);
        }
        draw_match_settings_menu(selected, &ordering_tables[buffer]);
        if (selected != MATCH_ROW_EXIT) {
            sprintf(text, MENU_CAPTION_EXT(136, "%dP"), active_player + 1);
            if ((frame / 30) & 1) {
                            draw_large_hud_text(-225, 24, text, &ordering_tables[buffer], active_player);
            }
            DD_BMENU_PREP_SETTING(text);
            if ((frame / 30) & 1) {
                DD_BMENU_DRAW_SETTING(-260, text, 9, &ordering_tables[buffer], active_player);
            }
        }
        if (selected == MATCH_ROW_MATCHES) {
            if (mode_configs[2].kind == 1) draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else if (mode_configs[2].kind == 5) draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
            else draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_TIME) {
            if (match_time == 0) draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else if (match_time == 2) draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
            else draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_DICE) draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        else if (selected == MATCH_ROW_FIELD) {
            if (player_config->width == 9) draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_GAUGE) {
            if (display_state.ready) draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
        }
        if (selected == MATCH_ROW_FIELD) {
            draw_scaled_text(140, 76, "  ;", 4096, 0, &ordering_tables[buffer], 5);
            draw_scaled_text(140, 120, MENU_CAPTION(101, "CHANGE"), 3276, 0, &ordering_tables[buffer], 4);
            draw_scaled_text(140, 150, MENU_CAPTION(102, "   GRID"), 3276, 0, &ordering_tables[buffer], 4);
        }
        VSync(0); ResetGraph(1); GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        frame++;
    } while (!done);
    return frame;
}

void draw_match_settings_menu(selected,ot)
short selected;
GsOT *ot;
{
#if !DD_HAS_MULTI_LANGUAGE
    char labels[6][18]={"MATCHES","TIME","DICE","FIELD","GAUGE","EXIT"};
#endif
    char text[16];
    short i;
    int base,y;
    if(selected==2) {
        switch(player_config->model) {
        case DIE_MODEL_STANDARD: sprintf(text,MENU_CAPTION(96, board_normal_text)); break;
        case DIE_MODEL_ICE: sprintf(text,MENU_CAPTION(97, board_ice_text)); break;
        case DIE_MODEL_HAZARD: sprintf(text,MENU_CAPTION(98, board_stone_text)); break;
        default: sprintf(text,board_empty_text); break;
        }
        draw_large_hud_text(player_config->model==5?-78:-65,-166,text,ot,5);
    }
    if(selected==3) {
        if(player_config->depth==11) draw_scaled_text(-78,-150,MENU_CAPTION(99, board_regular_text),4096,0,ot,5);
        else draw_scaled_text(-52,-150,MENU_CAPTION(100, board_small_text),4096,0,ot,5);
        sprintf(text,MENU_CAPTION_EXT(137, board_number_format),player_config->theme+1);
        draw_scaled_text(140,20,text,4096,0,ot,5);
    }
    base=selected*26+50;
    y=base;
    if(selected==5) y=base+6;
    draw_oriented_indicator(-85,y,ot,2730,1,active_player);
    if(selected==5) base+=3;
    else base-=3;
    draw_scaled_text(-65,base,MENU_CAPTION(89+selected, labels[selected]),3686,0,ot,5);
    base=selected*26+50;
    y=base;
    if(selected==5) y=base+6;
    draw_scaled_text(-62,y,MENU_CAPTION(89+selected, labels[selected]),3686,0,ot,7);
    for(i=0;i<6;i++) {
        if(i!=selected) {
            base=i*26+50;
            y=base;
            if(i==5) y=base+6;
            draw_scaled_text(-65,y,MENU_CAPTION(89+i, labels[i]),2867,0,ot,6);
            draw_scaled_text(-64,i==5?base+7:base+1,MENU_CAPTION(89+i, labels[i]),2867,0,ot,7);
        }
    }
    if(selected==0 || selected==5) {
        draw_scaled_text(-78,-150,MENU_CAPTION(89, match_label_text),4096,0,ot,5);
        sprintf(text,match_count_format,mode_configs[2].kind);
        draw_scaled_text(0,-70,text,8192,0,ot,5);
        draw_scaled_text(3,-67,text,8192,0,ot,7);
    }
    draw_fading_cursor_box(-110,30,220,180,ot);
}

#if !DD_HAS_MULTI_LANGUAGE
char match_label_text[]="MATCHES";
#endif
char match_count_format[]="%d";
