/* Default score records and tutorial message display. */
#include "dd/font.h"
#include "dd/hud.h"
#include "dd/cd.h"
#include <libetc.h>
#include <libsnd.h>
#include <string.h>
#include <libtap.h>
#include "dd/main_config.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/menus.h"
#include "dd/sound.h"
#if DD_HAS_KANJI_KROM
#include <malloc.h>
#include "dd/tim_slots.h"
#endif

#if DD_HAS_TUTORIAL_PANEL
#if !DD_HAS_KANJI_KROM
POLY_FT4 display_tiles[DD_HELP_TILE_COUNT];
#endif
POLY_FT4 tutorial_panel;

#endif

void init_default_score_records(void)
{
    char text[8][5] = {"SHIF", "TNOW", "MAKE", "THIS", "GAME", DD_SHORT_TITLE, "HAVE", "FUN "};
    int first[8] = {10000, 4210, 3156, 2525, 1988, 1111, 654, 428};
    int third[8] = {20, 10, 5, 250, 200, 100, 30, 0};
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            display_state.records[i][j].name[0] = text[j][0];
            display_state.records[i][j].name[1] = text[j][1];
            display_state.records[i][j].name[2] = text[j][2];
            display_state.records[i][j].name[3] = text[j][3];
            if (i == 1) {
                display_state.records[i][j].score = j ? 1000 - (j - 1) * 100 : 4210;
            } else if (i == 0) display_state.records[i][j].score = first[j];
            else display_state.records[i][j].score = third[j];
        }
    }
    for (i = 0; i < 8; i++)
        display_state.times[i] = ((int (*)(int, int))grade_result_metric)(METRIC_SCORE, display_state.records[0][i].score) * 100 + 44;
}

void shutdown_game_subsystems(void)
{
#if DD_EXIT_KEYS_OFF_VOICES
    restore_first_mime_model_vertices();
    VSync(0);
    stop_left_sound_voice();
    stop_right_sound_voice();
    stop_all_spu_voices();
#else
    ((void (*)(int, int))play_demo_sound_effect)(57, ginfo.sound_volume);
    VSync(0);
#endif
    SsInitHot();
    shutdown_sound_system();
    StopTAP();
    ResetGraph(3);
    cd_pause();
    StopCallback();
    VSync(3);
}

#if DD_HAS_TUTORIAL_PANEL
#if !DD_HAS_KANJI_KROM
void draw_fixed_width_text(int x, short y, unsigned char *text, GsOT *ot, short color)
{
    int pos = x;
    while (*text) {
        if (*text != ' ') draw_centered_small_font_glyph((short)pos, y, *text, ot, color);
        text++;
        pos += 11;
    }
}
#endif

void init_tutorial_panel(void)
{
#if DD_HAS_KANJI_KROM
    SetPolyFT4(&tutorial_panel);
    SetShadeTex(&tutorial_panel, 0);
    SetSemiTrans(&tutorial_panel, 0);
    tutorial_panel.tpage = GetTPage(0, 0, 640, 256);
    tutorial_panel.clut = GetClut(DD_HELP_CLUT_X, DD_HELP_CLUT_Y);
    setRGB0(&tutorial_panel, 128, 128, 128);
    setUV4(&tutorial_panel, 0, 0, 255, 0, 0, 31, 255, 31);
#else
    int i;
    unsigned short tpage;
    tpage = GetTPage(0, 0, 640, 256);
    SetPolyFT4(&tutorial_panel);
    SetShadeTex(&tutorial_panel, 0);
    SetSemiTrans(&tutorial_panel, 0);
    tutorial_panel.tpage = tpage;
    tutorial_panel.clut = GetClut(DD_HELP_CLUT_X, DD_HELP_CLUT_Y);
    setRGB0(&tutorial_panel, 128, 128, 128);
    setUV4(&tutorial_panel, 0, 0, 255, 0, 0, 31, 255, 31);
    for (i = 0; i < DD_HELP_TILE_COUNT; i++) {
        tpage = GetTPage(0, 0, 640, 256);
        SetPolyFT4(&display_tiles[i]);
        SetShadeTex(&display_tiles[i], 0);
        SetSemiTrans(&display_tiles[i], 0);
        display_tiles[i].tpage = tpage;
        display_tiles[i].clut = GetClut(DD_HELP_CLUT_X, DD_HELP_CLUT_Y);
        setRGB0(&display_tiles[i], 128, 128, 128);
        setUV4(&display_tiles[i], 0, 0, 16, 0, 0, 16, 16, 16);
    }
#endif
}

