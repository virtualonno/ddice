# Devil Dice

A matching decompilation and disassembly of **Devil Dice** (*XI [sai]*, Shift, published by Sony Computer Entertainment and THQ, 1998, PlayStation / PS1) in C and MIPS assembly. One shared source tree builds all **47 PlayStation executables** across Japan (`SCPS-10051`), North America (`SLUS-00672`), and Europe (`SCES-01312`), each identical byte for byte to the retail disc under the pinned period compiler, assembler, and linker. All **14 linked Sony PlayStation Programmer Tool Runtime Library 4.1** archives (shipped with SN Systems' PsyQ 4.1 kit, alongside SN Systems' `LIBSN` and Sony NEWS-OS `cc 2.11`-built `LIBTAP`) and SN Systems' `2MBYTE.OBJ` startup are reconstructed in C and MIPS assembly under `src/`.

The full technical monograph is published as a static reference at [virtualonno.github.io/ddice](https://virtualonno.github.io/ddice/).

![Matching progress](https://github.com/virtualonno/ddice/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/ddice/blob/pages/assets/naming.png?raw=true)

## Builds

Each of the three retail releases ships on one mixed-mode CD-ROM (Track 01 `MODE2/2352` ISO9660 data track plus Tracks 02–12 Red Book CD-DA audio) carrying uncompressed `PS-X EXE` images loaded at `0x80090000` behind a `0x800`-byte header. Japan and North America ship 14 executables each (boot image, `MAIN.EXE`, `DEMO1`–`DEMO4`, `TITLE1`–`TITLE4`, `MOVIE1`–`MOVIE4`); Europe ships 19 executables by replacing the single `MAIN.EXE` with a 3D flag-die language selector (`MAIN/LANGS.EXE`) and five per-language builds (`MAIN/UK.EXE`, `FR.EXE`, `DE.EXE`, `IT.EXE`, `SP.EXE`).

| Build | Retail release | Serial | Video | Executables | Boot executable | Boot SHA-256 |
| --- | --- | --- | --- | ---: | --- | --- |
| `japan` | XI [sai] (Japan) | `SCPS-10051` | NTSC-J (60 Hz) | 14 | `SCPS_100.51` | `db787b20a015b382ba9a5441bb4f29314a435640527ca2cfb263048e5724d26d` |
| `usa` | Devil Dice (USA) | `SLUS-00672` | NTSC-U/C (60 Hz) | 14 | `SLUS_006.72` | `68095a21423f3164ae95101e97b8e68967d545cca3521f1fee78b2fb0ea30985` |
| `europe` | Devil Dice (Europe) (En,Fr,De,Es,It) | `SCES-01312` | PAL (50 Hz) | 19 | `SCES_013.12` | `44c6957501e0db6bf34aa4befb31b7377a444ab18ed4e75af2bdcc261765a9e7` |

Representative primary images: North America `MAIN.EXE` (729,088 B, SHA-256 `05b0d50a7584352cd068470e6b631c06aa8ca6f946e9ecce078fc3e3f57a2093`), Japan `MAIN.EXE` (700,416 B, SHA-256 `9dd824843390c3dfa5e9b9ff5cf2b26d65694dc63259a70eb59323b4254e88e5`), and Europe `MAIN/UK.EXE` (720,896 B, SHA-256 `dd00d43a1720a5cd1d8ad84b605c6295328befcbd3f03fcef9ec9e3d620cb9df`).

| Family | Role | Executables (JP / US / EU) | Representative size (JP / US / EU) |
| --- | --- | ---: | ---: |
| Boot (`SCPS`/`SLUS`/`SCES`) | Low-RAM asset preload, SPU VAB upload, splash screen, initial `LoadExec` | 1 / 1 / 1 | 88,064 / 88,064 / 96,256 B |
| `MAIN` | Trial, Battle, Wars, 100-stage + 1,000-seed Puzzle, Tutorial, Manual, Options, Memory Card | 1 / 1 / 5 | 700,416 / 729,088 / 720,896 B |
| `MAIN/LANGS` | European 3D flag-die language selector writing VRAM `{960, 256, 16, 1}` handoff word | — / — / 1 | — / — / 718,848 B |
| `DEMO1`–`DEMO4` | Four attract-mode gameplay replays (`DEMO_NO=1..4`) | 4 / 4 / 4 | 733,184 / 731,136 / 690,176 B |
| `TITLE1`–`TITLE4` | Four title-screen MDEC loops (`MOVIE_NO=0..3`) | 4 / 4 / 4 | 159,744 / 161,792 / 161,792 B |
| `MOVIE1`–`MOVIE4` | Four opening and attract MDEC stream players (`MOVIE_NO=0..3`) | 4 / 4 / 4 | 159,744 / 163,840 / 161,792 B |

Complete SHA-256 digests for all three retail discs, all 12 CD tracks per disc, all 47 executables, and Sony library baseline archives live in [docs/build-identities.md](docs/build-identities.md).

## Source composition and verification

- **Byte-exact reproduction.** All **47 PlayStation executables** across Japan, North America, and Europe relink byte for byte from this source tree with zero prebuilt game objects, zero prebuilt library archives, and zero extracted binary assets.
- **Game source composition.** All **175 game and shared C translation units** (`src/SLUS/` 1, `src/shared/` 3, `src/TITLE/` 1, `src/MOVIE/` 1, `src/MAIN/` 105, `src/DEMO/` 64) are period C with zero game assembly units and zero inline `asm` statements. Shared macro-parameterized code bodies live under `src/MAIN/fragments/*.inc`, and all fonts, puzzle layouts, credits, localized caption tables, and recorded attract scripts are committed C source with SHA-256 asset manifests. The sole shared assembly unit is SN Systems' `2MBYTE.OBJ` startup (`src/shared/2mbyte.s`, [docs/assembly.md](docs/assembly.md)).
- **Vendor / runtime libraries.** All **14 linked Sony PlayStation Programmer Tool Runtime Library 4.1** libraries (`LIBAPI`, `LIBC2`, `LIBCARD`, `LIBCD`, `LIBDS`, `LIBETC`, `LIBGPU`, `LIBGS`, `LIBGTE`, `LIBPRESS`, `LIBSND`, `LIBSPU`, and `LIBTAP`, alongside SN Systems' `LIBSN` — **214 `.c` and 123 `.s` units**) are decompiled under `src/lib/` and linked from source, including `LIBTAP:TAP` compiled on Sony NEWS-OS 4.2.1R with `cc 2.11` emitting ECOFF v1 ([docs/building.md](docs/building.md)).
- **Bounded multi-region runtime verification.** Rebuilt multi-executable chains are verified against unmodified Redump retail discs under deterministic PlayStation hardware emulation across six scenarios: USA Trial gameplay (`SLUS` → `MOVIE1` → `MAIN`), USA Memory Card save write (`bu00:BASLUS-00672XI`), USA 5-player Multitap Wars mode (`LIBTAP` 4-slot `0x80` + Port 2 direct), USA attract chain (`SLUS` → `MOVIE1` → `DEMO1` → `MOVIE2`), Japan `XI [sai]` Trial (`SCPS` → `MOVIE1` → `MAIN`, Circle confirm), and Europe PAL 50 Hz language handoff (`SCES` → `MAIN/LANGS` → `MOVIE1` → `MAIN/UK`, VRAM `{960, 256, 16, 1}`) — matching original retail images across display, GP0, SPU, CD, and Memory Card planes ([docs/building.md](docs/building.md#bounded-runtime-verification)).
- **What matching means here.** A routine or executable matches when the pinned period tools turn this source into the exact retail bytes. Where the period compiler does not uniquely decide a construct, the source is a reconstruction and descriptive names are chosen here ([docs/names.md](docs/names.md), [docs/kept-constructs.md](docs/kept-constructs.md)).
- **Scope.** Only the 47 executables are rebuilt; external disc media (`TIM/`, `DICE/`, `GRID/`, `GALLERY/`, `TMD/`, `SND/PSYFORP.{VH,VB}`, `STR/`, and Red Book CD-DA tracks 02–12) remain on the retail disc and are documented in [docs/formats.md](docs/formats.md).

## Architecture

Devil Dice structures presentation and gameplay as a self-replacing chain of `PS-X EXE` images linked at `0x80090000`, keeping a `0x80000`-byte boot-loaded resident asset arena below the load address (`0x80010000`–`0x8008FFFF`) so textures, 3D meshes, and sound banks survive every `LoadExec` ([docs/program-map.md](docs/program-map.md)):

- **Resident low-RAM arena and exec chain.** Boot images (`SCPS_100.51`, `SLUS_006.72`, `SCES_013.12`) load `PSYFORP.VH`, `MENU.TMD`, `DICE.TMD`, `CAT0.VDF`, and shared `TIM` assets into fixed low-RAM slots (`include/dd/tim_slots.h`), upload `PSYFORP.VB` to SPU RAM once, and install the BIOS `LoadExec` patch (`src/shared/patch.c`). Downstream executables hot-attach with `SsInitHot()` + `SsVabOpenHead()` + `SsVabFakeBody(0)`. In Europe, `MAIN/LANGS.EXE` passes the selected 1-based language ID via offscreen VRAM rectangle `{960, 256, 16, 1}` ([docs/systems/boot-and-exec-chain.md](docs/systems/boot-and-exec-chain.md)).
- **Board grid, S4 die orientation, and matching.** Up to 100 dice (`DICE_MODEL` / `DEMO_DICE_MODEL`) occupy an up-to-`11×11` `CELL` board (`include/dd/board.h`), with four-digit decimal `orientation_code`, signed lifecycle states (`-4..4`), four-connected recursive flood-fill matching, Happy One sweeps, and staggered 5-frame sink updates ([docs/systems/board-dice-and-movement.md](docs/systems/board-dice-and-movement.md), [docs/systems/matching-chains-and-scoring.md](docs/systems/matching-chains-and-scoring.md)).
- **3D rendering, MIME animation, and HUD.** Custom Sony Runtime Library GTE (`LIBGTE`) packet sorters (`mesh_packets.c`) and in-place `CAT0.VDF` vertex-morph MIME animation (`model_mime.c`) submit into double-buffered 1,024-bucket ordering tables and 120,000-byte packet arenas alongside 30-slot score/health popup state machines ([docs/systems/rendering-and-vram.md](docs/systems/rendering-and-vram.md), [docs/systems/character-mime-animation.md](docs/systems/character-mime-animation.md), [docs/systems/hud-effects-and-popups.md](docs/systems/hud-effects-and-popups.md)).
- **Multitap input, Memory Card saves, and attract replays.** `LIBTAP` (`src/lib/libtap/tap.c`, NEWS-OS `cc2.11`) polls SIO0 at 250 kHz / 1 MHz for 34-byte 4-slot Multitap packets feeding a 50-frame input history ring with Namco NeGcon `0x53` remapping; Memory Card saves store dual independently checksummed copies of `DISPLAY_STATE` (1,024 B) and `PLAYER_CONFIG[4]` (400 B) while preserving USA/EU's 256-byte static-icon header stack copy; `DEMO1`–`DEMO4` retain Shift's compiled C-source replay recorder ([docs/systems/input-and-multitap.md](docs/systems/input-and-multitap.md), [docs/systems/memory-card-and-saves.md](docs/systems/memory-card-and-saves.md), [docs/systems/attract-replays-and-recorder.md](docs/systems/attract-replays-and-recorder.md)).
- **Audio, CD-DA, MDEC video, and localization.** A 72-initialized / 82-slot VAB table drives panned SFX and two tracked voice loops beside Red Book CD-DA Tracks 02–12; `MOVIE*` and `TITLE*` decode 16-bit and 24-bit `.STR` streams; Japan renders BIOS Kanji ROM text while USA and Europe link 14-row and 12-row 1bpp bitmap tables preserving USA's `PSYQ=` DOS environment residue at byte 18,858 ([docs/systems/audio-and-cd-da.md](docs/systems/audio-and-cd-da.md), [docs/systems/mdec-movies-and-title.md](docs/systems/mdec-movies-and-title.md), [docs/systems/fonts-text-and-localization.md](docs/systems/fonts-text-and-localization.md)).

## The build

No original game disc images, executables, or Sony SDK files are committed in the public repository. Supply your own Redump-verified retail executables and pinned period tools/kit libraries, then run `sh build.sh` to verify every pinned tool, SDK header, and kit archive by SHA-256, compile all 176 game/startup units from source, link all 47 executables, and verify every output SHA-256. Because Sony's internal Unix library compilers (`gcc-2.7.2-sony-lib-4x`) and NEWS-OS 4.2.1R `cc2.11` (`LIBTAP:TAP`) were not shipped in the retail PsyQ 4.1 kit, standalone `build.sh` runs in `kit-libraries` mode against SHA-256-verified PsyQ 4.1 `.LIB` archives (`0` stated bytes), while the complete decompiled source for all 14 libraries under `src/lib/` is verified from source under the full period Unix/DOS compiler recipes:

- **Game C:** SN Systems PsyQ 4.1 (`CPPPSX`, `CC1PSX` `cygnus-2.7.2-970404` at `-O3 -G8` with unsigned `char`, `ASPSX` 2.67, `DMPSX` 3.03).
- **Startup and Sony Runtime Libraries:** `ASMPSX` 2.42 / Unix MIPS `as`, GCC 2.7.2 (`-O2 -G0 -fsigned-char -mmips-as`, with `-mhard-float` for `LIBGPU`, `LIBSPU`, `LIBGS`, `LIBSND`, and `LIBCD:{BIOS,ISO9660,TOC,SYS}`), PsyQ 3.5/3.3 DOS for `LIBSN`, and Sony NEWS-OS 4.2.1R `cc2.11` (`-O2 -G0`, ECOFF v1) for `LIBTAP:TAP`.
- **Linker:** `PSYLINK.EXE` 2.73 (from PsyQ 4.3).

See [docs/building.md](docs/building.md) and [docs/build-identities.md](docs/build-identities.md) for tool digests, linker command files, and library recipes. On GitHub, `.github/workflows/verify.yml` publishes committed match reports without compiling in CI and skips cleanly on forks.

## Layout

| Path | Holds |
| --- | --- |
| `src/SLUS/` | Boot executable (`main.c`) and `SLUS.LNK` shared by `SCPS_100.51`, `SLUS_006.72`, and `SCES_013.12`. |
| `src/MAIN/` | Main game units (105 `.c`) organized by subsystem (`board/`, `card/`, `dice/`, `font/`, `fx/`, `hud/`, `lang/`, `menu/`, `player/`, `puzzle/`, `resource/`, `score/`), `fragments/*.inc`, and `MAIN*.LNK`. |
| `src/DEMO/` | Attract-demo units (64 `.c`) organized by subsystem (`attract/`, `board/`, `dice/`, `hud/`, `menu/`, `player/`), and `DEMO*.LNK`. |
| `src/TITLE/`, `src/MOVIE/` | Title-screen (`title.c`, `TITLE.LNK`) and movie-player (`movie.c`, `MOVIE.LNK`) units (`MOVIE_NO=0..3`). |
| `src/shared/` | Shared `cd.c`, `tim.c`, `patch.c`, `str_player.inc`, and `2MBYTE.OBJ` startup `2mbyte.s`. |
| `src/lib/` | Decompiled Sony PlayStation Programmer Tool Runtime Library 4.1 modules (including NEWS-OS `cc 2.11`-built `LIBTAP`) and SN Systems' `LIBSN` across 14 archives (214 `.c`, 123 `.s`, 14 `.LST`). |
| `include/dd/` | Game capability, timing, control, locale (`include/dd/locale/`), demo sequence (`demo_config.h`), low-RAM slot (`tim_slots.h`), and domain headers (`board.h`, `card.h`, `cd.h`, `cd_api.h`, `config.h`, `controls.h`, `demo.h`, `dice.h`, `effects.h`, `font.h`, `game_state.h`, `hud.h`, `locale.h`, `main_config.h`, `manual_text.h`, `menu_choices.h`, `menus.h`, `movie.h`, `paths.h`, `player.h`, `resource.h`, `sound.h`, `state.h`, `timing.h`). |
| `include/psyq/` | Internal Sony PlayStation Programmer Tool Runtime Library 4.1 and hardware-register headers (`psx_hw.h`, `api_int.h`, `etc_int.h`, `libgs_int.h`, `spu_int.h`, `snd_int.h`, `kernel_call.h`, `gtereg_gas.h`). |
| `config/` | Build tables, toolchain recipes, verification configuration, and per-executable match reports. |
| `assets/` | Redrawn PC-98 style pixel-art regional covers; live progress and naming charts live on the `pages` branch. |
| `docs/` | Technical monograph and 17 subsystem chapters indexed below. |

## Documents

- [Online documentation](https://virtualonno.github.io/ddice/): full technical monograph, 19 native vector diagrams, and progress charts rendered as a static site.
- [docs/program-map.md](docs/program-map.md): 47-executable program map, low-RAM arena, source ownership ledger, and 17-chapter index.
- [docs/building.md](docs/building.md): toolchain, `build.sh` verification workflow, PsyQ 4.1 vs. NEWS-OS `cc2.11` recipes, and bounded multi-region runtime proof.
- [docs/build-identities.md](docs/build-identities.md): complete SHA-256 registry for all three discs, CD tracks, 47 executables, and library baselines.
- [docs/formats.md](docs/formats.md): low-RAM asset map, dual-copy 8 KiB Memory Card save format (`CARD_HEADER`, `DISPLAY_STATE`, `PLAYER_CONFIG`), attract replays, bitmap fonts, and VRAM language handoff.
- [docs/names.md](docs/names.md): canonical record vocabulary, naming rules, and symbol index anchors.
- [docs/history.md](docs/history.md): release chronology and regional timing, content, and engine-lineage deltas across Japan, North America, and Europe.
- [docs/kept-constructs.md](docs/kept-constructs.md): compiler- and linker-required constructs empirically verified under GCC 2.7.2 and `PSYLINK` 2.73.
- [docs/assembly.md](docs/assembly.md): provenance inventory of `src/shared/2mbyte.s` and the 14 Sony Runtime Library 4.1 / SN Systems `LIBSN` families.
- [docs/findings.md](docs/findings.md): index of 33 source- and media-verified preservation findings—accompanied by six live PlayStation visual evidence plates—organized across five structured dossiers under `docs/findings/`.
- [docs/systems/](docs/systems/): 17 subsystem chapters indexed in [docs/program-map.md](docs/program-map.md#source-tree-and-chapter-map).

## Licence

Original software: **Devil Dice** (*XI [sai]*) © 1998 Shift, published by Sony Computer Entertainment and THQ. No retail disc images, executables, or Sony PlayStation SDK headers/binaries are committed in the public release; the cover images in `assets/` are redrawn PC-98 style pixel art, not scans or downsampled photographs of retail box art.

The material authored here (reconstructed source text, names, comments, documentation, and build configuration) is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original software and Sony's PlayStation SDK remain their respective owners'.
