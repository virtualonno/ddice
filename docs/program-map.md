# Program map

Devil Dice is structured as a 47-executable PlayStation `LoadExec` chain. Each `LoadExec` replaces the active `PS-X EXE` at `0x80090000`, while the boot-loaded resident asset arena at `0x80010000`–`0x8008FFFF` and the uploaded SPU waveform bank (`PSYFORP.VB`) remain resident across executable boundaries. The source tree reconstructs 175 game and shared C units organized into subsystem directories under `src/MAIN/` and `src/DEMO/`, one shared SN Systems CRT startup assembly unit (`src/shared/2mbyte.s`), and all 14 Sony PlayStation Programmer Tool Runtime Library 4.1 / `LIBSN` families under `src/lib/`.

## Hardware envelope and ownership

The game targets the 33.8688 MHz MIPS R3000A with 2 MiB of main RAM, 1 MiB of 1024×512 16-bit VRAM, 512 KiB of SPU RAM, a 1 KiB scratchpad at `0x1F800000`, the GTE coprocessor, MDEC, DMA channels, and a 2× CD-ROM drive. NTSC executes at 60 Hz and PAL executes at 50 Hz; the engine separates fixed resident assets, replaceable executables, double-buffered GPU packet arenas, and refresh-dependent simulation counters across regional builds.

```memory-map
v1
title="PlayStation main RAM and LoadExec arena"
caption="The boot preload survives executable replacement; the active PS-X EXE does not."
region address=0x80000000..0x80010000 label="BIOS and kernel" note="64 KiB" fill=hatch
region address=0x80010000..0x80090000 label="Resident asset arena" note="512 KiB" fill=solid
region address=0x80090000..0x80200000 label="Active PS-X EXE and stack" note="1.4375 MiB" fill=light
overlay at=0x80175000 size=0x77620 label="PSYFORP.VB staging"
marker at=0x801E0000 label="HEAP3_BASE_ADDR"
marker at=0x801F0000 label="BOOT_SPLASH_STAGE_ADDR"
marker at=0x801FFFF0 label="Stack top"
```

The resident arena is partitioned by fixed address macros in `include/dd/tim_slots.h`, not by a dynamic allocator. `PSYFORP.VH` occupies `0x80010000`; `GRID/PSY.TIM` begins at `0x80012000`; `MENU.TMD`, `DICE.TMD`, MIME vertex scratch (`0x8002D000`–`0x80036000`), `CAT0.VDF`, localized title/selector textures, die face `TIM`s, grid tile `TIM`s, and HUD/font `TIM`s follow.

```memory-map
v1
title="Resident asset slots"
caption="Fixed low-RAM slots are addressed by shared macros in include/dd/tim_slots.h."
region address=0x80010000..0x80012000 label="PSYFORP.VH" note="6,176 B" fill=solid
region address=0x80012000..0x80023000 label="GRID/PSY.TIM" note="66,080 B" fill=light
region address=0x80023000..0x80024000 label="MENU.TMD" note="menu mesh" fill=white
region address=0x80024000..0x8002D000 label="DICE.TMD" note="36 KiB" fill=light
region address=0x8002D000..0x80036000 label="MIME vertex scratch" note="36 KiB" fill=hatch
region address=0x80036000..0x8003C000 label="CAT0.VDF" note="23,852 B" fill=light
region address=0x8003C000..0x8004D000 label="TITLE or LANGS TIM" note="language handoff" fill=white
region address=0x8004D000..0x80050FF0 label="DICE TIM slots" note="faces and symbols" fill=light
region address=0x80050FF0..0x80062928 label="GRID TIM slots" note="tiles and gallery" fill=light
region address=0x80062928..0x80090000 label="UI TIM slots" note="font, HUD, results" fill=white
marker at=0x8006DAC8 label="TIM_FONTS_ADDR"
```

## Executable chain

