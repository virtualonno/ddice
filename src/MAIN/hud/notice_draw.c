#include "dd/hud.h"
/* Select and draw the leading-player notice and its pulsing variants. */
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/effects.h"
#include "dd/state.h"
#include "dd/board.h"
struct SETUP_NOTICE setup_notice;
short setup_panel_offset;
/* The complete owner supplies its initialized value in hud_projection.c. */
int setup_hud_scale;
void draw_player_notice(GsOT *, int);

void update_leading_player_notice(void)
{
    int i, j, best;
    for (i = 0; i < player_config->player_count; i++) {
        best = 1;
        for (j = 0; j < i; j++) if (players[j].active >= players[i].active) best = 0;
        for (j = i + 1; j < player_config->player_count; j++)
            if (players[j].active >= players[i].active) best = 0;
        if (best == 1) {
            setup_notice.player = i;
            return;
        }
    }
    if (!best) setup_notice.player = -1;
}

int get_leading_player_notice_index(void)
{
    return setup_notice.player;
}

void draw_leading_player_notice(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (i == setup_notice.player && i >= 0) {
            setup_notice.x = setup_panel_positions[i].x;
            setup_notice.y = setup_panel_positions[i].y + setup_panel_offset * 3 +
                rsin((ginfo.frame % 64) * 64) / 512;
            draw_player_notice(ot, (u_long)(board_cell_effect_scale(players[i].column,
                players[i].row) * (setup_hud_scale << 4) * 3) >> 14);
        }
    }
}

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
