/* Consecutive primitive initializers at the start of a larger display unit. */
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include <stdlib.h>
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/font.h"
#include "dd/sound.h"

/* These callers use the original unprototyped game-helper convention. */


struct SETUP_NOTICE setup_notice;
short setup_panel_horizontal;
short setup_marker_timers[5];
struct PANEL_POINT setup_panel_positions[5];
GsSPRITE digit_sprite;
POLY_FT4 player_notice_quad, indicator_quad;
POLY_FT4 demo_message_particle_quads[1], demo_setup_spark_quads[1];
struct TEXT_GAUGE gauge_front, setup_gauge_back;
struct POPUP_STATE hud_panel_state;

/* Prepare the opaque notice texture and clear the selected player. */
void init_player_notice_quad(u_short tpage, int abr)
{
    SetPolyFT4(&player_notice_quad);
    SetShadeTex(&player_notice_quad, 0);
    SetSemiTrans(&player_notice_quad, 0);
    player_notice_quad.tpage = tpage;
    player_notice_quad.clut = GetClut(0, 500);
    setUV4(&player_notice_quad, 64, 224, 95, 224, 64, 255, 95, 255);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, 192);
    setup_notice.x = 0;
    setup_notice.y = 0;
    setup_notice.player = -1;
}

/* Prepare the textured quad shared by player panel indicators. */
void init_indicator_quad(u_short tpage)
{
    SetPolyFT4(&indicator_quad);
    SetShadeTex(&indicator_quad, 0);
    SetSemiTrans(&indicator_quad, 0);
    indicator_quad.tpage = tpage;
    indicator_quad.clut = GetClut(0, 500);
    setUV4(&indicator_quad, 96, 160, 123, 160, 96, 191, 123, 191);
}

/* Prepare the translucent message quad and mark all die particles inactive. */
void init_message_particles(u_short tpage, int abr)
{
    int i;
    SetPolyFT4(&demo_message_particle_quads[0]);
    SetShadeTex(&demo_message_particle_quads[0], 0);
    SetSemiTrans(&demo_message_particle_quads[0], 1);
    demo_message_particle_quads[0].tpage = tpage;
    demo_message_particle_quads[0].clut = GetClut(0, 500);
    for (i = 0; i < 100; i++) {
        setup_particles[i].timer = -1;
        setup_particles[i].x = 0;
        setup_particles[i].y = 0;
    }
}

/* Prepare the spark quad and reset every spark timer to -30 with phase zero. */
void init_setup_spark_particles(u_short tpage, int abr)
{
    int i;
    SetPolyFT4(&demo_setup_spark_quads[0]);
    SetShadeTex(&demo_setup_spark_quads[0], 0);
    SetSemiTrans(&demo_setup_spark_quads[0], 1);
    demo_setup_spark_quads[0].tpage = tpage;
    demo_setup_spark_quads[0].clut = GetClut(16, 500);
    for (i = 0; i < 100; i++) {
        setup_spark_particles[i].timer = -30;
        setup_spark_particles[i].phase = 0;
        setup_spark_particles[i].x = 0;
        setup_spark_particles[i].y = 0;
    }
}

/* Clear both text gauges and return them to the right edge of the display. */
void reset_setup_text_gauges(void)
{
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 0;
    gauge_front.length = 0;
    setup_gauge_back.x = 320;
    setup_gauge_back.y = 0;
    setup_gauge_back.ticks = 0;
    setup_gauge_back.length = 0;
}

/* Configure the panel texture and place its scaling origin at the top center. */
void init_setup_panel_sprite(u_short tpage, int abr)
{
    setup_panel_sprite.attribute = 0x50000000 | (abr << 24);
    setup_panel_sprite.w = 76;
    setup_panel_sprite.h = 96;
    setup_panel_sprite.u = 160;
    setup_panel_sprite.v = 32;
    setup_panel_sprite.cy = 500;
    setup_panel_sprite.tpage = tpage;
    setup_panel_sprite.cx = 0;
    setup_panel_sprite.mx = 38;
    setup_panel_sprite.my = 0;
    setup_panel_sprite.rotate = 0;
}

