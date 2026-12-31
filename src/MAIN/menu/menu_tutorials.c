/* Interactive tutorial controller and lesson sequence playback. */
#include <sys/types.h>
#include <libetc.h>
#include <stdlib.h>
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/demo.h"


/* Run the selected lesson: 1 controls, 2 scoring, 3 floor movement, 4 chains, 5 Happy One. Map an interrupted lesson to menu result 2. */
int run_selected_manual_tutorial(int menu)
{
    int result = LESSON_CONTINUE;
    demo_select_mode_and_init_scene(0);
    set_effect_fade_direction(1);
    player_config->mode = 0;
    demo_init_game_round(0);
    switch (menu) {
    case LESSON_CONTROLS: result = run_manual_controls_tutorial(); break;
    case LESSON_SCORE: result = run_manual_scoring_tutorial(); break;
    case LESSON_FLOOR: result = run_manual_floor_tutorial(); break;
    case LESSON_CHAIN: result = run_manual_chain_tutorial(); break;
    case LESSON_HAPPY_ONE: result = run_manual_happy_one_tutorial(); break;
    }
    if (result == LESSON_INTERRUPTED) return 2;
    return result;
}

/* Demonstrate movement and die rolling, then allow practice until the player confirms or exits. */
int run_manual_controls_tutorial(void)
{
    short sequence[] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        3, 3, 1, 1, 4, 4, 2, 2, 3, 3, 3, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 3, 3,
        3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        3, 3, 3, 1, 1, 1, 2, 2, 2, 4, 4, 4,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 3, 3, 3, 1, 1, 1, 2, 2, 2, 4, 4,
        4, 0, 0, 0, -1,
    };
    short dice[6][3] = {{3,3,1420},{3,2,6530},{3,0,5640},{2,2,5130},{3,1,4620},{5,3,3260}};
#if DD_HAS_KANJI_KROM
    char labels[5][DD_TUTORIAL_MSG_LEN] = {
        /* キャラクタは方向キーで操作します */
        "\x83\x4c\x83\x83\x83\x89\x83\x4e\x83\x5e\x82\xcd\x95\xfb\x8c\xfc"
        "\x83\x4c\x81\x5b\x82\xc5\x91\x80\x8d\xec\x82\xb5\x82\xdc\x82\xb7",
        /* 方向キーの上が画面右奥に　　　　対応しています */
        "\x95\xfb\x8c\xfc\x83\x4c\x81\x5b\x82\xcc\x8f\xe3\x82\xaa\x89\xe6"
        "\x96\xca\x89\x45\x89\x9c\x82\xc9\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x91\xce\x89\x9e\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7",
        /* ダイスの上にいるときは、　　　　ダイスを玉乗りのように転がし、 */
        "\x83\x5f\x83\x43\x83\x58\x82\xcc\x8f\xe3\x82\xc9\x82\xa2\x82\xe9"
        "\x82\xc6\x82\xab\x82\xcd\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x83\x5f\x83\x43\x83\x58\x82\xf0\x8b\xca\x8f\xe6\x82\xe8\x82\xcc"
        "\x82\xe6\x82\xa4\x82\xc9\x93\x5d\x82\xaa\x82\xb5\x81\x41",
        /* 行き先にダイスがあると、　　　　ダイスの上を移動します */
        "\x8d\x73\x82\xab\x90\xe6\x82\xc9\x83\x5f\x83\x43\x83\x58\x82\xaa"
        "\x82\xa0\x82\xe9\x82\xc6\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x83\x5f\x83\x43\x83\x58\x82\xcc\x8f\xe3\x82\xf0\x88\xda\x93\xae"
        "\x82\xb5\x82\xdc\x82\xb7",
        /* 自分で操作してみてください　　　（○ボタンで次の説明に進みます） */
        "\x8e\xa9\x95\xaa\x82\xc5\x91\x80\x8d\xec\x82\xb5\x82\xc4\x82\xdd"
        "\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x40\x81\x40\x81\x40"
        "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8e\x9f\x82\xcc"
        "\x90\xe0\x96\xbe\x82\xc9\x90\x69\x82\xdd\x82\xdc\x82\xb7\x81\x6a",
    };
#else
    char labels[5][DD_TUTORIAL_MSG_LEN] = {
        "000","001","002","003","004"
    };
