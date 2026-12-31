/* Setup and ordering-table helpers following the player movement file. */
#include "dd/player.h"
#include <libetc.h>
#include "dd/state.h"
#include "dd/board.h"


int board_cell_in_bounds(int x, int z)
{
    if (x < 0 || z < 0 || x >= player_config->width ||
        z >= player_config->depth) return 0;
    return 1;
}

void demo_apply_rotation_to_coordinate(SVECTOR *rotation, GsCOORDINATE2 *coordinate, int state)
{
    MATRIX matrix = GsIDMATRIX;
    SVECTOR angles;
    matrix.t[0] = coordinate->coord.t[0];
    matrix.t[1] = coordinate->coord.t[1];
    matrix.t[2] = coordinate->coord.t[2];
    angles = *rotation;
    switch (state) {
    case DIE_STATE_FALLING:
    case DIE_STATE_SINKING:
    case DIE_STATE_STANDING:
    case DIE_STATE_ROLL_DOWN:
    case DIE_STATE_ROLL_UP:
        RotMatrix(&angles, &matrix);
        break;
    case DIE_STATE_ROLL_RIGHT:
    case DIE_STATE_ROLL_LEFT:
        RotMatrixZYX(&angles, &matrix);
        break;
    }
    coordinate->coord = matrix;
    coordinate->flg = 0;
}

void apply_rotation_to_coordinate(SVECTOR *rotation, GsCOORDINATE2 *coordinate)
{
    MATRIX matrix = GsIDMATRIX;
    SVECTOR angles;
    matrix.t[0] = coordinate->coord.t[0];
    matrix.t[1] = coordinate->coord.t[1];
    matrix.t[2] = coordinate->coord.t[2];
    angles = *rotation;
    RotMatrix(&angles, &matrix);
    coordinate->coord = matrix;
    coordinate->flg = 0;
}

void swap_buffers_and_draw_ordering_table(int buffer)
{
    VSync(0);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, &ordering_tables[buffer]);
    GsDrawOt(&ordering_tables[buffer]);
}
