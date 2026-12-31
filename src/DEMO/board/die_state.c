/* Cancelling a partially rolled die and its neighbouring cell reservation. */
#include "dd/dice.h"
#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/resource.h"
#include "dd/sound.h"

int demo_reset_owned_die(int n)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x = p->column, y = p->row;
    if (ginfo.mode == GAME_MODE_PUZZLE) players[p->color].mode_counters[7]++;
    switch (p->state) {
    case DIE_STATE_ROLL_DOWN:
        p->rotation.vx = p->roll_start_angle;
        board_squares[y - 1][x].value -= 2;
        demo_reposition_die(n, x, y, p->orientation_code);
        break;
    case DIE_STATE_ROLL_UP:
        p->rotation.vx = p->roll_start_angle;
        board_squares[y + 1][x].value -= 2;
        demo_reposition_die(n, x, y, p->orientation_code);
        break;
    case DIE_STATE_ROLL_RIGHT:
        p->rotation.vz = p->roll_start_angle;
        board_squares[y][x - 1].value -= 2;
        demo_reposition_die(n, x, y, p->orientation_code);
        break;
    case DIE_STATE_ROLL_LEFT:
        p->rotation.vz = p->roll_start_angle;
        board_squares[y][x + 1].value -= 2;
        demo_reposition_die(n, x, y, p->orientation_code);
        break;
    }
    return 2;
}

void demo_start_push(int n, int player, int direction)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x, y;
    if (p->model_index == DIE_MODEL_STEP) {
        demo_step_player_toward_target_axis(player, direction);
        return;
    }
    x = p->column;
    y = p->row;
    p->state = direction;
    p->timer = 0;
    p->orientation_code = board_squares[y][x].value;
    p->color = player;
    if (direction == DIR_DOWN || direction == DIR_UP) {
        resource_die_angles(board_squares[y][x].value, &demo_dice_pool[n].rotation);
        p->roll_start_angle = p->rotation.vx;
    } else if (direction == DIR_RIGHT || direction == DIR_LEFT) {
        resource_die_angles_alt(board_squares[y][x].value, &demo_dice_pool[n].rotation);
        p->roll_start_angle = p->rotation.vz;
    }
    board_squares[y][x].value = 1;
    switch (direction) {
    case DIR_DOWN: board_squares[y + 1][x].value += 2; break;
    case DIR_UP: board_squares[y - 1][x].value += 2; break;
    case DIR_RIGHT: board_squares[y][x + 1].value += 2; break;
    case DIR_LEFT: board_squares[y][x - 1].value += 2; break;
    }
    if (players[player].ridden_die_index != n && demo_dice_pool[n].model_index != DIE_MODEL_QUICK_PUSH)
        play_demo_tracked_die_sound(15, ginfo.sound_volume, 0, n);
    if (players[player].column == x && players[player].row == y)
        play_demo_sound_at_player(61, ginfo.sound_volume, 99, player);
    if (players[player].ridden_die_index >= 0 && demo_dice_pool[players[player].ridden_die_index].state == DIE_STATE_SINKING &&
        demo_dice_pool[n].model_index != DIE_MODEL_ICE && demo_dice_pool[n].model_index != DIE_MODEL_QUICK_PUSH)
        players[player].ridden_die_index = -1;
}
