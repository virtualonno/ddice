/* Result screen and three result grades, their packed value and display letters,
 * the records screen and the winner-select celebration. */
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/sound.h"
#include "dd/player.h"
#include <stdlib.h>
#include <stdio.h>
#include <libetc.h>
#include "dd/controls.h"
#include "dd/main_config.h"

#include "dd/font.h"
#include <string.h>

#if !DD_HAS_MULTI_LANGUAGE
const char excellent_text[] = "EXCELLENT";
const char congratulations[] = "CONGRATULATIONS";
#endif

int grade_result_metric(int kind, int score, int count, int time);

/* Display final trial score and grades, then transition to record name entry and rankings. */
int show_trial_results_and_enter_rankings(void)
{
    int frame = 0, i, buffer;
    char text[24];
    add_popup_amounts_to_player_zero_pending_score();
    if (score_pending[0] > 0)
        players[0].score += score_pending[0];
    if (players[0].score > 999999)
        players[0].score = 999999;
    if (player_config->kind == 1 && ginfo.frame <= 0)
        play_demo_sound_effect(68);
    for (;;) {
        if (!poll_game_continue()) break;
        if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) ||
            (player_config->kind == 2 && any_player_pad_just_pressed(DD_PAD_CONFIRM))) {
            if (player_config->kind != 0 || frame >= 150) {
                if (player_config->kind == 1)
                    ginfo.frame = player_config->mode * (60 * VIDEO_HZ) - ginfo.frame;
                play_demo_sound_effect(33);
                cd_play(8);
                enter_trial_record_name_and_update_rankings();
                break;
            }
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_scaled_effect_square(0, 0, 8192, 100, &ordering_tables[buffer]);
        if (player_config->kind == 0)
            draw_scaled_text(-62, -170, MENU_CAPTION(68, result_endless_text), 3276, 0, &ordering_tables[buffer], 4);
        else if (player_config->kind == 1)
            draw_scaled_text(-112, -170, MENU_CAPTION(69, "TIME LIMITED"), 3276, 0, &ordering_tables[buffer], 4);
        else if (player_config->kind == 2)
            draw_scaled_text(-94, -170, MENU_CAPTION(70, "EXHIBITION"), 3276, 0, &ordering_tables[buffer], 4);
        switch (player_config->kind) {
        case 0:
#if DD_HAS_MIDPOINT_TEXT
            if ((unsigned)strlen(menu_text[7]) > 8)
                draw_text_midpoint(-113, -120, menu_text[7], 4096, 0, &ordering_tables[buffer], 5);
            else
                draw_text_midpoint(-87, -120, menu_text[7], 4096, 0, &ordering_tables[buffer], 5);
#else
            draw_scaled_text(-152, -120, MENU_CAPTION(7, result_score_text), 4096, 0, &ordering_tables[buffer], 5);
#endif
            sprintf(text, result_number_format, players[0].score);
            draw_scaled_text(-87 - count_decimal_digits_capped_at_six(players[0].score) * 13, -70, text, 4096, 0, &ordering_tables[buffer], active_player);
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 113 : 48, -120, MENU_CAPTION(50, result_level_text), 4096, 0, &ordering_tables[buffer], 5);
            sprintf(text, result_number_format, ginfo.level);
            draw_scaled_text(113 - count_decimal_digits_capped_at_six(ginfo.level) * 13, -70, text, 4096, 0, &ordering_tables[buffer], active_player);
            if (frame == 60 || frame == 90 || frame == 120) {
                play_demo_sound_at_player(24, ginfo.sound_volume,
                    2 - grade_result_metric(frame / 30 - 2, players[0].score,
                        players[active_player].best_chain, players[active_player].best_match_score),
                    0);
            }
            if (frame >= 121) {
                for (i = 0; i < 3; i++) {
                    switch (grade_result_metric(i, players[0].score,
                        players[active_player].best_chain, players[active_player].best_match_score)) {
                    case 0:
                        draw_scaled_text(i * 60 - 60, 50, result_grade_x_text, 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 2) % 6);
                        draw_scaled_text(i * 60 - 58, 52, result_grade_x_text, 8192, 0, &ordering_tables[buffer], 7);
                        draw_pulsing_notice(i * 60 - 60, 50, &ordering_tables[buffer], 7168, 60);
                        break;
                    case 1:
                        draw_scaled_text(i * 60 - 60, 50, result_grade_a_text, 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 4) % 6);
                        draw_scaled_text(i * 60 - 58, 52, result_grade_a_text, 8192, 0, &ordering_tables[buffer], 7);
                        break;
                    case 2:
                        draw_scaled_text(i * 60 - 60, 50, result_grade_b_text, 8192, 0, &ordering_tables[buffer], 5);
                        draw_scaled_text(i * 60 - 58, 52, result_grade_b_text, 8192, 0, &ordering_tables[buffer], 7);
                        break;
                    case 3:
                        draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_c_text, 8192, 104, 104, 104, &ordering_tables[buffer]);
                        draw_scaled_text_rgb(i * 60 - 58, 52, result_grade_c_text, 8192, 0, 0, 0, &ordering_tables[buffer]);
                        break;
                    case 4:
                        draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_d_text, 8192, 72, 72, 72, &ordering_tables[buffer]);
                        draw_scaled_text_rgb(i * 60 - 58, 52, result_grade_d_text, 8192, 0, 0, 0, &ordering_tables[buffer]);
                        break;
                    }
                }
            } else {
                                for (i = 2; i >= 0; i--) {
                    if (frame < 30 || (frame < 60 && i > 0) || (frame < 90 && i == 2))
                        continue;
                    switch (grade_result_metric(i, players[0].score,
                        players[active_player].best_chain, players[active_player].best_match_score)) {
                    case 0:
                        if (frame < i * 30 + 60)
                            draw_scaled_text(i * 60 - 60, 50, result_grade_x_text, (i * 30 + 60 - frame) * 20480 / 30 + 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 2) % 6);
                        else
                            draw_scaled_text(i * 60 - 60, 50, result_grade_x_text, 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 2) % 6);
                        draw_pulsing_notice(i * 60 - 60, 50, &ordering_tables[buffer], 7168, 60);
                        break;
                    case 1:
                        if (frame < i * 30 + 60)
                            draw_scaled_text(i * 60 - 60, 50, result_grade_a_text, (i * 30 + 60 - frame) * 20480 / 30 + 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 4) % 6);
                        else
                            draw_scaled_text(i * 60 - 60, 50, result_grade_a_text, 8192, 0, &ordering_tables[buffer], ((frame + i * 4) / 4) % 6);
                        break;
                    case 2:
                        if (frame < i * 30 + 60)
                            draw_scaled_text(i * 60 - 60, 50, result_grade_b_text, (i * 30 + 60 - frame) * 20480 / 30 + 8192, 0, &ordering_tables[buffer], 5);
                        else
                            draw_scaled_text(i * 60 - 60, 50, result_grade_b_text, 8192, 0, &ordering_tables[buffer], 5);
                        break;
                    case 3:
                        if (frame < i * 30 + 60)
                            draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_c_text, (i * 30 + 60 - frame) * 20480 / 30 + 8192, 104, 104, 104, &ordering_tables[buffer]);
                        else
                            draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_c_text, 8192, 104, 104, 104, &ordering_tables[buffer]);
                        break;
                    case 4:
                        if (frame < i * 30 + 60)
                            draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_d_text, (i * 30 + 60 - frame) * 20480 / 30 + 8192, 72, 72, 72, &ordering_tables[buffer]);
                        else
                            draw_scaled_text_rgb(i * 60 - 60, 50, result_grade_d_text, 8192, 72, 72, 72, &ordering_tables[buffer]);
                        break;
                    }
                }
            }
            if (frame >= 30) {
                if (frame < 160) {
                    for (i = 0; i < 8; i++) {
                        if (i != 2)
                            submit_hud_trail_sprite_at_position(i < 5 ? i * 26 - 91 : i * 26 - 95, -18, 6144, (frame + i) << 12, &ordering_tables[buffer], 5, 2);
                    }
                    draw_scaled_text_rgb(-91, -20, MENU_CAPTION(119, DD_VALUE_LABEL), 4096, 128, 128, 128, &ordering_tables[buffer]);
                    draw_scaled_text_rgb(-89, -18, MENU_CAPTION(119, DD_VALUE_LABEL), 4096, 0, 0, 0, &ordering_tables[buffer]);
                } else {
                    for (i = 0; i < 8; i++) {
                        if (i != 2) {
                            int x, y;
                            y = rsin((frame % 128) * 32) / 2 + 4096;
                            x = i * 26 - 91;
                            if (i >= 5)
                                x = i * 26 - 95;
                            submit_hud_trail_sprite_at_position(x, -18, y, (frame + i) << 12, &ordering_tables[buffer], 5, 2);
                        }
                    }
                    draw_scaled_text_rgb(-91, -20, MENU_CAPTION(119, DD_VALUE_LABEL), 4096,
                        rsin((frame % 128) * 32) / 256 + 112,
                        rsin((frame % 128) * 32) / 256 + 112,
                        rsin((frame % 128) * 32) / 256 + 112,
                        &ordering_tables[buffer]);
                    draw_scaled_text_rgb(-89, -18, MENU_CAPTION(119, DD_VALUE_LABEL), 4096, 0, 0, 0, &ordering_tables[buffer]);
                }
            }
            break;
        case 1:
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 19 : -78, -50, MENU_CAPTION(7, result_score_text), 6144, 0, &ordering_tables[buffer], 5);
            sprintf(text, result_number_format, players[0].score);
            if (players[0].active)
                draw_scaled_text(16 - count_decimal_digits_capped_at_six(players[0].score) * 16, 10, text, 5120, 0, &ordering_tables[buffer], 0);
            else if (players[1].active)
                draw_scaled_text(16 - count_decimal_digits_capped_at_six(players[0].score) * 16, 10, text, 5120, 0, &ordering_tables[buffer], 1);
            break;
        case 2:
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 19 : -78, -100, MENU_CAPTION(7, result_score_text), 6144, 0, &ordering_tables[buffer], 5);
            sprintf(text, result_number_format, players[0].score);
            draw_scaled_text(16 - count_decimal_digits_capped_at_six(players[0].score) * 16, -40, text, 5120, 0, &ordering_tables[buffer], 5);
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 19 : -78, 32, MENU_CAPTION(50, result_level_text), 6144, 0, &ordering_tables[buffer], 5);
            sprintf(text, result_number_format, ginfo.level);
            draw_scaled_text(16 - count_decimal_digits_capped_at_six(ginfo.level) * 16, 92, text, 5120, 0, &ordering_tables[buffer], 5);
            break;
        }
        if (player_config->kind != 0 || frame >= 121)
            draw_scaled_text(-62, 160, MENU_CAPTION(37, result_press_confirm_text), 3276, 0, &ordering_tables[buffer], 3);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        frame++;
    }
}

