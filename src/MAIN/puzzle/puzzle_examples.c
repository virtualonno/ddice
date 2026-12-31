/* Consecutive puzzle setup helpers; surrounding original TU still under study. */
#include "dd/state.h"
#include "dd/main_config.h"
#include "dd/board.h"
#include "dd/effects.h"

void setup_first_puzzle_manual_lesson(void)
{
    int x,y,width=player_config->width,height=player_config->depth;
    for(y=0;y<height;y++) for(x=0;x<width;x++)
        if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
    place_puzzle_stage_die(2,2,0x1608,5);
    place_puzzle_stage_die(4,3,0x1036,5);
    place_puzzle_stage_die(1,3,0x120c,5);
    place_puzzle_stage_die(2,3,0x1036,5);
    set_puzzle_player_start_and_steps(4,3,4);
    set_effect_selection_goal(4,4,0);
}
void setup_second_puzzle_manual_lesson(void)
{
    int x,y,width=player_config->width,height=player_config->depth;
    for(y=0;y<height;y++) for(x=0;x<width;x++)
        if(!(x>=0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
    block_empty_board_cell(4,2);
    place_puzzle_stage_die(0,3,0x1522,8);
    place_puzzle_stage_die(1,2,0xa46,6);
    place_puzzle_stage_die(2,2,0x14f0,5);
    place_puzzle_stage_die(2,3,0x140a,9);
    place_puzzle_stage_die(3,4,0x1608,7);
    set_puzzle_player_start_and_steps(4,3,7);
    set_effect_selection_goal(5,5,0);
}
void draw_puzzle_help_box(int x, int y, GsOT *ot)
{
    draw_fading_cursor_box(x, y, DD_HELP_BOX_W, DD_HELP_BOX_H, ot);
}
