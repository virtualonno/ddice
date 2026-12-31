# Boot sequence, resident arena, and exec chain

The boot executable owns the one-time CD, SPU, display, and BIOS-patch setup. `LoadExec()` replaces the active executable above the resident low-RAM arena while the next image reuses TIM, TMD, VDF, VAB, packet, and language state left below it. Region defines change the graph, not the resident contract.

## Resident low RAM

`include/dd/tim_slots.h` places the resident arena from `0x80010000` through `0x8008ffff`. `SPU_VAB_HEAD_ADDR` is `0x80010000`; `TIM_PSY_ADDR` is `0x80012000`; `TMD_MENU_ADDR` is `0x80023000`; `TMD_DICE_ADDR` is `0x80024000`; `MIME_VERTEX_SCRATCH_ADDR` is `0x8002d000`; `VDF_CAT0_ADDR` is `0x80036000`; and `TIM_TITLE_ADDR` is `0x8003c000`. Dice and grid TIM slots follow, then `TIM_ALL_ADDR`, `TIM_AQUI_ADDR`, `TIM_ATTACKB_ADDR`, `TIM_BACK_ADDR`, and `TIM_FONTS_ADDR` at `0x8006dac8`. `SPU_VAB_BODY_STAGE_ADDR` is `0x80175000`, `HEAP3_BASE_ADDR` is `0x801e0000`, and boot splash staging is `0x801f0000`.

The Europe multilingual `FONTS.TIM` is larger. `TIM_HEAL1_ADDR` is therefore `TIM_FONTS_ADDR + 0x8040 + 8` when `DD_HAS_MULTI_LANGUAGE`, versus `+ 0x6940 + 8` in the smaller builds; every later derived slot is shifted by the difference, `0x1700`. The game does not relocate the old addresses at runtime; the regional header arithmetic selects the correct constants at compile time.

```memory-map
v1
title="Boot transfer and resident memory"
caption="Only the active executable and boot staging overlay are replaced."
region address=0x80010000..0x80090000 label="Resident low-RAM assets" note="512 KiB" fill=solid
region address=0x80090000..0x80200000 label="Current executable" note="LoadExec target" fill=light
overlay at=0x80175000 size=0x77620 label="PSYFORP.VB staging"
marker at=0x801FFFF0 label="Stack top"
```

## Boot image

`src/SLUS/main.c` selects PAL where required, resets callbacks, initializes CD, silences and then initializes SPU, loads boot graphics and the `PSYFORP` VAB, and calls `snd_init()`. `snd_init()` opens the VAB header at `SPU_VAB_HEAD_ADDR`, transfers the body from `SPU_VAB_BODY_STAGE_ADDR`, waits for completion, starts the sound system, and sets CD-DA volume. `exit_boot()` stops sound and pads, resets graphics, stops callbacks, calls `patch()`, and executes `DD_BOOT_NEXT` at `0x801ffff8` with stack argument `0x8000`.

`patch()` in `src/shared/patch.c` scans the BIOS ROM for the two-word MIPS stub `jr $ra; nop`, writes its address through `PSX_CD_PATCH_HOOK_ADDR` (`0x484`), and calls `_96_init()`. It saves the previous hook only once. This is the CD/LoadExec repair that every executable in the graph repeats before replacing itself.

## Regional graph

Japan begins at `SCPS_100.51`, reaches the movie/title path, and then loads the Japanese MAIN image. USA begins at `SLUS_006.72`, uses the THQ intro when `DD_HAS_THQ_512_INTRO`, and loads `MAIN.EXE` after the title/attract loop. Europe begins at `SCES_013.12`, runs the PAL language selector `MAIN/LANGS.EXE`, then `MOVIE1.EXE`, then `TITLE1.EXE`; the title writes one of UK, FR, DE, IT, or SP to the language handoff and the movie loads `MAIN/UK.EXE`, `MAIN/FR.EXE`, `MAIN/DE.EXE`, `MAIN/IT.EXE`, or `MAIN/SP.EXE`. Attract selection loads `DEMO1.EXE` through `DEMO4.EXE`; the PAL attract variants are `DEMO1_EU` through `DEMO4_EU`, built from the MAIN tree with `DD_PAL_ATTRACT`.

The complete retail disc contains 47 PS-X executables across the three regional graphs. The important invariant is not the count but the handoff: each transition uses the same load address and keeps the resident arena. `LANGS.EXE` stores a 16-word buffer with the language ID in word zero to VRAM rectangle `{960, 256, 16, 1}`; movie/title retrieve it with `StoreImage()` after `LoadExec()`.

`cd_disk_check()` has regional serial behavior: it first searches `DD_DISC_BOOT_FIRST`, then repeatedly searches `DD_DISC_BOOT` while the result is `-1`, and sets `disk_type` based on whether a boot file is found. The Europe boot retains the North American territory marker in its PS-X header while selecting PAL and the language graph in source.

`LoadExec` replaces code, not the low-RAM asset service. The BIOS hook, 0x80010000–0x8008ffff resident layout, and VRAM language rectangle are the real ABI between the 47 images.

## Sources

| Source | Symbols |
| --- | --- |
| `src/SLUS/main.c` | boot `main()`, `snd_init()`, `exit_boot()` |
| `include/dd/tim_slots.h` | resident addresses |
| `src/shared/patch.c` | `patch()` |
| `src/shared/cd.c` | CD check, asset preload, `cd_play()` |
| `src/MAIN/lang/language_select.c` | language handoff |
| `src/MOVIE/movie.c`, `src/TITLE/title.c` | downstream `LoadExec` graph |
