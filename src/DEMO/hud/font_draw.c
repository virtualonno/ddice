/* Consecutive font color and digit drawing helpers. */
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/hud.h"
#include "dd/font.h"

GsSPRITE setup_clock_sprites[4], hud_font_sprites[2];
GsSPRITE font_shade_sprite, setup_font_char_sprite;
POLY_FT4 screen_score_quads[1], font_quad;

void init_hud_digit_and_clock_sprites(u_short tpage, int abr)
{
    int i, mode;
    for (i = 0; i < 2; i++) {
        hud_font_sprites[i].attribute = 0x10000000 | (abr << 24);
        hud_font_sprites[i].w = 16;
        hud_font_sprites[i].h = 21;
        hud_font_sprites[i].tpage = tpage;
        hud_font_sprites[i].cx = 0;
        hud_font_sprites[i].cy = 486;
        hud_font_sprites[i].mx = 8;
        hud_font_sprites[i].my = 10;
        hud_font_sprites[i].scalex = 4096;
        hud_font_sprites[i].scaley = 4096;
        hud_font_sprites[i].rotate = 0;
    }
    for (i = 0; i < 4; i++) {
        setup_clock_sprites[i].attribute = 0x10000000 | (abr << 24);
        setup_clock_sprites[i].w = 16;
        setup_clock_sprites[i].h = 21;
        setup_clock_sprites[i].tpage = tpage;
        setup_clock_sprites[i].cx = 0;
        setup_clock_sprites[i].cy = 486;
        setup_clock_sprites[i].mx = 8;
        setup_clock_sprites[i].my = 10;
        setup_clock_sprites[i].scalex = 4096;
        setup_clock_sprites[i].scaley = 4096;
        setup_clock_sprites[i].rotate = 0;
        set_effect_color(&setup_clock_sprites[i], EFFECT_COLOR_WHITE);
        mode = ginfo.mode;
        if (mode == 0) setup_clock_sprites[i].y = -180;
        else setup_clock_sprites[i].y = mode == 1 ? -172 : -150;
    }
    SetPolyFT4(&screen_score_quads[0]);
    SetShadeTex(&screen_score_quads[0], 0);
    SetSemiTrans(&screen_score_quads[0], 1);
    setRGB0(&screen_score_quads[0], 128, 128, 128);
    screen_score_quads[0].tpage = tpage;
    screen_score_quads[0].clut = GetClut(0, 486);
}

void init_hud_font_sprites_and_quad(u_short tpage, int abr)
{
    setup_font_char_sprite.w = 24;
    setup_font_char_sprite.h = 32;
    setup_font_char_sprite.tpage = tpage;
    setup_font_char_sprite.cx = 0;
    setup_font_char_sprite.cy = 486;
    setup_font_char_sprite.mx = 12;
    setup_font_char_sprite.my = 16;
    setup_font_char_sprite.scalex = 4096;
    setup_font_char_sprite.scaley = 4096;
    setup_font_char_sprite.rotate = 0;
    font_shade_sprite.attribute = 0x10000000;
    font_shade_sprite.w = 12;
    font_shade_sprite.h = 16;
    font_shade_sprite.tpage = tpage;
    font_shade_sprite.cx = 0;
    font_shade_sprite.cy = 486;
    font_shade_sprite.mx = 12;
    font_shade_sprite.my = 16;
    font_shade_sprite.scalex = 4096;
    font_shade_sprite.scaley = 4096;
    font_shade_sprite.rotate = 0;
    SetPolyFT4(&font_quad);
    SetShadeTex(&font_quad, 0);
    SetSemiTrans(&font_quad, 0);
    setRGB0(&font_quad, 128, 128, 128);
    font_quad.tpage = tpage;
    font_quad.clut = GetClut(0, 486);
}

void set_hud_digit_color(int color)
{
    set_effect_color(&hud_font_sprites[0], (short)color);
}

void set_hud_digit_pair_color(short color)
{
    set_effect_color(&hud_font_sprites[0], color);
    set_effect_color(&hud_font_sprites[1], color);
}

