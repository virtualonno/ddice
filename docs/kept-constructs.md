# Kept compiler constructs

Every game translation unit in **Devil Dice / XI [sai]** compiles with SN Systems PsyQ 4.1 (`CC1PSX.EXE` `cygnus-2.7.2-970404` at `-O3 -G8`) and links with `PSYLINK.EXE` 2.73. Zero inline `asm` statements appear in any C file in `src/`. Where cleaner C causes GCC 2.7.2 or `PSYLINK` 2.73 to emit different instructions, stack slots, or symbol addresses, the construct that matches the retail bytes is retained and recorded below.

26 constructs in 12 routines: 21 whose cause is established and 5 whose cause is not.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (1)

- `src/DEMO/menu/game_mode_dispatch.c`, `play_demo_multiplayer_result_sweep`: `int unused[8];`
  Retaining the unused 32-byte local stack array preserves GCC 2.7.2's 136-byte stack frame and all saved-register frame offsets in the retail prologue.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (1)

- `src/MAIN/menu/menu_tutorials.c`, `run_manual_happy_one_tutorial`: `if(stopped) {`
  Shift copied the shared tutorial loop template with stopped initialized to zero and identical branch bodies, and GCC 2.7.2 emitted the dead checks and duplicated exit prompt directly into the retail executable.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (14)

- `src/DEMO/hud/glyphs.c`, `show_demo_gallery_unlock_animation`: `next`
  Shift left a zero-initialized local chaining guard in the original attract-demo gallery unlock routine, and the compiler emitted the dead conditional recursive call directly into the retail executable.
- `src/MAIN/dice/dice_examples.c`, `run_dice_opposite_faces_tutorial`: `!paused` (2 places); `paused` (2 places)
  Shift copied the interactive tutorial loop template into the first non-pausing phase with paused held at zero, and GCC 2.7.2 emitted the unreachable pause branches directly into the retail executable.
- `src/MAIN/dice/dice_examples.c`, `run_dice_slide_tutorial`: `!paused` (2 places); `paused` (2 places)
  Shift copied the interactive tutorial loop template into the first non-pausing phase with paused held at zero, and GCC 2.7.2 emitted the unreachable pause branches directly into the retail executable.
- `src/MAIN/font/glyphs.c`, `show_gallery_unlock`: `next`
  Shift left a zero-initialized local chaining guard in the original gallery unlock routine, and the compiler emitted the dead conditional recursive call directly into the retail executable.
- `src/MAIN/menu/menu_tutorials.c`, `run_manual_happy_one_tutorial`: `!stopped` (2 places); `stopped` (2 places)
  Shift copied the shared tutorial loop template with stopped initialized to zero and identical branch bodies, and GCC 2.7.2 emitted the dead checks and duplicated exit prompt directly into the retail executable.

A test or loop the compiler removes whose presence still shapes the code around it. (1)

- `src/MAIN/dice/model_parse.c`, `init_mime_model`: `if (0) { copy_mime_model_normals(&mime_models[num], normal_buffer); parse_mime_normal_blocks(num, normal_data, &normal_mimes[num]); }`
  Normal MIMe pass is switched off; removing it changes register allocation.

A declaration nothing uses whose presence still changes how the compiler lays out the routine. (2)

- `src/lib/libgs/gs_137.c`, `GsSetRefView2L`: `GsRVIEW2 scaled;`; `MATRIX unused;`
  Sony compiled GsSetRefView2L with two unused local structs that occupy 64 bytes of the retail stack frame and shift subsequent frame offsets.

A declaration or form the original's code needs: each plainer one tried compiles differently. (2)

- `src/MAIN/player/pad_status.c`, `draw_pause_menu_options`: `{`
  Dead coordinate writes preserve register allocation on the pause-box tail.
- `src/MAIN/hud/status_panels.c`, `init_status_wheel`: `(&status_wheel.lines[i][j - 2])->r = 255;`
  The plain `.r` form compiles differently (the colour address must be a pointer sum).

## Kept with the cause not established

Each construct below is in the source because the original's bytes need it: every plainer form tried compiles differently, and why the compiler needs this one is not established. It stays as written until its cause is found. (5)

- `src/lib/libgs/gs_001.c`, `GsSortClear`: `clearPacket[buf].w = *(u_short *)&HWD0;`; `h = *(u_short *)&VWD0;`
  The original reads only the low halfword.
- `src/lib/libgs/gs_001.c`, `InitGeometry`: `clip->h = *(u_short *)&VWD0;`; `clip->w = *(u_short *)&HWD0;`; `extern volatile long HWD0, VWD0;`
  The original reads only the low halfword.

