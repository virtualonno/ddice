#include "dd/dice.h"
#include "dd/demo.h"
#include "dd/config.h"
#include "dd/state.h"
#include <stdlib.h>
#include "../fragments/trial_rules.inc"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/resource.h"

/* Trial delay, stage, elapsed delay, and near-capacity music state. */
int trial_delay = 360;
int trial_stage = 0;
int trial_elapsed = 0;
int trial_warning = 0;

/* Draw the current trial stage, spawn timing, occupancy, and rule thresholds in the ordering table. */
void draw_trial_spawn_statistics(GsOT *ot)
{
    draw_scaled_number(190, -140, trial_stage, 2, ot, 6, 4096 * 2 / 3);
    draw_scaled_number(255, -140,
        (players[0].mode_counters[0] - players[0].mode_counters[1]) +
        (players[1].mode_counters[0] - players[1].mode_counters[1]),
        5, ot, 0, 4096 * 2 / 3);
    draw_scaled_number(190, -120, trial_rules[trial_stage][0], 3, ot, 1, 4096 * 2 / 3);
    draw_scaled_number(190, -100, trial_delay, 3, ot, 0, 4096 * 2 / 3);
    if (trial_elapsed >= 0)
        draw_scaled_number(240, -100, trial_elapsed, 3, ot, 6, 4096 * 2 / 3);
    draw_scaled_number(190, -80, trial_rules[trial_stage][1], 3, ot, 1, 4096 * 2 / 3);
    draw_scaled_number(240, -80, trial_rules[trial_stage][2], 1, ot, 2, 4096 * 2 / 3);
    draw_scaled_number(290, -120, trial_rules[trial_stage][3], 2, ot, 1, 4096 * 2 / 3);
    draw_scaled_number(290, -100, ginfo.dice_count, 2, ot, 0, 4096 * 2 / 3);
    draw_scaled_number(290, -80, trial_rules[trial_stage][4], 2, ot, 1, 4096 * 2 / 3);
}

int update_trial_die_spawn_and_warning_music(int die)
{
    int x, z, kind;
    int d;
    if (ginfo.dice_count >= player_config->object_count - 5) {
        if (trial_warning == 0 && ginfo.cd_status != 0 && ginfo.dice_count - count_dice_in_state(-1) >= player_config->object_count - 5) {
            trial_warning = 1;
            cd_play(7);
        }
    } else {
        if (trial_warning != 0 && !(player_config->object_count - 9 < ginfo.dice_count) && ginfo.cd_status != 0) {
            trial_warning = 0;
            cd_play(ginfo.cd_status);
        }
    }
#if DD_PAL_ATTRACT
    if (demo_replay_kind == 1) {
        demo_play_spawn(die);
        return 1;
    }
#endif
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
            trial_delay = trial_group_delays[0];
            return 1;
        }
    }
players:
    if (is_ground_player_enclosed_by_idle_dice(0)) {
        if (place_die_with_orientation(die, players[0].column, players[0].row, random_resource_orientation(-1)))
            return 1;
    }
    if (is_ground_player_enclosed_by_idle_dice(1)) {
        if (place_die_with_orientation(die, players[1].column, players[1].row, random_resource_orientation(-1)))
            return 1;
    }
    if (trial_stage != ginfo.level) {
        trial_stage = ginfo.level;
        trial_delay = trial_rules[trial_stage][0];
        /* On a stage change the elapsed count restarts at 0 when an active player has no entity, else at -120. */
        if (!(players[0].active && players[0].ridden_die_index < 0) && !(players[1].active && players[1].ridden_die_index < 0))
            trial_elapsed = -120;
        else
            trial_elapsed = 0;
        return 1;
    }
    if (!(ginfo.dice_count < trial_rules[trial_stage][3] && (ginfo.frame & 15) == 0)) {
        if (ginfo.dice_count >= trial_rules[trial_stage][4] && trial_group_delays[trial_stage / 10] > trial_elapsed) {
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
        if (count_dice_in_state_by_mark(-1, 0) != 0 && trial_stage < 50)
            return 0;
        kind = 37;
    } else if (ginfo.dice_count >= player_config->object_count / 2) {
        if (ginfo.dice_count < player_config->object_count - 10) {
            if (cell_has_ground_player_or_nearby_rider(x, z, 1) != 0)
                return 0;
        }
        kind = 25;
    } else {
        if (cell_has_ground_player_or_nearby_rider(x, z, 2) != 0)
            return 0;
        kind = -2;
    }
    place_die_with_orientation(die, x, z, random_resource_orientation(kind));
    if (ginfo.dice_count > trial_rules[trial_stage][3] && ginfo.dice_count < trial_rules[trial_stage][4])
        trial_delay -= trial_rules[trial_stage][2];
    trial_elapsed = 0;
    limitRange(trial_delay, trial_rules[trial_stage][1], trial_rules[trial_stage][0]);
    return 1;
}

