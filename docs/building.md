# Building

Every Devil Dice executable builds from source using the original PlayStation toolchain shape: SN Systems PsyQ 4.1 (`CPPPSX`, `CC1PSX` `cygnus-2.7.2-970404` at `-O3 -G8` with unsigned `char`, `ASPSX` 2.67, `DMPSX` 3.03), Sony Runtime Library 4.1 GCC 2.7.2 and NEWS-OS 4.2.1R `cc2.11` (`LIBTAP:TAP`), and `PSYLINK` 2.73. All 14 runtime libraries under `src/lib/` are verified from source under the full period Unix/DOS compiler recipes, while standalone `build.sh` runs in `kit-libraries` mode (compiling all 176 game/startup units from source, linking against user-supplied SHA-256-verified PsyQ 4.1 `.LIB` archives because Sony's Unix library compilers and NEWS-OS `cc2.11` were not shipped in the retail kit, and verifying all 47 output SHA-256 digests against the retail discs).

## Toolchain and ABI

Game C units compile with `CC1PSX` (GCC 2.7.2, `cygnus-2.7.2-970404`) at `-O3 -G8` with unsigned `char`, assemble with `ASPSX` 2.67, and link with `PSYLINK` 2.73 (shipped with PsyQ 4.3; PsyQ 4.1's `PSYLINK` 2.60 lays out `COMMON` symbols differently). Startup is either SN Systems' `2MBYTE.OBJ` (`src/shared/2mbyte.s`) or `LIBSN`. The 14 linked Sony PsyQ 4.1 Runtime Libraries under `src/lib/` compile from source with GCC 2.7.2 (`-O2 -G0 -fsigned-char -mmips-as`, plus `-mhard-float` for `LIBGPU`, `LIBSPU`, `LIBGS`, `LIBSND`, and `LIBCD:{BIOS,ISO9660,TOC,SYS}`), PsyQ 3.5/3.3 DOS for `LIBSN`, and Sony NEWS-OS 4.2.1R `cc2.11` (`-O2 -G0`, ECOFF v1) for `LIBTAP:TAP`.

`-G8` makes small data and `$gp`-relative addressing depend on translation-unit visibility. At `-O3`, same-file callees can inline, so translation-unit boundaries and definition order are byte-producing inputs. Uninitialized globals become `COMMON` symbols ordered by `ASPSX`'s 8-bit name hash (`sum(bytes) mod 256`) and placed by `PSYLINK` 2.73 after each object's `.bss`.

## Verifying with `build.sh`

No original disc images, executables, or Sony SDK files ship in the public repository. The build tables in `config/devildice/` declare every pinned tool, header, flag, kit library archive, and output executable by SHA-256. Run `sh build.sh` with your copies of the pinned PsyQ 4.1/4.3 tools, headers, and `.LIB` archives to verify all inputs by SHA-256, compile all 176 game/startup units from source, link all 47 executables (`0` stated bytes), and verify every executable SHA-256 end-to-end. Rebuilding the 14 decompiled runtime libraries under `src/lib/` from source additionally uses the pinned Unix GCC 2.7.2, PsyQ 3.5/3.3 DOS, and NEWS-OS 4.2.1R `cc2.11` library recipes above.

On GitHub, `.github/workflows/verify.yml` publishes the committed match reports under `config/devildice/reports/` without compiling in CI and skips cleanly on forks.

## Program recipes

| Program family | Command file | Startup | Regional role |
| --- | --- | --- | --- |
| boot | `src/SLUS/SLUS.LNK` | `2MBYTE.OBJ` | JP, US, EU boot images (`SCPS`, `SLUS`, `SCES`) |
| main | `src/MAIN/MAIN.LNK` | `LIBSN` | Japan and USA main game |
| main EU | `src/MAIN/MAIN_EU.LNK` | `LIBSN` | five localized PAL games (`UK`, `FR`, `DE`, `IT`, `SP`) |
| language selector | `src/MAIN/MAIN_EU_LANGS.LNK` | `2MBYTE.OBJ` | EU 3D flag-die language selector |
| demo | `src/DEMO/DEMO.LNK` | `LIBSN` | JP and US attract images (`DEMO1`–`4`) |
| demo EU | `src/DEMO/DEMO_EU.LNK` | `LIBSN` | EU PAL attract images (`DEMO1`–`4_EU`) |
| title | `src/TITLE/TITLE.LNK` | `2MBYTE.OBJ` | title MDEC loops (`TITLE1`–`4`) |
| movie | `src/MOVIE/MOVIE.LNK` | `2MBYTE.OBJ` | opening and attract MDEC players (`MOVIE1`–`4`) |

Across these eight command files, the tree produces **47 byte-exact executables** from **175 game/shared C units**, **1 shared startup assembly unit** (`src/shared/2mbyte.s`), and **14 Sony PsyQ 4.1 library families** (**214 C units and 123 assembly units**, inventoried in [assembly inventory](assembly.md)).

## Object order and source boundaries

Each command file's `include` order is the exact linked object order. Keep routines beside their matched neighbors when refactoring. Mixed `$gp`-relative versus `lui`/`lo` accesses to one small-data cell identify a translation-unit boundary. Inlining and `COMMON` placement must be evaluated together: a clean compile with a different partition is not an equivalent build.

## Bounded runtime verification

Alongside byte-for-byte executable verification across all 47 images, rebuilt multi-executable `LoadExec` chains are verified against unmodified Redump retail discs under deterministic PlayStation hardware emulation (mounting rebuilt child executables on the rebuilt disc while the reference side boots the unmodified retail disc). Every scenario matches across display VRAM, GP0 command stream, SPU, CD, and Memory Card planes:

| Scenario | Region & timing | Frames | Rebuilt `LoadExec` chain & verified hardware witnesses |
| --- | --- | ---: | --- |
| `usa_trial_gameplay` | USA (`SLUS-00672`), NTSC 60 Hz | 1,400 | `SLUS_006.72` → `MOVIE1.EXE` (frame 302) → `MAIN.EXE` (frame 455) → live Level 01 Trial gameplay via `LIBTAP` (`TMD/DICE.TMD` read, 131,196 GP0 polygons, 597 distinct frames). |
| `usa_memcard_save` | USA (`SLUS-00672`), NTSC 60 Hz | 1,800 | `SLUS_006.72` → `MOVIE1.EXE` → `MAIN.EXE` → `SAVE DATA?` (`Cross` = YES) executing asynchronous BIOS `bu00:BASLUS-00672XI` dual-copy save (`memcard_written`, 158,664 GP0 polygons, 566 distinct frames). |
| `usa_multitap_wars_5p` | USA (`SLUS-00672`), NTSC 60 Hz, `--multitap` | 1,850 | `SLUS_006.72` → `MOVIE1.EXE` → `MAIN.EXE` → `WARS` `ENTRY` joining all 5 human players simultaneously via 4-slot `0x80` `LIBTAP` Multitap (`1A`–`1D`) + Port 2 direct, live 5-player movement and Wars damage orbs (675,062 GP0 polygons, 643 distinct frames). |
| `usa_attract_demo_chain` | USA (`SLUS-00672`), NTSC 60 Hz | 1,400 | `SLUS_006.72` → `MOVIE1.EXE` (frame 302, `PADLright` chapter skip) → `DEMO1.EXE` (frame 608, live 5-player attract recording on older `src/DEMO/` lineage) → `MOVIE2.EXE` (frame 796; 102,423 GP0 polygons, 215 distinct frames). |
| `japan_xi_trial` | Japan (`SCPS-10051`), NTSC-J 60 Hz | 1,400 | `SCPS_100.51` → `MOVIE1.EXE` (frame 319) → `MAIN.EXE` (frame 607) → `XI [sai]` menu and Level 01 Trial gameplay via Circle confirm (100,490 GP0 polygons, 507 distinct frames). |
| `europe_langs_to_uk_pal` | Europe (`SCES-01312`), PAL 50 Hz | 1,900 | `SCES_013.12` → `MAIN/LANGS.EXE` (frame 357, 3D flag cross → `ENGLISH` writing VRAM `{960, 256, 16, 1}`) → `MOVIE1.EXE` (frame 707, `StoreImage` readback) → `MAIN/UK.EXE` (frame 870, 511-line PAL 50 Hz gameplay; 194,099 GP0 polygons, 1,025 distinct frames). |

Runtime claims remain bounded to these deterministic scenarios and executables; they do not claim exhaustive coverage of all 100 numbered puzzles, 1,000 random seeds, or non-UK European language binaries.

## Modern compiler shiftability across regions

To verify that the reconstructed game C is genuinely shiftable and free of hardcoded code/data layout assumptions rather than tied to `CC1PSX` 2.7.2 layout, the source tree also compiles cleanly under modern Clang 20.1.2 (`-O2 -funsigned-char`, including 64-bit LP64 soundness checks with zero cross-TU AST conflicts across all five build trees) and links into standalone bootable PS-X executables with shifted code, data, and entry addresses across all three retail regions:

- **USA (`SLUS-00672`, NTSC 60 Hz):** `SLUS_006.72`, `MOVIE1.EXE`, `MAIN.EXE` (+36,864 B, entry shifted `+0x8830` B), and `DEMO1.EXE` boot against the retail disc through 1,400 frames and 46 disc file reads into live 3D Trial gameplay.
- **Japan (`SCPS-10051`, NTSC-J 60 Hz):** `SCPS_100.51`, `MOVIE1.EXE`, and `MAIN.EXE` (entry shifted `+0x8328` B) boot through 1,400 frames and 47 disc file reads into live `XI [sai]` gameplay.
- **Europe (`SCES-01312`, PAL 50 Hz):** `SCES_013.12`, `MAIN/LANGS.EXE` (entry shifted `+0x9224` B), `MOVIE1.EXE`, and `MAIN/UK.EXE` (entry shifted `+0x891C` B) boot through 1,900 frames and 50 disc file reads across the 3D flag selector, VRAM `{960, 256, 16, 1}` handoff, and live 50 Hz PAL gameplay.

## Sources

| Source | Build evidence |
| --- | --- |
| `src/*/*.LNK` | program-specific object include order |
| `src/shared/2mbyte.s` | startup object used by boot, title, movie, and `LANGS` |
| `src/lib/` | PsyQ 4.1 runtime library families and `.LST` member orders |
| `docs/build-identities.md` | complete 47-executable and pinned-tool SHA-256 registry |
| `build.sh` | standalone cold build and SHA-256 verification script |
