#include "dd/hud.h"
/* Particle display and fixed-size notice primitives. */
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/config.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
int setup_hud_scale = 4096;
short setup_particle_active = 0;
#if DD_HAS_MIDPOINT_TEXT
/* Shared by the level, stage and player-check popups. */
char popup_number_format[] = "%s %d";
char popup_word_space[] = " ";
#endif
static void prepare_message_particle_quad(int, GsOT *, int, int);

/* Draw the centered player notice at the requested size and intensity, then reset its shading. */
void draw_shaded_notice(int x, int y, GsOT *ot, short size, int intensity)
{
    int width = size * (rsin(960) << 4) / 16777216;
    int height = size / 256;
    setXY4(&player_notice_quad, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, intensity);
    GsSortPoly(&player_notice_quad, ot, ot_limit);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_WHITE, 128);
}

/* Compute the effect scale from board width and the cell's column-minus-row offset. */
int board_cell_effect_scale(int x, int z)
{
    return ((19 - player_config->width) << 9) + ((x - z) << 6);
}

/* Prepare message particles and advance their timers before sorting visible quads into the ordering table. */
void update_and_draw_message_particles(GsOT *ot)
{
    int i, found = 0;
    struct SETUP_PARTICLE *p = setup_particles;
    for (i = 0; i < player_config->object_count; i++, p++) {
        if (p->timer >= 0) {
            if (!(p->timer == 30)) if (p->timer >= 0) {
                prepare_message_particle_quad(i, ot, p->timer * 2 + 10, 4 - (short)(p->timer / 6));
                found = 1;
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    if (!found) setup_particle_active = 0;
    else {
        setup_particle_active = 1;
        p = setup_particles;
        for (i = 0; i < player_config->object_count; i++, p++) {
            if ((u_short)p->timer < 30) GsSortPoly(&message_particle_quads[i], ot, p->depth);
        }
    }
}

static void prepare_message_particle_quad(die, ot, intensity, frame)
int die;
GsOT *ot;
u_char intensity, frame;
{
    int scale = (u_long)(board_cell_effect_scale(dice_pool[die].column,
        dice_pool[die].row) * setup_hud_scale) >> 12;
    int v = frame * 40;
    int width = scale / 128;
    int height = scale * 40 / 4096;
    int x = setup_particles[die].x;
    int y = setup_particles[die].y;
    setUVWH(&message_particle_quads[die], 32, v, 63, 39);
    setRGB0(&message_particle_quads[die], intensity, intensity, intensity);
    setXY4(&message_particle_quads[die], x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
}
