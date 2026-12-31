/* Bitmap fonts, localized captions, Latin diacritic composition, and text/digit rendering. */
#ifndef DD_FONT_H
#define DD_FONT_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/locale.h"

/* Generated 14-row bitmap font and localized help message table. */
extern unsigned short bitmap_font_tall[][14];
extern char *display_messages[131];
extern POLY_FT4 font_outline_quads[15];
extern GsSPRITE font_shade_sprite, setup_font_char_sprite;
extern POLY_FT4 font_quad;

/* Extra tiles in the Latin font: punctuation and the six combining marks.
 * Draw a mark with the same transform as its base. The atlas places the
 * mark 1/500 of the vertical scale above the base's drawing position. */
enum {
    INVERTED_QUESTION = 108,
    ORDINAL_O,
    INVERTED_EXCLAMATION,
    DEGREE,
    CIRCUMFLEX = 113,
    ACUTE,
    GRAVE,
    DIAERESIS,
    TILDE
};

#define COMPOSE_LATIN_MARK(draw_mark) \
    if (ch >= 118) { \
        switch (ch) { \
        case 0xa1: ch = INVERTED_EXCLAMATION; break; \
        case 0xb0: ch = DEGREE; break; \
        case 0xba: ch = ORDINAL_O; break; \
        case 0xbf: ch = INVERTED_QUESTION; break; \
        case 0xc0: draw_mark(GRAVE); ch = 'A'; break; \
        case 0xc1: draw_mark(ACUTE); ch = 'A'; break; \
        case 0xc4: draw_mark(DIAERESIS); ch = 'A'; break; \
        case 0xc8: draw_mark(GRAVE); ch = 'E'; break; \
        case 0xc9: draw_mark(ACUTE); ch = 'E'; break; \
        case 0xcc: draw_mark(GRAVE); ch = 'I'; break; \
        case 0xcd: draw_mark(ACUTE); ch = 'I'; break; \
        case 0xce: draw_mark(CIRCUMFLEX); ch = 'I'; break; \
        case 0xd1: draw_mark(TILDE); ch = 'N'; break; \
        case 0xd3: draw_mark(ACUTE); ch = 'O'; break; \
        case 0xda: draw_mark(ACUTE); ch = 'U'; break; \
        case 0xdc: draw_mark(DIAERESIS); ch = 'U'; break; \
        default: return; \
        } \
    }

#define COMPOSE_LATIN_GLYPH(draw_mark) \
    if (ch < '0') return; \
    COMPOSE_LATIN_MARK(draw_mark)

int draw_stretched_text(int x, int y, const char *text, int sx, int sy, int space, GsOT *ot, int color);
void draw_scaled_text(int x, int y, const char *text, int scale, int space, GsOT *ot, int color);
void draw_scaled_text_rgb(int x, int y, const char *text, int scale, int r, int g, int b, GsOT *ot);
void draw_scaled_rgb_text(int x, int y, unsigned char *text, int scale, int r, int g, int b, GsOT *ot);
void draw_scaled_text_from_origin(int x, int y, const char *text, int scale, int space, GsOT *ot, int color);
void draw_rotated_text(int x, int y, unsigned char *text, int scale, int angle, int r, int g, int b, GsOT *ot);
void draw_double_size_outline_text(int x, int y, const char *text, GsOT *ot);

#if DD_HAS_MULTI_LANGUAGE
extern char menu_text[][DD_MENU_TEXT_STRIDE];
extern char manual_gallery_text[11][25];
extern void draw_label_centered(int, int, const char *, int, int, GsOT *, int);
#if DD_HAS_MIDPOINT_TEXT
extern void draw_text_midpoint(int, int, const char *, int, int, GsOT *, int);
#define DRAW_RESULT_LABEL draw_text_midpoint
#define MENU_CAPTION_EXT(index, original) menu_text[index]
#else
#define DRAW_RESULT_LABEL draw_scaled_text
#define MENU_CAPTION_EXT(index, original) original
#endif
#define MENU_CAPTION(index, original) menu_text[index]
#define GALLERY_CAPTION(index, original) manual_gallery_text[index]
#else
#define DRAW_RESULT_LABEL draw_scaled_text
#define MENU_CAPTION(index, original) original
#define MENU_CAPTION_EXT(index, original) original
#define GALLERY_CAPTION(index, original) original
#endif

