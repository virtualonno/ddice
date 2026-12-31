/* Core gameplay state, player, mode-config, and system-lifecycle declarations. */
#ifndef DD_STATE_H
#define DD_STATE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/game_state.h"

struct SCORE_RECORD {
	int score;
	char name[8];
};

/* Shared 1024-byte save, preference, puzzle-progress and ranking record.
 * The first two ranking pages hold scores; the third holds three chain
 * records, three MCS records and the level record, in that order. */
struct DISPLAY_STATE {
	int speed, bgm_volume, se_volume, sound_mode;
	int enabled[100];
	u_char packed[256]; /* 1000 two-bit puzzle states, then six saved bytes */
	struct SCORE_RECORD records[3][8];
	int times[10]; /* Only the first eight have ranking entries. */
	int width, height, screen_y, ready;
	/* Zeroed by init_display_state, then saved and restored verbatim. */
	int screen_option_a, screen_option_b;
};

struct PANEL_POINT { short x, y; int depth; };
extern struct PANEL_POINT setup_panel_positions[5];

struct RESOURCE_CAMERA {
	int pitch, yaw, x, y, z, distance;
};

/* Four mode records, each 0x64 bytes, selected through player_config.
 * mode_param, extra_flag, alt_bgm_track and camera_aux are initialized
 * by the presets and carried in the card image. */
struct PLAYER_CONFIG {
	int mode, width, depth, player_count;
	int object_count, initial_dice, model, mode_param, offset, extra_flag;
	int theme, bgm_track, alt_bgm_track, kind;
	struct RESOURCE_CAMERA camera;
	int (*update_die)(int);
	int (*update)(void);
	void (*draw)(GsOT *);
	void (*draw_overlay)(GsOT *);
	int camera_aux;
};

struct PLAYER_STATE {
	GsDOBJ2 object;
	GsCOORDINATE2 coordinate;
	SVECTOR rotation;
	MATRIX world, screen;
	int column, row, target_x, target_y;
	int active, score, step;
	unsigned int history[50];
	int cpu;
	int ridden_die_index; /* -1 when on the floor */
	/* Trial totals or battle slots in 0..6; movement counter in 7. */
	int mode_counters[8];
	int wins, best_chain;
	int best_match_score, combo;
	int alert;
	int show_player_label;
	unsigned int animation;
	GsOT tables[2];
	GsOT_TAG tags[2][1024];
	int sort_depth;
};

/* A new match resets readiness; returning from the result screen restores
 * human seats. Between rounds the same players skip the entry menu. */
enum {
    JOIN_NEW_MATCH = -1,
    JOIN_KEEP_SEATS = 0,
    JOIN_AFTER_RESULTS = 1
};

extern struct DISPLAY_STATE display_state;
extern struct PLAYER_CONFIG *player_config;
extern struct PLAYER_CONFIG mode_configs[4];
extern struct PLAYER_STATE players[];
extern int player_values[13];

/* Shared frame-loop and ordering-table state. */
extern int ot_first, ot_limit;
extern int game_menu_active;
extern unsigned char system_request, active_player, previous_active_player;
extern short setup_panel_horizontal, setup_panel_offset;
extern int frame_accumulator;
extern int saved_speed;
extern GsOT ordering_tables[2];
extern GsOT_TAG ordering_tags[2][1024];
extern GsOT sub_tables[2];
extern PACKET packets[2][120000];
extern GsCOORDINATE2 resource_world;
extern MATRIX world_matrix;
extern SVECTOR world_angles;
extern char tap_data0[34];
extern char tap_data1[34];

void patch(void);
void init_display_state(void);
void reset_display_state(void);
void init_display_ordering_tables(void);
void init_game_systems(void);
void shutdown_game_subsystems(void);
void init_multitap_input(void);
void init_demo_multitap(void);
int poll_game_continue(void);
int poll_game_continue_preserving_player_input(void);
void present_frame_with_black_clear(GsOT *ot);
void present_frame_with_periodic_black_clear(GsOT *ot, int period);
void present_transition_frame_with_black_clear(GsOT *ot);
void present_transition_frame_with_periodic_clear(GsOT *ot, int period);
void compact_ordering_table_range(int buffer);
int update_order_table_near_limit(void);
int update_order_table_far_limit(void);
int demo_update_order_table_near_limit(void);
int demo_update_order_table_far_limit(void);
void apply_rotation_to_coordinate(SVECTOR *rotation, GsCOORDINATE2 *coordinate);
void demo_apply_rotation_to_coordinate(SVECTOR *rotation, GsCOORDINATE2 *coordinate, int state);
long project_matrix_origin(MATRIX *m, short *x, short *y);
long project_matrix_y_offset(MATRIX *m, short *x, short *y, int h);
int unpack_screen_x(long xy);
int unpack_screen_y(long xy);
int demo_unpack_screen_x(long xy);
int demo_unpack_screen_y(long xy);
void set_player_flags(unsigned int mask, int set);
void clear_manual_notice_flags(void);

#endif /* DD_STATE_H */