#endif
    int added = 0, position = 0, frame = 0, stopped = 0, result = LESSON_CONTINUE, buffer;
    GsOT *ot;
    player_config->theme = 0;
    init_board_geometry_and_theme(mode_configs[0].width, mode_configs[0].depth);
    initialize_board_wall_geometry();
    initialize_manual_demo_scene(0,3,3);
    for (;;) {
        if (!poll_game_continue()) { result = LESSON_INTERRUPTED; break; }
        if (player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame >= 3) {
            play_demo_sound_effect(34); result = frame; VSync(0); break;
        }
        if (player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && stopped == 1) {
            play_demo_sound_effect(33); VSync(0); break;
        }
        if (frame == DD_CUE(2400)) stopped = 1;
        else if (frame == DD_CUE(50)) set_player_animation(active_player,16,45);
        else if (frame == DD_CUE(800)) set_player_animation(active_player,10,20);
        else if (frame == DD_CUE(1200)) set_player_animation(active_player,6,15);
        else if (frame == DD_CUE(1800)) set_player_animation(active_player,7,60);
        else if (frame == DD_CUE(2399)) set_player_animation(active_player,12,15);
        if (stopped == 0) position = advance_demo_input_script(active_player, sequence, position, DD_CUE(24));
        if (DD_HAS_KANJI_KROM && frame == 0) players[active_player].history[0] = 0x6000;
        if (frame >= DD_CUE(250) && frame <= DD_CUE(260)) players[active_player].history[0] = 8;
        clear_player_pad_bits(0,DD_PAD_CONFIRM); clear_player_pad_bits(1,DD_PAD_CONFIRM);
        update_all_player_actions();
        if (frame == DD_CUE(1200) || frame == DD_CUE(1800) || frame == DD_CUE(1820) ||
            frame == DD_CUE(1840) || frame == DD_CUE(1860) || frame == DD_CUE(1880)) {
            place_die_with_orientation(added, dice[added][0], dice[added][1], dice[added][2]);
            added++;
        }
        update_demo_dice_motion();
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot = &ordering_tables[buffer];
        GsClearOt(0,0,ot);
        sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);sort_all_board_cells(ot);draw_cached_board_walls(ot);
        if (frame < DD_CUE(300)) draw_flashing_direction_highlights(-240,-100,0x1000,2,ot,frame,active_player);
        draw_upper_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x1000,ot,active_player);
        draw_lower_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x4000,ot,active_player);
        draw_left_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x8000,ot,active_player);
        draw_right_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x2000,ot,active_player);
        if (frame % DD_CUE(600) == 0) {
            load_help_message(labels[frame/DD_CUE(600)],0);
            if (stopped) frame++;
        }
        draw_manual_message_panel(MENU_CAPTION(25, " 1 OPERATION"),&ordering_tables[buffer],HELP_PANEL_TOP);
        if (stopped) {
            draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        } else {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        }
        if (frame > DD_CUE(800) && frame < DD_CUE(1100)) draw_menu_direction_indicator(-200,-160,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        ginfo.frame++;
        if (!stopped) frame++;
    }
    stop_all_spu_voices();
    switch(result) {
    default: if(result>=DD_CUE(2400))return -1;else return 1;
    case LESSON_INTERRUPTED: return -2;
    case LESSON_CONTINUE: return 0;
    }
}

/* Demonstrate matching and scoring with threes and fives, then let the player practice connecting sixes. */
int run_manual_scoring_tutorial(void)
{
    short sequence[151] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2,
        2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 4, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 1, 4, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, -1,
    };
    short dice[18][3] = {{3,3,1350},{5,0,3120},{4,0,3650},{3,3,5130},{6,5,3120},{6,4,3650},{6,2,3260},{3,3,5130},{3,0,5130},{3,1,5360},{4,0,5640},{4,1,5410},{4,3,4560},{3,1,6450},{3,2,6320},{2,3,6240},{2,1,6530},{2,2,6450}};
#if DD_HAS_KANJI_KROM
    char labels[7][DD_TUTORIAL_MSG_LEN] = {
        /* ダイスは同じ目を縦横に目の数以上つなげると消えます */
        "\x83\x5f\x83\x43\x83\x58\x82\xcd\x93\xaf\x82\xb6\x96\xda\x82\xf0"
        "\x8f\x63\x89\xa1\x82\xc9\x96\xda\x82\xcc\x90\x94\x88\xc8\x8f\xe3"
        "\x82\xc2\x82\xc8\x82\xb0\x82\xe9\x82\xc6\x8f\xc1\x82\xa6\x82\xdc"
        "\x82\xb7",
        /* ３の目のダイスなら３つ以上　　　つなげれば消せます */
        "\x82\x52\x82\xcc\x96\xda\x82\xcc\x83\x5f\x83\x43\x83\x58\x82\xc8"
        "\x82\xe7\x82\x52\x82\xc2\x88\xc8\x8f\xe3\x81\x40\x81\x40\x81\x40"
        "\x82\xc2\x82\xc8\x82\xb0\x82\xea\x82\xce\x8f\xc1\x82\xb9\x82\xdc"
        "\x82\xb7",
        /* この時（目の数）×（つなげた数）がスコアに足されます */
        "\x82\xb1\x82\xcc\x8e\x9e\x81\x69\x96\xda\x82\xcc\x90\x94\x81\x6a"
        "\x81\x7e\x81\x69\x82\xc2\x82\xc8\x82\xb0\x82\xbd\x90\x94\x81\x6a"
        "\x82\xaa\x83\x58\x83\x52\x83\x41\x82\xc9\x91\xab\x82\xb3\x82\xea"
        "\x82\xdc\x82\xb7",
        /* この時（目の数）×（つなげた数）がスコアに足されます */
        "\x82\xb1\x82\xcc\x8e\x9e\x81\x69\x96\xda\x82\xcc\x90\x94\x81\x6a"
        "\x81\x7e\x81\x69\x82\xc2\x82\xc8\x82\xb0\x82\xbd\x90\x94\x81\x6a"
        "\x82\xaa\x83\x58\x83\x52\x83\x41\x82\xc9\x91\xab\x82\xb3\x82\xea"
        "\x82\xdc\x82\xb7",
        /* 今度は５をつなげてみます */
        "\x8d\xa1\x93\x78\x82\xcd\x82\x54\x82\xf0\x82\xc2\x82\xc8\x82\xb0"
        "\x82\xc4\x82\xdd\x82\xdc\x82\xb7",
        /* ５の目が５つなので、　　　　　　５×５＝２５点入ります */
        "\x82\x54\x82\xcc\x96\xda\x82\xaa\x82\x54\x82\xc2\x82\xc8\x82\xcc"
        "\x82\xc5\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x82\x54\x81\x7e\x82\x54\x81\x81\x82\x51\x82\x54\x93\x5f\x93\xfc"
        "\x82\xe8\x82\xdc\x82\xb7",
        /* では、６をつなげてみてください　（○ボタンで次の説明に進みます） */
        "\x82\xc5\x82\xcd\x81\x41\x82\x55\x82\xf0\x82\xc2\x82\xc8\x82\xb0"
        "\x82\xc4\x82\xdd\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x40"
        "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8e\x9f\x82\xcc"
        "\x90\xe0\x96\xbe\x82\xc9\x90\x69\x82\xdd\x82\xdc\x82\xb7\x81\x6a",
    };
