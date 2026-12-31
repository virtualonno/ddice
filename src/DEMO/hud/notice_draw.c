/* Select and draw the leading-player notice and its pulsing variants. */
#include "dd/timing.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/effects.h"
#include <stdio.h>
#include "dd/state.h"
#include "dd/board.h"
#include "dd/font.h"
struct SETUP_NOTICE setup_notice;
short setup_panel_offset;
int setup_hud_scale = 4096;
void draw_player_notice(GsOT *, int);

void update_leading_player_notice(void)
{
    int i, j, best;
    for (i = 0; i < player_config->player_count; i++) {
        best = 1;
        for (j = 0; j < i; j++) if (players[j].active >= players[i].active) best = 0;
        for (j = i + 1; j < player_config->player_count; j++)
            if (players[j].active >= players[i].active) best = 0;
        if (best == 1) {
            setup_notice.player = i;
            return;
        }
    }
    if (!best) setup_notice.player = -1;
}

int get_leading_player_notice_index(void)
{
    return setup_notice.player;
}

void demo_draw_leading_player_notice(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (i == setup_notice.player && i >= 0) {
            setup_notice.x = setup_panel_positions[i].x;
            setup_notice.y = setup_panel_positions[i].y + setup_panel_offset * 3 +
                rsin((ginfo.frame % 64) * 64) / 512;
            draw_player_notice(ot, (u_long)(board_cell_hud_scale(players[i].column,
                players[i].row) * (setup_hud_scale << 4) * 3) >> 14);
        }
    }
}

/* Message slots share this display unit's panel-offset state. */

int board_cell_hud_scale(int x, int z)
{
    return ((19 - player_config->width) << 9) + ((x - z) << 6);

}

/* The older particle pass draws each live record directly. */
short setup_particle_active = 0;

