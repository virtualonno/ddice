/* 3D menu cube, title/options/manual/gallery screens, mode setup, and round results. */
#ifndef DD_MENUS_H
#define DD_MENUS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"

/* Six menu models. Coordinate/matrix prefix uses the SDK layouts. */
struct MENU_MODEL {
    GsDOBJ2 object;
    GsCOORDINATE2 coordinate;
    SVECTOR rotation;
    MATRIX local_world, local_screen;
    GsCOORDINATE2 pivot;
    SVECTOR pivot_rotation;
    int x, y;
    short parent, hinge;
};

struct MENU_LABELS { char text[6][16]; };

extern struct MENU_MODEL menu_models[];
extern const struct MENU_LABELS menu_labels;
extern int menu_color_frame;
extern GsRVIEW2 resource_view;
extern POLY_FT4 achievement_panel, display_border;
extern int display_achievements[15];

extern char result_endless_text[], result_score_text[], result_level_text[];
extern char result_grade_x_text[], result_grade_a_text[], result_grade_b_text[], result_grade_c_text[], result_grade_d_text[], result_press_confirm_text[];
extern char records_data_text[], records_time_text[], records_level_placeholder_text[], records_maximum_chain_initials[], records_score_initial[], records_maximum_suffix[];
extern char records_chain_suffix[], records_score_suffix[], records_dice_text[], records_average_text[], records_average_decimal_point_text[];
extern char round_player_label_format[];
extern const char celebration_player_text[];

/* 3D menu cube, actor, camera, and label transitions. */
void load_menu_tim(void);
void load_menu_tims(void);
void link_menu_models(void);
void init_menu_pivots(void);
void init_menu_selection_actor(int selected); /* callers pass the selection, which it ignores */
void position_menu_actor_at_selection(short selected);
void animate_menu_actor(int index, int action);
void move_menu_actor(int index, int selected);
void sort_menu_actor_unbuffered(GsOT *ot);
void sort_menu_actor_buffered(GsOT *ot, int buffer);
void set_menu_face_attribute_mask(unsigned long mask, int set);
void set_menu_camera_front_view(void);
void advance_menu_camera_to_angled_view(void);
void return_menu_camera_to_front_view(void);
void demo_advance_menu_camera_to_angled_view(void);
void demo_return_menu_camera_to_front_view(void);
void draw_menu_faces_and_advance_color(int selected, GsOT *ot, int buffer);
void draw_menu_faces_at_current_color(short selected, GsOT *ot, int buffer);
void demo_draw_menu_faces_at_current_color(short selected, GsOT *ot, int buffer);
void set_menu_hinge(short index, short parent, short hinge);
void set_menu_origin(short index, int x, int y);
void layout_menu_strip(short selected, short mode);
void layout_menu_steps(short selected, short mode);
void layout_menu_faces(short selected, short mode);
void setup_menu_faces(short selected, short mode);
void fold_menu_faces(int time);
void animate_menu_fold_and_zoom(int selected, int time);
void demo_animate_menu_fold_and_zoom(int selected, int time);
void animate_menu_selection_fold_and_label_descent(short selected, short mode);
void animate_menu_return_and_unfold(short selected, short mode);
void draw_fading_menu_label(short selected, GsOT *ot, short time);
void draw_descending_rotated_menu_label(short selected, GsOT *ot, short time);
void draw_menu_label_rotation_transition(int selected, GsOT *ot, int time);
void draw_descending_upright_menu_label(int selected, GsOT *ot, int time);
void compute_menu_cycling_rgb(short *red, short *green, short *blue);
void update_menu_world_and_player_screen_matrices(void);

