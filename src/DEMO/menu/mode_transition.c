/* Consecutive matched drawing helpers; enclosing original TU remains open. */
#include "dd/hud.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libetc.h>
#include "dd/state.h"
#include "dd/font.h"
#include "dd/effects.h"

void present_transition_frame_with_black_clear(GsOT *ot)
{
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsSortClear(0, 0, 0, ot);
	GsDrawOt(ot);
}

void present_transition_frame_with_periodic_clear(GsOT *ot, int frame)
{
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	if (frame % 5 == 0)
		GsSortClear(0, 0, 0, ot);
	GsDrawOt(ot);
}

/* Mode title card: clears the menu state, names the chosen mode and frames
   the screen with border tiles. */
void draw_mode_title_card(short mode, GsOT *ot)
{
	char labels[6][16] = {"TRIAL", "BATTLE", "WARS", "PUZZLE", "MANUAL", "OPTION"};
	int x, y;
	int r = 100, g = 160, b = 160;
	game_menu_active = JOIN_NEW_MATCH;
	previous_active_player = 255;
	demo_draw_scaled_effect_square(224, -115, 3276, 128, ot);
	draw_scaled_palette_text_at_ot_first(-20, 140, labels[mode], 0x2000, 0, ot, 4);
	draw_hud_icon_frame(-64, 96, 3, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(288, 96, 4, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(-64, 176, 7, 0x1000, r, g, b, ot);
	for (x = -32; x < 288; x += 32)
		draw_hud_icon_frame(x, 96, 1, 0x1000, r, g, b, ot);
	for (y = 128; y < 176; y += 32)
		draw_hud_icon_frame(-64, y, 5, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(160, -176, 3, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(288, -64, 8, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(160, -64, 7, 0x1000, r, g, b, ot);
	for (x = 176; x < 288; x += 32)
		draw_hud_icon_frame(x, -64, 2, 0x1000, r, g, b, ot);
	for (y = -160; y < -64; y += 32)
		draw_hud_icon_frame(160, y, 5, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(0, -176, 0, 0x1000, r, g, b, ot);
	for (x = -256; x < 288; x += 32) {
		draw_hud_icon_frame(x, -176, 1, 0x1000, r, g, b, ot);
		draw_hud_icon_frame(x, 176, 2, 0x1000, r, g, b, ot);
	}
	for (y = -144; y < 176; y += 32) {
		draw_hud_icon_frame(-288, y, 5, 0x1000, r, g, b, ot);
		draw_hud_icon_frame(288, y, 6, 0x1000, r, g, b, ot);
	}
	draw_hud_icon_frame(-288, -176, 3, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(288, -176, 4, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(-288, 176, 7, 0x1000, r, g, b, ot);
	draw_hud_icon_frame(288, 176, 8, 0x1000, r, g, b, ot);
}
