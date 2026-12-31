/* Timed and immediate spawn events in the attract recording. */
#include "dd/demo.h"
#include "dd/player.h"
#include <stdlib.h>
#include <stdio.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/font.h"
#include "dd/sound.h"
#if DD_PAL_ATTRACT
#include "dd/dice.h"
#else
#endif

static int demo_spawn_log_count = 0;
static int demo_spawn_index = 0;
#if DD_PAL_ATTRACT
int demo_replay_kind = 1;
#else
static unsigned char demo_replay_kind = 1;
#endif
/* The replay controller reads only the low byte. PAL trial spawning
 * compares the whole word at the same address. */
#define REPLAY_MODE (*(const unsigned char *)&demo_replay_kind)

static int demo_recorded_frame = 0;
static int demo_hide_banner = 0;
#if DD_PAL_ATTRACT
unsigned int scr_pad[DEMO_CAPTURE_PLAYERS][DEMO_CAPTURE_FRAMES];
int scr_gen_frame[DEMO_SPAWN_LOG_CAP], scr_gen_value[DEMO_SPAWN_LOG_CAP];
int scr_gen_x[DEMO_SPAWN_LOG_CAP], scr_gen_y[DEMO_SPAWN_LOG_CAP];
#define REPLAY_CAPTURE_PADS scr_pad
#define REPLAY_DICE_POOL dice_pool
#define REPLAY_SPAWN_DIE place_die_with_orientation
#else
static unsigned int solo_capture_pads[DEMO_CAPTURE_PLAYERS][DEMO_CAPTURE_FRAMES];
static int scr_gen_frame[DEMO_SPAWN_LOG_CAP], scr_gen_value[DEMO_SPAWN_LOG_CAP];
static int scr_gen_x[DEMO_SPAWN_LOG_CAP], scr_gen_y[DEMO_SPAWN_LOG_CAP];
#define REPLAY_CAPTURE_PADS solo_capture_pads
#define REPLAY_DICE_POOL demo_dice_pool
#define REPLAY_SPAWN_DIE demo_spawn_recorded_die
#endif

/* Load the current replay frame into player input histories. Return zero at the pad script terminator. */
int demo_play_pads(void)
{
    int i;
    unsigned int pad;
    if (ginfo.mode == GAME_MODE_WARS) {
        if (demo_five_player_pads[demo_recorded_frame][0] == 0xffff &&
            demo_five_player_pads[demo_recorded_frame][1] == 0xffff) return 0;
        for (i = 0; i < 5; i++)
            players[i].history[0] = demo_five_player_pads[demo_recorded_frame][i] | 0xffff0000;
    } else if (ginfo.mode == GAME_MODE_BATTLE) {
        if (demo_two_player_pads[demo_recorded_frame][0] == 0xffff &&
            demo_two_player_pads[demo_recorded_frame][1] == 0xffff) return 0;
        for (i = 0; i < 2; i++)
            players[i].history[0] = demo_two_player_pads[demo_recorded_frame][i] | 0xffff0000;
    } else if (ginfo.mode == GAME_MODE_TRIAL) {
#if DD_PAL_ATTRACT
        pad = (&demo_pad_states[DEMO_PAD_START])[demo_recorded_frame][0];
#else
        pad = demo_pad_states[demo_recorded_frame + DEMO_PAD_START][0];
#endif
        if (pad == 0xffff) return 0;
        players[0].history[0] = pad | 0xffff0000;
    }
    return 1;
}

#if DD_PAL_ATTRACT
void demo_set_dice(short *data, int count_arg)
{
    short count = count_arg;
    int i, x, y, value;
    demo_clear_all_board_cells();
    for (i = 0; i < count; i++) {
        x = data[i * 3];
        y = data[i * 3 + 1];
        value = data[i * 3 + 2];
        board_squares[y][x].value = dice_pool[i].orientation_code = value;
        board_squares[y][x].dice = i;
        dice_pool[i].column = x;
        dice_pool[i].row = y;
    }
    initialize_round_dice_pool();
    initialize_round_players();
}
#endif

int demo_play_spawn(int die)
{
    if (REPLAY_MODE != REPLAY_PLAYBACK) return 0;
    if (ginfo.frame == demo_spawn_events[demo_spawn_index].frame) {
        REPLAY_SPAWN_DIE(die, demo_spawn_events[demo_spawn_index].x,
            demo_spawn_events[demo_spawn_index].y, demo_spawn_events[demo_spawn_index].value);
        demo_spawn_index++;
    }
    return 1;
}