/* Top-level screens, options, pause, manual, tutorials, and gallery. */
int run_title_menu(void);
int game_mode_menu(void);
int manual_menu(void);
void option_menu(void);
void ranking_menu(void);
void attract_ranking(void);
void config_menu(void);
void sound_menu(void);
void adjust_screen(void);
int rules_menu(void);
int technique_menu(void);
int tips_menu(void);
void run_staff_roll(void);
void run_gallery_menu(void);
int show_manual(int page);
void draw_manual_menu(short selected, short page, GsOT *ot);
void draw_config_menu(short selected, short page, int *values, GsOT *ot);
void draw_game_type_labels_and_indicator(short selected, GsOT *ot);
void draw_game_type_menu_options(short selected, GsOT *ot);
void draw_practice_settings_menu(short selected, GsOT *ot);
void draw_pause_label_and_box(int x, int y, GsOT *ot, int w, int h, int color, int selected);
void demo_draw_pause_label_and_box(int x, int y, GsOT *ot, int w, int h, int color, int selected);
void draw_demo_pause_menu(GsOT *ot, int selected, int mode);
int update_and_draw_pause_menu(int paused);
void init_tutorial_panel(void);
void initialize_manual_demo_scene(int mode, int x, int y);
int advance_demo_input_script(int player, short *script, int pos, int speed);
int run_selected_manual_tutorial(int menu);
int run_manual_controls_tutorial(void);
int run_manual_scoring_tutorial(void);
int run_manual_floor_tutorial(void);
int run_manual_chain_tutorial(void);
int run_manual_happy_one_tutorial(void);
int run_manual_mode_demo(int mode);
void draw_gallery_corner_brackets(int x, int y, int w, int h, GsOT *ot);
int draw_gallery_grid_and_captions(int selected, int frame, GsOT *ot);
int draw_demo_gallery_grid(int selected, int frame, GsOT *ot);
void draw_rotated_gallery_tile(int x, int y, int w, int h, int angle, int item, GsOT *ot);
void init_gallery_tile_quad(unsigned short tpage, int x, int y);
void show_gallery_unlock(int item);
void show_demo_gallery_unlock_animation(int item);
void show_stage_title_popup(int stage);
void refresh_gallery_unlock_flags(void);
void refresh_demo_gallery_unlock_flags(void);
void check_gallery_stage_group_unlock(int group);
void check_demo_gallery_stage_group_unlock(int group);
void refresh_persistent_data_and_gallery_unlocks(void);
void clamp_persistent_score_records(void);
void validate_persistent_records_and_settings(void);
void init_default_score_records(void);
void initialize_demo_default_score_records(void);

/* Mode presets, game-type setup, and round/match result screens. */
void init_trial_mode_preset(void);
void init_battle_mode_preset(void);
void init_five_player_mode_preset(void);
void init_mode_three_preset(void);
void reset_mode_preset(int mode);
void restore_mode_config_callbacks(void);
int run_game_mode_setup(void);
int dispatch_game_mode_results(void);
int run_game_type_menu(struct RESOURCE_CAMERA *camera);
int select_game_type(struct RESOURCE_CAMERA *camera);
int select_alternate_resource_mode(struct RESOURCE_CAMERA *camera);
int run_resource_versus_options(struct RESOURCE_CAMERA *camera);
int run_resource_selection_for_mode(void);
int show_resource_practice_settings(struct RESOURCE_CAMERA *camera, int frame);
int play_game_type_camera_intro(int mode, struct RESOURCE_CAMERA *camera);
int play_game_type_camera_transition(int mode, struct RESOURCE_CAMERA *camera);
int play_round_intro_camera_sweep(int page, struct RESOURCE_CAMERA *camera);
int animate_resource_camera_transition(int mode, struct RESOURCE_CAMERA *camera);
int determine_round_winner_with_count_tiebreak(void);
int resolve_demo_two_player_winner_index(void);
int get_packed_result_grade_tier(int packed);
void format_packed_result_grades(char *dst, int packed);
void enter_trial_record_name_and_update_rankings(void);
void enter_demo_trial_records_and_show_rankings(void);
int show_trial_results_and_enter_rankings(void);
int show_board_scatter_results(void);
int show_versus_round_results(void);
int show_versus_result_animation(int winner);
int show_multiplayer_round_results(void);
int run_multiplayer_winner_camera_sweep(void);
int show_puzzle_results_and_advance(void);
int show_round_winner(void);
int show_match_winner_celebration(int winner);
int show_match_winner_menu(int winner);
void show_demo_score_results(void);
int show_demo_versus_results(int winner);
void play_demo_dice_scatter_outro(void);
int play_demo_multiplayer_result_sweep(void);
int play_demo_puzzle_stage_outro(void);
int play_demo_versus_result_sweep(void);

#endif /* DD_MENUS_H */
