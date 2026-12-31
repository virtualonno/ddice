/* Shared game loop and startup. Timed warnings and the final twenty-second
 * fade count video frames; the volume step itself stays at 50 frames. */
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/card.h"
#include "dd/sound.h"
#include "dd/demo.h"
#include "dd/board.h"
#include <sys/types.h>
#include <libapi.h>
#include <sys/file.h>


GsF_LIGHT resource_lights[3];
PACKET packets[2][120000];
GsOT_TAG ordering_tags[2][1024];
struct DISPLAY_STATE display_state;
int health_pending[5];
GsCOORDINATE2 resource_world;

/* Draw player and die positions, cell references, states and depth values into the selected ordering table. */
void draw_player_and_die_debug_hud(int buffer)
{
    struct PLAYER_STATE *p=players;
    GsOT *ot=&ordering_tables[buffer];
    int x=p[0].column, y=p[0].row, n=p[0].ridden_die_index;
    struct DICE_MODEL *base;
    struct DICE_MODEL *d;
    struct CELL *grid;
    struct CELL *cell;
    draw_colored_hud_digit_pair_to_ot(-300,-160,x,ot,0);
    draw_colored_hud_digit_pair_to_ot(-250,-160,y,ot,0);
    base=dice_pool;
    d=&base[n];
    draw_colored_hud_digit_pair_to_ot(-200,-160,d->column,ot,0);
    draw_colored_hud_digit_pair_to_ot(-150,-160,d->row,ot,0);
    draw_colored_hud_digit_pair_to_ot(-100,-160,n,ot,1);
    grid=(struct CELL *)board_squares;
    cell=(struct CELL *)((char *)grid+(x*sizeof(struct CELL)+y*sizeof(board_squares[0])));
    draw_colored_hud_digit_pair_to_ot(-50,-160,cell->dice,ot,1);
    draw_colored_hud_digit_pair_to_ot(50,-160,board_squares[d->row][d->column].dice,ot,1);
    draw_colored_hud_digit_pair_to_ot(100,-160,d->state,ot,2);
    draw_colored_hud_digit_pair_to_ot(150,-160,base[cell->dice].state,ot,2);
    draw_four_hud_digits_to_ot(-300,-130,cell->value,ot,3);
    draw_four_hud_digits_to_ot(0,-130,base[0].coordinate.coord.t[2],ot,3);
    draw_four_hud_digits_to_ot(100,-130,p[0].coordinate.coord.t[2],ot,3);
    draw_four_hud_digits_to_ot(200,-130,p[1].coordinate.coord.t[2],ot,3);
}