/* Apply trial spawn timing and stop ordinary random placement at forty dice, retaining ground-player rescue attempts. */
int update_trial_die_spawn_with_forty_die_limit(int die)
{
    int x,z,kind;
    if (ginfo.frame == player_config->mode * 3600) {
        trial_elapsed = 0; trial_stage = 0; trial_warning = 0;
        trial_delay = trial_rules[0][0];
        return 1;
    }
#if DD_PAL_ATTRACT
    if (demo_replay_kind == 1) {
        demo_play_spawn(die);
        return 1;
    }
#endif
    if (is_ground_player_enclosed_by_idle_dice(0))
        if (place_die_with_orientation(die,players[0].column,players[0].row,random_resource_orientation(-1))) return 1;
    if (is_ground_player_enclosed_by_idle_dice(1))
        if (place_die_with_orientation(die,players[1].column,players[1].row,random_resource_orientation(-1))) return 1;
    if (ginfo.dice_count >= 40) {
        if (count_dice_in_state(-1)) return 0;
        if (players[0].active && players[0].ridden_die_index < 0)
            if (place_die_with_orientation(die,players[0].column,players[0].row,random_resource_orientation(-1))) return 1;
        if (players[1].active && players[1].ridden_die_index < 0)
            if (place_die_with_orientation(die,players[1].column,players[1].row,random_resource_orientation(-1))) return 1;
        return 0;
    }
    if (!(ginfo.dice_count < trial_rules[trial_stage][3] && (ginfo.frame & 15) == 0)) {
        if (ginfo.dice_count >= trial_rules[trial_stage][4] && trial_elapsed < 360) {trial_elapsed++; return 1;}
        if (trial_delay > trial_elapsed) {trial_elapsed++; return 1;}
    }
    x = rand() % player_config->width;
    z = rand() % player_config->depth;
    if (board_squares[z][x].value) return 0;
    if (ginfo.dice_count >= player_config->object_count - 5) {
        if (count_dice_in_state_by_mark(-1,0) && trial_stage < 50) return 0;
        kind = 37;
    } else if (ginfo.dice_count >= player_config->object_count / 2) {
        if (cell_has_ground_player_or_nearby_rider(x,z,1)) return 0;
        kind = 25;
    } else {
        if (cell_has_ground_player_or_nearby_rider(x,z,2)) return 0;
        kind = -2;
    }
    place_die_with_orientation(die,x,z,random_resource_orientation(kind));
    trial_elapsed = 0;
    limitRange(trial_delay,trial_rules[trial_stage][1],trial_rules[trial_stage][0]);
    return 1;
}

/* Attempt random placement every ninety frames, reserving the last two slots for ground players. */
int update_fixed_interval_die_spawn(int die)
{
    int x, z;
#if DD_PAL_ATTRACT
    if (demo_replay_kind == 1) {
        demo_spawn_fixed(die);
        return 1;
    }
#endif
    if (is_ground_player_enclosed_by_idle_dice(0))
        if (place_die_with_orientation(die, players[0].column, players[0].row, random_resource_orientation(-1))) return 1;
    if (is_ground_player_enclosed_by_idle_dice(1))
        if (place_die_with_orientation(die, players[1].column, players[1].row, random_resource_orientation(-1))) return 1;
    if (ginfo.dice_count >= player_config->object_count - 2) {
        if (count_dice_in_state(-1)) return 0;
        if (players[0].active && players[0].ridden_die_index < 0)
            if (place_die_with_orientation(die, players[0].column, players[0].row, random_resource_orientation(-1))) return 1;
        if (players[1].active && players[1].ridden_die_index < 0)
            if (place_die_with_orientation(die, players[1].column, players[1].row, random_resource_orientation(-1))) return 1;
        return 0;
    }
    if (ginfo.frame % 90 <= 0) {
        x = rand() % player_config->width;
        z = rand() % player_config->depth;
        if (board_squares[z][x].value) return 0;
        if (cell_has_ground_player_or_nearby_rider(x, z, 2)) return 0;
        if (any_active_player_blocks_cell(x, z)) return 0;
        place_die_with_orientation(die, x, z, random_resource_orientation(0));
    } else return 0;
    return 1;
}

int update_multiplayer_interior_die_spawn(int die)
{
    int i, count, x, z;
#if DD_PAL_ATTRACT
    if (demo_replay_kind == 1) {
        demo_play_alternate_spawn(die);
        return 1;
    }
#endif
    i = die % player_config->player_count;
    if (is_ground_player_enclosed_by_idle_dice(i))
        if (place_die_with_orientation(die, players[i].column, players[i].row, random_resource_orientation(-1))) return 1;
    count = 0;
    x = rand() % (player_config->width - 2) + 1;
    z = rand() % (player_config->depth - 2) + 1;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].active && players[i].ridden_die_index < 0) count++;
    if (ginfo.dice_count >= player_config->object_count - count) {
        if (count_dice_in_state(-1)) return 0;
        if (count == 0) return 0;
        i = rand() % player_config->player_count;
        if (!players[i].active || players[i].ridden_die_index >= 0) return 0;
        x = players[i].column;
        z = players[i].row;
        /* The near-full arm spawns on its own; its separate return 0 keeps the
           open-board cell check's return 0 a copy of its own after jump2's
           cross-jumping (a beq over j, not one bne to the epilogue). */
        if (!board_squares[z][x].value) {
            place_die_with_orientation(die, x, z, random_resource_orientation(25));
            return 1;
        }
        return 0;
    }
    if (board_squares[z][x].value) return 0;
    if (!(ginfo.frame % 12 == 0 && has_no_adjacent_dice(x, z) && !cell_has_ground_player_or_nearby_rider(x, z, 2) && !any_active_player_blocks_cell(x, z))
        && ginfo.frame % 120 != 0) return 0;
    place_die_with_orientation(die, x, z, random_resource_orientation(25));
    return 1;
}