#if DD_HAS_KANJI_KROM
void draw_tutorial_message(x, y, ot)
short x;
int y;
GsOT *ot;
{
    setUV4(&tutorial_panel, 0, 0, 255, 0, 0, 31, 255, 31);
    setXYWH(&tutorial_panel, x, y, 256, 64);
    GsSortPoly(&tutorial_panel, ot, ot_limit);
}

/* The full-screen manual displays the same two rows side by side. */
void draw_manual_line(int x_arg, int y, int offset_arg, GsOT *ot)
{
    short x = x_arg;
    short offset = offset_arg;
    setUV4(&tutorial_panel, 0, offset, 255, offset,
           0, offset + 15, 255, offset + 15);
    setXYWH(&tutorial_panel, x, y, 256, 32);
    GsSortPoly(&tutorial_panel, ot, ot_limit);
    setUV4(&tutorial_panel, 0, offset + 16, 255, offset + 16,
           0, offset + 31, 255, offset + 31);
    setXYWH(&tutorial_panel, x + 256, y, 256, 32);
    GsSortPoly(&tutorial_panel, ot, ot_limit);
}

int load_krom_lines(u_char *first, u_char *second, short offset)
{
    u_long *tim;

    tim = malloc3(GetTimSize(first));
    if (!tim) return 0;
    Krom2Tim(first, tim, 640, 256 + offset, 0, 508, 0xffff, 0);
    load_tim(tim);
    free3(tim);

    tim = malloc3(GetTimSize(second));
    if (!tim) return 0;
    Krom2Tim(second, tim, 640, 272 + offset, 0, 508, 0xffff, 0);
    load_tim(tim);
    free3(tim);
    return 1;
}

/* Shift-JIS full-width space. Pad both rows to erase the previous page. */
#define KROM_SPACE "\x81\x40"
#define KROM_SPACE_16 "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"

int load_help_message(char *text, int offset_arg)
{
    short offset = offset_arg;
    char message[65], first[33], second[33];
    int i;

    if (strlen(text) > 64U) return 0;
    if (strlen(text) < 32U) {
        strncpy(first, text, 32);
        for (i = strlen(text); i < 32; i += 2)
            strcpy(first + i, KROM_SPACE);
        strcpy(second, KROM_SPACE_16);
        first[32] = 0;
    } else if (strlen(text) <= 64U) {
        strncpy(message, text, 32);
        message[32] = 0;
        strcpy(first, message);
        strcpy(message, text);
        strcpy(second, message + 32);
        for (i = strlen(second); i < 32; i += 2)
            strcpy(second + i, KROM_SPACE);
        second[32] = 0;
    }
    return load_krom_lines(first, second, offset);
}
#else
int help_message_index = 0;

#if DD_HAS_ACCENTED_FONT
/* Values above 1000 draw a second tile over the base letter. The
 * thousands digit selects the accent, except for the two special pairs
 * used by the cedilla and the ordinal indicator. */
#define DRAW_HELP_ACCENT(ch, x, xx, xx_expr, y_expr, ot) \
    if ((ch) > 1000) { \
        if ((ch) == 5000) { \
            (ch) = 4; \
            setUVWH(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, 12, 12); \
            (xx) = xx_expr; \
            setXYWH(display_tiles, (x) + (xx) + 4, y_expr + 1, 12, 24); \
            GsSortPoly(display_tiles, (ot), ot_limit); \
            (ch) = 168; \
        } else if ((ch) == 6000) { \
            (ch) = 11; \
            setUVWH(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, 12, 12); \
            (xx) = xx_expr; \
            setXYWH(display_tiles, (x) + (xx) + 5, y_expr + 2, 12, 24); \
            GsSortPoly(display_tiles, (ot), ot_limit); \
            (ch) = 60; \
        } else { \
            int letter = (ch); \
            (ch) = (ch) / 1000 + 11; \
            setUVWH(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, 12, 12); \
            (xx) = xx_expr; \
            setXYWH(display_tiles, (x) + (xx), y_expr + 2, 12, 24); \
            GsSortPoly(display_tiles, (ot), ot_limit); \
            (ch) = letter % 1000; \
        } \
    }
#define HELP_DECL_TUTORIAL_COORDS short xx
#define HELP_SET_TUTORIAL_TILE(ch, x, xx, i, yy, ot) \
    DRAW_HELP_ACCENT((ch), (x), (xx), ((i) % 30) * 10 - 18, (yy) + ((i) / 30) * 25, (ot)); \
    setUVWH(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, 12, 12); \
    (xx) = ((i) % 30) * 10 - 18; \
    setXYWH(display_tiles, (x) + (xx), (yy) + ((i) / 30) * 25, 12, 24)