## Compiler Register-Allocation and Block-Shaping Constructs

### European Pause-Box Coordinate Updates (`src/MAIN/player/pad_status.c`)

In `draw_pause_menu_options` (`src/MAIN/player/pad_status.c`, under `#if DD_HAS_PAUSE_MENU_TEXT`), local variables `width`, `box_width`, `panel_width`, `box_x`, and `box_y` are updated in branches whose values appear dead or redundant before being overwritten. Retaining those exact assignments preserves GCC 2.7.2-970404 `-O3`'s basic-block structure through `flow`, `combine`, `global-alloc`, `sched2`, and `jump2` so that `width` stays in `$v0` and `box_width` stays in `$a2` immediately before `sw $s5, 16($sp)`.

### Non-Void Function Return Types (`MAIN` and `DEMO`)

105 void-body routines across `MAIN` and `DEMO` were converted cleanly to `void`; the remaining non-`void` routines (such as `draw_battle_hud_effects_pass`, `draw_fading_cursor_box`, `update_order_table_near_limit`, `update_order_table_far_limit`, `project_and_draw_visible_board_walls`, `draw_cached_board_walls`, `draw_puzzle_stage_and_selection_hud`, `dispatch_die_score_or_damage_popups`, `update_player_ai`, `seek_one_roll`, `draw_scaled_font_glyph`, `draw_scaled_palette_font_glyph`, `draw_rotated_palette_font_glyph`, `demo_begin_replay`, and `draw_scaled_score_digit`) empirically alter GCC 2.7.2 `-O3` instruction length or `$v0` reuse across caller/callee boundaries when changed to `void`.

### Single-Word `GTE_DEPTH` Holder and Stride-Offset Casts (`mesh_packets.c`, `effect_color.c`, `effect_setup.c`, `menu_setup.c`)

- `sort_mesh_f3`, `sort_mesh_f4`, and `sort_mesh_ft4` (`src/MAIN/fx/mesh_packets.c` and `src/DEMO/hud/mesh_packets.c`) wrap the GTE depth output in `struct GTE_DEPTH gte` (`include/dd/dice.h`) so `MEM_IN_STRUCT_P = 1` preserves the retail load-delay `nop` while eliminating all 49 strict-aliasing pointer puns.
- `draw_hud_slot_panels` (`src/MAIN/fx/effect_color.c`) and `demo_draw_hud_slot_panels` (`src/DEMO/hud/effect_setup.c`) retain `((POLY_F4 *)((char *)slot_panels[0].shadows + i * sizeof(struct EFFECT_HUD)))[j]` for the three RGB writes; direct `slot_panels[i].shadows[j]` allows GCC CSE to hoist the base register and shrinks both routines by 8 bytes.
- `link_menu_models` (`src/MAIN/menu/menu_setup.c`) retains `p = (GsDOBJ2 *)(offset + (u_long)models)` so GCC 2.7.2 preserves the retail `addu $s0, $s2, $s4` operand order; canonical C pointer addition swaps the register operands (`addu $s0, $s4, $s2`, 1-byte diff), and direct `menu_models[i]` indexing folds the two induction variables and shrinks by 20 bytes.

### Retail C89 Arity-Mismatch Call Sites (33 sites)

Shift compiled cross-unit calls without strict prototypes in scope, leaving 33 call sites in the shipped binaries that pass extra or omitted arguments (such as `submit_cached_flat_die_face` called with 3 of 4 args in `src/MAIN/dice/dice_draw.c`, `generate_random_puzzle_stage` called with 0 args in seven `default:` arms of `src/MAIN/puzzle/puzzle_stages.c`, `grade_result_metric` called with 2 of 4 args in `display_help.c`, and `cd_mute(0)` / `play_demo_sound_effect(n, vol)`). Canonical typed prototypes are kept in `include/dd/*.h` for all valid callers, and only these 33 retail-buggy sites cast to the retail call-site arity.

### Unused Stack Arrays Preserving Retail Frame Sizes

Several result and replay routines (`show_board_scatter_results`, `show_versus_round_results`, `run_multiplayer_winner_camera_sweep` in `src/MAIN/menu/game_mode_dispatch.c`; `play_demo_dice_scatter_outro`, `play_demo_versus_result_sweep`, `play_demo_multiplayer_result_sweep`, `play_demo_puzzle_stage_outro` in `src/DEMO/menu/game_mode_dispatch.c`; `demo_draw_replay` in `src/DEMO/attract/replay_events.c`) declare unused local stack arrays. Removing any single array shrinks `addiu $sp, $sp, -N` and shifts every subsequent stack offset in the retail prologue.

### Uninitialized Local Variables Preserved from Retail Code