void draw_demo_die_message_particles(GsOT *ot)
{
    int i, found = 0;
    struct SETUP_PARTICLE *p = setup_particles;
    for (i = 0; i < player_config->object_count; i++, p++) {
        if (p->timer >= 0) {
            if (p->timer == 30) { }
            else if (p->timer >= 0) {
                draw_die_message_particle(i, ot, p->timer * 2 + 10, 4 - (short)(p->timer / 6));
                found = 1;
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    if (!found) setup_particle_active = 0;
    else setup_particle_active = 1;
}

/* The older spark pass projects once, then draws a single shared quad. */

static void draw_demo_die_sparks(GsOT *ot)
{
    int i;
    struct SETUP_PARTICLE *p = setup_spark_particles;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer + p->phase;
        if (ticks >= -30) {
            if (ticks <= 15) {
                if (ticks == 15) {
                    p->depth = project_matrix_origin(&demo_dice_pool[i].screen,
                        &p->x, &p->y) * 2 / 33;
                } else if (ticks > 0) {
                    draw_die_spark_particle(i, ot, 128, 0, 4 - ticks / 3);
                } else if (ticks > -DD_DEMO_SPARK_FADE_TICKS) {
                    draw_die_spark_particle(i, ot, ticks * 6 + 128, 1, 4);
                }
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
}

/* Front message scroll and its three stereo sound cues. */

int demo_draw_scrolling_front_gauge_message(GsOT *ot)
{
    if (gauge_front.ticks > 0) {
        int width = gauge_front.length * 52 + 320;
        gauge_front.x = (width + 320) * gauge_front.ticks / 120 - width;
        draw_scaled_palette_text(gauge_front.x, gauge_front.y,
            gauge_front.text, 8192, 0, ot, gauge_front.kind);
        gauge_front.ticks--;
        if (gauge_front.player == 1 && gauge_front.ticks == 95)
            play_demo_sound_with_stereo_volume_and_pitch(14, ginfo.sound_volume * 3 / 4, 0, 0);
        if (gauge_front.player == 1 && gauge_front.ticks == 70)
            play_demo_sound_with_stereo_volume_and_pitch(14, 0, ginfo.sound_volume / 2, 0);
        if (gauge_front.player == 1 && gauge_front.ticks == 45)
            play_demo_sound_with_stereo_volume_and_pitch(14, ginfo.sound_volume / 8, ginfo.sound_volume / 8, 0);
    }
}

/* Player-check text leaves the screen when neither player is in check. */

static int draw_blinking_player_check_notice(GsOT *ot)
{
    short ticks;
    if (gauge_front.ticks > 0) {
        if (!players[0].alert && !players[1].alert) {
            gauge_front.ticks = 0;
            return;
        }
        ticks = gauge_front.ticks;
        if (ticks >= 15) {
            if ((ticks / 10) % 2 != 0)
                draw_scaled_palette_text(gauge_front.x, gauge_front.y,
                    gauge_front.text, 8192, 0, ot, gauge_front.kind);
        } else {
            gauge_front.x = -(ticks * 182) / 15 +
                (ticks - 15) * (((1 - gauge_front.kind * 2) * 7) << 1);
            gauge_front.y = -((15 - ticks) * 14) / 15 - 120;
            draw_scaled_palette_text(gauge_front.x, gauge_front.y,
                gauge_front.text, ticks * 8192 / 15, 0, ot, gauge_front.kind);
        }
        gauge_front.ticks--;
    }
}

int front_gauge_message_finished(void)
{
    return gauge_front.ticks <= 0;
}

/* Blink the back message before moving and shrinking it over its final 30 ticks. */
static void draw_blinking_back_gauge_message(GsOT *ot)
{
    short ticks = setup_gauge_back.ticks;
    if (ticks > 0) {
        if (ticks >= 30) {
            if ((short)(ticks / 20) % 3 != 0)
                draw_scaled_palette_text(setup_gauge_back.x, setup_gauge_back.y,
                    setup_gauge_back.text, 8192, 0, ot, 5);
        } else {
            setup_gauge_back.x = -(ticks * 234) / 30 - (ticks - 30) * 9;
            setup_gauge_back.y = -((30 - ticks) * 98) / 30 - 80;
            draw_scaled_palette_text(setup_gauge_back.x, setup_gauge_back.y, setup_gauge_back.text,
                ticks * 8192 / 30, 0, ot, 5);
        }
        setup_gauge_back.ticks--;
    }
}

/* Return whether the back message has no display ticks remaining. */
int back_gauge_message_finished(void)
{
    return setup_gauge_back.ticks <= 0;
}

/* Reveal the chain label progressively, then blink the count centered by digit width. */
static void draw_animated_chain_counter(GsOT *ot)
{
    char number[8];
    char label[] = "CHAIN";
    int x = -260, length;
    int ticks = hud_panel_state.ticks;
    if (ticks > 0) {
        if (ticks > 284) {
            length = 4 - (ticks - 284) / 4;
            label[length] = 0;
        }
        draw_large_hud_text(x - 39, -146, label, ot, hud_panel_state.player);
        if (hud_panel_state.ticks < 284 &&
            (hud_panel_state.ticks > 432 || hud_panel_state.ticks % 16 < 8)) {
            sprintf(number, "%d", hud_panel_state.value);
            if (hud_panel_state.value < 10)
                draw_large_hud_text(x + 13, -110, number, ot, hud_panel_state.player);
            else if (hud_panel_state.value < 100)
                draw_large_hud_text(x, -110, number, ot, hud_panel_state.player);
            else
                draw_large_hud_text(x - 13, -110, number, ot, hud_panel_state.player);
        }
        hud_panel_state.ticks--;
    }
}

/* Refresh numeric markers from held input and draw enabled labels for active players. */
void draw_demo_active_player_labels_and_refresh_markers(GsOT *ot)
{
    int i;
    char text[16];
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0) {
            if (demo_input_state_has_all_buttons(players[i].history[0], 16)) set_player_marker(i, 0);
            if (players[i].show_player_label) {
                sprintf(text, "%dP", i + 1);
                draw_large_hud_text(setup_panel_positions[i].x - 22,
                    setup_panel_positions[i].y + setup_panel_offset * 4 - 32,
                    text, ot, i);
                draw_panel_indicator(ot,
                    ((19 - player_config->width) * 512 +
                     (players[i].column - players[i].row) * 64) >> 1,
                    i);
            }
        }
    }
}

void draw_demo_player_labels_and_blink_com(GsOT *ot, int ticks)
{
    int i;
    char text[16];
    for (i = 0; i < player_config->player_count; i++) {
        if ((int)players[i].object.attribute >= 0) {
            if (players[i].cpu) {
                if ((ticks / 30) % 2) {
                    sprintf(text, "COM");
                    draw_large_hud_text(setup_panel_positions[i].x - 36,
                        setup_panel_positions[i].y + setup_panel_offset * 4 - 32,
                        text, ot, i);
                }
            } else {
                sprintf(text, "%dP", i + 1);
                draw_large_hud_text(setup_panel_positions[i].x - 22,
                    setup_panel_positions[i].y + setup_panel_offset * 4 - 32,
                    text, ot, i);
            }
        }
    }
    for (i = 0; i < player_config->player_count; i++) {
        if ((int)players[i].object.attribute >= 0) {
            draw_panel_indicator(ot,
                ((19 - player_config->width) * 512 +
                 (players[i].column - players[i].row) * 64) >> 1,
                i);
        }
    }
}

short setup_panel_offset;

/* Expire all configured players' numeric markers. */
void clear_player_markers(void)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) setup_marker_timers[i] = 0;
}

/* Arm a 90-tick marker when set, or a two-tick marker for a single draw. */
void set_player_marker(int player, int set)
{
    if (set) setup_marker_timers[player] = 90;
    else setup_marker_timers[player] = 2;
}

/* Draw active players' numeric markers and consume two ticks per displayed marker. */
void draw_player_markers(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (setup_marker_timers[i] > 0 && players[i].active > 0) {
            draw_two_colored_hud_digits_to_ot(setup_panel_positions[i].x - 16,
                setup_panel_positions[i].y + setup_panel_offset * 3 - 10,
                players[i].active, ot, i);
            setup_marker_timers[i] -= 2;
        }
    }
}

