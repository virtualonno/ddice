# Attract-mode replays and recorder

The attract executable is a compiled input-and-spawn trace wrapped in the normal board/die renderer, not a movie file. DEMO1–4 use standalone DEMO objects; PAL DEMO1–4_EU use MAIN-tree code with `DD_PAL_ATTRACT` and separate PAL recording arrays.

## Executable families

`DEMO1` through `DEMO4` are standalone attract executables linked by `src/DEMO/DEMO.LNK`. The PAL Europe variants use `DEMO_EU.LNK` and compile the MAIN-tree attract configuration with `DD_PAL_ATTRACT`; they are not simply the NTSC images with a video-mode bit changed. The selector in `src/MOVIE/movie.c` and `src/TITLE/title.c` takes `MOVIE_NO % 4` and loads the corresponding demo image after the attract movie.

DEMO's board, die model, display, popup, player animation, and mode dispatch files preserve the older snapshot. PAL attract reuses the MAIN naming and many shared implementations but keeps the attract recording and timing branches. This explains why a DEMO symbol can have a MAIN twin while the object manifests still differ.

## Recorded input and spawns

`recording.c` holds the NTSC 60 Hz pad arrays and `recording_pal.c` holds freshly recorded PAL 50 Hz arrays. `replay_events.c` decodes event boundaries and `replay_state.c` advances the playback state. Pad scripts are consumed as synthetic history words; spawn scripts are `DEMO_RECORDED_SPAWN { int frame, x, y, value; }` records that place a die at a fixed frame and orientation. The built-in recorder remains linked: `scr_pad`, `scr_gen_*`, and `demo_save_recording` can capture and write recordings, but retail attract playback uses the compiled arrays.

The recording object manifests retain post-sentinel dead tails. A sentinel ends the active script, but the array storage and the routines after the sentinel remain linked, so an image-size or symbol-table investigation must not interpret every tail entry as a played frame.

## Playback transaction

Attract setup initializes the board, players, and replay state, then each frame lets `replay_events.c` inject pad and spawn events before normal `update_*` routines. A recorded player still passes through `input_history.c`, movement, rider transfer, die rolls, matching, and popup dispatch. If no scripted event is present, the DEMO CPU/idle path can produce a fallback input. `recording_pal.c` is not resampled from NTSC: its frames are at the PAL cadence.

The movie/title executable chooses the demo image only after the STR loop returns. `DEMO` then runs its own menu/restart and replay state. The divergence is architectural: MAIN gameplay and DEMO attract each own their source copies where behavior differs, while identical files may be linked/shared by command file order.

A replay is a deterministic source-level input/spawn stream. The PAL arrays, standalone DEMO manifests, sentinel tails, and older state files are all part of the retail architecture.

## Sources

| Source | Symbols |
| --- | --- |
| `src/DEMO/DEMO.LNK`, `DEMO_EU.LNK` | object manifests |
| `src/DEMO/attract/recording.c`, `recording_pal.c` | NTSC/PAL scripts and recorder |
| `src/DEMO/attract/replay_events.c`, `replay_state.c` | playback state |
| `include/dd/demo.h` | `DEMO_RECORDED_SPAWN` |
| `src/DEMO/board/ai_pursuit.c`, `input_history.c` | fallback input paths |
| `src/MOVIE/movie.c`, `src/TITLE/title.c` | demo executable selection |
