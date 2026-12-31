/* Older result-grade unit, before the aggregate-grade helper was added. */
#include "dd/hud.h"
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/effects.h"
#include "dd/demo.h"
#include "dd/tim_slots.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libetc.h>
#include <stdio.h>
#include <stdlib.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/resource.h"
#include "dd/sound.h"
int demo_grade_result_metric(int kind, int score, int count, int time)
{
    switch (kind) {
    case METRIC_SCORE:
        if (score >= 100000) return 0;
        else if (score >= 50000) return 1;
        else if (score >= 10000) return 2;
        else if (score >= 1000) return 3;
        else return 4;
    case METRIC_COUNT:
        if (count >= 50) return 0;
        else if (count >= 30) return 1;
        else if (count >= 10) return 2;
        else if (count >= 5) return 3;
        else return 4;
    case METRIC_TIME:
        if (time >= 3000) return 0;
        else if (time >= 500) return 1;
        else if (time >= 250) return 2;
        else if (time >= 100) return 3;
        else return 4;
    }
}

/* Write three grades in score, maximum chain and best chain score order. Grades 0 through 4 correspond to X, A, B, C and D. */
void format_result_grades(char *text, int score, int count, int time)
{
    int i, grade;
    for (i = 0; i < 3; i++) {
        grade = demo_grade_result_metric(i, score, count, time);
        switch (grade) {
        case GRADE_X: text[i] = 'X'; break;
        case GRADE_A: text[i] = 'A'; break;
        case GRADE_B: text[i] = 'B'; break;
        case GRADE_C: text[i] = 'C'; break;
        case GRADE_D: text[i] = 'D'; break;
        }
    }
    text[3] = 0;
}

/* Pack the score, maximum chain and best chain score grades into the hundreds, tens and units digits respectively. */
int pack_result_grades(int score, int count, int time)
{
    int i, grades[3];
    for (i = 0; i < 3; i++) grades[i] = demo_grade_result_metric(i, score, count, time);
    return grades[0] * 100 + grades[1] * 10 + grades[2];
}

void demo_format_packed_result_grades(char *text, int packed)
{
    int i, grades[3];
    grades[0] = packed / 100;
    packed %= 100;
    grades[1] = packed / 10;
    grades[2] = packed % 10;
    for (i = 0; i < 3; i++) {
        switch (grades[i]) {
        case 0: text[i] = 'X'; break;
        case 1: text[i] = 'A'; break;
        case 2: text[i] = 'B'; break;
        case 3: text[i] = 'C'; break;
        case 4: text[i] = 'D'; break;
        }
    }
    text[3] = 0;
}

static char statistics_data_title[8] = "DATA";
static char statistics_time_label[8] = "TIME";
static char statistics_unavailable_level_text[4] = "\\\\";
static char statistics_maximum_chain_initials[8] = "M    C";
static char statistics_score_initial[4] = { 83, 0, 0, 0 };
static char statistics_maximum_suffix[8] = "AXIMUM";
static char statistics_chain_suffix[8] = "HAIN";
static char statistics_score_suffix[8] = "CORE";
static char statistics_dice_label[8] = "DICE";
static char statistics_average_label[8] = "AVERAGE";
/* Records screen after a game: level, maximum chain, maximum score, score,
 * and per player the dice counts by face and the average face, until the
 * player confirms (without count clamps or score grades). */
