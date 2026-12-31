/* Opaque and fading spark quads from the shared display owner. */
#include "dd/hud.h"
#include "dd/player.h"
#include <libgs.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/font.h"
#include "dd/sound.h"
int setup_hud_scale;
static void prepare_opaque_setup_spark_quad(int, GsOT *, int);
static void prepare_fading_setup_spark_quad(int, GsOT *, int);

/* Earlier board_cell_effect_scale is inlined here in the original display unit. */
static inline int spark_scale(int x, int z)
{
    return ((19 - player_config->width) << 9) + ((x - z) << 6);
}

int update_and_sort_setup_spark_quads(GsOT *ot)
{
    int i, found = 0;
    int ticks;
    struct SETUP_PARTICLE *p = setup_spark_particles;
    for (i = 0; i < player_config->object_count; i++, p++) {
        ticks = p->timer + p->phase;
        if (ticks >= -15) {
            if (ticks < 14) {
                if (ticks == 13) {
                    p->depth = project_matrix_origin(&dice_pool[i].screen,
                        &p->x, &p->y) * 2 / 33;
                } else if (ticks > 0) {
                    if (frame_accumulator < 30) {
                        prepare_opaque_setup_spark_quad(i, ot, 4 - (ticks + 1) / 3);
                        found = 1;
                    } else if (ticks >= 5) {
                        prepare_opaque_setup_spark_quad(i, ot, 4 - (ticks - 4) / 2);
                        found = 1;
                    }
                } else if (ticks >= -14 && frame_accumulator < 30) {
                    prepare_fading_setup_spark_quad(i, ot, ticks * 4 + 128);
                    found = 1;
                }
            }
            p->timer--;
            if (ginfo.mode == GAME_MODE_WARS) p->timer--;
        }
    }
    if (found) {
        p = setup_spark_particles;
        for (i = 0; i < player_config->object_count; i++, p++) {
            ticks = p->timer + p->phase + 1;
            if (ticks >= 5 && ticks < 13)
                GsSortPoly(&setup_spark_quads[i], ot, p->depth);
            else if (ticks >= 1 && ticks < 5 && frame_accumulator < 30)
                GsSortPoly(&setup_spark_quads[i], ot, p->depth);
            else if (ticks >= -14 && ticks < 1 && frame_accumulator < 30)
                GsSortPoly(&setup_spark_quads[i], ot, p->depth);
        }
    }
}

static void prepare_opaque_setup_spark_quad(int die, GsOT *ot, int frame_arg)
{
    u_char frame = frame_arg;
    int scale, v, width, height, x, y;
    POLY_FT4 *p = &setup_spark_quads[die];
    SetSemiTrans(p, 0);
    setRGB0(p, 128, 128, 128);
    scale = (u_long)(spark_scale(dice_pool[die].column,
        dice_pool[die].row) * setup_hud_scale) >> 12;
    v = frame * 40;
    width = scale / 128;
    height = scale * 20 / 4096;
    x = setup_spark_particles[die].x;
    y = setup_spark_particles[die].y - height;
    setUVWH(p, 64, v, 63, 39);
    setXY4(p, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
}

static void prepare_fading_setup_spark_quad(int die, GsOT *ot, int intensity_arg)
{
    u_char intensity = intensity_arg;
    int scale, v, width, height, x, y;
    POLY_FT4 *p = &setup_spark_quads[die];
    SetSemiTrans(p, 1);
    scale = (u_long)(spark_scale(dice_pool[die].column,
        dice_pool[die].row) * setup_hud_scale) >> 12;
    v = 160;
    width = scale / 128;
    height = scale * 20 / 4096;
    x = setup_spark_particles[die].x;
    y = setup_spark_particles[die].y - height;
    setUVWH(p, 64, v, 63, 39);
    setRGB0(p, intensity, intensity, intensity);
    setXY4(p, x - width, y - height, x + width, y - height,
        x - width, y + height, x + width, y + height);
}

int scroll_gauge_front_text_and_play_sound_cues(GsOT *ot)
{
    if (gauge_front.ticks > 0) {
        int width = gauge_front.length * 52 + 320;
        gauge_front.x = (width + 320) * gauge_front.ticks / 120 - width;
        draw_double_size_outline_text(gauge_front.x - 24, gauge_front.y - 32,
            gauge_front.text, ot);
        gauge_front.ticks--;
        if (gauge_front.player == 1 && gauge_front.ticks == 95)
            play_stereo_sound_effect_with_pitch(14, ginfo.sound_volume * 3 / 4, 0, 0);
        if (gauge_front.player == 1 && gauge_front.ticks == 70)
            play_stereo_sound_effect_with_pitch(14, 0, ginfo.sound_volume / 2, 0);
        if (gauge_front.player == 1 && gauge_front.ticks == 45)
            play_stereo_sound_effect_with_pitch(14, ginfo.sound_volume / 8, ginfo.sound_volume / 8, 0);
    }
}