void set_font_color_and_transparency(int color_arg, int intensity_arg, int semi_arg)
{
    short color = color_arg;
    short intensity = intensity_arg;
    short semi = semi_arg;
    if (semi == 1) {
        SetSemiTrans(&font_quad, 1);
        setup_font_char_sprite.attribute = 0x50000000;
    } else {
        SetSemiTrans(&font_quad, 0);
        setup_font_char_sprite.attribute = 0x10000000;
    }
    shade_effect_sprite(&setup_font_char_sprite, color, intensity);
    shade_effect_primitive(&font_quad, color, intensity);
}

void set_font_rgb_and_transparency(int red, int green, int blue, short semi)
{
    if (semi == 1) {
        SetSemiTrans(&font_quad, 1);
        setup_font_char_sprite.attribute = 0x50000000;
    } else {
        SetSemiTrans(&font_quad, 0);
        setup_font_char_sprite.attribute = 0x10000000;
    }
    setup_font_char_sprite.r = red;
    setup_font_char_sprite.g = green;
    setup_font_char_sprite.b = blue;
    setRGB0(&font_quad, red, green, blue);
}

void set_small_font_shading(short color, short intensity)
{
    shade_effect_sprite(&font_shade_sprite, color, intensity);
}

void draw_hud_digit_to_ot(short x, short y, short digit, GsOT *ot)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
}


/* Single digit using the font pass's current ordering table. */
void draw_hud_digit(short x, short y, short digit)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, ot_limit);
}

void draw_hud_digit_at_depth(int x, int y, int number, int z)
{
    short digit = number;
    u_short depth = z;
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, depth);
}

void draw_transformed_hud_digit_to_ot(int x, int y, short digit, GsOT *ot, short scale_x, short scale_y, int rotation, short color)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    hud_font_sprites[0].scalex = scale_x;
    hud_font_sprites[0].scaley = scale_y;
    hud_font_sprites[0].rotate = rotation;
    shade_effect_sprite(&hud_font_sprites[0], color, 128);
    GsSortSprite(&hud_font_sprites[0], ot, ot_limit);
}

void draw_alternate_hud_digit(short x, short y, short digit, short color)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16 + 64;
    hud_font_sprites[0].v = (digit / 4) * 21;
    set_effect_color(&hud_font_sprites[0], color);
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, ot_limit);
}

void draw_two_colored_hud_digits_to_ot(int x, int y, int value, GsOT *ot, int player)
{
    short number = value, color = player;
    int digit;
    set_hud_digit_pair_color(color);
    digit = (short)((short)(number % 100) / 10);
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    digit = (short)(number % 10);
    hud_font_sprites[1].x = x + 18;
    hud_font_sprites[1].y = y;
    hud_font_sprites[1].u = (digit % 4) * 16;
    hud_font_sprites[1].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    GsSortFastSprite(&hud_font_sprites[1], ot, ot_limit);
}

void draw_two_hud_digits_to_ot(short x, short y, short number, GsOT *ot)
{
    int digit;
    digit = (number % 100) / 10;
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    digit = number % 10;
    hud_font_sprites[1].x = x + 18;
    hud_font_sprites[1].y = y;
    hud_font_sprites[1].u = (digit % 4) * 16;
    hud_font_sprites[1].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    GsSortFastSprite(&hud_font_sprites[1], ot, ot_limit);
}

/* Draw the last two decimal digits, including a leading zero, in the current effect ordering table. */
void draw_two_colored_hud_digits(int x, int y, int number_arg, int color_arg)
{
    short number = number_arg;
    short color = color_arg;
    int i, digit;
    for (i = 0; i < 2; i++) set_effect_color(&hud_font_sprites[i], color);
    digit = (short)((short)(number % 100) / 10);
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    digit = (short)(number % 10);
    hud_font_sprites[1].x = x + 18;
    hud_font_sprites[1].y = y;
    hud_font_sprites[1].u = (digit % 4) * 16;
    hud_font_sprites[1].v = (digit / 4) * 21;
    for (i = 0; i < 2; i++)
        GsSortFastSprite(&hud_font_sprites[i], effect_order_table, ot_limit);
}

/* Two digits sharing the shaded sprite and explicit ordering depth. */
void draw_two_digits(x, y, number, depth, color)
short x, y, number, color;
u_short depth;
{
    short digit;
    shade_effect_sprite(&hud_font_sprites[0], color, 144);
    digit = (short)(number % 100) / 10;
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, depth);
    digit = number % 10;
    hud_font_sprites[0].x = x + 18;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, depth);
}