#else
    char labels[7][DD_TUTORIAL_MSG_LEN] = {
        "005","006","007","007","008","009","010"
    };
#endif
    int added = 0, position = 0, frame = 0, stopped = 0, result = LESSON_CONTINUE, buffer;
    GsOT *ot;
    player_config->theme = 0;
    init_board_geometry_and_theme(mode_configs[0].width, mode_configs[0].depth);
    initialize_board_wall_geometry();
    initialize_manual_demo_scene(0,3,3);
    do {
        if (!poll_game_continue()) { result = LESSON_INTERRUPTED; break; }
        if (player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame >= 3) {
            play_demo_sound_effect(34); result = frame; VSync(0); break;
        }
        if (player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && stopped == 1) {
            play_demo_sound_effect(33); VSync(0); break;
        }
        if (frame == DD_CUE(3600)) stopped = 1;
        else if (frame == DD_CUE(100)) set_player_animation(active_player,8,100);
        else if (frame == DD_CUE(1000)) set_player_animation(active_player,20,400);
        else if (frame == DD_CUE(2000)) set_player_animation(active_player,21,120);
        else if (frame == DD_CUE(2900) || frame == DD_CUE(2950) || frame == DD_CUE(3000)) set_player_animation(active_player,6,20);
        if (stopped == 0) position = advance_demo_input_script(active_player, sequence, position, DD_CUE(24));
        clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
        if (frame == DD_CUE(100) || frame == DD_CUE(200) || frame == DD_CUE(300) ||
            frame == DD_CUE(1600) || frame == DD_CUE(1620) || frame == DD_CUE(1640) ||
            frame == DD_CUE(1660) || frame == DD_CUE(2600) || frame == DD_CUE(2620) ||
            frame == DD_CUE(2640) || frame == DD_CUE(2660) || frame == DD_CUE(2680) ||
            frame == DD_CUE(3400) || frame == DD_CUE(3410) || frame == DD_CUE(3420) ||
            frame == DD_CUE(3430) || frame == DD_CUE(3440) || frame == DD_CUE(3450)) {
            place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);added++;
        }
        update_demo_dice_motion();
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot = &ordering_tables[buffer];
        GsClearOt(0,0,ot);
        sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);sort_all_board_cells(ot);draw_cached_board_walls(ot);draw_active_player_score_hud(ot);player_config->draw(ot);
        draw_upper_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x1000,ot,active_player);
        draw_lower_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x4000,ot,active_player);
        draw_left_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x8000,ot,active_player);
        draw_right_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x2000,ot,active_player);
        if (frame % DD_CUE(600) == 0) {
            load_help_message(labels[frame/DD_CUE(600)],0);
            if (stopped) frame++;
        }
        draw_manual_message_panel(MENU_CAPTION(26, "  2 SCORE"),&ordering_tables[buffer],HELP_PANEL_TOP);
        if(stopped) {
            draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        } else {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        }
        if(frame>DD_CUE(1200) && frame<DD_CUE(1500))draw_menu_direction_indicator(-70,-130,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
        if(frame==DD_CUE(1700))players[0].score=0;
        if(frame>DD_CUE(2000) && frame<DD_CUE(2400))draw_menu_direction_indicator(-70,-130,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
        if(frame==DD_CUE(2700))players[0].score=0;
        if(frame>DD_CUE(3000) && frame<DD_CUE(3500))draw_menu_direction_indicator(-70,-130,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
        if(frame==DD_CUE(3500))players[0].score=0;
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        ginfo.frame++;
        if (!stopped) frame++;
    } while(result==LESSON_CONTINUE);
    stop_all_spu_voices();
    switch(result) {
    default: if(result>=DD_CUE(3600))return -1;else return 1;
    case LESSON_INTERRUPTED: return -2;
    case LESSON_CONTINUE: return 0;
    }
}

/* Demonstrate floor movement and recovery from sinking dice, pausing the simulation to highlight directions. */
int run_manual_floor_tutorial(void)
{
    short sequence[226] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0,
        0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2, 1, 0, 0,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 3, 4, 4, DD_FLOOR_SEQ_STEP, 1, 1, 1, 0,
        0, 1, 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 1, 2, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 1, 0, 0,
        0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3,
        3, 3, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, -1,
    };
    short dice[17][3] = {{0,1,1350},{1,2,2460},{2,1,5640},{3,2,3510},{3,3,3650},{4,2,2630},{5,1,4620},{6,1,4210},{6,2,4560},{2,1,3510},{3,4,3510},{4,4,3510},{4,2,1230},{2,3,2630},{5,1,1230},{6,2,2630},{5,3,6530}};
#if DD_HAS_KANJI_KROM
    char labels[10][DD_TUTORIAL_MSG_LEN] = {
        /* つながったダイスは　　　　　　　どんどん沈んでいくので、 */
        "\x82\xc2\x82\xc8\x82\xaa\x82\xc1\x82\xbd\x83\x5f\x83\x43\x83\x58"
        "\x82\xcd\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x82\xc7\x82\xf1\x82\xc7\x82\xf1\x92\xbe\x82\xf1\x82\xc5\x82\xa2"
        "\x82\xad\x82\xcc\x82\xc5\x81\x41",
        /* ちゃんと足場をとっておかないと　地上に落ちてしまいます */
        "\x82\xbf\x82\xe1\x82\xf1\x82\xc6\x91\xab\x8f\xea\x82\xf0\x82\xc6"
        "\x82\xc1\x82\xc4\x82\xa8\x82\xa9\x82\xc8\x82\xa2\x82\xc6\x81\x40"
        "\x92\x6e\x8f\xe3\x82\xc9\x97\x8e\x82\xbf\x82\xc4\x82\xb5\x82\xdc"
        "\x82\xa2\x82\xdc\x82\xb7",
        /* 地上でもダイスを押すことで　　　目をつなげることはできます */
        "\x92\x6e\x8f\xe3\x82\xc5\x82\xe0\x83\x5f\x83\x43\x83\x58\x82\xf0"
        "\x89\x9f\x82\xb7\x82\xb1\x82\xc6\x82\xc5\x81\x40\x81\x40\x81\x40"
        "\x96\xda\x82\xf0\x82\xc2\x82\xc8\x82\xb0\x82\xe9\x82\xb1\x82\xc6"
        "\x82\xcd\x82\xc5\x82\xab\x82\xdc\x82\xb7",
        /* でも難しいので、生えてくる　　　ダイスに乗って復活しましょう */
        "\x82\xc5\x82\xe0\x93\xef\x82\xb5\x82\xa2\x82\xcc\x82\xc5\x81\x41"
        "\x90\xb6\x82\xa6\x82\xc4\x82\xad\x82\xe9\x81\x40\x81\x40\x81\x40"
        "\x83\x5f\x83\x43\x83\x58\x82\xc9\x8f\xe6\x82\xc1\x82\xc4\x95\x9c"
        "\x8a\x88\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        /* 足場がなくなったとき　　　　　　方向キーを押し続ければ */
        "\x91\xab\x8f\xea\x82\xaa\x82\xc8\x82\xad\x82\xc8\x82\xc1\x82\xbd"
        "\x82\xc6\x82\xab\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x95\xfb\x8c\xfc\x83\x4c\x81\x5b\x82\xf0\x89\x9f\x82\xb5\x91\xb1"
        "\x82\xaf\x82\xea\x82\xce",
        /* 沈みかけのダイスから　　　　　　降りることができます */
        "\x92\xbe\x82\xdd\x82\xa9\x82\xaf\x82\xcc\x83\x5f\x83\x43\x83\x58"
        "\x82\xa9\x82\xe7\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x8d\x7e\x82\xe8\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab"
        "\x82\xdc\x82\xb7",
        /* まわりに足場がなかったら　　　　急いで降りて次の手を考えましょう */
        "\x82\xdc\x82\xed\x82\xe8\x82\xc9\x91\xab\x8f\xea\x82\xaa\x82\xc8"
        "\x82\xa9\x82\xc1\x82\xbd\x82\xe7\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x8b\x7d\x82\xa2\x82\xc5\x8d\x7e\x82\xe8\x82\xc4\x8e\x9f\x82\xcc"
        "\x8e\xe8\x82\xf0\x8d\x6c\x82\xa6\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        /* また、もし間違って　　　　　　　降りてしまったとしても */
        "\x82\xdc\x82\xbd\x81\x41\x82\xe0\x82\xb5\x8a\xd4\x88\xe1\x82\xc1"
        "\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x8d\x7e\x82\xe8\x82\xc4\x82\xb5\x82\xdc\x82\xc1\x82\xbd\x82\xc6"
        "\x82\xb5\x82\xc4\x82\xe0",
        /* あわてずにすぐにのぼれば　　　　このように復活できます */
        "\x82\xa0\x82\xed\x82\xc4\x82\xb8\x82\xc9\x82\xb7\x82\xae\x82\xc9"
        "\x82\xcc\x82\xda\x82\xea\x82\xce\x81\x40\x81\x40\x81\x40\x81\x40"
        "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x95\x9c\x8a\x88\x82\xc5"
        "\x82\xab\x82\xdc\x82\xb7",
        /* （○ボタンで次の説明に進みます） */
        "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8e\x9f\x82\xcc"
        "\x90\xe0\x96\xbe\x82\xc9\x90\x69\x82\xdd\x82\xdc\x82\xb7\x81\x6a",
    };
#else
    char labels[10][DD_TUTORIAL_MSG_LEN] = {
        "011","012","013","014","015","016","017","018","019","020"
    };
#endif
    int added = 0, position = 0, frame = 0, stopped = 0, result = LESSON_CONTINUE, buffer;
    GsOT *ot;
    player_config->theme = 0;
    init_board_geometry_and_theme(mode_configs[0].width, mode_configs[0].depth);
    initialize_board_wall_geometry();
    initialize_manual_demo_scene(0,0,1);
    do {
        if (!poll_game_continue()) { result = LESSON_INTERRUPTED; break; }
        if (player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame >= 3) {
            play_demo_sound_effect(34); result = frame; VSync(0); break;
        }
        if (player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && stopped == 1) {
            play_demo_sound_effect(33); VSync(0); break;
        }
        if (frame == DD_CUE(5400)) stopped = 1;
        else if (frame == DD_CUE(1800)) set_player_animation(active_player,4,60);
        else if (frame == DD_CUE(2300)) set_player_animation(active_player,11,100);
        else if (frame == DD_CUE(3800)) set_player_animation(active_player,8,30);
        else if (frame == DD_CUE(4000)) set_player_animation(active_player,9,30);
        else if (frame == DD_CUE(4200)) set_player_animation(active_player,10,30);
        else if (frame == DD_CUE(5000)) set_player_animation(active_player,20,400);
        if (stopped == 0) position = advance_demo_input_script(active_player, sequence, position, DD_CUE(24));
        if (frame == 0 || frame == DD_CUE(10) || frame == DD_CUE(20) ||
            frame == DD_CUE(30) || frame == DD_CUE(40) || frame == DD_CUE(50) ||
            frame == DD_CUE(60) || frame == DD_CUE(70) || frame == DD_CUE(80) ||
            frame == DD_CUE(1200) || frame == DD_CUE(1210) || frame == DD_CUE(1220) ||
            frame == DD_CUE(2000) || frame == DD_CUE(2400) || frame == DD_CUE(3560) ||
            frame == DD_CUE(3900) || frame == DD_CUE(4000)) {
            place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);added++;
        }
        if(frame==DD_CUE(20))players[active_player].history[0]=0x2000;
        if(frame==DD_CUE(2400)){struct PLAYER_STATE *p=&players[active_player];p->coordinate.coord.t[0]=4770;p->coordinate.coord.t[2]=2650;}
        if(frame==DD_CUE(4200)){struct PLAYER_STATE *p=&players[active_player];p->coordinate.coord.t[0]=5830;p->coordinate.coord.t[2]=1590;}
        if (DD_HAS_KANJI_KROM && frame > DD_CUE(1416) && frame < DD_CUE(1432)) players[active_player].history[0] = 0x8000;
        clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);
        if(frame<=DD_CUE(5400) && !(frame>DD_CUE(2820) && frame<DD_CUE(3020)) && !(frame>DD_CUE(3060) && frame<DD_CUE(3560))) {update_all_player_actions();update_demo_dice_motion();}
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot = &ordering_tables[buffer];
        GsClearOt(0,0,ot);
        sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);sort_all_board_cells(ot);draw_cached_board_walls(ot);draw_active_player_score_hud(ot);player_config->draw(ot);
        if (!stopped) {
        draw_upper_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x1000,ot,active_player);
        draw_lower_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x4000,ot,active_player);
        draw_left_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x8000,ot,active_player);
        draw_right_hud_highlight(-240,-100,12,32,players[active_player].history[0] & 0x2000,ot,active_player);
        }
        if (frame % DD_CUE(600) == 0) {
            load_help_message(labels[frame/DD_CUE(600)],0);
            if (stopped) frame++;
        }
        draw_manual_message_panel(MENU_CAPTION(27, DD_TUTORIAL_FLOOR),&ordering_tables[buffer],HELP_PANEL_TOP);
        if(stopped) {
            draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        } else {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        }
        if(frame>DD_CUE(2820) && frame<DD_CUE(3020))draw_menu_direction_indicator(-210,-40,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
        if(frame>DD_CUE(3060) && frame<DD_CUE(3560))draw_menu_direction_indicator(-60,60,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        ginfo.frame++;
        if (!stopped) frame++;
    } while(result==LESSON_CONTINUE);
    stop_all_spu_voices();
    switch(result) {
    default: if(result>=DD_CUE(5400))return -1;else return 1;
    case LESSON_INTERRUPTED: return -2;
    case LESSON_CONTINUE: return 0;
    }
}

