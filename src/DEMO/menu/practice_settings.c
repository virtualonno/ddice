/* Attract-mode practice and multiplayer match settings menus. */
#include "dd/menu_choices.h"
#include <sys/types.h>
#include <libetc.h>
#include "dd/menus.h"
#include "dd/hud.h"
#include <stdio.h>
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/resource.h"
#include "dd/sound.h"
#include "dd/demo.h"

short practice_time={
    (short)0x1U
};

/* Run the practice settings preview until exit or cancellation. Return the updated frame count, or -1 if pad polling fails. */
int show_resource_practice_settings(struct RESOURCE_CAMERA *camera,int frame)
{
    char text[16];
    int buffer;
    short selected=PRACTICE_ROW_TIME;
    set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,
        (player_config->width-8)*200+3000,player_config->depth*530,
        ((player_config->width-8)*2000+18480)*2,&player_config->camera);
    refresh_resource_world_and_first_player_matrices();
    for(;;) {
        if(system_request==3) {system_request=0;return frame;}
        if(!poll_demo_pads()) return -1;
        if(demo_player_pad_just_pressed(active_player,32)) {
            if(selected==PRACTICE_ROW_EXIT) {play_demo_sound_effect(34);break;}
        }
        if(demo_player_pad_just_pressed(active_player,64)) {play_demo_sound_effect(34);return frame;}
        if(demo_player_pad_just_pressed(active_player,4096)) {
            play_demo_sound_effect(31);
            selected--;if(selected<PRACTICE_ROW_TIME)selected=PRACTICE_ROW_EXIT;
        } else if(demo_player_pad_just_pressed(active_player,16384)) {
            play_demo_sound_effect(31);
            selected++;if(selected>PRACTICE_ROW_EXIT)selected=PRACTICE_ROW_TIME;
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        switch(selected) {
        case PRACTICE_ROW_TIME:
            if(demo_player_pad_just_pressed(active_player,8192)) {
                practice_time++;
                if(practice_time>2)practice_time=2;
                else play_demo_sound_effect(32);
                apply_round_time_setting(practice_time,1);
            } else if(demo_player_pad_just_pressed(active_player,32768)) {
                practice_time--;
                if(practice_time<0)practice_time=0;
                else play_demo_sound_effect(32);
                apply_round_time_setting(practice_time,1);
            }
            break;
        case PRACTICE_ROW_DICE:
            if(demo_player_pad_just_pressed(active_player,8192)) {
                cycle_demo_dice_model(1);play_demo_sound_effect(32);
            } else if(demo_player_pad_just_pressed(active_player,32768)) {
                cycle_demo_dice_model(-1);play_demo_sound_effect(32);
            } else if(demo_player_input_has_all_buttons(active_player,256)) cycle_demo_dice_model(1);
            break;
        case PRACTICE_ROW_FIELD:
            if(demo_player_pad_just_pressed(active_player,8192)) {
                player_config->width+=2;player_config->depth+=2;
                if(player_config->width<9) play_demo_sound_effect(32);
                player_config->width=player_config->width<6?6:player_config->width>8?8:player_config->width;
                player_config->depth=player_config->depth<6?6:player_config->depth>8?8:player_config->depth;
                player_config->object_count=player_config->width*player_config->depth/2;
                ginfo.dice_count=player_config->initial_dice=player_config->object_count*2/3;
                if(player_config->width==8) {player_config->object_count=36;ginfo.dice_count=player_config->initial_dice=20;}
                else if(player_config->width==6) {player_config->object_count=24;ginfo.dice_count=player_config->initial_dice=14;}
                camera->x=player_config->width*530;camera->z=player_config->depth*530;
                set_camera_reference_z_for_board_width(camera);demo_reset_board_and_place_dice();demo_init_dice();demo_init_players();demo_initialize_board_wall_geometry();
            } else if(demo_player_pad_just_pressed(active_player,32768)) {
                player_config->width-=2;player_config->depth-=2;
                if(player_config->width>=6) play_demo_sound_effect(32);
                player_config->width=player_config->width<6?6:player_config->width>8?8:player_config->width;
                player_config->depth=player_config->depth<6?6:player_config->depth>8?8:player_config->depth;
                player_config->object_count=player_config->width*player_config->depth/2;
                ginfo.dice_count=player_config->initial_dice=player_config->object_count*2/3;
                if(player_config->width==8) {player_config->object_count=32;ginfo.dice_count=player_config->initial_dice=20;}
                else if(player_config->width==6) {player_config->object_count=22;ginfo.dice_count=player_config->initial_dice=14;}
                camera->x=player_config->width*530;camera->z=player_config->depth*530;
                set_camera_reference_z_for_board_width(camera);demo_reset_board_and_place_dice();demo_init_dice();demo_init_players();demo_initialize_board_wall_geometry();
            }
            if(demo_player_pad_just_pressed(active_player,32)) {
                player_config->theme++;
                if((unsigned)player_config->theme>=20)player_config->theme=0;
                player_config->theme=(unsigned)player_config->theme<20?player_config->theme:19;
                ((void (*)(int, int, int))demo_init_board_geometry_and_theme)(player_config->width,player_config->depth,player_config->theme);
                demo_initialize_board_wall_geometry();play_demo_sound_effect(32);
            }
            break;
        }
        set_resource_camera(-375,1650+(frame%4096)*2,player_config->width*530,
            (player_config->width-8)*200+3000,player_config->depth*530,
            ((player_config->width-8)*2000+18480)*2,&player_config->camera);
        if(selected==PRACTICE_ROW_EXIT)sort_visible_player_models(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_DICE)sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_DICE)project_and_sort_all_board_cells(&ordering_tables[buffer]);
        else project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if(selected==PRACTICE_ROW_EXIT || selected==PRACTICE_ROW_TIME)demo_draw_hud_clock(&ordering_tables[buffer],ot_limit);
        draw_practice_settings_menu(selected,&ordering_tables[buffer]);
        if(selected!=PRACTICE_ROW_EXIT) {
            sprintf(text,"%dP",active_player+1);
            if((frame/30)&1)draw_scaled_palette_text(active_player*400-212,40,text,4096,0,&ordering_tables[buffer],active_player);
            sprintf(text,"SETTING");
            if((frame/30)&1)draw_scaled_palette_text(active_player*400-260,160,text,3276,0,&ordering_tables[buffer],active_player);
        }
        if(selected==PRACTICE_ROW_TIME) {
            if(practice_time==0)demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,6,&ordering_tables[buffer],frame,active_player);
            else if(practice_time==2)demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,5,&ordering_tables[buffer],frame,active_player);
            else demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,0,&ordering_tables[buffer],frame,active_player);
        } else if(selected==PRACTICE_ROW_DICE)demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,0,&ordering_tables[buffer],frame,active_player);
        else if(selected==PRACTICE_ROW_FIELD) {
            if(player_config->width==6)demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,6,&ordering_tables[buffer],frame,active_player);
            else demo_draw_flashing_direction_highlights(active_player*400-200,100,4096,5,&ordering_tables[buffer],frame,active_player);
        }
        if(selected==PRACTICE_ROW_FIELD) {
            draw_scaled_palette_text(active_player==0?140:-260,76,"  ;",4096,0,&ordering_tables[buffer],5);
            draw_scaled_palette_text(active_player==0?140:-260,120,"CHANGE",3276,0,&ordering_tables[buffer],4);
            draw_scaled_palette_text(active_player==0?140:-260,150,"   GRID",3276,0,&ordering_tables[buffer],4);
        }
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        
        GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        frame++;
        if(frame%60==0)play_demo_sound_effect(4);
    }
    return frame;
}

