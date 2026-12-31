#include "dd/main_config.h"
/* Score-flash initialization and drawing, in original definition order. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/effects.h"
#include "dd/hud.h"

struct SCORE_FLASH { short timer, color; int value; unsigned int radius; };
POLY_FT4 score_flash_poly;
struct SCORE_FLASH score_flashes[5];
static void draw_player_score_flash(int player, GsOT *ot);

/* Initialize the shared textured flash quad and reset flash state for configured players. */
void initialize_score_flashes(u_short tpage, int mode)
{
	int i;
	SetPolyFT4(&score_flash_poly);
	SetShadeTex(&score_flash_poly, 0);
	score_flash_poly.tpage = tpage;
	score_flash_poly.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
	SetSemiTrans(&score_flash_poly, 1);
	setRGB0(&score_flash_poly, 128, 128, 128);
	for (i = 0; i < player_config->player_count; i++) {
		score_flashes[i].timer = 0;
		score_flashes[i].color = 0;
		score_flashes[i].value = 0;
		score_flashes[i].radius = 4096;
	}
}

/* Start a score flash with a duration capped at 28 ticks and a radius capped at 24 before HUD scaling. */
void start_player_score_flash(short color, short player, int value)
{
	int timer = value + 8;
	int radius;
	if (timer > 28)
		timer = 28;
	radius = value / 2 + 10;
	score_flashes[player].timer = timer;
	score_flashes[player].color = color;
	score_flashes[player].value = value;
	if (radius > 24)
		radius = 24;
	score_flashes[player].radius = (unsigned int)(radius * setup_hud_scale) >> 12;
}

/* Draw each active score flash before decrementing its remaining lifetime. */
void draw_and_update_score_flashes(GsOT *ot)
{
	int i;
	for (i = 0; i < player_config->player_count; i++) {
		if (score_flashes[i].timer > 0) {
			draw_player_score_flash(i, ot);
			score_flashes[i].timer--;
		}
	}
}

static void draw_player_score_flash(int player, GsOT *ot)
{
	int timer = score_flashes[player].timer;
	int v = timer / 2 % 4 * 32 + 128;
	int x = setup_panel_positions[player].x;
	int y = setup_panel_positions[player].y + setup_panel_offset;
	int w = score_flashes[player].radius;
	int h = score_flashes[player].radius;
	if (timer < 4)
		y -= 10;
	else if (timer < 8)
		x -= 5;
	else if (timer < 12)
		y += 5;
	else if (timer < 16)
		y -= 20;
	else if (timer < 20) {
		x += 5; y -= 5;
	} else if (timer < 24) {
		x -= 5; y -= 5;
	} else {
		x -= 5; y += 5;
	}
	setUV4(&score_flash_poly, 0, v, 31, v, 0, v + 31, 31, v + 31);
	setXY4(&score_flash_poly, x - w, y - h, x + w, y - h,
		x - w, y + h, x + w, y + h);
	shade_effect_quarter(&score_flash_poly, score_flashes[player].color, 128);
	GsSortPoly(&score_flash_poly, ot, setup_panel_positions[player].depth * 2 / 33);
}
