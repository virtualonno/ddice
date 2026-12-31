/* Player labels and their scaled indicator quad. */
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/player.h"
#include "dd/effects.h"
#include <stdio.h>
#include "dd/controls.h"
#include "dd/state.h"
short setup_panel_offset;

void draw_active_player_labels_and_indicators(GsOT *ot)
{
    int i, y;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0) {
            if (input_state_has_all_buttons(players[i].history[0], DD_PAD_ALT)) set_player_marker(i, 0);
            if (players[i].show_player_label) {
                y = setup_panel_positions[i].y + setup_panel_offset * 4 - 32;
                set_font_color_and_transparency(i, 128, 0);
                draw_player_label_glyph(setup_panel_positions[i].x - 22, y, DD_PLAYER_PREFIX ? DD_PLAYER_LETTER : i + '1', ot);
                draw_player_label_glyph(setup_panel_positions[i].x + 4, y, DD_PLAYER_PREFIX ? i + '1' : DD_PLAYER_LETTER, ot);
                draw_panel_indicator(ot, 3072, i);
            }
        }
    }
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

void draw_setup_player_labels_and_indicators(GsOT *ot, int ticks)
{
    int i;
    char text[16];
    for (i = 0; i < player_config->player_count; i++) {
        if ((int)players[i].object.attribute >= 0) {
            if (players[i].cpu) {
                if ((ticks / 30) % 2) {
                    sprintf(text, MENU_CAPTION_EXT(111, "COM"));
                    draw_large_hud_text(setup_panel_positions[i].x - 36,
                        setup_panel_positions[i].y + setup_panel_offset * 4 - 32,
                        text, ot, i);
                }
            } else {
                sprintf(text, MENU_CAPTION_EXT(136, "%dP"), i + 1);
                draw_large_hud_text(setup_panel_positions[i].x - 22,
                    setup_panel_positions[i].y + setup_panel_offset * 4 - 32,
                    text, ot, i);
            }
        }
    }
    for (i = 0; i < player_config->player_count; i++) {
        if ((int)players[i].object.attribute >= 0) {
            draw_panel_indicator(ot,
                ((19 - player_config->width) * 512 +
                 (players[i].column - players[i].row) * 64) >> 1,
                i);
        }
    }
}
