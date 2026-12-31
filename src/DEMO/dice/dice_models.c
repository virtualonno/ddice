/* Model-link, inactive-die and array setup in the older snapshot. */
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/tim_slots.h"
#include "dd/board.h"

void demo_link_configured_die_model(GsDOBJ2 *object)
{
    GsLinkObject4(TMD_DICE_OBJECTS_ADDR, object, player_config->model);
}

void link_pool_die_model(int die)
{
    GsLinkObject4(TMD_DICE_OBJECTS_ADDR, (GsDOBJ2 *)&demo_dice_pool[die], demo_dice_pool[die].model_index);
}

void demo_deactivate_pool_die(int die)
{
    demo_dice_pool[die].column = -1;
    demo_dice_pool[die].row = -1;
    demo_dice_pool[die].coordinate.coord.t[1] = 1500;
    demo_dice_pool[die].state = DIE_STATE_UNUSED;
    demo_dice_pool[die].object.attribute = 0x80000000;
}


void demo_init_dice(void)
{
    int i, j, x;
    for (i = 0; i < 100; i++) {
        demo_dice_pool[i].model_index = player_config->model;
        link_pool_die_model(i);
        demo_dice_pool[i].object.coord2 = &demo_dice_pool[i].coordinate;
        GsInitCoordinate2(0, &demo_dice_pool[i].coordinate);
        if (i < player_config->initial_dice) {
            demo_dice_pool[i].object.attribute = 0;
            x = demo_dice_pool[i].column;
            place_die_at_cell(i, x, demo_dice_pool[i].row,
                board_squares[demo_dice_pool[i].row][x].value);
        } else {
            demo_dice_pool[i].column = -1;
            x = -1;
            demo_dice_pool[i].row = x;
            demo_dice_pool[i].coordinate.coord.t[1] = 1500;
            demo_dice_pool[i].state = DIE_STATE_UNUSED;
            demo_dice_pool[i].object.attribute = 0x80000000;
        }
        demo_dice_pool[i].color = -1;
        demo_dice_pool[i].chain_extension_count = 0;
        demo_dice_pool[i].flash = 0;
        demo_dice_pool[i].timer = 0;
        demo_dice_pool[i].roll_start_angle = 0;
        for (j = 0; j < 7; j++) {
            setPolyF4(&demo_dice_pool[i].untextured[j]);
            setRGB0(&demo_dice_pool[i].untextured[j], 64, 64, 64);
            setPolyFT4(&demo_dice_pool[i].polygons[j]);
            demo_dice_pool[i].depth[j] = 0;
        }
        demo_dice_pool[i].depth[0] = -1;
        demo_dice_pool[i].polygons[0].tpage = GetTPage(0, 0, 704, 0);
        demo_dice_pool[i].polygons[0].clut = GetClut(0, 500);
        SetShadeTex(&demo_dice_pool[i].polygons[0], 0);
        setUV4(&demo_dice_pool[i].polygons[0], 96, 64, 128, 64, 96, 96, 128, 96);
    }
}
