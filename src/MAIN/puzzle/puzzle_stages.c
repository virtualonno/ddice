/* Eleven consecutive puzzle-stage groups; original TU boundaries remain under study. */
#include "dd/menus.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/effects.h"

/* Builds puzzles 1-10 from the stage number modulo ten; remainder zero selects puzzle 10. */
void setup_puzzle_stages_1_to_10(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,3120,5);
        place_puzzle_stage_die(3,2,2310,5);
        place_puzzle_stage_die(3,3,1230,5);
        set_puzzle_player_start_and_steps(3,3,2);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SECOND:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,2140,5);
        place_puzzle_stage_die(3,2,3120,5);
        set_puzzle_player_start_and_steps(3,2,2);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_THIRD:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-2 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,2140,5);
        place_puzzle_stage_die(4,2,2140,5);
        set_puzzle_player_start_and_steps(4,2,3);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,6240,5);
        place_puzzle_stage_die(2,3,3120,5);
        place_puzzle_stage_die(4,3,3650,5);
        set_puzzle_player_start_and_steps(4,3,4);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,2,5410,5);
        place_puzzle_stage_die(4,2,2140,5);
        set_puzzle_player_start_and_steps(1,2,2);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=0 && x<width-2 && y>=0 && y<height-4)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,1,2140,5);
        place_puzzle_stage_die(3,1,3120,5);
        set_puzzle_player_start_and_steps(1,1,5);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=0 && x<width-2 && y>=0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,1,4150,5);
        place_puzzle_stage_die(3,1,3260,5);
        place_puzzle_stage_die(2,2,2310,5);
        place_puzzle_stage_die(1,3,1540,5);
        place_puzzle_stage_die(3,3,6320,5);
        set_puzzle_player_start_and_steps(3,1,4);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_EIGHTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,2,1350,5);
        place_puzzle_stage_die(3,2,2310,5);
        place_puzzle_stage_die(3,1,4210,5);
        set_puzzle_player_start_and_steps(1,2,2);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_NINTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(3,3,2140,5);
        place_puzzle_stage_die(1,1,4210,5);
        place_puzzle_stage_die(1,3,2140,5);
        set_puzzle_player_start_and_steps(1,1,2);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_TENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(4,4,1540,5);
        place_puzzle_stage_die(4,1,1350,5);
        place_puzzle_stage_die(3,3,1230,5);
        place_puzzle_stage_die(1,1,4210,5);
        place_puzzle_stage_die(1,3,2140,5);
        set_puzzle_player_start_and_steps(1,1,2);
        set_effect_selection_goal(2,2,1);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds puzzles 11-20 from the stage number modulo ten; remainder zero selects puzzle 20. */
void setup_puzzle_stages_11_to_20(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(3,4,6320,6);
        place_puzzle_stage_die(1,3,2310,6);
        place_puzzle_stage_die(3,3,4560,6);
        place_puzzle_stage_die(3,2,1540,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(3,4,4);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(2,3,6450,7);
        place_puzzle_stage_die(3,2,6320,7);
        place_puzzle_stage_die(4,3,2310,7);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>=2 && y<height-3)) block_empty_board_cell(x,y);
        block_empty_board_cell(1,2);
        set_puzzle_player_start_and_steps(2,3,6);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(2,3,3260,8);
        place_puzzle_stage_die(3,3,2460,8);
        place_puzzle_stage_die(4,3,3260,8);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>=2 && y<height-1)) block_empty_board_cell(x,y);
        block_empty_board_cell(1,2);
        block_empty_board_cell(5,2);
        set_puzzle_player_start_and_steps(2,3,6);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(2,2,4560,7);
        place_puzzle_stage_die(3,2,3650,7);
        place_puzzle_stage_die(2,3,1350,7);
        place_puzzle_stage_die(3,3,2140,7);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        block_empty_board_cell(4,3);
        set_puzzle_player_start_and_steps(2,2,8);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(4,3,3510,5);
        place_puzzle_stage_die(2,3,5130,5);
        place_puzzle_stage_die(3,4,4150,5);
        place_puzzle_stage_die(2,2,4560,5);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-2 && y>=2 && y<height-1)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(4,3,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(1,4,3510,7);
        place_puzzle_stage_die(3,4,3510,7);
        place_puzzle_stage_die(3,2,3510,7);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-1 && y>0 && (y>=4 || (x>=2 && x<4)))) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(3,3,7);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(2,3,3260,9);
        place_puzzle_stage_die(3,3,2460,6);
        place_puzzle_stage_die(4,3,3260,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && y<height-1)) block_empty_board_cell(x,y);
        block_empty_board_cell(5,4);
        block_empty_board_cell(5,3);
        block_empty_board_cell(5,2);
        set_puzzle_player_start_and_steps(4,4,6);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(3,3,4210,9);
        place_puzzle_stage_die(2,2,3650,6);
        place_puzzle_stage_die(4,2,3650,6);
        place_puzzle_stage_die(5,4,4560,7);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(5,1);
        block_empty_board_cell(6,1);
        set_puzzle_player_start_and_steps(4,1,6);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(3,3,3650,8);
        place_puzzle_stage_die(2,2,3260,6);
        place_puzzle_stage_die(4,4,3510,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(3,3,9);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(2,1,1350,5);
        place_puzzle_stage_die(3,2,2310,5);
        place_puzzle_stage_die(2,3,4560,5);
        place_puzzle_stage_die(3,3,3120,5);
        place_puzzle_stage_die(2,4,3120,5);
        place_puzzle_stage_die(1,4,1540,5);
        set_puzzle_player_start_and_steps(2,1,5);
        set_effect_selection_goal(2,2,1);
        break;
    }
}

