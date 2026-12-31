/* Player/grid motion using the older die record. */
#include "dd/player.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/sound.h"

void demo_step_player_toward_target_axis(int player, int direction)
{
    int die = players[player].ridden_die_index;
    if (die < 0 || demo_dice_pool[die].state != direction ||
        demo_dice_pool[die].color == player) {
        switch (direction) {
        case DIR_DOWN:
            players[player].coordinate.coord.t[2] -= players[player].step;
            players[player].row = players[player].target_y;
            break;
        case DIR_UP:
            players[player].coordinate.coord.t[2] += players[player].step;
            players[player].row = players[player].target_y;
            break;
        case DIR_RIGHT:
            players[player].coordinate.coord.t[0] -= players[player].step;
            players[player].column = players[player].target_x;
            break;
        case DIR_LEFT:
            players[player].coordinate.coord.t[0] += players[player].step;
            players[player].column = players[player].target_x;
            break;
        }
    }
}

/* Correct the player's Z and X offsets toward the target cell and mark pad bit 0x200. */
void demo_return_player_to_target_and_set_pad_bit(int player)
{
    int z = players[player].row;
    int tz = players[player].target_y;
    int x = players[player].column;
    int tx = players[player].target_x;
    if (tz < z) demo_step_player_toward_target_axis(player, DIR_DOWN);
    else if (z < tz) demo_step_player_toward_target_axis(player, DIR_UP);
    if (tx < x) demo_step_player_toward_target_axis(player, DIR_RIGHT);
    else if (x < tx) demo_step_player_toward_target_axis(player, DIR_LEFT);
    demo_set_player_pad_bits(player, 0x200);
}

/* Restore an unoccupied stationary die to Y=500 and set the player's stationary die to Y=600. Refresh transforms and invalidate depth. */
void demo_refresh_die_transforms_after_player_move(int first, int second)
{
    if (first >= 0 && demo_dice_pool[first].state == DIE_STATE_STANDING && find_active_player_on_die(first) < 0) {
        demo_dice_pool[first].coordinate.coord.t[1] = 500;
        demo_apply_rotation_to_coordinate(&demo_dice_pool[first].rotation, &demo_dice_pool[first].coordinate,
                     demo_dice_pool[first].state);
        GsGetLs(demo_dice_pool[first].object.coord2, &demo_dice_pool[first].screen);
        demo_dice_pool[first].depth[0] = -1;
    }
    if (second >= 0 && demo_dice_pool[second].state == DIE_STATE_STANDING) {
        demo_dice_pool[second].coordinate.coord.t[1] = 600;
        demo_apply_rotation_to_coordinate(&demo_dice_pool[second].rotation, &demo_dice_pool[second].coordinate,
                     demo_dice_pool[second].state);
        GsGetLs(demo_dice_pool[second].object.coord2, &demo_dice_pool[second].screen);
        demo_dice_pool[second].depth[0] = -1;
    }
}

/* Adopt the current cell's die index, including the negative index for an empty cell. */
void demo_sync_player_die_from_cell(int player)
{
    players[player].ridden_die_index =
        board_squares[players[player].row][players[player].column].dice;
}