/* Draw the practice menu and show the current dice model or field details when its row is selected. */
void draw_practice_settings_menu(short selected,GsOT *ot)
{
    char labels[4][16]={"TIME","DICE","FIELD","EXIT"};
    char text[16];
    int i,base,normal,y;
    if(selected==1) {
        switch(player_config->model) {
        case DIE_MODEL_STANDARD: sprintf(text,"NORMAL"); break;
        case DIE_MODEL_ICE: sprintf(text," ICE"); break;
        case DIE_MODEL_HAZARD: sprintf(text,"STONE"); break;
        default: sprintf(text,""); break;
        }
        draw_scaled_palette_text(player_config->model==5?-65:-52,-150,text,4096,0,ot,5);
    }
    if(selected==2) {
        if(player_config->depth==8) draw_scaled_palette_text(-78,-150,"REGULAR",4096,0,ot,5);
        else draw_scaled_palette_text(-52,-150,"SMALL",4096,0,ot,5);
        sprintf(text,"NO[%d",player_config->theme+1);
        draw_scaled_palette_text(140,20,text,4096,0,ot,5);
    }
    base=selected*26;
    normal=base+70;
    draw_oriented_indicator(-85,selected==3?base+76:normal,ot,2730,1,active_player);
    y=base+67;
    if(selected==3) y=base+73;
    draw_scaled_palette_text(-65,y,labels[selected],3686,0,ot,5);
    draw_scaled_palette_text(-62,selected==3?base+76:normal,labels[selected],3686,0,ot,7);
    for(i=0;i<4;i++) {
        if(i!=selected) {
            base=i*26;
            y=base+70;
            if(i==4) y=base+76;
            draw_scaled_palette_text(-65,y,labels[i],2867,0,ot,6);
            y=base+71;
            if(i==4) y=base+77;
            draw_scaled_palette_text(-64,y,labels[i],2867,0,ot,7);
        }
    }
    demo_draw_fading_cursor_box(-110,50,220,120,ot);
}