/* Glyph, text, and HUD digit helpers. */
void set_font_color_and_transparency(int color, int semi, int mode);
void setup_font_outline_quad(short x, short y, short scale, int color);
int draw_scaled_font_glyph(int x, int y, int ch, int scale, GsOT *ot);
int draw_small_font_glyph(int x, int y, int ch, GsOT *ot);
int draw_player_label_glyph(int x, int y, int ch, GsOT *ot);
int draw_centered_small_font_glyph(int x, int y, int ch, GsOT *ot, int color);
int draw_scaled_palette_font_glyph(int x, int y, int ch, int scale, GsOT *ot);
int draw_rotated_palette_font_glyph(int x, int y, int ch, int scale, int angle, GsOT *ot);
int draw_front_glyph(int x, int y, int ch, int scale, GsOT *ot);
int draw_stretched_glyph(int x, int y, int ch, int sx, int sy, GsOT *ot);
void draw_setup_font_character(int x, int y, int ch, GsOT *ot);
void draw_centered_small_text(int x, short y, const char *text, GsOT *ot, short color);
void draw_large_hud_text(int x, int y, char *text, GsOT *ot, int color);
void draw_scaled_font_text(int x, int y, char *text, int scale, GsOT *ot, int color);
void draw_scaled_palette_text(int x, int y, char *text, int scale, int space, GsOT *ot, int color);
void draw_scaled_palette_text_at_ot_first(short x, short y, unsigned char *text, short scale, int unused, GsOT *ot, short color);
void draw_small_palette_text(int x, int y, char *text, GsOT *ot, int color);
int draw_shaded_stretched_text(int x, int y, unsigned char *text, int sx, int sy, int space, GsOT *ot, int color);
void set_hud_digit_color(int color);
void draw_hud_digit_at_depth(int x, int y, int digit, int depth);
void draw_hud_digit_to_ot(short x, short y, short digit, GsOT *ot);
void draw_two_digits(int x, int y, int value, int depth, int color);
void draw_two_colored_hud_digits_to_ot(int x, int y, int value, GsOT *ot, int color);
void draw_colored_hud_digit_pair(int x, int y, int value, int color);
void draw_colored_hud_digit_pair_to_ot(int x, int y, int value, GsOT *ot, int color);
void draw_three_hud_digits_to_ot(int x, int y, int value, GsOT *ot, int color);
void draw_four_hud_digits_to_ot(int x, int y, int value, GsOT *ot, int color);
void draw_six_hud_digits_to_ot(short x, short y, int number, GsOT *ot, short color);
void draw_scaled_number(int x, int y, int value, int scale, GsOT *ot, int space, int color);
void draw_scaled_hud_digits_to_ot(int x, int y, int value, int scale, GsOT *ot, int space, int color);
void draw_hud_score_digits(int x, int y, int value, int color);
void draw_pending_hud_score(int x, int y, int player);
void draw_numeric_puzzle_stage(int x, int y, int stage, GsOT *ot, int color);
int count_decimal_digits_capped_at_six(int value);
void draw_records_time(short x, short y, GsOT *ot);
int help_glyph(unsigned char ch);
void upload_help_font(void);
void upload_help_palette(void);
int load_help_message(char *text, int index);
void draw_manual_message_panel(char *text, GsOT *ot, int corner);
int grade_result_metric(int metric, int value, int extra, int mode);
int demo_grade_result_metric(int metric, int value, int extra, int mode);

#endif /* DD_FONT_H */
