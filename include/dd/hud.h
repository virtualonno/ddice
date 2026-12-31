/* HUD displays, popups, score flashes, banners, clocks, notices, and particle pools. */
#ifndef DD_HUD_H
#define DD_HUD_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"

struct DISPLAY_EFFECT {
    short x, y;
    int depth;
    short half_width, half_height;
    short countdown, delay_ticks;
    short draw_ticks;
    unsigned short shade_intensity;
    int player, frame_index;
};

struct DEMO_DISPLAY_EFFECT {
    short x, y;
    int depth;
    short half_width, half_height;
    short countdown, delay_ticks;
    unsigned short shade_intensity;
    int player, frame_index;
};

struct MODEL_DISPLAY {
    GsDOBJ2 object;
    GsCOORDINATE2 coord;
    SVECTOR rotate;
    MATRIX local, light;
    GsOT ordering[2];
    GsOT_TAG tags[2][2];
};

struct TEXT_GAUGE {
    short x, y, ticks;
    char text[20];
    short length, kind, player;
};

struct POPUP_STATE { int value, ticks, player; };

struct DISPLAY_MESSAGE {
    int time;
    short x0, y0, x1, y1;
    int value, player, slot, kind;
};

struct ALERT_MARK { int timer, value; };
struct SETUP_SHADOW { short x, y; int depth; short timer; };
struct SETUP_PARTICLE { short x, y; int depth; short timer, phase; };
struct SETUP_DIGIT {
    short x, y, value, initial_scale, timer, phase;
    u_char color;
};
struct SETUP_NOTICE { short x, y, player; };

enum {
    POPUP_STATE_IDLE = 0,
    POPUP_STATE_FADE_IN = 1,
    POPUP_STATE_TRAVEL = 2,
    POPUP_STATE_CREDIT = 3,
    POPUP_STATE_FADE_OUT = 4,
    POPUP_STATE_INIT = 5,
    POPUP_STATE_WARS_HOLD = 6
};

struct SCORE_POPUP {
    POLY_FT4 polygon;
    short x, y;
    short history_x[6], history_y[6];
    short origin_x, origin_y, target_x, target_y, fade;
    u_char state, color, player;
    int amount;
    short trails;
    int radius;
    short intensity, step, direction;
};

extern struct TEXT_GAUGE gauge_front, setup_gauge_back;
extern struct POPUP_STATE hud_panel_state;
extern struct DISPLAY_MESSAGE player_messages[10];
extern struct ALERT_MARK hud_alerts[2][6];
extern struct SCORE_POPUP score_popups[30];
extern GsSPRITE hud_trail_sprite;
extern GsSPRITE digit_sprite;
extern GsSPRITE hud_font_sprites[2], setup_clock_sprites[4];
extern GsSPRITE setup_panel_sprite;
extern POLY_FT4 tutorial_panel;
extern POLY_FT4 display_tiles[];
extern POLY_FT4 indicator_quad;
extern POLY_FT4 player_notice_quad;
extern POLY_FT4 setup_shadow_quad;
extern POLY_FT4 message_particle_quads[100];
extern POLY_FT4 setup_spark_quads[100];
extern struct SETUP_DIGIT front_digits[100];
extern struct SETUP_DIGIT setup_digits_back[100];
extern struct SETUP_PARTICLE setup_particles[100];
extern struct SETUP_PARTICLE setup_spark_particles[100];
extern struct SETUP_SHADOW setup_shadows[100];
extern int setup_hud_scale;
extern short setup_marker_timers[5];
extern int progress_particle_total;
extern int score_pending[];
extern int health_pending[];

extern const char clock_bottom_text[];
extern char clock_top_text[];
extern char clock_untimed_text[];
extern char again_text[];
extern char clear_text[];
extern char perfect_text[];
extern char endless_text[], score_format[], level_format[];
extern const char excellent_text[], congratulations[];
extern char hud_check_text[];
extern char hud_die_count_separator_text[];
extern char hud_draw_result_text[];
extern char hud_exhibition_to_text[];
extern char hud_extra_step_text[];
extern char hud_level_text[];
extern char hud_pause_text[];
extern char hud_pause_title[];
extern char hud_player_one_start_text[];
extern char hud_player_two_start_text[];
extern char hud_player_win_format[];
extern char hud_record_text[];
extern char hud_score_text[];
extern char hud_selection_count_separator[], selection_first_place_text[];
extern char hud_stage_text[];
extern char hud_start_prompt_text[], hud_player_two_prompt_text[], hud_time_limited_text[];
extern char hud_start_text[];
extern char hud_step_count_format[];
extern char hud_step_text[];
extern char hud_time_text[], hud_player_one_prompt_text[];
extern char hud_untimed_clock_text[];
extern char match_label_text[], match_count_format[];
extern char result_decimal_format[], result_player_tag_format[];
extern char selection_stage_text[];
extern char time_up_text[], remaining_text[], result_number_format[];
extern const char setup_player_check_format[];
extern char popup_number_format[], popup_word_space[];