/* Clear the HUD popup value and elapsed ticks. */
void reset_hud_panel_state(void)
{
    hud_panel_state.value = 0;
    hud_panel_state.ticks = 0;
}

int setup_hud_scale;
void draw_floating_digit(int, int, GsOT *);

/* Draw a column from the top of the display to the projected die position, optionally animating its texture and horizontal offset. */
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

/* Draws a die's floating score digits: "number <glyph 93> multiplier" while
 * its value is below 200, else their product, capping five-digit products at 9999. */
void draw_floating_score(int die, int y, int intensity, GsOT *ot)
{
    int x = setup_digits_back[die].x;
    int number, multiplier;
    digit_sprite.y = y;
    number = setup_digits_back[die].timer;
    multiplier = setup_digits_back[die].phase;
    shade_effect_sprite(&digit_sprite, setup_digits_back[die].color, intensity);
    switch (setup_digits_back[die].value < 200) {
    case 0:
        if (number < 10) {
            draw_floating_digit(x - 28, number, ot);
        } else if (number < 100) {
            draw_floating_digit(x - 44, number / 10, ot);
            draw_floating_digit(x - 28, number % 10, ot);
        } else {
            draw_floating_digit(x - 60, number / 100, ot);
            draw_floating_digit(x - 44, (number % 100) / 10, ot);
            draw_floating_digit(x - 28, number % 10, ot);
        }
        set_font_color_and_transparency(setup_digits_back[die].color, intensity, 1);
        draw_setup_font_character(x - 13, digit_sprite.y - 6, 93, ot);
        if (multiplier < 10) {
            draw_floating_digit(x + 10, multiplier % 10, ot);
        } else if (multiplier < 100) {
            draw_floating_digit(x + 10, multiplier / 10, ot);
            draw_floating_digit(x + 26, multiplier % 10, ot);
        } else {
            draw_floating_digit(x + 10, multiplier / 100, ot);
            draw_floating_digit(x + 26, (multiplier % 100) / 10, ot);
            draw_floating_digit(x + 42, multiplier % 10, ot);
        }
        break;
    case 1:
        number *= multiplier;
        if (number < 10) {
            draw_floating_digit(x - 8, number % 10, ot);
        } else if (number < 100) {
            draw_floating_digit(x - 16, (number % 100) / 10, ot);
            draw_floating_digit(x, number % 10, ot);
        } else if (number < 1000) {
            draw_floating_digit(x - 24, (number % 1000) / 100, ot);
            draw_floating_digit(x - 8, (number % 100) / 10, ot);
            draw_floating_digit(x + 8, number % 10, ot);
        } else if (number < 10000) {
            draw_floating_digit(x - 32, number / 1000, ot);
            draw_floating_digit(x - 16, (number % 1000) / 100, ot);
            draw_floating_digit(x, (number % 100) / 10, ot);
            draw_floating_digit(x + 16, number % 10, ot);
        } else {
            draw_floating_digit(x - 32, 9, ot);
            draw_floating_digit(x - 16, 9, ot);
            draw_floating_digit(x, 9, ot);
            draw_floating_digit(x + 16, 9, ot);
        }
        break;
    }
}

void draw_floating_digit(int x_arg, int digit_arg, GsOT *ot)
{
    short x = x_arg;
    short digit = digit_arg;
    digit_sprite.x = x;
    digit_sprite.u = (short)(digit % 4) * 16;
    digit_sprite.v = (digit / 4) * 21;
    GsSortFastSprite(&digit_sprite, ot, ot_limit);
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
    draw_setup_font_character(digit_sprite.x - 24, digit_sprite.y - 6, 92, ot);
    GsSortFastSprite(&digit_sprite, ot, ot_limit);
}

