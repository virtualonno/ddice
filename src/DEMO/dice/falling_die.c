#include "dd/dice.h"
#include "dd/sound.h"
#include "dd/player.h"
#include <sys/types.h>
#include <memory.h>
#include <rand.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/font.h"
#include "dd/resource.h"
#include "dd/demo.h"

/* Initialize a falling die at the supplied cell and orientation. An occupied cell leaves the board and die unchanged. */
void demo_spawn_recorded_die(int die, int x, int z, int code)
{
    if (board_squares[z][x].value == 0) {
        demo_dice_pool[die].orientation_code = code;
        board_squares[z][x].value = code;
        board_squares[z][x].dice = die;
        demo_dice_pool[die].state = DIE_STATE_FALLING;
        demo_dice_pool[die].coordinate.coord.t[1] = 1500;
        demo_dice_pool[die].timer = -50;
        demo_dice_pool[die].color = -1;
        demo_dice_pool[die].column = x;
        demo_dice_pool[die].row = z;
        demo_dice_pool[die].coordinate.coord.t[0] = demo_dice_pool[die].column * 1060 + 530;
        demo_dice_pool[die].coordinate.coord.t[2] = demo_dice_pool[die].row * 1060 + 530;
        demo_dice_pool[die].chain_extension_count = 0;
        demo_dice_pool[die].flash = 0;
        demo_dice_pool[die].object.attribute |= 0x50000000;
        resource_die_angles(code, &demo_dice_pool[die].rotation);
        demo_apply_rotation_to_coordinate(&demo_dice_pool[die].rotation, &demo_dice_pool[die].coordinate, DIE_STATE_STANDING);
        GsGetLws(demo_dice_pool[die].object.coord2, &demo_dice_pool[die].world,
                 &demo_dice_pool[die].screen);
        assign_die_to_visible_demo_players_at_cell(die, x, z);
        ginfo.dice_count++;
        start_falling_die_shadow_and_sound(die);
    }
}

/* Advance the delayed fall, play its sound at timer zero, and settle the die at board height after 120 frames. */
void update_falling_die_animation(int index)
{
    if (demo_dice_pool[index].timer >= 120) {
        demo_dice_pool[index].state = DIE_STATE_STANDING;
        demo_dice_pool[index].coordinate.coord.t[1] = 500;
        demo_apply_rotation_to_coordinate(&demo_dice_pool[index].rotation, &demo_dice_pool[index].coordinate, DIE_STATE_STANDING);
        GsGetLs(demo_dice_pool[index].object.coord2, &demo_dice_pool[index].screen);
    } else {
        if (demo_dice_pool[index].timer == 60) demo_dice_pool[index].object.attribute = 0;
        if (demo_dice_pool[index].timer > 0) demo_dice_pool[index].coordinate.coord.t[1] = 1500 - demo_dice_pool[index].timer * 1000 / 120;
        else if (demo_dice_pool[index].timer == 0) play_demo_sound_at_die(16, ginfo.sound_volume - 15, 0, index);
        demo_dice_pool[index].timer++;
    }
}

/* Elapsed-delay caps per ten trial stages at 8010d730; original name unknown. */
int trial_elapsed_limits[10] = {
    360, 280, 260, 220, 200, 180, 180, 180, 180, 180
};