void draw_three_hud_digits_to_ot(x, y, number, ot, color)
short x, y, number;
GsOT *ot;
short color;
{
    set_hud_digit_color(color);
    draw_hud_digit_to_ot(x, y, (number % 1000) / 100, ot);
    draw_hud_digit_to_ot(x + 18, y, (number % 100) / 10, ot);
    draw_hud_digit_to_ot(x + 36, y, number % 10, ot);
}

void draw_four_hud_digits_to_ot(x, y, number, ot, color)
short x, y, number, color;
GsOT *ot;
{
    set_hud_digit_color(color);
    draw_hud_digit_to_ot(x, y, (number % 10000) / 1000, ot);
    draw_hud_digit_to_ot(x + 18, y, (number % 1000) / 100, ot);
    draw_hud_digit_to_ot(x + 36, y, (number % 100) / 10, ot);
    draw_hud_digit_to_ot(x + 54, y, number % 10, ot);
}

void draw_five_hud_digits_to_ot(short x, short y, int number, GsOT *ot, short color)
{
    set_hud_digit_color(color);
    draw_hud_digit_to_ot(x, y, (number % 100000) / 10000, ot);
    draw_hud_digit_to_ot(x + 18, y, (number % 10000) / 1000, ot);
    draw_hud_digit_to_ot(x + 36, y, (number % 1000) / 100, ot);
    draw_hud_digit_to_ot(x + 54, y, (number % 100) / 10, ot);
    draw_hud_digit_to_ot(x + 72, y, number % 10, ot);
}

void draw_six_hud_digits_to_ot(short x, short y, int number, GsOT *ot, short color)
{
    set_hud_digit_color(color);
    draw_hud_digit_to_ot(x, y, (number % 1000000) / 100000, ot);
    draw_hud_digit_to_ot(x + 18, y, (number % 100000) / 10000, ot);
    draw_hud_digit_to_ot(x + 36, y, (number % 10000) / 1000, ot);
    draw_hud_digit_to_ot(x + 54, y, (number % 1000) / 100, ot);
    draw_hud_digit_to_ot(x + 72, y, (number % 100) / 10, ot);
    draw_hud_digit_to_ot(x + 90, y, number % 10, ot);
}

void draw_five_hud_digits(int x, int y, int number, short color)
{
    set_hud_digit_color(color);
    draw_hud_digit(x, y, (number % 100000) / 10000);
    draw_hud_digit(x + 18, y, (number % 10000) / 1000);
    draw_hud_digit(x + 36, y, (number % 1000) / 100);
    draw_hud_digit(x + 54, y, (number % 100) / 10);
    draw_hud_digit(x + 72, y, number % 10);
}

void draw_six_hud_digits(x, y, number, color)
short x, y;
int number;
short color;
{
    set_hud_digit_color(color);
    draw_hud_digit(x, y, (number % 1000000) / 100000);
    draw_hud_digit(x + 18, y, (number % 100000) / 10000);
    draw_hud_digit(x + 36, y, (number % 10000) / 1000);
    draw_hud_digit(x + 54, y, (number % 1000) / 100);
    draw_hud_digit(x + 72, y, (number % 100) / 10);
    draw_hud_digit(x + 90, y, number % 10);
}

static int draw_scaled_score_digit(int, int, int, int);

void demo_draw_pending_hud_score(int x_arg, int number, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    int pulse = score_pending[0];
    int scale, y_scale, intensity;
    if (pulse >= 5) {
        scale = 6144;
        intensity = 64;
    } else {
        scale = 4096 + pulse * 512;
        intensity = pulse * 16;
    }
    shade_effect_primitive(&screen_score_quads[0], color, intensity);
    draw_scaled_score_digit(x, (number % 1000000) / 100000, y_scale = scale * 7 / 5, color);
    draw_scaled_score_digit(x + 18, (number % 100000) / 10000, y_scale, color);
    draw_scaled_score_digit(x + 36, (number % 10000) / 1000, y_scale, color);
    draw_scaled_score_digit(x + 54, (number % 1000) / 100, y_scale, color);
    draw_scaled_score_digit(x + 72, (number % 100) / 10, y_scale, color);
    draw_scaled_score_digit(x + 90, number % 10, y_scale, color);
    shade_effect_primitive(&screen_score_quads[0], color, intensity + 64);
    draw_scaled_score_digit(x, (number % 1000000) / 100000, scale, color);
    draw_scaled_score_digit(x + 18, (number % 100000) / 10000, scale, color);
    draw_scaled_score_digit(x + 36, (number % 10000) / 1000, scale, color);
    draw_scaled_score_digit(x + 54, (number % 1000) / 100, scale, color);
    draw_scaled_score_digit(x + 72, (number % 100) / 10, scale, color);
    draw_scaled_score_digit(x + 90, number % 10, scale, color);
}

