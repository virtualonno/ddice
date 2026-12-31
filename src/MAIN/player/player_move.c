/* The original file starts immediately after the shared CD unit. */
#include "dd/player.h"
#include "dd/main_config.h"
#include "dd/cd.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/sound.h"

void step_player_along_direction(int player, int direction)
{
    int die = players[player].ridden_die_index;
    if (die < 0 || dice_pool[die].state != direction ||
        dice_pool[die].color == player) {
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

void step_player_to_target_and_set_pad_bit(int player)
{
    int z = players[player].row;
    int tz = players[player].target_y;
    int x = players[player].column;
    int tx = players[player].target_x;
    if (tz < z) step_player_along_direction(player, DIR_DOWN);
    else if (z < tz) step_player_along_direction(player, DIR_UP);
    if (tx < x) step_player_along_direction(player, DIR_RIGHT);
    else if (x < tx) step_player_along_direction(player, DIR_LEFT);
    set_player_pad_bits(player, 0x200);
}

static void refresh_dice_transforms_after_player_step(int first, int second)
{
    if (first >= 0 && dice_pool[first].state == DIE_STATE_STANDING && find_active_player_riding_die(first) < 0) {
        dice_pool[first].coordinate.coord.t[1] = 500;
        demo_apply_rotation_to_coordinate(&dice_pool[first].rotation, &dice_pool[first].coordinate,
                     dice_pool[first].state);
        GsGetLs(dice_pool[first].object.coord2, &dice_pool[first].screen);
        dice_pool[first].depth[0] = -1;
    }
    if (second >= 0 && dice_pool[second].state == DIE_STATE_STANDING) {
        dice_pool[second].coordinate.coord.t[1] = 600;
        demo_apply_rotation_to_coordinate(&dice_pool[second].rotation, &dice_pool[second].coordinate,
                     dice_pool[second].state);
        GsGetLs(dice_pool[second].object.coord2, &dice_pool[second].screen);
        dice_pool[second].depth[0] = -1;
    }
}

void sync_player_die_from_cell(int player)
{
    players[player].ridden_die_index =
        board_squares[players[player].row][players[player].column].dice;
}

#define DD_INPUT_HOLD_HZ (DD_PAL_ATTRACT ? 60 : VIDEO_HZ)
static void handle_type6_die_push_input(int object, int player)
{
    int z = players[player].row;
    int tz = players[player].target_y;
    int x = players[player].column;
    int tx = players[player].target_x;
    if (tz < z && z < player_config->depth - 1 &&
        (!board_squares[z + 1][x].value ||
         ((dice_pool[board_squares[z + 1][x].dice].object.attribute & 0x40000000) &&
          dice_pool[board_squares[z + 1][x].dice].state == DIE_STATE_SINKING))) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x1200) >= DD_INPUT_HOLD_HZ / 5 + 1)
            start_die_push(object, player, DIR_DOWN);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (z < tz && z > 0 &&
        (!board_squares[z - 1][x].value ||
         ((dice_pool[board_squares[z - 1][x].dice].object.attribute & 0x40000000) &&
          dice_pool[board_squares[z - 1][x].dice].state == DIE_STATE_SINKING))) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x4200) >= DD_INPUT_HOLD_HZ / 5 + 1)
            start_die_push(object, player, DIR_UP);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (tx < x && x < player_config->width - 1 &&
        (!board_squares[z][x + 1].value ||
         ((dice_pool[board_squares[z][x + 1].dice].object.attribute & 0x40000000) &&
          dice_pool[board_squares[z][x + 1].dice].state == DIE_STATE_SINKING))) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x2200) >= DD_INPUT_HOLD_HZ / 5 + 1)
            start_die_push(object, player, DIR_RIGHT);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (x < tx && x > 0 &&
        (!board_squares[z][x - 1].value ||
         ((dice_pool[board_squares[z][x - 1].dice].object.attribute & 0x40000000) &&
          dice_pool[board_squares[z][x - 1].dice].state == DIE_STATE_SINKING))) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x8200) >= DD_INPUT_HOLD_HZ / 5 + 1)
            start_die_push(object, player, DIR_LEFT);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    step_player_to_target_and_set_pad_bit(player);
}