/* Grade the selected result metric using its own thresholds. Grades 0 through 4 correspond to X, A, B, C and D, best to worst. */
int grade_result_metric(int kind, int score, int count, int time)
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

/* Write three grade letters and a terminating null byte. Numeric grades 0 through 4 map to X, A, B, C and D. */
void format_result_metric_grades(char *text, int score, int count, int time)
{
    int i, grade;
    for (i = 0; i < 3; i++) {
        grade = grade_result_metric(i, score, count, time);
        switch (grade) {
        case 0: text[i] = 'X'; break;
        case 1: text[i] = 'A'; break;
        case 2: text[i] = 'B'; break;
        case 3: text[i] = 'C'; break;
        case 4: text[i] = 'D'; break;
        }
    }
    text[3] = 0;
}

int calculate_packed_result_grades(int score, int count, int time)
{
    int i, grades[3];
    for (i = 0; i < 3; i++) grades[i] = grade_result_metric(i, score, count, time);
    return grades[0] * 100 + grades[1] * 10 + grades[2];
}

void format_packed_result_grades(char *text, int packed)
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

int get_packed_result_grade_tier(int packed)
{
    int grades[3];
    grades[0] = packed / 100;
    packed %= 100;
    grades[1] = packed / 10;
    grades[2] = packed % 10;
    if (grades[0] == 0 && grades[1] == 0 && grades[2] == 0) return 5;
    if (grades[0] < 2 && grades[1] < 2 && grades[2] < 2) return 4;
    if (grades[0] < 3 && grades[1] < 3 && grades[2] < 3) return 3;
    return 2;
}


