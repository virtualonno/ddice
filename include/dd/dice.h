/* Main and attract-mode die pools, meshes, TMD objects, MIME morphing, and die motion. */
#ifndef DD_DICE_H
#define DD_DICE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/game_state.h"
#include "dd/board.h"

struct DICE_MODEL {
    GsDOBJ2 object;
    GsCOORDINATE2 coordinate;
    SVECTOR rotation;
    MATRIX world, screen;
    int column, row, state, orientation_code, model_index, color, chain_extension_count, flash, timer, roll_start_angle, face;
    int side_y, side_x;
    POLY_F4 flat[7];
    POLY_FT4 polygons[7];
    int depth[7];
};

/* Attract-mode die model with packet arrays laid out twelve bytes earlier. */
struct DEMO_DICE_MODEL {
    GsDOBJ2 object;
    GsCOORDINATE2 coordinate;
    SVECTOR rotation;
    MATRIX world, screen;
    int column, row, state, orientation_code, model_index, color, chain_extension_count, flash, timer, roll_start_angle;
    POLY_F4 untextured[7];
    POLY_FT4 polygons[7];
    int depth[7];
};

union MESH_COLOR {
    u_long word;
    CVECTOR cvec;
};

struct MESH_F3 { u_long header; union MESH_COLOR color; u_short normal, v0, v1, v2; };
struct MESH_F4 { u_long header; union MESH_COLOR color; u_short normal, v0, v1, v2, v3; };
struct MESH_FT4 {
    u_long header, uv0, uv1, uv2, uv3;
    u_short normal, v0, v1, v2, v3;
};

union PACKED_POLY_F3 {
    POLY_F3 poly;
    struct { u_long tag, color; long xy0, xy1, xy2; } words;
};

union PACKED_POLY_F4 {
    POLY_F4 poly;
    struct { u_long tag, color; long xy0, xy1, xy2, xy3; } words;
    struct { u_long tag; CVECTOR cvec; } cv;
};

union PACKED_POLY_FT4 {
    POLY_FT4 poly;
    struct { u_long tag, color; long xy0; u_long uv0; long xy1; u_long uv1; long xy2; u_long uv2; long xy3; u_long uv3; } words;
    struct { u_long tag; CVECTOR cvec; } cv;
};

/* Single-word GTE depth holder preserving GCC 2.7.2 MEM_IN_STRUCT_P scheduling. */
struct GTE_DEPTH {
    long depth;
};

struct TMD_OBJECT {
    SVECTOR *vertex; unsigned long vertex_count;
    SVECTOR *normal; unsigned long normal_count;
    unsigned long *primitive; unsigned long primitive_count;
};

struct MIME_MODEL_OBJECT {
    SVECTOR *vertices;
    int vertex_count;
    SVECTOR *normals;
    int normal_count;
    u_long *primitives;
    int primitive_count, scale;
};

struct MIME_MODEL {
    int count;
    SVECTOR *vertices, *normals;
    struct MIME_MODEL_OBJECT *objects;
};

struct MIME_BLOCK {
    SVECTOR *delta;
    int start, count, object;
};

struct MODEL_MIME {
    int count;
    struct MIME_BLOCK *blocks;
    long *weights;
};

struct MIME_FILTER {
    int *coefficients;
    int count, input, output;
};

extern struct DICE_MODEL dice_pool[];
extern struct DEMO_DICE_MODEL demo_dice_pool[];
extern int trial_delay, trial_stage, trial_elapsed, trial_warning;
extern int trial_elapsed_limits[10];
extern struct MIME_MODEL mime_models[];
extern struct MODEL_MIME vertex_mimes[], normal_mimes[];
extern int mime_input_history[][22][32];
extern long blend_weights[][22];

