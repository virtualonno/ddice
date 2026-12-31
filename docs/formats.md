# Formats

Devil Dice stores its disc media in standard uncompressed PlayStation containers (`PS-X EXE`, `TIM`, `TMD`, `VDF`, `STR`, and VAB) mapped into a fixed low-RAM arena across `LoadExec` boundaries. Its custom data formats are the dual-copy 8 KiB Memory Card save block (whose USA/Europe static-icon header leaks 256 bytes of uninitialized stack memory), the attract-mode replay tables, the 1-bit packed bitmap font tables (carrying USA DOS environment residue at byte 18,858), and the European 16-word VRAM language handoff.

## Disc and executable containers

Track 01 is the Mode 2/2352 ISO9660 data track; Tracks 02–12 are Red Book CD-DA audio tracks. `SYSTEM.CNF` points the PlayStation BIOS at the regional boot executable (`SLUS_006.72`, `SCPS_100.51`, or `SCES_013.12`). Every executable begins with a `0x800`-byte `PS-X EXE` header, loads at `0x80090000`, sets stack top `0x801FFFF0`, and aligns `t_size` to a 2,048-byte sector boundary. Europe's `SCES_013.12` retains the North America territory marker string in its `PS-X EXE` header even though its boot code initializes PAL timing and chains into `MAIN/LANGS.EXE`.

`TIM` images are parsed by `GsGetTimInfo()` and uploaded with `LoadImage()`. `TMD/DICE.TMD` and `TMD/MENU.TMD` are mapped in place with `GsMapModelingData()`. `CAT0.VDF` supplies vertex difference tables for character MIME animation. `.STR` streams interleave CD-XA audio sectors with MDEC video frames decoded via `StSetRing()`, `StGetNext()`, and `DecDCT*()`. `PSYFORP.VH` and `PSYFORP.VB` form the standard PsyQ VAB header and SPU waveform body pair (`SsVabOpenHead()` / `SsVabTransBody()`).

## Resident low-RAM asset map

The boot image loads shared assets into `0x80010000..0x8008FFFF` before handing off to child executables at `0x80090000`. Because every child executable links at `0x80090000`, the lower 512 KiB remains intact across `LoadExec` transitions (`include/dd/tim_slots.h`). Each `TIM` slot after `TIM_FONTS_ADDR` reserves the file size plus eight bytes. Europe's larger multilingual `FONTS.TIM` (`0x8040` bytes versus `0x6940` bytes on NTSC) shifts `TIM_HEAL1_ADDR` through `TIM_STAFF_ADDR` upward by `0x1700` bytes.

| Address | Symbol (`include/dd/tim_slots.h`) | Contents | Size / notes |
| --- | --- | --- | --- |
| `0x80010000` | `SPU_VAB_HEAD_ADDR` | `PSYFORP.VH` VAB header | Resident SPU program map |
| `0x80012000` | `TIM_PSY_ADDR` | Boot logo `TIM` | Shared boot splash |
| `0x80020000` | `BOOT_WARNING_ADDR` | Legal / warning screen `TIM` | Displayed during cold boot |
| `0x80023000` | `TMD_MENU_ADDR` | Menu `TMD` | Header `+0x04`, objects `+0x0C` |
| `0x80024000` | `TMD_DICE_ADDR` | `DICE.TMD` and character geometry | Header `+0x04`, objects `+0x0C` |
| `0x8002D000` | `MIME_VERTEX_SCRATCH_ADDR` | MIME interpolated vertex buffer | 36 KiB scratch area |
| `0x80036000` | `VDF_CAT0_ADDR` | `CAT0.VDF` MIME vertex deltas | 24 KiB resident delta table |
| `0x8003C000` | `TIM_TITLE_ADDR` | Title screen artwork `TIM` | Loaded for title sequence |
| `0x8004D000` | `TIM_DICE_C1_ADDR`–`TIM_DICE_T2_ADDR` | 14 die face / material `TIM` slots | `C1..C6`, `W1..W2`, `I1..I2`, `S1..S2`, `T1..T2` |
| `0x80050FF0` | `TIM_GRID0_ADDR`–`TIM_GRID9_ADDR` | 10 board tile `TIM` slots | Stride `0x248` per tile |
| `0x80052700` | `TIM_GALLERY_ADDR` | Gallery artwork `TIM` | `0x10228` span |
| `0x80062928` | `TIM_ALL_ADDR`–`TIM_BACK_ADDR` | `ALL`, `AQUI`, `ATTACKB`, `BACK` `TIM`s | Shared UI and backdrop textures |
| `0x8006DAC8` | `TIM_FONTS_ADDR` | `FONTS.TIM` glyph atlas | `0x6940 + 8` (NTSC) / `0x8040 + 8` (Europe) |
| `0x80074410` / `0x80075B10` | `TIM_HEAL1_ADDR`–`TIM_STAFF_ADDR` | `HEAL1`, `HEAL2`, `LOGO`, `MENU`, `SPARK`, `STAFF` | Shifted `+0x1700` under `DD_HAS_MULTI_LANGUAGE` |
| `0x80175000` | `SPU_VAB_BODY_STAGE_ADDR` | Transient `PSYFORP.VB` staging buffer | Overwritten after `LoadExec` |
| `0x801E0000` | `HEAP3_BASE_ADDR` | `InitHeap3` dynamic heap base | Above main image, below stack |
| `0x801F0000` | `BOOT_SPLASH_STAGE_ADDR` | Transient boot splash buffer | Overwritten after `LoadExec` |

