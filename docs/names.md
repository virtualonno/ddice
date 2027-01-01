# Names and data contracts

Every public symbol in the source tree reflects an observed storage or behavioral contract anchored directly to the verified source and binary layout (zero unrecorded routines, zero unrecorded types, zero unrecorded data, and zero placeholder names). The vocabulary distinguishes the two die-model records (`DICE_MODEL` vs. `DEMO_DICE_MODEL`), the unified `CELL` board entry, mode-specific player fields, display effects, and fixed-format save structures without inventing speculative names for unused bytes.

## Canonical records

| Type | Field | Contract |
| --- | --- | --- |
| `struct DICE_MODEL` | `orientation_code` | Four-digit decimal face and lateral orientation code used by movement and projection. |
| `struct DICE_MODEL` | `model_index` | `GsLinkObject4()` model selector and movement/audio dispatch input. |
| `struct DICE_MODEL` | `chain_extension_count` | Chain count propagated through a matching component, capped by `MAIN` at 999. |
| `struct DICE_MODEL` | `roll_start_angle` | Rotation snapshot used to begin, continue, or cancel a roll. |
| `struct DEMO_DICE_MODEL` | same four fields | Earlier `src/DEMO/` storage preserving the same roles with packets laid out 12 bytes earlier. |
| `struct PLAYER_STATE` | `ridden_die_index` | Die pool index, or `-1` while the player stands on the floor. |
| `struct PLAYER_STATE` | `mode_counters[8]` | Mode-owned counters: Trial face totals, Battle claims, or Puzzle remaining steps. |
| `struct PLAYER_STATE` | `best_match_score` | Maximum single Trial match score used by result grading. |
| `struct PLAYER_STATE` | `show_player_label` | Toggle controlling player-label and marker presentation. |
| `struct DISPLAY_EFFECT` | `half_width`, `half_height` | Projected half-extents used for effect quads. |
| `struct DISPLAY_EFFECT` | `countdown`, `delay_ticks`, `draw_ticks` | `MAIN` effect schedule and draw window. |
| `struct DEMO_DISPLAY_EFFECT` | `half_width`, `half_height`, `countdown`, `delay_ticks`, `shade_intensity`, `frame_index` | `DEMO` effect schedule, shade, and texture-frame state. |
| `struct CELL` | `value`, `dice` | Signed orientation/marker code and die pool index; `-1` marks a vacant cell. |
| `struct EFFECT_CLOCK` | `sprites[13]`, `x`, `y`, `scale` | Twelve radial clock-tick sprites plus one unused slot and anchor coordinates. |
| `struct EFFECT_HUD` | `tiles[6]`, `shadows[6]`, `x`, `y`, `values[6]` | HUD panel geometry and slot counters, not die values. |
| `struct EFFECT_SELECTION` | `color`, `count`, `x`, `y`, `best`, `extra` | Selection goal color, count, anchor coordinates, and bonus threshold. |
| `union PACKED_POLY_F3`, `PACKED_POLY_F4`, `PACKED_POLY_FT4` | `poly`, `words`, `cv` | Strict-aliasing-safe packed GTE/GPU packet views used by `mesh_packets.c`. |
| `struct GTE_DEPTH` | `depth` | Single-word GTE depth container preserving GCC 2.7.2 `MEM_IN_STRUCT_P` load scheduling. |

`MAIN` and `DEMO` records stay distinct whenever their surrounding layout or binary lineage differs; equal offsets in two executables confirm a storage contract rather than proving a single original typedef.

## Data naming rules

Routines and globals use `snake_case`, constants and record tags use `UPPER_SNAKE_CASE`, and Sony PlayStation Programmer Tool Runtime Library interfaces retain Sony's original spelling. A field is named only when its reads and writes establish its role. Persisted but unused byte spans (such as `DISPLAY_STATE` trailing bytes and `PLAYER_CONFIG` callback slots rebound on load by `restore_mode_config_callbacks()`) remain documented by offset and serialization behavior rather than speculative names. Zero address-derived routine names, placeholder fields, or offset-laundered identifiers are permitted in the tree.

## Symbol index anchors

| Symbol | Home |
| --- | --- |
| `update_sinking_die()` | `systems/board-dice-and-movement.md` |
| `resolve_dice_group_match()` | `systems/matching-chains-and-scoring.md` |
| `update_and_draw_score_popups()` | `systems/hud-effects-and-popups.md` |
| `poll_card_menu_io_completion()` | `systems/memory-card-and-saves.md` |
| `run_title_menu()` | `systems/boot-and-exec-chain.md` |
| `play_standard_movie()` | `systems/mdec-movies-and-title.md` |
| `play_interlaced_movie()` | `systems/mdec-movies-and-title.md` |
| `bitmap_font_tall` | `systems/fonts-text-and-localization.md` |
| `bitmap_font_small` | `systems/fonts-text-and-localization.md` |

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/dice.h` | `DICE_MODEL`, `DEMO_DICE_MODEL`, `MESH_COLOR`, `PACKED_POLY_*`, `GTE_DEPTH` |
| `include/dd/state.h` | `PLAYER_STATE`, `PLAYER_CONFIG`, `DISPLAY_STATE`, `SCORE_RECORD` |
| `include/dd/hud.h` | `DISPLAY_EFFECT`, `DEMO_DISPLAY_EFFECT`, HUD pass interfaces |
| `include/dd/board.h` | `CELL`, `BOARD_TRIPLE`, `AI_STATE` |
| `include/dd/effects.h` | `EFFECT_CLOCK`, `EFFECT_HUD`, `EFFECT_SELECTION`, `EFFECT_FADE` |
| `include/psyq/api_int.h`, `include/psyq/etc_int.h` | `HEADER`, `IntrChainEntry`, `IntrCallback` |
