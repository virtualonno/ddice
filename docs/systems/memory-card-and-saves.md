# Memory Card driver and dual-copy save format

The save manager is an asynchronous BIOS event machine wrapped in a menu state machine. One 8 KiB block contains a 512-byte `CARD_HEADER`, two independently checked payloads, and a deliberate USA/EU upper-header stack leak. A valid load copies `DISPLAY_STATE` and four `PLAYER_CONFIG` records, then rebinds every callback-bearing field to the current executable.

## BIOS event layer

`card_init()` in `src/MAIN/card/card.c` calls `InitCARD(mode)`, `StartCARD()`, `_bu_init()`, and `ChangeClearPAD(0)`, then opens eight events inside a critical section. `card_ev0` through `card_ev3` are `SwCARD` completion, error, timeout, and new-card events; `card_ev10` through `card_ev13` are the matching `HwCARD` events. All are enabled after leaving the critical section.

`card_poll_software_event()` returns the first pending software result: 1 for `card_ev0`, 2 for error, 3 for timeout, 4 for new card, or zero. `card_poll_software_events_timed()` tests all four and lets the last signaled event win; its `card_timeout` counter forces result 2 once `card_timeout++ >= 120`. That 120 is a poll count, normally one call per video frame, not a BIOS timeout unit. `card_wait_hardware_event()` spins until one of the four hardware events fires. `card_clear_software_events()` and `card_clear_hardware_events()` consume pending flags.

Directory operations use `bu00:`. `card_scan_directory()` fills 15 `DIRENTRY` records, `card_count_free_blocks()` sums their byte sizes divided by 8192 and returns `15 - size`, and `card_directory_has_name_prefix()` compares the requested filename until its null terminator or 21 characters. A longer directory name beginning with the requested name therefore matches.

## Five-step probe

`card_poll_status()` advances `card_step` through five phases:

| `card_step` | Operation | Completion |
| ---: | --- | --- |
| 0 | `_card_info(channel)` | clear `card_timeout`, go to 1 |
| 1 | wait for software event | done publishes OK or proceeds to load; timeout publishes `-1`; new card clears then loads; error publishes `-3` |
| 2 | `_card_load(channel)` | clear software events, go to 3 |
| 3 | wait for software event | done sets `card_loaded`; timeout `-1`; new card `-2`; error `-3` |
| 4 | publish | copies `card_status` to `card_result`, resets to 0 |

A successful already-loaded card can publish without `_card_load()`; a newly detected card has the clear and load path. `card_loaded` is cleared on every failure, forcing a fresh directory/load sequence on the next round.

## Menu controller

`card_menu_state` uses fourteen reachable numeric states in `card_load_menu.c`: 0 idle, 1 checking save, 2 checking load, 3 overwrite confirmation, 4 formatting, 5 post-format probe, 6 overwrite prompt, 7 unformatted-card prompt, 8 save preparation, 9 asynchronous write, 10 read preparation, 11 asynchronous read, 12 format attempt, and 13 retry-write preparation. The state variable is intentionally numeric in the matched source; the names above describe the branches rather than introducing a new enum.

`card_operation_result` has ten meaningful published outcomes: 4 save finished, 6 load finished, 9 no data, 10 card full, 11 save error, 12 load error, 13 format error, 15 data broken, plus the in-progress sentinel `-1` and the autoload no-card/error result 2. A plain save that finds the filename goes to state 6; confirmation moves to state 3 and then 13. An unformatted card goes to state 7, and confirmation goes to state 4. A load with no filename publishes 9. A format retries up to the source-defined count and publishes 13 on failure.

`update_card_autoload()` starts in state 2, treats no-card as result 2 and broken data as result 15, and keeps a multilingual failure latched in `card_autoload_state == 3` until input. The option menu and the auto-loader both call `card_poll_status()`, `start_card_menu_operation()`, and `poll_card_menu_io_completion()` every frame.

## Physical block and payload offsets

`CARD_HEADER` is exactly 512 bytes: `id[2]` at 0, `icon_type` at 2, `blocks` at 3, `title[64]` at 4, `zero_fill[28]` at 68, `palette[8]` at 96, and `icons[3][32]` at 128. The save buffer is:

| Offset | Size | Object |
| ---: | ---: | --- |
| `0x000` | 512 | `CARD_HEADER` |
| `0x200` | 1024 | copy 1 `DISPLAY_STATE` |
| `0x600` | 400 | copy 1 `PLAYER_CONFIG[4]` |
| `0x7D0` | 1 | copy 1 checksum |
| `0x7D1` | 1024 | copy 2 `DISPLAY_STATE` |
| `0xBD1` | 400 | copy 2 `PLAYER_CONFIG[4]` |
| `0xDAC` | 1 | copy 2 checksum |
| `0xDAD` | 4691 | zeroed tail |

