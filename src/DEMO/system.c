/* Attract-mode system loop and controller input dispatch. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/card.h"
#include "dd/demo.h"
#include "dd/state.h"
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <stdlib.h>
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/font.h"
#include "dd/resource.h"

GsF_LIGHT resource_lights[3];
PACKET demo_packets[2][DD_DEMO_PACKET_BUFFER_SIZE];
GsOT_TAG ordering_tags[2][1024];
struct DISPLAY_STATE display_state;
int health_pending[5];
GsCOORDINATE2 resource_world;

/* Draw the first player's board and die diagnostics, including cell occupancy, die states and world Z coordinates. */
void draw_demo_player_and_die_debug_hud(int buffer)
{
    struct PLAYER_STATE *p = players;
    GsOT *ot = &ordering_tables[buffer];
    int x = p[0].column, y = p[0].row, n = p[0].ridden_die_index;
    struct DEMO_DICE_MODEL *base;
    struct DEMO_DICE_MODEL *d;
    struct CELL *grid;
    struct CELL *cell;
    draw_two_colored_hud_digits_to_ot(-300, -160, x, ot, 0);
    draw_two_colored_hud_digits_to_ot(-250, -160, y, ot, 0);
    base = demo_dice_pool;
    d = &base[n];
    draw_two_colored_hud_digits_to_ot(-200, -160, d->column, ot, 0);
    draw_two_colored_hud_digits_to_ot(-150, -160, d->row, ot, 0);
    draw_two_colored_hud_digits_to_ot(-100, -160, n, ot, 1);
    grid = (struct CELL *)board_squares;
    cell = (struct CELL *)((char *)grid + (x * sizeof(struct CELL) + y * sizeof(board_squares[0])));
    draw_two_colored_hud_digits_to_ot(-50, -160, cell->dice, ot, 1);
    draw_two_colored_hud_digits_to_ot(50, -160, board_squares[d->row][d->column].dice, ot, 1);
    draw_two_colored_hud_digits_to_ot(100, -160, d->state, ot, 2);
    draw_two_colored_hud_digits_to_ot(150, -160, base[cell->dice].state, ot, 2);
    draw_four_hud_digits_to_ot(-300, -130, cell->value, ot, 3);
    draw_four_hud_digits_to_ot(0, -130, base[0].coordinate.coord.t[2], ot, 3);
    draw_four_hud_digits_to_ot(100, -130, p[0].coordinate.coord.t[2], ot, 3);
    draw_four_hud_digits_to_ot(200, -130, p[1].coordinate.coord.t[2], ot, 3);
}

/* Wait for a face-button choice on controller zero, using the number of polling frames to seed the random generator. */
int wait_for_demo_face_button_selection(void)
{
    int seed=0;
    ((void (*)(int))cd_mute)(0);VSync(0);ResetGraph(0);
    ((void (*)(int, int))play_demo_sound_effect)(2,ginfo.sound_volume);
    for(;;) {
        poll_demo_pads();srand(seed++);
        if(demo_player_pad_just_pressed(0,0x10))return 0;
        if(demo_player_pad_just_pressed(0,0x40))return 1;
        if(demo_player_pad_just_pressed(0,0x20))return 2;
        if(demo_player_pad_just_pressed(0,0x80))return 3;
        VSync(0);
    }
}

SVECTOR world_angles;
struct PLAYER_CONFIG *player_config;

/* Cycle through dice models 5, 7 and 8 in the requested direction and refresh every configured die. */
void cycle_demo_dice_model(int step)
{
    int i;
    player_config->model+=step;
    if(player_config->model>8)player_config->model=5;
    if(player_config->model<5)player_config->model=8;
    if(player_config->model==6) {
        if(step>0)player_config->model=7;
        else player_config->model=5;
    }
    for(i=0;i<player_config->object_count;i++) {
        demo_dice_pool[i].model_index=player_config->model;
        link_pool_die_model(i);
    }
    demo_init_player_die_displays();
}