/* Records screen after a game: level, maximum chain, maximum score, score
 * with its grades, and per player the dice counts by face and the average
 * face, until the player confirms. */
void show_postgame_records(void)
{
    int buffer, i, count, y;
    char text[8];
    for (;;) {
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_scaled_effect_square(0, 0, 8192, 100, &ordering_tables[buffer]);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 16 : -52, DD_HAS_MIDPOINT_TEXT ? -190 : -180, MENU_CAPTION(DD_PAL_ATTRACT ? 120 : 146, records_data_text), 5461, 0, &ordering_tables[buffer], 4);
        draw_scaled_text(-180, -150, MENU_CAPTION(85, records_time_text), 3276, 0, &ordering_tables[buffer], 5);
        draw_records_time(48, -158, &ordering_tables[buffer]);
        draw_scaled_text(-180, -122, MENU_CAPTION(50, result_level_text), 3276, 0, &ordering_tables[buffer], 5);
        if (player_config->kind == 1)
            draw_scaled_text(96, -119, records_level_placeholder_text, 2730, 0, &ordering_tables[buffer], 5);
        else
            draw_scaled_number(96, -119, ginfo.level, 2, &ordering_tables[buffer], 5, 4096);
        draw_scaled_text(-180, -94, MENU_CAPTION(121, "MAX CHAIN"), 3276, 0, &ordering_tables[buffer], 5);
        if (players[0].best_chain > players[1].best_chain)
            draw_scaled_number(88, -91, players[0].best_chain, 3, &ordering_tables[buffer], 5, 4096);
        else if (players[0].best_chain < players[1].best_chain)
            draw_scaled_number(88, -91, players[1].best_chain, 3, &ordering_tables[buffer], 5, 4096);
        else
            draw_scaled_number(88, -91, players[0].best_chain, 3, &ordering_tables[buffer], 5, 4096);
#if DD_HAS_MIDPOINT_TEXT
        draw_stretched_text(-180, -66, menu_text[122], 12U * 3276 / strlen(menu_text[122]),
                            3276, 0, &ordering_tables[buffer], 5);
#else
        draw_scaled_text(-180, -66, records_maximum_chain_initials, 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-4, -66, records_score_initial, 3276, 0, &ordering_tables[buffer], 5);
        draw_centered_small_text(-164, -62, records_maximum_suffix, &ordering_tables[buffer], 6);
        draw_centered_small_text(-64, -62, records_chain_suffix, &ordering_tables[buffer], 6);
        draw_centered_small_text(12, -62, records_score_suffix, &ordering_tables[buffer], 6);
#endif
        if (players[0].best_match_score > 99999) players[0].best_match_score = 99999;
        if (players[1].best_match_score > 99999) players[1].best_match_score = 99999;
        if (players[0].best_match_score > players[1].best_match_score)
            draw_scaled_number(72, -63, players[0].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        else if (players[0].best_match_score < players[1].best_match_score)
            draw_scaled_number(72, -63, players[1].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        else
            draw_scaled_number(72, -63, players[0].best_match_score, 5, &ordering_tables[buffer], 5, 4096);
        draw_scaled_text(-180, -38, MENU_CAPTION(7, result_score_text), 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_number(64, -35, players[0].score, 6, &ordering_tables[buffer], 5, 4096);
        if (player_config->kind == 0) {
            format_result_metric_grades(text, players[0].score, players[active_player].best_chain, players[active_player].best_match_score);
            draw_scaled_text(196, -35, text, 3276, 0, &ordering_tables[buffer], 5);
        }
        draw_scaled_text(-180, -10, MENU_CAPTION(91, records_dice_text), 3276, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-180, 166, MENU_CAPTION(123, records_average_text), 3276, 0, &ordering_tables[buffer], 5);
        if (players[0].active) {
            if (players[1].active) {
                for (i = 0; i < 6; i++)
                    draw_rotated_hud_die_quad(-4, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
                count = players[0].mode_counters[0];
                if (count >= 10000) count = 9999;
                draw_scaled_number(36, -7, count, 4, &ordering_tables[buffer], 0, 4096);
                count = players[1].mode_counters[0];
                if (count >= 10000) count = 9999;
                draw_scaled_number(124, -7, count, 4, &ordering_tables[buffer], 1, 4096);
                for (i = 0; i < 6; i++) {
                    y = i * 24 + 20;
                    count = players[0].mode_counters[i + 1];
                    if (count >= 10000) count = 9999;
                    draw_scaled_number(40, y, count, 4, &ordering_tables[buffer], 0, 3686);
                    y = i * 24 + 20;
                    count = players[1].mode_counters[i + 1];
                    if (count >= 10000) count = 9999;
                    draw_scaled_number(128, y, count, 4, &ordering_tables[buffer], 1, 3686);
                }
                if (players[0].mode_counters[0] > 0)
                    draw_scaled_number(52, 169, (players[0].mode_counters[1] + players[0].mode_counters[2] * 2 + players[0].mode_counters[3] * 3 +
                        players[0].mode_counters[4] * 4 + players[0].mode_counters[5] * 5 + players[0].mode_counters[6] * 6) * 100 /
                        players[0].mode_counters[0], 3, &ordering_tables[buffer], 0, 4096);
                else
                    draw_scaled_number(52, 169, 0, 3, &ordering_tables[buffer], 0, 4096);
                if (players[1].mode_counters[0] > 0)
                    draw_scaled_number(140, 169, (players[1].mode_counters[1] + players[1].mode_counters[2] * 2 + players[1].mode_counters[3] * 3 +
                        players[1].mode_counters[4] * 4 + players[1].mode_counters[5] * 5 + players[1].mode_counters[6] * 6) * 100 /
                        players[1].mode_counters[0], 3, &ordering_tables[buffer], 1, 4096);
                else
                    draw_scaled_number(140, 169, 0, 3, &ordering_tables[buffer], 1, 4096);
                draw_scaled_text(62, 169, records_average_decimal_point_text, 2730, 0, &ordering_tables[buffer], 0);
                draw_scaled_text(150, 169, records_average_decimal_point_text, 2730, 0, &ordering_tables[buffer], 1);
            } else {
                for (i = 0; i < 6; i++)
                    draw_rotated_hud_die_quad(36, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
                count = players[0].mode_counters[0];
                if (count >= 10000) count = 9999;
                draw_scaled_number(80, -7, count, 4, &ordering_tables[buffer], 0, 4096);
                for (i = 0; i < 6; i++) {
                    y = i * 24 + 20;
                    count = players[0].mode_counters[i + 1];
                    if (count >= 10000) count = 9999;
                    draw_scaled_number(84, y, count, 4, &ordering_tables[buffer], 0, 3686);
                }
                if (players[0].mode_counters[0] > 0)
                    draw_scaled_number(96, 169, (players[0].mode_counters[1] + players[0].mode_counters[2] * 2 + players[0].mode_counters[3] * 3 +
                        players[0].mode_counters[4] * 4 + players[0].mode_counters[5] * 5 + players[0].mode_counters[6] * 6) * 100 /
                        players[0].mode_counters[0], 3, &ordering_tables[buffer], 0, 4096);
                else
                    draw_scaled_number(96, 169, 0, 3, &ordering_tables[buffer], 0, 4096);
                draw_scaled_text(106, 169, records_average_decimal_point_text, 2730, 0, &ordering_tables[buffer], 0);
            }
        } else if (players[1].active) {
            for (i = 0; i < 6; i++)
                draw_rotated_hud_die_quad(36, i * 24 + 19, i + 1, &ordering_tables[buffer], 2867, 0, 5, 128);
            count = players[1].mode_counters[0];
            if (count >= 10000) count = 9999;
            draw_scaled_number(80, -7, count, 4, &ordering_tables[buffer], 1, 4096);
            for (i = 0; i < 6; i++) {
                y = i * 24 + 20;
                count = players[1].mode_counters[i + 1];
                if (count >= 10000) count = 9999;
                draw_scaled_number(84, y, count, 4, &ordering_tables[buffer], 1, 3686);
            }
            if (players[1].mode_counters[0] > 0)
                draw_scaled_number(96, 169, (players[1].mode_counters[1] + players[1].mode_counters[2] * 2 + players[1].mode_counters[3] * 3 +
                    players[1].mode_counters[4] * 4 + players[1].mode_counters[5] * 5 + players[1].mode_counters[6] * 6) * 100 /
                    players[1].mode_counters[0], 3, &ordering_tables[buffer], 1, 4096);
            else
                draw_scaled_number(96, 169, 0, 3, &ordering_tables[buffer], 1, 4096);
            draw_scaled_text(106, 169, records_average_decimal_point_text, 2730, 0, &ordering_tables[buffer], 1);
        }
        draw_scaled_text(-96, 200, MENU_CAPTION(131, "PRESS ;^<^="), 3276, 0, &ordering_tables[buffer], 3);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if (!poll_game_continue()) break;
        if (any_player_pad_just_pressed(DD_PAD_FACE_ANY)) {
            play_demo_sound_effect(33);
            break;
        }
    }
}



/* Winner screen of a multi-player round: the winner's die rises and dances
 * while every player's win count is shown. Returns -1 to play another round
 * (no winner yet, or wins still below mode_configs[2].kind), the match
 * winner once its wins reach that target, and -2 on a system exit. */
int show_multiplayer_round_results(void)
{
    int i, buffer, winner, speed;
    int frame = 0;
    int sway, target_y, anim, others = 0;
    char text[24];

    sway = rsin((ginfo.frame % 256) * 16) / 64 + 96;
    winner = get_leading_player_notice_index();
    if (winner >= 0) {
        players[winner].wins++;
        start_left_sound_voice(6, ginfo.sound_volume / 2);
        start_right_sound_voice(7, ginfo.sound_volume / 2);
        if (players[winner].ridden_die_index >= 0)
            target_y = dice_pool[players[winner].ridden_die_index].coordinate.coord.t[1] - 500;
        else
            target_y = 1000;
        speed = 48;
        for (i = 0; i < player_config->player_count; i++)
            if (i != winner && players[i].active > 0) others++;
        if (!others) anim = rand() % 5 + 6;
        else anim = 7;
    } else if (winner == -1) {
        for (i = 0; i < player_config->player_count; i++) {
            if (players[i].active <= 0) {
                players[i].object.attribute |= 0x80000000;
                apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate);
            }
        }
        play_demo_sound_effect(8);
        play_demo_sound_effect(9);
    }
    set_effect_fade_direction(1);
    ot_limit = 2;
    update_order_table_far_limit();
    for (;;) {
        if (!poll_game_continue()) {
            stop_left_sound_voice();
            stop_right_sound_voice();
            return -2;
        }
        if (any_player_pad_just_pressed(DD_PAD_CONFIRM)) {
            /* A computer winner moves on at any press, a human one only at
             * its own pad; both exits are written out in full. */
            if (players[winner].cpu) {
                stop_left_sound_voice();
                stop_right_sound_voice();
                play_demo_sound_effect(33);
                if (players[winner].wins < mode_configs[2].kind) return -1;
                return winner;
            }
            if (winner >= 0) {
                if (player_pad_just_pressed(winner, DD_PAD_CONFIRM)) {
                    stop_left_sound_voice();
                    stop_right_sound_voice();
                    play_demo_sound_effect(33);
                    if (players[winner].wins < mode_configs[2].kind) return -1;
                    return winner;
                }
            } else if (any_player_pad_just_pressed(DD_PAD_CONFIRM)) {
                play_demo_sound_effect(33);
                stop_left_sound_voice();
                stop_right_sound_voice();
                return -1;
            }
        }
        if (winner != -1 && frame == 20)
            play_demo_sound_at_player(51, ginfo.sound_volume, 99, winner);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (winner >= 0) {
            if (players[winner].coordinate.coord.t[1] <= target_y && !others) {
                players[winner].coordinate.coord.t[1] -= speed;
                speed -= 4;
            } else {
                players[winner].coordinate.coord.t[1] = target_y;
                speed = 48;
                if (!others) anim = rand() % 5 + 6;
            }
            clear_player_mime_filter_inputs(winner);
            if (!others) {
                if (speed >= 0) set_mime_filter_input(winner, anim, 4096);
            } else if (frame % 40 < 20)
                set_mime_filter_input(winner, anim, 4096);
            players[winner].rotation.vy += 32;
            apply_rotation_to_coordinate(&players[winner].rotation, &players[winner].coordinate);
            update_mime_blend_weights(winner, frame);
            rebuild_actor_mime_vertices(winner + player_config->offset);
        }
        sort_visible_player_models(&ordering_tables[buffer]);
        render_filtered_active_dice(&ordering_tables[buffer]);
        sort_board_squares(&ordering_tables[buffer]);
        draw_cached_board_walls(&ordering_tables[buffer]);
        if (display_state.ready) draw_status_wheel(&ordering_tables[buffer], ot_limit, 1);
        else draw_status_panels(&ordering_tables[buffer], ot_limit, 1);
        draw_hud_clock(&ordering_tables[buffer], ot_limit);
        ((void (*)(GsOT *, int))draw_fading_color_cycle_banner)(&ordering_tables[buffer], sway);
        if (!ginfo.frame && player_config->mode) {
            DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 26 : -110, -100, MENU_CAPTION(114, time_up_text), 6144, 0, &ordering_tables[buffer], 4);
            if (!frame) play_demo_sound_effect(68);
        }
        draw_round_result_label(-40, winner, &ordering_tables[buffer]);
        for (i = 0; i < 5; i++) {
            sprintf(text, result_number_format, players[i].wins);
            if (i == winner)
                draw_scaled_text(i * 96 - 188, 96, text, rsin((frame % 64) * 64) + 8192, 0, &ordering_tables[buffer], winner);
            else
                draw_scaled_text(i * 96 - 188, 96, text, 4096, 0, &ordering_tables[buffer], i);
            sprintf(text, MENU_CAPTION_EXT(136, round_player_label_format), i + 1);
            draw_scaled_text(i * 96 - 204, 56, text, 4096, 0, &ordering_tables[buffer], i);
        }
        if (winner < 0)
            draw_scaled_text(-60, 150, MENU_CAPTION(37, result_press_confirm_text), 3276, 0, &ordering_tables[buffer], 5);
        else
            draw_scaled_text(-60, 150, MENU_CAPTION(37, result_press_confirm_text), 3276, 0, &ordering_tables[buffer], winner);
        draw_fading_cursor_box(-230, 30, 460, 150, &ordering_tables[buffer]);
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        ordering_tags[buffer][ot_limit - 1].p = ordering_tags[buffer][1].p;
        VSync(0);
        frame++;
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
    }
}

/* Result labels, defined after their uses as the absolute references show. */
#if !DD_HAS_MULTI_LANGUAGE
char result_endless_text[] = "ENDLESS";
char result_score_text[] = "SCORE";
char result_level_text[] = "LEVEL";
#endif
char result_grade_x_text[] = "X";
char result_grade_a_text[] = "A";
char result_grade_b_text[] = "B";
char result_grade_c_text[] = "C";
char result_grade_d_text[] = "D";
#if !DD_HAS_MULTI_LANGUAGE
char result_press_confirm_text[] = "PRESS ;";
char records_data_text[] = "DATA";
char records_time_text[] = "TIME";
#endif
char records_level_placeholder_text[] = "\\\\";
#if !DD_HAS_MIDPOINT_TEXT
char records_maximum_chain_initials[] = "M    C";
char records_score_initial[] = "S";
char records_maximum_suffix[] = "AXIMUM";
char records_chain_suffix[] = "HAIN";
char records_score_suffix[] = "CORE";
#endif
#if !DD_HAS_MULTI_LANGUAGE
char records_dice_text[] = "DICE";
char records_average_text[] = "AVERAGE";
#endif
char records_average_decimal_point_text[] = "[";
#if !DD_HAS_MIDPOINT_TEXT
char round_player_label_format[] = "%dP";
#endif

/* Winner selection and celebration. */
int show_match_winner_celebration(int player_arg)
{
    short player = player_arg;
    int frame = 0, step = 1024, animation = 12, scale = 4096;
    int i, buffer, result;
    int stars_x[50], stars_y[50];
    char text[20];
    cd_play(11);
    ot_first = 1022;
    project_player_origins_to_screen();
    for (i = 4; i >= 0; i--) players[i].wins = 0;
    for (i = 0; i < player_config->player_count; i++) {
        if (i != player) players[i].object.attribute |= 0x80000000;
    }
    for (i = 0; i < 50; i++) {
        stars_x[i] = rand() % 641 - 320;
        stars_y[i] = rand() % (DD_HAS_MIDPOINT_TEXT ? 560 : 481) - (DD_HAS_MIDPOINT_TEXT ? DD_SCROLL_EDGE : 240);
    }
    set_actor_animation_scale(player + player_config->offset, animation, scale);
    players[player].rotation.vy = 1024;
    for (;;) {
        short yaw;
        if (!poll_game_continue()) { result = 0; break; }
        if (players[player].cpu && any_player_pad_just_pressed(DD_PAD_CONFIRM)) {
            play_demo_sound_effect(33); result = 1; break;
        }
        if (players[player].cpu && any_player_pad_just_pressed(DD_PAD_CANCEL)) {
            play_demo_sound_effect(34); result = 0; break;
        }
        if (player_pad_just_pressed(player, DD_PAD_CONFIRM)) {
            play_demo_sound_effect(33); active_player = player; result = 1; break;
        }
        if (player_pad_just_pressed(player, DD_PAD_CANCEL)) {
            play_demo_sound_effect(34); result = 0; break;
        }
        if (frame == 30) play_demo_sound_effect(64);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        yaw = players[player].rotation.vy % 4096;
        if (yaw != player_config->camera.yaw) {
            players[player].rotation.vy += step;
            set_actor_animation_scale(player + player_config->offset, animation, scale);
            if (scale < 4096) scale += 64;
        } else {
            if (step == 4) step = 0;
            else if (scale > 0) {
                set_actor_animation_scale(player + player_config->offset, animation, scale);
                scale -= 128;
            } else if (scale >= -8191) {
                if (scale >= -4095) {
                    set_actor_animation_scale(player + player_config->offset, 16, -scale);
                    scale -= 64;
                } else {
                    set_actor_animation_scale(player + player_config->offset, 16, scale + 8192);
                    scale -= 128;
                }
            } else {
                players[player].rotation.vy = 2048;
                animation = rand() % 5 + 6;
                step = 1024; scale = 0;
                set_actor_animation_scale(player + player_config->offset, animation, scale);
            }
        }
        if (step > 4) step -= 4;
        else if (step) step = 4;
        apply_rotation_to_coordinate(&players[player].rotation, &players[player].coordinate);
        sort_visible_player_models(&ordering_tables[buffer]);
#if DD_HAS_MIDPOINT_TEXT
        draw_label_centered(20, -120, menu_text[82], 6553, 4096, &ordering_tables[buffer], 5);
#else
        draw_scaled_text_from_origin(frame < 99 ? (99 - frame) * 294 / 99 - 294 : -294,
            -120, MENU_CAPTION(82, congratulations), (frame < 100 ? frame : 99) * 4096 / 60, 4096, &ordering_tables[buffer], 5);
#endif
        sprintf(text, result_number_format, player + 1);
        draw_scaled_text(-108, 64, MENU_CAPTION_EXT(139, celebration_player_text), 4096, 0, &ordering_tables[buffer], player);
        draw_scaled_text(120, 64, text, rsin((frame % 64) * 64) + 8192, 0, &ordering_tables[buffer], player);
        if (players[player].cpu) {
            draw_scaled_text(-60, 150, MENU_CAPTION(132, "RETRY  ;"), 3276, 0, &ordering_tables[buffer], 5);
            draw_scaled_text(-60, 180, MENU_CAPTION(133, "EXIT   <"), 3276, 0, &ordering_tables[buffer], 5);
        } else {
#if DD_HAS_MULTI_LANGUAGE
            if (USE_SMALL_WINNER_LABEL)
                draw_centered_small_text(-70, 120, menu_text[124], &ordering_tables[buffer], 5);
            else
                draw_scaled_text(-70, 120, menu_text[124], 2048, 0, &ordering_tables[buffer], 5);
#else
            draw_centered_small_text(-70, 120, "WINNER SELECT", &ordering_tables[buffer], 5);
#endif
            draw_scaled_text(-60, 150, MENU_CAPTION(132, "RETRY  ;"), 3276, 0, &ordering_tables[buffer], player);
            draw_scaled_text(-60, 180, MENU_CAPTION(133, "EXIT   <"), 3276, 0, &ordering_tables[buffer], player);
        }
        draw_scaled_setup_panel_sprite(&ordering_tables[buffer], 4096, player, step < 64 ? 128 - step : 64);
        for (i = 0; i < 50; i++) {
            stars_x[i]++; stars_y[i]++;
            if (stars_x[i] > 320) stars_x[i] = -320;
            if (stars_y[i] > (DD_HAS_MIDPOINT_TEXT ? DD_SCROLL_EDGE : 240)) stars_y[i] = -(DD_HAS_MIDPOINT_TEXT ? DD_SCROLL_EDGE : 240);
            draw_pulsing_notice(stars_x[i], stars_y[i], &ordering_tables[buffer], 4096 - i * 50, frame + i * 5);
        }
        VSync(0); ResetGraph(1); GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]); GsDrawOt(&ordering_tables[buffer]);
        frame++;
    }
    update_resource_matrices(); cd_mute();
    return result;
}

#if !DD_HAS_MIDPOINT_TEXT
const char celebration_player_text[] = "PLAYER";
#endif