/* Animate the notice width over a 64-frame cycle while retaining its scaled height. */
void draw_player_notice(GsOT *ot, int size)
{
    int width = size * rsin((ginfo.frame % 64) * 64) / 16777216;
    int height = size / 4096;
    setXY4(&player_notice_quad, setup_notice.x - width, setup_notice.y - height,
        setup_notice.x + width, setup_notice.y - height,
        setup_notice.x - width, setup_notice.y + height,
        setup_notice.x + width, setup_notice.y + height);
    GsSortPoly(&player_notice_quad, ot, ot_limit);
}

void draw_clamped_pulsing_notice(int x_arg, int y_arg, GsOT *ot, int size_arg, int timer)
{
    short x = x_arg;
    short y = y_arg;
    short size = size_arg;
    int width = size * (rsin((timer % 256) * 16) << 4) / 16777216;
    int height = size / 256;
    int intensity = rsin(((timer - 32) % 128) * 32) / 64 + 127;
    width = width < -height + 1 ? -height + 1 : width > height - 1 ? height - 1 : width;
    setXY4(&player_notice_quad, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, intensity);
    GsSortPoly(&player_notice_quad, ot, ot_limit);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_WHITE, 128);
}

void draw_pulsing_notice(int x, int y, GsOT *ot, int size_arg, int timer)
{
    short size = size_arg;
    int width = size * (rsin((timer % 256) * 16) << 4) / 16777216;
    int height = size / 256;
    int intensity = rsin(((timer - 32) % 128) * 32) / 64 + 127;
    setXY4(&player_notice_quad, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, intensity);
    GsSortPoly(&player_notice_quad, ot, ot_limit);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_WHITE, 128);
}

void draw_shaded_notice(int x, int y, GsOT *ot, short size, int intensity)
{
    int width = size * (rsin(960) << 4) / 16777216;
    int height = size / 256;
    setXY4(&player_notice_quad, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, intensity);
    GsSortPoly(&player_notice_quad, ot, ot_limit);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_WHITE, 128);
}


