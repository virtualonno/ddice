/* Older die translation and player command dispatch. */
#include "dd/dice.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/player.h"

int demo_rotate_free_die(int n, int step)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x, y, limit;
    p->timer += step;
    x = p->column;
    y = p->row;
    if (p->model_index != DIE_MODEL_ICE) demo_set_player_pad_bits(p->color, 0x200);
    limit = 1060 / display_state.speed; /* Older motion-rate cell. */
    if (p->timer > limit) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x, y + 1, p->orientation_code);
        if (p->model_index == DIE_MODEL_ICE) demo_attach_player_to_die(p->color, x, y + 1, DIR_DOWN);
        return 0;
    } else if (p->timer < -limit) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x, y - 1, p->orientation_code);
        if (p->model_index == DIE_MODEL_ICE) demo_attach_player_to_die(p->color, x, y - 1, DIR_UP);
        return 0;
    }
    p->coordinate.coord.t[2] = p->timer * 1060 / limit + 530;
    p->coordinate.coord.t[2] += y * 1060;
    resolve_moving_die_contacts(n);
    return step;
}

static int demo_slide_free_die(int n, int step)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x, y, limit;
    p->timer += step;
    x = p->column;
    y = p->row;
    if (p->model_index != DIE_MODEL_ICE) demo_set_player_pad_bits(p->color, 0x200);
    limit = 1060 / display_state.speed; /* Older motion-rate cell. */
    if (p->timer > limit) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x + 1, y, p->orientation_code);
        if (p->model_index == DIE_MODEL_ICE) demo_attach_player_to_die(p->color, x + 1, y, DIR_RIGHT);
        return 0;
    } else if (p->timer < -limit) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x - 1, y, p->orientation_code);
        if (p->model_index == DIE_MODEL_ICE) demo_attach_player_to_die(p->color, x - 1, y, DIR_LEFT);
        return 0;
    }
    p->coordinate.coord.t[0] = p->timer * 1060 / limit + 530;
    p->coordinate.coord.t[0] += x * 1060;
    resolve_moving_die_contacts(n);
    return step;
}

int demo_control_die(int n, int direction)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int owner = p->color;
    switch (direction) {
    case DIR_DOWN:
        if (players[owner].ridden_die_index == n || p->model_index == DIE_MODEL_QUICK_PUSH)
            return demo_rotate_owned_die(n, 1);
        return demo_rotate_free_die(n, 1);
    case DIR_UP:
        if (players[owner].ridden_die_index == n || p->model_index == DIE_MODEL_QUICK_PUSH)
            return demo_rotate_owned_die(n, -1);
        return demo_rotate_free_die(n, -1);
    case DIR_RIGHT:
        if (players[owner].ridden_die_index == n || p->model_index == DIE_MODEL_QUICK_PUSH)
            return demo_slide_owned_die(n, 1);
        return demo_slide_free_die(n, 1);
    case DIR_LEFT:
        if (players[owner].ridden_die_index == n || p->model_index == DIE_MODEL_QUICK_PUSH)
            return demo_slide_owned_die(n, -1);
        return demo_slide_free_die(n, -1);
    }
    return 0;
}
