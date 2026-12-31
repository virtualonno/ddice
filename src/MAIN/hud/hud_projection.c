/* HUD projection setup and player-origin screen coordinates. */
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/hud.h"

short setup_panel_horizontal;
short setup_panel_offset;
int setup_hud_scale;


/* Derive panel offsets from a projected vertical displacement. Modes 0-3 select distinct HUD scale factors; mode 2 uses the active player's matrix. */
void update_hud_projection(void)
{
    MATRIX matrix = players[0].screen;
    int x, y, x2, y2;
    if (!players[0].active) matrix = players[1].screen;
    if (ginfo.mode == GAME_MODE_WARS) matrix = players[active_player].screen;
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

/* Cache the screen position and projection depth of each configured player's local origin. */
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

/* Return the player's last projected screen X coordinate. */
int get_player_screen_x(short player)
{
    return setup_panel_positions[player].x;
}

/* Return the player's last projected screen Y coordinate, not the projection depth. */
int get_player_screen_y(short player)
{
    return setup_panel_positions[player].y;
}
