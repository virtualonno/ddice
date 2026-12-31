/* Score-popup state transitions, trajectory and drawing in definition order. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include "dd/state.h"
static u_char popup_sound_played = 0;

/*
 * Player health popup states: 0 inactive, 5 queued, 6 initialize, 1 countdown, 2 fly to player panel, 3 apply pending health change and flash, 4 wait before release.
 * Play the arrival sound at most once per update pass.
 */
void update_and_draw_player_health_popups(GsOT *ot)
{
	int i, j;
	for (i = 0; i < 30; i++) {
		int target_x, target_y, dx, dy, bx, by, cx, cy;
		int total, part;
		if (!score_popups[i].state)
			continue;
		switch (score_popups[i].state) {
		case POPUP_STATE_INIT:
			score_popups[i].state = POPUP_STATE_WARS_HOLD;
			break;
		case POPUP_STATE_WARS_HOLD:
			score_popups[i].state = POPUP_STATE_FADE_IN;
			score_popups[i].trails = 3;
			score_popups[i].radius = (score_popups[i].amount << 9) + 0x555;
			if (score_popups[i].radius > 0x4000)
				score_popups[i].radius = 0x4000;
			score_popups[i].radius = (unsigned int)(score_popups[i].radius * (setup_hud_scale << 4)) >> 24;
			score_popups[i].intensity = score_popups[i].amount / 4 + 160;
			if (score_popups[i].intensity > 255)
				score_popups[i].intensity = 255;
			shade_effect_primitive(&score_popups[i].polygon, score_popups[i].color, score_popups[i].intensity);
			break;
		case POPUP_STATE_FADE_IN:
			if (score_popups[i].fade <= 0)
				score_popups[i].state = POPUP_STATE_TRAVEL;
			score_popups[i].fade -= 2;
			break;
		case POPUP_STATE_TRAVEL:
			target_x = setup_panel_positions[score_popups[i].player].x + setup_panel_horizontal;
			target_y = setup_panel_positions[score_popups[i].player].y + setup_panel_offset;
			dx = score_popups[i].origin_x - target_x;
			dy = score_popups[i].origin_y - target_y;
			if (i & 1) {
				bx = dy / 5;
				by = -dx / 5;
			} else {
				bx = -dy / 5;
				by = dx / 5;
			}
			if (score_popups[i].step < 15) {
				cx = score_popups[i].origin_x - bx / 2;
				cy = score_popups[i].origin_y - by / 2;
				score_popups[i].x = cx + dx * rsin(score_popups[i].step * 4096 / 30) / 40960 + bx * rcos(score_popups[i].step * 4096 / 30) / 8192;
				score_popups[i].y = cy + dy * rsin(score_popups[i].step * 4096 / 30) / 40960 + by * rcos(score_popups[i].step * 4096 / 30) / 8192;
				score_popups[i].step++;
			} else if (score_popups[i].step < 40) {
				cx = score_popups[i].origin_x - bx;
				cy = score_popups[i].origin_y - by;
				total = popup_triangular_sum(25);
				part = popup_triangular_sum(score_popups[i].step - 15);
				score_popups[i].x = (cx * (total - part) + target_x * part) / total;
				score_popups[i].y = (cy * (total - part) + target_y * part) / total;
				score_popups[i].step++;
			} else {
				score_popups[i].state = POPUP_STATE_CREDIT;
				score_popups[i].step = 0;
			}
			for (j = 5; j > 0; j--) {
				score_popups[i].history_x[j] = score_popups[i].history_x[j - 1];
				score_popups[i].history_y[j] = score_popups[i].history_y[j - 1];
			}
			score_popups[i].history_x[0] = score_popups[i].x;
			score_popups[i].history_y[0] = score_popups[i].y;
			break;
		case POPUP_STATE_CREDIT:
			health_pending[score_popups[i].player] -= score_popups[i].amount;
			score_popups[i].state = POPUP_STATE_FADE_OUT;
			score_popups[i].fade = 0;
			if (!popup_sound_played) {
				play_demo_sound_at_volume(13, ginfo.sound_volume * 5 / 4);
				popup_sound_played = 1;
			}
			start_player_score_flash(score_popups[i].color, score_popups[i].player, score_popups[i].amount);
			set_player_animation(score_popups[i].player, 13, 5);
			break;
		case POPUP_STATE_FADE_OUT:
			score_popups[i].fade += 2;
			if (score_popups[i].fade > 34) {
				score_popups[i].fade = 0;
				score_popups[i].state = POPUP_STATE_IDLE;
				score_popups[i].amount = 0;
			}
			break;
		}
	}
	popup_sound_played = 0;
	draw_score_popup_polygons(ot);
	draw_score_popup_trails(ot);
}

int popup_triangular_sum(int n)
{
	int sum = 0;
	for (; n > 0; n--)
		sum += n;
	return sum;
}