/* Animate players landing on the board, then highlight ready players until the sequence finishes or is skipped. */
void show_player_join_landing_animation(char *winner)
{
    int i,frame,buffer;
    GsSwapDispBuff();
    buffer=GsGetActiveBuff();
    demo_project_board_cells();
    demo_update_order_table_near_limit();
    demo_update_order_table_far_limit();
    refresh_resource_world_and_first_player_matrices();
    for(i=0;i<player_config->player_count;i++)
        if(players[i].coordinate.coord.t[1]==0) reset_actor_vertex_mime_block(i+player_config->offset,i+6);
    frame=0;
    do {
        if(!poll_demo_pads() || demo_any_player_pad_just_pressed(0x820)) break;
        buffer=!buffer;
        GsSetWorkBase(demo_packets[buffer]);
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
                demo_apply_rotation_to_coordinate(&players[i].rotation,&players[i].coordinate,DIE_STATE_STANDING);
            }
        } else {
            for(i=0;i<player_config->player_count;i++) if(winner[i]) {
                submit_hud_trail_sprite_for_player(8192+rsin((frame%128)*32),frame*2048,(&ordering_tables[buffer]),i,0);
                submit_hud_trail_sprite_for_player(8192,0,(&ordering_tables[buffer]),i,0);
            }
        }
        project_player_origins_to_screen();
        draw_demo_player_labels_and_blink_com((&ordering_tables[buffer]),frame);
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
        if(!poll_demo_pads()) break;
        if(demo_any_player_pad_just_pressed(0x820)) demo_clear_all_players_pad_bits(0x820);
        sort_visible_player_models((&ordering_tables[buffer]));
        sort_demo_dice_by_cached_depth((&ordering_tables[buffer]));
        sort_all_board_cells((&ordering_tables[buffer]));
        demo_draw_cached_board_walls((&ordering_tables[buffer]));
        frame++;
        player_config->draw_overlay((&ordering_tables[buffer]));
        if(frame%60>30) draw_scaled_palette_text(-70,-180,"COMPUTER",2730,0,(&ordering_tables[buffer]),5);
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

