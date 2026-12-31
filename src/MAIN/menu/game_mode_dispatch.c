#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/effects.h"
#include "dd/demo.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <libsnd.h>
#include <libtap.h>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <rand.h>
#include "dd/controls.h"
#include "dd/game_state.h"
#include "dd/cd.h"
#include "dd/font.h"
#include "dd/resource.h"
#include "dd/state.h"
#if DD_PAL_ATTRACT
#endif
/* Frame dispatch, including the temporary camera used by the game menu. */

#if DD_PAL_ATTRACT

/* Shut down demo hardware services and transfer control to the next movie or title executable. */
int exit_demo_mode(int next_movie)
{
    struct RESOURCE_CAMERA camera;
    restore_first_mime_model_vertices();
    SetDispMask(0);
    CdControlB(CdlPause, 0, 0);
    CdFlush();
    VSync(15);
    while (CdControlB(CdlSetmode, (u_char *)0x84, 0) != 1);
    VSync(15);
    stop_all_spu_voices();
    SsSetMVol(0, 0);
    shutdown_sound_system();
    StopTAP();
    ResetGraph(3);
    StopCallback();
    VSync(3);
    patch();
    if (next_movie)
        LoadExec(DEMO_NEXT_MOVIE, 0x801FFFF0, 0x8000);
    else
        LoadExec(DEMO_NEXT_TITLE, 0x801FFFF0, 0x8000);
}
#else
/* Dispatch end-of-game results by mode: 0 board scatter, 1 versus, 2 multiplayer match, 3 puzzle. Restore the multiplayer camera before returning or celebrating a match winner. */
int dispatch_game_mode_results(void)
{
    int i, result;
    struct RESOURCE_CAMERA camera;
    if (ginfo.mode && player_config->theme == 19) {
        for (i = 0; i < player_config->object_count; i++) {
            if (dice_pool[i].state >= DIE_STATE_FALLING)
                demo_apply_rotation_to_coordinate(&dice_pool[i].rotation,
                    &dice_pool[i].coordinate, dice_pool[i].state);
        }
    }
    if (ginfo.mode != GAME_MODE_PUZZLE) cd_mute();
    switch (ginfo.mode) {
    case GAME_MODE_TRIAL:
        return show_board_scatter_results();
    case GAME_MODE_BATTLE:
        return show_versus_round_results();
    case GAME_MODE_WARS:
        play_demo_sound_effect(3);
        camera = player_config->camera;
        result = run_multiplayer_winner_camera_sweep();
        if (result == -2) {
            game_menu_active = JOIN_AFTER_RESULTS;
            player_config->camera = camera;
            return 0;
        }
        if (result != -1) {
            game_menu_active = JOIN_AFTER_RESULTS;
            player_config->camera = camera;
            return show_match_winner_celebration(result);
        }
        player_config->camera = camera;
        update_resource_matrices();
        return 1;
    case GAME_MODE_PUZZLE:
        return show_puzzle_results_and_advance();
    }
}
#endif

