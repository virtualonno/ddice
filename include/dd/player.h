/* Player movement, input history, pad queries, rendering, and die-rider interaction. */
#ifndef DD_PLAYER_H
#define DD_PLAYER_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/dice.h"

extern unsigned char combined_input[];
extern int effect_demo_buttons[];
extern short player_target_angle[5];

/* Player lifecycle, grid motion, and die riding. */
void initialize_round_players(void);
void demo_init_players(void);
void reset_player_at_board_cell(int player, int x, int y);
void demo_reset_player_at_board_cell(int player, int x, int y);
void reenter_player_on_available_die(int player);
void eliminate_player(int player);
int update_player_removal_animation(int player);
int update_demo_player_removal_animation(int player);
void set_player_animation(int player, int animation, int duration);
void set_actor_animation_scale(int player, int animation, long scale);
void update_all_player_actions(void);
void update_demo_players_motion_and_animation(void);
void apply_player_directional_input_and_turn(int player);
void apply_demo_player_directional_input_and_turn(int player);
void clamp_player_to_board_bounds(int player);
void clamp_demo_player_to_board(int player);
void resolve_player_cell_movement(int player);
void demo_resolve_player_grid_motion(int player);
void update_player_cell_from_position(int player);
void update_demo_player_cell_from_position(int player);
void adjust_player_position_to_die_or_ground(int player);
void adjust_demo_player_position_to_die_or_ground(int player);
void step_player_along_direction(int player, int direction);
void demo_step_player_toward_target_axis(int player, int direction);
void demo_return_player_to_target_and_set_pad_bit(int player);
void demo_refresh_die_transforms_after_player_move(int first, int second);
void demo_sync_player_die_from_cell(int player);
void process_active_die_riders(int die);
void update_visible_players_on_relocated_die(int die);
void apply_die_impact_to_ground_players(int die, int x, int y);
void apply_demo_die_impact_to_ground_players(int die, int x, int y);
void attach_players_at_cell_to_die(int die, int x, int z);
void assign_die_to_visible_demo_players_at_cell(int die, int x, int z);
int find_active_player_riding_die(int die);
int find_active_player_on_die(int die);
int board_cell_die_index(int x, int y);
int demo_board_cell_die_index(int x, int y);
int any_active_player_blocks_cell(int x, int y);
int cell_has_ground_player_or_nearby_rider(int x, int y, int die);
int any_visible_demo_player_at_cell(int x, int y);
int any_visible_demo_player_blocks_die_placement(int x, int y, int die);
int is_ground_player_enclosed_by_idle_dice(int player);
int demo_ground_player_surrounded_by_idle_dice(int player);
void toggle_player_flag_on_confirm_with_sound(int player);

/* Player screen projection and sorting. */
void project_player_origins_to_screen(void);
void sort_visible_player_models(GsOT *ot);
void sort_player_models_at_fixed_depth(GsOT *ot, int depth);
void sort_player_models_with_cached_matrices(GsOT *ot);
void sort_player_models_with_die_depth(GsOT *ot, int buffer);
void sort_demo_players_beyond_ot_limit(GsOT *ot, int limit);
void sort_demo_players_with_stationary_die_depth(GsOT *ot, int buffer);
void init_player_die_displays(void);
void demo_init_player_die_displays(void);
void draw_player_die_displays(int player);
void demo_draw_player_die_displays(int player);
void link_player_die_display_model(int player);
void demo_link_player_die_display_model(int player);
void position_and_scale_player_die_display(int player);
void demo_position_and_scale_player_die_display(int player);
void init_player_notice_quad(u_short tpage, int abr);
void clear_player_markers(void);
void set_player_marker(int player, int kind);
void draw_player_markers(GsOT *ot);
int find_player_face_slot(int player, int face);
int reserve_player_face_slot(int player, int face);
int get_player_screen_x(short player);
int get_player_screen_y(short player);
int get_projected_player_x(short player);
int get_projected_player_y(short player);

/* Pad polling and input history. */
int is_player_pad_connected(short player);
int is_demo_player_pad_available(short player);
int get_player_pad_state(int player);
int demo_get_player_pad_state(int player);
unsigned int get_masked_player_input(int player, unsigned int mask);
unsigned int get_demo_player_masked_input(int player, unsigned int mask);
int input_state_has_all_buttons(unsigned int state, unsigned int mask);
int demo_input_state_has_all_buttons(unsigned int state, unsigned int mask);
int get_player_button_hold_frames(int player, unsigned int mask);
int get_demo_player_pad_hold_frames(int player, unsigned int mask);
int player_input_has_all_buttons(int player, unsigned int mask);
int demo_player_input_has_all_buttons(int player, unsigned int mask);
int player_or_combined_input_has_all_buttons(int player, unsigned int mask);
int player_input_frame_has_all_buttons(int player, int frame, unsigned int mask);
int demo_player_input_frame_has_all_buttons(int player, int frame, unsigned int mask);
int aggregate_input_has_all_buttons(unsigned int mask);
int demo_aggregate_input_has_all_buttons(unsigned int mask);
int player_pad_just_pressed(int player, unsigned int mask);
int demo_player_pad_just_pressed(int player, unsigned int mask);
int player_or_combined_pad_just_pressed(int player, unsigned int mask);
int any_player_pad_just_pressed(unsigned int mask);
int demo_any_player_pad_just_pressed(unsigned int mask);
int player_pad_just_released(int player, unsigned int mask);
int demo_player_pad_just_released(int player, unsigned int mask);
int first_player_holds_start_select(void);
void set_player_pad_bits(int player, unsigned int mask);
void demo_set_player_pad_bits(int player, unsigned int mask);
void set_player_pad_history_bits(int player, int frame, unsigned int mask);
void demo_set_player_pad_history_bits(int player, int frame, unsigned int mask);
void clear_player_pad_bits(int player, unsigned int mask);
void demo_clear_player_pad_bits(int player, unsigned int mask);
void clear_all_players_pad_bits(unsigned int mask);
void demo_clear_all_players_pad_bits(unsigned int mask);
void clear_older_player_input_history(int player);
void clear_demo_older_player_input_history(int player);

#endif /* DD_PLAYER_H */
