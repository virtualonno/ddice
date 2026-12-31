#include "dd/hud.h"
/* HUD projection setup and player-origin screen coordinates. */
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/state.h"

short setup_panel_horizontal;
short setup_panel_offset;
int setup_hud_scale;

/* Draw the projected HUD, die light columns and player notices. Active light-column timers advance twice as fast in mode 2. */
void draw_hud_with_die_light_columns_and_notices(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p;
    project_player_origins_to_screen();
    p = setup_shadows;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer;
        if (ticks >= 0) {
            if (ticks < 30) {
                if (ticks >= 21) draw_die_light_column(i, ot, 1);
                else if (ticks > 0) draw_die_light_column(i, ot, 0);
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    demo_update_and_draw_die_display_effects(ot);
    draw_and_advance_front_digits(ot);
    update_and_draw_player_health_popups(ot);
    draw_and_update_score_flashes(ot);
    apply_pending_health_and_handle_player_depletion();
    demo_draw_leading_player_notice(ot);
}

/* Refresh player projections and draw the score HUD without advancing die light-column timers or drawing player notices. */
void draw_projected_score_hud(GsOT *ot)
{
    project_player_origins_to_screen();
    demo_update_and_draw_die_display_effects(ot);
    draw_and_advance_front_digits(ot);
    update_and_draw_player_health_popups(ot);
    draw_and_update_score_flashes(ot);
    apply_pending_health_and_handle_player_depletion();
}

/* Derive panel displacement from player zero's projected vertical offset. Modes 0-3 select scale numerators 0x045b0000, 0x04830000, 0x06040000 and 0x03630000 respectively; nonpositive camera distance preserves the previous scale. */
void update_hud_projection_and_scale(void)
{
    MATRIX matrix = players[0].screen;
    int x, y, x2, y2;
    project_matrix_origin(&matrix, (short *)&x, (short *)&y);
    project_matrix_y_offset(&matrix, (short *)&x2, (short *)&y2, -500);
    setup_panel_horizontal = x2 - x;
    setup_panel_offset = y2 - y;
    if (player_config->camera.distance > 0) {
        switch (ginfo.mode) {
        case GAME_MODE_TRIAL: setup_hud_scale = 0x045b0000 / player_config->camera.distance; break;
        case GAME_MODE_BATTLE: setup_hud_scale = 0x04830000 / player_config->camera.distance; break;
        case GAME_MODE_WARS: setup_hud_scale = 0x06040000 / player_config->camera.distance; break;
        case GAME_MODE_PUZZLE: setup_hud_scale = 0x03630000 / player_config->camera.distance; break;
        }
    }
    project_player_origins_to_screen();
}

/* Cache the screen coordinates and projection depth of each configured player's local origin. */
void project_player_origins_to_screen(void)
{
    SVECTOR vertex;
    long xy, p, flags;
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        vertex.vx = 0;
        vertex.vy = 0;
        vertex.vz = 0;
        GsSetLsMatrix(&players[i].screen);
        setup_panel_positions[i].depth = RotTransPers(&vertex, &xy, &p, &flags);
        setup_panel_positions[i].x = xy;
        setup_panel_positions[i].y = xy >> 16;
    }
}

/* Return the player's cached screen X coordinate without recomputing the projection. */
int get_projected_player_x(short player)
{
    return setup_panel_positions[player].x;
}

/* Return the player's cached screen Y coordinate without recomputing the projection. */
int get_projected_player_y(short player)
{
    return setup_panel_positions[player].y;
}