/* Die pool lifecycle, movement, matching, and spawning. */
void initialize_round_dice_pool(void);
void demo_init_dice(void);
void demo_reset_board_and_place_dice(void);
void link_pool_die_model(int die);
void link_configured_die_model(GsDOBJ2 *object);
void demo_link_configured_die_model(GsDOBJ2 *object);
void cycle_board_dice_model(int model);
void cycle_demo_dice_model(int model);
void deactivate_pool_die(int die);
void demo_deactivate_pool_die(int die);
void decode_die_orientation(struct DICE_MODEL *die);
int count_dice_in_state(int state);
int demo_count_dice_in_state(int state);
int count_dice_in_state_by_mark(int state, int mark);
int demo_count_dice_by_state_and_mark(int state, int mark);
int has_no_adjacent_dice(int x, int y);
int any_adjacent_cell_matches_die_state(int x, int y, int state);
int demo_any_adjacent_cell_matches_die_state(int x, int y, int state);
void normalize_board_cell_values(void);
void demo_make_board_values_nonnegative(void);
int mark_and_count_connected_dice(int x, int y, int value, int mark);
int demo_mark_and_count_connected_dice(int x, int y, int value, int mark);
int activate_marked_dice_and_announce_chain(int mark, int player, int value);
int demo_activate_marked_dice_and_announce_chain(int mark, int player, int value);
int activate_matching_dice_and_announce_count(int x, int y);
int activate_or_extend_sinking_die(int die, int player);
int clear_eligible_ones_and_announce(int player);
int start_or_extend_die_sink(int die, int player);
int resolve_dice_group_match(int player, int x, int y);
int demo_resolve_die_group_at_cell(int player, int x, int y);
void place_die_at_cell(int die, int x, int y, int value);
int place_die_with_orientation(int x, int y, int face, int model);
void demo_reposition_die(int die, int x, int y, int value);
void remove_die_from_board_with_sound_cleanup(int die);
void remove_board_die_with_effects(int die);
int dispatch_die_movement(int n, int direction);
int demo_control_die(int n, int direction);
int demo_reset_owned_die(int n);
int demo_rotate_free_die(int n, int step);
int demo_rotate_owned_die(int n, int step);
int demo_slide_owned_die(int n, int step);
void start_die_push(int object, int player, int direction);
void demo_start_push(int n, int player, int direction);
int demo_attach_player_to_die(int player, int x, int y, int direction);
void resolve_moving_die_contacts(int die);
int update_dice_by_state(void);
void demo_update_dice_by_state(void);
void update_demo_dice_motion(void);
void update_falling_die(int die);
void update_falling_die_animation(int die);
void update_sinking_die(int die);
void update_sinking_die_countdown(int die);
int noop_die_update(int die);
int demo_noop_spawn_update(int die);
int update_fixed_interval_die_spawn(int die);
int update_multiplayer_interior_die_spawn(int die);
int update_trial_die_spawn_and_warning_music(int die);
int update_trial_die_spawn_with_forty_die_limit(int die);
int demo_update_alternate_spawn(int die);
int demo_update_capped_trial_spawn(int die);
int demo_update_periodic_fixed_spawn(int die);
int demo_update_trial_spawn(int die);
void set_die_ambient_by_index(int die);
void set_demo_die_ambient_by_index(int die);

/* Die rendering and mesh packet submission. */
void draw_full_die_model(GsDOBJ2 *object, GsOT *ot, int shift, int index);
void draw_all_textured_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int index);
void draw_cached_resting_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die);
void draw_die_by_state(GsDOBJ2 *object, GsOT *ot, int shift, int player);
void draw_die_with_flat_exposed_sides(GsDOBJ2 *object, GsOT *ot, int shift, int die);
void draw_exposed_textured_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die);
void draw_rolling_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die);
void render_all_active_dice(GsOT *ot);
void render_board_dice_and_player_highlights(GsOT *ot);
void render_filtered_active_dice(GsOT *ot);
void render_menu_dice_and_reset_depths(GsOT *ot);
void sort_demo_dice_by_cached_depth(GsOT *ot);
void sort_demo_dice_with_state_lighting(GsOT *ot);
void sort_demo_player_associated_dice(GsOT *ot);
void sort_demo_dice_and_invalidate_depth(GsOT *ot);
PACKET *sort_lit_die_face_ft4(u_long *raw_src, SVECTOR *vertices, SVECTOR *normals, PACKET *buffer, int die_index, int shift, GsOT *ot, int face);
PACKET *demo_sort_lit_die_face_ft4(u_long *raw_src, SVECTOR *vertices, SVECTOR *normals, PACKET *buffer, int die_index, int shift, GsOT *ot, int face);
PACKET *submit_cached_flat_die_face(POLY_F4 *src, PACKET *packet, GsOT *ot, int depth);
PACKET *submit_cached_textured_die_face(POLY_FT4 *src, PACKET *packet, GsOT *ot, int depth);
int show_dice_examples(int page);

/* MIME vertex/normal animation. */
int init_mime_model(int num, unsigned long *model, unsigned long *vertex_data,
                    unsigned long *normal_data, SVECTOR *vertex_buffer, SVECTOR *normal_buffer);
void init_mime_filters(void);
void clear_player_mime_filter_inputs(int player);
void clear_demo_player_mime_inputs(int player);
void set_mime_filter_input(int player, int channel, int value);
void update_mime_blend_weights(int player, unsigned int frame);
void rebuild_actor_mime_vertices(int player);
void reset_actor_vertex_mime_block(int model, int slot);
void restore_mime_object_vertices(struct MIME_MODEL *model, int object);
void restore_first_mime_model_vertices(void);

#endif /* DD_DICE_H */
