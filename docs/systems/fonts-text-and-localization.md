# Font engines, Kanji ROM, and localization

Devil Dice has three text pipelines. Japan converts Shift-JIS through the BIOS Kanji ROM; USA uses compiled 14-row and 12-row bitmap tables; Europe adds accented Latin glyphs and five MAIN locale copies. The menu/help source, resident TIM atlas, and PAL CLUT placement change together.

## Japan Kanji path

The Japan build's `DD_HAS_KANJI_KROM` path uses BIOS Kanji conversion through `Krom2RawAdd`/`Krom2Tim` helpers in Sony's Runtime Library GPU library (`LIBGPU`). `display_help.c` builds a 300×80 two-row help box and uses the Kanji ROM rather than the USA bitmap table. Shift-JIS strings also appear in `card_load_menu.c` for the Memory Card title and rank letters.

## USA bitmap path

`include/dd/font.h` declares `bitmap_font_tall[1031][14]` and `bitmap_font_small[192][12]`. The USA `font_data.c` object is 1031 glyphs by 14 unsigned shorts, 28,868 bytes, and retains the DOS environment residue `PSYQ=` at byte offset 18,858, which is glyph 673 in the flattened object. It is an image fact: the renderer treats it as glyph data and does not special-case the five ASCII bytes.

The small table is 192 glyphs by 12 rows, 4,608 bytes. `display_help.c` expands each row's packed nibble bits into a 16-column tile atlas, setting four-bit pixels in the scratch pixel buffer before `LoadImage()`. `font_draw.c`, `glyphs.c`, `font_scaled_digits.c`, and `font_strings.c` use the tall table for HUD, menu, scaled digits, and strings. USA help uses a 312×104 four-row box, and `DD_HELP_GLYPH_COUNT` is 192.

## Europe and locale copies

`font_data_eu.c` supplies `bitmap_font_tall[261][14]` for the accented Latin build. `latin_glyph.h` maps accented characters and the locale directories provide separate `menu_text_uk.h`, `menu_text_fr.h`, `menu_text_de.h`, `menu_text_it.h`, `menu_text_sp.h`, `menu_text_pal_demo.h`, and matching `help_text_*.h`. `help_text.c` and `help_text_eu.c` select the appropriate help arrays; the Spanish tables preserve the source typo `BMG`.

The European build uses five MAIN image copies rather than a runtime string table. `MAIN/LANGS.EXE` has a mixed-locale dead engine: its linked text selection is not the same as the reachable localized MAIN images. Movie/title handoff determines the image, while the VRAM language word chooses the localized stream.

## TIM and CLUT interaction

`TIM/FONTS.TIM` is resident at `TIM_FONTS_ADDR`; its European size is larger, which shifts subsequent low-RAM TIM slots by `0x1700`. NTSC places `FONT_CLUT_X = 0`, `FONT_CLUT_Y = 486`; PAL uses `(864,253)`. HUD, spark, gallery, and help CLUT constants follow the same region split. `display_help.c` also changes the number of help tiles and glyph capacity for accented fonts.

`bitmap_font_tall` is not a generic Unicode font. It is an indexed glyph table consumed by `draw_scaled_text()` and glyph helpers; locale headers provide the source strings, and `latin_glyph.h` handles the European character additions. This division is why a string change can require a different glyph index, a bigger TIM, and a different CLUT coordinate.

Localization is a build-family boundary: Kanji ROM, USA bitmap residue, Europe accented tables, locale headers, resident font TIM size, and CLUT geometry are mutually dependent source facts.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/font/font_data.c`, `font_data_eu.c` | bitmap tables and residue |
| `src/MAIN/font/font_draw.c`, `glyphs.c`, `font_scaled_digits.c`, `font_strings.c` | bitmap text consumers |
| `src/MAIN/hud/display_help.c`, `help_text.c`, `help_text_eu.c` | help pipelines |
| `include/dd/font.h`, `src/MAIN/locale/` | accented glyphs and locale tables |
| `include/dd/main_config.h`, `include/dd/tim_slots.h` | help dimensions, CLUTs, TIM slots |
| `src/MOVIE/movie.c`, `src/TITLE/title.c` | language selection and localized dispatch |
