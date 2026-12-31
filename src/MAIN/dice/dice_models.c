#include "dd/main_config.h"
/* Model-link, inactive-die, and dice-array setup helpers in original definition order. */
#include "dd/player.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"



void link_configured_die_model(GsDOBJ2 *object)
{
    GsLinkObject4((unsigned long)0x8002400c, object, player_config->model);
}

void link_pool_die_model(int die)
{
    GsLinkObject4((unsigned long)0x8002400c, (GsDOBJ2 *)&dice_pool[die],
                  dice_pool[die].model_index);
}

void deactivate_pool_die(int die)
{
    dice_pool[die].column = -1;
    dice_pool[die].row = -1;
    dice_pool[die].coordinate.coord.t[1] = 1500;
    dice_pool[die].state = DIE_STATE_UNUSED;
    dice_pool[die].object.attribute = 0x80000000;
}

void initialize_round_dice_pool(void)
{
    int i, j, x;
    for (i = 0; i < 100; i++) {
        dice_pool[i].model_index = player_config->model;
        link_pool_die_model(i);
        dice_pool[i].object.coord2 = &dice_pool[i].coordinate;
        GsInitCoordinate2(0, &dice_pool[i].coordinate);
        if (i < player_config->initial_dice) {
            dice_pool[i].object.attribute = 0;
            x = dice_pool[i].column;
            place_die_at_cell(i, x, dice_pool[i].row,
                board_squares[dice_pool[i].row][x].value);
        } else {
            dice_pool[i].column = -1;
            x = -1;
            dice_pool[i].row = x;
            dice_pool[i].coordinate.coord.t[1] = 1500;
            dice_pool[i].state = DIE_STATE_UNUSED;
            dice_pool[i].object.attribute = 0x80000000;
        }
        dice_pool[i].color = -1;
        dice_pool[i].chain_extension_count = 0;
        dice_pool[i].flash = 0;
        dice_pool[i].timer = 0;
        dice_pool[i].roll_start_angle = 0;
        for (j = 0; j < 7; j++) {
            setPolyF4(&dice_pool[i].flat[j]);
            setRGB0(&dice_pool[i].flat[j], 64, 64, 64);
            setPolyFT4(&dice_pool[i].polygons[j]);
            dice_pool[i].depth[j] = 0;
        }
        dice_pool[i].depth[0] = -1;
        dice_pool[i].polygons[0].tpage = GetTPage(0, 0, 704, 0);
        dice_pool[i].polygons[0].clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
        SetShadeTex(&dice_pool[i].polygons[0], 0);
        setUV4(&dice_pool[i].polygons[0], 96, 64, 128, 64, 96, 96, 128, 96);
    }
}
