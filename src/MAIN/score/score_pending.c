/* Apply pending score/health changes and queue the shared popup sprite. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/game_state.h"
#include "dd/state.h"

GsSPRITE hud_trail_sprite;
struct SCORE_POPUP score_popups[30];

void apply_pending_scores_and_stop_finished_score_sound(void)
{
	int i;
	if (score_pending[0] <= 0)
		stop_demo_sound_loop(0);
	if (!(ginfo.frame & 1)) {
		for (i = 0; i < player_config->player_count; i++) {
			if (score_pending[i] != 0) {
				if (score_pending[i] > 0) {
					players[i].score += 1 + score_pending[i] / 100;
					score_pending[i] -= 1 + score_pending[i] / 100;
					if (players[i].score > 999999)
						players[i].score = 999999;
				} else {
					players[i].score--;
					score_pending[i]++;
					if (players[i].score < 0)
						players[i].score = 0;
				}
			}
		}
	}
}

void add_popup_amounts_to_player_zero_pending_score(void)
{
	int i;
	for (i = 0; i < 30; i++)
		if (score_popups[i].state == POPUP_STATE_FADE_IN || score_popups[i].state == POPUP_STATE_TRAVEL || score_popups[i].state == POPUP_STATE_INIT)
			score_pending[0] += score_popups[i].amount;
}

void apply_pending_health_and_handle_player_depletion(void)
{
	int i;
	if (ginfo.frame % 4 >= 3) {
		for (i = 0; i < player_config->player_count; i++) {
			if (health_pending[i] != 0) {
				if (players[i].active > 0 && health_pending[i] < 0) {
					players[i].active--;
					health_pending[i]++;
					set_player_marker(i, 1);
					if (players[i].active <= 0)
						eliminate_player(i);
				} else if (ginfo.frame / 16 * 16 == ginfo.frame - 3 && players[i].active > 0 && health_pending[i] > 0) {
					players[i].active++;
					health_pending[i]--;
					set_player_marker(i, 1);
					if (players[i].active > 99)
						players[i].active = 99;
				}
			}
		}
		update_leading_player_notice();
	}
}

void submit_hud_trail_sprite_for_player(int scale_arg, int angle, GsOT *ot, int player_arg,
                                        int digit)
{
    short scale = scale_arg;
    short player = player_arg;
	hud_trail_sprite.x = setup_panel_positions[player].x;
	hud_trail_sprite.y = setup_panel_positions[player].y;
	hud_trail_sprite.v = digit * 32;
	hud_trail_sprite.scalex = scale;
	hud_trail_sprite.scaley = scale;
	hud_trail_sprite.rotate = angle;
	shade_effect_sprite(&hud_trail_sprite, player, 128);
	GsSortSprite(&hud_trail_sprite, ot, ot_limit);
}

void submit_hud_trail_sprite_at_position(int x_arg, int y_arg, int scale_arg, int angle, GsOT *ot,
                                         int color_arg, int digit)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short color = color_arg;
	hud_trail_sprite.x = x;
	hud_trail_sprite.y = y;
	hud_trail_sprite.scalex = scale;
	hud_trail_sprite.scaley = scale;
	hud_trail_sprite.rotate = angle;
	hud_trail_sprite.v = digit * 32;
	shade_effect_sprite(&hud_trail_sprite, color, 128);
	GsSortSprite(&hud_trail_sprite, ot, ot_limit);
}