/* Animate the dice and players scattering from the board, then restore projection and camera before continuing to the result screen. */
int show_board_scatter_results(void) {
    int pad[8];
    struct RESOURCE_CAMERA saved;
    int rx[100], ry[100], rz[100];
    int anim_pitch, anim_yaw, anim_x, anim_y, anim_z, anim_dist;
    int i, buffer, frame, proj, result;
    saved = player_config->camera;
    anim_yaw = saved.yaw;
    anim_pitch = saved.pitch;
    anim_x = saved.x;
    anim_y = saved.y;
    anim_z = saved.z;
    anim_dist = saved.distance;
    proj = 1000;
    for (i = 0; i < player_config->object_count; i++) {
        rx[i] = rand() % 33 - 16;
        ry[i] = -rand() % 33;
        rz[i] = rand() % 33 - 16;
    }
    play_demo_sound_effect(60);
    clear_player_mime_filter_inputs(0);
    clear_player_mime_filter_inputs(1);
    set_actor_animation_scale(player_config->offset, 12, 4096);
    set_actor_animation_scale(player_config->offset + 1, 12, 4096);
    frame = 0;
    for (;;) {
        if (!poll_game_continue())
            break;
        if (player_pad_just_pressed(active_player, DD_PAD_START_CONFIRM))
            break;
        if (player_config->kind == 2) {
            if (any_player_pad_just_pressed(DD_PAD_START_CONFIRM))
                break;
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        for (i = 0; i < player_config->object_count; i++) {
            dice_pool[i].coordinate.coord.t[0] += rx[i];
            dice_pool[i].coordinate.coord.t[1] += ry[i];
            dice_pool[i].coordinate.coord.t[2] += rz[i];
            dice_pool[i].rotation.vx += rx[i];
            dice_pool[i].rotation.vy += ry[i];
            if (rx[i] >= 0)
                rx[i]++;
            else
                rx[i]--;
            ry[i]--;
            if (rz[i] >= 0)
                rz[i]++;
            else
                rz[i]--;
            demo_apply_rotation_to_coordinate(&dice_pool[i].rotation, &dice_pool[i].coordinate, DIE_STATE_STANDING);
        }
        for (i = 0; i < player_config->player_count; i++) {
            players[i].coordinate.coord.t[0] += rx[i];
            players[i].coordinate.coord.t[1] += ry[i];
            players[i].coordinate.coord.t[2] += rz[i];
            players[i].rotation.vx += rx[i];
            players[i].rotation.vy += ry[i];
            apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate);
        }
        anim_yaw += frame;
        proj -= frame / 6;
        if (proj < 0)
            break;
        GsSetProjection(proj);
        set_resource_camera(anim_pitch, anim_yaw, anim_x, anim_y, anim_z, anim_dist, &player_config->camera);
        frame++;
        sort_visible_player_models(&ordering_tables[buffer]);
        render_all_active_dice(&ordering_tables[buffer]);
        prepare_and_sort_board_squares(&ordering_tables[buffer]);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if (frame >= 180)
            break;
    }
    GsSetProjection(1000);
    player_config->camera = saved;
    update_resource_matrices();
    reset_actor_vertex_mime_block(player_config->offset, 12);
    reset_actor_vertex_mime_block(player_config->offset + 1, 12);
    result = first_player_holds_start_select();
    if (result)
        return 0;
    return show_trial_results_and_enter_rankings();
}

int show_versus_round_results(void)
{
    int extra_pad[8];
    struct RESOURCE_CAMERA saved;
    int winner;
    int is_first;
    int buffer;
    int frame;
    int angle;
    int c;
    int new_x, new_y, new_z, new_dist;
    int pitch;
    int yaw;
    int yaw_off;
    GsOT *ot;
    int camera_pitch;
    int camera_yaw;
    saved = player_config->camera;
    winner = determine_round_winner_with_count_tiebreak();
    if (winner != -1) {
        if (players[winner].wins < 99)
            players[winner].wins++;
    }
    play_demo_sound_effect(3);
    if (winner == -1) {
        show_versus_result_animation(winner);
        player_config->camera = saved;
        update_resource_matrices();
        return 1;
    }
    pitch = players[winner].coordinate.coord.t[0];
    yaw = players[winner].coordinate.coord.t[2];
    is_first = winner == 0;
    active_player = is_first;
    clear_player_mime_filter_inputs(winner);
    clear_player_mime_filter_inputs(is_first);
    set_actor_animation_scale(winner + player_config->offset, 6, 4096);
    frame = 0;
    set_actor_animation_scale(player_config->offset + is_first, 18, 2048);
    for (; frame < 60; frame++) {
        ot_limit = 0;
        if (!poll_game_continue())
            break;
        if (any_player_pad_just_pressed(DD_PAD_START_CONFIRM))
            break;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        camera_pitch = saved.pitch;
        angle = frame * 4096 / 120;
        c = rcos(angle);
        new_x = saved.x + (saved.x - pitch) * (c - 4096) / 8192;
        c = rcos(angle);
        new_y = saved.y + (c - 4096) * 600 / 8192;
        c = rcos(angle);
        new_z = saved.z + (saved.z - yaw) * (c - 4096) / 8192;
        c = rcos(angle);
        new_dist = saved.distance + (saved.distance - 10000) * (c - 4096) / 8192;
        if (frame < 60) {
            yaw_off = (rcos(angle) - 4096) / 4 + 4096;
            camera_yaw = saved.yaw + yaw_off;
        } else {
            yaw_off = (4096 - rcos(angle)) / 4 + 4096;
            camera_yaw = saved.yaw + yaw_off;
        }
        set_resource_camera(camera_pitch, camera_yaw, new_x, new_y, new_z, new_dist, &player_config->camera);
        ot = &ordering_tables[buffer];
        sort_visible_player_models(ot);
        render_all_active_dice(ot);
        project_and_sort_all_board_cells(ot);
        project_and_draw_visible_board_walls(ot);
        draw_hud_slot_dice(ot);
        draw_hud_clock(ot, ot_limit);
        draw_hud_slot_panels(ot);
        c = rsin((ginfo.frame % 256) * 16);
        ((void (*)(GsOT *, int))draw_fading_color_cycle_banner)(ot, c / 64 + 96);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, ot);
        GsDrawOt(ot);
    }
