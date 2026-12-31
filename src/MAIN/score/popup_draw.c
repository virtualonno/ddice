/* Shadow and number-popup display passes. */
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include <stdlib.h>
#include "dd/state.h"
#include "dd/font.h"
#include "dd/sound.h"
/* Same original owner as hud_projection.c, which supplies the initializer. */
int setup_hud_scale;
void draw_front_digit(int, GsOT *);

/* Draw active die light columns and count down their timers, advancing twice as fast in mode 2. */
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

/* Draw a fading textured column from the top of the screen to the projected die position. The bright phase alternates frames and jitters horizontally. */
void draw_die_light_column(int die, GsOT *ot, int kind)
{
    short timer = setup_shadows[die].timer;
    u_char intensity = timer * 256 / 30;
    u_char frame;
    int offset;
    int width, x, y;
    if (kind == 0) {
        intensity /= 2;
        frame = 0;
        offset = 0;
    } else {
        frame = (short)(timer / 3) % 2;
        offset = (rand() % 3 - 1) * 4;
    }
    x = setup_shadows[die].x;
    y = setup_shadows[die].y;
    setRGB0(&setup_shadow_quad, intensity, intensity, intensity);
    setUVWH(&setup_shadow_quad, frame * 32, 0, 31, 255);
    width = (u_long)setup_hud_scale >> 8;
    setXY4(&setup_shadow_quad, x - width, -240, x + width, -240,
        x - width + offset, y, x + width + offset, y);
    GsSortPoly(&setup_shadow_quad, ot, setup_shadows[die].depth);
}

void draw_and_advance_floating_scores(GsOT *ot)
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

/* Draw foreground digits and reduce their remaining animation time by one tick, or two in mode 2. */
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

void draw_front_digit(int die, GsOT *ot)
{
    int intensity, digit;
    digit_sprite.y = front_digits[die].y + front_digits[die].value -
        front_digits[die].initial_scale - 20;
    intensity = front_digits[die].value * 192 / front_digits[die].initial_scale;
    shade_effect_sprite(&digit_sprite, front_digits[die].color, intensity);
    digit = front_digits[die].timer;
    digit_sprite.x = front_digits[die].x;
    digit_sprite.u = (digit % 4) * 16;
    digit_sprite.v = (digit / 4) * 21;
    set_font_color_and_transparency(front_digits[die].color, intensity, 1);
    draw_player_label_glyph(digit_sprite.x - 24, digit_sprite.y - 6, 92, ot);
    GsSortFastSprite(&digit_sprite, ot, ot_limit);
}


static inline int popup_base_scale(int time)
{
    return 122880 / (time + 10);
}
static inline int popup_cosine_correction(int cosine, int time)
{
    return cosine * 30 / (time + 10) - 4096;
}

/* Animate player messages toward their target slots. At tick 240, reverse the slot value's sign, play the completion sound and retire the message. */
void animate_player_slot_messages(GsOT *ot)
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