/* Builds puzzles 21-30 from the stage remainder. Layouts 25 and 28 explicitly enable their playable cells. */
void setup_puzzle_stages_21_to_30(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(1,3,5410,6);
        place_puzzle_stage_die(2,1,2460,6);
        place_puzzle_stage_die(2,4,6320,6);
        place_puzzle_stage_die(3,2,5360,6);
        place_puzzle_stage_die(4,4,1350,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y<height-1)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(2,0,5);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(2,3,4150,9);
        place_puzzle_stage_die(3,2,4150,7);
        place_puzzle_stage_die(3,4,4150,7);
        place_puzzle_stage_die(4,3,4150,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && y!=0 && y!=height-1)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(3,3,3);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(0,3,4150,5);
        place_puzzle_stage_die(2,3,4150,5);
        place_puzzle_stage_die(4,3,4150,5);
        place_puzzle_stage_die(6,3,4150,5);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(y>=2 && y<height-3)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(0,3,10);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(5,4,3260,7);
        place_puzzle_stage_die(5,3,3120,7);
        place_puzzle_stage_die(5,2,3650,7);
        place_puzzle_stage_die(3,0,3260,9);
        place_puzzle_stage_die(4,0,3120,9);
        for(y=height-1;y>0;y--) for(x=0;x<5;x++) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(5,4,8);
        set_effect_selection_goal(3,3,1);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(2,3,2460,5);
        place_puzzle_stage_die(3,3,5130,5);
        block_all_empty_board_cells();
        for(y=2;y<4;y++) for(x=2;x<6;x++) unblock_empty_board_cell(x,y);
        block_empty_board_cell(2,2);
        block_empty_board_cell(3,2);
        unblock_empty_board_cell(3,4);
        unblock_empty_board_cell(4,4);
        set_puzzle_player_start_and_steps(2,3,8);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(2,3,3650,7);
        place_puzzle_stage_die(4,3,3260,7);
        place_puzzle_stage_die(3,1,3510,7);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(2,2);
        set_puzzle_player_start_and_steps(3,1,8);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(3,1,4150,6);
        place_puzzle_stage_die(4,2,5410,6);
        place_puzzle_stage_die(3,3,4210,6);
        place_puzzle_stage_die(2,3,4560,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        block_empty_board_cell(4,1);
        block_empty_board_cell(2,2);
        set_puzzle_player_start_and_steps(3,1,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(2,2,1350,8);
        place_puzzle_stage_die(3,2,1350,8);
        place_puzzle_stage_die(4,2,1350,8);
        block_all_empty_board_cells();
        for(y=2;y<4;y++) for(x=2;x<5;x++) unblock_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(2,2,7);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(0,0,2310,5);
        place_puzzle_stage_die(4,3,2310,5);
        block_empty_board_cell(1,4);
        block_empty_board_cell(3,2);
        block_empty_board_cell(4,1);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y<height-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(0,0,6);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(1,3,6320,6);
        place_puzzle_stage_die(2,3,5130,6);
        place_puzzle_stage_die(3,3,3650,6);
        place_puzzle_stage_die(2,4,1230,6);
        place_puzzle_stage_die(2,2,4560,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(2,3,8);
        set_effect_selection_goal(5,5,0);
        break;
    }
}

/* Builds puzzles 31-40 from the stage remainder; zero selects the two-column layout for puzzle 40. */
void setup_puzzle_stages_31_to_40(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(4,4,3510,8);
        place_puzzle_stage_die(3,2,3260,8);
        place_puzzle_stage_die(2,4,3510,8);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(1,4);
        block_empty_board_cell(5,4);
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(2,1,2460,6);
        place_puzzle_stage_die(3,1,5410,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-3 && y<height-4)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(3,1,12);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(0,6,4150,9);
        place_puzzle_stage_die(1,4,5410,6);
        place_puzzle_stage_die(2,3,3650,6);
        place_puzzle_stage_die(3,2,5360,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x+y>=3 && x+y<7 && y!=0 && x<=width-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(4,1);
        block_empty_board_cell(5,1);
        set_puzzle_player_start_and_steps(4,2,9);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(2,2,1420,6);
        place_puzzle_stage_die(3,1,2460,6);
        place_puzzle_stage_die(4,2,5410,6);
        place_puzzle_stage_die(4,3,5640,6);
        block_empty_board_cell(5,3);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(y<width-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(4,1,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(0,2,6450,6);
        place_puzzle_stage_die(2,1,3260,6);
        place_puzzle_stage_die(3,1,3260,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<4 && y<3)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(2,1,7);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(1,2,4620,8);
        place_puzzle_stage_die(1,3,4210,8);
        place_puzzle_stage_die(2,3,4560,8);
        place_puzzle_stage_die(4,3,4150,8);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(3,2);
        block_empty_board_cell(4,4);
        set_puzzle_player_start_and_steps(1,3,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(2,1,3120,6);
        place_puzzle_stage_die(3,1,3120,6);
        place_puzzle_stage_die(4,3,3120,6);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-1 && y<height-3)) block_empty_board_cell(x,y);
        block_empty_board_cell(2,3);
        set_puzzle_player_start_and_steps(3,1,7);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(0,1,3120,5);
        place_puzzle_stage_die(1,1,3120,5);
        place_puzzle_stage_die(4,0,3120,5);
        for(y=3;y<height;y++) for(x=0;x<width;x++) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(1,1,12);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(0,1,3120,5);
        place_puzzle_stage_die(1,1,3120,5);
        place_puzzle_stage_die(4,0,3120,5);
        for(y=2;y<height;y++) for(x=0;x<width;x++) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(1,1,12);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(0,0,4560,5);
        place_puzzle_stage_die(1,0,2630,5);
        for(y=0;y<height;y++) for(x=2;x<width;x++) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(0,0,6);
        set_effect_selection_goal(2,2,0);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Applies the shared board boundary for puzzles 41-50, then selects the dice and additional holes by stage remainder. */
void setup_puzzle_stages_41_to_50(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    for(y=0;y<height;y++) for(x=0;x<width;x++)
        if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(1,4,3260,6);
        place_puzzle_stage_die(2,3,3260,6);
        place_puzzle_stage_die(3,1,3120,6);
        block_empty_board_cell(1,1);
        set_puzzle_player_start_and_steps(3,1,6);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(1,1,1420,5);
        place_puzzle_stage_die(4,1,5360,5);
        place_puzzle_stage_die(2,2,6530,5);
        place_puzzle_stage_die(3,2,6240,5);
        place_puzzle_stage_die(2,3,6450,5);
        place_puzzle_stage_die(3,3,6320,5);
        set_puzzle_player_start_and_steps(3,2,8);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(1,4,2460,8);
        place_puzzle_stage_die(4,1,2630,8);
        block_empty_board_cell(2,2);
        block_empty_board_cell(2,3);
        block_empty_board_cell(3,3);
        set_puzzle_player_start_and_steps(4,1,7);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(2,1,4210,7);
        place_puzzle_stage_die(1,2,4150,7);
        place_puzzle_stage_die(2,3,5360,7);
        place_puzzle_stage_die(3,2,2140,5);
        block_empty_board_cell(1,3);
        set_puzzle_player_start_and_steps(1,2,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(1,2,3510,5);
        place_puzzle_stage_die(2,3,4150,6);
        place_puzzle_stage_die(2,2,3260,5);
        set_puzzle_player_start_and_steps(1,1,4);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(2,1,2140,5);
        place_puzzle_stage_die(2,2,5130,8);
        place_puzzle_stage_die(3,2,5640,8);
        place_puzzle_stage_die(2,4,5360,8);
        place_puzzle_stage_die(3,4,5360,8);
        block_empty_board_cell(4,1);
        set_puzzle_player_start_and_steps(2,2,9);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(1,1,1230,8);
        place_puzzle_stage_die(2,2,2310,8);
        place_puzzle_stage_die(3,3,3120,8);
        block_empty_board_cell(4,1);
        block_empty_board_cell(1,4);
        block_empty_board_cell(3,1);
        block_empty_board_cell(2,4);
        set_puzzle_player_start_and_steps(2,2,9);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(3,1,4560,8);
        place_puzzle_stage_die(2,2,3260,8);
        place_puzzle_stage_die(3,3,2140,8);
        place_puzzle_stage_die(4,4,1350,8);
        block_empty_board_cell(4,1);
        block_empty_board_cell(4,2);
        block_empty_board_cell(2,4);
        block_empty_board_cell(1,4);
        set_puzzle_player_start_and_steps(3,1,12);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(2,2,5410,8);
        place_puzzle_stage_die(3,2,6240,8);
        place_puzzle_stage_die(3,3,6240,8);
        place_puzzle_stage_die(4,4,5410,8);
        set_puzzle_player_start_and_steps(3,3,9);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(1,3,6450,5);
        place_puzzle_stage_die(2,2,1420,5);
        place_puzzle_stage_die(2,4,6450,5);
        place_puzzle_stage_die(3,2,1420,5);
        place_puzzle_stage_die(3,4,6450,5);
        place_puzzle_stage_die(4,3,1420,5);
        block_empty_board_cell(1,1);
        block_empty_board_cell(4,4);
        set_puzzle_player_start_and_steps(2,2,10);
        set_effect_selection_goal(6,6,0);
        break;
    default:
        generate_random_puzzle_stage(stage);
        break;
    }
}

/* Builds puzzles 51-60 from the stage number modulo ten; remainder zero selects puzzle 60. */
void setup_puzzle_stages_51_to_60(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,1,4150,6);
        place_puzzle_stage_die(2,1,2140,6);
        place_puzzle_stage_die(4,1,3120,6);
        place_puzzle_stage_die(1,3,3510,6);
        place_puzzle_stage_die(3,3,3510,6);
        set_puzzle_player_start_and_steps(4,1,4);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_SECOND:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,1230,8);
        place_puzzle_stage_die(2,3,1230,8);
        place_puzzle_stage_die(3,3,1230,8);
        place_puzzle_stage_die(4,2,1230,8);
        place_puzzle_stage_die(4,3,1230,8);
        set_puzzle_player_start_and_steps(3,3,9);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(3,4,6530,5);
        place_puzzle_stage_die(2,3,6450,5);
        place_puzzle_stage_die(4,3,6320,5);
        place_puzzle_stage_die(2,2,6450,5);
        place_puzzle_stage_die(4,2,6320,5);
        place_puzzle_stage_die(3,1,6240,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); block_empty_board_cell(x,5); block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); block_empty_board_cell(1,y); block_empty_board_cell(5,y); block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,1,6);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(3,5,2140,6);
        place_puzzle_stage_die(2,4,4210,7);
        place_puzzle_stage_die(3,3,6320,6);
        place_puzzle_stage_die(3,2,6320,6);
        place_puzzle_stage_die(2,1,2310,7);
        place_puzzle_stage_die(4,1,6320,6);
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,0,4);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(0,3,3120,5);
        place_puzzle_stage_die(1,3,4150,5);
        place_puzzle_stage_die(2,3,3120,7);
        place_puzzle_stage_die(3,3,4150,7);
        place_puzzle_stage_die(4,3,3120,6);
        place_puzzle_stage_die(5,3,4150,6);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        set_puzzle_player_start_and_steps(3,3,12);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(6,3,2310,8);
        place_puzzle_stage_die(5,4,1230,6);
        place_puzzle_stage_die(4,3,2310,7);
        place_puzzle_stage_die(3,3,3120,7);
        place_puzzle_stage_die(2,2,3120,5);
        place_puzzle_stage_die(1,3,3120,7);
        block_empty_board_cell(4,2);
        block_empty_board_cell(4,4);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(1,4,2140,5);
        place_puzzle_stage_die(3,4,1420,5);
        place_puzzle_stage_die(5,4,3510,5);
        place_puzzle_stage_die(1,3,3260,5);
        place_puzzle_stage_die(3,2,5360,5);
        place_puzzle_stage_die(5,2,4150,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(1,4,1230,5);
        place_puzzle_stage_die(3,4,1230,5);
        place_puzzle_stage_die(5,4,1230,5);
        place_puzzle_stage_die(1,2,1540,5);
        place_puzzle_stage_die(3,2,1540,5);
        place_puzzle_stage_die(5,2,1540,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,5); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,2,11);
        set_effect_selection_goal(5,5,1);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(2,3,1230,5);
        place_puzzle_stage_die(3,3,1230,5);
        place_puzzle_stage_die(4,3,1230,5);
        place_puzzle_stage_die(2,4,6240,5);
        place_puzzle_stage_die(3,4,6240,5);
        place_puzzle_stage_die(4,4,6240,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,5); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(1,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(5,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,3,14);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(3,5,1230,5);
        place_puzzle_stage_die(2,4,1230,5);
        place_puzzle_stage_die(3,4,2140,5);
        place_puzzle_stage_die(4,4,1230,5);
        place_puzzle_stage_die(3,3,1230,5);
        place_puzzle_stage_die(3,2,2140,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(1,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(5,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,1,4);
        set_effect_selection_goal(2,2,1);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds puzzles 61-70 from the stage number modulo ten; remainder zero selects puzzle 70. */
void setup_puzzle_stages_61_to_70(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(1,4,4150,5);
        place_puzzle_stage_die(2,2,2630,8);
        place_puzzle_stage_die(3,3,6530,9);
        place_puzzle_stage_die(4,3,1420,5);
        place_puzzle_stage_die(5,4,5130,7);
        place_puzzle_stage_die(6,2,3650,6);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,5); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        set_puzzle_player_start_and_steps(3,3,14);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(3,3,4620,6);
        place_puzzle_stage_die(4,3,2310,9);
        place_puzzle_stage_die(2,3,4620,5);
        place_puzzle_stage_die(3,2,4150,7);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,5); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(1,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(5,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,3,3);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(0,3,1540,7);
        place_puzzle_stage_die(1,3,2460,9);
        place_puzzle_stage_die(2,3,3120,8);
        place_puzzle_stage_die(3,3,4210,9);
        place_puzzle_stage_die(4,3,5640,5);
        place_puzzle_stage_die(5,3,6320,6);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        set_puzzle_player_start_and_steps(3,3,12);
        set_effect_selection_goal(4,4,1);
        break;
    case PUZZLE_SLOT_FOURTH:
        place_puzzle_stage_die(1,3,2460,9);
        place_puzzle_stage_die(3,3,2460,7);
        place_puzzle_stage_die(3,5,2460,8);
        place_puzzle_stage_die(5,3,2460,9);
        place_puzzle_stage_die(3,1,2460,8);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,3,14);
        set_effect_selection_goal(2,3,1);
        break;
    case PUZZLE_SLOT_FIFTH:
        place_puzzle_stage_die(3,5,4560,6);
        place_puzzle_stage_die(2,3,4560,9);
        place_puzzle_stage_die(4,3,4560,9);
        place_puzzle_stage_die(3,1,4560,7);
        set_puzzle_player_start_and_steps(3,3,5);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(3,5,1230,9);
        place_puzzle_stage_die(2,4,1230,9);
        place_puzzle_stage_die(3,4,1540,5);
        place_puzzle_stage_die(4,4,1230,9);
        place_puzzle_stage_die(3,3,1230,8);
        place_puzzle_stage_die(3,2,1230,8);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(1,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(5,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,4,7);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(1,3,4560,7);
        place_puzzle_stage_die(3,3,4560,7);
        place_puzzle_stage_die(3,5,4560,7);
        place_puzzle_stage_die(5,3,4560,7);
        place_puzzle_stage_die(3,1,4560,9);
        for(x=0;x<3;x++) for(y=0;y<3;y++) block_empty_board_cell(x,y);
        for(x=4;x<width;x++) for(y=4;y<height;y++) block_empty_board_cell(x,y);
        for(x=0;x<2;x++) for(y=5;y<height;y++) block_empty_board_cell(x,y);
        for(x=5;x<width;x++) for(y=0;y<2;y++) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(2,4,5);
        set_effect_selection_goal(4,4,1);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(1,3,1350,9);
        place_puzzle_stage_die(2,3,2140,5);
        place_puzzle_stage_die(3,3,3510,9);
        place_puzzle_stage_die(4,3,4210,6);
        place_puzzle_stage_die(5,3,5410,7);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,1); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,5); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,3,6);
        set_effect_selection_goal(3,3,1);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(1,1,2460,9);
        place_puzzle_stage_die(2,2,2460,8);
        place_puzzle_stage_die(3,3,2460,7);
        place_puzzle_stage_die(4,4,2460,8);
        place_puzzle_stage_die(5,5,2460,9);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        for(y=0;y<height;y++) { block_empty_board_cell(0,y); }
        for(y=0;y<height;y++) { block_empty_board_cell(6,y); }
        set_puzzle_player_start_and_steps(3,3,12);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(1,2,3120,7);
        place_puzzle_stage_die(1,4,3120,8);
        place_puzzle_stage_die(2,3,3120,9);
        place_puzzle_stage_die(5,3,3120,5);
        block_empty_board_cell(2,1);
        block_empty_board_cell(2,2);
        block_empty_board_cell(2,4);
        block_empty_board_cell(2,5);
        block_empty_board_cell(3,2);
        block_empty_board_cell(3,4);
        for(x=0;x<width;x++) { block_empty_board_cell(x,0); }
        for(x=2;x<width;x++) block_empty_board_cell(x,1);
        for(x=2;x<width;x++) block_empty_board_cell(x,5);
        for(x=0;x<width;x++) { block_empty_board_cell(x,6); }
        set_puzzle_player_start_and_steps(0,3,3);
        set_effect_selection_goal(3,3,1);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds puzzles 71-80 from the stage number modulo ten; remainder zero selects puzzle 80. */
void setup_puzzle_stages_71_to_80(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-2 && y>=2 && y<height-1)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,3,3260,6);
        place_puzzle_stage_die(4,3,3260,6);
        place_puzzle_stage_die(3,2,2460,6);
        set_puzzle_player_start_and_steps(3,2,9);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SECOND:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,1,1420,5);
        place_puzzle_stage_die(1,2,4210,9);
        place_puzzle_stage_die(3,2,4560,9);
        place_puzzle_stage_die(3,3,4210,5);
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_THIRD:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y>0 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,2,1420,8);
        place_puzzle_stage_die(1,2,1420,8);
        place_puzzle_stage_die(2,2,5640,9);
        place_puzzle_stage_die(3,2,1230,8);
        place_puzzle_stage_die(4,2,1230,8);
        set_puzzle_player_start_and_steps(2,2,8);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,1,5130,6);
        place_puzzle_stage_die(2,3,4150,6);
        place_puzzle_stage_die(3,1,4620,6);
        place_puzzle_stage_die(3,2,1350,6);
        set_puzzle_player_start_and_steps(3,2,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,2,1540,8);
        place_puzzle_stage_die(2,2,1350,8);
        place_puzzle_stage_die(3,2,1230,8);
        set_puzzle_player_start_and_steps(2,2,7);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,4,2140,8);
        place_puzzle_stage_die(3,4,3120,9);
        place_puzzle_stage_die(3,3,1350,8);
        set_puzzle_player_start_and_steps(3,4,9);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_SEVENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,4,5130,9);
        place_puzzle_stage_die(2,4,2630,8);
        place_puzzle_stage_die(3,4,5130,9);
        place_puzzle_stage_die(3,3,1230,8);
        place_puzzle_stage_die(3,2,2630,8);
        set_puzzle_player_start_and_steps(3,4,10);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_EIGHTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,1,4620,5);
        place_puzzle_stage_die(1,2,3120,5);
        place_puzzle_stage_die(4,1,4210,5);
        place_puzzle_stage_die(4,2,3120,5);
        set_puzzle_player_start_and_steps(4,2,8);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_NINTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-1 && y>0 && y<height-4)) block_empty_board_cell(x,y);
        block_empty_board_cell(3,2);
        place_puzzle_stage_die(0,1,5130,5);
        place_puzzle_stage_die(5,2,6320,5);
        set_puzzle_player_start_and_steps(0,1,9);
        set_effect_selection_goal(2,2,0);
        break;
    case PUZZLE_SLOT_TENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-1 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        block_empty_board_cell(0,1);
        block_empty_board_cell(1,1);
        block_empty_board_cell(3,4);
        place_puzzle_stage_die(1,3,6530,6);
        place_puzzle_stage_die(1,2,3260,6);
        place_puzzle_stage_die(4,3,3650,6);
        place_puzzle_stage_die(4,2,1540,6);
        set_puzzle_player_start_and_steps(2,2,8);
        set_effect_selection_goal(4,4,0);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds puzzles 81-90 from the stage number modulo ten; remainder zero selects puzzle 90. */
