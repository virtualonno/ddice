# Menus, interactive tutorials, and gallery unlocks

The front end is one 3-D face-scene machine with camera, label, transition, and selection helpers. Manual pages and five interactive lessons reuse that scene and HUD packet path; Gallery unlocks are a separate persistent threshold table that selects fifteen resident texture slots.

## Face-scene menu architecture

`fragments/face_scene.inc` owns the six-face menu object and decodes `PLAYER_STATE.animation` in the same base-1000 form used by MIME. `fragments/face_labels.inc` supplies labels, `fragments/face_transitions.inc` supplies face-to-face interpolation, and `fragments/title_loop.inc`/`fragments/title_display.inc` run the title-side frame loop. `flag_camera.c`, `flag_selection.c`, `flag_transitions.c`, `flag_labels.c`, and `flag_options.c` handle the flag-shaped selection scenes and options pages.

`menu_setup.c`, `menu_camera.c`, `menu_zoom.c`, and `menu_transitions.c` connect the 3-D menu model to mode selection. `game_type_menu.c`, `board_menu.c`, and `config_menu_control.c` change `mode_configs`, while `menu_text.c` and locale headers supply labels. A menu confirm is therefore a state transition plus camera/face animation, not a 2-D cursor-only operation.

## Tutorials and manual

`manual.c` and `manual_menu_control.c` page through manual records. `menu_tutorials.c` contains five interactive lessons: Trial, Battle, Wars, Puzzle, and the general movement lesson. `dice_examples.c` contains two die examples, and `puzzle_examples.c` contains the Puzzle example path. Each lesson drives a small board, calls `poll_game_continue()`, uses `DD_CUE()` for selected scripted cues, and draws the same help box and upper HUD highlights as gameplay.

The lesson files use `face_scene`/camera helpers to stage the board, then inject scripted die placement and player animation. The Japanese help path uses the Kanji box; USA and Europe use the bitmap help path. Exiting a lesson returns through the menu transition rather than reinitializing the whole boot graph.

## Gallery unlocks

`gallery.c` displays 15 slots. `fragments/gallery_unlock.inc` computes flags in `display_achievements`: slots 0–9 require all ten numbered stages in the corresponding Puzzle decade to have status 2 or higher; slots 10–14 use record thresholds. The record tests are strict `>` comparisons. The source includes thresholds such as `display_state.records[0][0].score > 10000`, so equality does not unlock. `gallery_unlock` also uses Trial/chain/time/MCS records and `display_state.enabled` negative perfect flags for later slots.

Gallery tiles use resident TIM data and the same ordering-table/HUD projection path as the menus. `gallery.c` navigates the fixed 15-slot array and calls `show_gallery_unlock()` for the locked explanation; the recursive tail in that helper is not reached by the normal selection path.

## Unreached developer overlays

The source preserves three debug paths: `draw_player_and_die_debug_hud()` in the player/display helpers, `draw_trial_spawn_statistics()` in `trial_modes.c`, and the `resource_camera_debug.c` camera selector. The latter has a missing `case 10:` in its switch, so the corresponding camera overlay cannot be selected through the ordinary dispatch. These are linked/decompilation evidence, not retail menu choices.

Menus, tutorials, gallery, and debug overlays share the same 3-D face scene and packet infrastructure, but their progression contracts differ: tutorial cues are scripted, Gallery uses persistent strict thresholds, and the developer overlays are not reachable menu features.

## Sources

| Source | Symbols |
| --- | --- |
| `src/MAIN/fragments/face_scene.inc`, `face_labels.inc`, `face_transitions.inc` | 3-D face menu state |
| `src/MAIN/fragments/title_loop.inc`, `flag_camera.c`, `flag_selection.c`, `flag_transitions.c` | title/flag selection |
| `src/MAIN/menu/menu_setup.c`, `menu_camera.c`, `menu_zoom.c`, `menu_transitions.c` | menu object and transitions |
| `src/MAIN/menu/menu_tutorials.c`, `manual.c`, `manual_menu_control.c`, `dice_examples.c`, `puzzle_examples.c` | tutorials/manual |
| `src/MAIN/puzzle/gallery.c`, `src/MAIN/fragments/gallery_unlock.inc` | 15-slot Gallery and thresholds |
| `src/MAIN/puzzle/trial_modes.c`, `resource_camera_debug.c` | debug overlays |