static int draw_scaled_score_digit(int x, int digit_arg, int scale_arg, int color_arg)
{
    short digit = digit_arg;
    short scale = scale_arg;
    short color = color_arg;
    int cx = x + 8;
    int u = (short)(digit % 4) * 16 + 64;
    int v = (digit / 4) * 21;
    int half_width = scale / 512;
    int half_height = scale * 21 / 8192;
    setUV4(&screen_score_quads[0], u, v, u + 16, v, u, v + 20, u + 16, v + 20);
    setXY4(&screen_score_quads[0], cx - half_width, -170 - half_height,
        cx + half_width - 1, -170 - half_height,
        cx - half_width, -170 + half_height - 1,
        cx + half_width - 1, -170 + half_height - 1);
    GsSortPoly(&screen_score_quads[0], effect_order_table, ot_limit);
}

void draw_scaled_hud_digits_to_ot(int x_arg, int y_arg, int number, int digits_arg, GsOT *ot,
                                  int color_arg, int scale_arg)
{
    short x = x_arg;
    short y = y_arg;
    u_char digits = digits_arg;
    short color = color_arg;
    short scale = scale_arg;
    int divisor = 1;
    short i;
    for (i = 0; i < digits; i++) divisor *= 10;
    for (i = 0; i < digits; i++) {
        short digit;
        int spacing = scale * 18;
        hud_font_sprites[0].x = x + (i * spacing) / 4096;
        hud_font_sprites[0].y = y;
        digit = (number % divisor) / (divisor / 10);
        hud_font_sprites[0].u = (short)(digit % 4) * 16;
        hud_font_sprites[0].v = (digit / 4) * 21;
        hud_font_sprites[0].scalex = scale;
        hud_font_sprites[0].scaley = scale;
        hud_font_sprites[0].rotate = 0;
        shade_effect_sprite(&hud_font_sprites[0], color, 128);
        GsSortSprite(&hud_font_sprites[0], ot, ot_limit);
        divisor /= 10;
    }
}

/* Show seconds and hundredths when the minute field is zero, otherwise show minutes and seconds. */
void draw_short_game_clock(int x, GsOT *ot)
{
    int seconds = (ginfo.frame / 60) % 60;
    int minutes = (ginfo.frame / 60 / 60) % 60;
    int i;
    if (minutes == 0) {
        set_effect_color(&hud_font_sprites[0], EFFECT_COLOR_WHITE);
        hud_font_sprites[0].x = x - 6;
        hud_font_sprites[0].y = setup_clock_sprites[0].y;
        hud_font_sprites[0].u = 48;
        hud_font_sprites[0].v = 42;
        GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
        setup_clock_sprites[0].x = x - 38;
        setup_clock_sprites[0].u = (((seconds % 100) / 10) % 4) * 16;
        setup_clock_sprites[0].v = (((seconds % 100) / 10) / 4) * 21;
        setup_clock_sprites[1].x = x - 20;
        setup_clock_sprites[1].u = ((seconds % 10) % 4) * 16;
        setup_clock_sprites[1].v = ((seconds % 10) / 4) * 21;
        setup_clock_sprites[2].x = x + 4;
        setup_clock_sprites[2].u = ((((ginfo.frame * 5 / 3) % 100) / 10) % 4) * 16;
        setup_clock_sprites[2].v = ((((ginfo.frame * 5 / 3) % 100) / 10) / 4) * 21;
        setup_clock_sprites[3].x = x + 22;
        setup_clock_sprites[3].u = ((((ginfo.frame * 5 / 3) % 100) % 10) % 4) * 16;
        setup_clock_sprites[3].v = ((((ginfo.frame * 5 / 3) % 100) % 10) / 4) * 21;
    } else {
        setup_clock_sprites[0].x = x - 28;
        setup_clock_sprites[0].u = (minutes % 4) * 16;
        setup_clock_sprites[0].v = (minutes / 4) * 21;
        setup_clock_sprites[1].x = x - 15;
        setup_clock_sprites[1].u = 32;
        setup_clock_sprites[1].v = 42;
        setup_clock_sprites[2].x = x - 1;
        setup_clock_sprites[2].u = (((seconds % 100) / 10) % 4) * 16;
        setup_clock_sprites[2].v = (((seconds % 100) / 10) / 4) * 21;
        setup_clock_sprites[3].x = x + 17;
        setup_clock_sprites[3].u = ((seconds % 10) % 4) * 16;
        setup_clock_sprites[3].v = ((seconds % 10) / 4) * 21;
    }
    for (i = 0; i < 4; i++) GsSortFastSprite(&setup_clock_sprites[i], ot, ot_limit);
}