/* Reseed the random generator each waiting frame and return the first player's face-button choice as 0-3. */
int wait_for_face_button_and_seed_rng(void)
{
    int seed=0;
    ((void (*)(int))cd_mute)(0);VSync(0);ResetGraph(0);
    ((void (*)(int, int))play_demo_sound_effect)(2,ginfo.sound_volume);
    for(;;) {
        poll_game_continue();srand(seed++);
        if(player_pad_just_pressed(0,DD_PAD_ALT))return 0;
        if(player_pad_just_pressed(0,DD_PAD_CANCEL))return 1;
        if(player_pad_just_pressed(0,DD_PAD_CONFIRM))return 2;
        if(player_pad_just_pressed(0,DD_PAD_AUX))return 3;
        VSync(0);
    }
}
void cycle_board_dice_model(int step)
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
        dice_pool[i].model_index=player_config->model;
        link_pool_die_model(i);
    }
    init_player_die_displays();
}
void update_sinking_and_falling_dice_and_player_animations(void)
{
    int i;
    for(i=0;i<player_config->object_count;i++) {
        if(dice_pool[i].state==DIE_STATE_SINKING)update_sinking_die(i);
        else if(dice_pool[i].state==DIE_STATE_FALLING)update_falling_die(i);
    }
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active<=0)update_player_removal_animation(i);
        else {
            toggle_player_flag_on_confirm_with_sound(i);
            if(ginfo.frame%player_config->player_count==i)rebuild_actor_mime_vertices(i+player_config->offset);
            apply_rotation_to_coordinate(&players[i].rotation,&players[i].coordinate);
        }
    }
}
/* Check both scores and advance at most one level per frame, refreshing the board theme on advancement. */
void update_high_score_and_level_progress(void)
{
    int n;
    if(player_config->kind!=2) {
        if(players[0].score>ginfo.high)ginfo.high=players[0].score;
        if(players[1].score>ginfo.high)ginfo.high=players[1].score;
    }
    if(frame_accumulator>32)player_config->theme=rand()%9;
    if(player_config->kind!=1 && ginfo.level) {
        n=ginfo.level/10*5;
        if(players[0].mode_counters[0]-players[0].mode_counters[1]+(players[1].mode_counters[0]-players[1].mode_counters[1]) >= n*(n+26)+(ginfo.level-n*2)*(n+15) && ginfo.level!=99) {
            show_level_up_popup(++ginfo.level);
            if(player_config->kind==0) {
                mode_configs[0].theme=ginfo.level%20;
                init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
            } else {
                player_config->theme=rand()%18+1;
                init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
            }
            initialize_board_wall_geometry();
        }
    }
}
/* Present up to 45 introductory board frames while advancing the mode's count-up or countdown clock. */
void run_board_intro_frames(void)
{
    int i,buffer;
    GsOT *ot;
    for(i=0;i<45;i++) {
        if(!poll_game_continue())break;
        clear_player_pad_bits(0,0xf000);clear_player_pad_bits(1,0xf000);
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot=&ordering_tables[buffer];
        GsClearOt(0,0,ot);
        update_all_player_actions();sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);draw_player_die_displays(buffer);
        sort_all_board_cells(ot);draw_cached_board_walls(ot);
        player_config->draw_overlay(ot);player_config->draw(ot);
        ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
        ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
        compact_ordering_table_range(buffer);VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,ot);GsDrawOt(ot);
        if(player_config->mode==0)ginfo.frame++;
        else ginfo.frame--;
    }
}


#if DD_PAL_ATTRACT
#endif