int demo_spawn_fixed(int die)
{
#if DD_PAL_ATTRACT
    if (ginfo.frame == demo_fixed_spawns[demo_spawn_index].frame) {
        place_die_with_orientation(die, demo_fixed_spawns[demo_spawn_index].x,
            demo_fixed_spawns[demo_spawn_index].y, demo_fixed_spawns[demo_spawn_index].value);
        demo_spawn_index++;
        return 1;
    }
    return 0;
#else
    demo_spawn_recorded_die(die, demo_fixed_spawns[demo_spawn_index].x,
        demo_fixed_spawns[demo_spawn_index].y, demo_fixed_spawns[demo_spawn_index].value);
    demo_spawn_index++;
#endif
}

#if !DD_PAL_ATTRACT
void demo_spawn_alternate(int die)
{
    demo_spawn_recorded_die(die, demo_alternate_spawns[demo_spawn_index].x,
        demo_alternate_spawns[demo_spawn_index].y, demo_alternate_spawns[demo_spawn_index].value);
    demo_spawn_index++;
}
#endif

int demo_play_alternate_spawn(int die)
{
    if (ginfo.frame == demo_alternate_spawns[demo_spawn_index].frame) {
        REPLAY_SPAWN_DIE(die, demo_alternate_spawns[demo_spawn_index].x,
            demo_alternate_spawns[demo_spawn_index].y, demo_alternate_spawns[demo_spawn_index].value);
        demo_spawn_index++;
        return 1;
    }
    return 0;
}

int demo_begin_replay(void)
{
    demo_recorded_frame = 0;
    demo_spawn_index = 0;
    demo_spawn_log_count = 0;
    if (ginfo.mode == GAME_MODE_PUZZLE) return;
    switch (REPLAY_MODE) {
    case REPLAY_PLAYBACK:
        srand(0);
        if (ginfo.mode == GAME_MODE_TRIAL) demo_set_recorded_dice(demo_initial_dice[0], player_config->object_count);
        if (ginfo.mode == GAME_MODE_BATTLE) demo_set_dice(demo_two_player_dice[0], player_config->initial_dice);
        if (ginfo.mode == GAME_MODE_WARS) demo_set_dice(demo_five_player_dice[0], player_config->initial_dice);
        break;
    case REPLAY_RECORD:
        srand(0);
        demo_init_recording();
        break;
    }
}

int demo_step_replay(void)
{
    if (ginfo.mode == GAME_MODE_PUZZLE) return 1;
    switch (REPLAY_MODE) {
    case REPLAY_PLAYBACK:
        if (!demo_play_pads()) return 0;
        break;
    case REPLAY_RECORD:
        demo_record_pads();
        break;
    }
    demo_recorded_frame++;
    return 1;
}

void demo_end_replay(void)
{
#if DD_PAL_ATTRACT
    if (REPLAY_MODE == REPLAY_RECORD)
        demo_save_recording();
#else
    switch (REPLAY_MODE) {
    case REPLAY_PLAYBACK:
        break;
    case REPLAY_RECORD:
        demo_finish_recording();
        demo_save_recording();
        break;
    }
#endif
}

void demo_record_pads(void)
{
    int i;
    if (demo_recorded_frame < DEMO_CAPTURE_FRAMES)
        for (i = 0; i < DEMO_CAPTURE_PLAYERS; i++)
            REPLAY_CAPTURE_PADS[i][demo_recorded_frame] = (unsigned short)players[i].history[0];
}

void demo_save_recording(void)
{
    int count = DEMO_CAPTURE_FRAMES;
    int i;
    if (demo_recorded_frame <= DEMO_CAPTURE_FRAMES) count = demo_recorded_frame;
    printf("int scr_pad%d[][%d]={\n", DEMO_CAPTURE_PLAYERS, DEMO_CAPTURE_PLAYERS);
#if DD_PAL_ATTRACT
    for (i = 0; i < count; i++)
        printf("{0x%04X,0x%04X,0x%04X,0x%04X,0x%04X},\n",
            scr_pad[0][i], scr_pad[1][i], scr_pad[2][i],
            scr_pad[3][i], scr_pad[4][i]);
    printf("{0xFFFF,0xFFFF,0xFFFF,0xFFFF,0xFFFF}\n");
#else
    for (i = 0; i < count; i++) printf("{0x%04X},\n", solo_capture_pads[0][i]);
    printf("{0xFFFF}\n");
#endif
    printf("};\n");
}

