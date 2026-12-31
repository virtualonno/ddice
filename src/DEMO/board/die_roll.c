/* Older owned-die rolling interpolation. */
#include "dd/dice.h"
#include "dd/state.h"
#include <libmath.h>
#include "dd/board.h"
#include "dd/resource.h"

int demo_rotate_owned_die(int n, int step)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x, y, height, angle;
    p->timer += step;
    x = p->column;
    y = p->row;
    if (p->timer == 0) return demo_reset_owned_die(n);
    if (p->timer > 1060 / display_state.speed) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x, y + 1, roll_resource_die(p->orientation_code, DIR_DOWN));
        return 0;
    } else if (p->timer < -(1060 / display_state.speed)) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x, y - 1, roll_resource_die(p->orientation_code, DIR_UP));
        return 0;
    }
    p->coordinate.coord.t[2] = p->timer * 1060 / (1060 / display_state.speed) + 530;
    p->coordinate.coord.t[2] += y * 1060;
    height = 1000 - csin((p->timer < 0 ? -(p->timer * 4096) / 4 : p->timer * 4096 / 4) / (1060 / display_state.speed) + 512) * 1000 / csqrt(8192);
    demo_dice_pool[n].coordinate.coord.t[1] = height;
    angle = (-demo_dice_pool[n].timer * 1024) / (1060 / display_state.speed);
    angle += demo_dice_pool[n].roll_start_angle;
    demo_dice_pool[n].rotation.vx = angle;
    return step;
}

int demo_slide_owned_die(int n, int step)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = &base[n];
    int x, y, height, angle;
    p->timer += step;
    x = p->column;
    y = p->row;
    if (p->timer == 0) return demo_reset_owned_die(n);
    if (p->timer > 1060 / display_state.speed) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x + 1, y, roll_resource_die(p->orientation_code, DIR_RIGHT));
        return 0;
    } else if (p->timer < -(1060 / display_state.speed)) {
        demo_clear_board_cell(x, y);
        demo_reposition_die(n, x - 1, y, roll_resource_die(p->orientation_code, DIR_LEFT));
        return 0;
    }
    p->coordinate.coord.t[0] = p->timer * 1060 / (1060 / display_state.speed) + 530;
    p->coordinate.coord.t[0] += x * 1060;
    height = 1000 - csin((p->timer < 0 ? -(p->timer * 4096) / 4 : p->timer * 4096 / 4) / (1060 / display_state.speed) + 512) * 1000 / csqrt(8192);
    demo_dice_pool[n].coordinate.coord.t[1] = height;
    angle = (demo_dice_pool[n].timer * 1024) / (1060 / display_state.speed);
    angle += demo_dice_pool[n].roll_start_angle;
    demo_dice_pool[n].rotation.vz = angle;
    return step;
}