/* Apply input to the selected versus row: 0 matches, 1 time, 2 dice, 3 field, 4 gauge, 5 exit. Return the updated time index. */
static short update_versus_setting_from_input(struct RESOURCE_CAMERA *camera, int selected, short cur)
{
    switch (selected) {
    case MATCH_ROW_MATCHES:
        if (demo_player_pad_just_pressed(active_player, 8192)) {
            mode_configs[2].kind++;
            if (mode_configs[2].kind >= 6) {
                mode_configs[2].kind = 5;
                break;
            }
            play_demo_sound_effect(32);
            break;
        }
        if (demo_player_pad_just_pressed(active_player, 32768)) {
            mode_configs[2].kind--;
            if (mode_configs[2].kind <= 0) {
                mode_configs[2].kind = 1;
                break;
            }
            play_demo_sound_effect(32);
            break;
        }
        break;
    case MATCH_ROW_TIME:
        if (demo_player_pad_just_pressed(active_player, 8192)) {
            cur++;
            if (cur >= 3) {
                cur = 2;
            } else {
                play_demo_sound_effect(32);
            }
            apply_round_time_setting(cur, 2);
            break;
        }
        if (demo_player_pad_just_pressed(active_player, 32768)) {
            cur--;
            if (cur < 0) {
                cur = 0;
            } else {
                play_demo_sound_effect(32);
            }
            apply_round_time_setting(cur, 2);
            break;
        }
        break;
    case MATCH_ROW_DICE:
        if (demo_player_pad_just_pressed(active_player, 8192)) {
            cycle_demo_dice_model(1);
            play_demo_sound_effect(32);
            break;
        } else if (demo_player_pad_just_pressed(active_player, 32768)) {
            cycle_demo_dice_model(-1);
            play_demo_sound_effect(32);
            break;
        } else if (demo_player_input_has_all_buttons(active_player, 256)) {
            cycle_demo_dice_model(1);
        }
        break;
    case MATCH_ROW_FIELD:
        if (demo_player_pad_just_pressed(active_player, 8192)) {
            player_config->width += 2;
            player_config->depth += 2;
            if (player_config->width < 12)
                play_demo_sound_effect(32);
            limitRange(player_config->width, 9, 11);
            limitRange(player_config->depth, 9, 11);
            ginfo.dice_count = player_config->initial_dice = player_config->object_count = player_config->width * player_config->depth / 2;
            if (player_config->width == 11) {
                ginfo.dice_count = player_config->object_count = player_config->initial_dice = 55;
            } else if (player_config->width == 9) {
                ginfo.dice_count = player_config->object_count = player_config->initial_dice = 40;
            }
            camera->x = player_config->width * 530;
            camera->z = player_config->depth * 530;
            set_camera_reference_z_for_board_width(camera);
            demo_reset_board_and_place_dice();
            demo_init_dice();
            demo_init_players();
            demo_initialize_board_wall_geometry();
        } else if (demo_player_pad_just_pressed(active_player, 32768)) {
            player_config->width -= 2;
            player_config->depth -= 2;
            if (player_config->width >= 9)
                play_demo_sound_effect(32);
            limitRange(player_config->width, 9, 11);
            limitRange(player_config->depth, 9, 11);
            ginfo.dice_count = player_config->initial_dice = player_config->object_count = player_config->width * player_config->depth / 2;
            if (player_config->width == 11) {
                ginfo.dice_count = player_config->object_count = player_config->initial_dice = 55;
            } else if (player_config->width == 9) {
                ginfo.dice_count = player_config->object_count = player_config->initial_dice = 40;
            }
            camera->x = player_config->width * 530;
            camera->z = player_config->depth * 530;
            set_camera_reference_z_for_board_width(camera);
            demo_reset_board_and_place_dice();
            demo_init_dice();
            demo_init_players();
            demo_initialize_board_wall_geometry();
        }
        if (demo_player_pad_just_pressed(active_player, 32)) {
            player_config->theme++;
            if ((unsigned)player_config->theme >= 9)
                player_config->theme = 0;
            ((void (*)(int, int, int))demo_init_board_geometry_and_theme)(player_config->width, player_config->depth, player_config->theme = (unsigned)player_config->theme > 8 ? 8 : player_config->theme);
            demo_initialize_board_wall_geometry();
            play_demo_sound_effect(32);
        }
        break;
    case MATCH_ROW_GAUGE:
        if (demo_player_pad_just_pressed(active_player, 8192)) {
            if (display_state.ready)
                play_demo_sound_effect(32);
            display_state.ready = 0;
            init_hud_clock_sprites(ginfo.mode);
            break;
        } else if (demo_player_pad_just_pressed(active_player, 32768)) {
            if (!display_state.ready)
                play_demo_sound_effect(32);
            display_state.ready = 1;
            init_hud_clock_sprites(ginfo.mode);
            break;
        }
        break;
    default:
        break;
    }
    return cur;
}

