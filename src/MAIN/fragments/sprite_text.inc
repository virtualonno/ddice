/* Character atlases and text drawing at the end of the allocated range. */
#include "dd/state.h"
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/main_config.h"
#include "dd/font.h"
int draw_scaled_font_glyph(int, int, int, int, GsOT *);
int draw_small_font_glyph(int, int, int, GsOT *);
int draw_player_label_glyph(int, int, int, GsOT *);
int draw_centered_small_font_glyph(int, int, int, GsOT *, int);

void draw_scaled_font_text(int x_arg, int y_arg, char *text, int scale_arg, GsOT *ot,
                           int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short color = color_arg;
    SetSemiTrans(&font_quad, 0);
    shade_effect_primitive(&font_quad, color, 128);
    while (*text) {
        draw_scaled_font_glyph(x, y, *text, scale, ot);
        x += (scale * 26) / 4096;
        text++;
    }
}

int draw_scaled_font_glyph(int x_arg, int y_arg, int ch_arg, int scale_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short ch = ch_arg;
    short scale = scale_arg;
    int u, v;
    int half_width, half_height;
    short left, top;
#if DD_HAS_ACCENTED_FONT
#define DRAW_MARK(tile) draw_scaled_font_glyph(x, y - (short)(scale / 500), tile, scale, ot)
    COMPOSE_LATIN_GLYPH(DRAW_MARK);
#undef DRAW_MARK
#else
    if (ch < 48 || ch > 96) return;
#endif
    if (ch < 58) ch += 50;
    ch -= 58;
    u = (short)(ch % 10) * 24;
    v = (short)(ch / 10) * 32 + 64;
    half_width = scale * 12 / 4096;
    half_height = scale / 256;
    setUV4(&font_quad, u, v, u + FONT_UV_WIDTH, v, u, v + FONT_UV_HEIGHT, u + FONT_UV_WIDTH, v + FONT_UV_HEIGHT);
    left = x - half_width;
    top = y - half_height;
    setXY4(&font_quad, left, top, left + half_width * 2 - 1, top,
        left, top + half_height * 2 - 1, left + half_width * 2 - 1, top + half_height * 2 - 1);
    GsSortPoly(&font_quad, ot, ot_limit);
}

void draw_upper_hud_label(int x_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    set_effect_color(&font_shade_sprite, color);
    while (*text) {
        draw_small_font_glyph(x, -198, *text, ot);
        text++;
        x += 13;
    }
}

int draw_small_font_glyph(int x, int y, int ch, GsOT *ot)
{
#if DD_HAS_MIDPOINT_TEXT
#define DRAW_MARK(tile) draw_small_font_glyph(x, y - 4, tile, ot)
    COMPOSE_LATIN_GLYPH(DRAW_MARK);
#undef DRAW_MARK
#elif DD_HAS_ACCENTED_FONT
#define DRAW_MARK(tile) draw_small_font_glyph(x, y - 4, tile, ot)
    COMPOSE_LATIN_MARK(DRAW_MARK);
#undef DRAW_MARK
#endif
    if (ch < 65) ch += 43;
    ch -= 65;
    font_shade_sprite.x = x;
    font_shade_sprite.y = y;
    font_shade_sprite.u = (ch % 9) * 12 + 128;
    font_shade_sprite.v = (ch / 9) * 16;
    if (DD_HAS_ACCENTED_FONT && ch >= 43) {
        font_shade_sprite.u = 240;
        font_shade_sprite.v = (ch - MARK_ROW_BASE) * 16;
    }
    GsSortFastSprite(&font_shade_sprite, ot, ot_limit);
}

void draw_lower_hud_text_label(int x_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short color = color_arg;
    set_effect_color(&font_shade_sprite, color);
    while (*text) {
        draw_small_font_glyph(x, -178, *text, ot);
        text++;
        x += 13;
    }
}

void draw_large_hud_text(int x_arg, int y_arg, char *text, GsOT *ot, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short color = color_arg;
    setup_font_char_sprite.attribute = 0x10000000;
    shade_effect_sprite(&setup_font_char_sprite, color, 128);
    while (*text) {
        draw_player_label_glyph(x, y, *text, ot);
        text++;
        x += 26;
    }
}

int draw_player_label_glyph(x, y, ch, ot)
short x, y, ch;
GsOT *ot;
{
#if DD_HAS_ACCENTED_FONT
#define DRAW_MARK(tile) draw_player_label_glyph(x, y - 8, tile, ot)
    COMPOSE_LATIN_GLYPH(DRAW_MARK);
#undef DRAW_MARK
#else
    if (ch < 48 || ch > 96) return;
#endif
    if (ch < 58) ch += 50;
    ch -= 58;
    setup_font_char_sprite.x = x;
    setup_font_char_sprite.y = y;
    setup_font_char_sprite.u = (short)(ch % 10) * 24;
    setup_font_char_sprite.v = (short)(ch / 10) * 32 + 64;
    GsSortFastSprite(&setup_font_char_sprite, ot, ot_limit);
}

void draw_centered_small_text(int x_arg, short y, const char *text, GsOT *ot, short color)
{
    short x = x_arg;
    while (*text) {
        if (*text != ' ') draw_centered_small_font_glyph(x, y, *text, ot, color);
        text++;
        x += 13;
    }
}

int draw_centered_small_font_glyph(x, y, ch, ot, color)
short x, y, ch, color;
GsOT *ot;
{
#if DD_HAS_ACCENTED_FONT
#define DRAW_MARK(tile) draw_centered_small_font_glyph(x, y - 4, tile, ot, color)
    COMPOSE_LATIN_MARK(DRAW_MARK);
#undef DRAW_MARK
#endif
    if (ch < 65) ch += 43;
    ch -= 65;
    font_shade_sprite.x = x - 6;
    font_shade_sprite.y = y - 8;
    font_shade_sprite.u = (short)(ch % 9) * 12 + 128;
    font_shade_sprite.v = (short)(ch / 9) * 16;
    if (DD_HAS_ACCENTED_FONT && ch >= 43) {
        font_shade_sprite.u = 240;
        font_shade_sprite.v = (ch - MARK_ROW_BASE) * 16;
    }
    shade_effect_sprite(&font_shade_sprite, color, 128);
    GsSortFastSprite(&font_shade_sprite, ot, ot_limit);
}
