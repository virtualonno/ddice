/* Staff roll, then dice slot, countdown, cleanup, and placement routines. */
#include "dd/dice.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include <libetc.h>
#include <stdlib.h>
#include "dd/tim_slots.h"
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/locale/staff_scee.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/resource.h"

#if !DD_PAL_ATTRACT
void run_staff_roll(void)
{
    int frame = 0;
    int x = -164;
    char text[DD_STAFF_ROWS][DD_STAFF_COLUMNS] = {
        DD_STAFF_OPENING_ROWS,
        "0",
        "3EXECUTIVE PRODUCER",
        "5         AKIRA SATO",
        "0",
        "3SUPERVISOR",
        "5   TOSHIYUKI MIYATA",
        "0",
        "3PRODUCER",
        "5    TOMIKAZU KIRITA",
        "0",
        "3DIRECTOR",
        "5    HIROYUKI KOTANI",
        DD_STAFF_TROUBLE_ROWS,
        "3SOUND COORDINATOR",
        "5  TAKAFUMI FUJISAWA",
        "0",
        "3SONGS AND SOUNDS BY",
        "5      KENMEI ADACHI",
        "0",
        "3CHARACTER DESIGN",
        "5         MIWA DEURA",
        "0",
        "3ENGLISH NARRATION",
        "5  KIMBERLY FORSYTHE",
        "0",
        "3CHARACTER VOICE",
        "5    HIROYUKI KOTANI",
        "0",
        "3FIELD ART BY",
        "5         MIWA DEURA",
        "5        YUKIE CHIBA",
        "5      SIGEYUKI ITOH",
        "5     MASAAKI AOYAGI",
        "5     KOJI NISHIYAMA",
        "5    MICHIO MATSUURA",
        "5    TOMONORI MIZUNO",
        DD_STAFF_JP_SALES_ROWS,
        "1DEVELOPED BY SHIFT",
        "0",
        "3TEAM MANAGEMENT",
        "5       SHUICHI YANO",
        "0",
        "3PLANNER",
        "5    YUICHI SUGIYAMA",
        "0",
        "3GRAPHICS BY",
        "5    SEIJI YAMAGISHI",
        DD_STAFF_FOREIGN_ROWS,
        DD_STAFF_PROGRAMMER,
        "5       SHUICHI YANO",
        "5    YUICHI SUGIYAMA",
        "5      MASAHIKO WADA",
        "0",
        "3PROGRAM SUPPORT",
        "5           EIJI ITO",
        "5  HIROKAZU KITAGAWA",
        "0",
        "1SPECIAL THANKS TO",
        "5          YUH OGATA",
        "5        MIKIKO OKAI",
        "5      MASAYUKI KAJI",
        "5     MASAMICHI SEKI",
        "5    KOICHI YAMAZAKI",
        "5   HAJIME YOSHIKAWA",
        "0",
        "5KEIO SFC TOMITA LAB",
        "0",
        "5KEIO SFC CONSORTIUM",
        "5    EEN PROJECTS",
        "0",
        DD_STAFF_FINALE,
    };
    int buffer, i, y;
    load_tim((u_long *)TIM_STAFF_ADDR);
    init_gallery_tile_quad(GetTPage(1, 1, 640, 256), DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 509 : 482);
    cd_play(5);
    while (DD_ROLL_BOTTOM - frame / 2 >= -664) {
        if (!poll_game_continue()) break;
        if (player_or_combined_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            break;
        }
        if (player_input_has_all_buttons(active_player, DD_PAD_CONFIRM)) frame--;
        if (player_input_has_all_buttons(active_player, 4096)) frame += 4;
        else if (player_input_has_all_buttons(active_player, 16384)) {
            if (frame > DD_ROLL_REWIND) frame -= DD_ROLL_REWIND;
            else frame = 0;
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        if (DD_TITLE_XI) {
            if (frame % 256 == 0)
                draw_scaled_effect_square(0, 0, 8192, frame % 512 < 256 ? 0 : 255, &ordering_tables[buffer]);
            else
                draw_scaled_effect_square(0, 0, 8192, frame % 512 < 256 ? frame : -frame, &ordering_tables[buffer]);
        } else {
            int phase = frame % 512;
            if (phase == 0)
                draw_scaled_effect_square(0, 0, 8192, 0, &ordering_tables[buffer]);
            else if (phase < 256)
                draw_scaled_effect_square(0, 0, 8192, (phase) * 3 / 5, &ordering_tables[buffer]);
            else if (phase == 256)
                draw_scaled_effect_square(0, 0, 8192, 153, &ordering_tables[buffer]);
            else
                draw_scaled_effect_square(0, 0, 8192, (512 - phase) * 3 / 5, &ordering_tables[buffer]);
        }
        /* The European roll tests one extra row before the portraits. */
        for (i = 0; i <= DD_LAST_CREDIT; i++) {
            y = DD_SCROLL_EDGE - frame / 2 + (i << 5);
            if (y > -280 && y < DD_SCROLL_EDGE) {
                if (i == 0) {
                    draw_pulsing_notice(x + 40, y, &ordering_tables[buffer], 4096, 256 - frame);
                    draw_pulsing_notice(x + 296, y, &ordering_tables[buffer], 4096, frame);
                    draw_scaled_text(x, y, &text[i][1], 4096, 0, &ordering_tables[buffer], atoi(text[i]));
                    draw_scaled_text(x + 4, y + 4, &text[i][1], 4096, 0, &ordering_tables[buffer], 7);
                } else {
                    draw_scaled_text(x, y, &text[i][1], 3072, 0, &ordering_tables[buffer], atoi(text[i]));
                    draw_scaled_text(x + 4, y + 4, &text[i][1], 3072, 0, &ordering_tables[buffer], 7);
                }
            }
            if (i == DD_LAST_CREDIT && y < DD_SCROLL_EDGE) {
                if (y > -450 && y < DD_SCROLL_EDGE - 90) {
                    draw_rotated_gallery_tile(x -30, y + 150, 2, 8192, 128, 0, &ordering_tables[buffer]);
                    draw_scaled_text(x +65, y +100, "SHUICHI YANO", 3276, 0, &ordering_tables[buffer], 5);
                    draw_scaled_text(x +69, y +104, "SHUICHI YANO", 3276, 0, &ordering_tables[buffer], 7);
                    draw_scaled_text(x +65, y +140, " TEAM MANAGEMENT", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x +65, y +165, " PROGRAM", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x +65, y +190, "  2D^EFFECT^SCRIPT^SOUND", 2048, 0, &ordering_tables[buffer], 6);
                }
                if (y > -600 && y < DD_SCROLL_EDGE - 240) {
                    draw_rotated_gallery_tile(x +355, y + 300, 4, 8192, 128, 0, &ordering_tables[buffer]);
                    draw_scaled_text(x -25, y +250, "YUICHI SUGIYAMA", 3276, 0, &ordering_tables[buffer], 5);
                    draw_scaled_text(x -29, y +254, "YUICHI SUGIYAMA", 3276, 0, &ordering_tables[buffer], 7);
                    draw_scaled_text(x -25, y +290, " CONCEPT a PLAN", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x -25, y +315, " PROGRAM", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x -25, y +340, "  3D^ANIMATION^SYSTEM", 2048, 0, &ordering_tables[buffer], 6);
                }
                if (y > -750 && y < DD_SCROLL_EDGE - 390) {
                    draw_rotated_gallery_tile(x -30, y + 450, 5, 8192, 128, 0, &ordering_tables[buffer]);
                    draw_scaled_text(x +65, y +400, "SEIJI YAMAGISHI", 3276, 0, &ordering_tables[buffer], 5);
                    draw_scaled_text(x +69, y +404, "SEIJI YAMAGISHI", 3276, 0, &ordering_tables[buffer], 7);
                    draw_scaled_text(x +65, y +440, " GRAPHICS", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x +65, y +465, " 3D MODELING", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x +65, y +490, " MOVIE", 2730, 0, &ordering_tables[buffer], 6);
                }
                if (y > -900 && y < DD_SCROLL_EDGE - 540) {
                    draw_rotated_gallery_tile(x +355, y + 600, 6, 8192, 128, 0, &ordering_tables[buffer]);
                    draw_scaled_text(x -25, y +550, "  MASAHIKO WADA", 3276, 0, &ordering_tables[buffer], 5);
                    draw_scaled_text(x -29, y +554, "  MASAHIKO WADA", 3276, 0, &ordering_tables[buffer], 7);
                    draw_scaled_text(x -25, y +590, "   PROGRAM", 2730, 0, &ordering_tables[buffer], 6);
#if DD_TITLE_XI
                    draw_scaled_text(x -25, y +615, "     AI^MEMORY CARD", 2048, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x -25, y +640, "   PUZZLE DATA", 2730, 0, &ordering_tables[buffer], 6);
#else
                    draw_scaled_text(x -25, y +590, "               AI", 2048, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x -25, y +615, "   PUZZLE DATA", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x -25, y +640, "   FOREIGN EDITION", 2730, 0, &ordering_tables[buffer], 6);
#endif
                }
                if (y > -1050 && y < DD_SCROLL_EDGE - 690) {
                    draw_rotated_gallery_tile(x -30, y + 740, 0, 8192, 128, 0, &ordering_tables[buffer]);
                    draw_scaled_text(x +65, y +700, "KENMEI ADACHI", 3276, 0, &ordering_tables[buffer], 5);
                    draw_scaled_text(x +69, y +704, "KENMEI ADACHI", 3276, 0, &ordering_tables[buffer], 7);
                    draw_scaled_text(x +65, y +740, " BGM COMPOSE", 2730, 0, &ordering_tables[buffer], 6);
                    draw_scaled_text(x +65, y +765, " SOUND EFFECT", 2730, 0, &ordering_tables[buffer], 6);
                }
            }
        }
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        frame++;
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if (DD_VIDEO_PAL && !(frame & 1)) frame++;
    }
    load_tim((u_long *)TIM_PSY_ADDR);
}
#endif

/* Reserve the first available slot before a blocking 7. Return zero if the face is already present or no slot is available. */
int reserve_player_face_slot(int player, int face)
{
    int slot = 0, i;
    for (i = 1; i <= players[player].mode_counters[0]; i++) {
        if (players[player].mode_counters[i] == 7 && slot == 0) return 0;
        if (players[player].mode_counters[i] >= 0 ?
            players[player].mode_counters[i] == face :
            -players[player].mode_counters[i] == face) return 0;
        if (players[player].mode_counters[i] == 0 && slot == 0) slot = i;
    }
    return slot ? (players[player].mode_counters[slot] = -face, slot) : 0;
}

/* Match both reserved and positive face entries, returning zero when absent. */
int find_player_face_slot(int player, int face)
{
    int i;
    for (i = 1; i <= players[player].mode_counters[0]; i++) {
        if (players[player].mode_counters[i] >= 0 ?
            players[player].mode_counters[i] == face :
            -players[player].mode_counters[i] == face) return i;
    }
    return 0;
}

/* Count a clear by face and in the total unless the mode uses face slots instead. */
void increment_player_die_clear_counts(int player, int slot)
{
    if (ginfo.mode != GAME_MODE_BATTLE) {
        players[player].mode_counters[slot]++;
        players[player].mode_counters[0]++;
    }
}

/* Trigger the owner's face-slot award only after the die timer expires and a slot is reserved. */
void try_award_expired_die_face_slot(int die, int face)
{
    int slot;
    if (dice_pool[die].timer <= 0) {
        slot = reserve_player_face_slot(dice_pool[die].color, face);
        if (slot) {
            start_or_retarget_player_slot_message(die, face, slot, dice_pool[die].color);
            find_player_face_slot(!dice_pool[die].color, face);
        }
    }
}

/* Remove the die's contribution from its board square, retire its model and release its audio and riders. */
void remove_die_from_board_with_sound_cleanup(int die)
{
    int x = dice_pool[die].column;
    int z = dice_pool[die].row;
    int player = dice_pool[die].color;
    board_squares[z][x].value -= dice_pool[die].orientation_code;
    board_squares[z][x].dice = -1;
    if (ginfo.mode == GAME_MODE_WARS && dice_pool[die].timer <= 0 &&
        dice_pool[die].chain_extension_count && dice_pool[die].orientation_code >= 2001)
        dispatch_die_score_or_damage_popups(die, dice_pool[die].face * (dice_pool[die].chain_extension_count + 1), player, 5);
    start_die_setup_particle(die);
    dice_pool[die].state = DIE_STATE_UNUSED;
    dice_pool[die].row = -1;
    dice_pool[die].column = -1;
    dice_pool[die].color = -1;
    dice_pool[die].orientation_code = 0;
    dice_pool[die].object.attribute = 0x80000000;
    stop_tracked_die_sound(die);
    detach_players_from_die_with_sound(die);
    ginfo.dice_count--;
}

/* Stagger height updates across five frames while counting down to removal. */
void update_sinking_die(int die)
{
    struct DICE_MODEL *d = &dice_pool[die];
    if (d->timer <= 0) {
        remove_die_from_board_with_sound_cleanup(die);
        return;
    }
    if (d->timer > 4 * VIDEO_HZ) d->object.attribute = 0;
    else if (d->timer == 4 * VIDEO_HZ) d->object.attribute |= 0x40000000;
    if (ginfo.frame % 5 == die % 5)
        d->coordinate.coord.t[1] = 1500 - d->timer * 1000 / (8 * VIDEO_HZ);
    d->timer--;
}

/* Assign a face-one clear to the player and convert the die's current timer to a sinking countdown. */
static void start_face_one_die_sink(struct DICE_MODEL *die, int player)
{
    if (die->state == DIE_STATE_STANDING) die->timer = 8 * VIDEO_HZ;
    else die->timer *= 4;
    die->state = DIE_STATE_SINKING;
    die->flash = VIDEO_HZ / 6;
    die->color = player;
    increment_player_die_clear_counts(player, 1);
}

/* Return one for a repeat activation of a sinking die. Cap the extended countdown at eight seconds. */
int start_or_extend_die_sink(int die, int player)
{
    int repeat = 0;
    if (dice_pool[die].state == DIE_STATE_STANDING) {
        dice_pool[die].timer = 8 * VIDEO_HZ;
        dice_pool[die].state = DIE_STATE_SINKING;
        increment_player_die_clear_counts(player, dice_pool[die].face);
    } else if (dice_pool[die].state == DIE_STATE_SINKING) {
        if (dice_pool[die].chain_extension_count < 999) dice_pool[die].chain_extension_count++;
        dice_pool[die].timer += DD_VIDEO_PAL ? 42 : 50;
        if (dice_pool[die].timer > 8 * VIDEO_HZ) dice_pool[die].timer = 8 * VIDEO_HZ;
        repeat = 1;
    } else if (dice_pool[die].state == DIE_STATE_FALLING) {
        dice_pool[die].state = DIE_STATE_SINKING;
        dice_pool[die].timer *= 4;
        increment_player_die_clear_counts(player, dice_pool[die].face);
    }
    dice_pool[die].flash = VIDEO_HZ / 6;
    dice_pool[die].color = player;
    return repeat;
}

/* Clear eligible ones except the player's own die and return the number cleared. Stop at the health cap in mode 2. */
int clear_eligible_ones_and_announce(int player)
{
    int i, slot, paired_slot, count = 0, last_die = 0, delay;
    struct DICE_MODEL *d;
    for (i = 0, d = dice_pool; i < player_config->object_count; i++, d++) {
        if ((d->state == DIE_STATE_STANDING ||
            (d->state == DIE_STATE_FALLING && !(d->object.attribute & 0x40000000))) &&
            d->face == 1 && players[player].ridden_die_index != i) {
            if (ginfo.mode == GAME_MODE_WARS) {
                if (players[player].active + health_pending[player] >= 99) break;
                health_pending[player]++;
            } else {
                score_pending[0]++;
            }
            start_face_one_die_sink(d, player);
            schedule_die_clear_effect(i, player);
            count++;
            last_die = i;
        }
    }
    if (count > 0) {
        if (ginfo.mode == GAME_MODE_BATTLE) {
            slot = reserve_player_face_slot(player, 1);
            if (slot) {
                start_or_retarget_player_slot_message(last_die, 1, slot, player);
                paired_slot = find_player_face_slot(!player, 1);
                if (paired_slot) {
                    trigger_player_slot_hud_alert(!player, paired_slot);
                    players[!player].mode_counters[paired_slot] = 0;
                }
            }
        }
        set_player_animation(player, 16, 20);
        play_tracked_sound_at_die_position(17, ginfo.sound_volume, 0, last_die);
        play_demo_sound_at_player(10, ginfo.sound_volume, 0, player);
        if (ginfo.mode != GAME_MODE_BATTLE) {
            if (count < 4) {
                play_demo_sound_at_player(36, ginfo.sound_volume, 99, player);
                delay = 18;
            } else if (count < 7) {
                play_demo_sound_at_player(37, ginfo.sound_volume, 99, player);
                delay = 20;
            } else if (count < 10) {
                play_demo_sound_at_player(38, ginfo.sound_volume, 99, player);
                delay = 26;
            } else if (count < 13) {
                play_demo_sound_at_player(42, ginfo.sound_volume, 99, player);
                delay = 18;
            } else if (count < 16) {
                play_demo_sound_at_player(39, ginfo.sound_volume, 99, player);
                delay = 20;
            } else {
                play_demo_sound_at_player(40, ginfo.sound_volume, 99, player);
                delay = 24;
            }
            schedule_sound_at_player_position(47, ginfo.sound_volume, 99, player, delay);
        }
    }
    return count;
}

/* Start or extend sinking without assigning a player to each eligible unridden die. */
void sink_unridden_board_dice(void)
{
    int i;
    for (i = 0; i < player_config->object_count; i++) {
        if (dice_pool[i].state != DIE_STATE_UNUSED && find_active_player_riding_die(i) == -1)
            start_or_extend_die_sink(i, -1);
    }
}

void place_die_at_cell(int die, int x, int z, int code)
{
    dice_pool[die].orientation_code = code;
    board_squares[z][x].value = code;
    board_squares[z][x].dice = die;
    dice_pool[die].column = x;
    dice_pool[die].coordinate.coord.t[1] = 500;
    dice_pool[die].row = z;
    dice_pool[die].coordinate.coord.t[0] = dice_pool[die].column * 1060 + 530;
    dice_pool[die].coordinate.coord.t[2] = dice_pool[die].row * 1060 + 530;
    dice_pool[die].state = DIE_STATE_STANDING;
    resource_die_angles(code, &dice_pool[die].rotation);
    demo_apply_rotation_to_coordinate(&dice_pool[die].rotation, &dice_pool[die].coordinate, DIE_STATE_STANDING);
    GsGetLws(dice_pool[die].object.coord2, &dice_pool[die].world,
             &dice_pool[die].screen);
    decode_die_orientation(&dice_pool[die]);
}