static inline void clock_font_digit(short x, short y, short digit, GsOT *ot)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
}



/* Display elapsed frames as hours, minutes, seconds and hundredths, saturating at 9:59:59.99. */
void draw_extended_game_clock(short x, short y, GsOT *ot)
{
    u_long frames = ginfo.frame;
    short seconds, minutes, hours, x2;
    if (frames > 2159999) frames = 2159999;
    seconds = (frames / 60) % 60;
    minutes = (frames / 60 / 60) % 60;
    hours = (frames / 60 / 60 / 60) % 10;
    set_effect_color(&hud_font_sprites[0], EFFECT_COLOR_WHITE);
    x2 = x + 16;
    clock_font_digit(x - 16, y, hours, ot);
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 32;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    draw_two_colored_hud_digits_to_ot(x2, y, minutes, ot, 5);
    hud_font_sprites[0].x = x + 48;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 32;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    draw_two_colored_hud_digits_to_ot(x2 + 48, y, seconds, ot, 5);
    hud_font_sprites[0].x = x + 96;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 48;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    if (frames == 2159999) draw_two_colored_hud_digits_to_ot(x2 + 96, y, 99, ot, 5);
    else draw_two_colored_hud_digits_to_ot(x2 + 96, y, (frames * 5 / 3) % 100, ot, 5);
}

void draw_setup_font_character(x, y, character, ot)
short x, y, character;
GsOT *ot;
{
    if (character < 48 || character > 96) return;
    if (character < 58) character += 50;
    character -= 58;
    setup_font_char_sprite.x = x;
    setup_font_char_sprite.y = y;
    setup_font_char_sprite.u = (short)(character % 10) * 24;
    setup_font_char_sprite.v = (short)(character / 10) * 32 + 64;
    GsSortFastSprite(&setup_font_char_sprite, ot, ot_limit);
}

void draw_small_font_character(int x, int y, int character, GsOT *ot)
{
    if (character < 65) character += 43;
    character -= 65;
    font_shade_sprite.x = x;
    font_shade_sprite.y = y;
    font_shade_sprite.u = (character % 9) * 12 + 128;
    font_shade_sprite.v = (character / 9) * 16;
    GsSortFastSprite(&font_shade_sprite, ot, ot_limit);
}

void draw_scaled_setup_font_character(int x, int y, short character, short scale, GsOT *ot)
{
    int u, v;
    int half_width, half_height, left, top;
    if (character < 48 || character > 96) return;
    if (character < 58) character += 50;
    character -= 58;
    u = (short)(character % 10) * 24;
    v = (short)(character / 10) * 32 + 64;
    half_width = scale * 12 / 4096;
    half_height = scale / 256;
    setUV4(&font_quad, u, v, u + 24, v, u, v + 32, u + 24, v + 32);
    left = x - half_width;
    top = y - half_height;
    setXY4(&font_quad, left, top, left + half_width * 2 - 1, top,
        left, top + half_height * 2 - 1, left + half_width * 2 - 1, top + half_height * 2 - 1);
    GsSortPoly(&font_quad, ot, ot_limit);
}

