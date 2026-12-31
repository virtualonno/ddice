# Computer opponent heuristics

The computer is an input producer. MAIN's `board.c` and DEMO's `ai_pursuit.c` snapshot the board, enumerate reachable rolled faces and connected groups, then write a direction into the same player history that human movement reads. The CPU never calls the player movement transaction directly.

## Snapshot and state

`initialize_board_ai()` clears `AI_STATE` and the private arrays in `board.c`: `board_values[11][11]`, `board_occupancy[11][11]`, `board_orientation_codes[11][11]`, `ai_die_columns[100]`, `ai_die_rows[100]`, `ai_die_orientation_codes[100]`, `ai_die_states[100]`, and the player die-index array. DEMO uses the parallel `ai_cell_orientation_codes[11][11]` name in `ai_pursuit.c`. The snapshot copies only active board dimensions and records each die's orientation, state, and location; it also resolves each `PLAYER_STATE.ridden_die_index` to an AI die index.

`AI_STATE` in `include/dd/board.h` has `direction[5]`, `tries[5]`, `enabled[5]`, `latched[5]`, `negative[8][5]`, and `timer[5]`. The five slots are the possible player indices. `direction` is a synthetic d-pad mask, `tries` and `timer` bound repeated searches, and `negative` records rejected directions/face conditions. AI search uses `opposite_board_direction()` to prevent immediate reversal and low-bit random ties to avoid a fixed equal-score preference.

## Face and group evaluation

MAIN decodes a candidate die's top face from `orientation_code / 1000`. For each of the four directions it calls `roll_resource_die()` and evaluates the resulting face. `count_ai_face_cluster()` performs a four-connected search over `board_values`; candidate scores are compared against the die's own face and the minimum group size. The more expensive branches simulate two or three rolls, including a neighboring rollable die, before choosing a direction. The evaluator distinguishes a direct match from a future match and carries the best count/direction through `best_count`, `best_direction`, and `best_value` locals.

The pursuit path separately measures distance to a target die/player, can push a neighboring idle die when the cell beyond is empty, and falls back to a jump or ground-wander route when the player is not riding a die. The selected direction is converted by `decode_ai_direction_mask()` from the internal masks `0x1000`, `0x2000`, `0x4000`, and `0x8000` to direction indices. `set_player_pad_bits()` writes the result, so the normal `resolve_player_cell_movement()` path still handles corner cuts, push thresholds, rider transfer, and sinking dice.

## Battle and Wars policies

In two-player Battle, candidate face claims are preferred over arbitrary travel: the CPU searches for a route that exposes an unclaimed face and uses the board snapshot to avoid occupying an impossible target. In Wars, the search weighs live opponents, available standing dice, and face-1/face-6 opportunities. DEMO's older pursuit code keeps a separate implementation and preserves older helper paths for wandering at high or low turn rates. Difficulty is expressed through the enabled/latched flags, timer/tries budgets, and the mode-specific speed values rather than a second movement engine.

The CPU can write a direction while `players[player].ridden_die_index < 0`; that direction is then interpreted as a ground step or push. If a direction is rejected by a blocked cell, the search records it in `negative` and tries another candidate. If all candidates fail, the fallback chooses a legal board direction or leaves the word empty for that frame. A stale synthetic word is not allowed to bypass `advance_player_input_history()`; `input_refresh.c` preserves only the intended automated input across the physical poll.

## MAIN versus DEMO

The two lineages share the broad architecture but not the implementation. MAIN uses `board_orientation_codes` and its own candidate scoring; DEMO uses `ai_cell_orientation_codes` and `ai_pursuit.c`. The DEMO file retains old non-void paths and older pursuit bookkeeping. Equal behavior at a particular board position therefore does not imply identical object files or identical tie breaks.

AI decisions end at `PLAYER_STATE.history[0]`. All subsequent consequences—hold thresholds, ice chains, rider transfer, match detection, and score—are the same routines that process a physical pad.

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/board.h` | `AI_STATE` |
| `src/MAIN/board/board.c` | snapshot, candidate evaluation, pursuit and fallback |
| `src/DEMO/board/ai_pursuit.c` | older snapshot and pursuit implementation |
| `src/MAIN/player/input_refresh.c`, `input_history.c` | synthetic pad preservation and history |
| `src/MAIN/player/player_move.c` | movement transaction reached by AI input |