void draw_panel_indicator(GsOT *ot, int size_arg, int player_arg)
{
    short size = size_arg;
    short player = player_arg;
    int width = size * 14 / 4096;
    int height = size / 256;
    int x = setup_panel_positions[player].x;
    int y = setup_panel_positions[player].y + setup_panel_offset * 3 - 8;
    setXY4(&indicator_quad, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    shade_effect_primitive(&indicator_quad, player, 192);
    GsSortPoly(&indicator_quad, ot, ot_limit);
}

void draw_oriented_indicator(int x, int y, GsOT *ot, short size, char vertical, short player)
{
    int width, height, x2;
    if (!vertical) {
        y -= 4;
        width = size * 14 / 4096;
        height = size / 256;
        setXY4(&indicator_quad, x - width, y - height, x + width, y - height,
            x - width, y + height, x + width, y + height);
    } else {
        x2 = x - 4;
        width = size / 256;
        height = size * 14 / 4096;
        setXY4(&indicator_quad, x2 - width, y - height, x2 - width, y + height,
            x2 + width, y - height, x2 + width, y + height);
    }
    shade_effect_primitive(&indicator_quad, player, 192);
    GsSortPoly(&indicator_quad, ot, ot_limit);
}

short setup_panel_offset;

/* Stretch the panel vertically from the display top using the selected panel position and scroll offset. */
void draw_stretched_setup_panel(GsOT *ot, int scale_arg, int position_arg, int intensity_arg)
{
    short scale = scale_arg;
    short position = position_arg;
    short intensity = intensity_arg;
    int top;
    setup_panel_sprite.x = setup_panel_positions[position].x;
    setup_panel_sprite.y = -240;
    shade_effect_sprite(&setup_panel_sprite, EFFECT_COLOR_WHITE, intensity);
    setup_panel_sprite.scalex = scale * 2;
    top = setup_panel_offset * 3 - 240;
    setup_panel_sprite.scaley =
        ((setup_panel_positions[position].y - top) << 12) / 96;
    GsSortSprite(&setup_panel_sprite, ot, ot_limit);
}

/* The older snapshot draws through one shared particle primitive. */
void draw_die_message_particle(int die, GsOT *ot, int intensity, int frame_arg)
{
    u_char frame = frame_arg;
    int v = frame * 40;
    int scale = (u_long)(board_cell_hud_scale(demo_dice_pool[die].column,
        demo_dice_pool[die].row) * setup_hud_scale) >> 12;
    int width = scale / 128;
    int height = scale * 40 / 4096;
    int x = setup_particles[die].x;
    int y = setup_particles[die].y;
    setUVWH(&demo_message_particle_quads[0], 32, v, 63, 39);
    setRGB0(&demo_message_particle_quads[0], intensity, intensity, intensity);
    setXY4(&demo_message_particle_quads[0], x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    GsSortPoly(&demo_message_particle_quads[0], ot, setup_particles[die].depth);
}

/* The older spark renderer reuses one primitive for every projected die. */
void draw_die_spark_particle(int die, GsOT *ot, int intensity_arg, int translucent_arg,
                             int frame_arg)
{
    u_char intensity = intensity_arg;
    u_char translucent = translucent_arg;
    u_char frame = frame_arg;
    int v = frame * 40;
    int scale = (u_long)(board_cell_hud_scale(demo_dice_pool[die].column,
        demo_dice_pool[die].row) * setup_hud_scale) >> 12;
    int width = scale / 128;
    int height = scale * 20 / 4096;
    int x = setup_spark_particles[die].x;
    int y = setup_spark_particles[die].y - height;
    if (translucent == 1) SetSemiTrans(&demo_setup_spark_quads[0], 1);
    else SetSemiTrans(&demo_setup_spark_quads[0], 0);
    setUVWH(&demo_setup_spark_quads[0], 64, v, 63, 39);
    setXY4(&demo_setup_spark_quads[0], x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    setRGB0(&demo_setup_spark_quads[0], intensity, intensity, intensity);
    GsSortPoly(&demo_setup_spark_quads[0], ot, setup_spark_particles[die].depth);
}


/* Start a 32-tick shadow at the projected cell center and play the falling cue outside mode 2. */
void start_falling_die_shadow_and_sound(int die)
{
    setup_shadows[die].depth =
        board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].depth - 1;
    setup_shadows[die].x =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x3) / 2;
    setup_shadows[die].y =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y3) / 2;
    setup_shadows[die].timer = 32;
    if (ginfo.mode != GAME_MODE_WARS) play_demo_sound_at_die(23, ginfo.sound_volume / 2, 0, die);
}

/* Start a front number popup at the projected die cell's center. */
void demo_start_die_digit_effect(int die, int timer_arg, int value_arg, int color_arg)
{
    short timer = timer_arg;
    short value = value_arg;
    u_char color = color_arg;
    setup_digits_back[die].x =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x3) / 2;
    setup_digits_back[die].y =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y3) / 2 - 100;
    if (value >= 1000) value = 999;
    setup_digits_back[die].timer = timer;
    setup_digits_back[die].phase = value;
    setup_digits_back[die].value = 300;
    setup_digits_back[die].color = color;
}

void start_front_digit_effect(int die, int timer_arg, int scale_arg, int color_arg)
{
    u_char timer = timer_arg;
    short scale = scale_arg;
    u_char color = color_arg;
    front_digits[die].x =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x3) / 2;
    front_digits[die].y =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y3) / 2;
    front_digits[die].timer = timer;
    front_digits[die].initial_scale = scale;
    front_digits[die].value = scale;
    front_digits[die].color = color;
}

/* Message-slot lookup from the later part of this display unit. */

int find_free_player_message_slot(void)
{
    int i;
    for (i = 0; i < 10; i++) if (player_messages[i].value == 0) return i;
    return -1;
}

/* Return the first message index matching the requested value, or -1 if absent. */
int find_player_message_by_kind(int kind)
{
    int i;
    for (i = 0; i < 10; i++) if (player_messages[i].value == kind) return i;
    return -1;
}