/* Full older HUD pass: shadows and particles precede the text displays. */

void draw_demo_solo_hud(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p;
    project_player_origins_to_screen();
    p = setup_shadows;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer;
        if (ticks >= 0) {
            if (ticks < 30) {
                if (ticks >= 21) draw_die_light_column(i, ot, 1);
                else if (ticks > 0) draw_die_light_column(i, ot, 0);
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    draw_demo_die_message_particles(ot);
    draw_demo_die_sparks(ot);
    demo_update_and_draw_die_display_effects(ot);
    demo_draw_and_advance_floating_scores(ot);
    update_and_draw_score_popups(ot);
    apply_pending_scores_and_stop_finished_score_sound();
    draw_blinking_back_gauge_message(ot);
    demo_draw_scrolling_front_gauge_message(ot);
    draw_animated_chain_counter(ot);
}

/* Advance die light columns and message particles, then draw the scrolling front message. */
void draw_demo_light_columns_and_front_message(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p;
    project_player_origins_to_screen();
    p = setup_shadows;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer;
        if (ticks >= 0) {
            if (ticks < 30) {
                if (ticks >= 21) draw_die_light_column(i, ot, 1);
                else if (ticks > 0) draw_die_light_column(i, ot, 0);
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    draw_demo_die_message_particles(ot);
    demo_draw_scrolling_front_gauge_message(ot);
}

int draw_battle_hud_effects_pass(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p;
    project_player_origins_to_screen();
    draw_and_advance_player_slot_messages(ot);
    draw_and_advance_hud_alerts(ot);
    draw_hud_slot_dice_and_advance_counters(ot);
    draw_blinking_player_check_notice(ot);
    p = setup_shadows;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer;
        if (ticks >= 0) {
            if (ticks < 30) {
                if (ticks >= 21) draw_die_light_column(i, ot, 1);
                else if (ticks > 0) draw_die_light_column(i, ot, 0);
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    draw_demo_die_message_particles(ot);
    draw_demo_die_sparks(ot);
    demo_update_and_draw_die_display_effects(ot);
    if (ginfo.frame % 20 == 1 &&
        (players[0].alert == 1 || players[1].alert == 1))
        play_demo_sound_at_volume(22, ginfo.sound_volume * 2 / 3);
}