void setup_puzzle_stages_81_to_90(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,1,2630,5);
        place_puzzle_stage_die(1,2,3120,5);
        place_puzzle_stage_die(2,2,5640,5);
        place_puzzle_stage_die(1,3,3260,5);
        place_puzzle_stage_die(3,1,6530,5);
        place_puzzle_stage_die(3,3,4560,5);
        set_puzzle_player_start_and_steps(2,2,7);
        set_effect_selection_goal(3,3,1);
        break;
    case PUZZLE_SLOT_SECOND:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y<height-3)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,1,6320,5);
        place_puzzle_stage_die(1,0,6240,5);
        place_puzzle_stage_die(2,2,6530,5);
        place_puzzle_stage_die(3,1,2460,5);
        place_puzzle_stage_die(3,2,6530,5);
        set_puzzle_player_start_and_steps(3,1,6);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_THIRD:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(y<height-4)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(1,2,5130,7);
        place_puzzle_stage_die(5,2,5130,7);
        place_puzzle_stage_die(3,1,5130,5);
        place_puzzle_stage_die(3,0,5130,5);
        place_puzzle_stage_die(4,1,2630,6);
        set_puzzle_player_start_and_steps(5,1,6);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-4 && y<height-4)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,0,3650,8);
        place_puzzle_stage_die(0,1,2140,8);
        place_puzzle_stage_die(1,0,2630,8);
        place_puzzle_stage_die(1,1,3650,8);
        place_puzzle_stage_die(2,0,6450,9);
        place_puzzle_stage_die(2,1,6320,9);
        set_puzzle_player_start_and_steps(2,0,6);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-3 && y<height-4)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,1,4210,5);
        place_puzzle_stage_die(1,1,5130,5);
        place_puzzle_stage_die(2,1,4560,5);
        place_puzzle_stage_die(3,1,6240,5);
        set_puzzle_player_start_and_steps(3,1,7);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-2 && y<height-5)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,1,2630,5);
        place_puzzle_stage_die(0,0,6240,5);
        place_puzzle_stage_die(1,0,6240,5);
        place_puzzle_stage_die(2,0,6240,5);
        place_puzzle_stage_die(3,0,6240,5);
        place_puzzle_stage_die(4,0,6320,5);
        set_puzzle_player_start_and_steps(0,1,9);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_SEVENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-4 && y<height-4)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,0,5640,5);
        place_puzzle_stage_die(2,0,6320,5);
        place_puzzle_stage_die(0,2,4620,5);
        place_puzzle_stage_die(1,2,4620,5);
        place_puzzle_stage_die(2,2,4620,5);
        set_puzzle_player_start_and_steps(1,2,11);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_EIGHTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-1 && y<height-5)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(3,0,3510,9);
        place_puzzle_stage_die(3,1,5640,5);
        place_puzzle_stage_die(5,0,3650,5);
        set_puzzle_player_start_and_steps(3,0,10);
        set_effect_selection_goal(3,3,0);
        break;
    case PUZZLE_SLOT_NINTH:
        block_empty_board_cell(0,2);
        block_empty_board_cell(0,3);
        block_empty_board_cell(0,4);
        block_empty_board_cell(2,0);
        block_empty_board_cell(3,0);
        block_empty_board_cell(4,0);
        block_empty_board_cell(6,2);
        block_empty_board_cell(6,3);
        block_empty_board_cell(6,4);
        block_empty_board_cell(2,6);
        block_empty_board_cell(3,6);
        block_empty_board_cell(4,6);
        block_empty_board_cell(2,2);
        block_empty_board_cell(2,4);
        block_empty_board_cell(4,2);
        block_empty_board_cell(4,4);
        place_puzzle_stage_die(2,1,1420,6);
        place_puzzle_stage_die(3,3,4150,6);
        place_puzzle_stage_die(5,3,3510,6);
        place_puzzle_stage_die(1,3,2310,6);
        set_puzzle_player_start_and_steps(2,1,11);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_TENTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x<width-5 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(0,1,4560,5);
        place_puzzle_stage_die(0,3,3120,5);
        place_puzzle_stage_die(1,1,3650,5);
        place_puzzle_stage_die(1,3,4150,5);
        set_puzzle_player_start_and_steps(0,1,8);
        set_effect_selection_goal(4,4,0);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds puzzles 91-100 from the stage number modulo ten; remainder zero selects puzzle 100. */