#define HELP_SET_MANUAL_TILE(ch, x, xx, xx_expr, y_expr, ot) \
    DRAW_HELP_ACCENT((ch), (x), (xx), xx_expr, y_expr, (ot)); \
    setUVWH(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, 12, 12); \
    (xx) = xx_expr
#else
#define HELP_DECL_TUTORIAL_COORDS int xx, line
#define HELP_SET_TUTORIAL_TILE(ch, x, xx, i, yy, ot) \
    setUV4(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, \
           ((ch) % 16) * 16 + 12, ((ch) / 16) * 16, \
           ((ch) % 16) * 16, ((ch) / 16) * 16 + 12, \
           ((ch) % 16) * 16 + 12, ((ch) / 16) * 16 + 12); \
    (xx) = ((i) % 30) * 10 - 18; \
    line = ((i) / 30) * 25; \
    setXYWH(display_tiles, (x) + (xx), (yy) + line, 12, 24)
#define HELP_SET_MANUAL_TILE(ch, x, xx, xx_expr, y_expr, ot) \
    setUV4(display_tiles, ((ch) % 16) * 16, ((ch) / 16) * 16, \
           ((ch) % 16) * 16 + 12, ((ch) / 16) * 16, \
           ((ch) % 16) * 16, ((ch) / 16) * 16 + 12, \
           ((ch) % 16) * 16 + 12, ((ch) / 16) * 16 + 12); \
    (xx) = xx_expr
#endif

void draw_tutorial_message(x, y, ot)
short x;
int y;
GsOT *ot;
{
    char **message = &display_messages[help_message_index];
    char *text = *message;
    int yy = y - 6;
    int n = strlen(text);
    int i, ch;
    HELP_DECL_TUTORIAL_COORDS;
    if (n > 120) n = 120;
    for (i = 0; i < n; i++, text++) {
        ch = help_glyph(*text);
        if (ch == 3 || ch == 4 || ch == 38) x += 3;
        HELP_SET_TUTORIAL_TILE(ch, x, xx, i, yy, ot);
        GsSortPoly(display_tiles, ot, ot_limit);
        if (ch == 3 || ch == 4 || ch == 38) x -= 3;
    }
}

void draw_manual_line(int x_arg, int y, int offset_arg, GsOT *ot)
{
    short x = x_arg;
    short offset = offset_arg;
    short yy = y - 2;
    char **message = &display_messages[help_message_index] + offset / 32;
    char *text = *message;
    int n = strlen(text);
    int i, ch, line;
    short xx;
    if (n > 120) n = 120;
    if (help_message_index != 118) {
        for (i = 0; i < n; i++, text++) {
            ch = help_glyph(*text);
            if (ch == 3 || ch == 4 || ch == 38) x += 3;
            HELP_SET_MANUAL_TILE(ch, x, xx, i * 10 - 18, yy, ot);
            setXYWH(display_tiles, x + xx, yy, 12, 24);
            GsSortPoly(display_tiles, ot, ot_limit);
            if (ch == 3 || ch == 4 || ch == 38) x -= 3;
        }
    } else {
        for (i = 0; i < n; i++, text++) {
            ch = help_glyph(*text);
            if (ch == 3 || ch == 4 || ch == 38) x += 3;
            HELP_SET_MANUAL_TILE(ch, x, xx, (i % 60) * 10 - 18, yy + (i / 60) * 25 - 25, ot);
            line = (i / 60) * 25;
            setXY4(display_tiles, x + xx, yy + line - 25, x + xx + 12, yy + line - 25,
                   x + xx, yy + line - 1, x + xx + 12, yy + line - 1);
            GsSortPoly(display_tiles, ot, ot_limit);
            if (ch == 3 || ch == 4 || ch == 38) x -= 3;
        }
    }
}

void draw_help_glyph_strip(short x, short y, short offset, GsOT *ot)
{
    int i, ch;
#if DD_HAS_ACCENTED_FONT
    short xx;
#else
    int xx;
#endif
    for (i = 0; i < 32; i++) {
        ch = i + offset;
        setUVWH(display_tiles, (ch % 16) * 16, (ch / 16) * 16, 12, 12);
        xx = i * 11 - 18;
        setXYWH(display_tiles, x + xx, y, 12, 24);
        GsSortPoly(display_tiles, ot, ot_limit);
    }
}

