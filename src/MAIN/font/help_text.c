/* Localized captions use the extended font atlas and independent X/Y scales. */
#include "dd/effects.h"
#include "dd/hud.h"
#include <string.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/menus.h"
#include "dd/sound.h"
#define EXTENDED_GLYPHS 1
#include "../fragments/glyph_draw.inc"

/* Put the middle character at x, rounding down to a whole glyph. */
void draw_label_centered(x, y, text, scale, unused, ot, color)
int x;
short y;
const char *text;
short scale;
int unused;
GsOT *ot;
short color;
{
    int half = (unsigned)(strlen(text) - 1) / 2;
    int step = scale * 26;
    int pos = x - half * step / 4096;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_scaled_palette_font_glyph((short)pos, y, *text, scale, ot);
        pos += scale * 26 / 4096;
        text++;
    }
}

int draw_stretched_text(x, y, text, scale, height, unused, ot, color)
short x, y;
const char *text;
short scale, height;
int unused;
GsOT *ot;
short color;
{
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_stretched_glyph(x, y, *text, scale, height, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

int draw_stretched_glyph(int x_arg, int y_arg, int ch_arg, int scale_arg, int height_arg,
                         GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    short height = height_arg;
    short col, row;
    int u, v, w, h;
    unsigned char r, g, b;
#define STRETCH_MARK(tile) draw_stretched_glyph(x, y - (short)(height / 500), tile, scale, height, ot)
    COMPOSE_LATIN_GLYPH(STRETCH_MARK);
#undef STRETCH_MARK
    if (ch < ':') ch += 50;
    ch -= ':';
    col = ch % 10;
    row = ch / 10;
    u = col * 24;
    v = row * 32 + 64;
    w = scale * 12 / 4096;
    h = height * 16 / 4096;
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

#if DD_HAS_MIDPOINT_TEXT
/* Unlike draw_label_centered, subtract half the scaled pixel width. */
void draw_text_midpoint(int x, int y_arg, const char *text, int scale_arg, int unused, GsOT *ot, int color_arg)
{
    short y = y_arg;
    short scale = scale_arg;
    short color = color_arg;
    x -= (unsigned)strlen(text) * scale * 26 / 8192;
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_scaled_palette_font_glyph((short)x, y, *text, scale, ot);
        x += scale * 26 / 4096;
        text++;
    }
}

int draw_shaded_stretched_text(x, y, text, scale, height, intensity, ot, color)
short x, y;
unsigned char *text;
short scale, height, intensity;
GsOT *ot;
short color;
{
    SetSemiTrans(&font_quad, 0);
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, intensity);
    shade_effect_primitive(&font_quad, color, intensity);
    while (*text) {
        draw_stretched_glyph(x, y, *text, scale, height, ot);
        x += scale * 26 / 4096;
        text++;
    }
}
#endif

#include "../fragments/gallery_unlock.inc"