void setup_puzzle_stages_91_to_100(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>=2 && y<height-1)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,3,3650,5);
        place_puzzle_stage_die(3,3,6320,5);
        place_puzzle_stage_die(4,3,3650,5);
        place_puzzle_stage_die(2,4,6450,5);
        place_puzzle_stage_die(3,4,3120,5);
        place_puzzle_stage_die(4,4,6450,5);
        set_puzzle_player_start_and_steps(3,3,7);
        set_effect_selection_goal(3,3,1);
        break;
    case PUZZLE_SLOT_SECOND:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>0 && y<height-1)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,4560,5);
        place_puzzle_stage_die(4,2,4560,6);
        place_puzzle_stage_die(2,4,4560,9);
        place_puzzle_stage_die(4,4,4560,8);
        set_puzzle_player_start_and_steps(4,2,10);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_THIRD:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-1 && y>0 && y<height-1)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,4560,5);
        place_puzzle_stage_die(4,2,4560,6);
        place_puzzle_stage_die(2,4,4560,9);
        place_puzzle_stage_die(4,4,4560,8);
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-1 && y>=2 && y<height-1)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(3,3,1540,5);
        place_puzzle_stage_die(4,3,1420,5);
        place_puzzle_stage_die(3,4,1350,5);
        place_puzzle_stage_die(4,4,1230,5);
        set_puzzle_player_start_and_steps(3,3,5);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_FIFTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>=2 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,4,5130,5);
        place_puzzle_stage_die(3,4,6240,9);
        place_puzzle_stage_die(4,4,5360,5);
        place_puzzle_stage_die(3,3,5130,5);
        place_puzzle_stage_die(2,2,5410,5);
        place_puzzle_stage_die(4,2,5640,5);
        set_puzzle_player_start_and_steps(3,3,7);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_SIXTH:
        place_puzzle_stage_die(1,5,3120,7);
        place_puzzle_stage_die(3,3,3120,7);
        place_puzzle_stage_die(5,1,3120,7);
        place_puzzle_stage_die(3,5,2310,7);
        place_puzzle_stage_die(5,3,2310,7);
        place_puzzle_stage_die(5,5,1230,7);
        set_puzzle_player_start_and_steps(3,2,12);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_SEVENTH:
        place_puzzle_stage_die(1,5,1350,6);
        place_puzzle_stage_die(5,5,2310,6);
        place_puzzle_stage_die(2,3,5130,6);
        place_puzzle_stage_die(4,3,6240,6);
        place_puzzle_stage_die(1,1,4620,6);
        place_puzzle_stage_die(5,1,3510,6);
        set_puzzle_player_start_and_steps(3,2,6);
        set_effect_selection_goal(2,2,1);
        break;
    case PUZZLE_SLOT_EIGHTH:
        place_puzzle_stage_die(1,5,1350,6);
        place_puzzle_stage_die(5,5,2310,6);
        place_puzzle_stage_die(2,3,5130,6);
        place_puzzle_stage_die(4,3,6240,9);
        place_puzzle_stage_die(1,1,4620,6);
        place_puzzle_stage_die(5,1,3510,6);
        set_puzzle_player_start_and_steps(3,2,12);
        set_effect_selection_goal(6,6,0);
        break;
    case PUZZLE_SLOT_NINTH:
        place_puzzle_stage_die(2,4,5130,7);
        place_puzzle_stage_die(1,1,5130,7);
        place_puzzle_stage_die(5,5,5130,7);
        place_puzzle_stage_die(4,2,5130,5);
        place_puzzle_stage_die(3,3,5130,7);
        set_puzzle_player_start_and_steps(3,2,12);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_TENTH:
        place_puzzle_stage_die(3,4,6530,7);
        place_puzzle_stage_die(2,4,6320,8);
        place_puzzle_stage_die(1,4,6530,5);
        place_puzzle_stage_die(3,3,6320,6);
        place_puzzle_stage_die(1,3,6320,9);
        place_puzzle_stage_die(2,2,6320,5);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-3 && y>=2 && y<height-2)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(1,3,10);
        set_effect_selection_goal(6,6,0);
        break;
    default:
        ((void (*)(void))generate_random_puzzle_stage)();
        break;
    }
}

