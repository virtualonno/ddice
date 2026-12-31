#include "dd/font.h"
#include "dd/hud.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/game_state.h"
#include <stdio.h>
#include <string.h>
#include "../fragments/player_check.inc"
#include "dd/state.h"
#include "dd/sound.h"
/* Display the player's check message for 120 ticks and play its sound cue. */
static inline void show_player_check(short player)
{
    format_player_check(player);
    gauge_front.x = -182;
    gauge_front.y = -110;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = player;
    play_demo_sound_at_player(52, ginfo.sound_volume, 99, player);
}
void update_player_check_alerts_and_panels(int player)
{
    int i, count = 0;
    for (i = 0; i < 6; i++) if (players[player].mode_counters[i + 1] <= 0) count++;
    if (count == 1) {
        players[player].alert = count;
        show_player_check(player);
    } else players[player].alert = 0;
    count = 0;
    for (i = 0; i < 6; i++) if (players[!player].mode_counters[i + 1] <= 0) count++;
    if (count == 1) players[!player].alert = count;
    else players[!player].alert = 0;
    layout_hud_slot_panels();
}
/* Mark each player in check when exactly one of the six slot counts is nonpositive. */
void refresh_player_check_flags(void)
{
    int player, i, count;
    for (player = 0; player < 2; player++) {
        count = 0;
        for (i = 0; i < 6; i++) if (players[player].mode_counters[i + 1] <= 0) count++;
        if (count == 1) players[player].alert = count;
        else players[player].alert = 0;
    }
}
/* Draw active slot alerts for both players with timer-driven scale and rotation, then advance their countdowns. */
int draw_and_advance_hud_alerts(GsOT *ot)
{
    short i, timer;
    for (i = 0; i < 6; i++) {
        timer = hud_alerts[0][i].timer;
        if (timer > 0) {
            int offset = get_hud_slot_panel_x(0);
            int x = i * 40 + 16;
            draw_rotated_hud_die_quad(offset + x, -164, hud_alerts[0][i].value, ot,
                timer * 4096 / 120, (120 - timer) * 32768, 1, 128);
            hud_alerts[0][i].timer--;
        }
        timer = hud_alerts[1][i].timer;
        if (timer > 0) {
            int offset = get_hud_slot_panel_x(1);
            int x = i * 40 + 16;
            draw_rotated_hud_die_quad(offset + x, -164, hud_alerts[1][i].value, ot,
                timer * 4096 / 120, (120 - timer) * 32768, 0, 128);
            hud_alerts[1][i].timer--;
        }
    }
}
