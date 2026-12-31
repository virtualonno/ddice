---
schema: monograph.findings.v1
slug: gameplay-mechanics-and-puzzles
title: Gameplay mechanics and Puzzle R edge cases
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [usa, japan, europe]
order: 4
---

# Gameplay mechanics and Puzzle R edge cases

Inspecting the complete gameplay logic across `MAIN` and `DEMO` exposes concrete boundary conditions in Puzzle R progression, camera clamps, gallery unlock criteria, Wars audio behavior, and special controller support.

## Puzzle, camera, and gallery boundaries

### Random Puzzle stores 1,000 hidden stages and clamps the last auto-advance

Clearing numbered Puzzle stages unlocks deterministic seeded `AAA`–`JJJ` random stages whose two-bit completion grades are packed four per byte across `display_state.packed[0..249]` (1,000 entries). Grade 2 requires a face-6 first die and grade 3 additionally requires at least five remaining steps; the random generator in `src/MAIN/board/stage_editor.c` can also retry row or column 5 on a `7×7` board. While manual stage selection in `src/MAIN/resource/resource_helpers.c` can reach stage `-1000`, `show_puzzle_results_and_advance()` in `src/MAIN/menu/game_mode_dispatch.c` clamps automatic decrement at `-999`.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/fragments/progress_flags.inc`, `src/MAIN/menu/game_mode_dispatch.c`, `src/MAIN/resource/resource_helpers.c`, `src/MAIN/board/stage_editor.c`

### Width 10 uses the default camera distance

In `src/MAIN/resource/resource_camera_debug.c`, `control_resource_camera()` supplies explicit distance clamps for board widths 6, 7, 8, 9, and 11, but omits case 10. A valid `10×10` Wars board therefore falls through to the closer 10,000-unit default camera distance. The earlier `src/DEMO/menu/resource_camera_debug.c` routine omits distance clamps entirely.

Basis: source, build-diff
Builds: usa, japan, europe
Proof: `src/MAIN/resource/resource_camera_debug.c`, `src/DEMO/menu/resource_camera_debug.c`, `control_resource_camera()`

### Gallery unlocks use strict thresholds and an unreachable recursive tail

`refresh_gallery_unlock_flags()` and `check_gallery_record_unlocks()` in `src/MAIN/fragments/gallery_unlock.inc` test several records with strict `>` inequalities (including Time Limited Trial `> 4210`), requiring players to exceed rather than meet the displayed target, while unsigned conversion causes negative under-par puzzle states (`< 0`) to satisfy `>= 2` decade-completion tests. In `show_gallery_unlock()`, the local chaining flag `next` is initialized to zero and never reassigned before the recursive test, making the recursive tail unreachable.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/fragments/gallery_unlock.inc`, `refresh_gallery_unlock_flags()`, `check_gallery_record_unlocks()`, `show_gallery_unlock()`
Figure: usa-trial-gameplay

### DEMO misses the final puzzle-decade unlock boundary

In the earlier `src/DEMO/` engine snapshot linked into JP/US `DEMO1`–`4`, `src/DEMO/menu/game_mode_dispatch.c` checks `ginfo.stage < 90` rather than `MAIN`'s `< 91`, so clearing stage 90 as the eighth clear in a decade fails to unlock stages 91–100 under the older logic.

Basis: source, build-diff
Builds: usa, japan
Proof: `src/DEMO/menu/game_mode_dispatch.c`, `src/MAIN/menu/game_mode_dispatch.c`

## Rendering, Wars audio, and controller support

### Theme 19 flattens translucent dice and eliminated Wars players can cheer

When Theme 19 is active, `update_flattened_die_screen_matrix()` in `src/MAIN/render.c` halves the upward local axis of translucent dice so they render vertically compressed; if Player 2 joins a Trial game, the theme is re-rolled away from 19. In Wars mode, `src/MAIN/player/player_flags.c` continues accepting Confirm and Cancel inputs from eliminated (hidden) players, triggering cheer or jeer voices 48 and 59 at half volume, and idle sound-loop entries marked `-1` in `src/MAIN/hud/sound_loop.c` can mute SPU voice 0 because the stop path does not reject negative slot indices.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/render.c`, `update_flattened_die_screen_matrix()`, `src/MAIN/player/player_flags.c`, `src/MAIN/hud/sound_loop.c`
Figure: usa-wars-5p-multitap

### `input_history.c` retains Namco NeGcon `0x53` remapping

Both `src/MAIN/player/input_history.c` and `src/DEMO/player/input_history.c` inspect the PlayStation controller type byte and branch when device ID `0x53` (Namco NeGcon) is present, remapping its analog and button bytes into Devil Dice's internal 16-bit pad word before history queries run. Standard digital controllers and 4-slot `LIBTAP` Multitap subports take the normal digital mapping.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/player/input_history.c`, `src/DEMO/player/input_history.c`
