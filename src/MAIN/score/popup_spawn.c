/* Popup allocation and reset. Narrow K&R parameters retain default promotion. */
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/main_config.h"
#include "dd/dice.h"
#include <stdlib.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"

static void initialize_score_popup_slot(int, int, int, int, int, int, int, int);

/* Configure the HUD trail sprite and textured popup polygons, then mark every popup slot inactive. */
void initialize_score_popup_graphics_and_pool(u_short tpage, int blend)
{
	int i;
	hud_trail_sprite.attribute = 0x50000000 | (blend << 24);
	hud_trail_sprite.w = 32;
	hud_trail_sprite.h = 32;
	hud_trail_sprite.tpage = tpage;
	hud_trail_sprite.u = 0;
	hud_trail_sprite.v = 0;
	hud_trail_sprite.cx = HUD_CLUT_X;
	hud_trail_sprite.cy = HUD_CLUT_Y;
	hud_trail_sprite.mx = 16;
	hud_trail_sprite.my = 16;
	hud_trail_sprite.scalex = 4096;
	hud_trail_sprite.scaley = 4096;
	hud_trail_sprite.rotate = 0;
	hud_trail_sprite.r = 0;
	hud_trail_sprite.g = 0;
	hud_trail_sprite.b = 0;
	for (i = 0; i < 30; i++) {
		SetPolyFT4(&score_popups[i].polygon);
		SetShadeTex(&score_popups[i].polygon, 0);
		SetSemiTrans(&score_popups[i].polygon, 1);
		score_popups[i].polygon.tpage = GetTPage(0, 1, 832, 0);
		score_popups[i].polygon.clut = GetClut(HUD_CLUT_X, DD_VIDEO_PAL ? 254 : 503);
		setUV4(&score_popups[i].polygon, 0, 192, 63, 192, 0, 255, 63, 255);
	}
	for (i = 0; i < 30; i++)
		initialize_score_popup_slot(i, 0, -1, -1, 0, 0, 0, 0);
}

/* Clear accumulated score and health changes for all five player slots. */
void clear_pending_score_and_health(void)
{
	int i;
	for (i = 0; i < 5; i++) {
		score_pending[i] = 0;
		health_pending[i] = 0;
	}
}

static void initialize_score_popup_slot(int n, int state_arg, int color_arg, int player_arg, int x_arg,
                                 int y_arg, int fade_arg, int amount)
{
    u_char state = state_arg;
    u_char color = color_arg;
    u_char player = player_arg;
    short x = x_arg;
    short y = y_arg;
    short fade = fade_arg;
	int i;
	score_popups[n].state = state;
	score_popups[n].color = color;
	score_popups[n].player = player;
	score_popups[n].step = 0;
	score_popups[n].x = x; score_popups[n].y = y;
	score_popups[n].origin_x = x; score_popups[n].origin_y = y;
	score_popups[n].direction = rand() % 2;
	for (i = 0; i < 6; i++) {
		score_popups[n].history_x[i] = x;
		score_popups[n].history_y[i] = y;
	}
	score_popups[n].target_x = 0;
	score_popups[n].target_y = 0;
	score_popups[n].fade = fade;
	score_popups[n].amount = amount;
}

int try_spawn_score_popup(u_char color, short x, short y, int amount)
{
	int i = 0, j;
	struct SCORE_POPUP *q = score_popups;
	for (; i < 30; i++, q++) {
		if (!q->state) {
			q->state = POPUP_STATE_INIT;
			q->color = color;
			q->player = 0;
			q->x = x; q->y = y;
			q->origin_x = x; q->origin_y = y;
			q->step = 0;
			q->direction = rand() % 2;
			for (j = 0; j < 6; j++) {
				q->history_x[j] = x;
				q->history_y[j] = y;
			}
			q->target_x = 0;
			q->target_y = 0;
			q->fade = 1;
			q->amount = amount;
			return 1;
		}
	}
	return 0;
}
int try_spawn_player_damage_popup(int color_arg, int player_arg, int x_arg, int y_arg, int amount)
{
    u_char color = color_arg;
    u_char player = player_arg;
    short x = x_arg;
    short y = y_arg;
	int i = 0, j;
	struct SCORE_POPUP *q = score_popups;
	for (; i < 30; i++, q++) {
		if (!q->state) {
			q->state = POPUP_STATE_INIT;
			q->color = color;
			q->player = player;
			q->x = x; q->y = y;
			q->origin_x = x; q->origin_y = y;
			q->step = 0;
			q->direction = rand() % 2;
			for (j = 0; j < 6; j++) {
				q->history_x[j] = x;
				q->history_y[j] = y;
			}
			q->target_x = 0;
			q->target_y = 0;
			q->fade = 2;
			q->amount = amount;
			return 1;
		}
	}
	return 0;
}

int dispatch_die_score_or_damage_popups(int die, int value, int color, int kind)
{
	int i, n;
	int x, y;

	x = (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
	     board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
	y = (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
	     board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2 + setup_panel_offset;
	switch (ginfo.mode) {
	case GAME_MODE_TRIAL:
		if (!try_spawn_score_popup(color, x, y, value))
			score_pending[0] += value;
		break;
	case GAME_MODE_WARS:
		if (ginfo.active_players < 2)
			return;
		if (kind != 5 && ginfo.active_players >= 3 && kind != color)
			n = value / (ginfo.active_players - 2);
		else
			n = value / (ginfo.active_players - 1);
		if (n > 98)
			n = 98;
		for (i = 0; i < player_config->player_count; i++) {
			if (i == color)
				continue;
			if (players[i].active <= 0)
				continue;
			if (i == kind)
				continue;
			if (!try_spawn_player_damage_popup(color, i, x, y, n))
				health_pending[i] -= n;
		}
		break;
	}
}
