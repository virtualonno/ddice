---
schema: monograph.findings.v1
slug: regional-divergence-and-pal-timing
title: Regional divergence and PAL timing
kind: regional-delta
status: evidenced
basis: [source, build-diff]
builds: [usa, japan, europe]
order: 2
---

# Regional divergence and PAL timing

Adapting *XI [sai]* from 60 Hz NTSC-J to North America and five-language 50 Hz PAL introduced localized caption drift, mixed-locale selector artifacts, unscaled 60 Hz timer thresholds, and regional video-player divergences preserved verbatim in the matched tree.

## Localization and selector artifacts

### Western builds swap the `XI [sái]` menu die and add a confirm prompt

North America and Europe clear `DD_TITLE_XI` and enable `DD_HAS_PRESS_PROMPT` in `include/dd/config.h`. Alongside loading the Western three-die `DEVIL DICE` title mesh in place of Japan's single `XI [sái]` cube on the unfolded-cube main menu, `draw_title_mode_caption()` in `src/MAIN/fragments/title_caption.inc` draws the bottom-left `PRESS ;` (Cross glyph) prompt at `(-260, 200)` only when `DD_HAS_PRESS_PROMPT` is enabled.

Basis: source, build-diff
Builds: japan, usa, europe
Proof: `include/dd/config.h`, `src/MAIN/fragments/title_caption.inc`, `draw_title_mode_caption()`
Figure: (a) japan-xi-main-menu; (b) usa-devil-dice-main-menu

### PAL DEMO links a mid-localization caption table

Europe's attract executables (`DEMO1`–`4_EU`) link `include/dd/locale/menu_text_pal_demo.h`, a 136-entry, 16-column caption table captured midway through localization, whereas the final European `MAIN` images link 158-entry, 25-column tables such as `include/dd/locale/menu_text_uk.h`. Because later captions were inserted ahead of existing indices, attract-mode callers referencing higher indices display shifted or truncated labels independently of the fresh 50 Hz pad recordings in `src/DEMO/attract/recording_pal.c`.

Basis: source, build-diff
Builds: europe, usa
Proof: `include/dd/locale/menu_text_pal_demo.h`, `include/dd/locale/menu_text_uk.h`

### `MAIN/LANGS.EXE` contains an unreachable mixed-locale game engine

Europe's 3D flag-die language selector (`MAIN/LANGS.EXE`) links an entire copy of the `MAIN` gameplay engine that can never execute after `language_select.c` writes the 1-based language ID into offscreen VRAM (`DD_LANGUAGE_RECT`) and hands off to `MOVIE1.EXE` via `LoadExec()`. That dormant configuration mixes English menu strings, French help text, and Italian player-prefix constants inside one executable.

Basis: source
Builds: europe
Proof: `src/MAIN/lang/language_select.c`, `include/dd/locale.h`
Figure: europe-pal-language-select

### European staff-roll iteration reads one stack row past the table

In European `MAIN` builds, `run_staff_roll()` iterates using an inclusive upper bound (`<= 135`) over the local credits table populated from `include/dd/locale/staff_scee.h`, which holds exactly 135 rows (`0..134`), causing the final pass to read one 30-byte row past the end of the stack array. Japan and North America ship 103 rows with terminal index 102 and remain strictly in bounds.

Basis: source, build-diff
Builds: europe, usa, japan
Proof: `src/MAIN/dice/dice_cleanup.c`, `run_staff_roll()`, `include/dd/locale/staff_scee.h`

### Spanish pause text preserves the `BMG` typo

The Spanish localization table in `include/dd/locale.h` spells the pause-menu background-music label as `BMG` instead of `BGM` under `DD_PAUSE_LABELS`. The typo is confined to `MAIN/SP.EXE`; the other four European languages spell the label normally.

Basis: source
Builds: europe
Proof: `include/dd/locale.h`, `DD_PAUSE_LABELS`

### European language dispatch falls through if `LoadExec()` returns

Both `src/MOVIE/movie.c` and `src/TITLE/title.c` select the localized `MAIN/{UK,FR,DE,IT,SP}.EXE` target through a `switch` statement whose language cases omit `break` and `default`. Under normal BIOS execution `LoadExec()` replaces the active image and never returns; if a load ever failed and returned, execution would fall through each subsequent language case and finish by retrying `MAIN/UK.EXE`.

Basis: source
Builds: europe
Proof: `src/MOVIE/movie.c`, `src/TITLE/title.c`

## PAL 50 Hz timing and regional video paths

### PAL Time Limited Trial can skip its reset block

In `src/MAIN/puzzle/trial_modes.c`, `update_trial_die_spawn_with_forty_die_limit()` compares the live frame counter against the unscaled 60 Hz threshold `player_config->mode * 3600` even though PAL `MAIN` initializes the round timer from `VIDEO_HZ = 50`. As a result, a PAL Time Limited Trial can skip its initial reset block and inherit `trial_stage` or `trial_delay` from an earlier round; several neighboring Trial, Battle, Wars, and music-fade counters in `src/MAIN/fragments/frame_loop.inc` retain unscaled 60 Hz constants as well.

Basis: source, build-diff
Builds: europe, usa, japan
Proof: `src/MAIN/puzzle/trial_modes.c`, `src/MAIN/fragments/frame_loop.inc`, `include/dd/timing.h`
Figure: europe-pal-uk-gameplay

### PAL Trial rule 81 has an inverted delay range

In `src/MAIN/fragments/trial_rules.inc`, the PAL arm of `trial_rules[80]` stores `{75, 85, ...}` where the minimum delay exceeds the maximum delay. Because the runtime passes both values straight to `limitRange` without normalizing their order, PAL Trial level 81 evaluates an inverted clamp compared to the equal NTSC pair.

Basis: source, build-diff
Builds: europe, usa, japan
Proof: `src/MAIN/fragments/trial_rules.inc`, `trial_rules`

### USA TITLE links the unused 512-line movie player

North America `TITLE1`–`4` link the 24-bit interlaced 512-line stream decoder `play_interlaced_movie()` shared via `src/shared/str_player.inc`, even though the 512-line `THQ1.STR` intro is played exclusively by `MOVIE1`–`4`. Neither Japan nor Europe links the interlaced decoder into its title executables because neither release ships `THQ1.STR`.

Basis: source, build-diff
Builds: usa, japan, europe
Proof: `src/TITLE/title.c`, `src/shared/str_player.inc`, `play_interlaced_movie()`