The boot family (`src/SLUS/main.c`, linked with `src/shared/cd.c`, `src/shared/patch.c`, `src/shared/tim.c`, and `src/shared/2mbyte.s`) preloads the resident arena and hands off control. Japan and North America chain directly to `MOVIE1.EXE`; Europe first launches `MAIN/LANGS.EXE`, writes the chosen 1-based language ID into offscreen VRAM rectangle `DD_LANGUAGE_RECT = {960, 256, 16, 1}`, and then chains to the movie family. `TITLE1`–`TITLE4` launch `MAIN` on Start and `DEMO1`–`DEMO4` on timeout or attract input; demos return to the title family while `MAIN` returns to the movie family on exit or attract timeout.

```mermaid
flowchart LR
    BOOT["SCPS_100.51 / SLUS_006.72 / SCES_013.12"] --> MOVIE["MOVIE1..4"]
    BOOT --> LANGS["MAIN/LANGS.EXE, Europe only"]
    LANGS -->|"VRAM language word"| MOVIE
    MOVIE --> TITLE["TITLE1..4"]
    TITLE -->|"Start"| MAIN["MAIN or MAIN/{UK,FR,DE,IT,SP}"]
    TITLE -->|"timeout"| DEMO["DEMO1..4"]
    DEMO --> TITLE
    MAIN -->|"exit or attract timeout"| MOVIE
```

Every transition calls `patch()` (`src/shared/patch.c`) before `LoadExec()`. The patch locates the BIOS return stub, writes it through the kernel pointer consumed by `LoadExec()`, and invokes `_96_init()` so the next CD-ROM open starts with clean ISO9660 state. Downstream executables hot-attach the boot-uploaded SPU waveform bank with `SsInitHot()`, `SsVabOpenHead()`, and `SsVabFakeBody(0)`.

## Source tree and chapter map

The 175 game/shared C units partition cleanly into `src/SLUS/` (1), `src/shared/` (3), `src/TITLE/` (1), `src/MOVIE/` (1), `src/MAIN/` (105 across 12 domain directories plus `main.c`, `system.c`, `render.c`), and `src/DEMO/` (64 across 6 domain directories plus `main.c`, `system.c`, `cd.c`). Each unit is owned by exactly one of the 17 subsystem chapters below.

| Chapter | Source seam | Coverage |
| --- | --- | ---: |
| [Boot sequence, resident arena, and exec chain](systems/boot-and-exec-chain.md) | `src/SLUS/`, `src/shared/`, `src/MAIN/lang/` | 12 C + 1 S |
| [Frame loop, pacing accumulator, and ordering tables](systems/frame-loop-and-timing.md) | `src/MAIN/{main,system}.c`, `src/MAIN/menu/game_setup.c`, `src/MAIN/fx/ordering_table.c`, `src/DEMO/{main,system}.c`, `src/DEMO/menu/menu_restart.c` | 7 C |
| [3D scene rendering, camera, and VRAM layout](systems/rendering-and-vram.md) | `src/MAIN/render.c`, `src/MAIN/{dice,fx,hud,resource}/`, `src/DEMO/{board,dice,hud,menu,player}/` | 15 C |
| [Character MIME vertex-morph animation](systems/character-mime-animation.md) | `src/MAIN/dice/model_*.c`, `src/MAIN/player/player_actions.c`, `src/DEMO/player/player_animation.c` | 5 C |
| [Resident VAB sound effects and Red Book CD-DA](systems/audio-and-cd-da.md) | `src/shared/cd.c`, `src/MAIN/hud/sound_loop.c`, `src/DEMO/cd.c`, `src/DEMO/hud/sound_effects.c` | 4 C |
| [MDEC movie and title stream players](systems/mdec-movies-and-title.md) | `src/MOVIE/movie.c`, `src/TITLE/title.c`, `src/shared/str_player.inc` | 2 C |
| [Memory Card driver and dual-copy save format](systems/memory-card-and-saves.md) | `src/MAIN/card/` | 2 C |
| [Multitap input, history ring, and hold thresholds](systems/input-and-multitap.md) | `src/MAIN/player/{input_*,pad_status}.c`, `src/DEMO/player/{input_history,pad_status}.c` | 5 C |
| [Board grid, die orientation, and player movement](systems/board-dice-and-movement.md) | `src/MAIN/{board,dice,player,puzzle}/`, `src/DEMO/{board,dice,player}/` | 20 C |
| [Connected-component matching, chains, and scoring](systems/matching-chains-and-scoring.md) | `src/MAIN/{board,dice,player,score}/`, `src/DEMO/{dice,menu,player}/` | 10 C |
| [Mode rules, die spawning, and difficulty tables](systems/game-modes-and-spawning.md) | `src/MAIN/{board,menu,puzzle}/`, `src/DEMO/menu/` | 12 C |
| [Puzzle mode and seeded random stages](systems/puzzle-mode-and-random-stages.md) | `src/MAIN/{board,puzzle,resource}/`, `src/DEMO/{board,menu}/` | 7 C |
| [Computer opponent heuristics](systems/cpu-opponents.md) | `src/MAIN/board/board.c`, `src/DEMO/board/ai_pursuit.c` | 2 C |
| [Score popups, particles, and HUD panels](systems/hud-effects-and-popups.md) | `src/MAIN/{font,fx,hud,player,score}/`, `src/DEMO/hud/` | 28 C |
| [Menus, interactive tutorials, and gallery unlocks](systems/menus-tutorials-and-gallery.md) | `src/MAIN/{board,dice,menu,puzzle,resource}/`, `src/DEMO/{menu,player}/` | 23 C |
| [Font engines, Kanji ROM, and localization](systems/fonts-text-and-localization.md) | `src/MAIN/{font,hud}/`, `src/DEMO/hud/` | 14 C |
| [Attract demos, replay scripts, and retail recorder](systems/attract-replays-and-recorder.md) | `src/DEMO/attract/` | 7 C |

