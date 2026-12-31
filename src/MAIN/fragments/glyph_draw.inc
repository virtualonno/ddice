/* Shared menu lettering and the 24 x 32 font atlas. */
#include "dd/state.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/cd.h"
#include "dd/hud.h"
#include <libetc.h>
#include "dd/controls.h"
#include "dd/font.h"

POLY_FT4 achievement_panel;
POLY_FT4 display_border;
int display_achievements[15] = { 0 };


/* Draw double-size lettering with 52-pixel spacing. The basic font uses one outline slot per character, including spaces. */
void draw_double_size_outline_text(x, y, text, ot)
int x;
short y;
const char *text;
GsOT *ot;
{
#if DD_HAS_ACCENTED_FONT
    draw_scaled_text((short)x, y, text, 8192, 0, ot, 5);
#else
    int pos = x;
    int i = 0;
    while (*text) {
        setup_font_outline_quad(pos, y, *text, i);
        pos += 52;
        text++;
        i++;
    }
    text -= i;
    i = 0;
    while (*text) {
        if (*text != ' ') GsSortPoly(&font_outline_quads[i], ot, ot_limit);
        text++;
        i++;
    }
#endif
}

/* Prepare one double-size outline quad from the 24 by 32 font atlas without submitting it. */
void setup_font_outline_quad(short x, short y, short ch, int slot)
{
    short col, row;
    if ((unsigned short)(ch - '0') < 50) {
        if (ch < ':') ch += 50;
        ch -= ':';
        col = ch % 10;
        row = ch / 10;
        setXYWH(&font_outline_quads[slot], x, y, 48, 64);
        setUVWH(&font_outline_quads[slot], col * 24, row * 32 + 64, 23, 31);
    }
}

/* Draw a color-indexed string at normal intensity, truncating the scaled advance after each character. */
void draw_scaled_text(int x_arg, int y_arg, const char *text, int scale_arg, int unused, GsOT *ot, int color_arg)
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
        draw_scaled_palette_font_glyph(x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

/* A mark is itself a glyph; the conditional expression preserves the recursive
 * call outside the basic font's outgoing argument area. */
static inline void draw_accent(short x, short y, short tile, short scale, GsOT *ot)
{
    EXTENDED_GLYPHS ? draw_scaled_palette_font_glyph(x, y - (short)(scale / 500), tile, scale, ot) : (void)0;
}

int draw_scaled_palette_font_glyph(int x_arg, int y_arg, int ch_arg, int scale_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    short col, row;
    int u, v, w, h;
    unsigned char r, g, b;
#define DRAW_MARK(tile) draw_accent(x, y, tile, scale, ot)
    if (EXTENDED_GLYPHS) {
        COMPOSE_LATIN_GLYPH(DRAW_MARK);
    } else if ((unsigned short)(ch - '0') >= 50) return;
#undef DRAW_MARK
    if (ch < ':') ch += 50;
    ch -= ':';
    col = ch % 10;
    row = ch / 10;
    u = col * 24;
    v = row * 32 + 64;
    w = scale * 12 / 4096;
    h = scale * 16 / 4096;
    setUVWH(&font_quad, u, v, 23, 31);
    setXYWH(&font_quad, x - w, y - h, w * 2, h * 2);
    if ((unsigned short)(ch - 1) < 4) {
        DD_FACE_GLYPH_COLOR_TYPE color;
        r = font_quad.r0;
        g = font_quad.g0;
        b = font_quad.b0;
        color = DD_FACE_GLYPH_COLOR(ch);
        shade_effect_primitive(&font_quad, color, 128);
        GsSortPoly(&font_quad, ot, ot_limit);
        setRGB0(&font_quad, r, g, b);
    }
    GsSortPoly(&font_quad, ot, ot_limit);
}

void draw_scaled_text_from_origin(x, y, text, scale, unused, ot, color)
short x, y;
const char *text;
short scale;
int unused;
GsOT *ot;
short color;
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
            draw_scaled_palette_font_glyph(pos + i * step / 4096, y, *text, scale, ot);
            text++;
            i++;
        } while (*text);
    }
}