/* Show how matching a sinking group extends a chain, pausing the demonstration to highlight connected dice. */
int run_manual_chain_tutorial(void)
{
    short sequence[176] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        3, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 4, 1, 2, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2, 1, 4, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 3, 4, 0, 4, 4, 2, 1, 1, 0, 0, 0,
        0, 0, 0, 0, 3, 3, 0, 4, 4, 4, 0, 0, 1, 2, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, -1,
    };
    short dice[13][3] = {{5,3,2630},{4,0,3260},{3,2,5640},{4,1,3510},{4,4,6530},{5,4,5640},{2,4,4620},{2,3,4560},{3,2,4620},{3,4,4210},{4,3,4150},{4,2,3120},{1,2,6530}};
#if DD_HAS_KANJI_KROM
    char labels[8][DD_TUTORIAL_MSG_LEN] = {
        /* ここで重要なルールを説明します */
        "\x82\xb1\x82\xb1\x82\xc5\x8f\x64\x97\x76\x82\xc8\x83\x8b\x81\x5b"
        "\x83\x8b\x82\xf0\x90\xe0\x96\xbe\x82\xb5\x82\xdc\x82\xb7",
        /* つながって沈んでいくダイスも　　まだ、つながりとして数えられます */
        "\x82\xc2\x82\xc8\x82\xaa\x82\xc1\x82\xc4\x92\xbe\x82\xf1\x82\xc5"
        "\x82\xa2\x82\xad\x83\x5f\x83\x43\x83\x58\x82\xe0\x81\x40\x81\x40"
        "\x82\xdc\x82\xbe\x81\x41\x82\xc2\x82\xc8\x82\xaa\x82\xe8\x82\xc6"
        "\x82\xb5\x82\xc4\x90\x94\x82\xa6\x82\xe7\x82\xea\x82\xdc\x82\xb7",
        /* したがって、同じ目をつなげれば、付けたダイスも一緒に消せます */
        "\x82\xb5\x82\xbd\x82\xaa\x82\xc1\x82\xc4\x81\x41\x93\xaf\x82\xb6"
        "\x96\xda\x82\xf0\x82\xc2\x82\xc8\x82\xb0\x82\xea\x82\xce\x81\x41"
        "\x95\x74\x82\xaf\x82\xbd\x83\x5f\x83\x43\x83\x58\x82\xe0\x88\xea"
        "\x8f\x8f\x82\xc9\x8f\xc1\x82\xb9\x82\xdc\x82\xb7",
        /* しかも、「ひとつ」で「全部」の　つながりの得点が入ります */
        "\x82\xb5\x82\xa9\x82\xe0\x81\x41\x81\x75\x82\xd0\x82\xc6\x82\xc2"
        "\x81\x76\x82\xc5\x81\x75\x91\x53\x95\x94\x81\x76\x82\xcc\x81\x40"
        "\x82\xc2\x82\xc8\x82\xaa\x82\xe8\x82\xcc\x93\xbe\x93\x5f\x82\xaa"
        "\x93\xfc\x82\xe8\x82\xdc\x82\xb7",
        /* これが「チェイン」ルールです */
        "\x82\xb1\x82\xea\x82\xaa\x81\x75\x83\x60\x83\x46\x83\x43\x83\x93"
        "\x81\x76\x83\x8b\x81\x5b\x83\x8b\x82\xc5\x82\xb7",
        /* もちろん、地上でつなげても　　　チェインですし、 */
        "\x82\xe0\x82\xbf\x82\xeb\x82\xf1\x81\x41\x92\x6e\x8f\xe3\x82\xc5"
        "\x82\xc2\x82\xc8\x82\xb0\x82\xc4\x82\xe0\x81\x40\x81\x40\x81\x40"
        "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xc5\x82\xb7\x82\xb5\x81\x41",
        /* 沈みかけのダイスをふみつぶしても目がつながればチェインです */
        "\x92\xbe\x82\xdd\x82\xa9\x82\xaf\x82\xcc\x83\x5f\x83\x43\x83\x58"
        "\x82\xf0\x82\xd3\x82\xdd\x82\xc2\x82\xd4\x82\xb5\x82\xc4\x82\xe0"
        "\x96\xda\x82\xaa\x82\xc2\x82\xc8\x82\xaa\x82\xea\x82\xce\x83\x60"
        "\x83\x46\x83\x43\x83\x93\x82\xc5\x82\xb7",
        /* （○ボタンで次の説明に進みます） */
        "\x81\x69\x81\x9b\x83\x7b\x83\x5e\x83\x93\x82\xc5\x8e\x9f\x82\xcc"
        "\x90\xe0\x96\xbe\x82\xc9\x90\x69\x82\xdd\x82\xdc\x82\xb7\x81\x6a",
    };