## Memory Card save format

The save file occupies one 8,192-byte PlayStation Memory Card block (`card_save_buffer` in `src/MAIN/card/card_load_menu.c`). It stores one 512-byte PlayStation `SC` header followed by two complete, independently checksummed copies of `DISPLAY_STATE` (1,024 bytes) and `mode_configs[4]` (`4 * 100 = 400` bytes).

```bytefield
v1
bytes 8192 endian=little title="Memory Card save block" caption="Two independent payload copies share one SC header; USA and EU leak the uninitialized upper header half."
field name="SC header" offset=0 size=512 type="CARD_HEADER" fill=solid
field name="copy 1 display state" offset=512 size=1024 type="DISPLAY_STATE" fill=light
field name="copy 1 mode configs" offset=1536 size=400 type="PLAYER_CONFIG[4]" fill=white
field name="copy 1 zero pad" offset=1936 size=64 type="padding" fill=hatch
field name="checksum 1" offset=2000 size=1 type="u_char" fill=solid
field name="copy 2 display state" offset=2001 size=1024 type="DISPLAY_STATE" fill=light
field name="copy 2 mode configs" offset=3025 size=400 type="PLAYER_CONFIG[4]" fill=white
field name="copy 2 zero pad" offset=3425 size=75 type="padding" fill=hatch
field name="checksum 2" offset=3500 size=1 type="u_char" fill=solid
field name="zero tail" offset=3501 size=4691 type="padding" fill=hatch
```

### Header layout (`struct CARD_HEADER`, 512 bytes)

Japan sets `icon_type = 0x13` (three animated icon frames); USA and Europe set `icon_type = 0x11` (one static icon frame). `build_card_save_header()` copies frame 2 only when `icon_type >= 0x12` and frame 3 only when `icon_type >= 0x13`, then copies all 512 bytes of the stack-allocated `struct CARD_HEADER` into `card_save_buffer`. On USA and Europe saves, bytes `0x100..0x1FF` therefore serialize 256 bytes of uninitialized stack memory directly to the Memory Card.

| Offset | Size | Field | Type | Notes |
| --- | --- | --- | --- | --- |
| `0x000` | 2 | `id[2]` | `u_char[2]` | ASCII `"SC"` PlayStation save magic |
| `0x002` | 1 | `icon_type` | `u_char` | `0x13` (Japan, 3 frames) or `0x11` (USA/EU, 1 frame) |
| `0x003` | 1 | `blocks` | `u_char` | `1` (single 8 KiB slot) |
| `0x004` | 64 | `title[64]` | `char[64]` | Zero-filled then built in Shift-JIS (32 full-width chars max) |
| `0x044` | 28 | `zero_fill[28]` | `u_char[28]` | Explicitly zeroed before serialization |
| `0x060` | 32 | `palette[8]` | `u_long[8]` | 16-entry 15-bit RGB555 icon CLUT (`card_icon_palette`) |
| `0x080` | 128 | `icons[0]` | `u_long[32]` | Frame 1 (16×16 4bpp icon bitmap, always written) |
| `0x100` | 128 | `icons[1]` | `u_long[32]` | Frame 2 (written only if `icon_type >= 0x12`; stack leak on USA/EU) |
| `0x180` | 128 | `icons[2]` | `u_long[32]` | Frame 3 (written only if `icon_type >= 0x13`; stack leak on USA/EU) |

