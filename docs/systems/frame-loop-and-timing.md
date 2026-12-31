# Frame loop, pacing accumulator, and ordering tables

The frame loop owns the VBlank boundary, pad history, game-mode callbacks, packet buffers, and display swap. `VIDEO_HZ` changes the refresh-scaled counters, while `DD_CUE()` converts selected 60 Hz tutorial cues; speed remains a separate simulation control.

## Main cadence

`src/MAIN/system.c`, `game_setup.c`, `fragments/frame_loop.inc`, and `main.c` establish the loop. A pass advances input history, dispatches player/mode updates, updates falling and sinking dice, builds effects and packets, sets the active work base, then reaches `VSync(0)`, `ResetGraph(1)`, and `GsSwapDispBuff()`. The ordering table is drawn after the clear packet is submitted. The same double-buffer ownership appears in the DEMO system path.

`ginfo.frame` counts whole video frames. `ordering_tables[2]` and `packets[2][120000]` alternate with the active display buffer. `ot_first` and `ot_limit` select the depth interval to compact; they are not the simulation speed. `fragments/restart_game.inc` and the DEMO restart path reinitialize the mode boundary rather than creating a second loop.

```memory-map
v1
title="Double-buffered ordering-table work area"
caption="Each display buffer owns one 1,024-tag ordering table (4 KiB) and one 120,000-byte packet arena."
region address=0x00000000..0x00001000 label="Ordering table 0" note="1,024 tags (4 KiB)" fill=light
region address=0x00001000..0x0001E4C0 label="Packet arena 0" note="120,000 B" fill=solid
region address=0x0001E4C0..0x0001F4C0 label="Ordering table 1" note="1,024 tags (4 KiB)" fill=light
region address=0x0001F4C0..0x0003C980 label="Packet arena 1" note="120,000 B" fill=solid
marker at=0x00000000 label="ot_first / active bucket range"
marker at=0x00001000 label="packet work base 0"
```

## NTSC, PAL, and cues

`include/dd/main_config.h` defines `VIDEO_HZ = 60`, `DISPLAY_LINES = 480`, `SPEED_DEFAULT = 54`, `SPEED_MIN = 50`, and `SCREEN_Y_DEFAULT = 0` for NTSC. PAL defines `VIDEO_HZ = 50`, `DISPLAY_LINES = 511`, `SPEED_DEFAULT = 65`, `SPEED_MIN = 60`, and `SCREEN_Y_DEFAULT = -1`. `DD_VIDEO_PAL` selects the video mode; it does not automatically scale every literal counter.

`DD_CUE(tick)` is `(tick) * VIDEO_HZ / 60`. Tutorial and manual scripts use it for cue positions, while per-animation tick parameters and the flashing pointer phase are not universally rescaled. The PAL Time Limited Trial source still uses `player_config->mode * 3600` in the Trial start/finish path, so a nominal 3600-frame limit is 72 seconds at 50 Hz rather than the NTSC 60 seconds. That is a retained literal-frame bug.

`DD_INPUT_HOLD_HZ` in `player_move.c` is `60` for `DD_PAL_ATTRACT` and `VIDEO_HZ` otherwise. Therefore PAL attract retains 60 Hz push and step counts even though its display refresh is PAL; PAL MAIN uses 50 Hz counts.

## Speed and unlocks

`display_state.speed` is validated between `SPEED_MIN` and `2 * SPEED_MIN - 1`. Movement uses `1060 / display_state.speed` as its cell-time divisor; the speed option therefore changes roll interpolation and timer cadence. `SPEED_MIN` through the upper tier are not simply all selectable at boot: the menu logic unlocks higher speed tiers by rank/progression, while validation clamps a loaded value into the legal range.

Sink timers use `8 * VIDEO_HZ`; half-transparency uses `4 * VIDEO_HZ`. Trial rules contain regional frame tables, and some trial/tutorial paths retain literal 60 Hz comparisons. The correct model is not “PAL is NTSC divided by 1.2”; each source counter must be classified as `VIDEO_HZ`, `DD_CUE`, `DD_INPUT_HOLD_HZ`, or a literal.

VBlank cadence, simulation speed, hold timing, and tutorial cues are four different clocks. Matching requires preserving the source's choice for each counter, including the 3600-frame PAL Trial defect.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/system.c`, `fragments/frame_loop.inc`, `main.c` | main frame cadence |
| `src/MAIN/menu/game_setup.c`, `fragments/restart_game.inc` | initialization/restart boundary |
| `include/dd/main_config.h`, `include/dd/timing.h` | refresh, speed, cue constants |
| `src/MAIN/player/player_move.c` | `DD_INPUT_HOLD_HZ` |
| `src/MAIN/puzzle/trial_modes.c`, `trial_rules.h` | literal and table-driven timing |
| `src/MAIN/fx/ordering_table.c` | OT compaction |