int load_help_message(char *text, int offset_arg)
{
    short offset = offset_arg;
    if (offset < 32) {
        unsigned int n = (text[0] - '0') * 100 + (text[1] - '0') * 10 + (text[2] - '0');
        if (n > 130) n = 0;
        help_message_index = n;
        upload_help_font();
        upload_help_palette();
        return 1;
    }
}

void upload_help_font(void)
{
    RECT rect;
    unsigned long pixels[64];
    unsigned long *bits;
    int i, j, k;
    for (i = 0; i < DD_HELP_GLYPH_COUNT; i++) {
        for (j = 63; j >= 0; j--) pixels[j] = 0;
        bits = (unsigned long *)bitmap_font_tall[i];
        for (j = 0; j < 7; j++, bits++) {
            for (k = 0; k < 4; k++) {
                pixels[j * 4 + k] = 0;
                if ((*bits >> (k * 8)) & 1) pixels[j * 4 + k] = 0x10000000;
                if ((*bits >> (k * 8 + 1)) & 1) pixels[j * 4 + k] += 0x1000000;
                if ((*bits >> (k * 8 + 2)) & 1) pixels[j * 4 + k] += 0x100000;
                if ((*bits >> (k * 8 + 3)) & 1) pixels[j * 4 + k] += 0x10000;
                if ((*bits >> (k * 8 + 4)) & 1) pixels[j * 4 + k] += 0x1000;
                if ((*bits >> (k * 8 + 5)) & 1) pixels[j * 4 + k] += 0x100;
                if ((*bits >> (k * 8 + 6)) & 1) pixels[j * 4 + k] += 0x10;
                if ((*bits >> (k * 8 + 7)) & 1) pixels[j * 4 + k] += 1;
            }
        }
        for (j = 7; j < 8; j++)
            for (k = 0; k < 4; k++) pixels[j * 4 + k] = 0;
        setRECT(&rect, (i % 16) * 4 + 640, (i / 16) * 16 + 256, 4, 16);
        LoadImage(&rect, pixels);
        DrawSync(0);
    }
}

void upload_help_palette(void)
{
    unsigned char colors[32];
    RECT rect;
    memset(colors, 0, sizeof(colors));
    colors[2] = 0xff;
    colors[3] = 0xff;
    colors[10] = 0x84;
    colors[11] = 0x20;
    colors[18] = 0x84;
    colors[19] = 0x20;
    colors[26] = 0x84;
    colors[27] = 0x20;
    setRECT(&rect, DD_HELP_CLUT_X, DD_HELP_CLUT_Y, 16, 1);
    LoadImage(&rect, (unsigned long *)colors);
}

int help_glyph(unsigned char ch)
{
    if (ch == ' ' || ch == '@') return 0;
    if ((unsigned char)(ch - '0') < 10) return ch + 82;
    if ((unsigned char)(ch - 'A') < 26) return ch + 75;
    if ((unsigned char)(ch - 'a') < 26) return ch + 69;
    if (ch == ',') return 3;
    if (ch == '.') return 4;
    if (ch == ':') return 6;
    if (ch == ';') return 7;
    if (ch == '?') return 8;
    if (ch == '!') return 9;
    if (ch == '\'') return 38;
    if (ch == '[') return 39;
    if (ch == ']') return 40;
    if (ch == '(') return 41;
    if (ch == ')') return 42;
    if (ch == '+') return 59;
    if (ch == '-') return 60;
    if (ch == '*') return 62;
    if (ch == '=') return 64;
    if (ch == '#') return 95;
    if (ch == '$') return 97;
    if (ch == '%') return 91;
#if DD_HAS_ACCENTED_FONT
    /* Latin-1 accents are composited with the base letter. */
    if (ch == 0xdf) return 210;
    if (ch == 0xe7) return 5000;
    if (ch == 0xba) return 6000;
    if (ch == 0xc9) return 1144;
    if (ch == 0xdc) return 3160;
    if (ch == 0xe0) return 2166;
    if (ch == 0xe1) return 1166;
    if (ch == 0xe4) return 3166;
    if (ch == 0xe8) return 2170;
    if (ch == 0xe9) return 1170;
    if (ch == 0xea) return 4170;
    if (ch == 0xec) return 2174;
    if (ch == 0xed) return 1174;
    if (ch == 0xee) return 4174;
    if (ch == 0xf1) return 4179;
    if (ch == 0xf2) return 2180;
    if (ch == 0xf3) return 1180;
    if (ch == 0xf4) return 4180;
    if (ch == 0xf6) return 3180;
    if (ch == 0xf9) return 2186;
    if (ch == 0xfa) return 1186;
    if (ch == 0xfc) return 3186;
#endif
    return 0;
}
#endif
#endif