The Shift-JIS save title never writes a completion percentage. When zero puzzles are cleared, `build_card_save_header()` appends full-width ` Alea jacta est!` after `card_title_prefix`. Otherwise it appends the three-digit Trial rank (`X`, `A`, `B`, `C`, or `D` per digit of `display_state.times[0]`), regional puzzle or `star` count wording, and one mastery suffix: ` No Dice!` when `times[0] == 0 && perfect >= 1000`, ` WH Master!` when either condition holds alone, or ` Superior!` when `times[0] < 100 || all == 1000`.

### Payload record 1: `struct DISPLAY_STATE` (1,024 bytes)

Stored verbatim at save offsets `512` (`0x200`, copy 1) and `2,001` (`0x7D1`, copy 2). All integers are little-endian 32-bit signed words (`include/dd/state.h`).

| Offset | Size | Field | Type | Notes |
| --- | --- | --- | --- | --- |
| `0x000` | 16 | `speed`, `bgm_volume`, `se_volume`, `sound_mode` | `int[4]` | Core user preferences |
| `0x010` | 400 | `enabled[100]` | `int[100]` | Base 100 puzzle states (`2` = cleared, `< 0` = cleared + perfect) |
| `0x1A0` | 256 | `packed[256]` | `u_char[256]` | 1,000 two-bit Puzzle R states in bytes `0..249`, plus 6 trailing saved bytes |
| `0x2A0` | 288 | `records[3][8]` | `SCORE_RECORD[3][8]` | 24 entries × 12 B (`int score; char name[8];`): 2 score pages + 3 chain / 3 MCS / level |
| `0x3C0` | 40 | `times[10]` | `int[10]` | Trial rank in `times[0]`; first 8 slots hold ranking time entries |
| `0x3E8` | 16 | `width`, `height`, `screen_y`, `ready` | `int[4]` | Saved display geometry and initialization marker |
| `0x3F8` | 8 | `screen_option_a`, `screen_option_b` | `int[2]` | Zeroed by `init_display_state()`, preserved verbatim across saves |

### Payload record 2: `struct PLAYER_CONFIG[4]` (400 bytes)

Four 100-byte (`0x64`) preset records stored at offsets `1,536` (`0x600`, copy 1) and `3,025` (`0xBD1`, copy 2). Because the raw structs contain four runtime function pointers, `restore_mode_config_callbacks()` rebinds all sixteen pointers to the active executable's handlers immediately after loading.

| Offset | Size | Field | Type | Notes |
| --- | --- | --- | --- | --- |
| `0x00` | 16 | `mode`, `width`, `depth`, `player_count` | `int[4]` | Mode selector, board columns/rows, active players |
| `0x10` | 24 | `object_count`, `initial_dice`, `model`, `mode_param`, `offset`, `extra_flag` | `int[6]` | Pool caps, spawn count, model index, mode tuning |
| `0x28` | 16 | `theme`, `bgm_track`, `alt_bgm_track`, `kind` | `int[4]` | Visual theme, CD-DA tracks, rule kind |
| `0x38` | 24 | `camera` | `RESOURCE_CAMERA` | Six ints: `pitch`, `yaw`, `x`, `y`, `z`, `distance` |
| `0x50` | 16 | `update_die`, `update`, `draw`, `draw_overlay` | 4 fn ptrs | Serialized verbatim; rebound on load by `restore_mode_config_callbacks()` |
| `0x60` | 4 | `camera_aux` | `int` | Auxiliary camera preset parameter |

### Dual-copy checksum and fallback

`poll_card_menu_io_completion()` validates copy 1 (`512..1999`, 1,488 bytes) against byte `2000` and copy 2 (`2001..3499`, 1,499 bytes) against byte `3500`. Adding `1` before taking modulo `256` guarantees that an all-zero erased block never validates as a legal save. If copy 1 passes, the loader copies from `512` and `1,536`; if copy 1 fails and copy 2 passes, it recovers from `2,001` and `3,025`.

```math
v1
checksum: (sum(payload) + 1) % 256
copy_1_span: 1999 - 512 + 1
copy_2_span: 3499 - 2001 + 1
```

## Attract-mode replay records

Each attract executable (`DEMO1`–`DEMO4` on NTSC; `DEMO1`–`DEMO4` on Europe PAL) compiles static replay tables (`src/DEMO/attract/recording.c` for 60 Hz NTSC, `src/DEMO/attract/recording_pal.c` for 50 Hz PAL) configured per slot by `include/dd/demo_config.h`.

