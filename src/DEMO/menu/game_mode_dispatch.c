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
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd.h"
#include "dd/resource.h"
#include "dd/font.h"
/* Shut down demo playback and load the next executable. If execution continues, dispatch results by mode: 0 score, 1 versus, 2 multiplayer, 3 puzzle. */
int exit_demo_mode(int next_movie)
{
    int result;
    struct RESOURCE_CAMERA camera;
    restore_first_mime_model_vertices();
    SetDispMask(0);
    CdControlB(CdlPause, 0, 0);
    CdFlush();
    VSync(15);
    while (CdControlB(CdlSetmode, (u_char *)0x84, 0) != 1);
    VSync(15);
    stop_all_demo_spu_voices();
    SsSetMVol(0, 0);
    shutdown_demo_sound_system();
    StopTAP();
    ResetGraph(3);
    StopCallback();
    VSync(3);
    patch();
    if (next_movie)
        LoadExec(DEMO_NEXT_MOVIE, 0x801FFFF0, 0x8000);
    else
        LoadExec(DEMO_NEXT_TITLE, 0x801FFFF0, 0x8000);
    if (ginfo.mode != GAME_MODE_PUZZLE) cd_mute();
    demo_end_replay();
    switch (ginfo.mode) {
    case GAME_MODE_TRIAL:
        play_demo_dice_scatter_outro();
        break;
    case GAME_MODE_BATTLE:
        play_demo_versus_result_sweep();
        break;
    case GAME_MODE_WARS:
        play_demo_sound_effect(3);
        camera = player_config->camera;
        result = play_demo_multiplayer_result_sweep();
        if (result != -1) {
            game_menu_active = JOIN_AFTER_RESULTS;
            player_config->camera = camera;
            show_match_winner_menu(result);
        } else {
            player_config->camera = camera;
            update_resource_matrices();
            return 1;
        }
        break;
    case GAME_MODE_PUZZLE:
        play_demo_puzzle_stage_outro();
        break;
    }
}

/* Mode 0 outro: scatter dice and players with random velocities while spinning yaw and shrinking projection. */
void play_demo_dice_scatter_outro(void)
{
    int unused_pad[8];
    struct RESOURCE_CAMERA saved;
    int dx[100], dy[100], dz[100];
    int anim_pitch, anim_yaw, anim_x, anim_y, anim_z, anim_dist;
    int i, buffer, frame, proj;

    saved = player_config->camera;
    anim_yaw = saved.yaw;
    anim_pitch = saved.pitch;
    anim_x = saved.x;
    anim_y = saved.y;
    anim_z = saved.z;
    anim_dist = saved.distance;
    proj = 1000;
    for (i = 0; i < player_config->object_count; i++) {
        dx[i] = rand() % 33 - 16;
        dy[i] = -rand() % 33;
        dz[i] = rand() % 33 - 16;
    }
    play_demo_sound_effect(60);
    clear_demo_player_mime_inputs(0);
    clear_demo_player_mime_inputs(1);
    set_actor_animation_scale(player_config->offset, 12, 4096);
    set_actor_animation_scale(player_config->offset + 1, 12, 4096);
    frame = 0;
    while (1) {
        if (!poll_demo_pads())
            break;
        if (demo_any_player_pad_just_pressed(32))
            break;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        for (i = 0; i < player_config->object_count; i++) {
            demo_dice_pool[i].coordinate.coord.t[0] += dx[i];
            demo_dice_pool[i].coordinate.coord.t[1] += dy[i];
            demo_dice_pool[i].coordinate.coord.t[2] += dz[i];
            demo_dice_pool[i].rotation.vx += (short)dx[i];
            demo_dice_pool[i].rotation.vy += (short)dy[i];
            if (dx[i] >= 0)
                dx[i]++;
            else
                dx[i]--;
            dy[i]--;
            if (dz[i] >= 0)
                dz[i]++;
            else
                dz[i]--;
            demo_apply_rotation_to_coordinate(&demo_dice_pool[i].rotation, &demo_dice_pool[i].coordinate, DIE_STATE_STANDING);
        }
        for (i = 0; i < player_config->player_count; i++) {
            players[i].coordinate.coord.t[0] += dx[i];
            players[i].coordinate.coord.t[1] += dy[i];
            players[i].coordinate.coord.t[2] += dz[i];
            players[i].rotation.vx += (short)dx[i];
            players[i].rotation.vy += (short)dy[i];
            demo_apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate, DIE_STATE_STANDING);
        }
        anim_yaw += frame;
        proj -= frame / 6;
        if (proj < 0)
            break;
        GsSetProjection(proj);
        set_resource_camera(anim_pitch, anim_yaw, anim_x, anim_y, anim_z, anim_dist, &player_config->camera);
        frame++;
        sort_visible_player_models(&ordering_tables[buffer]);
        sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
        project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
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
    show_demo_score_results();
}