static __inline__ int get_active_player_index(void){return active_player;}
/* Run successive rounds until the mode exits. Mode 0 tracks level progress, modes 1 and 2 use board AI outside replay, and mode 3 applies a temporary speed adjustment. */
void run_game_mode_rounds(int mode)
{
#if DD_PAL_ATTRACT
    int result=0,buffer,transition,cut,i;
#else
    int result=0,paused,buffer,transition,cut;
#endif
    GsOT *ot;
    saved_speed=display_state.speed;
    for(;;) {
        if(mode==2)display_state.speed=saved_speed;
        else if(mode==3)display_state.speed=saved_speed-4;
        ((void (*)(int, int))demo_init_game_round)(mode,display_state.speed=display_state.speed<MIN_SPEED?MIN_SPEED:(display_state.speed>MAX_SPEED?MAX_SPEED:display_state.speed));
        frame_accumulator=0;
#if DD_PAL_ATTRACT
        if(mode==0) {
            GsSetWorkBase(packets[buffer]);
            ginfo.stage=1;
            player_config->kind=1;
            demo_init_game_round(0);
            ginfo.stage--;
        }
        if(mode==3 && !run_game_mode_setup())break;
        if(mode==1)players[0].cpu=players[1].cpu=0;
        if(mode==2) {
            players[0].cpu=players[1].cpu=players[2].cpu=players[3].cpu=0;
            players[4].cpu=0;
            for(i=0;i<player_config->player_count;i++)players[i].object.attribute=64;
            player_config->model=5;
            for(i=0;i<player_config->object_count;i++) {
                dice_pool[i].model_index=player_config->model;
                link_pool_die_model(i);
            }
            init_player_die_displays();
            player_config->mode=5;
        }
        cd_play(ginfo.cd_status);
        demo_begin_replay();
        if(mode==0 && player_config->kind==2)show_exhibition_popup_with_sounds(0);
        system_request=0;
        if(mode==2)GsSwapDispBuff();
        buffer=GsGetActiveBuff();
        project_board_cells();
        if(mode==1 || mode==2) {
            transition=0;cut=0;
            play_demo_sound_effect(1);
            if(mode==1) {
                set_player_animation(0,16,30);set_player_animation(1,16,30);
                run_board_intro_frames();
                if(first_player_holds_start_select())break;
            }
        } else {
            if(ginfo.active_players==1) {cut=1;transition=1;} else {cut=0;transition=0;}
        }
#else
        if(!run_game_mode_setup())break;
        if(mode==0) {
            if(player_config->kind==1)play_demo_sound_effect(1);
            else show_level_up_popup(ginfo.level);
            if(player_config->kind==2)show_exhibition_popup_with_sounds(0);
        }
        system_request=0;
        paused=0;
        if(mode==2)GsSwapDispBuff();
        buffer=GsGetActiveBuff();
        project_board_cells();
        if(mode==1 || mode==2) {
            transition=0;cut=0;
            play_demo_sound_effect(1);
            if(mode==1) {
                set_player_animation(0,16,30);set_player_animation(1,16,30);
                run_board_intro_frames();
                if(first_player_holds_start_select())break;
            }
        } else {
            if(ginfo.active_players==1) {cut=1;transition=1;} else {cut=0;transition=0;}
            play_demo_sound_effect(2);
        }
#endif
        while(poll_game_continue()) {
            result=player_config->update();
            if(result)break;
#if DD_PAL_ATTRACT
            if(player_pad_just_pressed(0,PADstart)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(player_pad_just_pressed(0,PADRup)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(player_pad_just_pressed(0,PADRdown)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(player_pad_just_pressed(0,PADRleft)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(player_pad_just_pressed(0,PADRright)) {play_demo_sound_effect(33);exit_demo_mode(0);}
            else if(player_pad_just_pressed(0,PADLright)) {play_demo_sound_effect(32);exit_demo_mode(1);}
            if(player_pad_just_released(get_active_player_index(),256)) {
                if(mode==0) {ginfo.frame=1;system_request=3;break;}
                if(mode==3) {ginfo.frame=1;break;}
            }
            if(system_request>=3)break;
            switch(mode) {
            case 1:case 2:break;
            case 0:update_high_score_and_level_progress();break;
            case 3:if(handle_puzzle_stage_selection_and_camera_rotation())continue;break;
            }
            if(!demo_step_replay()) {result=1;break;}
#else
            paused=update_and_draw_pause_menu(paused);
            if(paused)continue;
            if(player_pad_just_released(get_active_player_index(),256)) {
                if(mode==0) {ginfo.frame=1;system_request=3;break;}
                if(mode==3) {ginfo.frame=1;break;}
            }
            if(system_request>=3)break;
            if(mode==0) {
                if(players[0].active==0 && player_pad_just_pressed(0,0x800) && player_config->kind==0) {
                    show_exhibition_popup_with_sounds(0);reenter_player_on_available_die(0);cut=0;transition=0;
                }
                if(players[1].active==0 && player_pad_just_pressed(1,0x800) && player_config->kind==0) {
                    show_exhibition_popup_with_sounds(0);reenter_player_on_available_die(1);cut=0;transition=0;
                }
            }
            switch(mode) {
            case 1:case 2:update_board_ai();break;
            case 0:update_high_score_and_level_progress();break;
            case 3:if(handle_puzzle_stage_selection_and_camera_rotation())continue;break;
            }
#endif
            if(mode==2)buffer=!buffer;
            else buffer=GsGetActiveBuff();
            GsSetWorkBase(packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            update_all_player_actions();
            frame_accumulator=update_dice_by_state();
            if(mode==2) {
                VSync(0);ResetGraph(1);GsSwapDispBuff();
                GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
                if(player_config->mode==0)ginfo.frame++;
                else if(--ginfo.frame==0)break;
                if(!poll_game_continue_preserving_player_input())break;
                if(any_player_pad_just_pressed(0x800))clear_all_players_pad_bits(0x800);
                update_sinking_and_falling_dice_and_player_animations();
#if DD_PAL_ATTRACT
                if(!demo_step_replay()) {result=1;break;}
#endif
            }
            if(transition)sort_player_models_with_die_depth(&ordering_tables[buffer],buffer);
            else sort_visible_player_models(&ordering_tables[buffer]);
            ot=&ordering_tables[buffer];
            render_board_dice_and_player_highlights(ot);
            if(mode!=2)draw_player_die_displays(buffer);
            sort_all_board_cells(ot);draw_cached_board_walls(ot);
            player_config->draw_overlay(ot);player_config->draw(ot);
            ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
            ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
            if(cut)GsCutOt(ot,&sub_tables[buffer]);
            else compact_ordering_table_range(buffer);
            VSync(0);ResetGraph(1);GsSwapDispBuff();
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if(player_config->mode==0)ginfo.frame++;
            else {
                ginfo.frame--;
                if(ginfo.frame<=(20 * FRAMES_PER_SECOND)) {
                    if(ginfo.frame==0) {
                        cd_mute();ginfo.cd_volume=display_state.bgm_volume;
                        cd_set_vol(ginfo.cd_volume);break;
                    }
                    if(ginfo.frame<=10 * FRAMES_PER_SECOND && ginfo.frame%FRAMES_PER_SECOND==0)play_demo_sound_effect(21);
                    if(ginfo.frame%50==0) {
                        ginfo.cd_volume=display_state.bgm_volume*ginfo.frame/(20 * FRAMES_PER_SECOND);
                        cd_set_vol(ginfo.cd_volume);
                    }
                }
            }
            if(ginfo.mode==GAME_MODE_TRIAL && player_config->kind==1 && ginfo.frame==30 * FRAMES_PER_SECOND && ginfo.cd_status==6)cd_play(7);
        }
        stop_all_spu_voices();restore_first_mime_model_vertices();
        if(mode==2)display_state.speed=saved_speed;
        if(player_input_has_all_buttons(0,0x900))break;
        if(system_request==4) {system_request=0;break;}
#if DD_PAL_ATTRACT
        if((result || ginfo.frame==0) && !exit_demo_mode(1))break;
#else
        if((result || ginfo.frame==0) && !dispatch_game_mode_results())break;
#endif
    }
#if DD_PAL_ATTRACT
    if(mode==3)display_state.speed=saved_speed;
#else
    if(mode==3)display_state.speed=saved_speed;
    else if(mode!=0)return;
    {
        buffer=GsGetActiveBuff();GsSetWorkBase(packets[buffer]);
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsDrawOt(&ordering_tables[buffer]);
        refresh_persistent_data_and_gallery_unlocks();
        if(!player_input_has_all_buttons(0,0x900))run_card_save_dialog();
    }
#endif
}


/* Create and close the simulator test file; halt if it cannot be opened. */
void create_simulator_test_file(void)
{
    char message[] = "This is XI";
    int fd;
    fd = open("sim:\\PSY\\C\\TEST.TXT", O_CREAT);
    if (fd == -1) for (;;) {}
    close(fd);
}

/* Also retained as the fallback when the movie fails to start. */
static inline void run_game(void)
{
    int mode;
    while (update_card_autoload() == 1) VSync(0);
    refresh_persistent_data_and_gallery_unlocks();
    for (;;) {
        mode = run_title_menu();
        demo_select_mode_and_init_scene(mode);
        run_game_mode_rounds(mode);
    }
}