/* Start a type-six push after 13 held frames if the far cell is empty or contains an eligible flagged die. */
static void demo_try_type_six_ground_push(int object, int player)
{
    int z = players[player].row;
    int tz = players[player].target_y;
    int x = players[player].column;
    int tx = players[player].target_x;
    if (tz < z && z < player_config->depth - 1 &&
        (!board_squares[z + 1][x].value ||
         ((demo_dice_pool[board_squares[z + 1][x].dice].object.attribute & 0x40000000) &&
          demo_dice_pool[board_squares[z + 1][x].dice].state == DIE_STATE_SINKING))) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x1200) >= 13)
            demo_start_push(object, player, DIR_DOWN);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (z < tz && z > 0 &&
        (!board_squares[z - 1][x].value ||
         ((demo_dice_pool[board_squares[z - 1][x].dice].object.attribute & 0x40000000) &&
          demo_dice_pool[board_squares[z - 1][x].dice].state == DIE_STATE_SINKING))) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x4200) >= 13)
            demo_start_push(object, player, DIR_UP);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (tx < x && x < player_config->width - 1 &&
        (!board_squares[z][x + 1].value ||
         ((demo_dice_pool[board_squares[z][x + 1].dice].object.attribute & 0x40000000) &&
          demo_dice_pool[board_squares[z][x + 1].dice].state == DIE_STATE_SINKING))) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x2200) >= 13)
            demo_start_push(object, player, DIR_RIGHT);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (x < tx && x > 0 &&
        (!board_squares[z][x - 1].value ||
         ((demo_dice_pool[board_squares[z][x - 1].dice].object.attribute & 0x40000000) &&
          demo_dice_pool[board_squares[z][x - 1].dice].state == DIE_STATE_SINKING))) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x8200) >= 13)
            demo_start_push(object, player, DIR_LEFT);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    demo_return_player_to_target_and_set_pad_bit(player);
}

/* Require 17 held frames and an empty far cell for a normal ground push. Type six has separate rules; types eight and nine block the move. */
static void demo_try_ground_die_push(int object, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int type = demo_dice_pool[object].model_index;
    if (type == DIE_MODEL_HAZARD || type == DIE_MODEL_STEP) {
        demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (type == DIE_MODEL_QUICK_PUSH) {
        demo_try_type_six_ground_push(object, player);
        return;
    }
    if (tz < z && z < player_config->depth - 1 &&
        !board_squares[z + 1][x].value) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x1200) >= 17)
            demo_start_push(object, player, DIR_DOWN);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (z < tz && z > 0 && !board_squares[z - 1][x].value) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x4200) >= 17)
            demo_start_push(object, player, DIR_UP);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (tx < x && x < player_config->width - 1 &&
        !board_squares[z][x + 1].value) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x2200) >= 17)
            demo_start_push(object, player, DIR_RIGHT);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (x < tx && x > 0 && !board_squares[z][x - 1].value) {
        demo_set_player_pad_history_bits(player, 1, 0x200);
        if (get_demo_player_pad_hold_frames(player, 0x8200) >= 17)
            demo_start_push(object, player, DIR_LEFT);
        else demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    demo_return_player_to_target_and_set_pad_bit(player);
}

/* Board a flagged die from ground level with an animation and sound; otherwise correct the player's position. */
static void demo_try_board_die_from_ground(int object, int player)
{
    if (demo_dice_pool[object].object.attribute & 0x40000000) {
        demo_sync_player_die_from_cell(player);
        set_player_animation(player, 11, 16);
        play_demo_sound_at_player(62, ginfo.sound_volume, 99, player);
    } else {
        demo_return_player_to_target_and_set_pad_bit(player);
    }
}

