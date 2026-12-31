/* Attract-mode replay playback/recording structures and DEMO entry points. */
#ifndef DD_DEMO_H
#define DD_DEMO_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/config.h"
#include "dd/demo_config.h"
#include "dd/timing.h"

enum {
    REPLAY_PLAYBACK = 1,
    REPLAY_RECORD = 2
};

struct DEMO_RECORDED_SPAWN { int frame, x, y, value; };

extern PACKET demo_packets[2][DD_DEMO_PACKET_BUFFER_SIZE];
extern char level_label_text[];
extern char resource_select_prompt[];
extern char result_continue_prompt_text[];
extern char round_result_banner_text[];
extern char score_label_text[];

extern struct DEMO_RECORDED_SPAWN demo_alternate_spawns[];
extern unsigned int demo_five_player_pads[][5], demo_two_player_pads[][2], demo_pad_states[][1];
extern struct DEMO_RECORDED_SPAWN demo_fixed_spawns[];
extern short demo_initial_dice[][3], demo_two_player_dice[][3], demo_five_player_dice[][3];
#if DD_PAL_ATTRACT
extern int demo_replay_kind;
#endif
extern struct DEMO_RECORDED_SPAWN demo_spawn_events[];

/* Attract-mode top-level lifecycle and replay playback/recording. */
int get_demo_mode(void);
int exit_demo_mode(int next_movie);
int poll_demo_pads(void);
int poll_demo_pads_preserving_automated_input_and_motion_flags(void);
void run_demo_mode(int mode);
void demo_init_runtime(void);
void demo_init_game_round(int mode);
void demo_select_mode_and_init_scene(int mode);
int demo_begin_replay(void);
int demo_step_replay(void);
void demo_end_replay(void);
void demo_draw_replay(GsOT *ot);
int demo_play_spawn(int die);
int demo_play_alternate_spawn(int die);
int demo_spawn_fixed(int die);
void demo_spawn_recorded_die(int x, int y, int value, int model);
void demo_finish_recording(void);
void demo_init_recorded_dice(void);
void demo_init_recording(void);
int demo_play_pads(void);
void demo_record_pads(void);
void demo_save_recording(void);
void demo_set_dice(short *dice, int count);
void demo_set_recorded_dice(short *dice, int count);

#endif /* DD_DEMO_H */