/* HUD initialization, projection, and passes. */
void initialize_hud_and_menu_effects(void);
void demo_initialize_hud_and_menu_effects(void);
void init_hud_digit_and_clock_sprites(u_short tpage, int abr);
void init_hud_font_sprites_and_quad(u_short tpage, int abr);
void init_hud_clock_sprites(int tpage);
void init_hud_die_sprite_and_quad(int tpage, int abr);
void init_hud_slot_panels(void);
void init_status_wheel(int tpage);
void init_status_panels(void);
void init_banner_sprite(int tpage, int abr);
void demo_init_banner_sprite(int tpage, int abr);
void init_die_clear_effects(int tpage, int abr);
void demo_init_die_display_effects(int tpage, int abr);
void init_message_particle_pool(u_short tpage, int abr);
void init_message_particles(u_short tpage, int abr);
void init_setup_digit_pools(u_short tpage, int abr);
void init_setup_digit_sprite_and_pools(u_short tpage, int abr);
void init_setup_panel_sprite(u_short tpage, int abr);
void init_setup_shadow_pool(u_short tpage, int abr);
void init_setup_shadow_quad_and_pool(u_short tpage, int abr);
void init_setup_spark_particles(u_short tpage, int abr);
void init_setup_spark_pool(u_short tpage, int abr);
void init_hud_indicator_quad(u_short tpage);
void init_indicator_quad(u_short tpage);
void init_progress_particles(void);
void initialize_score_flashes(u_short tpage, int mode);
void initialize_score_popup_graphics_and_pool(u_short tpage, int abr);
void initialize_demo_hud_trail_and_score_popups(u_short tpage, int abr);
void reset_hud_panel_state(void);
void reset_player_messages_and_hud_alerts(void);
void reset_setup_text_gauges(void);
void reset_text_gauges(void);
void reset_all_hud_slot_counters(void);
void demo_reset_all_hud_slot_counters(void);
void update_hud_projection(void);
void update_hud_projection_and_scale(void);
int get_hud_slot_panel_x(int slot);
void layout_hud_slot_panels(void);

/* HUD drawing passes, clocks, notices, banners, and popups. */
void draw_clock_and_slot_hud(GsOT *ot);
void demo_draw_clock_and_slot_hud(GsOT *ot);
void draw_player_status_and_clock_hud(GsOT *ot);
void demo_draw_player_status_and_clock_hud(GsOT *ot);
void draw_puzzle_progress_hud(GsOT *ot);
void demo_draw_puzzle_progress_hud(GsOT *ot);
void draw_score_and_join_hud_layer(GsOT *ot);
void demo_draw_score_and_join_hud_layer(GsOT *ot);
void demo_draw_score_and_join_hud(GsOT *ot);
void draw_demo_solo_hud(GsOT *ot);
void draw_minimal_hud_pass(GsOT *ot);
void draw_puzzle_hud_pass(GsOT *ot);
void draw_score_hud_pass(GsOT *ot);
int draw_battle_hud_effects_pass(GsOT *ot);
void draw_active_player_score_hud(GsOT *ot);
void draw_selection_and_steps_hud(GsOT *ot);
void draw_slot_panel_layer(GsOT *ot);
void draw_player_marker_layer(GsOT *ot);
void draw_hud_slot_panels(GsOT *ot);
void demo_draw_hud_slot_panels(GsOT *ot);
void draw_hud_slot_dice(GsOT *ot);
void draw_hud_slot_dice_and_advance_counters(GsOT *ot);
void draw_hud_step_count(GsOT *ot);
void demo_draw_hud_step_count(GsOT *ot);
int draw_puzzle_stage_and_selection_hud(GsOT *ot);
int demo_draw_puzzle_stage_and_selection_hud(GsOT *ot);
void draw_puzzle_stage_code_and_status(int stage, GsOT *ot);
void demo_draw_puzzle_stage_code_and_status(int stage, GsOT *ot);
void draw_hud_clock(GsOT *ot, int mode);
void demo_draw_hud_clock(GsOT *ot, int mode);
void draw_hud_time_to_ot(short x, GsOT *ot);
void draw_short_game_clock(int x, GsOT *ot);
void draw_extended_game_clock(short x, short y, GsOT *ot);
void draw_status_panels(GsOT *ot, int x, int y);
void draw_status_wheel(GsOT *ot, int x, int y);
void draw_panel_indicator(GsOT *ot, int x, int y);
void draw_oriented_indicator(int x, int y, GsOT *ot, short size, char vertical, short player);
void draw_scaled_setup_panel_sprite(GsOT *ot, int x, int y, int scale);
void draw_stretched_setup_panel(GsOT *ot, int x, int y, int scale);
void draw_setup_player_labels_and_indicators(GsOT *ot, int mode);
void draw_demo_player_labels_and_blink_com(GsOT *ot, int mode);
void draw_demo_active_player_labels_and_refresh_markers(GsOT *ot);
void draw_color_cycling_banner(GsOT *ot);
void draw_fading_color_cycle_banner(GsOT *ot);
void draw_pulsing_blue_banner(GsOT *ot);
void demo_draw_pulsing_blue_banner(GsOT *ot);
void draw_pulsing_notice(int x, int y, GsOT *ot, int size, int color);
void draw_clamped_pulsing_notice(int x, int y, GsOT *ot, int size, int color);
void draw_shaded_notice(int x, int y, GsOT *ot, short size, int intensity);
void draw_leading_player_notice(GsOT *ot);
void demo_draw_leading_player_notice(GsOT *ot);
void update_leading_player_notice(void);
int get_leading_player_notice_index(void);
void draw_hud_with_die_light_columns_and_notices(GsOT *ot);
void draw_demo_light_columns_and_front_message(GsOT *ot);
void draw_die_light_column(int die, GsOT *ot, int shift);
void draw_die_message_particle(int index, GsOT *ot, int x, int y);
void draw_die_spark_particle(int index, GsOT *ot, int x, int y, int color);
void draw_rotated_hud_die_quad(int x, int y, int size, GsOT *ot, int angle, int r, int g, int b);
void draw_hud_die_sprite(short x, short y, short color, GsOT *ot);
void demo_draw_hud_die_sprite(short x, short y, short color, GsOT *ot);
void draw_hud_icon_frame(int x, int y, int w, int h, int color, int mode, int fade, GsOT *ot);
void draw_hud_match_result(int x, int y, GsOT *ot);
void draw_round_result_label(int y, int side, GsOT *ot);
void draw_upper_hud_label(int x, char *text, GsOT *ot, int color);
void draw_lower_hud_text_label(int x, char *text, GsOT *ot, int color);