/* Advance sinking and falling dice and process player removal or toggle input during the extra replay step. */
static void update_demo_dice_transitions_and_player_toggles(void)
{
    int i;
    for(i=0;i<player_config->object_count;i++) {
        if(demo_dice_pool[i].state==DIE_STATE_SINKING)update_sinking_die_countdown(i);
        else if(demo_dice_pool[i].state==DIE_STATE_FALLING)update_falling_die_animation(i);
    }
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active<=0)update_demo_player_removal_animation(i);
        else handle_demo_player_toggle_input_and_sound(i);
    }
}

/* Check both players' scores and combined counts for progression. Level advancement stops at 99 and game kind zero cycles through 20 board themes. */
static void update_demo_high_score_level_and_theme(void)
{
    int n;
    if(player_config->kind!=2) {
        if(players[0].score>ginfo.high)ginfo.high=players[0].score;
        if(players[1].score>ginfo.high)ginfo.high=players[1].score;
    }
    if(player_config->kind!=1 && ginfo.level) {
        n=ginfo.level/10*5;
        if(players[0].mode_counters[0]-players[0].mode_counters[1]+(players[1].mode_counters[0]-players[1].mode_counters[1]) >= n*(n+26)+(ginfo.level-n*2)*(n+15) && ginfo.level!=99) {
            show_level_up_popup(++ginfo.level);
            if(player_config->kind==0) {
                if((unsigned int)mode_configs[0].theme<19)mode_configs[0].theme++;
                else mode_configs[0].theme=0;
                demo_init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
                demo_initialize_board_wall_geometry();
            }
        }
    }
}

int ot_first=0;
int ot_limit=0;
int game_menu_active=JOIN_NEW_MATCH;
unsigned char system_request=0;
unsigned char active_player=0;
unsigned char previous_active_player=255;
int saved_speed=50;

