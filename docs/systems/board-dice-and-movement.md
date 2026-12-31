# Board grid, die orientation, and player movement

The board is a bounded array of `CELL` records, while the visible board is a centered 3-D grid whose dice remain in an older positive-coordinate local space. A die's packed orientation, model selector, signed lifecycle state, and owner are updated together: input can roll a ridden die, push a ground die, propagate an ice slide, or step off a height transition.

## Board records and coordinate spaces

`include/dd/board.h` defines the exact cell record:

```c
struct CELL {
    int value, dice;
    SVECTOR vertices[4];
    POLY_F4 small;
    union { POLY_F4 large; POLY_FT4 textured; } surface;
    int depth;
};
```

`value` is the packed die orientation, or a marker such as zero for an open cell, four for a puzzle blocker, and a negative value while a match is marked. `dice` is the pool index or `-1`. `vertices` are the four world-space corners projected by `project_board_cells()`. `small`, `surface`, and `depth` are render caches; the union is selected by `player_config->theme`.

`init_board_geometry_and_theme()` in `src/MAIN/hud/display.c` centers the grid. For cell `(x,y)` and active dimensions `(width,height)` it first computes:

```text
xx = x * 1060 - width  * 530
zz = y * 1060 - height * 530
```

and then writes the inner quad as `(xx+30, zz+1030)`, `(xx+1030, zz+1030)`, `(xx+30, zz+30)`, `(xx+1030, zz+30)`. The 30-unit inset is on every edge; it is not a half-cell translation. The board's camera target is the matching positive-space center `width * 530, depth * 530` in `resource_world`, while dice and players use the local cell centers `x * 1060 + 530`, `y * 1060 + 530`. The view therefore supplies the centering translation; replacing either formula with `x * 1060 + 530` changes the board quad itself and is wrong.

## Main and DEMO die records

`include/dd/dice.h` defines `DICE_MODEL` as the Sony object and coordinate records followed by `rotation`, `world`, `screen`, eleven integer gameplay fields, seven flat packets, seven textured packets, and seven depths. The gameplay fields are, in declaration order, `column`, `row`, `state`, `orientation_code`, `model_index`, `color`, `chain_extension_count`, `flash`, `timer`, `roll_start_angle`, and `face`, followed by `side_y` and `side_x`. The attract copy in `include/dd/dice.h` is `DEMO_DICE_MODEL`: it has the same preamble, but no `face`, `side_y`, or `side_x` fields. Its packet arrays consequently begin 12 bytes earlier than the MAIN packet arrays. MAIN's `decode_die_orientation()` materializes the three decoded digits in the extra fields; DEMO repeatedly divides `orientation_code` instead.

`PLAYER_STATE` in `include/dd/state.h` contains the player model and transforms, `column`, `row`, `target_x`, `target_y`, `active`, `score`, `step`, `history[50]`, `cpu`, `ridden_die_index`, `mode_counters[8]`, `wins`, `best_chain`, `best_match_score`, `combo`, `alert`, `show_player_label`, animation, per-player ordering tables and tags, and `sort_depth`. `ridden_die_index == -1` means the player is on the floor. In Trial, `mode_counters[0]` is the number of face slots and the following entries are slot state; in Puzzle, index 7 is the remaining-step counter.

## S4 orientation codes

`orientation_code` is a four-digit decimal packing, not a bit field. The thousands digit is the top face, the hundreds digit is `side_y`, the tens digit is `side_x`, and the units digit is always zero:

```math
v1
orientation_code: face * 1000 + side_y * 100 + side_x * 10
board_x: x * 1060 - width * 530
board_z: y * 1060 - height * 530
die_x: column * 1060 + 530
die_z: row * 1060 + 530
quarter_turn: roll_start_angle / 1024
```

`resource_die_angles()` uses the tens digit to choose the initial quarter-turn around Z or Y, then uses the thousands and hundreds digits to choose the X quarter-turn. `resource_die_angles_alt()` is the corresponding horizontal-roll decoder. `roll_resource_die()` in `src/MAIN/resource/resource_helpers.c` extracts `(a,b,c)` and applies exactly these direction transforms:

| Direction | New top | Other change |
| --- | --- | --- |
| `1` | `b` | `b = 7 - old_top` |
| `2` | `7 - c` | `c = old_top` |
| `3` | `7 - b` | `b = old_top` |
| `4` | `c` | `c = 7 - old_top` |

It returns `a*1000+b*100+c*10`; the trailing zero is implicit. Invalid directions return zero. `turn_resource_die()` is separate: it rotates a stationary die without changing its top face.

## Signed die states

The pool uses nine observable values:

| State | Meaning | Board/render consequence |
| --- | --- | --- |
| `-4` | pool-specific inactive/dead slot in older setup paths | not a drawable board die |
| `-3` | unused pool slot | available to `place_puzzle_stage_die()` |
| `-2` | rising/falling-in | starts at Y 1500 with `object.attribute` visibility bits set |
| `-1` | sinking/flattening | timer counts down from eight seconds |
| `0` | standing | stationary board die |
| `1` | rolling toward increasing row | X/Z rotation and rider transfer use direction 1 |
| `2` | rolling toward increasing column | horizontal roll |
| `3` | rolling toward decreasing row | reverse vertical roll |
| `4` | rolling toward decreasing column | reverse horizontal roll |