/* Builds the final five puzzle layouts using stage remainders 1-5; other selectors invoke the fallback. */
void setup_puzzle_stages_101_to_105(int stage)
{
    int x,y,width=player_config->width,height=player_config->depth;
    switch(stage) {
    case PUZZLE_SLOT_FIRST:
        place_puzzle_stage_die(2,2,6450,7);
        place_puzzle_stage_die(2,4,6450,7);
        place_puzzle_stage_die(4,2,6450,7);
        place_puzzle_stage_die(4,4,6450,7);
        set_puzzle_player_start_and_steps(2,2,8);
        set_effect_selection_goal(1,4,0);
        break;
    case PUZZLE_SLOT_SECOND:
        place_puzzle_stage_die(0,6,5410,5);
        place_puzzle_stage_die(1,4,5410,5);
        place_puzzle_stage_die(2,3,5410,5);
        place_puzzle_stage_die(3,2,5410,5);
        place_puzzle_stage_die(4,1,5410,5);
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x+y>=3 && x+y<7)) block_empty_board_cell(x,y);
        set_puzzle_player_start_and_steps(4,0,14);
        set_effect_selection_goal(5,5,0);
        break;
    case PUZZLE_SLOT_THIRD:
        place_puzzle_stage_die(4,1,5410,5);
        place_puzzle_stage_die(5,1,5360,5);
        place_puzzle_stage_die(1,5,6240,6);
        place_puzzle_stage_die(5,3,6450,6);
        place_puzzle_stage_die(1,4,6530,7);
        place_puzzle_stage_die(5,5,6240,7);
        block_empty_board_cell(3,2);
        set_puzzle_player_start_and_steps(5,5,20);
        set_effect_selection_goal(5,6,0);
        break;
    case PUZZLE_SLOT_FOURTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x>0 && x<width-2 && y>0 && y<height-2)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(2,2,5130,8);
        place_puzzle_stage_die(3,2,5640,8);
        place_puzzle_stage_die(3,3,5640,8);
        place_puzzle_stage_die(2,3,5640,8);
        set_puzzle_player_start_and_steps(3,3,11);
        set_effect_selection_goal(4,4,0);
        break;
    case PUZZLE_SLOT_FIFTH:
        for(y=0;y<height;y++) for(x=0;x<width;x++)
            if(!(x!=6 && y!=6)) block_empty_board_cell(x,y);
        place_puzzle_stage_die(5,5,1230,5);
        place_puzzle_stage_die(4,4,2630,5);
        place_puzzle_stage_die(3,3,3120,5);
        place_puzzle_stage_die(2,2,4150,5);
        place_puzzle_stage_die(1,1,5410,5);
        place_puzzle_stage_die(0,0,6240,9);
        block_empty_board_cell(1,5);
        block_empty_board_cell(0,4);
        block_empty_board_cell(5,0);
        block_empty_board_cell(5,2);
        block_empty_board_cell(4,1);
        block_empty_board_cell(3,0);
        set_puzzle_player_start_and_steps(5,5,20);
        set_effect_selection_goal(6,6,0);
        break;
    default:
        generate_random_puzzle_stage(stage);
        break;
    }
}
