/* Consecutive font color and digit drawing helpers. */
#include "dd/main_config.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/hud.h"
#include "dd/font.h"

GsSPRITE setup_clock_sprites[4], hud_font_sprites[2];
GsSPRITE font_shade_sprite, setup_font_char_sprite;
POLY_FT4 screen_score_quads[12], font_outline_quads[15], font_quad;

void init_hud_digit_and_clock_sprites(u_short tpage, int abr)
{
    int i, mode;
    int y;
    for (i = 0; i < 2; i++) {
        hud_font_sprites[i].attribute = 0x10000000 | (abr << 24);
        hud_font_sprites[i].w = 16;
        hud_font_sprites[i].h = 21;
        hud_font_sprites[i].tpage = tpage;
        hud_font_sprites[i].cx = FONT_CLUT_X;
        hud_font_sprites[i].cy = FONT_CLUT_Y;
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
        setup_clock_sprites[i].cx = FONT_CLUT_X;
        setup_clock_sprites[i].cy = FONT_CLUT_Y;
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
    for (i = 0; i < 12; i++) {
        SetPolyFT4(&screen_score_quads[i]);
        SetShadeTex(&screen_score_quads[i], 0);
        SetSemiTrans(&screen_score_quads[i], 1);
        setRGB0(&screen_score_quads[i], 128, 128, 128);
        screen_score_quads[i].tpage = tpage;
        screen_score_quads[i].clut = GetClut(FONT_CLUT_X, FONT_CLUT_Y);
    }
}

void init_hud_font_sprites_and_quad(u_short tpage, int abr)
{
    int i;
    setup_font_char_sprite.w = 24;
    setup_font_char_sprite.h = 32;
    setup_font_char_sprite.tpage = tpage;
    setup_font_char_sprite.cx = FONT_CLUT_X;
    setup_font_char_sprite.cy = FONT_CLUT_Y;
    setup_font_char_sprite.mx = 12;
    setup_font_char_sprite.my = 16;
    setup_font_char_sprite.scalex = 4096;
    setup_font_char_sprite.scaley = 4096;
    setup_font_char_sprite.rotate = 0;
    font_shade_sprite.attribute = 0x10000000;
    font_shade_sprite.w = 12;
    font_shade_sprite.h = 16;
    font_shade_sprite.tpage = tpage;
    font_shade_sprite.cx = FONT_CLUT_X;
    font_shade_sprite.cy = FONT_CLUT_Y;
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
    font_quad.clut = GetClut(FONT_CLUT_X, FONT_CLUT_Y);
    for (i = 0; i < 15; i++) {
        SetPolyFT4(&font_outline_quads[i]);
        SetShadeTex(&font_outline_quads[i], 0);
        SetSemiTrans(&font_outline_quads[i], 0);
        setRGB0(&font_outline_quads[i], 128, 128, 128);
        font_outline_quads[i].tpage = tpage;
        font_outline_quads[i].clut = GetClut(FONT_CLUT_X, FONT_CLUT_Y);
    }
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

void set_font_character_rgb(int red, int green, int blue, short semi)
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

void set_font_shade_sprite_color(short color, short intensity)
{
    shade_effect_sprite(&font_shade_sprite, color, intensity);
}

void draw_colored_alternate_hud_digit(short x, short y, short digit, short color)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16 + 64;
    hud_font_sprites[0].v = (digit / 4) * 21;
    set_effect_color(&hud_font_sprites[0], color);
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, ot_limit);
}

void draw_hud_digit_to_ot(short x, short y, short digit, GsOT *ot)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (short)(digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
}

void draw_colored_hud_digit_pair_to_ot(int x, int y, int value, GsOT *ot, int player)
{
    short number = value, color = player;
    int digit;
    set_hud_digit_pair_color(color);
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

void draw_hud_digit_pair_to_ot(short x, short y, short number, GsOT *ot)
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

void draw_colored_hud_digit_pair(int x_arg, int y_arg, int number_arg, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short number = number_arg;
    short color = color_arg;
    int i, digit;
    for (i = 0; i < 2; i++) set_effect_color(&hud_font_sprites[i], color);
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
    for (i = 0; i < 2; i++)
        GsSortFastSprite(&hud_font_sprites[i], effect_order_table, ot_limit);
}

void draw_hud_digit_at_depth(int x, int y, int number, int z);

void draw_two_digits(int x_arg, int y_arg, int number_arg, int depth_arg, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short number = number_arg;
    u_short depth = depth_arg;
    short color = color_arg;
    shade_effect_sprite(&hud_font_sprites[0], color, 144);
    draw_hud_digit_at_depth(x, y, (number % 100) / 10, depth);
    draw_hud_digit_at_depth(x + 18, y, number % 10, depth);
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

void draw_numeric_puzzle_stage(x, y, number, ot, color)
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

static void draw_hud_digit_on_effect_table(int x, int y, int digit);

void draw_hud_score_digits(int x, int y, int number, int color_arg)
{
    short color = color_arg;
    set_hud_digit_color(color);
    draw_hud_digit_on_effect_table(x, y, (number % 1000000) / 100000);
    draw_hud_digit_on_effect_table(x + 18, y, (number % 100000) / 10000);
    draw_hud_digit_on_effect_table(x + 36, y, (number % 10000) / 1000);
    draw_hud_digit_on_effect_table(x + 54, y, (number % 1000) / 100);
    draw_hud_digit_on_effect_table(x + 72, y, (number % 100) / 10);
    draw_hud_digit_on_effect_table(x + 90, y, number % 10);
}

static void draw_hud_digit_on_effect_table(int x, int y, int digit)
{
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = (digit % 4) * 16;
    hud_font_sprites[0].v = (digit / 4) * 21;
    GsSortFastSprite(&hud_font_sprites[0], effect_order_table, ot_limit);
}

static void set_scaled_score_digit_quad(int, int, int, int);

void draw_pending_hud_score(int x_arg, int number, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    int divisor = 1000000;
    int pulse = score_pending[0];
    int scale, y_scale, intensity, i, digit;
    int depth = ot_limit;
    POLY_FT4 *p;
    if (pulse >= 5) {
        scale = 6144;
        intensity = 64;
    } else {
        scale = 4096 + pulse * 512;
        intensity = pulse * 16;
    }
    y_scale = scale * 7 / 5;
    for (i = 0; i < 6; i++) {
        shade_effect_primitive(&screen_score_quads[i], color, intensity);
        shade_effect_primitive(&screen_score_quads[i + 6], color, intensity + 64);
        digit = (number % divisor) / (divisor / 10);
        divisor /= 10;
        set_scaled_score_digit_quad(x + i * 18, digit, y_scale, i);
        set_scaled_score_digit_quad(x + i * 18, digit, scale, i + 6);
    }
    for (i = 0, p = screen_score_quads; i < 12; i++, p++)
        GsSortPoly(p, effect_order_table, depth);
}

static void set_scaled_score_digit_quad(int x, int digit_arg, int scale_arg, int index_arg)
{
    short digit = digit_arg;
    short scale = scale_arg;
    short index = index_arg;
    int cx = x + 8;
    int u = (short)(digit % 4) * 16 + 64;
    int v = (digit / 4) * 21;
    int half_width = scale / 512;
    int half_height = scale * 21 / 8192;
    setUV4(&screen_score_quads[index], u, v, u + 16, v, u, v + 20, u + 16, v + 20);
    setXY4(&screen_score_quads[index], cx - half_width, -170 - half_height,
        cx + half_width - 1, -170 - half_height,
        cx - half_width, -170 + half_height - 1,
        cx + half_width - 1, -170 + half_height - 1);
}