`place_die_with_orientation()` and `place_puzzle_stage_die()` enter `-2`; `update_falling_die()` promotes to zero after `2 * VIDEO_HZ` frames, making the die opaque at `VIDEO_HZ`. `start_die_push()` enters one of the positive states, records the current orientation in `orientation_code`, sets `timer = 0`, and writes a temporary value of one at the origin plus two at the destination. If the motion crosses an occupied cell, `finish_die_move_at_cell()` relocates a rising die or removes a sinking die before placing the mover.

```bitfield
v1
word bits=32 endian=little title="GsDOBJ2 visibility attributes" caption="The active renderer uses the high two attribute bits for lifecycle visibility."
field name="half transparent" bits=30 role="0x40000000" fill=light
field name="hidden inactive" bits=31 role="0x80000000" fill=solid
```

## Roll kinematics and model types

`move_current_or_type6_die_up_down()` and its horizontal twin advance `timer` by `step`. The one-cell travel limit is `1060 / display_state.speed`. Within the limit, `interpolate_die_roll_axis_pos()` uses integer division for the linear axis, `interpolate_die_roll_height()` evaluates the PsyQ fixed-point sine arc, and `interpolate_die_roll_angle()` advances by 1024 quarter-turn units per cell. Crossing the positive or negative limit clears the origin and calls `finish_die_move_at_cell()` with the transformed orientation; a timer returning exactly to zero calls `cancel_die_roll_to_origin()` and restores the original orientation.

The five `model_index` values used by gameplay are:

| `model_index` | Behavior |
| --- | --- |
| `5` | standard die; normal floor push and ridden rolling |
| `6` | roll-on-push die; the rider's hold count is the short Type-6 threshold |
| `7` | ice die; `try_slide_ice_die_chain()` recursively finds the first open cell and starts neighboring idle ice dice in the same direction |
| `8` | lethal/unpushable puzzle die; ground input steps rather than pushing |
| `9` | step-instead die; `start_die_push()` calls `step_player_along_direction()` instead of entering a roll |

A positive-state die with `model_index == 7` continues the ice chain after `finish_die_move_at_cell()`. Two-cell push propagation is handled by `try_push_die_or_neighbor()` only for idle dice with an empty cell beyond.

## Input thresholds and rider rules

`handle_ground_die_push_input()` rejects types 8 and 9, dispatches type 6 separately, and checks the four direction masks `0x1200`, `0x4200`, `0x2200`, and `0x8200`. Normal push requires 17 frames in NTSC and PAL DEMO, or 15 frames in PAL MAIN. Type 6 requires `DD_INPUT_HOLD_HZ / 5 + 1`: 13 frames at 60 Hz and 11 at 50 Hz. `resolve_rider_step_by_die_height_and_input()` uses `DD_INPUT_HOLD_HZ / 2`, therefore 30 frames in NTSC and PAL DEMO and 25 in PAL MAIN, to reattach the player to a changing-height die rather than step away.

The rider is not transferred by merely seeing a die in the destination cell. `finish_die_move_at_cell()` first moves a ridden player along the same direction, then `place_die_at_cell()` and `process_active_die_riders()` attach players whose cell is now occupied. `resolve_stationary_die_rider_step()` treats a zero-valued cell, a sinking die, and an opaque rising die differently: a sinking destination clears the sticky `0x200` latch; a stationary or rising destination synchronizes `ridden_die_index`; a moving destination leaves the player walking. If a rider's current die is sinking, `start_die_push()` releases the rider except for model 7 and model 6.

The movement resolver alternates axes when the mode requires it. `resolve_ground_diagonal_step_axis()` cuts a corner only when the two orthogonal cells make the requested diagonal legal; otherwise the occupied axis is chosen. A rider stepping perpendicular to a rolling die moves on the other axis, while a player standing on a die with a nonzero units digit does not invoke the stationary push path.

The board quad is centered by `xx = x * 1060 - width * 530` and `zz = y * 1060 - depth * 530`; die centers retain positive cell-local coordinates. Movement is consequently a transaction over `CELL.value`, `CELL.dice`, a signed die state, orientation S4, and the player's rider index, not a single position update.

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/board.h` | `CELL` |
| `include/dd/dice.h`, `include/dd/dice.h` | `DICE_MODEL`, `DEMO_DICE_MODEL` |
| `include/dd/state.h` | `PLAYER_STATE` |
| `src/MAIN/hud/display.c` | `init_board_geometry_and_theme()`, `project_board_cells()` |
| `src/MAIN/resource/resource_helpers.c` | `roll_resource_die()`, `turn_resource_die()`, angle decoders |
| `src/MAIN/puzzle/puzzle_projection.c` | roll, push, ice-chain and collision transitions |
| `src/MAIN/player/player_move.c` | rider, corner-cut, and hold-threshold decisions |
| `src/MAIN/dice/falling_die.c`, `src/MAIN/dice/dice_cleanup.c` | rising and sinking timers |