/* Older trial-stage rules at 8010d758, 100 five-word records. */
int trial_rules[100][5] = {
    { 220, 220, 0, 20, 26 },
    { 240, 240, 0, 16, 22 },
    { 220, 160, 2, 18, 24 },
    { 220, 160, 3, 20, 30 },
    { 190, 120, 4, 20, 32 },
    { 220, 200, 0, 20, 24 },
    { 180, 160, 2, 20, 28 },
    { 160, 150, 2, 20, 32 },
    { 150, 130, 2, 20, 34 },
    { 180, 100, 4, 22, 38 },
    { 180, 180, 0, 20, 26 },
    { 150, 100, 2, 22, 34 },
    { 150, 100, 3, 22, 40 },
    { 150, 100, 4, 22, 38 },
    { 120, 80, 2, 24, 41 },
    { 170, 170, 0, 20, 26 },
    { 170, 100, 2, 20, 34 },
    { 140, 100, 2, 20, 41 },
    { 130, 90, 2, 20, 39 },
    { 160, 70, 4, 25, 42 },
    { 160, 160, 0, 20, 29 },
    { 140, 90, 2, 20, 36 },
    { 140, 90, 3, 20, 42 },
    { 140, 90, 4, 20, 40 },
    { 100, 70, 2, 28, 44 },
    { 150, 150, 0, 20, 30 },
    { 150, 110, 2, 25, 36 },
    { 140, 90, 2, 25, 43 },
    { 130, 80, 2, 25, 41 },
    { 150, 60, 4, 28, 45 },
    { 140, 140, 0, 20, 32 },
    { 130, 80, 2, 25, 36 },
    { 130, 80, 3, 25, 43 },
    { 130, 80, 4, 25, 41 },
    { 90, 60, 2, 28, 44 },
    { 130, 130, 0, 20, 34 },
    { 130, 100, 2, 25, 38 },
    { 120, 80, 2, 25, 45 },
    { 100, 70, 2, 25, 42 },
    { 130, 50, 4, 28, 45 },
    { 120, 120, 0, 20, 36 },
    { 120, 70, 2, 25, 39 },
    { 120, 70, 3, 25, 45 },
    { 120, 70, 4, 25, 43 },
    { 80, 50, 2, 30, 46 },
    { 110, 110, 0, 20, 38 },
    { 110, 80, 2, 25, 40 },
    { 100, 70, 2, 25, 46 },
    { 90, 60, 2, 25, 43 },
    { 120, 40, 4, 30, 47 },
    { 120, 120, 0, 25, 38 },
    { 120, 50, 2, 25, 42 },
    { 120, 50, 3, 25, 46 },
    { 120, 50, 4, 25, 44 },
    { 60, 40, 1, 30, 46 },
    { 120, 120, 0, 25, 38 },
    { 110, 90, 2, 25, 43 },
    { 100, 70, 2, 25, 46 },
    { 90, 60, 2, 25, 44 },
    { 120, 40, 4, 30, 46 },
    { 110, 110, 0, 25, 38 },
    { 110, 40, 2, 25, 44 },
    { 110, 40, 3, 25, 46 },
    { 110, 40, 4, 25, 44 },
    { 50, 40, 1, 30, 46 },
    { 110, 110, 0, 25, 38 },
    { 100, 70, 1, 25, 44 },
    { 90, 60, 1, 25, 46 },
    { 80, 50, 1, 25, 44 },
    { 120, 30, 4, 30, 46 },
    { 100, 100, 0, 25, 39 },
    { 100, 40, 2, 25, 44 },
    { 100, 40, 3, 25, 46 },
    { 100, 40, 4, 25, 44 },
    { 50, 30, 1, 30, 46 },
    { 100, 100, 0, 25, 39 },
    { 90, 60, 1, 25, 44 },
    { 80, 50, 1, 25, 46 },
    { 70, 40, 1, 25, 44 },
    { 110, 20, 4, 30, 46 },
    { 90, 90, 0, 25, 40 },
    { 90, 40, 2, 25, 44 },
    { 90, 40, 3, 25, 46 },
    { 90, 40, 4, 25, 44 },
    { 50, 20, 1, 30, 46 },
    { 90, 90, 0, 25, 40 },
    { 70, 50, 1, 25, 44 },
    { 60, 40, 1, 25, 46 },
    { 50, 30, 1, 25, 44 },
    { 120, 10, 4, 30, 46 },
    { 90, 90, 0, 25, 41 },
    { 90, 30, 2, 25, 43 },
    { 90, 30, 3, 25, 46 },
    { 90, 30, 4, 25, 44 },
    { 50, 20, 1, 25, 46 },
    { 80, 80, 0, 25, 42 },
    { 80, 50, 1, 25, 46 },
    { 60, 40, 1, 25, 45 },
    { 120, 10, 6, 34, 47 },
    { 120, 20, 1, 25, 46 },
};

int trial_delay = 360;
int trial_stage = 0;
int trial_elapsed = 0;
int trial_warning = 0;