/* Play a skippable camera drift, restore the saved view, then show the score results. */
void demo_camera_flythrough(void)
{
    int camera_path[8];
    struct RESOURCE_CAMERA camera = player_config->camera;
    int pitch = camera.pitch;
    int yaw = camera.yaw;
    int x = camera.x;
    int y = camera.y;
    int z = camera.z;
    int distance = camera.distance;
    int i, buffer, drift;

    for (i = 0; i < 120; i++) {
        if (!poll_demo_pads()) break;
        if (demo_any_player_pad_just_pressed(0x20)) break;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (i == 60) {
            drift = rand() % 50 + 50;
            if (rand() & 1) drift = -drift;
            play_demo_sound_effect(60);
        }
        if (i >= 61) {
            x += drift;
            y -= (i - 75) << 4;
            z += drift;
        }
        set_resource_camera(pitch, yaw, x, y, z, distance, &player_config->camera);
        sort_visible_player_models(&ordering_tables[buffer]);
        if (i < 60 && (i / 10) & 1) {
            sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
            project_and_sort_all_board_cells(&ordering_tables[buffer]);
            demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
    player_config->camera = camera;
    update_resource_matrices();
    show_demo_score_results();
}

/* Mode 1 winner camera sweep: zoom camera toward winner while playing victory animation and rendering scene. */
int play_demo_versus_result_sweep(void)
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
    winner = resolve_demo_two_player_winner_index();
    if (winner != -1) {
        if (players[winner].wins < 100)
            players[winner].wins++;
    }
    play_demo_sound_effect(3);
    if (winner == -1) {
        show_demo_versus_results(winner);
        player_config->camera = saved;
        update_resource_matrices();
        return 1;
    }
    pitch = players[winner].coordinate.coord.t[0];
    yaw = players[winner].coordinate.coord.t[2];
    is_first = winner == 0;
    active_player = is_first;
    clear_demo_player_mime_inputs(winner);
    clear_demo_player_mime_inputs(is_first);
    set_actor_animation_scale(winner + player_config->offset, 6, 4096);
    frame = 0;
    set_actor_animation_scale(player_config->offset + is_first, 18, 2048);
    for (; frame < 60; frame++) {
        ot_limit = 0;
        if (!poll_demo_pads())
            break;
        if (demo_any_player_pad_just_pressed(32))
            break;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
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
        sort_demo_dice_with_state_lighting(ot);
        project_and_sort_all_board_cells(ot);
        demo_project_and_draw_visible_board_walls(ot);
        draw_hud_slot_dice_and_advance_counters(ot);
        demo_draw_hud_clock(ot, ot_limit);
        demo_draw_hud_slot_panels(ot);
        c = rsin((ginfo.frame % 256) * 16);
        ((void (*)(GsOT *, int))draw_color_cycling_banner)(ot, c / 64 + 96);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, ot);
        GsDrawOt(ot);
    }
    reset_actor_vertex_mime_block(winner + player_config->offset, 6);
    reset_actor_vertex_mime_block(winner + player_config->offset, 18);
    show_demo_versus_results(winner);
    player_config->camera = saved;
    update_resource_matrices();
    return 1;
}

/* Versus result sequence: checks for a perfect clear, lifts and spins the
 * winner over 240 frames while the camera closes in, and shows the winner's
 * collected slot icons, TIME UP and PERFECT banners. */