void draw_centered_small_font_character(short x, short y, short character, GsOT *ot, short color)
{
    if (character < 65) character += 43;
    character -= 65;
    font_shade_sprite.x = x - 6;
    font_shade_sprite.y = y - 8;
    font_shade_sprite.u = (short)(character % 9) * 12 + 128;
    font_shade_sprite.v = (short)(character / 9) * 16;
    shade_effect_sprite(&font_shade_sprite, color, 128);
    GsSortFastSprite(&font_shade_sprite, ot, ot_limit);
}

void draw_scaled_palette_glyph(int x_arg, int y_arg, int ch_arg, int scale_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    short col, row;
    int u, v, w, h;
    unsigned char r, g, b;
    if ((unsigned short)(ch - '0') < 50) {
        if (ch < ':') ch += 50;
        ch -= ':';
        col = ch % 10;
        row = ch / 10;
        u = col * 24;
        v = row * 32 + 64;
        w = scale * 12 / 4096;
        h = scale / 256;
        setUVWH(&font_quad, u, v, 23, 31);
        setXYWH(&font_quad, x - w, y - h, w * 2, h * 2);
        if ((unsigned short)(ch - 1) < 4) {
            r = font_quad.r0;
            g = font_quad.g0;
            b = font_quad.b0;
            shade_effect_primitive(&font_quad, ch - 1, 128);
            GsSortPoly(&font_quad, ot, ot_limit);
            setRGB0(&font_quad, r, g, b);
        }
        GsSortPoly(&font_quad, ot, ot_limit);
    }
}

static void draw_rotated_palette_glyph(x, y, ch, scale, phase, ot)
short x, y, ch, scale;
int phase;
GsOT *ot;
{
    if ((unsigned short)(ch - '0') < 50) {
        short col, row;
        int angle, dx, dy, u, v;
        if (ch < ':') ch += 50;
        ch -= ':';
        col = ch % 10;
        row = ch / 10;
        u = col * 24;
        v = row * 32 + 64;
        angle = -phase / 360 + 512;
        dx = scale * ((rsin(angle) * 5) << 2) / 16777216;
        dy = scale * ((rcos(angle) * 5) << 2) / 16777216;
        setUVWH(&font_quad, u, v, 23, 31);
        setXY4(&font_quad, x - dx, y - dy, x + dy, y - dx,
               x - dy, y + dx, x + dx, y + dy);
        if ((unsigned short)(ch - 1) < 4) {
            unsigned char r = font_quad.r0, g = font_quad.g0, b = font_quad.b0;
            shade_effect_primitive(&font_quad, ch - 1, 128);
            GsSortPoly(&font_quad, ot, ot_limit);
            setRGB0(&font_quad, r, g, b);
        }
        GsSortPoly(&font_quad, ot, ot_limit);
    }
}

static void draw_scaled_palette_glyph_at_ot_first(int x_arg, int y_arg, int ch_arg, int scale_arg,
                                                  GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    short col, row;
    int u, v, w, h;
    unsigned char r, g, b;
    if ((unsigned short)(ch - '0') < 49) {
        if (ch < ':') ch += 50;
        ch -= ':';
        col = ch % 10;
        row = ch / 10;
        u = col * 24;
        v = row * 32 + 64;
        w = scale * 12 / 4096;
        h = scale / 256;
        setUVWH(&font_quad, u, v, 23, 31);
        setXYWH(&font_quad, x - w, y - h, w * 2, h * 2);
        if ((unsigned short)(ch - 1) < 4) {
            r = font_quad.r0;
            g = font_quad.g0;
            b = font_quad.b0;
            shade_effect_primitive(&font_quad, ch - 1, 128);
            GsSortPoly(&font_quad, ot, ot_first);
            setRGB0(&font_quad, r, g, b);
        }
        GsSortPoly(&font_quad, ot, ot_first);
    }
}

void draw_upper_hud_label(int x_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    set_effect_color(&font_shade_sprite, color);
    while (*text) {
        draw_small_font_character(x, -198, *text, ot);
        text++;
        x += 13;
    }
}

void draw_lower_hud_label(int x_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    set_effect_color(&font_shade_sprite, color);
    while (*text) {
        draw_small_font_character(x, -178, *text, ot);
        text++;
        x += 13;
    }
}