#else
    char labels[8][DD_TUTORIAL_MSG_LEN] = {
        "021","022","023","024","025","026","027","028"
    };
#endif
    int added = 0, position = 0, frame = 0, stopped = 0, result = LESSON_CONTINUE, buffer;
    GsOT *ot;
    player_config->theme = 0;
    init_board_geometry_and_theme(mode_configs[0].width, mode_configs[0].depth);
    initialize_board_wall_geometry();
    initialize_manual_demo_scene(0,5,3);
    do {
        if (!poll_game_continue()) { result = LESSON_INTERRUPTED; break; }
        if (player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame >= 3) {
            play_demo_sound_effect(34); result = frame; VSync(0); break;
        }
        if (player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && stopped == 1) {
            play_demo_sound_effect(33); VSync(0); break;
        }
        if (frame == DD_CUE(4200)) stopped = 1;
        else if (frame == DD_CUE(50)) set_player_animation(active_player,17,600);
        else if (frame == DD_CUE(4120)) set_player_animation(active_player,16,VIDEO_HZ);
        if (stopped == 0) position = advance_demo_input_script(active_player, sequence, position, DD_CUE(24));
        if (frame == DD_CUE(50) || frame == DD_CUE(150) || frame == DD_CUE(200) ||
            frame == DD_CUE(250) || frame == DD_CUE(300) || frame == DD_CUE(350) ||
            frame == DD_CUE(3000) || frame == DD_CUE(3020) || frame == DD_CUE(3040) ||
            frame == DD_CUE(3060) || frame == DD_CUE(3080) || frame == (DD_VIDEO_PAL ? 2890 : 3470) || frame == DD_CUE(3500)) {
            place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);added++;
        }
        clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);
        if (DD_HAS_KANJI_KROM && frame == DD_CUE(4110)) players[active_player].history[0] = 0x6000;
        if(!(frame>DD_CUE(850) && frame<DD_CUE(1400)) && !(frame>DD_CUE(1600) && frame<DD_CUE(1900)) && !(frame>DD_CUE(2100) && frame<DD_CUE(2400))) {
            if(frame<DD_CUE(4200))update_all_player_actions();update_demo_dice_motion();
        }
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        ot = &ordering_tables[buffer];
        GsClearOt(0,0,ot);
        sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);sort_all_board_cells(ot);draw_cached_board_walls(ot);draw_active_player_score_hud(ot);player_config->draw(ot);
        if (frame % DD_CUE(600) == 0) {
            load_help_message(labels[frame/DD_CUE(600)],0);
            if (stopped) frame++;
        }
        draw_manual_message_panel(MENU_CAPTION(28, "  4 CHAIN"),&ordering_tables[buffer],HELP_PANEL_TOP);
        if(stopped) {
            draw_scaled_text(100,120,MENU_CAPTION(23, "; NEXT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        } else {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        }
        if(frame>DD_CUE(850) && frame<DD_CUE(1400)) {
            draw_menu_direction_indicator(-80,120,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
            draw_menu_direction_indicator(-40,90,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
            draw_menu_direction_indicator(0,60,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
        }
        if(frame>DD_CUE(1600) && frame<DD_CUE(1900))draw_menu_direction_indicator(-40,-20,0x1000,DIR_RIGHT,&ordering_tables[buffer],(frame/30)%2,4);
        if(frame>DD_CUE(2100) && frame<DD_CUE(2400))draw_menu_direction_indicator(-10,-50,0x1000,DIR_RIGHT,&ordering_tables[buffer],(frame/30)%2,4);
        ordering_tags[buffer][1021].p = ordering_tags[buffer][ot_first].p;
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        ginfo.frame++;
        if (!stopped) frame++;
    } while(result==LESSON_CONTINUE);
    stop_all_spu_voices();
    switch(result) {
    default: if(result>=DD_CUE(4200))return -1;else return 1;
    case LESSON_INTERRUPTED: return -2;
    case LESSON_CONTINUE: return 0;
    }
}

/* Demonstrate the special clearing rule for ones and finish automatically after the closing message. */
int run_manual_happy_one_tutorial(void)
{
    short sequence[101] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0,
        0, 4, 2, 0, 0, 0, 0, 0, 0, 0, 0, 3,
        3, 0, 0, 0, 0, 0, 2, 1, 4, 1, 0, 0,
        0, 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, -1,
    };
    short dice[12][3] = {{3,3,1230},{4,2,2630},{6,5,1540},{0,6,1420},{3,2,1230},{1,5,1350},{1,0,1540},{2,1,1420},{3,0,1230},{3,1,1350},{4,0,1540},{2,2,1420}};
#if DD_HAS_KANJI_KROM
    char labels[4][DD_TUTORIAL_MSG_LEN] = {
        /* １の目は単体では消えません */
        "\x82\x50\x82\xcc\x96\xda\x82\xcd\x92\x50\x91\xcc\x82\xc5\x82\xcd"
        "\x8f\xc1\x82\xa6\x82\xdc\x82\xb9\x82\xf1",
        /* １は、他の沈みかけのダイスに　　付けてください */
        "\x82\x50\x82\xcd\x81\x41\x91\xbc\x82\xcc\x92\xbe\x82\xdd\x82\xa9"
        "\x82\xaf\x82\xcc\x83\x5f\x83\x43\x83\x58\x82\xc9\x81\x40\x81\x40"
        "\x95\x74\x82\xaf\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
        /* そうすると、それ以外の１を　　　いっせいに消すことができます */
        "\x82\xbb\x82\xa4\x82\xb7\x82\xe9\x82\xc6\x81\x41\x82\xbb\x82\xea"
        "\x88\xc8\x8a\x4f\x82\xcc\x82\x50\x82\xf0\x81\x40\x81\x40\x81\x40"
        "\x82\xa2\x82\xc1\x82\xb9\x82\xa2\x82\xc9\x8f\xc1\x82\xb7\x82\xb1"
        "\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
        /* 基本的なルールの説明は終わりですゲームモードの説明もご覧ください */
        "\x8a\xee\x96\x7b\x93\x49\x82\xc8\x83\x8b\x81\x5b\x83\x8b\x82\xcc"
        "\x90\xe0\x96\xbe\x82\xcd\x8f\x49\x82\xed\x82\xe8\x82\xc5\x82\xb7"
        "\x83\x51\x81\x5b\x83\x80\x83\x82\x81\x5b\x83\x68\x82\xcc\x90\xe0"
        "\x96\xbe\x82\xe0\x82\xb2\x97\x97\x82\xad\x82\xbe\x82\xb3\x82\xa2",
    };
#else
    char labels[4][DD_TUTORIAL_MSG_LEN] = {
        "029","030","031","032"
    };
#endif
    int added = 0, position = 0, frame = 0, stopped = 0, result = LESSON_CONTINUE, buffer;
    GsOT *ot;
    player_config->theme = 0;
    init_board_geometry_and_theme(mode_configs[0].width, mode_configs[0].depth);
    initialize_board_wall_geometry(); initialize_manual_demo_scene(0,3,3);
    do {
        if (!poll_game_continue()) { result=LESSON_INTERRUPTED; break; }
        if (player_pad_just_pressed(active_player,DD_PAD_CANCEL) && frame>=3) {
            play_demo_sound_effect(34); result=frame; VSync(0); break;
        }
        if (frame==DD_CUE(2400)) break;
        else if(frame==DD_CUE(500)) set_player_animation(active_player,12,30);
        else if(frame==DD_CUE(690)) set_player_animation(active_player,12,30);
        else if(frame==DD_CUE(1770)) set_player_animation(active_player,6,30);
        else if(frame==DD_CUE(1800)) set_player_animation(active_player,16,60);
        else if(frame==DD_CUE(1970)) set_player_animation(active_player,6,30);
        else if(frame==DD_CUE(2000)) set_player_animation(active_player,16,60);
        else if(frame==DD_CUE(2170)) set_player_animation(active_player,6,30);
        else if(frame==DD_CUE(2200)) set_player_animation(active_player,16,100);
        if (!stopped) position=advance_demo_input_script(active_player,sequence,position,DD_CUE(24));
        clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);
        if (DD_HAS_KANJI_KROM && frame == DD_CUE(1700)) players[active_player].history[0] = 0x6000;
        update_all_player_actions();
        if(frame<DD_CUE(600) && frame%DD_CUE(50)==0) {
            place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);added++;
        }
        update_demo_dice_motion();
        buffer=GsGetActiveBuff(); GsSetWorkBase(packets[buffer]);
        ot=&ordering_tables[buffer];GsClearOt(0,0,ot);
        sort_visible_player_models(ot);render_board_dice_and_player_highlights(ot);sort_all_board_cells(ot);draw_cached_board_walls(ot);
        draw_active_player_score_hud(ot);player_config->draw(ot);
        if(frame%DD_CUE(600)==0) {load_help_message(labels[frame/DD_CUE(600)],0); if(stopped)frame++;}
        draw_manual_message_panel(MENU_CAPTION(29, " 5 HAPPY ONE"),&ordering_tables[buffer],HELP_PANEL_TOP);
        if(stopped) {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        } else {
            draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
        }
        ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
        VSync(0);ResetGraph(1);GsSwapDispBuff();GsSortClear(0,0,0,&ordering_tables[buffer]);GsDrawOt(&ordering_tables[buffer]);
        ginfo.frame++;if(!stopped)frame++;
    }while(result==LESSON_CONTINUE);
    stop_all_spu_voices();
    switch(result) {
    default: if(result>=DD_CUE(1800))return -1;else return 1;
    case LESSON_INTERRUPTED: return -2;
    case LESSON_CONTINUE: return 0;
    }
}