int show_demo_versus_results(int winner_arg)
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
        target_y = demo_dice_pool[players[winner].ridden_die_index].coordinate.coord.t[1] - 500;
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
        start_demo_left_sound_voice(6, ginfo.sound_volume / 2);
        anim = 8;
        start_demo_right_sound_voice(7, ginfo.sound_volume / 2);
    }
    previous_active_player = winner;
    for (i = 0; i < 240; i++) {
        if (!poll_demo_pads())
            break;
        if (demo_any_player_pad_just_pressed(32))
            break;
        if (winner != -1 && i == 30)
            play_demo_sound_at_player(50, ginfo.sound_volume, 99, winner);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (perfect && i >= 200)
            set_demo_paired_sound_stereo_volume(ginfo.sound_volume * (240 - i) / 80);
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
            demo_apply_rotation_to_coordinate(&players[winner].rotation, &players[winner].coordinate, DIE_STATE_STANDING);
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
        sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
        project_and_sort_all_board_cells(&ordering_tables[buffer]);
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (winner != -1) {
            int dice_index = (i / 15) % players[winner].mode_counters[0];
            if (players[winner].mode_counters[dice_index + 1] > 0) {
                int icon_x;
                draw_rotated_hud_die_quad(get_hud_slot_panel_x(winner) + (icon_x = dice_index * 40 + 16), -164, players[winner].mode_counters[dice_index + 1], &ordering_tables[buffer], rsin((i % 15) * 4096 / 30) + 4096, 0, 5, 128);
            }
        }
        draw_hud_slot_dice_and_advance_counters(&ordering_tables[buffer]);
        demo_draw_hud_clock(&ordering_tables[buffer], ot_limit);
        demo_draw_hud_slot_panels(&ordering_tables[buffer]);
        if (ginfo.frame == 0 && player_config->mode != 0) {
            draw_scaled_palette_text(-70, -55, round_result_banner_text, 4096, 0, &ordering_tables[buffer], 4);
            if (i == 0)
                play_demo_sound_effect(68);
        }
        draw_hud_match_result(0, winner, &ordering_tables[buffer]);
        if (perfect) {
            draw_scaled_palette_text(-140, 80, perfect_text, 8192, 0, &ordering_tables[buffer], i % 6);
            if (i == 0)
                play_demo_sound_effect(66);
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
    stop_demo_left_sound_voice();
    stop_demo_right_sound_voice();
    player_config->camera = saved_camera;
    resource_view.rz = 0;
    return 1;
}

int play_demo_multiplayer_result_sweep(void)
{
    int unused[8];
    struct RESOURCE_CAMERA saved;
    int active;
    int i;
    int buffer;
    int angle;
    int cx, cy, cz, cd;
    int px, py;
    int yaw_off;
    int pitch, yaw;
    saved = player_config->camera;
    active = get_leading_player_notice_index();
    for (i = 0; i < player_config->player_count; i++) {
        if (i == active)
            continue;
        if (players[i].active <= 0)
            continue;
        clear_demo_player_mime_inputs(i);
        set_actor_animation_scale(i + player_config->offset, 18, 4096);
    }
    if (active >= 0) {
        players[active].object.attribute = 0;
        clear_demo_player_mime_inputs(active);
        set_actor_animation_scale(active + player_config->offset, 7, 4096);
    }
    px = players[active].coordinate.coord.t[0];
    py = players[active].coordinate.coord.t[2];
    for (i = 0; i < 60; i++) {
        if (!poll_demo_pads())
            break;
        if (demo_any_player_pad_just_pressed(32))
            break;
        if (active == -1)
            break;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        pitch = saved.pitch;
        angle = i * 4096 / 120;
        cx = saved.x + (saved.x - px) * (rcos(angle) - 4096) / 8192;
        cy = saved.y + (rcos(angle) - 4096) * 600 / 8192;
        cz = saved.z + (saved.z - py) * (rcos(angle) - 4096) / 8192;
        cd = saved.distance + (saved.distance - 10000) * (rcos(angle) - 4096) / 8192;
        if (i < 60) {
            yaw_off = (rcos(angle) - 4096) / 4 + 4096;
            yaw = saved.yaw + yaw_off;
        } else {
            yaw_off = (4096 - rcos(angle)) / 4 + 4096;
            yaw = saved.yaw + yaw_off;
        }
        set_resource_camera(pitch, yaw, cx, cy, cz, cd, &player_config->camera);
        sort_visible_player_models(&ordering_tables[buffer]);
        sort_demo_player_associated_dice(&ordering_tables[buffer]);
        project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        if (display_state.ready)
            draw_status_wheel(&ordering_tables[buffer], ot_limit, 1);
        else
            draw_status_panels(&ordering_tables[buffer], ot_limit, 1);
        demo_draw_hud_clock(&ordering_tables[buffer], ot_limit);
        ((void (*)(GsOT *, int))draw_color_cycling_banner)(&ordering_tables[buffer], rsin((ginfo.frame % 256) * 16) / 64 + 96);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
    if (active >= 0)
        reset_actor_vertex_mime_block(active + player_config->offset, 7);
    return show_round_winner();
}

/* Mode 3 outro: update puzzle stage rank/unlock state and animate camera back with grade banner. */
int play_demo_puzzle_stage_outro(void)
{
    int unused_pad[6];
    struct RESOURCE_CAMERA saved;
    short stage;
    short count;
    int i, buffer, block;

    saved = player_config->camera;
    stage = ginfo.stage;
    count = 0;
    if (players[0].active != 0) {
        set_actor_animation_scale(player_config->offset, rand() % 4 + 6, 4096);
        if (players[0].mode_counters[7] > 0) {
            if (display_state.enabled[stage - 1] >= 0) {
                display_state.enabled[stage - 1] = -players[0].mode_counters[7];
            } else if (-display_state.enabled[stage - 1] < players[0].mode_counters[7]) {
                display_state.enabled[stage - 1] = -players[0].mode_counters[7];
            }
        } else {
            if (display_state.enabled[stage - 1] >= 0)
                display_state.enabled[stage - 1] = 2;
        }
        block = (stage - 1) / 10;
        for (i = block * 10; i < block * 10 + 10; i++) {
            if (display_state.enabled[i] == 2 || display_state.enabled[i] < 0)
                count++;
        }
        if (count >= 8 && ginfo.stage < 90) {
            for (i = (stage - 1) / 10 * 10 + 10; i < (stage - 1) / 10 * 10 + 20; i++) {
                if (display_state.enabled[i] == 0)
                    display_state.enabled[i] = 1;
            }
        }
    }
    if (players[0].active == 0) {
        play_demo_sound_effect(67);
    } else {
        play_demo_sound_effect(players[0].mode_counters[7] > 0 ? 48 : 49);
        ((void (*)(int, int, int, int))start_demo_left_sound_voice)(17, ginfo.sound_volume, 0, 0);
    }
    for (i = 180; i > 0; i--) {
        if (!poll_demo_pads())
            break;
        if (demo_player_pad_just_pressed(0, 32))
            break;
        if (demo_player_pad_just_pressed(0, 64))
            break;
        if (i < 60) {
            set_resource_camera(
                i * i * (saved.pitch + 1024) / 7200 - 1024,
                saved.yaw, saved.x, saved.y, saved.z, saved.distance,
                &player_config->camera);
        } else if (i < 120) {
            set_resource_camera(
                saved.pitch + (saved.pitch + 1024) * (120 - i) * (i - 120) / 7200,
                saved.yaw, saved.x, saved.y, saved.z, saved.distance,
                &player_config->camera);
        }
        demo_position_and_scale_player_die_display(0);
        if (i == 120 && players[0].active != 0) {
            play_demo_sound_effect(players[0].mode_counters[7] > 0 ? 65 : 63);
        }
        if (players[0].active != 0 && players[0].mode_counters[7] > 0) {
            if (i == 120) {
                stop_demo_left_sound_voice();
                start_demo_left_sound_voice(6, ginfo.sound_volume / 2);
                start_demo_right_sound_voice(7, ginfo.sound_volume / 2);
            }
            if (i < 31) {
                set_demo_paired_sound_stereo_volume(ginfo.sound_volume * i / 60);
            }
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        sort_visible_player_models(&ordering_tables[buffer]);
        sort_demo_dice_with_state_lighting(&ordering_tables[buffer]);
        project_and_sort_all_board_cells(&ordering_tables[buffer]);
        demo_project_and_draw_visible_board_walls(&ordering_tables[buffer]);
        player_config->draw_overlay(&ordering_tables[buffer]);
        if (i >= 121 && players[0].active != 0) {
            draw_stretched_setup_panel(&ordering_tables[buffer], 4096, 0, 64);
        }
        if (players[0].active == 0) {
            draw_scaled_palette_text(-100, 0, again_text, 8192, 0, &ordering_tables[buffer], 5);
        } else if (i < 120) {
            if (players[0].mode_counters[7] > 0) {
                draw_scaled_palette_text(-200, 0, "EXCELLENT", 8192, 0, &ordering_tables[buffer], 5);
            } else {
                draw_scaled_palette_text(-100, 0, clear_text, 8192, 0, &ordering_tables[buffer], 5);
            }
        }
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsDrawOt(&ordering_tables[buffer]);
    }
    player_config->camera = saved;
    update_resource_matrices();
    if (players[0].active != 0 && display_state.enabled[stage] == 1)
        ginfo.stage = stage + 1;
    else
        ginfo.stage = stage;
    stop_demo_left_sound_voice();
    stop_demo_right_sound_voice();
    if (count == 10)
        check_demo_gallery_stage_group_unlock(stage);
    return 1;
}

/* Apply pending scores and display the mode-specific score and level summary until confirmation or demo interruption. */
void show_demo_score_results(void)
{
    int buffer;
    int y = -100;
    char text[24];

    if (score_pending[0] > 0)
        players[0].score += score_pending[0];
    if (score_pending[1] > 0)
        players[1].score += score_pending[1];
    if (player_config->kind == 1 && ginfo.frame <= 0)
        play_demo_sound_effect(68);
    for (;;) {
        if (!poll_demo_pads()) break;
        if (demo_any_player_pad_just_pressed(0x20)) {
            if (player_config->kind == 1)
                ginfo.frame = player_config->mode * 3600 - ginfo.frame;
            play_demo_sound_effect(33);
            cd_play(8);
            enter_demo_trial_records_and_show_rankings();
            break;
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_scaled_effect_square(0, 0, 8192, 100, &ordering_tables[buffer]);
        if (player_config->kind == 0)
            draw_scaled_palette_text(-62, -170, endless_text, 3276, 0, &ordering_tables[buffer], 4);
        else if (player_config->kind == 1)
            draw_scaled_palette_text(-112, -170, "TIME LIMITED", 3276, 0, &ordering_tables[buffer], 4);
        else if (player_config->kind == 2)
            draw_scaled_palette_text(-94, -170, "EXHIBITION", 3276, 0, &ordering_tables[buffer], 4);
        if (player_config->kind == 1) y = -50;
        draw_scaled_palette_text(-78, y, score_label_text, 6144, 0, &ordering_tables[buffer], 5);
        sprintf(text, score_format, players[0].score);
        if (players[0].active) {
            if (players[1].active)
                draw_scaled_palette_text(-65, y + 60, text, 5120, 0, &ordering_tables[buffer], 5);
            else
                draw_scaled_palette_text(-65, y + 60, text, 5120, 0, &ordering_tables[buffer], 0);
        } else if (players[1].active)
            draw_scaled_palette_text(-65, y + 60, text, 5120, 0, &ordering_tables[buffer], 1);
        if (player_config->kind != 1) {
            draw_scaled_palette_text(-78, 32, level_label_text, 6144, 0, &ordering_tables[buffer], 5);
            sprintf(text, level_format, ginfo.level);
            draw_scaled_palette_text(-16, 92, text, 5120, 0, &ordering_tables[buffer], 5);
        }
        draw_scaled_palette_text(-62, 160, result_continue_prompt_text, 3276, 0, &ordering_tables[buffer], 3);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
}

char round_result_banner_text[] = "TIME UP";
char perfect_text[] = "PERFECT";
char again_text[] = "AGAIN";
char clear_text[] = "CLEAR";
char endless_text[] = "ENDLESS";
char score_label_text[] = "SCORE";
char score_format[] = "%05d";
char level_label_text[] = "LEVEL";
char level_format[] = "%02d";
char result_continue_prompt_text[] = "PRESS ;";