`start_card_menu_operation()` clears all 8192 bytes, writes the header, copies the two records, and accumulates bytes 512 through 1999 into byte 2000, then increments it. It repeats that operation over bytes 2001 through 3499 into byte 3500. On load, `poll_card_menu_io_completion()` subtracts those ranges and decrements the stored byte; a zero result is valid. Thus the effective test is `(sum(payload) + 1) & 255 == 0`; an erased all-zero payload does not validate because its stored checksum remains zero before the decrement.

```bytefield
v1
bytes 8192 endian=little title="Dual-copy Memory Card block" caption="The first valid copy wins; the second copy is a recovery source."
field name="SC header" offset=0 size=512 type="CARD_HEADER" fill=solid
field name="display state 1" offset=512 size=1024 type="DISPLAY_STATE" fill=light
field name="mode configs 1" offset=1536 size=400 type="PLAYER_CONFIG[4]" fill=white
field name="zero pad 1" offset=1936 size=64 type="padding" fill=hatch
field name="checksum 1" offset=2000 size=1 type="u_char" fill=solid
field name="display state 2" offset=2001 size=1024 type="DISPLAY_STATE" fill=light
field name="mode configs 2" offset=3025 size=400 type="PLAYER_CONFIG[4]" fill=white
field name="zero pad 2" offset=3425 size=75 type="padding" fill=hatch
field name="checksum 2" offset=3500 size=1 type="u_char" fill=solid
field name="zero tail" offset=3501 size=4691 type="padding" fill=hatch
```

The first valid copy wins. A bad first checksum and good second checksum loads from offsets 2001 and 3025. If both are bad, the read retries three times and publishes result 15. A valid copy is copied directly into `display_state` and `mode_configs`; the loaded function-pointer words are not trusted.

## Record layouts

`DISPLAY_STATE` is exactly 1,024 bytes with zero trailing padding: `speed`, `bgm_volume`, `se_volume`, and `sound_mode` at offsets 0–15; `enabled[100]` at 16–415; `packed[256]` at 416–671; `records[3][8]` (24 × 12-byte `SCORE_RECORD` entries) at 672–959; `times[10]` at 960–999; `width`, `height`, `screen_y`, and `ready` at 1000–1015; and zero-initialized `screen_option_a` and `screen_option_b` at 1016–1023. The two tail options are saved verbatim even though `init_display_state()` zeroes them.

`PLAYER_CONFIG` is 100 bytes. The first 56 bytes are fourteen integers—`mode`, `width`, `depth`, `player_count`, `object_count`, `initial_dice`, `model`, `mode_param`, `offset`, `extra_flag`, `theme`, `bgm_track`, `alt_bgm_track`, and `kind`. `camera` occupies 24 bytes (`pitch`, `yaw`, `x`, `y`, `z`, `distance`), four callback pointers occupy 16 bytes, and `camera_aux` is the final integer. Four records occupy 400 bytes.

`restore_mode_config_callbacks()` rebinds all sixteen callback fields in four records: Trial gets `update_trial_die_spawn_and_warning_music`, `check_trial_stage_completion`, `draw_score_hud_pass`, `draw_score_and_join_hud_layer`; Battle gets `update_fixed_interval_die_spawn`, `determine_two_player_round_result`, `draw_battle_hud_effects_pass`, `draw_clock_and_slot_hud`; Wars gets `update_multiplayer_interior_die_spawn`, `check_last_surviving_player`, `draw_puzzle_hud_pass`, `draw_player_status_and_clock_hud`; Puzzle gets `noop_die_update`, `check_round_end_and_update_player_audio`, `draw_minimal_hud_pass`, `draw_puzzle_progress_hud`.

## Title and icon defects

`build_card_save_header()` writes `SC`, one block, and a Shift-JIS title. With no completed numbered Puzzle stage it appends the full-width form of `Alea jacta est!`; otherwise it appends the three rank letters encoded from `display_state.times[0]` as X, A, B, C, or D. Depending on the saved state it then appends the remaining ordinary Puzzle count, the random-stage count, a star count, and one of `Superior!`, `WH Master!`, or `No Dice!`. The title is built with `append_card_title_character()` for ASCII digits and letters, not with a UTF-8 conversion.

Japan uses `DD_CARD_ICON_TYPE == 0x13`, so all three 128-byte icon frames are copied. USA and Europe use `0x11`; only `icons[0]` is initialized. The whole `CARD_HEADER` is then copied from the automatic local object, so bytes 256 through 511 contain the uninitialized upper icon-frame area in those builds. This is the source-level stack leak, not a designed second static icon.

The card path has three independent contracts: BIOS event polling, a numeric menu/retry machine, and a redundant raw record. Recovery is explicit, but function pointers are rebound and USA/EU header bytes 256–511 preserve the original uninitialized copy.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/card/card.c` | `card_init()`, event polling, `card_poll_status()` |
| `src/MAIN/card/card_load_menu.c` | menu states, `start_card_menu_operation()`, checksum recovery, `CARD_HEADER`, title builder |
| `include/dd/state.h` | `DISPLAY_STATE`, `PLAYER_CONFIG` |
| `include/dd/main_config.h` | card filename, icon type, regional title constants |
