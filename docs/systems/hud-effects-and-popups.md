# Score popups, particles, and HUD panels

HUD work is a set of fixed pools and packet-producing state machines. Die-clear effects, score/damage orbs, clock ticks, slot panels, sparks, shadows, digits, labels, and particles all submit into the active ordering table; MAIN and DEMO preserve different display-effect records around the same sprite substrate.

## Die-clear effects

`DISPLAY_EFFECT` in `include/dd/hud.h` is MAIN's 28-byte record: `x`, `y`, `depth`, `half_width`, `half_height`, `countdown`, `delay_ticks`, `draw_ticks`, `shade_intensity`, `player`, and `frame_index`. `DEMO_DISPLAY_EFFECT` omits `draw_ticks`, so the DEMO record is 24 bytes and its fields after `delay_ticks` shift by four bytes. MAIN's `display.c` owns `display_effects[100]`; DEMO's `display.c` owns the corresponding DEMO array.

`schedule_die_clear_effect()` reserves an effect slot, records the die's projected center and depth, initializes delay and draw counters, and associates a player. `update_die_clear_effect_quad()` advances the countdown, fades shade intensity, and submits the shockwave quad only while its draw window is live. A die with `state == -1` is used as the timing anchor; the effect is independent of the die's eventual pool removal. `display.c` also handles the player/die highlight pass and hides the effect when its entity is no longer active.

## SCORE_POPUP trajectory

`popup_spawn.c` initializes thirty `SCORE_POPUP` slots and `score_pending[5]`. `dispatch_die_score_or_damage_popups()` converts the board cell's projected center into an origin, then dispatches Trial score or Wars health. A full pool falls back to `score_pending[0]` in Trial or subtracts directly from `health_pending[player]` in Wars.

Trial uses states `5 -> 1 -> 2 -> 3 -> 0`. State 5 sets radius to `(amount << 6) + 0x555`, caps it at `0x4000`, chooses three trail sprites unless the radius exceeds `0x3000`, and computes intensity `amount / 4 + 160` capped at 255. State 1 counts down `fade`. State 2 performs 20 curved arc steps and 25 triangular homing steps toward `(0,-180)`; state 3 adds `amount` to `score_pending[0]` and releases the slot. The arc alternates clockwise/counterclockwise by `direction`.

Wars health popups use the same thirty slots but states `5 -> 6 -> 1 -> 2 -> 3 -> 4 -> 0`. Their radius is `(amount << 9) + 0x555`; the target is `setup_panel_positions[player]` plus `setup_panel_horizontal` and `setup_panel_offset`. State 2 has a 15-step arc followed by 25 triangular steps. State 3 subtracts the amount from `health_pending`, starts a score flash and animation 13 for five frames, and state 4 fades out.

```timing
v1
title "Trial and Wars popup phases"
unit "frames"
lane Trial_Score_Orb
lane Wars_Health_Orb
span Trial_Score_Orb range=0..19 label="arc" fill=light
span Trial_Score_Orb range=20..44 label="homing" fill=solid
span Wars_Health_Orb range=0..14 label="arc" fill=light
span Wars_Health_Orb range=15..39 label="homing" fill=solid
```

```math
v1
triangular_25: 25 * 26 / 2
last_trial_part: 24 * 25 / 2
trial_radius: (amount << 6) + 0x555
wars_radius: (amount << 9) + 0x555
```

## Clock and slot panels

`EFFECT_CLOCK` contains `GsSPRITE sprites[13]`—12 radial ticks and one trailing unused slot—plus `x`, `y`, and `scale`. `EFFECT_HUD` contains six `POLY_G4` tiles, six `POLY_F4` shadows, `x`, `y`, and six short `values`. `effect_color.c` builds slot panels from `players[player].mode_counters`: negative values increment displayed counts, values 1 through 6 draw a die sprite, and values below 7 draw the shadow. Wars uses the health/status panel; Battle uses face slots; Trial and Puzzle use the mode-specific overlays.

`POPUP_STATE` in `include/dd/hud.h` is the small `{ value, ticks, player }` exhibition state. It is separate from the thirty `SCORE_POPUP` records and is consumed by HUD notice code rather than the score-orb trajectory.

## Particles and packets

`sprite_setup.c` initializes font, clock, HUD trail, and effect sprites with their region-specific CLUT coordinates. `particle_draw.c` submits setup particles and shadows with timed positions; `spark_quads.c` builds die-clear spark quads; `number_draw.c` renders scaled digits into the active packet arena. `effect_packets.c` supplies the board-wall and effect geometry. `popup_draw.c` writes polygon coordinates and the six-sample history trail; `popup_text.c` labels amounts and results.

All these paths use the active `GsOT` and packet work base. The effect pools are not dynamically allocated. A missed slot is handled by pending score/health or by skipping the effect; a pool overflow does not grow the frame's packet arena.

Popup state and game credit are intentionally separated: the orb can still be visible after its amount has been queued, while the die-clear shockwave, clock, slot panel, and particles each own independent fixed state.

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/hud.h`, `src/MAIN/hud/display.c`, `src/DEMO/hud/display.c` | display-effect records and shockwaves |
| `src/MAIN/score/popup_spawn.c`, `score_popups.c`, `popup_draw.c`, `popup_text.c` | popup pool and trajectories |
| `include/dd/effects.h`, `src/MAIN/fx/effect_color.c` | `EFFECT_CLOCK`, `EFFECT_HUD`, slot panels |
| `include/dd/hud.h` | `POPUP_STATE` |
| `src/MAIN/fx/sprite_setup.c`, `particle_draw.c`, `spark_quads.c`, `number_draw.c` | sprite, particle, spark, and number packets |
