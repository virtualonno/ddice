# Mode rules, die spawning, and difficulty tables

Four `PLAYER_CONFIG` records select board geometry, pool size, initial dice, theme, camera, music, and callbacks. Runtime dispatch then combines those records with Trial, Battle, Wars, or Puzzle update functions; spawning is a mode policy layered over the shared board/die transaction.

## Four configuration records

`PLAYER_CONFIG` is 100 bytes and `mode_configs[4]` is the four-record runtime table. MAIN initializes:

| Record | Mode | Board | Players | Pool/initial | Model | Theme | Music |
| --- | --- | --- | ---: | --- | ---: | ---: | --- |
| 0 | Trial | 7×7 | 2 normally | 49 / 20 | 5 | 0 | 6, alternate 13 |
| 1 | Battle | 8×8 | 2 | 36 / 20 | 5 | 19 | 9, alternate 13 |
| 2 | Wars | 11×11 | 5 | 55 / 55 | 5 | 2 | 10, alternate 13 |
| 3 | Puzzle | 7×7 | 2 | 6 / 6 | 5 | 9 | 12, alternate 13 |

`resource_view_front()`, `resource_view_side()`, `resource_view_back()`, and `resource_view_above()` fill the camera fields from the record's dimensions and mode-specific pitch, yaw, distance, and target height. The preset limit files clamp Trial/Battle/Wars dimensions and parameters. `restore_mode_config_callbacks()` is the card-load rebinding authority.

The callback quartet is mode-specific: Trial uses `update_trial_die_spawn_and_warning_music`, `check_trial_stage_completion`, `draw_score_hud_pass`, and `draw_score_and_join_hud_layer`; Battle uses `update_fixed_interval_die_spawn`, `determine_two_player_round_result`, `draw_battle_hud_effects_pass`, and `draw_clock_and_slot_hud`; Wars uses `update_multiplayer_interior_die_spawn`, `check_last_surviving_player`, `draw_puzzle_hud_pass`, and `draw_player_status_and_clock_hud`; Puzzle uses `noop_die_update`, `check_round_end_and_update_player_audio`, `draw_minimal_hud_pass`, and `draw_puzzle_progress_hud`.

## Trial tables and cadence

`trial_rules[100][5]` gives each stage's upper delay, lower delay, delay decrement, soft die-count threshold, and hard die-count threshold. `trial_group_delays[10]` supplies decade-level completion delays. NTSC group delays are 360, 280, 260, 220, 200, 180, 180, 180, 180, 180; the PAL table is 300, 234, 217, 184, 167, 150, 150, 150, 150, 150. The source's PAL row for level 81 is `{75, 85, 0, 25, 40}`; the second value being 85 is the preserved table typo, not a rescaled NTSC pair.

`update_trial_die_spawn_and_warning_music()` rescues a player enclosed by idle dice, resets stage timing on the initial level transition, and waits until either the group delay or current stage delay permits a spawn. Early spawns use `random_resource_orientation(-2)`, mid-capacity uses `25`, and near-full uses `37`. It rejects a random occupied cell and rejects cells near a player according to capacity. At `object_count - 5` it avoids a marked sinking die before level 50, then uses the final kind. The warning track enters at `object_count - 5` and exits below `object_count - 9`.

`update_trial_die_spawn_with_forty_die_limit()` is the alternate Trial callback used by the configuration branch. It stops ordinary placement at 40 dice, but keeps ground-player rescue attempts and returns zero while a sinking die remains.

## Battle, Wars, and Puzzle spawning

`update_fixed_interval_die_spawn()` in Battle tries player rescue first, reserves the final two objects for ground players, and otherwise spawns only when `ginfo.frame % 90 <= 0`, on an empty cell with no nearby rider or active-player block. `update_multiplayer_interior_die_spawn()` in Wars chooses an interior coordinate, prefers a no-adjacent-dice cell every 12 frames, has a 120-frame fallback, and near capacity chooses an active ground player as the spawn location. It reserves enough slots for all active ground players.

Puzzle does not random-spawn during play: `noop_die_update` leaves the pool alone after `initialize_puzzle_stage()`. `game_mode_dispatch.c` selects the mode update/result callback, runs mode transitions, and draws scatter/sweep outros. Wars' spectator path uses `draw_player_status_and_clock_hud`; inactive players can remain visible as status/cheer participants while `check_last_surviving_player()` waits for one survivor.

`PLAYER_CONFIG` is executable data. Geometry, pool size, callbacks, spawn cadence, warning music, and outro HUD all come from the selected record, and PAL table defects remain part of that record family.

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/state.h` | `PLAYER_CONFIG` |
| `src/MAIN/hud/display.c`, `resource_camera.c` | preset records and cameras |
| `src/MAIN/card/card_load_menu.c` | callback rebinding |
| `src/MAIN/puzzle/trial_modes.c`, `trial_rules.h`, `trial_local.h` | Trial cadence/tables |
| `src/MAIN/menu/game_mode_dispatch.c`, `game_mode_control.c`, `mode_transition.c` | dispatch and outros |
| `src/MAIN/board/preset_one_limits.c`, `preset_two_limits.c`, `preset_three_limits.c` | dimension/parameter clamps |
