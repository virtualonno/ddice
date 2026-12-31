#include "dd/dice.h"
#include "dd/main_config.h"
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/resource.h"
#include "dd/sound.h"

int place_die_with_orientation(int die, int x, int z, int code)
{
    int result;
    if (board_squares[z][x].value == 0) {
        dice_pool[die].orientation_code = code;
        board_squares[z][x].value = code;
        board_squares[z][x].dice = die;
        dice_pool[die].state = DIE_STATE_FALLING;
        dice_pool[die].coordinate.coord.t[1] = 1500;
        dice_pool[die].timer = -50;
        dice_pool[die].color = -1;
        dice_pool[die].column = x;
        dice_pool[die].row = z;
        dice_pool[die].coordinate.coord.t[0] = dice_pool[die].column * 1060 + 530;
        dice_pool[die].coordinate.coord.t[2] = dice_pool[die].row * 1060 + 530;
        dice_pool[die].chain_extension_count = 0;
        dice_pool[die].flash = 0;
        dice_pool[die].object.attribute |= 0x50000000;
        resource_die_angles(code, &dice_pool[die].rotation);
        demo_apply_rotation_to_coordinate(&dice_pool[die].rotation, &dice_pool[die].coordinate, DIE_STATE_STANDING);
        GsGetLws(dice_pool[die].object.coord2, &dice_pool[die].world,
                 &dice_pool[die].screen);
        decode_die_orientation(&dice_pool[die]);
        attach_players_at_cell_to_die(die, x, z);
        ginfo.dice_count++;
        start_falling_die_shadow_effect(die);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void update_falling_die(int index)
{
    if (dice_pool[index].timer >= 2 * VIDEO_HZ) {
        dice_pool[index].state = DIE_STATE_STANDING;
        dice_pool[index].coordinate.coord.t[1] = 500;
        demo_apply_rotation_to_coordinate(&dice_pool[index].rotation, &dice_pool[index].coordinate, DIE_STATE_STANDING);
        GsGetLs(dice_pool[index].object.coord2, &dice_pool[index].screen);
    } else {
        if (dice_pool[index].timer == VIDEO_HZ) dice_pool[index].object.attribute = 0;
        if (dice_pool[index].timer > 0) dice_pool[index].coordinate.coord.t[1] = 1500 - dice_pool[index].timer * 1000 / (2 * VIDEO_HZ);
        else if (dice_pool[index].timer == 0) play_sound_at_die_position(16, ginfo.sound_volume - 15, 0, index);
        dice_pool[index].timer++;
    }
}