void draw_score_popup_polygons(GsOT *ot)
{
	int i = 0;
	struct SCORE_POPUP *q = score_popups;
	for (; i < 30; i++, q++) {
		if (q->state == POPUP_STATE_TRAVEL) {
			setXY4(&q->polygon,
				q->x - q->radius, q->y - q->radius,
				q->x + q->radius, q->y - q->radius,
				q->x - q->radius, q->y + q->radius,
				q->x + q->radius, q->y + q->radius);
		}
	}
	i = 0;
	q = score_popups;
	for (; i < 30; i++, q++)
		if (q->state == POPUP_STATE_TRAVEL)
			GsSortPoly(&q->polygon, ot, ot_limit);
}

void draw_score_popup_trails(GsOT *ot)
{
	int i = 0, j;
	struct SCORE_POPUP *q = score_popups;
	for (; i < 10; i++, q++) {
		if (q->state == POPUP_STATE_TRAVEL && q->trails != 1) {
			for (j = 1; j < q->trails; j++) {
				hud_trail_sprite.x = q->history_x[j * 2] - 16;
				hud_trail_sprite.y = q->history_y[j * 2] - 16;
				hud_trail_sprite.v = j * 32;
				shade_effect_sprite(&hud_trail_sprite, q->color, q->intensity - j * 32);
				GsSortFastSprite(&hud_trail_sprite, ot, ot_limit);
			}
		}
	}
}

/*
 * Score popup states: 0 inactive, 5 initialize, 1 countdown, 2 fly toward (0, -180), 3 add to pending score and release.
 * Play the arrival sound only when the pending score was zero.
 */
void update_and_draw_score_popups(GsOT *ot)
{
	int i, j;
	for (i = 0; i < 30; i++) {
		int dx, dy, bx, by, cx, cy;
		int total, part;
		if (!score_popups[i].state)
			continue;
		switch (score_popups[i].state) {
		case POPUP_STATE_INIT:
			score_popups[i].state = POPUP_STATE_FADE_IN;
			score_popups[i].trails = 3;
			score_popups[i].radius = (score_popups[i].amount << 6) + 0x555;
			if (score_popups[i].radius > 0x4000)
				score_popups[i].radius = 0x4000;
			if (score_popups[i].radius > 0x3000)
				score_popups[i].trails = 1;
			score_popups[i].radius = (unsigned int)(score_popups[i].radius * (setup_hud_scale << 4)) >> 24;
			score_popups[i].intensity = score_popups[i].amount / 4 + 160;
			if (score_popups[i].intensity > 255)
				score_popups[i].intensity = 255;
			shade_effect_primitive(&score_popups[i].polygon, score_popups[i].color, score_popups[i].intensity);
			break;
		case POPUP_STATE_FADE_IN:
			if (score_popups[i].fade == 0)
				score_popups[i].state = POPUP_STATE_TRAVEL;
			score_popups[i].fade--;
			break;
		case POPUP_STATE_TRAVEL:
			dx = score_popups[i].origin_x;
			dy = score_popups[i].origin_y + 180;
			if (score_popups[i].direction) {
				bx = dy / 5;
				by = -dx / 5;
			} else {
				bx = -dy / 5;
				by = dx / 5;
			}
			if (score_popups[i].step < 20) {
				cx = score_popups[i].origin_x - bx / 2;
				cy = score_popups[i].origin_y - by / 2;
				score_popups[i].x = cx + dx * rsin(score_popups[i].step * 4096 / 40) / 40960 + bx * rcos(score_popups[i].step * 4096 / 40) / 8192;
				score_popups[i].y = cy + dy * rsin(score_popups[i].step * 4096 / 40) / 40960 + by * rcos(score_popups[i].step * 4096 / 40) / 8192;
				score_popups[i].step++;
			} else if (score_popups[i].step < 45) {
				cx = score_popups[i].origin_x - bx;
				cy = score_popups[i].origin_y - by;
				total = popup_triangular_sum(25);
				part = popup_triangular_sum(score_popups[i].step - 20);
				score_popups[i].x = cx * (total - part) / total;
				score_popups[i].y = (cy * (total - part) - 180 * part) / total;
				score_popups[i].step++;
			} else {
				score_popups[i].state = POPUP_STATE_CREDIT;
				score_popups[i].step = 0;
			}
			for (j = 5; j > 0; j--) {
				score_popups[i].history_x[j] = score_popups[i].history_x[j - 1];
				score_popups[i].history_y[j] = score_popups[i].history_y[j - 1];
			}
			score_popups[i].history_x[0] = score_popups[i].x;
			score_popups[i].history_y[0] = score_popups[i].y;
			break;
		case POPUP_STATE_CREDIT:
			if (score_pending[0] == 0)
				start_demo_sound_loop_if_changed(12, ginfo.sound_volume / 3, 0, 0);
			score_pending[0] += score_popups[i].amount;
			score_popups[i].state = POPUP_STATE_IDLE;
			score_popups[i].fade = 0;
			score_popups[i].amount = 0;
			break;
		}
	}
	draw_score_popup_polygons(ot);
	draw_score_popup_trails(ot);
}
