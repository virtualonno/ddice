# Release history

The 47 retail executables span three regional releases and two distinct engine lineages. Japan and North America share the 60 Hz NTSC path while diverging on controls, font rendering, and title/movie assets; Europe introduces a 50 Hz PAL boot chain, a 3D flag-die language selector, five localized `MAIN` images, shifted resident texture slots, and separately captured PAL attract sequences.

## Regional chronology

| Release | Serial | Build evidence | Mechanical difference |
| --- | --- | --- | --- |
| Japan | `SCPS-10051` | April 1998 disc image | BIOS Kanji ROM help, Circle confirm, Japanese assets (`DICE/N1.TIM`, `N2.TIM`) |
| North America | `SLUS-00672` | August 1998 disc image | 1bpp bitmap fonts (`bitmap_font_tall` with DOS residue), Cross confirm, `THQ1.STR` 512-line intro |
| Europe | `SCES-01312` | October 1998 disc image | PAL 50 Hz video, `MAIN/LANGS.EXE`, five localized `MAIN` images (`UK`, `FR`, `DE`, `IT`, `SP`) |

Europe's boot executable `SCES_013.12` retains the North America territory marker in its `PS-X EXE` header even though its runtime boot code calls `SetVideoMode(MODE_PAL)`, loads `TIM/WARNING.TIM`, and chains through `MAIN/LANGS.EXE`.

## Engine lineage

Japan and North America `DEMO1`–`DEMO4` use the earlier `src/DEMO/` snapshot, whereas the final game images build from `src/MAIN/`. Europe's attract executables link an intermediate PAL composition: `src/DEMO/DEMO_EU.LNK` pairs the `src/MAIN/` gameplay engine with `attract_start.c`, `attract_transition.c`, `attract_progress.c`, `replay_state.c`, `replay_events.c`, `recording_pal.c`, and `mode_select.c` from `src/DEMO/`. The PAL capture arrays in `src/DEMO/attract/recording_pal.c` are freshly recorded 50 Hz runs rather than reused NTSC captures from `src/DEMO/attract/recording.c`.

The PAL attract build retains 60 Hz input-hold thresholds through `DD_PAL_ATTRACT` while PAL `MAIN` scales gameplay timers to `VIDEO_HZ = 50`. Because of this split, frame counts cannot be compared directly between a PAL attract capture and a live PAL gameplay round.

## Timing and regional deltas

| Mechanism | NTSC MAIN | PAL MAIN | PAL DEMO |
| --- | ---: | ---: | ---: |
| `VIDEO_HZ` | 60 | 50 | 50 video fields |
| `DD_INPUT_HOLD_HZ` | 60 | 50 | 60 |
| sink duration | 480 frames | 400 frames | 400 frames |
| chain refill | 50 frames | 42 frames | 42 frames |
| Type-6 floor push | 13 frames | 11 frames | 13 frames |
| normal floor push | 17 frames | 15 frames | 17 frames |
| step off sinking die | 30 frames | 25 frames | 30 frames |

PAL Time Limited Trial retains several unscaled 60 Hz comparisons in `src/MAIN/puzzle/trial_modes.c`, including the startup reset check against `player_config->mode * 3600`. When a previous Trial state is active, the reset block can be skipped, and several Trial, Battle, Wars, and music fade counters keep their NTSC constants. In addition, `trial_rules[80]` in `src/MAIN/fragments/trial_rules.inc` carries the inverted PAL delay pair `{75, 85}` passed directly to `limitRange`.

## Content and media changes

Europe enlarges `TIM/FONTS.TIM` from 26,944 bytes to 32,832 bytes, moving every subsequent resident low-RAM slot upward by `0x1700` bytes (`include/dd/tim_slots.h`), and relocates CLUTs because the 511-line PAL framebuffer consumes lower VRAM rows. Ten localized `CHU` and `TECK1` movie streams consume disc capacity on the European release, trimming Red Book CD-DA Tracks 07, 11, and 12 by a combined 27,765,360 bytes relative to Japan and North America.

USA `MOVIE1`–`MOVIE4` grow to 163,840 bytes (160 KiB) compared to 159,744 bytes in Japan and 161,792 bytes in Europe due to the interlaced 512-line `THQ1.STR` playback path. Across the complete tree, 175 game/shared C units plus `src/shared/2mbyte.s` and 14 Sony Runtime Library 4.1 / `LIBSN` libraries reproduce all 47 executables byte for byte.

## Sources

| Source | Symbols and objects |
| --- | --- |
| `src/DEMO/attract/recording.c`, `src/DEMO/attract/recording_pal.c` | NTSC and PAL attract capture arrays |
| `src/DEMO/DEMO_EU.LNK` | PAL attract hybrid link order |
| `include/dd/main_config.h`, `include/dd/timing.h` | refresh, hold, and capability macros |
| `src/MAIN/puzzle/trial_modes.c`, `src/MAIN/fragments/trial_rules.inc` | PAL Trial timing and rule table |
| `include/dd/tim_slots.h` | regional resident-slot arithmetic (`+0x1700` EU shift) |
| `docs/build-identities.md` | complete 47-executable sizes and SHA-256 registry |