void draw_scaled_text_with_intensity(int x_arg, int y_arg, const char *text, int scale_arg, int intensity_arg, GsOT *ot, int color_arg)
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
        draw_scaled_palette_font_glyph(x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

void draw_scaled_text_rgb(int x_arg, int y_arg, const char *text, int scale_arg,
                   int r_arg, int g_arg, int b_arg, GsOT *ot)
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
        draw_scaled_palette_font_glyph(x, y, *text, scale, ot);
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
        draw_rotated_palette_font_glyph(x + i * (dy + dx), y - i * (dy - dx), *text, scale, phase, ot);
        text++;
        i++;
    }
}

static inline void rotate_accent(short x, short y, short tile, short scale, int phase, GsOT *ot)
{
    (EXTENDED_GLYPHS && !DD_PAL_ATTRACT) ? draw_rotated_palette_font_glyph(x, y - (short)(scale / 500), tile, scale, phase, ot) : (void)0;
}

int draw_rotated_palette_font_glyph(x, y, ch, scale, phase, ot)
short x, y, ch, scale;
int phase;
GsOT *ot;
{
    short col, row;
    int angle, dx, dy, u, v;
#define ROTATE_MARK(tile) rotate_accent(x, y, tile, scale, phase, ot)
    if (EXTENDED_GLYPHS && !DD_PAL_ATTRACT) {
        COMPOSE_LATIN_GLYPH(ROTATE_MARK);
    } else if ((unsigned short)(ch - '0') >= 50) return;
#undef ROTATE_MARK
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
        shade_effect_primitive(&font_quad, DD_FACE_GLYPH_COLOR(ch), 128);
        GsSortPoly(&font_quad, ot, ot_limit);
        setRGB0(&font_quad, r, g, b);
    }
    GsSortPoly(&font_quad, ot, ot_limit);
}

void draw_front_text(short x, short y, unsigned char *text, short scale, int unused, GsOT *ot, short color)
{
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_front_glyph(x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

static inline void draw_front_accent(short x, short y, short tile, short scale, GsOT *ot)
{
    EXTENDED_GLYPHS ? draw_front_glyph(x, y - (short)(scale / 500), tile, scale, ot) : (void)0;
}

int draw_front_glyph(int x_arg, int y_arg, int ch_arg, int scale_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    short col, row;
    int u, v, w, h;
    unsigned char r, g, b;
#define DRAW_FRONT_MARK(tile) draw_front_accent(x, y, tile, scale, ot)
    if (EXTENDED_GLYPHS) {
        COMPOSE_LATIN_GLYPH(DRAW_FRONT_MARK);
    } else if ((unsigned short)(ch - '0') >= 49) return;
#undef DRAW_FRONT_MARK
    if (ch < ':') ch += 50;
    ch -= ':';
    col = ch % 10;
    row = ch / 10;
    u = col * 24;
    v = row * 32 + 64;
    w = scale * 12 / 4096;
    h = scale * 16 / 4096;
    setUVWH(&font_quad, u, v, 23, 31);
    setXYWH(&font_quad, x - w, y - h, w * 2, h * 2);
    if ((unsigned short)(ch - 1) < 4) {
        DD_FACE_GLYPH_COLOR_TYPE color;
        r = font_quad.r0;
        g = font_quad.g0;
        b = font_quad.b0;
        color = DD_FACE_GLYPH_COLOR(ch);
        shade_effect_primitive(&font_quad, color, 128);
        GsSortPoly(&font_quad, ot, ot_first);
        setRGB0(&font_quad, r, g, b);
    }
    GsSortPoly(&font_quad, ot, ot_first);
}

void draw_pulsing_selection_brackets(int x, int y, int scale, GsOT *ot, int color, int phase)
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

int count_decimal_digits_capped_at_six(int value)
{
    if (value > 99999) return 6;
    if (value >= 10000) return 5;
    if (value >= 1000) return 4;
    if (value >= 100) return 3;
    if (value >= 10) return 2;
    return 1;
}