void demo_log_spawn(int frame, int x, int y, int value)
{
    if ((DD_PAL_ATTRACT || REPLAY_MODE == REPLAY_RECORD) && demo_spawn_log_count < DEMO_SPAWN_LOG_CAP) {
        scr_gen_frame[demo_spawn_log_count] = frame;
        scr_gen_x[demo_spawn_log_count] = x;
        scr_gen_y[demo_spawn_log_count] = y;
        scr_gen_value[demo_spawn_log_count] = value;
        demo_spawn_log_count++;
    }
}

void demo_finish_recording(void)
{
    int i;
    printf("int scr_gen%d[][4]={\n", DEMO_CAPTURE_PLAYERS);
    for (i = 0; i < demo_spawn_log_count; i++)
        printf("{%d,%d,%d,%d},\n", scr_gen_frame[i], scr_gen_x[i], scr_gen_y[i], scr_gen_value[i]);
    printf("};\n");
}

void demo_init_recording(void)
{
    int i;
    printf("/*** XI script PLAYER=%d ***/\n", DEMO_CAPTURE_PLAYERS);
#if DD_PAL_ATTRACT
    printf("/*** CPU 1P:%d  2P:%d  3P:%d  4P:%d  5P:%d ***/\n\n",
        players[0].cpu, players[1].cpu, players[2].cpu,
        players[3].cpu, players[4].cpu);
#else
    printf("/*** CPU 1P:%d ***/\n\n", players[0].cpu);
#endif
    printf("short scr_dpos%d[][3]={\n  ", DEMO_CAPTURE_PLAYERS);
    for (i = 0; i < player_config->initial_dice; i++) {
        printf("{%d,%d,%d},", REPLAY_DICE_POOL[i].column, REPLAY_DICE_POOL[i].row, REPLAY_DICE_POOL[i].orientation_code);
        if (i % 5 == 4) printf("\n  ");
    }
    printf("};\n");
}

void demo_draw_replay(GsOT *ot)
{
    char text[20]; /* cc1psx retains this old label workspace's stack slot. */
    if (ginfo.mode == GAME_MODE_PUZZLE) return;
    if (demo_recorded_frame / 40 % 2) {
#if DD_PAL_ATTRACT
        if (REPLAY_MODE == REPLAY_PLAYBACK)
            draw_large_hud_text(-117, -16, "DEMO PLAY", ot, 5);
        else if (REPLAY_MODE == REPLAY_RECORD)
            draw_scaled_text(-250, 150, "RECORD", 0x1000, 0, ot, 5);
#else
        if (REPLAY_MODE == REPLAY_PLAYBACK && demo_hide_banner == 0)
            draw_large_hud_text(-117, -16, "DEMO PLAY", ot, 5);
        else if (REPLAY_MODE == REPLAY_RECORD)
            draw_scaled_palette_text(-250, 150, "RECORD", 0x1000, 0, ot, 5);
#endif
    }
    if (REPLAY_MODE == REPLAY_RECORD)
        draw_four_hud_digits_to_ot(-250, 180, demo_recorded_frame, ot, 5);
}

void demo_dump_replay_state(void)
{
    int i;
    struct PLAYER_STATE *p;
    if (REPLAY_MODE != REPLAY_PLAYBACK) return;
    for (i = 0; i < player_config->object_count; i++) {
        int state = REPLAY_DICE_POOL[i].state;
        if (state == DIE_STATE_FALLING || state == DIE_STATE_SINKING || state == DIE_STATE_ROLL_DOWN || state == DIE_STATE_ROLL_UP || state == DIE_STATE_ROLL_LEFT || state == DIE_STATE_ROLL_RIGHT) return;
    }
    play_demo_sound_effect(32);
    printf("setSCRSTATE(){\n", ginfo.frame);
    printf("  game.time=%d;\n", ginfo.frame);
    printf("  /*** MAN ***/\n");
    p = players;
    printf("  man[0].DWorld.coord.t[0]=%d;man[0].DWorld.coord.t[2]=%d;\n",
        p->coordinate.coord.t[0], p->coordinate.coord.t[2]);
    printf("  man[0].x=%d;man[0].y=%d;\n", p->column, p->row);
    printf("  man[0].score=%d;\n", p->score);
    printf("  man[0].number=%d;\n", p->ridden_die_index);
    printf("}\n\n");
    printf("  /*** DICE ***/\n");
    printf("short scr_dpos%d[][3]={\n  ", DEMO_CAPTURE_PLAYERS);
    for (i = 0; i < player_config->object_count; i++) {
        printf("{%d,%d,%d},", REPLAY_DICE_POOL[i].column, REPLAY_DICE_POOL[i].row, REPLAY_DICE_POOL[i].orientation_code);
        if (i % 5 == 4) printf("\n  ");
    }
    printf("};\n");
}
