/* Starting a roll into an empty neighbouring cell or moving a blocking die. */
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/sound.h"

static __inline__ struct DEMO_DICE_MODEL *die_at(int n)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    return &base[n];
}

void demo_try_push(int n, int x, int y, int direction)
{
    switch (direction) {
    case DIR_DOWN:
        if (y < player_config->depth - 1 && board_squares[y + 1][x].value == 0 && die_at(n)->state == 0)
            { demo_start_push(n, die_at(n)->color, DIR_DOWN); return; }
        if (y < player_config->depth - 2 && (n = board_squares[y + 1][x].dice) >= 0 &&
            board_squares[y + 2][x].value == 0 && die_at(n)->state == 0)
            demo_start_push(n, die_at(n)->color, direction);
        break;
    case DIR_UP:
        if (y > 0 && board_squares[y - 1][x].value == 0 && die_at(n)->state == 0)
            { demo_start_push(n, die_at(n)->color, DIR_UP); return; }
        if (y >= 2 && (n = board_squares[y - 1][x].dice) >= 0 &&
            board_squares[y - 2][x].value == 0 && die_at(n)->state == 0)
            demo_start_push(n, die_at(n)->color, direction);
        break;
    case DIR_RIGHT:
        if (x < player_config->width - 1 && board_squares[y][x + 1].value == 0 && die_at(n)->state == 0)
            { demo_start_push(n, die_at(n)->color, DIR_RIGHT); return; }
        if (x < player_config->width - 2 && (n = board_squares[y][x + 1].dice) >= 0 &&
            board_squares[y][x + 2].value == 0 && die_at(n)->state == 0)
            demo_start_push(n, die_at(n)->color, direction);
        break;
    case DIR_LEFT:
        if (x > 0 && board_squares[y][x - 1].value == 0 && die_at(n)->state == 0)
            { demo_start_push(n, die_at(n)->color, DIR_LEFT); return; }
        if (x >= 2 && (n = board_squares[y][x - 1].dice) >= 0 &&
            board_squares[y][x - 2].value == 0 && die_at(n)->state == 0)
            demo_start_push(n, die_at(n)->color, direction);
        break;
    }
    play_demo_sound_at_player(18, ginfo.sound_volume, 0, die_at(n)->color);
}