/* Draw the trial spawn rules alongside the current stage, timing and board occupancy counters. */
void demo_draw_trial_spawn_diagnostics(GsOT *ot)
{
    draw_scaled_hud_digits_to_ot(190, -140, trial_stage, 2, ot, 6, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(255, -140,
        (players[0].mode_counters[0] - players[0].mode_counters[1]) +
        (players[1].mode_counters[0] - players[1].mode_counters[1]),
        5, ot, 0, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(190, -120, trial_rules[trial_stage][0], 3, ot, 1, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(190, -100, trial_delay, 3, ot, 0, 4096 * 2 / 3);
    if (trial_elapsed >= 0)
        draw_scaled_hud_digits_to_ot(240, -100, trial_elapsed, 3, ot, 6, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(190, -80, trial_rules[trial_stage][1], 3, ot, 1, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(240, -80, trial_rules[trial_stage][2], 1, ot, 2, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(290, -120, trial_rules[trial_stage][3], 2, ot, 1, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(290, -100, ginfo.dice_count, 2, ot, 0, 4096 * 2 / 3);
    draw_scaled_hud_digits_to_ot(290, -80, trial_rules[trial_stage][4], 2, ot, 1, 4096 * 2 / 3);
}

/* Trial-mode spawn callback for one die slot.  Switches the music to the
 * warning track near board capacity (after 30 s in kind-1 configs) and back,
 * lets recorded demo spawns run first, restarts the trial near the timed
 * mark, then drops a die under a player or on a random free cell once the
 * stage's delay has elapsed, tightening the delay as the board fills.
 * Returns 0 when the chosen cell is unusable. */
int demo_update_trial_spawn(int die)
{
    int x, z, kind;
    int d;
    if (ginfo.dice_count >= player_config->object_count - 5) {
        if (trial_warning == 0 && ginfo.cd_status != 0 &&
            (player_config->kind != 1 || ginfo.frame >= 1801)) {
            trial_warning = 1;
            cd_play(7);
        }
    } else {
        if (!(player_config->object_count - 9 < ginfo.dice_count) && ginfo.cd_status != 0 &&
            trial_warning != 0 && (player_config->kind != 1 || ginfo.frame >= 1801)) {
            trial_warning = 0;
            cd_play(ginfo.cd_status);
        }
    }
    if (demo_play_spawn(die))
        return 1;
    if (ginfo.level < 2) {
        d = player_config->mode * 3600 - ginfo.frame;
        if (d >= 0) {
            if (d < 600)
                goto do_init;
        } else {
            d = -d;
            if (d < 600)
                goto do_init;
        }
        goto players;
do_init:
        if ((players[0].active == 0 || players[0].ridden_die_index >= 0) && (players[1].active == 0 || players[1].ridden_die_index >= 0)) {
            trial_elapsed = 0;
            trial_stage = 0;
            trial_warning = 0;
            trial_delay = trial_elapsed_limits[0];
            return 1;
        }
    }
players:
    if (demo_ground_player_surrounded_by_idle_dice(0)) {
        demo_spawn_recorded_die(die, players[0].column, players[0].row, random_resource_orientation(-1));
        return 1;
    }
    if (demo_ground_player_surrounded_by_idle_dice(1)) {
        demo_spawn_recorded_die(die, players[1].column, players[1].row, random_resource_orientation(-1));
        return 1;
    }
    if (trial_stage != ginfo.level) {
        trial_stage = ginfo.level;
        trial_delay = trial_rules[trial_stage][0];
        if (!(players[0].active && players[0].ridden_die_index < 0) && !(players[1].active && players[1].ridden_die_index < 0))
            trial_elapsed = -120;
        else
            trial_elapsed = 0;
        return 1;
    }
    if (!(ginfo.dice_count < trial_rules[trial_stage][3] && (ginfo.frame & 1))) {
        if (ginfo.dice_count >= trial_rules[trial_stage][4] && trial_elapsed_limits[trial_stage / 10] > trial_elapsed) {
            trial_elapsed++;
            return 1;
        }
        if (trial_delay > trial_elapsed) {
            trial_elapsed++;
            return 1;
        }
    }
    x = rand() % player_config->width;
    z = rand() % player_config->depth;
    if (board_squares[z][x].value)
        return 0;
    if (ginfo.dice_count >= player_config->object_count - 5) {
        if (demo_count_dice_by_state_and_mark(-1, 0) != 0 && trial_stage < 50)
            return 0;
        kind = 37;
    } else if (ginfo.dice_count >= player_config->object_count / 2) {
        if (any_visible_demo_player_blocks_die_placement(x, z, 1) != 0)
            return 0;
        kind = 25;
    } else {
        if (any_visible_demo_player_blocks_die_placement(x, z, 2) != 0)
            return 0;
        kind = -2;
    }
    demo_spawn_recorded_die(die, x, z, random_resource_orientation(kind));
    if (ginfo.dice_count > trial_rules[trial_stage][3]) {
        if (ginfo.dice_count < trial_rules[trial_stage][4])
            trial_delay -= trial_rules[trial_stage][2];
        trial_elapsed = 0;
    }
    limitRange(trial_delay, trial_rules[trial_stage][1], trial_rules[trial_stage][0]);
    return 1;
}

/* Process recorded and timed trial spawns, restricting new drops to eligible player cells once 40 dice are present. */
int demo_update_capped_trial_spawn(int die)
{
    int x, z, kind;
    if (demo_play_spawn(die))
        return 1;
    if (ginfo.frame == player_config->mode * 3600) {
        trial_elapsed = 0;
        trial_stage = 0;
        trial_warning = 0;
        trial_delay = trial_rules[0][0];
        return 1;
    }
    if (demo_ground_player_surrounded_by_idle_dice(0)) {
        demo_spawn_recorded_die(die, players[0].column, players[0].row, random_resource_orientation(-1));
        return 1;
    }
    if (demo_ground_player_surrounded_by_idle_dice(1)) {
        demo_spawn_recorded_die(die, players[1].column, players[1].row, random_resource_orientation(-1));
        return 1;
    }
    if (ginfo.dice_count >= 40) {
        if (demo_count_dice_in_state(-1))
            return 0;
        if (players[0].active && players[0].ridden_die_index < 0) {
            demo_spawn_recorded_die(die, players[0].column, players[0].row, random_resource_orientation(-1));
            return 1;
        }
        if (players[1].active && players[1].ridden_die_index <= 0) {
            demo_spawn_recorded_die(die, players[1].column, players[1].row, random_resource_orientation(-1));
            return 1;
        }
        return 0;
    }
    if (!(ginfo.dice_count < trial_rules[trial_stage][3] && (ginfo.frame & 1))) {
        if (ginfo.dice_count >= trial_rules[trial_stage][4] && trial_elapsed < 360) {
            trial_elapsed++;
            return 1;
        }
        if (trial_delay > trial_elapsed) {
            trial_elapsed++;
            return 1;
        }
    }
    x = rand() % player_config->width;
    z = rand() % player_config->depth;
    if (board_squares[z][x].value)
        return 0;
    if (ginfo.dice_count >= player_config->object_count - 5) {
        if (demo_count_dice_by_state_and_mark(-1, 0) && trial_stage < 50)
            return 0;
        kind = 37;
    } else if (ginfo.dice_count >= player_config->object_count / 2) {
        if (any_visible_demo_player_blocks_die_placement(x, z, 1))
            return 0;
        kind = 25;
    } else {
        if (any_visible_demo_player_blocks_die_placement(x, z, 2))
            return 0;
        kind = -2;
    }
    demo_spawn_recorded_die(die, x, z, random_resource_orientation(kind));
    if (ginfo.dice_count > trial_rules[trial_stage][3])
        trial_elapsed = 0;
    limitRange(trial_delay, trial_rules[trial_stage][1], trial_rules[trial_stage][0]);
    return 1;
}

/* Prioritize drops under eligible players; otherwise attempt a fixed spawn every 90 frames while capacity permits. */
int demo_update_periodic_fixed_spawn(int die)
{
    int x, z;
    if (demo_ground_player_surrounded_by_idle_dice(0)) {
        demo_spawn_recorded_die(die, players[0].column, players[0].row, random_resource_orientation(-1));
        return 1;
    }
    if (demo_ground_player_surrounded_by_idle_dice(1)) {
        demo_spawn_recorded_die(die, players[1].column, players[1].row, random_resource_orientation(-1));
        return 1;
    }
    if (ginfo.dice_count >= player_config->object_count - 2) {
        if (demo_count_dice_in_state(-1))
            return 0;
        if (players[0].active && players[0].ridden_die_index < 0) {
            demo_spawn_recorded_die(die, players[0].column, players[0].row, random_resource_orientation(-1));
            return 1;
        }
        if (players[1].active && players[1].ridden_die_index <= 0) {
            demo_spawn_recorded_die(die, players[1].column, players[1].row, random_resource_orientation(-1));
            return 1;
        }
        return 0;
    }
    if (ginfo.frame % 90 <= 0) {
        x = rand() % player_config->width;
        z = rand() % player_config->depth;
        if (board_squares[z][x].value)
            return 0;
        if (any_visible_demo_player_blocks_die_placement(x, z, 2))
            return 0;
        if (any_visible_demo_player_at_cell(x, z))
            return 0;
        demo_spawn_fixed(die);
    } else
        return 0;
    return 1;
}

/* Run alternate spawn playback for this slot and report success regardless of the playback result. */
int demo_update_alternate_spawn(int die)
{
    demo_play_alternate_spawn(die);
    return 1;
}

/* Report a successful spawn update without modifying the die or board. */
int demo_noop_spawn_update(int die)
{
    return 1;
}