/* Run the selected replay loop: 0 tracks score and level, 1 initializes two players, 2 uses five-player double stepping, and 3 runs resource selection. */
void run_demo_mode(int mode)
{
    int result=0,buffer,transition,i;
    GsOT *ot;
    saved_speed=display_state.speed;
    for(;;) {
        if(mode==GAME_MODE_WARS)display_state.speed=saved_speed;
        else if(mode==GAME_MODE_PUZZLE)display_state.speed=saved_speed-4;
        display_state.speed=display_state.speed<50?50:(display_state.speed>198?198:display_state.speed);
        demo_init_game_round(mode);
        if(mode==GAME_MODE_TRIAL) {
            GsSetWorkBase(demo_packets[buffer]);
            ginfo.stage=1;
            player_config->kind=1;
            demo_init_game_round(0);
            ginfo.stage--;
        }
        if(mode==GAME_MODE_PUZZLE && !run_resource_selection_for_mode())break;
        if(mode==GAME_MODE_BATTLE)players[0].cpu=players[1].cpu=0;
        if(mode==GAME_MODE_WARS) {
            players[0].cpu=players[1].cpu=players[2].cpu=players[3].cpu=0;
            players[4].cpu=0;
            for(i=0;i<player_config->player_count;i++)players[i].object.attribute=64;
            player_config->model=7;
            for(i=0;i<player_config->object_count;i++) {
                demo_dice_pool[i].model_index=player_config->model;
                link_pool_die_model(i);
            }
            demo_init_player_die_displays();
            player_config->mode=3;
        }
        cd_play(ginfo.cd_status);
        demo_begin_replay();
        if(mode==GAME_MODE_TRIAL && player_config->kind==2)announce_exhibition(0);
        system_request=0;
        if(mode==GAME_MODE_WARS)GsSwapDispBuff();
        buffer=GsGetActiveBuff();
        demo_project_board_cells();
        if(mode==GAME_MODE_BATTLE || mode==GAME_MODE_WARS) {
            transition=1;
            play_demo_sound_effect(1);
            if(mode==GAME_MODE_BATTLE) {
                if(!players[0].cpu)set_player_animation(0,16,30);
                if(!players[1].cpu)set_player_animation(1,16,30);
            }
        } else transition=ginfo.active_players!=1;
        while(poll_demo_pads()) {
            result=player_config->update();
            if(result)break;
#if DD_FACE_BUTTON_SKIP
            if(demo_player_pad_just_pressed(0,PADstart)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(demo_player_pad_just_pressed(0,PADRup)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(demo_player_pad_just_pressed(0,PADRdown)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(demo_player_pad_just_pressed(0,PADRleft)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(demo_player_pad_just_pressed(0,PADRright)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(demo_player_pad_just_pressed(0,PADLright)) {play_demo_sound_effect(32);exit_demo_mode(1);}
#else
            /* Start returns to the title. Right independently skips to the next movie. */
            if(demo_player_pad_just_pressed(0,PADstart)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            if(demo_player_pad_just_pressed(0,PADLright)) {play_demo_sound_effect(32);exit_demo_mode(1);}
#endif
            if(demo_player_pad_just_released(active_player,256)) {
                if(mode==GAME_MODE_TRIAL) {system_request=3;break;}
                if(mode==GAME_MODE_PUZZLE) {ginfo.frame=1;break;}
            }
            if(system_request>=3)break;
            switch(mode) {
            case GAME_MODE_BATTLE:case GAME_MODE_WARS:break;
            case GAME_MODE_TRIAL:update_demo_high_score_level_and_theme();break;
            case GAME_MODE_PUZZLE:if(run_demo_stage_preview_frame())continue;break;
            }
            if(!demo_step_replay()) {result=1;break;}
            if(mode==GAME_MODE_WARS)buffer=!buffer;
            else buffer=GsGetActiveBuff();
            GsSetWorkBase(demo_packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            update_demo_players_motion_and_animation();
            demo_update_dice_by_state();
            if(mode==GAME_MODE_WARS) {
                VSync(0);ResetGraph(1);GsSwapDispBuff();
                GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
                if(player_config->mode==0)ginfo.frame++;
                else if(--ginfo.frame==0)break;
                if(!poll_demo_pads_preserving_automated_input_and_motion_flags())break;
                if(demo_any_player_pad_just_pressed(0x800))demo_clear_all_players_pad_bits(0x800);
                update_demo_dice_transitions_and_player_toggles();
                if(!demo_step_replay()) {result=1;break;}
            }
            if(transition)sort_visible_player_models(&ordering_tables[buffer]);
            else sort_demo_players_with_stationary_die_depth(&ordering_tables[buffer],buffer);
            ot=&ordering_tables[buffer];
            sort_demo_dice_by_cached_depth(ot);
            if(mode!=GAME_MODE_WARS)demo_draw_player_die_displays(buffer);
            sort_all_board_cells(ot);demo_draw_cached_board_walls(ot);
            player_config->draw_overlay(ot);player_config->draw(ot);
            ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
            ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
            if(transition)compact_ordering_table_range(buffer);
            else GsCutOt(ot,&sub_tables[buffer]);
            VSync(0);ResetGraph(1);GsSwapDispBuff();
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if(player_config->mode==0)ginfo.frame++;
            else {
                ginfo.frame--;
                if(ginfo.frame<=1200) {
                    if(ginfo.frame==0) {
                        cd_mute();ginfo.cd_volume=display_state.bgm_volume;
                        cd_set_vol(ginfo.cd_volume);break;
                    }
                    if(ginfo.frame<=600 && ginfo.frame%60==0)play_demo_sound_effect(21);
                    if(ginfo.frame%50==0) {
                        ginfo.cd_volume=display_state.bgm_volume*ginfo.frame/1200;
                        cd_set_vol(ginfo.cd_volume);
                    }
                }
            }
            if(ginfo.mode==GAME_MODE_TRIAL && player_config->kind==1 && ginfo.frame==1800 && ginfo.cd_status==6)cd_play(7);
        }
        stop_all_demo_spu_voices();restore_first_mime_model_vertices();
        if(mode==GAME_MODE_WARS)display_state.speed=saved_speed;
        if(demo_player_input_has_all_buttons(0,0x900))break;
        if(system_request==4) {system_request=0;break;}
        if((result || ginfo.frame==0) && !exit_demo_mode(1))break;
    }
    if(mode==GAME_MODE_PUZZLE)display_state.speed=saved_speed;
}