## Ownership ledger

The ledger below partitions all 175 game/shared C translation units (plus `src/shared/2mbyte.s`) without double-counting any file.

| Chapter | Owned source paths | Count |
| --- | --- | ---: |
| Boot sequence | `src/SLUS/main.c`, `src/shared/{patch,tim}.c`, `src/shared/2mbyte.s`, `src/MAIN/lang/{language_select,flag_camera,flag_font,flag_labels,flag_manual,flag_options,flag_results,flag_selection,flag_transitions}.c` | 12 C + 1 S |
| Frame loop | `src/MAIN/{main,system}.c`, `src/MAIN/menu/game_setup.c`, `src/MAIN/fx/ordering_table.c`, `src/DEMO/{main,system}.c`, `src/DEMO/menu/menu_restart.c` | 7 C |
| Rendering | `src/MAIN/render.c`, `src/MAIN/hud/display.c`, `src/MAIN/dice/{dice_models,dice_draw,dice_setup}.c`, `src/MAIN/fx/mesh_packets.c`, `src/MAIN/resource/{resource_camera,resource_camera_debug}.c`, `src/DEMO/hud/{display,mesh_packets}.c`, `src/DEMO/dice/{dice_models,dice_draw}.c`, `src/DEMO/board/board_walls.c`, `src/DEMO/player/player_depth_render.c`, `src/DEMO/menu/resource_camera_debug.c` | 15 C |
| Character MIME | `src/MAIN/dice/{model_parse,model_mime,model_restore}.c`, `src/MAIN/player/player_actions.c`, `src/DEMO/player/player_animation.c` | 5 C |
| Audio and CD-DA | `src/shared/cd.c`, `src/MAIN/hud/sound_loop.c`, `src/DEMO/cd.c`, `src/DEMO/hud/sound_effects.c` | 4 C |
| MDEC movies and title | `src/MOVIE/movie.c`, `src/TITLE/title.c` | 2 C |
| Memory Card | `src/MAIN/card/{card,card_load_menu}.c` | 2 C |
| Input and Multitap | `src/MAIN/player/{input_history,input_refresh,pad_status}.c`, `src/DEMO/player/{input_history,pad_status}.c` | 5 C |
| Board and movement | `src/MAIN/player/{player_move,player_bounds}.c`, `src/MAIN/dice/{dice_queries,falling_die}.c`, `src/MAIN/puzzle/{puzzle_control,puzzle_projection}.c`, `src/MAIN/board/board_control.c`, `src/DEMO/board/{grid_motion,die_control,die_math,die_push,die_relocate,die_roll,die_state,die_try_push}.c`, `src/DEMO/player/{player_bounds,player_queries,player_lifecycle}.c`, `src/DEMO/dice/{dice_queries,falling_die}.c` | 20 C |
| Matching and scoring | `src/MAIN/player/player_flags.c`, `src/MAIN/dice/dice_cleanup.c`, `src/MAIN/score/{round_score_compare,round_tallies,result_grades}.c`, `src/MAIN/board/stage_completion.c`, `src/DEMO/player/player_flags.c`, `src/DEMO/dice/dice_cleanup.c`, `src/DEMO/menu/{result_grades,mode_results}.c` | 10 C |
| Modes and spawning | `src/MAIN/puzzle/{trial_modes,progress_records}.c`, `src/MAIN/menu/{game_mode_dispatch,game_mode_control,mode_transition}.c`, `src/MAIN/board/{preset_one_limits,preset_two_limits,preset_three_limits}.c`, `src/DEMO/menu/{game_mode_dispatch,mode_transition,mode_select,progress_records}.c` | 12 C |
| Puzzle and random stages | `src/MAIN/puzzle/{puzzle_stages,progress_flags}.c`, `src/MAIN/board/stage_editor.c`, `src/MAIN/resource/resource_helpers.c`, `src/DEMO/board/{stage_preview,stage_select}.c`, `src/DEMO/menu/puzzle_result.c` | 7 C |
| CPU opponents | `src/MAIN/board/board.c`, `src/DEMO/board/ai_pursuit.c` | 2 C |
| HUD and effects | `src/MAIN/score/{score_popups,score_flash,score_pending,popup_spawn,popup_draw,popup_text}.c`, `src/MAIN/fx/{effect_color,effect_packets,particle_draw,spark_quads,sprite_setup}.c`, `src/MAIN/hud/{banner,notice_draw,number_draw,hud_passes,hud_projection,status_panels}.c`, `src/MAIN/player/{player_alerts,player_labels,player_markers}.c`, `src/MAIN/font/exhibition_text.c`, `src/DEMO/hud/{banner,effect_setup,hud_projection,notice_draw,popup_draw,popup_spawn,sprite_setup}.c` | 28 C |
| Menus and gallery | `src/MAIN/menu/{menu_setup,menu_camera,menu_zoom,menu_transitions,menu_labels,menu_tutorials,game_type_menu,config_menu_control,manual,manual_menu_control}.c`, `src/MAIN/board/board_menu.c`, `src/MAIN/resource/{resource_menu,resource_join}.c`, `src/MAIN/puzzle/{gallery,puzzle_examples}.c`, `src/MAIN/dice/dice_examples.c`, `src/DEMO/menu/{menu_camera,menu_zoom,menu_transitions,game_type_labels,resource_menu,practice_settings}.c`, `src/DEMO/player/player_join.c` | 23 C |
| Fonts and localization | `src/MAIN/font/{menu_text,font_data,font_data_eu,font_draw,font_scaled_digits,font_strings,glyphs,help_text,help_text_eu}.c`, `src/MAIN/hud/{display_help,display_messages}.c`, `src/DEMO/hud/{display_help,font_draw,glyphs}.c` | 14 C |
| Attract and recorder | `src/DEMO/attract/{attract_start,attract_transition,attract_progress,replay_state,replay_events,recording,recording_pal}.c` | 7 C |

## Sony Runtime Library 4.1 and `LIBSN` families

The 14 library directories under `src/lib/` reconstruct the linked Sony PlayStation Programmer Tool Runtime Library 4.1 families (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libds`, `libgs`, `press`, `snd`, `spu`, and NEWS-OS `cc 2.11`-built `libtap`) alongside SN Systems' `libsn`, totaling 214 C units and 123 assembly units inventoried in [assembly inventory](assembly.md) and [building](building.md).
