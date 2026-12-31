---
schema: monograph.findings.v1
slug: build-provenance-and-media
title: Build provenance and disc media forensics
kind: media-forensics
status: evidenced
basis: [source, retail-media, toolchain]
builds: [usa, japan, europe]
order: 1
---

# Build provenance and disc media forensics

Across the three retail discs and 47 executables, binary artifacts preserve direct forensic evidence of Shift's 1998 build hosts, Sony's cross-compiler flags, and the disc-capacity tradeoffs required for five European languages.

## Host residue and compiler provenance

### USA MAIN retains a DOS environment block in `bitmap_font_tall`

The North America `MAIN.EXE` image carries Shift's DOS build-machine environment block and font-converter diagnostic strings inside the tail of `bitmap_font_tall`, starting at byte offset 18,858 (`DD_QUIRK_USA_DOS_ENV_BLOCK`). The captured bytes contain `PSYQ=`, `SN_PATH`, host include and library paths, converter tool names, and runtime error strings written by the bitmap extraction utility when generating the `unsigned short [1031][14]` table. Japan renders text from the PlayStation BIOS Kanji ROM and Europe links the smaller `bitmap_font_tall` table in `src/MAIN/font/font_data_eu.c`, so neither carries this DOS tail.

Basis: source, retail-media
Builds: usa
Proof: `src/MAIN/font/font_data.c`, `bitmap_font_tall`, `include/dd/config.h`

### Europe boot carries the North America PS-X EXE territory marker

The European boot executable `SCES_013.12` retains the North America territory identification string inside its `0x800`-byte `PS-X EXE` header even though its runtime startup calls `SetVideoMode(MODE_PAL)`, displays `TIM/WARNING.TIM`, and chains into `MAIN/LANGS.EXE`. The remaining 18 executables on the European disc carry the Europe territory header marker; no source claim is made about disc wobble license sectors.

Basis: source, retail-media
Builds: europe
Proof: `src/SLUS/main.c`, `docs/build-identities.md`

### `LIBTAP` carries NEWS-OS compiler provenance

The Multitap controller driver in `src/lib/libtap/tap.c` (`PS-X Control TAP Driver Ver 3.0`) belongs to a distinct compiler lineage from the GCC-built PsyQ 4.1 runtime libraries. Matching its exact object bytes across all 47 executables requires Sony NEWS-OS 4.2.1R `cc2.11` at `-O2 -G0` emitting ECOFF v1 rather than `CC1PSX` or GNU GCC 2.7.2, confirming its compiled C provenance rather than handwritten MIPS assembly.

Basis: toolchain, source
Builds: usa, japan, europe
Proof: `src/lib/libtap/tap.c`, `docs/building.md`

### Sony runtime loops retain `-mhard-float` code generation

Although the PlayStation MIPS R3000A has no floating-point coprocessor, Sony built `LIBGPU`, `LIBSPU`, `LIBGS`, `LIBSND`, and selected `LIBCD` modules (`BIOS`, `ISO9660`, `TOC`, `SYS`) with `-mhard-float`. Under GCC 2.7.2, enabling hardware floating-point registers changes `loop.c`'s invariant-hoisting register budget to 60 non-fixed registers, measurably altering integer loop register allocation and spill placement in purely integer runtime code. Game translation units under `src/MAIN/` and `src/DEMO/` do not use this flag.

Basis: toolchain, source
Builds: usa, japan, europe
Proof: `src/lib/`, `docs/building.md`

## Disc mastering and media budget

### Europe preserves sequential executable build timestamps

ISO9660 directory metadata on the European retail disc preserves a strict chronological mastering order for the boot and language chain: `SCES_013.12` precedes `MAIN/LANGS.EXE`, followed sequentially by `MAIN/UK.EXE`, `MAIN/FR.EXE`, `MAIN/DE.EXE`, `MAIN/IT.EXE`, and `MAIN/SP.EXE`. These timestamps record disc-mastering build order without making claims about individual source edit chronology.

Basis: retail-media
Builds: europe
Proof: `docs/build-identities.md`

### Europe trims three CD-DA tracks for localized movies

To fit ten localized `CHU` and `TECK1` MDEC movie streams into the European disc's Mode 2 sector budget, Red Book CD-DA Tracks 07, 11, and 12 are shorter on Europe than on Japan and North America by a combined 27,765,360 bytes. All other listed audio tracks keep identical lengths, and gameplay CD-DA track indices in `src/shared/cd.c` remain unchanged.

Basis: retail-media
Builds: japan, usa, europe
Proof: `docs/build-identities.md`, `src/shared/cd.c`

### Japan carries two unreferenced die textures

The Japanese disc ships `DICE/N1.TIM` and `DICE/N2.TIM` in its ISO9660 tree, yet `load_dice()` in `src/shared/cd.c` enumerates only the active colored, white, ice, stone, and translucent die textures and never reads either file. Both textures were removed before the North America and Europe disc masters.

Basis: source, retail-media
Builds: japan
Proof: `src/shared/cd.c`, `load_dice()`
