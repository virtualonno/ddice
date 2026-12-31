#include "dd/main_config.h"
/* Consecutive primitive initializers at the start of a larger display unit. */
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/cd.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/effects.h"
#include "dd/sound.h"

/* These callers use the original unprototyped game-helper convention. */


struct SETUP_NOTICE setup_notice;
short setup_panel_horizontal;
short setup_marker_timers[5];
struct PANEL_POINT setup_panel_positions[5];
GsSPRITE digit_sprite;
POLY_FT4 player_notice_quad, indicator_quad;
POLY_FT4 message_particle_quads[100], setup_spark_quads[100];
struct TEXT_GAUGE gauge_front, setup_gauge_back;
struct POPUP_STATE hud_panel_state;

/* Prepare the player notice quad and leave the notice inactive with no player selected. */
void init_player_notice_quad(u_short tpage, int abr)
{
    SetPolyFT4(&player_notice_quad);
    SetShadeTex(&player_notice_quad, 0);
    SetSemiTrans(&player_notice_quad, 0);
    player_notice_quad.tpage = tpage;
    player_notice_quad.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
    setUV4(&player_notice_quad, 64, 224, 95, 224, 64, 255, 95, 255);
    shade_effect_primitive(&player_notice_quad, EFFECT_COLOR_YELLOW, 192);
    setup_notice.x = 0;
    setup_notice.y = 0;
    setup_notice.player = -1;
}

/* Configure the opaque indicator quad from the HUD texture page. */
void init_hud_indicator_quad(u_short tpage)
{
    SetPolyFT4(&indicator_quad);
    SetShadeTex(&indicator_quad, 0);
    SetSemiTrans(&indicator_quad, 0);
    indicator_quad.tpage = tpage;
    indicator_quad.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
    setUV4(&indicator_quad, 96, 160, 123, 160, 96, 191, 123, 191);
}

/* Prepare translucent message quads and reset all particle timers to -1. */
void init_message_particle_pool(u_short tpage, int abr)
{
    int i;
    for (i = 0; i < 100; i++) {
        SetPolyFT4(&message_particle_quads[i]);
        SetShadeTex(&message_particle_quads[i], 0);
        SetSemiTrans(&message_particle_quads[i], 1);
        message_particle_quads[i].tpage = tpage;
        message_particle_quads[i].clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
    }
    for (i = 0; i < 100; i++) {
        setup_particles[i].timer = -1;
        setup_particles[i].x = 0;
        setup_particles[i].y = 0;
    }
}

/* Prepare translucent spark quads and reset each spark to phase zero with a timer of -15. */
void init_setup_spark_pool(u_short tpage, int abr)
{
    int i;
    for (i = 0; i < 100; i++) {
        SetPolyFT4(&setup_spark_quads[i]);
        SetShadeTex(&setup_spark_quads[i], 0);
        SetSemiTrans(&setup_spark_quads[i], 1);
        setup_spark_quads[i].tpage = tpage;
        setup_spark_quads[i].clut = GetClut(SPARK_CLUT_X, SPARK_CLUT_Y);
    }
    for (i = 0; i < 100; i++) {
        setup_spark_particles[i].timer = -15;
        setup_spark_particles[i].phase = 0;
        setup_spark_particles[i].x = 0;
        setup_spark_particles[i].y = 0;
    }
}

/* Reset both text gauges to (320, 0) with zero length and elapsed ticks. */
void reset_text_gauges(void)
{
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 0;
    gauge_front.length = 0;
    setup_gauge_back.x = 320;
    setup_gauge_back.y = 0;
    setup_gauge_back.ticks = 0;
    setup_gauge_back.length = 0;
}

/* Configure the 76-by-96 panel sprite with a top-center pivot and the requested blend mode. */
void init_setup_panel_sprite(u_short tpage, int abr)
{
    setup_panel_sprite.attribute = 0x50000000 | (abr << 24);
    setup_panel_sprite.w = 76;
    setup_panel_sprite.h = 96;
    setup_panel_sprite.u = 160;
    setup_panel_sprite.v = 32;
    if (DD_VIDEO_PAL) setup_panel_sprite.cx = HUD_CLUT_X;
    setup_panel_sprite.cy = HUD_CLUT_Y;
    setup_panel_sprite.tpage = tpage;
    if (!DD_VIDEO_PAL) setup_panel_sprite.cx = 0;
    setup_panel_sprite.mx = 38;
    setup_panel_sprite.my = 0;
    setup_panel_sprite.rotate = 0;
}

/* Clear the HUD panel's popup value and elapsed ticks. */
void reset_hud_panel_state(void)
{
    hud_panel_state.value = 0;
    hud_panel_state.ticks = 0;
}

short setup_panel_offset;

void draw_scaled_setup_panel_sprite(GsOT *ot, int scale_arg, int position_arg, int intensity_arg)
{
    short scale = scale_arg;
    short position = position_arg;
    short intensity = intensity_arg;
    int top;
    setup_panel_sprite.x = setup_panel_positions[position].x;
    setup_panel_sprite.y = -240;
    shade_effect_sprite(&setup_panel_sprite, EFFECT_COLOR_WHITE, intensity);
    setup_panel_sprite.scalex = scale * 2;
    top = setup_panel_offset * 3 - 240;
    setup_panel_sprite.scaley =
        ((setup_panel_positions[position].y - top) << 12) / 96;
    GsSortSprite(&setup_panel_sprite, ot, ot_limit);
}


/* Start a 32-tick shadow at the falling die's square and play its sound at half volume outside mode 2. */
void start_falling_die_shadow_effect(int die)
{
    setup_shadows[die].depth =
        board_squares[dice_pool[die].row][dice_pool[die].column].depth - 1;
    setup_shadows[die].x =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
    setup_shadows[die].y =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2;
    setup_shadows[die].timer = 32;
    if (ginfo.mode != GAME_MODE_WARS) play_sound_at_die_position(23, ginfo.sound_volume / 2, 0, die);
}


void start_die_digit_effect(int die, int timer_arg, int value_arg, int color_arg)
{
    short timer = timer_arg;
    short value = value_arg;
    u_char color = color_arg;
    setup_digits_back[die].x =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
    setup_digits_back[die].y =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2 - 100;
    if (value > 1000) value = 1000;
    setup_digits_back[die].timer = timer;
    setup_digits_back[die].phase = value;
    setup_digits_back[die].value = 300;
    setup_digits_back[die].color = color;
}