/* Versus-mode setting value of item 1, cycled 0..2 like practice_time. */
static void demo_draw_match_settings_menu(int, GsOT *);

static short versus_time_setting = 1;

/* Versus-mode settings screen: six items (the last exits), redrawn twice per
   pass with the board camera circling. Returns the frame count, or -1. */
int show_resource_join_settings(struct RESOURCE_CAMERA *camera, int frame)
{
    char text[32];
    int i, buffer, selected = MATCH_ROW_MATCHES, done = 0;
    GsSwapDispBuff();
    buffer = GsGetActiveBuff();
    set_resource_camera(-375, rsin(frame * 8 % 4096) / 8 + 1752, player_config->width * 530,
        (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
        ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
    refresh_resource_world_and_first_player_matrices();
    ot_limit = 2;
    do {
        if (!poll_demo_pads()) {
            frame = -1;
            break;
        }
        if (demo_player_pad_just_pressed(active_player, 64)) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (demo_player_pad_just_pressed(active_player, 32) && selected == MATCH_ROW_EXIT) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (demo_player_pad_just_pressed(active_player, 4096)) {
            play_demo_sound_effect(31);
            selected--;
            if (selected < MATCH_ROW_MATCHES) selected = MATCH_ROW_EXIT;
        } else if (demo_player_pad_just_pressed(active_player, 16384)) {
            play_demo_sound_effect(31);
            selected++;
            if (selected >= 6) selected = MATCH_ROW_MATCHES;
        }
        versus_time_setting = update_versus_setting_from_input(camera, selected, versus_time_setting);
        buffer = !buffer;
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        set_resource_camera(-375, rsin(frame * 8 % 4096) / 8 + 1752, player_config->width * 530,
            (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
            ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsDrawOt(buffer ? &ordering_tables[0] : &ordering_tables[1]);
        if (!poll_demo_pads()) {
            frame = -1;
            break;
        }
        if (demo_player_pad_just_pressed(active_player, 64)) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (demo_player_pad_just_pressed(active_player, 32) && selected == MATCH_ROW_EXIT) {
            play_demo_sound_effect(34);
            done = 1;
        } else if (demo_player_pad_just_pressed(active_player, 4096)) {
            play_demo_sound_effect(31);
            selected--;
            if (selected < MATCH_ROW_MATCHES) selected = MATCH_ROW_EXIT;
        } else if (demo_player_pad_just_pressed(active_player, 16384)) {
            play_demo_sound_effect(31);
            selected++;
            if (selected >= 6) selected = MATCH_ROW_MATCHES;
        }
        versus_time_setting = update_versus_setting_from_input(camera, selected, versus_time_setting);
        set_resource_camera(-375, rsin(frame * 8 % 4096) / 8 + 1752, player_config->width * 530,
            (player_config->width - 11) * 200 + 2849, player_config->depth * 530,
            ((player_config->width - 11) * 2000 + 24640) * 3 >> 1, &player_config->camera);
        frame++;
        if (selected == MATCH_ROW_DICE || selected == MATCH_ROW_EXIT) {
            for (i = 0; i < player_config->object_count - 15; i++)
                if (demo_dice_pool[i].state >= DIE_STATE_FALLING)
                    GsGetLs(demo_dice_pool[i].object.coord2, &demo_dice_pool[i].screen);
            sort_demo_dice_and_invalidate_depth(&ordering_tables[buffer]);
            project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        } else
            project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (selected == MATCH_ROW_TIME || selected == MATCH_ROW_EXIT) demo_draw_hud_clock(&ordering_tables[buffer], ot_limit);
        if (selected == MATCH_ROW_GAUGE || selected == MATCH_ROW_EXIT) {
            if (display_state.ready) draw_status_wheel(&ordering_tables[buffer], ot_first, 0);
            else draw_status_panels(&ordering_tables[buffer], ot_first, 0);
        }
        demo_draw_match_settings_menu(selected, &ordering_tables[buffer]);
        if (selected != MATCH_ROW_EXIT) {
            sprintf(text, "%dP", active_player + 1);
            if ((frame / 30) & 1) draw_large_hud_text(-225, 24, text, &ordering_tables[buffer], active_player);
            sprintf(text, "SETTING");
            if ((frame / 30) & 1) draw_scaled_palette_text(-260, 160, text, 3276, 0, &ordering_tables[buffer], active_player);
        }
        if (selected == MATCH_ROW_MATCHES) {
            if (mode_configs[2].kind == 1) demo_draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else if (mode_configs[2].kind == 5) demo_draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
            else demo_draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_TIME) {
            if (versus_time_setting == 0) demo_draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else if (versus_time_setting == 2) demo_draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
            else demo_draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_DICE) {
            demo_draw_flashing_direction_highlights(-200, 100, 4096, 0, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_FIELD) {
            if (player_config->width == 9) demo_draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else demo_draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
        } else if (selected == MATCH_ROW_GAUGE) {
            if (display_state.ready) demo_draw_flashing_direction_highlights(-200, 100, 4096, 6, &ordering_tables[buffer], frame, active_player);
            else demo_draw_flashing_direction_highlights(-200, 100, 4096, 5, &ordering_tables[buffer], frame, active_player);
        }
        if (selected == MATCH_ROW_FIELD) {
            draw_scaled_palette_text(140, 76, "  ;", 4096, 0, &ordering_tables[buffer], 5);
            draw_scaled_palette_text(140, 120, "CHANGE", 3276, 0, &ordering_tables[buffer], 4);
            draw_scaled_palette_text(140, 150, "   GRID", 3276, 0, &ordering_tables[buffer], 4);
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        frame++;
    } while (!done);
    return frame;
}

/* Labels of the versus-mode settings screen: the current value of the
   selected item, the highlighted item and the other five. */
static void demo_draw_match_settings_menu(selected, ot)
short selected;
GsOT *ot;
{
    char labels[6][18] = {"MATCHES", "TIME", "DICE", "FIELD", "GAUGE", "EXIT"};
    char text[16];
    short i;
    int base, row, y;
    if (selected == 2) {
        switch (player_config->model) {
        case DIE_MODEL_STANDARD: sprintf(text, "NORMAL"); break;
        case DIE_MODEL_ICE: sprintf(text, " ICE"); break;
        case DIE_MODEL_HAZARD: sprintf(text, "STONE"); break;
        default: sprintf(text, ""); break;
        }
        draw_large_hud_text(player_config->model == 5 ? -78 : -65, -166, text, ot, 5);
    }
    if (selected == 3) {
        if (player_config->depth == 11) draw_scaled_palette_text(-78, -150, "REGULAR", 4096, 0, ot, 5);
        else draw_scaled_palette_text(-52, -150, "SMALL", 4096, 0, ot, 5);
        sprintf(text, "NO[%d", player_config->theme + 1);
        draw_scaled_palette_text(140, 20, text, 4096, 0, ot, 5);
    }
    base = selected * 26;
    y = base + 50;
    if (selected == 5) y = base + 56;
    draw_oriented_indicator(-85, y, ot, 2730, 1, active_player);
    if (selected == 5) y = base + 53;
    else y = base + 47;
    draw_scaled_palette_text(-65, y, labels[selected], 3686, 0, ot, 5);
    row = selected * 26;
    y = row + 50;
    if (selected == 5) y = row + 56;
    draw_scaled_palette_text(-62, y, labels[selected], 3686, 0, ot, 7);
    for (i = 0; i < 6; i++) {
        if (i != selected) {
            base = i * 26;
            y = base + 50;
            if (i == 5) y = base + 56;
            draw_scaled_palette_text(-65, y, labels[i], 2867, 0, ot, 6);
            if (i == 5) y = base + 57;
            else y = base + 51;
            draw_scaled_palette_text(-64, y, labels[i], 2867, 0, ot, 7);
        }
    }
    if (selected == 0 || selected == 5) {
        draw_scaled_palette_text(-39, -80, "MATCHES", 2048, 0, ot, 5);
        sprintf(text, "%d", mode_configs[2].kind);
        draw_scaled_palette_text(0, -30, text, 8192, 0, ot, 5);
    }
    demo_draw_fading_cursor_box(-110, 30, 220, 180, ot);
}
