# Resident VAB sound effects and Red Book CD-DA

Effects and voices use a resident PsyQ VAB; music uses Red Book CD-DA. `sound_loop.c` performs VAB lookup, player-dependent pitch, screen-space panning, tracked die voices, and loop muting, while `src/shared/cd.c` selects tracks and retries the BIOS CD commands.

## VAB and parameter table

The boot image loads `PSYFORP.VH` at `SPU_VAB_HEAD_ADDR` (`0x80010000`) and stages `PSYFORP.VB` at `SPU_VAB_BODY_STAGE_ADDR` (`0x80175000`) before `SsVabTransBody()`. MAIN calls `SsVabOpenHead()` on the resident header and `SsVabFakeBody(0)`, so downstream images do not upload the sample body again.

`sound_parameters[82]` contains 72 explicit `SOUND_PARAMETER` records across programs 0 through 6: program 0 has 10 tones, program 1 has 15, program 2 has 11, program 3 has 12, program 4 has 6, program 5 has 9, and program 6 has 9. Entries 72–81 are implicit zero records from the C initializer. The lookup fields are program, tone, note, and fine tuning.

`play_demo_sound_at_player()` treats pitch 99 as a sentinel for player-indexed variation: player 0 adds 0 semitones, player 1 adds 2, player 2 subtracts 2, player 3 adds 1, and player 4 subtracts 4. It also adds 10 to both left and right volume before clamping. Other pitch values are used directly. `play_demo_sound_effect()` uses the same VAB record without screen panning.

## Spatial and tracked voices

For a player, `get_player_screen_x()/10` is `pan`, `get_player_screen_y()/8` is `depth`, left is `volume + depth - pan`, and right is `pan + volume + depth`, both clamped to `base + 32`. Die voices derive the same pan/depth from the projected board cell corners. `sound_voices[100][2]` tracks sound ID and SPU voice for up to 100 die slots. `play_tracked_sound_at_die_position()` records both; `stop_tracked_die_sound()` keys off the voice unless it is the score-loop voice.

```math
v1
pan: floor(screen_x / 10)
depth: floor(screen_y / 8)
left: base + depth - pan + boost
right: base + depth + pan + boost
player_pitch: pitch + player_offset
```

`sound_loop.c` owns two `SOUND_LOOP` records. Loop 0 is the score loop and loop 1 is the secondary loop. `restart_score_sound_loop()` starts sound 12 at `ginfo.sound_volume / 3`; any `SsUtKeyOn()` returning the loop voice restarts that loop rather than treating it as an ordinary die voice. `mute_sound_loops_and_die_voices()` sets both loop voices and all 100 tracked voice volumes to zero. `restore_sound_loop_and_die_volumes()` restores loop volume to one-third and live die voices to one-half.

## CD-DA

`src/shared/cd.c` maintains `disk_type`, `toc_count`, `disc_mode`, and the two-entry `cd_tracks` array. `cd_play(track)` writes the track and terminator to `cd_tracks`, calls `CdPlay(2, ...)` for a nonzero track, and sets CD volume to `ginfo.cd_volume`; track zero pauses/mutes by calling `CdPlay(0, ...)` and `cd_set_vol(0)`. The gameplay table uses tracks 2–12, while `PLAYER_CONFIG.alt_bgm_track` is initialized to 13 but is not selected by the normal `cd_play()` table.

Trial warning logic in `trial_modes.c` switches to track 7 when `ginfo.dice_count - count_dice_in_state(-1)` reaches `player_config->object_count - 5`. It restores the prior `ginfo.cd_status` only when the count falls below `object_count - 9`. These two thresholds are deliberately different, producing hysteresis. `cd_disk_check()` has the source-preserved serial search/retry behavior documented in the boot chapter.

VAB records, player pitch, screen panning, die voice ownership, and CD-DA track state are separate layers. Muting a loop does not stop the die table, and selecting a music track does not reload the VAB body.

## Sources

| Source | Symbols |
| --- | --- |
| `src/SLUS/main.c`, `include/dd/tim_slots.h` | VAB staging/upload |
| `src/MAIN/hud/sound_loop.c` | sound table, panning, pitch, loops, tracked voices |
| `include/dd/sound.h` | `SOUND_PARAMETER` |
| `src/shared/cd.c` | `cd_play()`, CD mode and disc check |
| `src/MAIN/puzzle/trial_modes.c` | danger-music thresholds |