cleanup:
    reset_actor_vertex_mime_block(winner + player_config->offset, 6);
    reset_actor_vertex_mime_block(winner + player_config->offset, 18);
    show_versus_result_animation(winner);
    player_config->camera = saved;
    update_resource_matrices();
    return 1;
}

/* 240-frame versus result sequence: checks perfect clear, animates camera and players, draws dice/banners, restores camera. */
int show_versus_result_animation(int winner_arg)
{
    short winner = winner_arg;
    struct RESOURCE_CAMERA saved_camera;
    int target_y;
    int speed;
    int anim;
    int perfect;
    int i;
    int buffer;

    perfect = 1;
    saved_camera = player_config->camera;
    if (winner >= 0 && players[winner].ridden_die_index >= 0)
        target_y = dice_pool[players[winner].ridden_die_index].coordinate.coord.t[1] - 500;
    else
        target_y = 1000;
    speed = 48;
    anim = 9;
    for (i = 1; i <= players[winner == 0].mode_counters[0]; i++) {
        if (players[winner].mode_counters[i] == 0)
            perfect = 0;
        if (players[winner == 0].mode_counters[i] > 0)
            perfect = 0;
    }
    if (winner == -1) {
        perfect = 0;
        play_demo_sound_effect(8);
        play_demo_sound_effect(9);
    }
    if (perfect) {
        start_left_sound_voice(6, ginfo.sound_volume / 2);
        anim = 8;
        start_right_sound_voice(7, ginfo.sound_volume / 2);
    }
    previous_active_player = winner;
    for (i = 0; i < 240; i++) {
        if (!poll_game_continue())
            break;
        if (any_player_pad_just_pressed(DD_PAD_START_CONFIRM))
            break;
        if (winner != -1 && i == 30)
            play_demo_sound_at_player(50, ginfo.sound_volume, 99, winner);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (perfect && i >= 200)
            set_paired_sound_stereo_volume(ginfo.sound_volume * (240 - i) / 160);
        if (winner >= 0) {
            if (players[winner].coordinate.coord.t[1] <= target_y) {
                players[winner].coordinate.coord.t[1] -= speed;
                speed -= 4;
            } else {
                players[winner].coordinate.coord.t[1] = target_y;
                speed = 48;
            }
            if (speed >= 0)
                set_mime_filter_input(winner, anim, 4096);
            else
                set_mime_filter_input(winner, anim, 0);
            players[winner].rotation.vy += 32;
            apply_rotation_to_coordinate(&players[winner].rotation, &players[winner].coordinate);
            set_mime_filter_input(winner == 0, 17, 0);
            set_mime_filter_input(winner == 0, 18, 0);
            set_mime_filter_input(winner == 0, 19, 0);
            if (i % 40 < 10)
                set_mime_filter_input(winner == 0, 17, 4096);
            else if (i % 40 < 20)
                set_mime_filter_input(winner == 0, 18, 4096);
            else if (i % 40 < 30)
                set_mime_filter_input(winner == 0, 19, 4096);
            else
                set_mime_filter_input(winner == 0, 18, 4096);
            update_mime_blend_weights(winner, i);
            update_mime_blend_weights(winner == 0, i);
            rebuild_actor_mime_vertices(winner + player_config->offset);
            rebuild_actor_mime_vertices((winner == 0) + player_config->offset);
            if (perfect)
                player_config->camera.distance -= 16 + speed * 8;
            else
                player_config->camera.distance -= 16;
            update_resource_view(player_config->width, player_config->depth, &player_config->camera);
            GsSetRefView2L(&resource_view);
        } else {
            player_config->camera.distance += i * 2;
            update_resource_view(player_config->width, player_config->depth, &player_config->camera);
            resource_view.rz += 16384;
            GsSetRefView2L(&resource_view);
        }
        sort_visible_player_models(&ordering_tables[buffer]);
        render_all_active_dice(&ordering_tables[buffer]);
        project_and_sort_all_board_cells(&ordering_tables[buffer]);
        if (winner != -1) {
            int dice_index = (i / 15) % players[winner].mode_counters[0];
            if (players[winner].mode_counters[dice_index + 1] > 0) {
                int icon_x;
                draw_rotated_hud_die_quad(get_hud_slot_panel_x(winner) + (icon_x = dice_index * 40 + 16), -164, players[winner].mode_counters[dice_index + 1], &ordering_tables[buffer], rsin((i % 15) * 4096 / 30) + 4096, 0, 5, 128);
            }
        }
        draw_hud_slot_dice(&ordering_tables[buffer]);
        draw_hud_clock(&ordering_tables[buffer], ot_limit);
        draw_hud_slot_panels(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (ginfo.frame == 0 && player_config->mode != 0) {
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 21 : -70, -55, MENU_CAPTION(114, time_up_text), 4096, 0, &ordering_tables[buffer], 4);
            if (i == 0)
                play_demo_sound_effect(68);
        }
        draw_round_result_label(0, winner, &ordering_tables[buffer]);
        if (perfect) {
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 42 : -140, 80, MENU_CAPTION(115, perfect_text), 8192, 0, &ordering_tables[buffer], i % 6);
            if (i == 0)
                play_demo_sound_effect(66);
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
    stop_left_sound_voice();
    stop_right_sound_voice();
    player_config->camera = saved_camera;
    resource_view.rz = 0;
    return 1;
}

/* Mode 2 camera sweep toward players[winner].position before show_multiplayer_round_results. */
int run_multiplayer_winner_camera_sweep(void)
{
    int unused_pad[8];
    int i, winner;
    int flag;
    int angle;
    int cam_x, cam_y, cam_z, cam_dist;
    int yaw_off;
    int buffer;
    int target_x, target_y, target_z;
    struct RESOURCE_CAMERA saved_camera;
    int pitch;
    int yaw;
    saved_camera = player_config->camera;
    winner = get_leading_player_notice_index();
    flag = 0;
    for (i = 0; i < player_config->player_count; i++) {
        if (i == winner) continue;
        if (players[i].active <= 0) continue;
        clear_player_mime_filter_inputs(i);
        set_actor_animation_scale(i + player_config->offset, 18, 4096);
    }
    if (winner >= 0) {
        players[winner].object.attribute = 0;
        clear_player_mime_filter_inputs(winner);
        set_actor_animation_scale(winner + player_config->offset, 7, 4096);
    }
    target_x = players[winner].coordinate.coord.t[0];
    target_y = players[winner].coordinate.coord.t[1];
    target_z = players[winner].coordinate.coord.t[2];
    i = 0;
    for (;;) {
        if (!poll_game_continue()) { flag = 1; break; }
        if (!any_player_pad_just_pressed(DD_PAD_START_CONFIRM)) { if (winner == -1) break; }
        else {
            if (winner < 0) break;
            if (players[winner].wins < mode_configs[2].kind - 1) break;
            if (winner == -1) break;
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        pitch = saved_camera.pitch;
        angle = i * 4096 / 120;
        cam_x = saved_camera.x + ((saved_camera.x - target_x) * (rcos(angle) - 4096)) / 8192;
        cam_y = ((saved_camera.y - target_y) * (rcos(angle) - 4096)) / 8192;
        cam_z = saved_camera.z + ((saved_camera.z - target_z) * (rcos(angle) - 4096)) / 8192;
        cam_dist = saved_camera.distance + ((saved_camera.distance - 10000) * (rcos(angle) - 4096)) / 8192;
        if (i < 60) {
            yaw_off = (rcos(angle) - 4096) / 4 + 4096;
            yaw = saved_camera.yaw + yaw_off;
        } else {
            yaw_off = (4096 - rcos(angle)) / 4 + 4096;
            yaw = saved_camera.yaw + yaw_off;
        }
        set_resource_camera(pitch, yaw, cam_x, cam_y, cam_z, cam_dist, &player_config->camera);
        sort_visible_player_models(&ordering_tables[buffer]);
        render_filtered_active_dice(&ordering_tables[buffer]);
        prepare_and_sort_board_squares(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (display_state.ready) draw_status_wheel(&ordering_tables[buffer], ot_limit, 1);
        else draw_status_panels(&ordering_tables[buffer], ot_limit, 1);
        draw_hud_clock(&ordering_tables[buffer], ot_limit);
        ((void (*)(GsOT *, int))draw_fading_color_cycle_banner)(&ordering_tables[buffer], rsin((ginfo.frame % 256) * 16) / 64 + 96);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        i++;
        if (i >= 60) break;
    }
    if (flag) return -2;
    return show_multiplayer_round_results();
}

/* Mode 3 end-of-puzzle result screen, camera pull-back, and next-stage update. */
int show_puzzle_results_and_advance(void)
{
    char text[24];
    struct RESOURCE_CAMERA saved_camera;
    short cleared = 0;
    short stage;
    int i;
    int remaining;
    int buffer;
    saved_camera = player_config->camera;
    stage = (u_short)ginfo.stage;
    if (players[active_player].active != 0) {
        if (stage > 0) {
            set_actor_animation_scale(player_config->offset + active_player, rand() % 5 + 6, 4096);
            if (players[active_player].mode_counters[7] > 0) {
                if (display_state.enabled[stage - 1] >= 0) {
                    display_state.enabled[stage - 1] = -players[active_player].mode_counters[7];
                } else if (-display_state.enabled[stage - 1] < players[active_player].mode_counters[7]) {
                    display_state.enabled[stage - 1] = -players[active_player].mode_counters[7];
                }
            } else if (display_state.enabled[stage - 1] >= 0) {
                display_state.enabled[stage - 1] = 2;
            }
            for (i = ((stage - 1) / 10) * 10; i < ((stage - 1) / 10) * 10 + 10; i++) {
                if (display_state.enabled[i] == 2 || display_state.enabled[i] < 0) {
                    cleared++;
                }
            }
            if (cleared >= 8 && ginfo.stage < 91) {
                for (i = ((stage - 1) / 10) * 10 + 10; i < ((stage - 1) / 10) * 10 + 20; i++) {
                    if (display_state.enabled[i] == 0) {
                        display_state.enabled[i] = 1;
                    }
                }
            }
        } else if (stage < 0) {
            set_actor_animation_scale(player_config->offset + active_player, rand() % 5 + 6, 4096);
            if (dice_pool[0].state == DIE_STATE_SINKING && dice_pool[0].orientation_code / 1000 == 6 &&
                players[active_player].mode_counters[7] >= 5) {
                if (get_puzzle_status(stage) < 3) {
                    set_puzzle_status(stage, 3);
                }
            } else if (dice_pool[0].state == DIE_STATE_SINKING && dice_pool[0].orientation_code / 1000 == 6) {
                if (get_puzzle_status(stage) < 2) {
                    set_puzzle_status(stage, 2);
                }
            } else {
                if (get_puzzle_status(stage) <= 0) {
                    set_puzzle_status(stage, 1);
                }
            }
        }
    }
    if (players[active_player].active == 0) {
        play_demo_sound_effect(67);
    } else {
        play_demo_sound_effect(players[active_player].mode_counters[7] > 0 ? 48 : 49);
        ((void (*)(int, int, int, int))start_left_sound_voice)(17, ginfo.sound_volume, 0, 0);
    }
    remaining = 1000 - count_puzzles_above_status(0);
    count_puzzles_above_status(1);
    for (i = 180; i > 0; i--) {
        if (!poll_game_continue()) break;
        if (player_pad_just_pressed(active_player, DD_PAD_START_CONFIRM)) break;
        if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) break;
        if (i < 60) {
            set_resource_camera((i * i * (saved_camera.pitch + 1024)) / 7200 - 1024,
                saved_camera.yaw, saved_camera.x, saved_camera.y, saved_camera.z, saved_camera.distance, &player_config->camera);
        } else if (i < 120) {
            set_resource_camera(saved_camera.pitch + ((saved_camera.pitch + 1024) * (120 - i) * (i - 120)) / 7200,
                saved_camera.yaw, saved_camera.x, saved_camera.y, saved_camera.z, saved_camera.distance, &player_config->camera);
        }
        position_and_scale_player_die_display(0);
        if (i == 120 && players[active_player].active != 0) {
            play_demo_sound_effect(players[active_player].mode_counters[7] > 0 ? 65 : 63);
        }
        if (players[active_player].active != 0 && players[active_player].mode_counters[7] > 0) {
            if (i == 120) {
                stop_left_sound_voice();
                start_left_sound_voice(6, ginfo.sound_volume / 2);
                start_right_sound_voice(7, ginfo.sound_volume / 2);
            }
            if (i < 31) {
                set_paired_sound_stereo_volume((ginfo.sound_volume * i) / 120);
            }
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        sort_visible_player_models(&ordering_tables[buffer]);
        render_all_active_dice(&ordering_tables[buffer]);
        project_and_sort_all_board_cells(&ordering_tables[buffer]);
        project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        update_and_draw_progress_particles(&ordering_tables[buffer]);
        draw_puzzle_stage_and_selection_hud(&ordering_tables[buffer]);
        draw_hud_step_count(&ordering_tables[buffer]);
        tint_menu_marker_sprites(active_player, 128);
        draw_menu_marker_sprites(-270, -170, 92, &ordering_tables[buffer]);
        draw_fading_color_cycle_banner(&ordering_tables[buffer]);
        if (i > 120 && players[active_player].active != 0) {
            draw_scaled_setup_panel_sprite(&ordering_tables[buffer], 4096, active_player, 64);
        }
        if (players[active_player].active == 0) {
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 30 : -100, 0, MENU_CAPTION(116, again_text), 8192, 0, &ordering_tables[buffer], 5);
            if (ginfo.stage < 0 && remaining > 0) {
                DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 13 : -39, 50, MENU_CAPTION(117, remaining_text), 4096, 0, &ordering_tables[buffer], 5);
                sprintf(text, result_number_format, remaining);
                draw_scaled_text((remaining < 1000 ? -26 : -39) + (remaining < 100 ? 13 : 0) + (remaining < 10 ? 13 : 0),
                    90, text, 4096, 0, &ordering_tables[buffer], 5);
            }
        } else if (i < 120) {
            if (players[active_player].mode_counters[7] > 0) {
                DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 34 : -200, 0, MENU_CAPTION(118, excellent_text), 8192, 0, &ordering_tables[buffer], 5);
            } else {
                DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 30 : -100, 0, MENU_CAPTION_EXT(135, clear_text), 8192, 0, &ordering_tables[buffer], 5);
            }
            if (ginfo.stage < 0) {
                if (remaining > 0) {
                    DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 13 : -39, 50, MENU_CAPTION(117, remaining_text), 4096, 0, &ordering_tables[buffer], 5);
                    sprintf(text, result_number_format, remaining);
                    draw_scaled_text((remaining < 1000 ? -26 : -39) + (remaining < 100 ? 13 : 0) + (remaining < 10 ? 13 : 0),
                        90, text, 4096, 0, &ordering_tables[buffer], 5);
                } else {
                    DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 6 : -121, 50, MENU_CAPTION(82, congratulations), 2730, 0, &ordering_tables[buffer], 5);
                }
            }
        }
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsDrawOt(&ordering_tables[buffer]);
    }
    player_config->camera = saved_camera;
    update_resource_matrices();
    if (players[active_player].active > 0 && stage < 0) {
        ginfo.stage--;
        ginfo.stage = ginfo.stage < -999 ? -999 : (ginfo.stage > -1 ? -1 : ginfo.stage);
    } else {
        if (players[active_player].active != 0 && display_state.enabled[stage] == 1) {
            ginfo.stage = stage + 1;
        } else {
            ginfo.stage = stage;
        }
    }
    stop_left_sound_voice();
    stop_right_sound_voice();
    if (cleared == 10) {
        check_gallery_stage_group_unlock(stage);
    }
    return first_player_holds_start_select() == 0;
}

#if !DD_HAS_MULTI_LANGUAGE
char time_up_text[] = "TIME UP";
char perfect_text[] = "PERFECT";
char again_text[] = "AGAIN";
char remaining_text[] = "REST";
#endif
char result_number_format[] = "%d";
#if !DD_HAS_MIDPOINT_TEXT
char clear_text[] = "CLEAR";
#endif