void draw_large_hud_text(int x_arg, int y_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short color = color_arg;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_setup_font_character(x, y, *text, ot);
        text++;
        x += 26;
    }
}

void draw_small_palette_text(int x_arg, int y_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short color = color_arg;
    while (*text) {
        if (*text != ' ') draw_centered_small_font_character(x, y, *text, ot, color);
        text++;
        x += 13;
    }
}

void draw_scaled_palette_text(int x_arg, int y_arg, char *text, int scale_arg, int unused,
                              GsOT *ot, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short color = color_arg;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_scaled_palette_glyph(x, y, *text, scale, ot);
        x += (scale * 26) / 4096;
        text++;
    }
}

/* Keep fractional character spacing until each glyph is positioned. */
void draw_scaled_palette_text_precise(short x, short y, unsigned char *text, short scale, int unused, GsOT *ot, short color)
{
    int origin = x;
    int pos;
    int i = 0;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    if (*text) {
        pos = origin;
        do {
            int step = scale * 26;
            draw_scaled_palette_glyph(pos + i * step / 4096, y, *text, scale, ot);
            text++;
            i++;
        } while (*text);
    }
}

void draw_shaded_scaled_palette_text(int x_arg, int y_arg, char *text, int scale_arg,
                                     int intensity_arg, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short intensity = intensity_arg;
    short color = color_arg;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, intensity);
    shade_effect_primitive(&font_quad, color, intensity);
    while (*text) {
        draw_scaled_palette_glyph(x, y, *text, scale, ot);
        x += (scale * 26) / 4096;
        text++;
    }
}

void draw_scaled_rgb_text(int x_arg, int y_arg, unsigned char *text, int scale_arg, int r_arg,
                          int g_arg, int b_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    unsigned short r = r_arg;
    unsigned short g = g_arg;
    unsigned short b = b_arg;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    setup_font_char_sprite.r = r;
    setup_font_char_sprite.g = g;
    setup_font_char_sprite.b = b;
    setRGB0(&font_quad, r, g, b);
    while (*text) {
        draw_scaled_palette_glyph(x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

void draw_rotated_text(x, y, text, scale, phase, r, g, b, ot)
short x, y, scale;
unsigned char *text;
int phase;
unsigned short r, g, b;
GsOT *ot;
{
    int angle, dx, dy;
    int i = 0;
    angle = phase / 360 + 512;
    dx = scale * ((rsin(angle) * 5) << 2) / 16777216;
    dy = scale * ((rcos(angle) * 5) << 2) / 16777216;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    setup_font_char_sprite.r = r;
    setup_font_char_sprite.g = g;
    setup_font_char_sprite.b = b;
    setRGB0(&font_quad, r, g, b);
    while (*text) {
        draw_rotated_palette_glyph(x + i * (dy + dx), y - i * (dy - dx), *text, scale, phase, ot);
        text++;
        i++;
    }
}

/* Scaled string using the older glyph renderer. */

void draw_scaled_palette_text_at_ot_first(short x, short y, unsigned char *text, short scale,
                   int unused, GsOT *ot, short color)
{
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_scaled_palette_glyph_at_ot_first(x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

void draw_pulsing_split_font_glyph(int x, int y, int scale, GsOT *ot, int color, int phase)
{
    int u = 0, v = 64;
    int half_width = scale * 12 / 4096;
    x -= half_width;
    y -= 16;
    shade_effect_primitive(&font_quad, color, rsin((phase % 128) * 32) / 64 + 191);
    setUVWH(&font_quad, u, v, 11, 31);
    setXYWH(&font_quad, x - 6, y, 15, 32);
    GsSortPoly(&font_quad, ot, ot_limit);
    setUVWH(&font_quad, u + 12, v, 11, 31);
    setXYWH(&font_quad, x + half_width * 2 - 9, y, 15, 32);
    GsSortPoly(&font_quad, ot, ot_limit);
}

int count_hud_digits_up_to_six(int value)
{
    if (value > 99999) return 6;
    if (value >= 10000) return 5;
    if (value >= 1000) return 4;
    if (value >= 100) return 3;
    if (value >= 10) return 2;
    return 1;
}
