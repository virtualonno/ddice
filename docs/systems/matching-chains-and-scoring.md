# Connected-component matching, chains, and scoring

A die does not clear because another die has the same face somewhere on the board. The landing cell starts a four-neighbor recursive flood fill, with signed `CELL.value` markers preserving the visited set. Face 1 is a separate adjacency-triggered sweep. Only after the group has passed its cardinality test does the game start sinks, synchronize chain numbers, dispatch score or damage, and update mode records.

## The match transaction

`resolve_dice_group_match(player, x, y)` reads `group = board_squares[y][x].value / 1000`. Group 1 first calls `any_adjacent_cell_matches_die_state(x, y, -1)`; without an adjacent sinking die there is no Happy One clear. For groups 2 through 6 it calls `mark_and_count_connected_dice(x, y, 1, group)`. A count below `group` is a no-match, but the visited values are still normalized before return.

`mark_and_count_connected_dice()` is deliberately recursive and uses the board as its mark array. It returns `count - 1` immediately when the cell is already negative, or when its die is `state == -2` and has the half-transparent attribute `0x40000000`. Otherwise it negates `CELL.value`, then visits up, down, left, and right only when the neighbor's thousands digit equals `group`. The negative marker is therefore both “visited” and “eligible for activation”; it does not mean the die has already been removed. `normalize_board_cell_values()` restores every negative value after the result-specific work.

The successful branch calls `activate_marked_dice_and_announce_chain()`. That routine scans the active die pool backward, starts or extends every marked die, emits distance-based spark delays, finds the largest existing `chain_extension_count`, and assigns that chain to all marked dice outside Puzzle mode. It writes `players[player].combo`, updates `best_chain`, chooses the chain voice sequence, and in Trial shows the chain panel. The return value is the number of marked dice whose sink activation had an immediate effect.

## Happy One

`clear_eligible_ones_and_announce()` is not a component flood fill. `dice_cleanup.c` scans the pool for face-1 dice that are standing or opaque-rising, excludes the triggering player's own ridden die, and uses `reserve_player_face_slot()`/`find_player_face_slot()` only where the active mode has face slots. It clears the eligible ones through the same die removal/sink machinery, and the caller starts `start_die_digit_effect()` when at least one was swept. In Wars, the sweep stops when the target's mode counter reaches the active-player health cap; the sweep is therefore not “all face ones regardless of mode”. The trigger is the existence of an adjacent die in `state == -1`, not adjacency to any negative cell marker.

The exclusion matters: a player's own face-1 die is not swept merely because it is next to the sinking trigger. The other player can lose eligible ones, and Battle's face-slot pairing can zero the opponent's matched slot after the claim is reserved.

## Sink lifecycle and chain refill

`start_or_extend_die_sink()` handles a standing or rising die. A standing die changes to `state = -1`, initializes `timer = 8 * VIDEO_HZ`, and begins its clear effect. At `timer == 4 * VIDEO_HZ`, it sets `0x40000000`, making the die half-transparent; after that point `set_die_ambient_by_index()` and `update_flattened_die_screen_matrix()` use the translucent path. The Y coordinate is `1500 - timer * 1000 / (8 * VIDEO_HZ)`. `remove_die_from_board_with_sound_cleanup()` removes the board contribution, detaches riders, stops tracked audio, and returns the pool slot to the inactive state.

A repeat activation of a sinking die resets or extends the countdown. `chain_extension_count` increments up to 999 and the timer gains 50 frames in NTSC or 42 in PAL, clamped to `8 * VIDEO_HZ`. This is a refill of the existing sink, not a second die. A rising die promoted directly into a match receives the four-times promotion used by `start_or_extend_die_sink()` before its normal sink countdown. Render matrix updates for sinking dice are staggered by `ginfo.frame % 5 == die_index % 5`; the five-frame phase is an actual workload partition, not a visual-only random delay.

```timing
v1
title "Sinking die and chain timing"
unit "frames"
lane NTSC_60Hz
lane PAL_50Hz
lane Stagger_Mod5
span NTSC_60Hz range=0..480 label="opaque sink to removal" fill=solid
span PAL_50Hz range=0..400 label="opaque sink to removal" fill=light
span Stagger_Mod5 range=0..5 label="matrix and height phase" fill=white
edge from="opaque sink to removal" to="matrix and height phase" label="ginfo.frame modulo 5"
```

