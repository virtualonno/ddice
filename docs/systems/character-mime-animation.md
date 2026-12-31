# Character MIME vertex-morph animation

Character poses are in-place vertex morphs. `model_parse.c` maps the resident TMD, `model_mime.c` selects and blends CAT0 VDF differences, `fragments/face_scene.inc` advances the packed animation state, and `model_restore.c` restores base vertices before the next owner uses the shared scratch.

## TMD/VDF memory contract

`include/dd/tim_slots.h` puts `TMD_DICE_ADDR` at `0x80024000`, `MIME_VERTEX_SCRATCH_ADDR` at `0x8002d000`, and `VDF_CAT0_ADDR` at `0x80036000`. `model_parse.c` maps the TMD objects and stores the base vertex pointers. `model_mime.c` reads VDF channels from CAT0, applies weighted vertex differences into `MIME_VERTEX_SCRATCH_ADDR`, and links the resulting vertices into the current player model. The same scratch is reused for the other player and for menu faces, so it is a frame-local working area.

The animation selector is `PLAYER_STATE.animation`, a base-1000 packed value. `fragments/face_scene.inc` decodes `channel = animation / 1000 - 1` and `remaining = animation % 1000`. An assignment `(channel + 1) * 1000 + ticks` therefore selects one VDF channel and a countdown. When `remaining` expires, `face_scene` chooses the next action and `model_restore.c` returns the vertices to their base coordinates before a new morph is applied.

## Pose channels

The active face-scene code treats channels 7 through 12 as idle pulse poses, channel 13 as a spin/score reaction, and channels 17, 18, 20, and 21 as held poses. Channels 15 and 21 are used by periodic mime filters; victory and eliminated scenes select their own cheer/death channels and hold them with a long tick count. Idle pulses use `ginfo.frame` phases, including a 144-frame half-cycle for channel 15 and a `ginfo.frame % 1000 < 80` window for channel 21. Menu face scenes use the same packed state but select menu-specific channels and camera transitions.

`player_actions.c` selects walk, push, roll, reaction, and result actions. The action layer does not copy a complete mesh for each pose; it changes the channel/tick state, applies VDF deltas, and relies on restoration. `model_restore.c` is therefore semantically necessary after a draw or an exit from the face scene, not an optional cleanup.

## Render boundary

`model_parse.c` and `model_mime.c` feed the standard `GsSortObject4()`/mesh packet path. The current vertices can be rendered by more than one object before restoration, which is why the code stores base coordinates and restores them explicitly. DEMO's `player_animation.c` provides an older action wrapper around the same general TMD/VDF idea, but its source ownership and packet path are separate.

MIME is a shared-vertex, base-1000 channel machine: TMD supplies the base, CAT0 VDF supplies deltas, `0x8002d000` and `0x80036000` supply the working memory, and `model_restore.c` closes every pose boundary.

## Sources

| Source | Symbols |
| --- | --- |
| `include/dd/tim_slots.h` | `MIME_VERTEX_SCRATCH_ADDR`, `VDF_CAT0_ADDR` |
| `src/MAIN/dice/model_parse.c` | TMD mapping and base vertices |
| `src/MAIN/dice/model_mime.c` | VDF selection/blending |
| `src/MAIN/dice/model_restore.c` | vertex restoration |
| `src/MAIN/fragments/face_scene.inc`, `player_actions.c` | animation packing and action channels |
| `src/DEMO/player/player_animation.c` | DEMO wrapper |
