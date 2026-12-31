/* Exhibition-message timing, scale animation, and chain counter. */
#include "dd/locale.h"
#include "dd/hud.h"
#include "dd/player.h"
#include <stdio.h>
#include "dd/state.h"
#include "dd/font.h"


/* Flash the player check message, then shrink it toward the player's side. Cancel it immediately when both alerts clear. */
int draw_and_update_player_check_message(GsOT *ot)
{
    if (gauge_front.ticks > 0) {
        if (!players[0].alert && !players[1].alert)
            gauge_front.ticks = 0;
        else {
            short ticks = gauge_front.ticks;
            if (ticks >= 15) {
                if ((ticks / 10) & 1)
                    draw_scaled_text(gauge_front.x, gauge_front.y,
                        gauge_front.text, 8192, 0, ot, gauge_front.kind);
            } else {
                gauge_front.x = -(ticks * 182) / 15 +
                    (ticks - 15) * 14 * (1 - gauge_front.kind * 2);
                gauge_front.y = -((15 - ticks) * 14) / 15 - 120;
                draw_scaled_text(gauge_front.x, gauge_front.y,
                    gauge_front.text, ticks * 8192 / 15, 0, ot, gauge_front.kind);
            }
            gauge_front.ticks--;
        }
    }
}

int is_player_check_message_finished(void)
{
    return gauge_front.ticks <= 0;
}

/* Flash the outlined exhibition caption and shrink it away during the final 30 ticks. */
void draw_and_update_exhibition_message(GsOT *ot)
{
    short ticks = setup_gauge_back.ticks;
    if (ticks > 0) {
        if (ticks >= 30) {
            if ((short)(ticks / 20) % 3 != 0)
                draw_double_size_outline_text(setup_gauge_back.x - 24, setup_gauge_back.y - 32, setup_gauge_back.text, ot);
        } else {
            setup_gauge_back.x = -(ticks * 234) / 30 - (ticks - 30) * 9;
            setup_gauge_back.y = -((30 - ticks) * 98) / 30 - 84;
            draw_scaled_text(setup_gauge_back.x, setup_gauge_back.y, setup_gauge_back.text,
                ticks * 8192 / 30, 0, ot, 5);
        }
        setup_gauge_back.ticks--;
    }
}

/* Return whether the exhibition caption timer has expired. */
int is_exhibition_message_finished(void)
{
    return setup_gauge_back.ticks <= 0;
}

/* Reveal the localized chain label, then display the centered count and blink it as the timer runs down. */
void draw_and_update_chain_counter(GsOT *ot)
{
    char number[8];
#if DD_HAS_PAUSE_MENU_TEXT
    char label[7] = DD_CHAIN_LABEL;
#else
    char label[] = DD_CHAIN_LABEL;
#endif
    enum { REVEAL_STEPS = (int)sizeof(DD_CHAIN_LABEL) - 2,
           REVEAL_END = 480 - REVEAL_STEPS * 4,
           LABEL_Y = REVEAL_STEPS == 5 ? -126 : -146 };
    int x = -260, length;
    int ticks = hud_panel_state.ticks;
    if (ticks > 0) {
        if (ticks > REVEAL_END) {
            length = REVEAL_STEPS - (ticks - REVEAL_END) / REVEAL_STEPS;
            label[length] = 0;
        }
        draw_large_hud_text(x - 39, LABEL_Y, label, ot, hud_panel_state.player);
        if (hud_panel_state.ticks < REVEAL_END &&
            (hud_panel_state.ticks > 432 || hud_panel_state.ticks % 16 < 8)) {
            sprintf(number, "%d", hud_panel_state.value);
            if (hud_panel_state.value < 10)
                draw_large_hud_text(x + 13, LABEL_Y + 36, number, ot, hud_panel_state.player);
            else if (hud_panel_state.value < 100)
                draw_large_hud_text(x, LABEL_Y + 36, number, ot, hud_panel_state.player);
            else
                draw_large_hud_text(x - 13, LABEL_Y + 36, number, ot, hud_panel_state.player);
        }
        hud_panel_state.ticks--;
    }
}
