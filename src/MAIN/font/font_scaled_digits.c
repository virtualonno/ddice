/* Scaled digits and the short/extended game clocks. */
#include "dd/hud.h"
#include "dd/main_config.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/font.h"
void draw_transformed_hud_digit_to_ot(int, int, int, GsOT *, int, int, int, int);

void draw_scaled_number(int x_arg, int y_arg, int number, int digits_arg, GsOT *ot, int color_arg,
                        int scale_arg)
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
        draw_transformed_hud_digit_to_ot(x + (i * 18 * scale) / 4096, y,
            (number % divisor) / (divisor / 10), ot, scale, scale, 0, color);
        divisor /= 10;
    }
}

void draw_transformed_hud_digit_to_ot(x, y, digit, ot, scale_x, scale_y, rotation, color)
int x, y, rotation;
short digit, scale_x, scale_y, color;
GsOT *ot;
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

#define CLOCK_HUNDREDTHS(n) (DD_VIDEO_PAL ? (n) * 2 : (n) * 5 / 3)

void draw_hud_time_to_ot(short x, GsOT *ot)
{
    int seconds = (ginfo.frame / VIDEO_HZ) % 60;
    int minutes = (ginfo.frame / VIDEO_HZ / 60) % 60;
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
        setup_clock_sprites[2].u = ((((CLOCK_HUNDREDTHS(ginfo.frame)) % 100) / 10) % 4) * 16;
        setup_clock_sprites[2].v = ((((CLOCK_HUNDREDTHS(ginfo.frame)) % 100) / 10) / 4) * 21;
        setup_clock_sprites[3].x = x + 22;
        setup_clock_sprites[3].u = ((((CLOCK_HUNDREDTHS(ginfo.frame)) % 100) % 10) % 4) * 16;
        setup_clock_sprites[3].v = ((((CLOCK_HUNDREDTHS(ginfo.frame)) % 100) % 10) / 4) * 21;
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

void draw_records_time(short x, short y, GsOT *ot)
{
    u_long frames = ginfo.frame;
    short seconds, minutes, hours, x2;
    if (frames > (10 * 3600 * VIDEO_HZ - 1)) frames = (10 * 3600 * VIDEO_HZ - 1);
    seconds = (frames / VIDEO_HZ) % 60;
    minutes = (frames / VIDEO_HZ / 60) % 60;
    hours = (frames / VIDEO_HZ / 60 / 60) % 10;
    set_effect_color(&hud_font_sprites[0], EFFECT_COLOR_WHITE);
    x2 = x + 16;
    clock_font_digit(x - 16, y, hours, ot);
    hud_font_sprites[0].x = x;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 32;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    draw_colored_hud_digit_pair_to_ot(x2, y, minutes, ot, 5);
    hud_font_sprites[0].x = x + 48;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 32;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    draw_colored_hud_digit_pair_to_ot(x2 + 48, y, seconds, ot, 5);
    hud_font_sprites[0].x = x + 96;
    hud_font_sprites[0].y = y;
    hud_font_sprites[0].u = 48;
    hud_font_sprites[0].v = 42;
    GsSortFastSprite(&hud_font_sprites[0], ot, ot_limit);
    if (frames == (10 * 3600 * VIDEO_HZ - 1)) draw_colored_hud_digit_pair_to_ot(x2 + 96, y, 99, ot, 5);
    else draw_colored_hud_digit_pair_to_ot(x2 + 96, y, (CLOCK_HUNDREDTHS(frames)) % 100, ot, 5);
}
