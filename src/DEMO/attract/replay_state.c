/* State, loaders and model setup for the numbered attract recording. */
#include "dd/demo.h"
#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#if DD_PAL_ATTRACT
#include "dd/dice.h"
#define REPLAY_STATE_DICE dice_pool
#define REPLAY_STATE_FLAT flat
#define REPLAY_INIT_PLAYERS initialize_round_players
#else
#define REPLAY_STATE_DICE demo_dice_pool
#define REPLAY_STATE_FLAT untextured
#define REPLAY_INIT_PLAYERS demo_init_players
#endif

void demo_reset_player(void)
{
    struct PLAYER_STATE *p = players;
    ginfo.frame = DEMO_START_FRAME;
    p->coordinate.coord.t[0] = DEMO_WORLD_X;
    p->coordinate.coord.t[2] = DEMO_WORLD_Z;
    p->column = DEMO_COLUMN;
    p->row = DEMO_ROW;
    p->score = DEMO_SCORE;
    p->ridden_die_index = DEMO_DIE;
}

#if !DD_PAL_ATTRACT
void demo_set_dice(short *data, int count_arg)
{
    short count = count_arg;
    int i, x, y, value;
    demo_clear_all_board_cells();
    for (i = 0; i < count; i++) {
        x = data[i * 3];
        y = data[i * 3 + 1];
        value = data[i * 3 + 2];
        if (x >= 0 && y >= 0) {
            board_squares[y][x].value = demo_dice_pool[i].orientation_code = value;
            board_squares[y][x].dice = i;
        } else demo_dice_pool[i].orientation_code = value;
        demo_dice_pool[i].column = x;
        demo_dice_pool[i].row = y;
    }
    demo_init_dice();
    demo_init_players();
}
#endif

void demo_set_recorded_dice(short *data, int count_arg)
{
    short count = count_arg;
    int i, x, y, value;
    demo_clear_all_board_cells();
    for (i = 0; i < count; i++) {
        x = data[i * 3];
        y = data[i * 3 + 1];
        value = data[i * 3 + 2];
        if (x >= 0 && y >= 0) {
            board_squares[y][x].value = REPLAY_STATE_DICE[i].orientation_code = value;
            board_squares[y][x].dice = i;
        } else REPLAY_STATE_DICE[i].orientation_code = value;
        REPLAY_STATE_DICE[i].column = x;
        REPLAY_STATE_DICE[i].row = y;
    }
    demo_init_recorded_dice();
    REPLAY_INIT_PLAYERS();
    demo_reset_player();
}

void demo_init_recorded_dice(void)
{
    int i, j, x;
    for (i = 0; i < 100; i++) {
        REPLAY_STATE_DICE[i].model_index = player_config->model;
        link_pool_die_model(i);
        REPLAY_STATE_DICE[i].object.coord2 = &REPLAY_STATE_DICE[i].coordinate;
        GsInitCoordinate2(0, &REPLAY_STATE_DICE[i].coordinate);
        if (REPLAY_STATE_DICE[i].orientation_code > 0) {
            REPLAY_STATE_DICE[i].object.attribute = 0;
            x = REPLAY_STATE_DICE[i].column;
            place_die_at_cell(i, x, REPLAY_STATE_DICE[i].row,
                board_squares[REPLAY_STATE_DICE[i].row][x].value);
        } else {
            REPLAY_STATE_DICE[i].column = -1;
            x = -1;
            REPLAY_STATE_DICE[i].row = x;
            REPLAY_STATE_DICE[i].coordinate.coord.t[1] = 1500;
            REPLAY_STATE_DICE[i].state = DIE_STATE_UNUSED;
            REPLAY_STATE_DICE[i].object.attribute = 0x80000000;
        }
        REPLAY_STATE_DICE[i].color = -1;
        REPLAY_STATE_DICE[i].chain_extension_count = 0;
        REPLAY_STATE_DICE[i].flash = 0;
        REPLAY_STATE_DICE[i].timer = 0;
        REPLAY_STATE_DICE[i].roll_start_angle = 0;
        for (j = 0; j < 7; j++) {
            setPolyF4(&REPLAY_STATE_DICE[i].REPLAY_STATE_FLAT[j]);
            setRGB0(&REPLAY_STATE_DICE[i].REPLAY_STATE_FLAT[j], 64, 64, 64);
            setPolyFT4(&REPLAY_STATE_DICE[i].polygons[j]);
            REPLAY_STATE_DICE[i].depth[j] = 0;
        }
        REPLAY_STATE_DICE[i].depth[0] = -1;
        REPLAY_STATE_DICE[i].polygons[0].tpage = GetTPage(0, 0, 704, 0);
        REPLAY_STATE_DICE[i].polygons[0].clut = GetClut(0, 500);
        SetShadeTex(&REPLAY_STATE_DICE[i].polygons[0], 0);
        setUV4(&REPLAY_STATE_DICE[i].polygons[0], 96, 64, 128, 64, 96, 96, 128, 96);
    }
}