void show_postgame_statistics(void)
{
    int buffer, i, y;
    for (;;) {
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_scaled_effect_square(0, 0, 8192, 100, &ordering_tables[buffer]);
        draw_scaled_palette_text(-52, -180, statistics_data_title, 5461, 0, &ordering_tables[buffer], 4);
        draw_scaled_palette_text(-180, -150, statistics_time_label, 3276, 0, &ordering_tables[buffer], 5);
        draw_extended_game_clock(48, -158, &ordering_tables[buffer]);
        draw_scaled_palette_text(-180, -122, level_label_text, 3276, 0, &ordering_tables[buffer], 5);
        if (player_config->kind == 1)
            draw_scaled_palette_text(96, -119, statistics_unavailable_level_text, 2730, 0, &ordering_tables[buffer], 5);
        else
            draw_scaled_hud_digits_to_ot(96, -119, ginfo.level, 2, &ordering_tables[buffer], 5, 4096);
        draw_scaled_palette_text(-180, -94, "MAX CHAIN", 3276, 0, &ordering_tables[buffer], 5);
        if (players[0].best_chain > players[1].best_chain)
            draw_scaled_hud_digits_to_ot(88, -91, players[0].best_chain, 3, &ordering_tables[buffer], 5, 4096);
        else if (players[0].best_chain < players[1].best_chain)
            draw_scaled_hud_digits_to_ot(88, -91, players[1].best_chain, 3, &ordering_tables[buffer], 5, 4096);
        else
            draw_scaled_hud_digits_to_ot(88, -91, players[0].best_chain, 3, &ordering_tables[buffer], 5, 4096);
        draw_scaled_palette_text(-180, -66, statistics_maximum_chain_initials, 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_palette_text(-4, -66, statistics_score_initial, 3276, 0, &ordering_tables[buffer], 5);
        draw_small_palette_text(-164, -62, statistics_maximum_suffix, &ordering_tables[buffer], 6);
        draw_small_palette_text(-64, -62, statistics_chain_suffix, &ordering_tables[buffer], 6);
        draw_small_palette_text(12, -62, statistics_score_suffix, &ordering_tables[buffer], 6);
        if (players[0].best_match_score > players[1].best_match_score)
            draw_scaled_hud_digits_to_ot(72, -63, players[0].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        else if (players[0].best_match_score < players[1].best_match_score)
            draw_scaled_hud_digits_to_ot(72, -63, players[1].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        else
            draw_scaled_hud_digits_to_ot(72, -63, players[0].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        draw_scaled_palette_text(-180, -38, score_label_text, 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_hud_digits_to_ot(72, -35, players[0].score, 5, &ordering_tables[buffer], 5, 4096);
        draw_scaled_palette_text(-180, -10, statistics_dice_label, 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_palette_text(-180, 166, statistics_average_label, 3276, 0, &ordering_tables[buffer], 5);
        if (players[0].active) {
            if (players[1].active) {
                for (i = 0; i < 6; i++)
                    draw_rotated_hud_die_quad(-4, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
                draw_scaled_hud_digits_to_ot(36, -7, players[0].mode_counters[0], 4, &ordering_tables[buffer], 0, 4096);
                draw_scaled_hud_digits_to_ot(124, -7, players[1].mode_counters[0], 4, &ordering_tables[buffer], 1, 4096);
                for (i = 0; i < 6; i++) {
                    y = i * 24 + 20;
                    draw_scaled_hud_digits_to_ot(40, y, players[0].mode_counters[i + 1], 4, &ordering_tables[buffer], 0, 3686);
                    draw_scaled_hud_digits_to_ot(128, y, players[1].mode_counters[i + 1], 4, &ordering_tables[buffer], 1, 3686);
                }
                if (players[0].mode_counters[0] > 0)
                    draw_scaled_hud_digits_to_ot(36, 169, (players[0].mode_counters[1] + players[0].mode_counters[2] * 2 + players[0].mode_counters[3] * 3 +
                        players[0].mode_counters[4] * 4 + players[0].mode_counters[5] * 5 + players[0].mode_counters[6] * 6) /
                        players[0].mode_counters[0], 4, &ordering_tables[buffer], 0, 4096);
                else
                    draw_scaled_hud_digits_to_ot(36, 169, 0, 4, &ordering_tables[buffer], 0, 4096);
                if (players[1].mode_counters[0] > 0)
                    draw_scaled_hud_digits_to_ot(124, 169, (players[1].mode_counters[1] + players[1].mode_counters[2] * 2 + players[1].mode_counters[3] * 3 +
                        players[1].mode_counters[4] * 4 + players[1].mode_counters[5] * 5 + players[1].mode_counters[6] * 6) /
                        players[1].mode_counters[0], 4, &ordering_tables[buffer], 1, 4096);
                else
                    draw_scaled_hud_digits_to_ot(124, 169, 0, 4, &ordering_tables[buffer], 1, 4096);
            } else {
                for (i = 0; i < 6; i++)
                    draw_rotated_hud_die_quad(36, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
                draw_scaled_hud_digits_to_ot(80, -7, players[0].mode_counters[0], 4, &ordering_tables[buffer], 0, 4096);
                for (i = 0; i < 6; i++) {
                    y = i * 24 + 20;
                    draw_scaled_hud_digits_to_ot(84, y, players[0].mode_counters[i + 1], 4, &ordering_tables[buffer], 0, 3686);
                }
                if (players[0].mode_counters[0] > 0)
                    draw_scaled_hud_digits_to_ot(80, 169, (players[0].mode_counters[1] + players[0].mode_counters[2] * 2 + players[0].mode_counters[3] * 3 +
                        players[0].mode_counters[4] * 4 + players[0].mode_counters[5] * 5 + players[0].mode_counters[6] * 6) /
                        players[0].mode_counters[0], 4, &ordering_tables[buffer], 0, 4096);
                else
                    draw_scaled_hud_digits_to_ot(80, 169, 0, 4, &ordering_tables[buffer], 0, 4096);
            }
        } else if (players[1].active) {
            for (i = 0; i < 6; i++)
                draw_rotated_hud_die_quad(36, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
            draw_scaled_hud_digits_to_ot(80, -7, players[1].mode_counters[0], 4, &ordering_tables[buffer], 1, 4096);
            for (i = 0; i < 6; i++) {
                y = i * 24 + 20;
                draw_scaled_hud_digits_to_ot(84, y, players[1].mode_counters[i + 1], 4, &ordering_tables[buffer], 1, 3686);
            }
            if (players[1].mode_counters[0] > 0)
                draw_scaled_hud_digits_to_ot(80, 169, (players[1].mode_counters[1] + players[1].mode_counters[2] * 2 + players[1].mode_counters[3] * 3 +
                    players[1].mode_counters[4] * 4 + players[1].mode_counters[5] * 5 + players[1].mode_counters[6] * 6) /
                    players[1].mode_counters[0], 4, &ordering_tables[buffer], 1, 4096);
            else
                draw_scaled_hud_digits_to_ot(80, 169, 0, 4, &ordering_tables[buffer], 1, 4096);
        }
        draw_scaled_palette_text(-96, 200, "PRESS ;^<^=", 3276, 0, &ordering_tables[buffer], 3);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if (!poll_demo_pads()) break;
        if (demo_any_player_pad_just_pressed(112)) {
            play_demo_sound_effect(33);
            break;
        }
    }
}

/* Winner screen of a multi-player round: the winner's die rises and dances
 * while every player's win count is shown. Returns -1 to play another round
 * (no winner yet, or wins still below mode_configs[2].kind) and the match
 * winner once its wins reach that target, patching only the first ordering-table link. */
int show_round_winner(void)
{
    int i, buffer, winner, speed;
    int frame = 0;
    int target_y, anim, others = 0;
    char text[24];

    winner = get_leading_player_notice_index();
    if (winner >= 0) {
        players[winner].wins++;
        start_demo_left_sound_voice(6, ginfo.sound_volume / 2);
        start_demo_right_sound_voice(7, ginfo.sound_volume / 2);
        if (players[winner].ridden_die_index >= 0)
            target_y = demo_dice_pool[players[winner].ridden_die_index].coordinate.coord.t[1] - 500;
        else
            target_y = 1000;
        speed = 48;
        for (i = 0; i < player_config->player_count; i++)
            if (i != winner && players[i].active > 0) others++;
        if (!others) anim = rand() % 4 + 6;
        else anim = 7;
    } else if (winner == -1) {
        play_demo_sound_effect(8);
        play_demo_sound_effect(9);
    }
    demo_set_effect_fade_direction(1);
    ot_limit = 2;
    for (;;) {
        demo_update_order_table_far_limit();
        if (!poll_demo_pads()) {
            stop_demo_left_sound_voice();
            stop_demo_right_sound_voice();
            return;
        }
        if (winner >= 0 && demo_player_pad_just_pressed(winner, 32)) {
            stop_demo_left_sound_voice();
            stop_demo_right_sound_voice();
            play_demo_sound_effect(33);
            if (players[winner].wins < mode_configs[2].kind) return -1;
            return winner;
        }
        if (players[winner].cpu && demo_any_player_pad_just_pressed(32)) {
            stop_demo_left_sound_voice();
            stop_demo_right_sound_voice();
            play_demo_sound_effect(33);
            if (players[winner].wins < mode_configs[2].kind) return -1;
            return winner;
        }
        if (winner < 0 && demo_any_player_pad_just_pressed(32)) {
            play_demo_sound_effect(33);
            stop_demo_left_sound_voice();
            stop_demo_right_sound_voice();
            return -1;
        }
        if (winner != -1 && frame == 20)
            play_demo_sound_at_player(51, ginfo.sound_volume, 99, winner);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (winner >= 0) {
            if (players[winner].coordinate.coord.t[1] <= target_y && !others) {
                players[winner].coordinate.coord.t[1] -= speed;
                speed -= 4;
            } else {
                players[winner].coordinate.coord.t[1] = target_y;
                speed = 48;
                if (!others) anim = rand() % 4 + 6;
            }
            clear_demo_player_mime_inputs(winner);
            if (!others) {
                if (speed >= 0) set_mime_filter_input(winner, anim, 4096);
            } else if (frame % 40 < 20)
                set_mime_filter_input(winner, anim, 4096);
            players[winner].rotation.vy += 32;
            demo_apply_rotation_to_coordinate(&players[winner].rotation, &players[winner].coordinate, DIE_STATE_STANDING);
            update_mime_blend_weights(winner, frame);
            rebuild_actor_mime_vertices(winner + player_config->offset);
        }
        sort_visible_player_models(&ordering_tables[buffer]);
        sort_demo_player_associated_dice(&ordering_tables[buffer]);
        project_and_sort_demo_board_tiles(&ordering_tables[buffer]);
        demo_draw_cached_board_walls(&ordering_tables[buffer]);
        if (display_state.ready) draw_status_wheel(&ordering_tables[buffer], ot_limit, 1);
        else draw_status_panels(&ordering_tables[buffer], ot_limit, 1);
        demo_draw_hud_clock(&ordering_tables[buffer], ot_limit);
        ((void (*)(GsOT *, int))draw_color_cycling_banner)(&ordering_tables[buffer], rsin((ginfo.frame % 256) * 16) / 64 + 96);
        if (!ginfo.frame && player_config->mode) {
            draw_scaled_palette_text(-110, -100, round_result_banner_text, 6144, 0, &ordering_tables[buffer], 4);
            if (!frame) play_demo_sound_effect(68);
        }
        draw_hud_match_result(-40, winner, &ordering_tables[buffer]);
        for (i = 0; i < 5; i++) {
            sprintf(text, result_decimal_format, players[i].wins);
            if (i == winner)
                draw_scaled_palette_text(i * 96 - 188, 96, text, rsin((frame % 64) * 64) + 8192, 0, &ordering_tables[buffer], winner);
            else
                draw_scaled_palette_text(i * 96 - 188, 96, text, 4096, 0, &ordering_tables[buffer], i);
            sprintf(text, result_player_tag_format, i + 1);
            draw_scaled_palette_text(i * 96 - 204, 56, text, 4096, 0, &ordering_tables[buffer], i);
        }
        if (winner < 0)
            draw_scaled_palette_text(-60, 150, result_continue_prompt_text, 3276, 0, &ordering_tables[buffer], 5);
        else
            draw_scaled_palette_text(-60, 150, result_continue_prompt_text, 3276, 0, &ordering_tables[buffer], winner);
        demo_draw_fading_cursor_box(-230, 30, 460, 150, &ordering_tables[buffer]);
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        VSync(0);
        frame++;
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
}

char result_decimal_format[4] = "%d";
char result_player_tag_format[4] = "%dP";
static char match_winner_player_label[8] = "PLAYER";

/* Winner selection: the chosen player's die turns to face the camera and
 * dances under CONGRATULATION until RETRY (1) or EXIT (0) is pressed. */
int show_match_winner_menu(int player_arg)
{
    short player = player_arg;
    int frame = 0, step = 1024, scale = 4096;
    int i, buffer, result;
    char text[20];
    cd_mute();
    cd_play(8);
    ot_first = 1022;
    for (i = 4; i >= 0; i--) players[i].wins = 0;
    for (i = 0; i < player_config->player_count; i++) {
        if (i != player) players[i].object.attribute |= 0x80000000;
    }
    if (player == 4)
        set_actor_animation_scale(player + player_config->offset, 12, scale);
    else
        set_actor_animation_scale(player + player_config->offset, player + 6, scale);
    players[player].rotation.vy = 1024;
    load_and_configure_tim_overlay((u_long *)TIM_PSY_ADDR, 1, GetTPage(0, 0, 640, 256), 0, 482, 0, 0, 6144, 6144, 0);
    for (;;) {
        short yaw;
        if (!poll_demo_pads()) break;
        if (players[player].cpu && demo_any_player_pad_just_pressed(32)) {
            play_demo_sound_effect(33); result = 1; break;
        }
        if (players[player].cpu && demo_any_player_pad_just_pressed(64)) {
            play_demo_sound_effect(34); result = 0; break;
        }
        if (demo_player_pad_just_pressed(player, 32)) {
            play_demo_sound_effect(33); active_player = player; result = 1; break;
        }
        if (demo_player_pad_just_pressed(player, 64)) {
            play_demo_sound_effect(34); result = 0; break;
        }
        if (frame == 30) play_demo_sound_effect(64);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        yaw = players[player].rotation.vy % 4096;
        if (yaw != player_config->camera.yaw) {
            players[player].rotation.vy += step;
        } else if (step == 4) {
            step = 0;
        } else {
            if (player == 4)
                set_actor_animation_scale(player + player_config->offset, 12, scale);
            else
                set_actor_animation_scale(player + player_config->offset, player + 6, scale);
            if (scale > 0) {
                scale -= 32;
            } else {
                players[player].rotation.vy = 2048;
                step = 1024;
                scale = 4096;
                if (player == 4)
                    set_actor_animation_scale(player + player_config->offset, 12, scale);
                else
                    set_actor_animation_scale(player + player_config->offset, player + 6, scale);
            }
        }
        if (step > 4) step -= 4;
        else if (step) step = 4;
        demo_apply_rotation_to_coordinate(&players[player].rotation, &players[player].coordinate, DIE_STATE_STANDING);
        sort_visible_player_models(&ordering_tables[buffer]);
        draw_scaled_palette_text(-296, -120, "CONGRATULATION", 7372, rsin((frame + 20) % 128 * 32) * 45, &ordering_tables[buffer], 5);
        draw_scaled_palette_text(-296, -120, "CONGRATULATION", 7372, rsin((frame + 10) % 128 * 32) * 45, &ordering_tables[buffer], player);
        sprintf(text, result_decimal_format, player + 1);
        draw_scaled_palette_text(-128, 64, match_winner_player_label, 4096, 0, &ordering_tables[buffer], player);
        draw_scaled_palette_text(100, 64, text, rsin((frame % 64) * 64) + 8192, 0, &ordering_tables[buffer], player);
        draw_small_palette_text(-70, 120, "WINNER SELECT", &ordering_tables[buffer], 5);
        draw_scaled_palette_text(-60, 150, "RETRY  ;", 3276, 0, &ordering_tables[buffer], player);
        draw_scaled_palette_text(-60, 180, "EXIT   <", 3276, 0, &ordering_tables[buffer], player);
        demo_draw_tim_sprite_with_intensity(&ordering_tables[buffer], 96);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        frame++;
    }
    update_resource_matrices();
    cd_mute();
    return result;
}
