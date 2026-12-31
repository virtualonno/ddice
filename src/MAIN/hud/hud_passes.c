#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
/* Mode-specific HUD passes, with the earlier shadow pass inlined. */
#include "dd/game_state.h"
#include "dd/state.h"

/* Draw active die light columns and advance their countdowns twice as fast in mode 2. */
static inline void draw_die_shadows(GsOT *ot)
{
    int i;
    struct SETUP_SHADOW *p = setup_shadows;
    for (i = 0; i < player_config->object_count; i++, p++) {
        int ticks = p->timer;
        if (ticks >= 0) {
            if (ticks < 30) {
                if (ticks >= 21) draw_die_light_column(i, ot, 1);
                else if (ticks > 0) draw_die_light_column(i, ot, 0);
            }
            (p->timer)--;
            if (ginfo.mode == GAME_MODE_WARS) (p->timer)--;
        }
    }
}

/* Draw the score HUD and effects, updating delayed sounds instead of floating scores for setup kind 2. */
void draw_score_hud_pass(GsOT *ot)
{
    project_player_origins_to_screen();
    draw_die_shadows(ot);
    update_and_sort_setup_spark_quads(ot);
    if (player_config->kind != 2) {
        update_and_draw_message_particles(ot);
        update_and_draw_die_clear_effects(ot);
        draw_and_advance_floating_scores(ot);
    } else update_delayed_sounds();
    update_and_draw_score_popups(ot);
    apply_pending_scores_and_stop_finished_score_sound();
    draw_and_update_exhibition_message(ot);
    scroll_gauge_front_text_and_play_sound_cues(ot);
    draw_and_update_chain_counter(ot);
}

/* Draw the reduced HUD used by the mode with no die update callback. */
void draw_minimal_hud_pass(GsOT *ot)
{
    project_player_origins_to_screen();
    draw_die_shadows(ot);
    update_and_draw_message_particles(ot);
    scroll_gauge_front_text_and_play_sound_cues(ot);
}

int draw_battle_hud_effects_pass(GsOT *ot)
{
    project_player_origins_to_screen();
    animate_player_slot_messages(ot);
    draw_and_advance_hud_alerts(ot);
    draw_hud_slot_dice(ot);
    draw_and_update_player_check_message(ot);
    draw_die_shadows(ot);
    update_and_draw_message_particles(ot);
    update_and_sort_setup_spark_quads(ot);
    update_and_draw_die_clear_effects(ot);
    if (ginfo.frame % 20 == 1 &&
        (players[0].alert == 1 || players[1].alert == 1))
        play_demo_sound_at_volume(22, ginfo.sound_volume * 2 / 3);
}

/* Draw the full puzzle HUD, including timed die shadows and player notices. */
void draw_puzzle_hud_pass(GsOT *ot)
{
    project_player_origins_to_screen();
    draw_die_shadows(ot);
    update_and_draw_die_clear_effects(ot);
    draw_and_advance_front_digits(ot);
    update_and_draw_player_health_popups(ot);
    draw_and_update_score_flashes(ot);
    apply_pending_health_and_handle_player_depletion();
    draw_leading_player_notice(ot);
}

/* Draw puzzle digits and effects without advancing shadow timers or displaying player notices. */
void draw_puzzle_hud_effects(GsOT *ot)
{
    project_player_origins_to_screen();
    update_and_draw_die_clear_effects(ot);
    draw_and_advance_front_digits(ot);
    update_and_draw_player_health_popups(ot);
    draw_and_update_score_flashes(ot);
    apply_pending_health_and_handle_player_depletion();
}
