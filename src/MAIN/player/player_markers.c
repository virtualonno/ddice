/* Consecutive player-marker timer and drawing routines. */
#include "dd/player.h"
#include "dd/state.h"
#include "dd/hud.h"
#include "dd/font.h"

short setup_panel_offset;

void clear_player_markers(void)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) setup_marker_timers[i] = 0;
}

void set_player_marker(int player, int set)
{
    if (set) setup_marker_timers[player] = 90;
    else setup_marker_timers[player] = 2;
}

void draw_player_markers(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (setup_marker_timers[i] > 0 && players[i].active > 0) {
            draw_colored_hud_digit_pair_to_ot(setup_panel_positions[i].x - 16,
                setup_panel_positions[i].y + setup_panel_offset * 3 - 10,
                players[i].active, ot, i);
            setup_marker_timers[i] -= 2;
        }
    }
}