/* Resolve a step from a stationary die by pushing it, transferring to another die or correcting the player's position. */
static void demo_resolve_move_from_stationary_die(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    if (board_squares[z][x].value % 10) {
        demo_return_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (other < 0) {
        if (tz < z) demo_start_push(object, player, DIR_DOWN);
        else if (z < tz) demo_start_push(object, player, DIR_UP);
        else if (tx < x) demo_start_push(object, player, DIR_RIGHT);
        else if (x < tx) demo_start_push(object, player, DIR_LEFT);
    } else if ((demo_dice_pool[other].object.attribute & 0x40000000) &&
               (demo_dice_pool[other].state == DIE_STATE_SINKING ||
                (demo_dice_pool[other].state == DIE_STATE_FALLING && find_active_player_on_die(other) == -1))) {
        if (tz < z) demo_start_push(object, player, DIR_DOWN);
        else if (z < tz) demo_start_push(object, player, DIR_UP);
        else if (tx < x) demo_start_push(object, player, DIR_RIGHT);
        else if (x < tx) demo_start_push(object, player, DIR_LEFT);
    } else if (demo_dice_pool[other].state == DIE_STATE_SINKING) {
        demo_return_player_to_target_and_set_pad_bit(player);
        demo_clear_player_pad_bits(player, 0x200);
    } else if (demo_dice_pool[other].state == DIE_STATE_STANDING || demo_dice_pool[other].state == DIE_STATE_FALLING) {
        demo_sync_player_die_from_cell(player);
    } else {
        demo_return_player_to_target_and_set_pad_bit(player);
    }
}

/* Allow direct transfers across height differences up to 550 units. Where a drop requires confirmation, wait for 30 held frames. */
static void demo_resolve_height_based_die_exit(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int buttons;
    int height;
    if (other < 0) {
        if (demo_dice_pool[object].object.attribute & 0x40000000) {
            demo_sync_player_die_from_cell(player);
            play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
        } else {
            if (tz < z)
                buttons = 0x1200;
            else if (z < tz)
                buttons = 0x4200;
            else if (tx < x)
                buttons = 0x2200;
            else if (x < tx)
                buttons = 0x8200;
            if (get_demo_player_pad_hold_frames(player, buttons) >= 30) {
                demo_sync_player_die_from_cell(player);
                set_player_animation(player, 12, 16);
                play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
            } else {
                set_player_animation(player, 7, 1);
                demo_return_player_to_target_and_set_pad_bit(player);
            }
        }
    } else {
        height = demo_dice_pool[other].coordinate.coord.t[1] - demo_dice_pool[object].coordinate.coord.t[1];
        if ((height >= 0 ? height < 551 : -height < 551) && demo_dice_pool[other].state <= DIE_STATE_STANDING) {
            demo_sync_player_die_from_cell(player);
        } else if ((demo_dice_pool[object].object.attribute & 0x40000000) && demo_dice_pool[other].state == DIE_STATE_STANDING) {
            demo_try_ground_die_push(other, player);
        } else {
            if (tz < z)
                buttons = 0x1200;
            else if (z < tz)
                buttons = 0x4200;
            else if (tx < x)
                buttons = 0x2200;
            else if (x < tx)
                buttons = 0x8200;
            if (height < 0) {
                demo_return_player_to_target_and_set_pad_bit(player);
            } else if (get_demo_player_pad_hold_frames(player, buttons) >= 30) {
                demo_sync_player_die_from_cell(player);
                set_player_animation(player, 12, 16);
                play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
            } else {
                set_player_animation(player, 7, 1);
                demo_return_player_to_target_and_set_pad_bit(player);
            }
        }
    }
}

/* Block exits into empty cells and permit transfers to dice in states 0 and -2, animating a change of state. */
static void demo_resolve_restricted_die_transfer(int object, int other, int player)
{
    if (other < 0) {
        demo_return_player_to_target_and_set_pad_bit(player);
        demo_clear_player_pad_bits(player, 0x200);
    } else if (demo_dice_pool[other].state == DIE_STATE_STANDING || demo_dice_pool[other].state == DIE_STATE_FALLING) {
        demo_sync_player_die_from_cell(player);
        if (demo_dice_pool[object].state != demo_dice_pool[other].state)
            set_player_animation(player, 11, 8);
    } else {
        demo_return_player_to_target_and_set_pad_bit(player);
    }
}

/* Correct only the movement component perpendicular to the die's roll axis. */
void demo_correct_player_perpendicular_to_die_roll(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int state = demo_dice_pool[object].state;
    if (state == DIE_STATE_ROLL_DOWN || state == DIE_STATE_ROLL_UP) {
        if (tx < x) demo_step_player_toward_target_axis(player, DIR_RIGHT);
        else if (x < tx) demo_step_player_toward_target_axis(player, DIR_LEFT);
    } else if (state == DIE_STATE_ROLL_RIGHT || state == DIE_STATE_ROLL_LEFT) {
        if (tz < z) demo_step_player_toward_target_axis(player, DIR_DOWN);
        else if (z < tz) demo_step_player_toward_target_axis(player, DIR_UP);
    }
}

/* Return whether the two cell codes, ignoring thousands, cross between types one and two. */
static int demo_crosses_cell_types_one_and_two(int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int current = board_squares[z][x].value % 1000;
    int target = board_squares[tz][tx].value % 1000;
    if ((current == 1 && target == 2) || (current == 2 && target == 1)) return 1;
    return 0;
}

/* Resolve a diagonal ground move against the two intermediate cells, correcting X when both are occupied. */
static void demo_resolve_diagonal_ground_collision(int player)
{
    int x = players[player].column;
    int tx = players[player].target_x;
    int z = players[player].row;
    int tz = players[player].target_y;
    int dx = tx < x ? 2 : 4;
    int dz = tz < z ? 1 : 3;
    if (board_squares[tz][x].value && board_squares[z][tx].value) {
        demo_step_player_toward_target_axis(player, dx);
        return;
    }
    if (board_squares[z][x].value) {
        if (!board_squares[z][tx].value) demo_step_player_toward_target_axis(player, dx);
        else demo_step_player_toward_target_axis(player, dz);
    }
}

/* On ground contact, state 0 allows push attempts and -1/-2 allow boarding. On a die, 0 resolves pushes, -1 checks height, -2 restricts transfers and 1-4 select roll directions; -3/-4 skip both dispatches. */
void demo_resolve_player_grid_motion(int player)
{
    int old;
    int other;
    if (players[player].column == players[player].target_x &&
        players[player].row == players[player].target_y)
        return;
    if (players[player].column > players[player].target_x &&
        players[player].row != players[player].target_y) {
        if (players[player].ridden_die_index < 0)
            demo_resolve_diagonal_ground_collision(player);
        else
            demo_step_player_toward_target_axis(player, DIR_RIGHT);
    } else if (players[player].column < players[player].target_x &&
               players[player].row != players[player].target_y) {
        if (players[player].ridden_die_index < 0)
            demo_resolve_diagonal_ground_collision(player);
        else
            demo_step_player_toward_target_axis(player, DIR_LEFT);
    }
    old = players[player].ridden_die_index;
    other = board_squares[players[player].row][players[player].column].dice;
    if (board_squares[players[player].row][players[player].column].value == 4) {
        demo_return_player_to_target_and_set_pad_bit(player);
        demo_clear_player_pad_bits(player, 0x200);
        return;
    }
    if (old < 0) {
        if (demo_crosses_cell_types_one_and_two(player)) {
            demo_return_player_to_target_and_set_pad_bit(player);
        } else if (other < 0) {
            if (board_squares[players[player].row][players[player].column].value < 3)
                demo_sync_player_die_from_cell(player);
            else
                demo_return_player_to_target_and_set_pad_bit(player);
        } else {
            switch (demo_dice_pool[other].state) {
            case DIE_STATE_STANDING:
                demo_try_ground_die_push(other, player);
                break;
            case DIE_STATE_SINKING:
            case DIE_STATE_FALLING:
                demo_try_board_die_from_ground(other, player);
                break;
            case DIE_STATE_UNUSED:
            case DIE_STATE_ABSENT:
                break;
            }
        }
    } else {
        switch (demo_dice_pool[old].state) {
        case DIE_STATE_STANDING:
            demo_resolve_move_from_stationary_die(old, other, player);
            break;
        case DIE_STATE_SINKING:
            demo_resolve_height_based_die_exit(old, other, player);
            break;
        case DIE_STATE_FALLING:
            demo_resolve_restricted_die_transfer(old, other, player);
            break;
        case DIE_STATE_UNUSED:
        case DIE_STATE_ABSENT:
            break;
        default:
            demo_correct_player_perpendicular_to_die_roll(old, other, player);
            break;
        }
        demo_refresh_die_transforms_after_player_move(old, players[player].ridden_die_index);
    }
}