static void handle_ground_die_push_input(int object, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int type = dice_pool[object].model_index;
    if (type == DIE_MODEL_HAZARD || type == DIE_MODEL_STEP) {
        step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (type == DIE_MODEL_QUICK_PUSH) {
        handle_type6_die_push_input(object, player);
        return;
    }
    if (tz < z && z < player_config->depth - 1 &&
        !board_squares[z + 1][x].value) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x1200) >= (DD_VIDEO_PAL && !DD_PAL_ATTRACT ? 15 : 17))
            start_die_push(object, player, DIR_DOWN);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (z < tz && z > 0 && !board_squares[z - 1][x].value) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x4200) >= (DD_VIDEO_PAL && !DD_PAL_ATTRACT ? 15 : 17))
            start_die_push(object, player, DIR_UP);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (tx < x && x < player_config->width - 1 &&
        !board_squares[z][x + 1].value) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x2200) >= (DD_VIDEO_PAL && !DD_PAL_ATTRACT ? 15 : 17))
            start_die_push(object, player, DIR_RIGHT);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (x < tx && x > 0 && !board_squares[z][x - 1].value) {
        set_player_pad_history_bits(player, 1, 0x200);
        if (get_player_button_hold_frames(player, 0x8200) >= (DD_VIDEO_PAL && !DD_PAL_ATTRACT ? 15 : 17))
            start_die_push(object, player, DIR_LEFT);
        else step_player_to_target_and_set_pad_bit(player);
        return;
    }
    step_player_to_target_and_set_pad_bit(player);
}

static void handle_ground_contact_with_height_changing_die(int object, int player)
{
    if (dice_pool[object].object.attribute & 0x40000000) {
        sync_player_die_from_cell(player);
        set_player_animation(player, 11, 16);
        play_demo_sound_at_player(62, ginfo.sound_volume, 99, player);
    } else if (dice_pool[object].state == DIE_STATE_SINKING) {
        step_player_to_target_and_set_pad_bit(player);
        clear_player_pad_bits(player, 0x200);
    } else {
        step_player_to_target_and_set_pad_bit(player);
    }
}

static void resolve_stationary_die_rider_step(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    if (board_squares[z][x].value % 10) {
        step_player_to_target_and_set_pad_bit(player);
        return;
    }
    if (other < 0) {
        if (tz < z) start_die_push(object, player, DIR_DOWN);
        else if (z < tz) start_die_push(object, player, DIR_UP);
        else if (tx < x) start_die_push(object, player, DIR_RIGHT);
        else if (x < tx) start_die_push(object, player, DIR_LEFT);
    } else if ((dice_pool[other].object.attribute & 0x40000000) &&
               (dice_pool[other].state == DIE_STATE_SINKING ||
                (dice_pool[other].state == DIE_STATE_FALLING && find_active_player_riding_die(other) == -1))) {
        if (tz < z) start_die_push(object, player, DIR_DOWN);
        else if (z < tz) start_die_push(object, player, DIR_UP);
        else if (tx < x) start_die_push(object, player, DIR_RIGHT);
        else if (x < tx) start_die_push(object, player, DIR_LEFT);
    } else if (dice_pool[other].state == DIE_STATE_SINKING) {
        step_player_to_target_and_set_pad_bit(player);
        clear_player_pad_bits(player, 0x200);
    } else if (dice_pool[other].state == DIE_STATE_STANDING || dice_pool[other].state == DIE_STATE_FALLING) {
        sync_player_die_from_cell(player);
    } else {
        step_player_to_target_and_set_pad_bit(player);
    }
}

unsigned char setup_step_mode;