| Record | Layout | Purpose |
| --- | --- | --- |
| Initial dice tables (`demo_five_player_dice`, `demo_two_player_dice`, solo tables) | `short [N][3]` (`{ column, row, orientation_code }`) | Initial board placement; orientation encodes `face*1000 + side_y*100 + side_x*10 + turn` |
| Timed spawn scripts (`struct DEMO_RECORDED_SPAWN`) | 16 bytes: `int frame, x, y, value` | Deterministic mid-match die spawns keyed by countdown frame |
| Sampled pad histories | `unsigned short []` | Per-frame internal pad words (up to `3 * 60 * 60 = 10,800` frames NTSC); post-sentinel frames are preserved verbatim for byte-exact linkage |
| Capture metadata (`include/dd/demo_config.h`) | Compile-time `enum` constants | `DEMO_PAD_START`, `DEMO_START_FRAME`, `DEMO_WORLD_X/Z`, `DEMO_COLUMN/ROW`, `DEMO_SCORE`, `DEMO_DIE` |

## Bitmap font tables and build residue

Japan (`DD_HAS_KANJI_KROM`) renders text from the PlayStation BIOS Kanji ROM via `Krom2RawAdd()`. USA and Europe instead link static 1-bit-per-pixel bitmap tables defined in `src/MAIN/font/font_data.c` (NTSC) and `src/MAIN/font/font_data_eu.c` (PAL) and declared in `include/dd/font.h`.

| Table | Dimensions | Byte size | Region & notes |
| --- | --- | --- | --- |
| `bitmap_font_tall` (NTSC) | `unsigned short [1031][14]` | 28,868 B | 14 scanlines × 16 bits/glyph. Contains original DOS generator residue beginning with `PSYQ=` at byte offset 18,858 (`DD_QUIRK_USA_DOS_ENV_BLOCK`). |
| `bitmap_font_tall` (Europe PAL) | `unsigned short [261][14]` | 7,308 B | 14 scanlines × 16 bits/glyph covering accented Latin characters; upload loops consume the first 224 glyphs. |
| `bitmap_font_small` | `unsigned short [192][12]` | 4,608 B | 12 scanlines × 16 bits/glyph used for compact menus and HUD labels. |

## European language handoff

`MAIN/LANGS.EXE` stores the selected 1-based language ID (`1 = UK`, `2 = FR`, `3 = DE`, `4 = IT`, `5 = SP`) in word zero of a 16-word buffer and uploads it to offscreen VRAM rectangle `DD_LANGUAGE_RECT = {960, 256, 16, 1}` via `LoadImage()`. Downstream `MOVIE*` and `TITLE*` executables recover that word across `LoadExec` via `StoreImage()`. This 1-based runtime ID is distinct from the 0-based `DD_LANG` compile-time selector used to build `MAIN/{UK,FR,DE,IT,SP}.EXE`.

## Source table

| Format or record | Source | Mechanism |
| --- | --- | --- |
| `PS-X EXE` | `src/SLUS/main.c`, `src/MAIN/main.c` | `LoadExec()`, startup handoff |
| Low-RAM `TIM` / `TMD` / `VDF` slots | `src/shared/tim.c`, `include/dd/tim_slots.h` | `GsGetTimInfo()`, `LoadImage()`, fixed low-RAM addresses |
| `TMD` and `VDF` | `src/MAIN/dice/model_parse.c`, `src/MAIN/dice/model_mime.c` | `GsMapModelingData()`, vertex differences |
| `.STR` streams | `src/MOVIE/movie.c`, `src/TITLE/title.c`, `src/shared/str_player.inc` | `StSetRing()`, `StGetNext()`, `DecDCT*()` |
| VAB | `src/SLUS/main.c`, `src/shared/cd.c` | `SsVabOpenHead()`, `SsVabTransBody()` |
| Memory Card block | `src/MAIN/card/card_load_menu.c`, `include/dd/state.h` | `build_card_save_header()`, `poll_card_menu_io_completion()`, `restore_mode_config_callbacks()` |
| Attract replay captures | `src/DEMO/attract/recording.c`, `src/DEMO/attract/recording_pal.c`, `include/dd/demo_config.h` | `DEMO_RECORDED_SPAWN`, sampled pad histories |
| Bitmap font tables | `src/MAIN/font/font_data.c`, `src/MAIN/font/font_data_eu.c`, `include/dd/font.h` | 14-row and 12-row 1bpp glyph rows (`PSYQ=` residue at byte 18,858) |
| Language word | `src/MAIN/lang/language_select.c` | `DD_LANGUAGE_RECT`, `LoadImage()`, `StoreImage()` |
