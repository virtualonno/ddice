/* Consecutive text-popup and particle display helpers. */
#include "dd/font.h"
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/game_state.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../fragments/player_check.inc"
#include "dd/state.h"
#include "dd/menus.h"
#include "dd/sound.h"


void start_die_spark_particle(int die, int phase)
{
    setup_spark_particles[die].timer = 13;
    setup_spark_particles[die].phase = phase + rand() % 3;
}

void start_front_text_popup(int x, int player)
{
    gauge_front.x = 320;
    gauge_front.y = x;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = player;
}

void show_level_up_popup(int level_arg)
{
    short level = level_arg;
    play_stereo_sound_effect_with_pitch(14, ginfo.sound_volume, ginfo.sound_volume, 0);
#if DD_HAS_MIDPOINT_TEXT
    sprintf(gauge_front.text, popup_number_format, menu_text[50], level);
#else
    sprintf(gauge_front.text, "LEVEL %d", level);
#endif
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = 1;
}

void show_stage_title_popup(int stage_arg)
{
    short stage = stage_arg;
    if (ginfo.stage > 0) {
#if DD_HAS_MIDPOINT_TEXT
        sprintf(gauge_front.text, popup_number_format, menu_text[83], stage);
#else
        sprintf(gauge_front.text, "STAGE %d", stage);
#endif
    } else
        sprintf(gauge_front.text, MENU_CAPTION(109, "RANDOM STAGE"));
    gauge_front.x = 320;
    gauge_front.y = 0;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = 5;
    gauge_front.player = 0;
}

#if !DD_HAS_PAUSE_MENU_TEXT
const char setup_player_check_format[] = "%dP CHECK";
#endif

void show_player_check_popup_with_sound(short player)
{
    format_player_check(player);
    gauge_front.x = -182;
    gauge_front.y = -110;
    gauge_front.ticks = 120;
    gauge_front.length = strlen(gauge_front.text);
    gauge_front.kind = player;
    play_demo_sound_at_player(52, ginfo.sound_volume, 99, player);
}

void show_exhibition_popup_with_sounds(int player_arg)
{
    short player = player_arg;
    sprintf(setup_gauge_back.text, MENU_CAPTION(DD_PAL_ATTRACT ? 70 : 156, "EXHIBITION"));
    setup_gauge_back.x = -234;
    setup_gauge_back.y = -84;
    setup_gauge_back.ticks = 180;
    setup_gauge_back.length = strlen(setup_gauge_back.text);
    setup_gauge_back.kind = player;
    play_demo_sound_at_player(48, ginfo.sound_volume, 99, player);
    play_demo_sound_at_player(2, ginfo.sound_volume, 0, player);
}


void show_chain_count_panel(int value, int player)
{
    if (value >= 1000) value = 999;
    hud_panel_state.value = value;
    hud_panel_state.ticks = 480;
    hud_panel_state.player = player;
}