static void resolve_rider_step_by_die_height_and_input(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int buttons, height;
    if (other < 0) {
        if (dice_pool[object].object.attribute & 0x40000000) {
            sync_player_die_from_cell(player);
            play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
        } else {
            if (tz < z) buttons = 0x1200;
            else if (z < tz) buttons = 0x4200;
            else if (tx < x) buttons = 0x2200;
            else if (x < tx) buttons = 0x8200;
            if (get_player_button_hold_frames(player, buttons) >= DD_INPUT_HOLD_HZ / 2) {
                sync_player_die_from_cell(player);
                set_player_animation(player, 12, 16);
                play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
            } else if ((z != tz && get_masked_player_input(player, 0xa000)) ||
                       (x != tx && get_masked_player_input(player, 0x5000))) {
                step_player_to_target_and_set_pad_bit(player);
                if (players[player].column == tx &&
                    players[player].row == tz && setup_step_mode)
                    set_player_animation(player, 7, 1);
                else clear_player_pad_bits(player, 0x200);
            } else {
                set_player_animation(player, 7, 1);
                step_player_to_target_and_set_pad_bit(player);
            }
        }
    } else {
        height = dice_pool[other].coordinate.coord.t[1] -
                 dice_pool[object].coordinate.coord.t[1];
        if ((height >= 0 ? height < 551 : -height < 551) && dice_pool[other].state <= DIE_STATE_STANDING) {
            sync_player_die_from_cell(player);
        } else if ((dice_pool[object].object.attribute & 0x40000000) &&
                   dice_pool[other].state == DIE_STATE_STANDING) {
            handle_ground_die_push_input(other, player);
        } else {
            if (tz < z) buttons = 0x1200;
            else if (z < tz) buttons = 0x4200;
            else if (tx < x) buttons = 0x2200;
            else if (x < tx) buttons = 0x8200;
            if (height < 0) {
                step_player_to_target_and_set_pad_bit(player);
            } else if (get_player_button_hold_frames(player, buttons) >= DD_INPUT_HOLD_HZ / 2) {
                sync_player_die_from_cell(player);
                set_player_animation(player, 12, 16);
                play_demo_sound_at_player(55, ginfo.sound_volume, 99, player);
            } else if ((z != tz && get_masked_player_input(player, 0xa000)) ||
                       (x != tx && get_masked_player_input(player, 0x5000))) {
                step_player_to_target_and_set_pad_bit(player);
                if (players[player].column == tx &&
                    players[player].row == tz && setup_step_mode)
                    set_player_animation(player, 7, 1);
                else clear_player_pad_bits(player, 0x200);
            } else {
                set_player_animation(player, 7, 1);
                step_player_to_target_and_set_pad_bit(player);
            }
        }
    }
}

static void resolve_rider_step_to_stationary_or_matching_die(int object, int other, int player)
{
    if (other < 0) {
        step_player_to_target_and_set_pad_bit(player);
        clear_player_pad_bits(player, 0x200);
    } else if (dice_pool[other].state == DIE_STATE_STANDING || dice_pool[other].state == DIE_STATE_FALLING) {
        sync_player_die_from_cell(player);
        if (dice_pool[object].state != dice_pool[other].state)
            set_player_animation(player, 11, 8);
    } else {
        step_player_to_target_and_set_pad_bit(player);
    }
}

void step_rider_perpendicular_to_die_roll(int object, int other, int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int state = dice_pool[object].state;
    if (state == DIE_STATE_ROLL_DOWN || state == DIE_STATE_ROLL_UP) {
        if (tx < x) step_player_along_direction(player, DIR_RIGHT);
        else if (x < tx) step_player_along_direction(player, DIR_LEFT);
    } else if (state == DIE_STATE_ROLL_RIGHT || state == DIE_STATE_ROLL_LEFT) {
        if (tz < z) step_player_along_direction(player, DIR_DOWN);
        else if (z < tz) step_player_along_direction(player, DIR_UP);
    }
}

static int player_step_crosses_cell_types_one_and_two(int player)
{
    int x = players[player].column;
    int z = players[player].row;
    int tx = players[player].target_x;
    int tz = players[player].target_y;
    int current = board_squares[z][x].value % 10;
    int target = board_squares[tz][tx].value % 10;
    if ((current == 1 && target == 2) || (current == 2 && target == 1)) return 1;
    return 0;
}