Verified retail sites read local variables on paths where the original code did not initialize them; adding default initializers emits extra `move`/`li` instructions that break byte matching:

- `src/MAIN/player/input_history.c` and `src/DEMO/player/input_history.c` (`aggregate_input_has_all_buttons`, `get_combined_pad_state`)
- `src/DEMO/system.c` (`run_demo_mode` passing uninitialized `buffer` to `GsSetWorkBase` under `GAME_MODE_TRIAL`)
- `src/MAIN/board/board.c` (`find_direction_to_zero_board_value`)
- `src/DEMO/board/ai_pursuit.c` (`find_ai_cluster_exit_direction`)
- `src/MAIN/card/card_load_menu.c` (`build_card_save_header` stack copy in USA/EU static-icon save headers)

## Promotion-Sensitive K&R Definitions

All remaining K&R old-style function definitions (42 in `.c` units plus 6 in `src/MAIN/fragments/*.inc`, reduced from 246) take `short`, `u_short`, or `u_char` parameters where GCC 2.7.2 `-O3` depends on default-argument-promotion combined with callee narrowing (`sll`/`sra` or `andi`). Empirically verified against both ANSI narrow prototypes and ANSI `int` parameters with narrow locals: both alternatives alter emitted instruction bytes across `MAIN`, `MAIN_EU_UK`, `MAIN_EU_LANGS`, `SLUS`, and `DEMO1`.

## `goto` Statements and `volatile` Timeout Counters

- **`goto` statements** across 10 game units preserve exact branch target layout and loop-tail sharing in GCC 2.7.2 `-O3`:
  - `src/MAIN/`: `board/board.c` (`goto fallback;`), `menu/config_menu_control.c` (`goto finish;`), `puzzle/progress_records.c` (`goto done;`), `resource/resource_helpers.c` (`goto command;` / `cancel;` / `finish;`), `puzzle/trial_modes.c` (`goto do_init;` / `check_players;`).
  - `src/DEMO/`: `board/ai_pursuit.c` (`goto fallback;`), `dice/falling_die.c` (`goto do_init;` / `check_players;`), `menu/progress_records.c` (`goto done;`).
  - `src/MOVIE/movie.c` and `src/TITLE/title.c` (`goto loop;` in the MDEC stream kickoff routines via `src/shared/str_player.inc`), inherited verbatim from Sony's PsyQ STR sample.
- **`volatile u_long cnt = WAIT_TIME;` busy-wait loops** in `src/shared/str_player.inc` (included by `src/MOVIE/movie.c` and `src/TITLE/title.c`) prevent GCC `-O3` from hoisting or folding the MDEC hardware timeout spin loop.

## Linker (`PSYLINK` 2.73) `.bss` and `COMMON` Ordering

### Tentative `COMMON` Declarations in `SCES_013.12` (`src/SLUS/main.c`, `src/shared/cd.c`, `include/dd/cd.h`)

In Europe's `SCES_013.12`, `src/SLUS/main.c` retains tentative `COMMON` declarations for `world_angles`, `packets[2][120000]`, `ordering_tags[2][1024]`, `ordering_tables[2]`, `display_state`, `health_pending[5]`, `boot_font`, `resource_world`, `pad_input0[34]`, and `pad_input1[34]` (with `mode_configs[4]` in `src/shared/cd.c` and `toc`/`ginfo`/`atv` in `include/dd/cd.h`). Although `SCES` only references `boot_font`, `pad_input0`, and `pad_input1`, the remaining tentative definitions were left over from shared headers in Shift's EU boot build and control `PSYLINK` 2.73's `COMMON` placement intervals.

### Unreferenced BSS Spacer (`src/MAIN/puzzle/puzzle_control.c`)

`src/MAIN/puzzle/puzzle_control.c` (under `#if DD_HAS_TUTORIAL_PANEL`) retains `unsigned char puzzle_scale_reserved[64];`, an unreferenced 64-byte `.bss` object between the trailing particle scale array and `effect_demo_buttons[5]` present in `MAIN` (and absent from `DEMO1`–`4_EU`).

### Sony Runtime Library `SpuVmCur` Layout (`include/psyq/snd_vm.h`)

`LIBSND` modules under `src/lib/snd/` depend on the Sony PlayStation Programmer Tool Runtime Library 4.1 `0x20`-byte `SpuVmCur` struct (`include/psyq/snd_vm.h`) retaining `tone_min` (`+0x12`) and `tone_max` (`+0x13`), plus `-mhard-float` in the library build recipe to keep GCC 2.7.2's `loop.c` invariant-hoisting budget at 60 non-fixed registers ([building.md](building.md#toolchain-and-abi)).