```math
v1
sink_height: 1500 - frac(timer * 1000, 8 * VIDEO_HZ)
trial_score: face * count * (combo + 1)
wars_damage: face * (chain + 1)
```

## Mode-specific rewards

For Trial (`ginfo.mode == 0`), a group of face `group` and size `count` produces:

```text
score = group * count * (players[player].combo + 1)
```

`dispatch_die_score_or_damage_popups()` first tries to allocate a `SCORE_POPUP`; if all 30 slots are occupied, it adds directly to `score_pending[0]`. `best_match_score` is updated with the unmultiplied popup amount after the combo multiplier has been applied.

Battle (`ginfo.mode == 1`) does not use Trial's score formula. It calls `reserve_player_face_slot(player, group)`, which refuses a duplicate face, refuses a slot already at 7, and stores the reserved face as a negative mode counter. Once the group clears, the player's positive slot advances; if the opponent has the same face, `trigger_player_slot_hud_alert()` runs and the opponent's slot is zeroed. `check_six_face_tally_winner()` later counts slots equal to 2 and declares the six-face result.

Wars (`ginfo.mode == 2`) uses `group * count` for the initial damage dispatch when no sink activation supplied a chain result. `dispatch_die_score_or_damage_popups()` divides the amount among every active opponent except the source and, in the multiplayer branch, except the `kind` parameter's excluded player. It caps each per-opponent amount at 98; when no popup slot is available it subtracts directly from `health_pending`. A chain refill can separately dispatch `face * (chain_extension_count + 1)` when a sinking die is displaced.

Puzzle (`ginfo.mode == 3`) does not dispatch Trial score. `mode_counters[7]` is the remaining-step count; `finish_die_move_at_cell()` decrements it on a completed move and `check_round_end_and_update_player_audio()` ends the round when it reaches zero or every pool slot is inactive/sinking. `stage_completion.c` records the Puzzle status rather than a score popup.

## Popup trajectory and credit boundary

`score_popups[30]` is initialized by `popup_spawn.c`. Trial score popups use states `5 -> 1 -> 2 -> 3 -> 0`: state 5 sets radius and intensity; state 1 waits through `fade`; state 2 moves first on a 20-step curved arc and then on 25 triangular interpolation steps toward `(0,-180)`; state 3 adds `amount` to `score_pending[0]`. Wars health popups use `5 -> 6 -> 1 -> 2 -> 3 -> 4 -> 0`, with the 15-step arc and the same 25-step triangular homing segment. The visible travel ends before the pending score or health is credited; `update_and_draw_score_popups()` and `update_and_draw_player_health_popups()` perform that credit in state 3.

## Result grades

`grade_result_metric()` in `src/MAIN/fragments/result_display.inc` returns numeric grades 0 through 4, displayed as X, A, B, C, and D:

| Metric (`kind`) | X | A | B | C | D |
| --- | ---: | ---: | ---: | ---: | ---: |
| score | `>=100000` | `>=50000` | `>=10000` | `>=1000` | otherwise |
| best chain | `>=50` | `>=30` | `>=10` | `>=5` | otherwise |
| best match | `>=3000` | `>=500` | `>=250` | `>=100` | otherwise |

`calculate_packed_result_grades()` stores the three numeric grades as hundreds, tens, and units. `format_packed_result_grades()` turns those digits into letters, while `get_packed_result_grade_tier()` compares the complete triple: all X is tier 5, all better than B is tier 4, all better than C is tier 3, and so on. The record screen compares this aggregate tier rather than treating the score digit as the whole result.

Matching is a signed flood fill followed by a mode dispatch. The exact order—mark, activate, synchronize chain, dispatch reward, update records, normalize—is part of the game's semantics; changing it changes both visible chain timing and persistent grades.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/player/player_flags.c` | `resolve_dice_group_match()`, `mark_and_count_connected_dice()`, `activate_marked_dice_and_announce_chain()` |
| `src/MAIN/dice/dice_cleanup.c` | sink lifecycle, Happy One sweep, face-slot reservation |
| `src/MAIN/score/score_popups.c`, `popup_spawn.c`, `popup_draw.c` | 30-slot popup state machines |
| `src/MAIN/score/popup_text.c`, `number_draw.c` | popup labels and numeric rendering |
| `src/MAIN/fragments/result_display.inc` | `grade_result_metric()`, packed grade helpers |
| `src/MAIN/menu/game_mode_dispatch.c`, `round_tallies.c`, `stage_completion.c` | Trial, Battle, Wars, and Puzzle result consumers |
