---
schema: monograph.findings.v1
slug: retail-c-defects-and-memory-hazards
title: Retail C defects and memory hazards
kind: hardware-trap
status: evidenced
basis: [source, build-diff]
builds: [usa, japan, europe]
order: 3
---

# Retail C defects and memory hazards

Compiling Devil Dice with period C89 (`CC1PSX` 2.7.2 without strict prototype enforcement) left real arity mismatches, uninitialized stack and register reads, pointer-for-value BIOS calls, and regional serial-check bugs inside the shipped executables. The decompilation reproduces every one of these retail machine behaviors without introducing synthetic fixes.

## Calling-convention and uninitialized-state defects

### Thirty-three retail call sites invoke routines with mismatched arity

Because Shift's 1998 translation units called cross-file routines without ANSI prototypes in scope, 33 call sites across `MAIN` and `DEMO` pass either fewer or more arguments than the callee defines, emitting retail MIPS code that either loads ignored `$a0`–`$a3` values or leaves required argument registers holding stale values from earlier expressions. Most notably, `submit_cached_die_faces()` in `src/MAIN/dice/dice_draw.c` calls `submit_cached_flat_die_face()` with only three arguments (omitting the fourth `depth` parameter that `src/DEMO/dice/dice_draw.c` passes properly), `src/MAIN/puzzle/puzzle_stages.c` calls `generate_random_puzzle_stage()` with zero arguments across seven `default:` branches, `src/MAIN/hud/display_help.c` and `src/DEMO/hud/display_help.c` pass only two of four arguments to `grade_result_metric()` / `demo_grade_result_metric()`, and `src/MAIN/puzzle/puzzle_control.c` calls `demo_select_mode_and_init_scene()` with zero arguments. Additional stale extra-argument calls survive on `cd_mute(0)`, `play_demo_sound_effect()`, `draw_fading_color_cycle_banner()`, `draw_color_cycling_banner()`, `start_left_sound_voice()`, `start_demo_left_sound_voice()`, `init_board_geometry_and_theme()`, `demo_init_board_geometry_and_theme()`, and `demo_init_game_round()`.

Basis: source, build-diff
Builds: usa, japan, europe
Proof: `src/MAIN/dice/dice_draw.c`, `submit_cached_die_faces()`, `src/MAIN/puzzle/puzzle_stages.c`, `src/MAIN/hud/display_help.c`, `src/DEMO/system.c`

### Uninitialized pad accumulators and DEMO packet-buffer index survive in retail code

In both `src/MAIN/player/input_history.c` and `src/DEMO/player/input_history.c`, `aggregate_input_has_all_buttons()` and `get_combined_pad_state()` OR each player's `history[0]` bits into an uninitialized local `unsigned int state` (`state |= ...`), inheriting whatever bits resided in the allocated register before the loop. Separately, `run_demo_mode()` in `src/DEMO/system.c` passes `demo_packets[buffer]` to `GsSetWorkBase()` on the `GAME_MODE_TRIAL` setup branch before `buffer` is ever assigned from `GsGetActiveBuff()`.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/player/input_history.c`, `aggregate_input_has_all_buttons()`, `get_combined_pad_state()`, `src/DEMO/system.c`, `run_demo_mode()`

## Memory Card, CD-ROM, and dormant array hazards

### USA and Europe write 256 bytes of uninitialized stack data to saves

In `src/MAIN/card/card_load_menu.c`, `build_card_save_header()` declares a stack-allocated 512-byte `struct CARD_HEADER`, copies icon frame 1 unconditionally, and guards frames 2 and 3 behind `icon_type >= 0x12` and `icon_type >= 0x13` before copying the entire 512-byte struct into `card_save_buffer`. Japan uses `icon_type = 0x13` (three animated icon frames) and fills every byte; North America and Europe set `icon_type = 0x11` (one static frame) and therefore write 256 bytes of uninitialized stack memory into save offsets `0x100`–`0x1FF`.

Basis: source, build-diff
Builds: usa, japan, europe
Proof: `src/MAIN/card/card_load_menu.c`, `build_card_save_header()`, `include/dd/main_config.h`

### Several `CdControlB()` calls pass mode values as pointers

Multiple call sites across the boot, shared, `MAIN`, and `DEMO` executables cast the numeric mode bitmask `CdlModeSpeed` (`0x80`) or `CdlModeSpeed | CdlModeRept` (`0x84`) directly to `u_char *` when calling `CdControlB()`, causing the CD driver to dereference low RAM address `0x80` or `0x84` instead of reading a mode byte variable. By contrast, `src/MOVIE/movie.c` passes the address of an initialized mode variable.

Basis: source
Builds: usa, japan, europe
Proof: `src/SLUS/main.c`, `src/shared/cd.c`, `src/DEMO/cd.c`, `src/MAIN/menu/game_mode_dispatch.c`, `src/MOVIE/movie.c`

### USA DEMO checks the Japanese boot serial

In North America's `DEMO1`–`4` executables, `cd_disk_check()` in `src/DEMO/cd.c` queries the ISO9660 filesystem for Japan's `SCPS_100.51` serial instead of North America's `SLUS_006.72`, causing USA attract executables to classify their own retail disc as foreign. `MAIN` uses the regional path definitions in `include/dd/paths.h` and is unaffected.

Basis: source, retail-media
Builds: usa
Proof: `src/DEMO/cd.c`, `cd_disk_check()`, `include/dd/paths.h`

### PAL DEMO retries against the wrong absent-serial sentinel

When `cd_disk_check()` probes the European disc under `DD_PAL_ATTRACT`, its retry loop compares the `CdSearchFile()` return pointer against `(CdlFILE *)-1` rather than `NULL`. Because `CdSearchFile()` returns `NULL` on a missing file, PAL attract executables can skip their second serial probe after failing the initial North America serial lookup and misclassify the disc.

Basis: source
Builds: europe
Proof: `src/shared/cd.c`, `src/DEMO/cd.c`, `cd_disk_check()`

### Two dormant helpers contain out-of-bounds reads

Two unreached helpers shipped in `MAIN` contain array-indexing bugs: `sort_player_models_by_board_and_die_depth()` in `src/MAIN/render.c` indexes `dice_pool[n]` while `n < 0`, and `ground_player_has_no_open_cardinal_cell_within_two()` in `src/MAIN/player/player_flags.c` uses inclusive east and south boundary checks that reach past the `11×11` `board_squares` representation on large Wars boards. Neither routine has a static caller in the active call graph.

Basis: source
Builds: usa, japan, europe
Proof: `src/MAIN/render.c`, `sort_player_models_by_board_and_die_depth()`, `src/MAIN/player/player_flags.c`, `ground_player_has_no_open_cardinal_cell_within_two()`