static void resolve_ground_diagonal_step_axis(int player)
{
    int x = players[player].column;
    int tx = players[player].target_x;
    int z = players[player].row;
    int tz = players[player].target_y;
    int dx = tx < x ? 2 : 4;
    int dz = tz < z ? 1 : 3;
    if (board_squares[tz][x].value && board_squares[z][tx].value) {
        step_player_along_direction(player, dx);
        return;
    }
    if (board_squares[z][x].value) {
        if (!board_squares[z][tx].value) step_player_along_direction(player, dx);
        else step_player_along_direction(player, dz);
    }
}

/* Ground contacts handle stationary dice (0) and height transitions (-1, -2). Riders distinguish those transitions and step across rolls (1-4); both paths ignore -3 and -4. */
void resolve_player_cell_movement(int player)
{
    int old, other, frame;
    if (players[player].column == players[player].target_x &&
        players[player].row == players[player].target_y) return;
    setup_step_mode = 0;
    frame = ginfo.frame;
    if ((ginfo.mode == GAME_MODE_WARS ? frame / 2 : frame) & 1) {
        if (players[player].column > players[player].target_x &&
            players[player].row != players[player].target_y) {
            if (players[player].ridden_die_index < 0) resolve_ground_diagonal_step_axis(player);
            else step_player_along_direction(player, DIR_RIGHT);
            setup_step_mode = 1;
        } else if (players[player].column < players[player].target_x &&
                   players[player].row != players[player].target_y) {
            if (players[player].ridden_die_index < 0) resolve_ground_diagonal_step_axis(player);
            else step_player_along_direction(player, DIR_LEFT);
            setup_step_mode = 1;
        }
    } else {
        if (players[player].row > players[player].target_y &&
            players[player].column != players[player].target_x) {
            if (players[player].ridden_die_index < 0) resolve_ground_diagonal_step_axis(player);
            else step_player_along_direction(player, DIR_DOWN);
            setup_step_mode = 1;
        } else if (players[player].row < players[player].target_y &&
                   players[player].column != players[player].target_x) {
            if (players[player].ridden_die_index < 0) resolve_ground_diagonal_step_axis(player);
            else step_player_along_direction(player, DIR_UP);
            setup_step_mode = 1;
        }
    }
    old = players[player].ridden_die_index;
    other = board_squares[players[player].row][players[player].column].dice;
    if (board_squares[players[player].row][players[player].column].value == 4) {
        step_player_to_target_and_set_pad_bit(player);
        clear_player_pad_bits(player, 0x200);
        return;
    }
    if (old < 0) {
        if (player_step_crosses_cell_types_one_and_two(player)) {
            step_player_to_target_and_set_pad_bit(player);
        } else if (other < 0) {
            if (board_squares[players[player].row][players[player].column].value < 3)
                sync_player_die_from_cell(player);
            else step_player_to_target_and_set_pad_bit(player);
        } else {
            switch (dice_pool[other].state) {
            case DIE_STATE_STANDING: handle_ground_die_push_input(other, player); break;
            case DIE_STATE_SINKING:
            case DIE_STATE_FALLING: handle_ground_contact_with_height_changing_die(other, player); break;
            case DIE_STATE_UNUSED:
            case DIE_STATE_ABSENT: break;
            }
        }
    } else {
        switch (dice_pool[old].state) {
        case DIE_STATE_STANDING: resolve_stationary_die_rider_step(old, other, player); break;
        case DIE_STATE_SINKING: resolve_rider_step_by_die_height_and_input(old, other, player); break;
        case DIE_STATE_FALLING: resolve_rider_step_to_stationary_or_matching_die(old, other, player); break;
        case DIE_STATE_UNUSED:
        case DIE_STATE_ABSENT: break;
        default: step_rider_perpendicular_to_die_roll(old, other, player); break;
        }
        refresh_dice_transforms_after_player_step(old, players[player].ridden_die_index);
    }
}
