# Puzzle mode and seeded random stages

Puzzle mode contains ten source files of ten hand-authored stages, five additional builders that are not selected by the normal numbered dispatcher, and a deterministic negative-stage generator. The same board routines place dice, block cells, select a start, and consume steps; `DISPLAY_STATE.packed` persists four two-bit statuses per byte for all 1000 random seeds.

## Numbered stages

`initialize_puzzle_stage()` clears all board cells, deactivates every pool die, and sets `ginfo.dice_count` to zero. Positive stages dispatch by `(stage - 1) / 10` to `setup_puzzle_stages_1_to_10()` through `setup_puzzle_stages_91_to_100()`. The argument is `stage % 10`, so remainder zero selects the tenth member of each decade. Each builder is literal source data: `place_puzzle_stage_die(x,y,orientation,kind)` writes an orientation and model type, `block_empty_board_cell()` writes the blocker value 4 only when no die occupies the cell, `set_puzzle_player_start_and_steps()` calls `reset_player_at_board_cell()` and stores the step par in `mode_counters[7]`, and `set_effect_selection_goal()` sets the requested effect target.

The 100 stages are not generated from a common template. Their layouts encode open-cell predicates, explicit blockers, S4 orientations such as `3120` and `2310`, and model types 5 through 9. The source also contains `setup_puzzle_stages_101_to_105()`: these five fixed builders are outside the normal `switch` cases. Their turn limits are exactly 8, 14, 20, 11, and 20. Falling through the numbered dispatcher does not automatically make these five stages reachable.

For positive stages the theme is `(ginfo.stage - 1) / 10 + 9`, so each decade maps to a board theme. The camera centers on the placed dice through `center_puzzle_camera_on_dice()`; stage zero is a special one-die setup with 20 steps and the fixed camera center.

## Negative-stage generator

`initialize_puzzle_stage()` calls `generate_random_puzzle_stage(-stage)` for a negative stage, so the displayed stage `-1` seeds `srand(1)` and `-1000` seeds `srand(1000)`. The generator clears the board, blocks every border and the two-cell edge strip with the same predicate used by the early hand-authored layouts, then runs `player_config->initial_dice` iterations. Each iteration chooses `x = rand() % (width - 2) + 1` and `y = rand() % (depth - 2) + 1`, chooses a die step value of 5 or a value from 5 through 8, and calls `place_puzzle_stage_die()` with `random_resource_orientation(0)`. If the selected cell is occupied, it decrements the loop counter and retries, preserving the requested dice count.

The special branch `if (i == 0 && stage % 10 == 0)` raises the non-5 step range to 6 through 9 for every tenth seed. After the final placement, the source calls `set_puzzle_player_start_and_steps(x, y, 20)` using the last attempted coordinates and `set_effect_selection_goal(i, i, 0)` with the loop counter. This is why the random stage's start and goal are not a separate random draw; they inherit the generator's final locals.

The visible code maps the random index to an AAA–JJJ code in `draw_puzzle_stage_code_and_status()`: stage 1 is AAA, stage 2 is AAB, and the decimal digits are translated 0–9 to A–J. `SELECT`/stage-selection code can return to `-1`; decrementing from a negative stage is accepted while `ginfo.stage >= -999`, so stage selection can reach `-1000` but the result auto-advance in `game_mode_dispatch.c` clamps below `-999` back to `-999`. That is the `-999` auto-advance bug.

## Persisted two-bit status

`DISPLAY_STATE.packed[256]` starts at byte offset 416 in `DISPLAY_STATE`. `get_puzzle_status(id)` negates the requested random ID, selects byte `(id - 1) / 4`, shifts by 0, 2, 4, or 6 depending on the stage within the group, and masks two bits. Status values are:

| Value | Meaning in result/UI |
| ---: | --- |
| 0 | uncleared |
| 1 | cleared |
| 2 | cleared with the face-6 condition |
| 3 | face-6 condition plus at least five steps left |

`set_puzzle_status()` reconstructs all four two-bit fields in the affected byte and writes `(bits[3] << 6) + (bits[2] << 4) + (bits[1] << 2) + bits[0]`. `clear_puzzle_progress_flags()` zeros the 250 bytes that cover the 1000 statuses. `count_puzzles_above_status()` deliberately treats status 1, 2, and 3 differently for the save title and progression particles.

```bitfield
v1
word bits=8 endian=little title="Packed Puzzle status byte" caption="Four stages share one byte, with two bits per stage."
field name="stage 4k+1" bits=0..1 role="0 uncleared, 1 cleared, 2 face6, 3 face6 plus 5" fill=light
field name="stage 4k+2" bits=2..3 role="same grade enum" fill=white
field name="stage 4k+3" bits=4..5 role="same grade enum" fill=light
field name="stage 4k+4" bits=6..7 role="same grade enum" fill=white
```

## Unlock boundary discrepancy

The decade unlock test is not uniform across lineage. MAIN's `game_mode_dispatch.c` uses the normal numbered-stage boundary that exposes the next decade when the previous stage condition has reached 91; the older DEMO copy preserves the `< 90` comparison in its stage-advance path. The difference is source architecture, not a random-stage rule: random stages are still represented by negative `ginfo.stage` values and use `get_puzzle_status()`.

`initialize_puzzle_stage()` assigns a random theme with `rand() % 20` after generation. Because `generate_random_puzzle_stage()` calls `srand(stage)`, this theme is deterministic for the seed until subsequent gameplay consumes the random stream. The generator's open-cell test excludes the border-adjacent cells chosen by the range in the same way as the source, so a retry can be required even though the arithmetic appears to choose an interior coordinate.

Puzzle progress is not a single 100-stage table: it is 100 literal stages, five source-defined extras, and 1000 negative seeds with a two-bit persistent grade. The dispatch boundary, status packing, and `-999` clamp must be documented separately because they are separate source behaviors.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/puzzle/puzzle_stages.c` | ten decade builders and stage 101–105 builders |
| `src/MAIN/board/stage_editor.c` | `generate_random_puzzle_stage()`, stage code and selection |
| `src/MAIN/fragments/progress_flags.inc` | `get_puzzle_status()`, `set_puzzle_status()`, packed fields |
| `src/MAIN/puzzle/puzzle_control.c`, `puzzle_projection.c` | steps and movement |
| `src/MAIN/menu/game_mode_dispatch.c` | stage unlock and auto-advance clamp |
| `include/dd/state.h` | `DISPLAY_STATE.packed`, `PLAYER_STATE.mode_counters` |
