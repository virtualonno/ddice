/* Recursive grid pushing in the older game snapshot. */
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/sound.h"

int demo_attach_player_to_die(int player, int x, int y, int direction)
{
    int n;
    if (direction == DIR_DOWN || direction == DIR_UP) {
        if (y == 0 || y == player_config->depth - 1) return 0;
    }
    if (direction == DIR_RIGHT || direction == DIR_LEFT) {
        if (x == 0 || x == player_config->width - 1) return 0;
    }
    n = board_squares[y][x].dice;
    if (n >= 0) {
        struct DEMO_DICE_MODEL *base = demo_dice_pool;
        struct DEMO_DICE_MODEL *p = &base[n];
        if (p->model_index != DIE_MODEL_ICE || p->state != DIE_STATE_STANDING) return 0;
    }
    if (board_squares[y][x].value % 10 != 0) return 0;
    switch (direction) {
    case DIR_DOWN:
        if (board_squares[y + 1][x].value == 0) { demo_start_push(n, player, DIR_DOWN); return; }
        demo_attach_player_to_die(player, x, y + 1, DIR_DOWN);
        break;
    case DIR_UP:
        if (board_squares[y - 1][x].value == 0) { demo_start_push(n, player, DIR_UP); return; }
        demo_attach_player_to_die(player, x, y - 1, DIR_UP);
        break;
    case DIR_RIGHT:
        if (board_squares[y][x + 1].value == 0) { demo_start_push(n, player, DIR_RIGHT); return; }
        demo_attach_player_to_die(player, x + 1, y, DIR_RIGHT);
        break;
    case DIR_LEFT:
        if (board_squares[y][x - 1].value == 0) { demo_start_push(n, player, DIR_LEFT); return; }
        demo_attach_player_to_die(player, x - 1, y, DIR_LEFT);
        break;
    }
    play_demo_sound_at_player(18, ginfo.sound_volume, 0, demo_dice_pool[n].color);
}
