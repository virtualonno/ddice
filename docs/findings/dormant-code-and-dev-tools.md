---
schema: monograph.findings.v1
slug: dormant-code-and-dev-tools
title: Dormant code and shipped development tools
kind: debug-mode
status: evidenced
basis: [source]
builds: [usa, japan, europe]
order: 5
---

# Dormant code and shipped development tools

Because `PSYLINK` 2.73 links whole object modules without per-function dead-stripping, Shift's shipped executables retain complete extra puzzle stages, developer telemetry overlays, ordering-table compaction helpers, unread preset parameters, and the live C-source attract-demo recorder.

## Unreached stages and engine utilities

### Five puzzle builders are unreferenced past the 100-stage table

`setup_puzzle_stages_101_to_105()` in `src/MAIN/puzzle/puzzle_stages.c` defines five complete playable puzzle boards with turn limits `8, 14, 20, 11, 20`. Because `initialize_puzzle_stage()` in `src/MAIN/board/stage_editor.c` dispatches only decades `1..100` before falling into `generate_random_puzzle_stage()`, stages 101–105 are compiled and linked into every `MAIN` executable without a static caller.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/puzzle/puzzle_stages.c`, `setup_puzzle_stages_101_to_105()`, `src/MAIN/board/stage_editor.c`, `initialize_puzzle_stage()`

### Developer overlays and normal-MIME helpers ship without static callers

Debug telemetry HUDs, Trial spawn-rate diagnostics, free camera controls, sound-loop status printers, alternate win checks, ordering-table compaction routines (`compact_ordering_table()`, `compact_ordering_table_range()`, `relink_ordering_table_ends()` in `src/MAIN/fx/ordering_table.c`), and the disabled normal-MIME morph pass (`if (0)` in `init_mime_model()` in `src/MAIN/dice/model_parse.c`) remain linked in retail `MAIN` and `DEMO` executables with no static call path or function-pointer table entry in the examined source graph.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/fragments/frame_loop.inc`, `src/MAIN/puzzle/trial_modes.c`, `src/MAIN/fx/ordering_table.c`, `src/MAIN/dice/model_parse.c`, `src/DEMO/system.c`

### Preset records carry unused track and camera fields

`src/MAIN/hud/display.c` initializes `alt_bgm_track = 13` in the four `mode_configs` presets even though the retail discs carry only 12 CD-DA tracks, and the preset-limit routines in `src/MAIN/board/preset_one_limits.c`, `preset_two_limits.c`, and `preset_three_limits.c` clamp `alt_bgm_track` to 12 alongside auxiliary camera fields that no active gameplay consumer reads. Because all four 100-byte `PLAYER_CONFIG` structs serialize directly into Memory Card saves, the fields remain part of the permanent binary contract.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/hud/display.c`, `src/MAIN/board/preset_one_limits.c`, `src/MAIN/board/preset_two_limits.c`, `src/MAIN/board/preset_three_limits.c`

## Shipped attract-demo recorder

### The retail attract recorder remains in all DEMO images

Every `DEMO1`–`4` executable across Japan, North America, and Europe links Shift's live attract-mode recorder (`demo_init_recording()`, `demo_record_pads()`, `demo_save_recording()`, `demo_finish_recording()`, and `demo_dump_replay_state()`), which captures per-frame pad words and timed die spawns and prints formatted C arrays via `printf` ready to paste back into `src/DEMO/attract/recording.c` or `recording_pal.c`. Standard attract playback runs strictly from the compiled arrays and does not invoke the recorder.

Basis: source
Builds: usa, japan, europe
Proof: `src/DEMO/attract/replay_events.c`, `src/DEMO/attract/recording.c`, `src/DEMO/attract/recording_pal.c`
