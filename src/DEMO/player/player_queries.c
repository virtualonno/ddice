#include "dd/state.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/sound.h"


void detach_demo_players_from_die_and_play_sound(int entity)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0 && players[i].ridden_die_index == entity) {
            players[i].ridden_die_index = -1;
            play_demo_sound_at_player(57, ginfo.sound_volume, 99, i);
            set_player_animation(i, 20, 10);
        }
    }
}

void assign_die_to_visible_demo_players_at_cell(int entity, int x, int y)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].active > 0 && players[i].column == x && players[i].row == y)
            players[i].ridden_die_index = entity;
}

int demo_player_is_at_cell(int player, int x, int y)
{
    if (players[player].column == x && players[player].row == y) return 1;
    return 0;
}

int any_visible_demo_player_at_cell(int x, int y)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].active > 0 && demo_player_is_at_cell(i, x, y)) return 1;
    return 0;
}

int any_visible_demo_player_blocks_die_placement(int x, int y, int radius)
{
    int i, dx, dy;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0) {
            if (players[i].ridden_die_index < 0) {
                if (x == players[i].column && y == players[i].row) return 1;
            } else {
                dx = players[i].column - x;
                if (dx < 0) dx = -dx;
                dy = players[i].row - y;
                if (dx + (dy < 0 ? -dy : dy) <= radius) return 1;
            }
        }
    }
    return 0;
}


int demo_ground_player_surrounded_by_idle_dice(int player)
{
    int x = players[player].column;
    int y = players[player].row;
    int n;

    if (players[player].ridden_die_index >= 0 || players[player].active <= 0) return 0;
    n = board_squares[y][x].dice;
    if (n >= 0) return 0;
    if (y > 0) {
        n = board_squares[y-1][x].dice;
        if (n < 0 || demo_dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (x > 0) {
        n = board_squares[y][x-1].dice;
        if (n < 0 || demo_dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (y < player_config->depth-1) {
        n = board_squares[y+1][x].dice;
        if (n < 0 || demo_dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (x < player_config->width-1) {
        n = board_squares[y][x+1].dice;
        if (n < 0 || demo_dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    return 1;
}

int demo_ground_player_has_no_empty_cardinal_cell_within_two(int player)
{
    int x = players[player].column;
    int y = players[player].row;

    if (players[player].ridden_die_index >= 0 || players[player].active <= 0) return 0;
    if ((y > 0 && board_squares[y - 1][x].value == 0) ||
        (y >= 2 && board_squares[y - 2][x].value == 0) ||
        (x > 0 && board_squares[y][x - 1].value == 0) ||
        (x >= 2 && board_squares[y][x - 2].value == 0))
        return 0;
    if ((y <= player_config->depth - 1 && board_squares[y + 1][x].value == 0) ||
        (y <= player_config->depth - 2 && board_squares[y + 2][x].value == 0))
        return 0;
    if ((x <= player_config->width - 1 && board_squares[y][x + 1].value == 0) ||
        (x <= player_config->width - 2 && board_squares[y][x + 2].value == 0))
        return 0;
    return 1;
}
