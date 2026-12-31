/* Shadow and number-popup display passes. */
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dd/state.h"
#include "dd/menus.h"
#include "dd/sound.h"
/* Same original owner as hud_projection.c, which supplies the initializer. */
int setup_hud_scale;
void draw_front_digit(int, GsOT *);


/* Start a 15-tick die spark with a random phase offset of zero to two. */
void start_die_spark_particle(int die, int phase)
{
    setup_spark_particles[die].timer = 15;
    setup_spark_particles[die].phase = phase + rand() % 3;
}

/* Start the front text gauge using its existing message. */

void start_front_gauge_message(int x, int player)
{
    gauge_front.x = 320;
    gauge_front.y = x;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = player;
}


void show_level_up_popup(int level_arg)
{
    short level = level_arg;
    play_demo_sound_effect(14);
    sprintf(gauge_front.text, "LEVEL %d", level);
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = 1;
}

void show_stage_title_popup(int stage_arg)
{
    short stage = stage_arg;
    if (ginfo.stage > 0) sprintf(gauge_front.text, "STAGE %d", stage);
    else sprintf(gauge_front.text, "RANDOM STAGE");
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = 0;
}


const char setup_player_check_format[] = "%dP CHECK";

/* Announce a player's CHECK using a one-based player number and a player-specific sound cue. */
void announce_player_check(short player)
{
    sprintf(gauge_front.text, setup_player_check_format, player + 1);
    gauge_front.x = -182;
    gauge_front.y = -110;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = player;
    play_demo_sound_at_player(52, ginfo.sound_volume, 99, player);
}


/* Start the 180-tick exhibition banner and its two player-specific sound cues. */
void announce_exhibition(short player)
{
    sprintf(setup_gauge_back.text, "EXHIBITION");
    setup_gauge_back.x = -234;
    setup_gauge_back.y = -80;
    setup_gauge_back.ticks = 180;
    setup_gauge_back.length = strlen(setup_gauge_back.text);
    setup_gauge_back.kind = player;
    play_demo_sound_at_player(48, ginfo.sound_volume, 99, player);
    play_demo_sound_at_player(2, ginfo.sound_volume, 0, player);
}

/* The older snapshot keeps the number panel visible for 300 ticks. */

void show_chain_count_panel(int value, int player)
{
    if (value >= 1000) value = 999;
    hud_panel_state.value = value;
    hud_panel_state.ticks = 300;
    hud_panel_state.player = player;
}

/* Draw light columns during the last 29 positive timer ticks, advancing twice as fast in mode 2. */
void draw_and_advance_die_light_columns(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p = setup_shadows;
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
}

void demo_draw_and_advance_floating_scores(GsOT *ot)
{
    int i;
    struct SETUP_DIGIT *p = setup_digits_back;
    for (i = 0; i < player_config->object_count; i++, p++) {
        if (p->value > 0 && p->timer > 0) {
            if (p->value > 288) {
                draw_floating_score(i, p->y + (p->value - 300) * 2, (300 - p->value) * 20, ot);
            } else if (p->value > 200) {
                draw_floating_score(i, p->y + (p->value - 300) / 3 - 18, p->value * 192 / 300, ot);
            } else if (p->value > 0) {
                draw_floating_score(i, p->y + (p->value - 300) / 3 - 18, p->value * 192 / 300, ot);
            }
            p->value--;
        }
    }
}

/* Draw active foreground digits and advance their countdown twice as fast in mode 2. */
void draw_and_advance_front_digits(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->object_count; i++) {
        if (front_digits[i].timer > 0 && front_digits[i].value > 0) {
            draw_front_digit(i, ot);
            front_digits[i].value--;
            if (ginfo.mode == GAME_MODE_WARS) front_digits[i].value--;
        }
    }
}

static inline int popup_base_scale(int time)
{
    return 122880 / (time + 10);
}

static inline int popup_cosine_correction(int cosine, int time)
{
    return cosine * 30 / (time + 10) - 4096;
}

/* Animate messages toward their player slots. At tick 240, negate the slot value, play the arrival cue and clear the message. */
void draw_and_advance_player_slot_messages(GsOT *ot)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (player_messages[i].value > 0) {
            if (player_messages[i].time == 0) player_messages[i].time = 1;
            else {
                if (player_messages[i].kind) {
                    if (player_messages[i].time < 111) {
                        int a = rcos((player_messages[i].time * 4096 / 240) * 8);
                        int size = popup_base_scale(player_messages[i].time) -
                            popup_cosine_correction(a, player_messages[i].time);
                        draw_rotated_hud_die_quad(player_messages[i].x0 + (player_messages[i].x1 - player_messages[i].x0) * player_messages[i].time / 240,
                            player_messages[i].y0 + (player_messages[i].y1 - player_messages[i].y0) * player_messages[i].time / 240, player_messages[i].value, ot,
                            size, (240 - player_messages[i].time) * 24576,
                            (ginfo.frame / 8 & 1) ? player_messages[i].player : 5,
                            (ginfo.frame / 8 % 2) * 64 + 128);
                    } else {
                        int size = 5120 - rcos((player_messages[i].time * 4096 / 240) * 8) / 4;
                        draw_rotated_hud_die_quad(player_messages[i].x0 + (player_messages[i].x1 - player_messages[i].x0) * player_messages[i].time / 240,
                            player_messages[i].y0 + (player_messages[i].y1 - player_messages[i].y0) * player_messages[i].time / 240, player_messages[i].value, ot,
                            size, (240 - player_messages[i].time) * 24576,
                            (ginfo.frame / 8 & 1) ? player_messages[i].player : 5,
                            (ginfo.frame / 8 % 2) * 64 + 128);
                    }
                } else {
                    int size = rsin(player_messages[i].time * 4096 / 480) / 2 + 4096;
                    draw_rotated_hud_die_quad(player_messages[i].x0 + (player_messages[i].x1 - player_messages[i].x0) * player_messages[i].time / 240,
                        player_messages[i].y0 + (player_messages[i].y1 - player_messages[i].y0) * player_messages[i].time / 240, player_messages[i].value, ot,
                        size, (240 - player_messages[i].time) * 24576, 5, 128);
                }
                player_messages[i].time++;
                if (player_messages[i].time >= 240) {
                    players[player_messages[i].player].mode_counters[player_messages[i].slot] *= -1;
                    play_demo_sound_effect(24);
                    update_player_check_alerts_and_panels(player_messages[i].player);
                    player_messages[i].value = 0;
                }
            }
        }
    }
}