/* Popups, alerts, gauges, flashes, and pending score/health accounting. */
void animate_player_slot_messages(GsOT *ot);
void draw_and_advance_player_slot_messages(GsOT *ot);
void start_or_retarget_player_slot_message(int player, int kind, int value, int slot);
void post_or_retarget_player_slot_message(int player, int kind, int value, int slot);
void trigger_player_slot_hud_alert(int player, int slot);
void start_player_slot_alert_and_sound(int player, int slot);
int draw_and_advance_hud_alerts(GsOT *ot);
int draw_and_update_player_check_message(GsOT *ot);
void draw_and_update_exhibition_message(GsOT *ot);
void draw_and_update_chain_counter(GsOT *ot);
void show_chain_count_panel(int player, int count);
void show_level_up_popup(int level);
void show_exhibition_popup_with_sounds(int player);
void announce_exhibition(short player);
int is_exhibition_message_finished(void);
int is_player_check_message_finished(void);
int front_gauge_message_finished(void);
int scroll_gauge_front_text_and_play_sound_cues(GsOT *ot);
void update_player_check_alerts_and_panels(int player);
void schedule_die_clear_effect(int die, int player);
void schedule_die_display_effect(int die, int player);
int update_and_draw_die_clear_effects(GsOT *ot);
void demo_update_and_draw_die_display_effects(GsOT *ot);
void update_die_clear_effect_quad(int index);
void start_die_digit_effect(int die, int value, int color, int kind);
void demo_start_die_digit_effect(int die, int value, int color, int kind);
void start_front_digit_effect(int x, int y, int value, int color);
void draw_and_advance_front_digits(GsOT *ot);
void draw_floating_score(int x, int y, int value, GsOT *ot);
void draw_and_advance_floating_scores(GsOT *ot);
void demo_draw_and_advance_floating_scores(GsOT *ot);
void start_die_setup_particle(int die);
void start_die_spark_particle(int die, int color);
void start_falling_die_shadow_effect(int die);
void update_and_draw_message_particles(GsOT *ot);
void update_and_draw_progress_particles(GsOT *ot);
int update_and_sort_setup_spark_quads(GsOT *ot);
int dispatch_die_score_or_damage_popups(int die, int value, int color, int kind);
int spawn_die_score_or_damage_popups(int die, int value, int color, int kind);
void update_and_draw_score_popups(GsOT *ot);
void update_and_draw_player_health_popups(GsOT *ot);
void draw_score_popup_polygons(GsOT *ot);
void draw_score_popup_trails(GsOT *ot);
int popup_triangular_sum(int n);
void submit_hud_trail_sprite_for_player(int x, int y, GsOT *ot, int player, int fade);
void submit_hud_trail_sprite_at_position(int x, int y, int w, int h, GsOT *ot, int color, int fade);
void start_player_score_flash(short color, short player, int value);
void draw_and_update_score_flashes(GsOT *ot);
void add_popup_amounts_to_player_zero_pending_score(void);
void apply_pending_scores_and_stop_finished_score_sound(void);
void apply_pending_health_and_handle_player_depletion(void);
void clear_pending_score_and_health(void);
void clear_demo_pending_score_and_health(void);

#endif /* DD_HUD_H */