/* Return true when every numbered slot from one through six is nonzero. */
int player_has_all_six_slots(short player)
{
    int count = 0, i;
    struct PLAYER_STATE *records = players;
    for (i = 0; i < 6; i++) if (records[player].mode_counters[i + 1] == 0) count++;
    return count == 0;
}

/* Posts a collected slot value as a floating message that flies from the
 * die to the player's slot gauge, or retargets the message already
 * showing that kind. */
void post_or_retarget_player_slot_message(int die, int kind, int slot, int player)
{
    int index = find_player_message_by_kind(kind);
    int i;
    if (index == -1) {
        index = find_free_player_message_slot();
        if (index == -1) {
            players[player].mode_counters[slot] = -players[player].mode_counters[slot];
            return;
        }
        player_messages[index].x0 =
            (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x0 +
             board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x3) / 2;
        player_messages[index].y0 =
            (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y0 +
             board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y3) / 2 +
            setup_panel_offset * 2;
        player_messages[index].x1 = (slot - 1) * 40 + 16;
        if (!player) player_messages[index].x1 += get_hud_slot_panel_x(0);
        else player_messages[index].x1 += get_hud_slot_panel_x(1);
        player_messages[index].y1 = -164;
        player_messages[index].value = kind;
        player_messages[index].player = player;
        player_messages[index].slot = slot;
        player_messages[index].time = 0;
        if (player_has_all_six_slots(player)) player_messages[index].kind = 1;
        else player_messages[index].kind = 0;
    } else {
        play_demo_sound_at_player(53, ginfo.sound_volume, 99, player);
        player_messages[index].x0 +=
            (player_messages[index].x1 - player_messages[index].x0) *
            player_messages[index].time / 240;
        player_messages[index].y0 +=
            (player_messages[index].y1 - player_messages[index].y0) *
            player_messages[index].time / 240;
        player_messages[index].x1 = (slot - 1) * 40 + 16;
        if (!player) player_messages[index].x1 += get_hud_slot_panel_x(0);
        else player_messages[index].x1 += get_hud_slot_panel_x(1);
        player_messages[index].y1 = -164;
        player_messages[index].player = player;
        player_messages[index].slot = slot;
        player_messages[index].time = 0;
        if (player_has_all_six_slots(player)) player_messages[index].kind = 1;
        else player_messages[index].kind = 0;
        for (i = 0; i < 10; i++) {
            if (player_messages[i].player == !player) player_messages[i].kind = 0;
        }
    }
}

/* Show a positive slot value for 120 ticks, play the opponent's cue and clear the player's message completion flags. */
void start_player_slot_alert_and_sound(int player, int slot)
{
    int i;
    if (players[player].mode_counters[slot] > 0) {
        hud_alerts[player][slot - 1].timer = 120;
        hud_alerts[player][slot - 1].value = players[player].mode_counters[slot];
        players[player].alert = 0;
        play_demo_sound_at_player(53, ginfo.sound_volume, 99, !player);
        for (i = 0; i < 10; i++) {
            if (player_messages[i].player == player) player_messages[i].kind = 0;
        }
        layout_hud_slot_panels();
    }
}

/* Particle activation shares the display unit's small-data flag. */
short setup_particle_active;

/* Start a message particle at the projected cell center and play its sound only on the first activation. */
void start_die_message_particle_and_sound(int die)
{
    if (ginfo.mode == GAME_MODE_WARS) return;
    if (demo_dice_pool[die].orientation_code / 1000 == 1) return;
    setup_particles[die].depth =
        board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].depth - 1;
    if (setup_particles[die].depth < 0) setup_particles[die].depth = 0;
    setup_particles[die].x =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.x3) / 2;
    setup_particles[die].y =
        (board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y0 +
         board_squares[demo_dice_pool[die].row][demo_dice_pool[die].column].small.y3) / 2;
    setup_particles[die].timer = 30;
    if (!setup_particle_active) play_demo_sound_at_die(11, ginfo.sound_volume, 0, die);
    setup_particle_active = 1;
}
