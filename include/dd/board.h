/* Board geometry, cells, walls, themes, puzzle stages, presets, and board AI. */
#ifndef DD_BOARD_H
#define DD_BOARD_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"

struct CELL {
    int value, dice;
    SVECTOR vertices[4];
    POLY_F4 small;
    union {
        POLY_F4 large;
        POLY_FT4 textured;
    } surface;
    int depth;
};

struct AI_STATE {
    unsigned int direction[5];
    int tries[5], enabled[5], latched[5], negative[8][5], timer[5];
};

struct BOARD_TRIPLE {
    short x, y, value;
};

extern struct CELL board_squares[11][11];
extern const int step_x[5], step_y[5];
extern char board_normal_text[];
extern char board_ice_text[];
extern char board_stone_text[];
extern char board_empty_text[];
extern char board_regular_text[];
extern char board_small_text[];
extern char board_number_format[];

/* Board geometry, walls, rendering, and themes. */
int board_cell_in_bounds(int x, int z);
int board_cell_effect_scale(int x, int z);
int board_cell_hud_scale(int x, int z);
void clear_board_cell(int x, int y);
void demo_clear_board_cell(int x, int y);
void demo_clear_all_board_cells(void);
void block_empty_board_cell(int x, int y);
void block_all_empty_board_cells(void);
void unblock_empty_board_cell(int x, int y);
void init_round_board(void);
void init_board_geometry_and_theme(int width, int height);
void demo_init_board_geometry_and_theme(int width, int height);
void apply_board_theme_colors(int width, int height);
void apply_board_tile_texture(int width, int height);
void demo_apply_board_theme_colors(int width, int height);
void demo_apply_board_tile_texture(int width, int height);
void load_full_board_texture(int width, int height);
void initialize_board_wall_geometry(void);
void demo_initialize_board_wall_geometry(void);
int draw_cached_board_walls(GsOT *ot);
int demo_draw_cached_board_walls(GsOT *ot);
int project_and_draw_visible_board_walls(GsOT *ot);
int demo_project_and_draw_visible_board_walls(GsOT *ot);
void project_board_cells(void);
void demo_project_board_cells(void);
void sort_all_board_cells(GsOT *ot);
void project_and_sort_all_board_cells(GsOT *ot);
void project_and_sort_demo_board_tiles(GsOT *ot);
void prepare_and_sort_board_squares(GsOT *ot);
void sort_board_squares(GsOT *ot);
void render_die_by_state(GsDOBJ2 *object, GsOT *ot, int shift, int die);
void submit_cached_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int player);

/* The fast TMD entry points return the next packet in the work area. */
PACKET *GsTMDfastF4L(u_long *, SVECTOR *, SVECTOR *, PACKET *, int, int, GsOT *);
PACKET *GsTMDfastF4NL(u_long *, SVECTOR *, SVECTOR *, PACKET *, int, int, GsOT *);
PACKET *GsTMDfastTF4L(u_long *, SVECTOR *, SVECTOR *, PACKET *, int, int, GsOT *);
PACKET *GsTMDfastTF4NL(u_long *, SVECTOR *, SVECTOR *, PACKET *, int, int, GsOT *);

/* Board settings menus and mode preset limits. */
void draw_versus_settings_menu(short selected, GsOT *ot);
void draw_match_settings_menu(int selected, GsOT *ot);
void clamp_mode_config_zero(void);
void clamp_mode_config_one(void);
void clamp_mode_preset_two(void);
void normalize_mode_preset_three(void);
void apply_round_time_setting(int mode, int setting);

/* Puzzle stage builders and stage completion. */
void setup_puzzle_stages_1_to_10(int stage);
void setup_puzzle_stages_11_to_20(int stage);
void setup_puzzle_stages_21_to_30(int stage);
void setup_puzzle_stages_31_to_40(int stage);
void setup_puzzle_stages_41_to_50(int stage);
void setup_puzzle_stages_51_to_60(int stage);
void setup_puzzle_stages_61_to_70(int stage);
void setup_puzzle_stages_71_to_80(int stage);
void setup_puzzle_stages_81_to_90(int stage);
void setup_puzzle_stages_91_to_100(int stage);
void place_puzzle_stage_die(int x, int y, int face, int model);
void set_puzzle_player_start_and_steps(int x, int y, int steps);
void initialize_puzzle_stage(int stage);
void generate_random_puzzle_stage(int level);
void setup_demo_puzzle_stage_preview(int stage);
int run_demo_stage_preview_frame(void);
int handle_puzzle_stage_selection_and_camera_rotation(void);
int count_puzzles_above_status(int status);
int get_puzzle_status(int stage);
void set_puzzle_status(int stage, int status);
void clear_puzzle_progress_flags(void);
int check_trial_stage_completion(void);
int check_last_surviving_player(void);
int check_round_end_and_update_player_audio(void);
int determine_two_player_round_result(void);
int check_demo_last_player_standing(void);
int check_demo_solo_completion(void);
int check_demo_two_player_result(void);
int update_demo_puzzle_result(void);

/* Computer-opponent board evaluation and movement planners. */
void initialize_board_ai(void);
void initialize_demo_ai_state(void);
void update_board_ai(void);
void refresh_ai_board(void);
int ai_board_value_at(int x, int y);
int ai_die_top_after_roll(int orientation, int direction);
void apply_advanced_ai_age_delta_step(int player);
void apply_advanced_ai_ground_die_search(int player);
void seek_rollable_die_for_advanced_ai(int player);
void apply_ai_ground_wander_high_turn_rate(int player);
void apply_ai_relative_age_wander_step(int player);
void apply_basic_ai_ground_die_search(int player);
void apply_basic_ai_sinking_die_escape(int player);
void choose_ai_one_face_move(int player, int flag);
void choose_ai_partial_cluster_direction(int player);
int choose_ai_roll_setup_step(int player, int x, int y, int face);
void choose_partial_cluster_move(int player);
void evaluate_ai_roll_paths(int player, int x, int y);
int get_board_value_or_zero(int x, int y);
void latch_ai_cluster_growth_move(int player, int x, int y, int dir);
int opposite_ai_direction(int dir);
void prefer_rolling_one(int player, int flag);
void pursue_ground_player_or_seek_cluster(int player);
void pursue_ground_player_or_seek_one(int player, int flag);
void pursue_sampled_sinking_die(int player, int flag);
void search_ai_rolls(int player, int x, int y);
void update_advanced_ai(int player, int flag);
void apply_ai_direction(int player, int dir);
void latch_ai_direction(int player, int dir);
void latch_basic_ai_wander_direction(int player);
int pursue_active_player(int player, int flag);
void run_ai_strategy(int player, int flag);
int seek_one_roll(int player);
void select_ai_direction(int player);
int update_player_ai(int player, int flag);
void seek_cluster_completion(int player, int flag);
int demo_seek_cluster_completion(int player);

void place_manual_demo_dice(struct BOARD_TRIPLE *table, int count);

#endif /* DD_BOARD_H */
