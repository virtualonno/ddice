/* Die steering and interactive manual demos for trial, battle, wars, and puzzle modes. */
#include "dd/menu_choices.h"
#include "dd/player.h"
#include <sys/types.h>
#include <libetc.h>
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/sound.h"
#include "dd/demo.h"
int move_current_or_type6_die_up_down(int, int);
int move_current_or_type6_die_right_left(int, int);
int move_other_die_up_down(int, int);
int move_other_die_right_left(int, int);
int run_trial_manual_demo(int);
int run_battle_manual_demo(int);
int run_multiplayer_manual_demo(int);
int run_puzzle_manual_demo(int);
void setup_first_puzzle_manual_lesson(void);
void animate_puzzle_camera_and_help_box(int, int);
void draw_tutorial_message(int, int, GsOT *);
void draw_puzzle_help_box(int, int, GsOT *);
void set_puzzle_camera_preset(int);
void setup_second_puzzle_manual_lesson(void);
void draw_puzzle_hud_effects(GsOT *);
void update_sinking_and_falling_dice_and_player_animations(void);
#if DD_HAS_TUTORIAL_PANEL
/* MAIN alone has this unreferenced BSS between the last 50 particle
 * scales and the manual-demo input masks. Its type is unknown. */
unsigned char puzzle_scale_reserved[64];
int effect_demo_buttons[5];
#endif

/* Directions 1 and 3 select opposite signs on one axis; 2 and 4 select the other. The owner's current die and type 6 use the same movement handlers. */
int dispatch_die_movement(int n, int direction)
{
    int owner;
    owner=dice_pool[n].color;
    switch(direction) {
    case DIR_DOWN:
        if(players[owner].ridden_die_index==n || dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) return move_current_or_type6_die_up_down(n,1);
        else return move_other_die_up_down(n,1);
    case DIR_UP:
        if(players[owner].ridden_die_index==n || dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) return move_current_or_type6_die_up_down(n,-1);
        else return move_other_die_up_down(n,-1);
    case DIR_RIGHT:
        if(players[owner].ridden_die_index==n || dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) return move_current_or_type6_die_right_left(n,1);
        else return move_other_die_right_left(n,1);
    case DIR_LEFT:
        if(players[owner].ridden_die_index==n || dice_pool[n].model_index==DIE_MODEL_QUICK_PUSH) return move_current_or_type6_die_right_left(n,-1);
        else return move_other_die_right_left(n,-1);
    }
    return 0;
}
#if DD_HAS_TUTORIAL_PANEL
/* Configure and run tutorial 0 (Trial), 1 (Battle), 2 (Wars), or 3 (Puzzle). Convert the demo reset result from -2 to 2. */
int run_manual_mode_demo(int mode)
{
    int result=0;
    ((void (*)(void))demo_select_mode_and_init_scene)();
    set_effect_fade_direction(1);
    switch(mode) {
    case GAME_MODE_BATTLE: player_config->mode=5;player_config->theme=DD_TRIAL_DEMO_THEME;break;
    case GAME_MODE_WARS:
        player_config->mode=5;
        player_config->initial_dice=30;
        player_config->theme=0;
        player_config->width=10;
        player_config->depth=10;
        break;
    case GAME_MODE_TRIAL:case GAME_MODE_PUZZLE:player_config->mode=0;break;
    }
    demo_init_game_round(mode);
    switch(mode) {
    case GAME_MODE_TRIAL: result=run_trial_manual_demo(0);break;
    case GAME_MODE_BATTLE: result=run_battle_manual_demo(1);break;
    case GAME_MODE_WARS:
        players[1].cpu=players[2].cpu=players[3].cpu=players[4].cpu=0;
        result=run_multiplayer_manual_demo(2);break;
    case GAME_MODE_PUZZLE: result=run_puzzle_manual_demo(3);break;
    }
    if(result==-2) return 2;
    return result;
}
/* Sample every speed frames: -1 rewinds, 0 releases direction, and 1 through 4 select up, right, down and left. Hold the sampled direction between cues and preserve confirm. */
int advance_demo_input_script(int player, short *script, int pos, int speed)
{
    int mask=0;
    if(ginfo.frame%speed==0) {
        switch(script[pos]) {
        case -1: return 0;
        case 0:mask=0;break;
        case 1:mask=4096;break;
        case 2:mask=8192;break;
        case 3:mask=16384;break;
        case 4:mask=32768;break;
        }
        effect_demo_buttons[player]=mask;
        pos++;
    }
    players[player].history[0]=effect_demo_buttons[player]|(players[player].history[0]&DD_PAD_CONFIRM);
    return pos;
}
/* Initialize scene objects and hide the second player for Trial and Puzzle. Trial positions the active player; Battle and Wars position player zero. */
void initialize_manual_demo_scene(int mode, int x, int y)
{
    int i;
    demo_clear_all_board_cells();
    for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
    if(mode==3) {
        setup_first_puzzle_manual_lesson();
        players[!active_player].active=0;
        players[!active_player].object.attribute=players[!active_player].object.attribute|0x80000000;
    }
    if(mode==0) {
        players[!active_player].active=0;
        players[!active_player].object.attribute=players[!active_player].object.attribute|0x80000000;
    }
    animate_puzzle_camera_and_help_box(1,mode);
    init_player_die_displays();
    update_order_table_near_limit();
    update_order_table_far_limit();
    if(mode==0) reset_player_at_board_cell(active_player,x,y);
    else if(mode!=3) reset_player_at_board_cell(0,x,y);
}
/* Draw the manual heading, mode caption and tutorial message. Trial (0) and Wars (2) share the top position; Battle (1) moves down and Puzzle (3) moves left. */
void draw_manual_message_panel(char *text, GsOT *ot, int corner)
{
    int x,y;
    switch(corner) {
    case HELP_PANEL_TOP:x=0;y=DD_HELP_TOP_Y;break;
    case HELP_PANEL_BOTTOM:x=0;y=100;break;
    case HELP_PANEL_WARS:x=0;y=DD_HELP_TOP_Y;break;
    case HELP_PANEL_LEFT:x=-280;y=DD_HELP_TOP_Y;break;
    }
    draw_scaled_text(x+98,y-39,"MANUAL",3276,0,ot,5);
    draw_scaled_text(x+46,y-13,text,2730,0,ot,5);
    draw_tutorial_message(x+24,y+8,ot);
    draw_puzzle_help_box(x,y,ot);
}

/* Trial-mode manual demo: three scripted scenes (2800, 6000 and 4800
   frames) driving the active player's pad, dropping dice and showing hint
   markers above board board_squares. Returns -2 on reset, 1 when exited before
   frame 13200 of the whole demo, else 0. */
int run_trial_manual_demo(int mode)
{
 short seq[576] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,2,4,0,1,3,0,0,3,3,4,0,1,0,0,2,2,
 1,1,2,2,0,0,0,0,3,3,0,0,3,4,4,0,0,0,0,1,
 1,1,4,1,1,2,3,3,3,3,3,3,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,
 0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,3,4,0,1,0,3,2,
 0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,3,3,4,0,0,1,4,0,0,0,0,0,0,0,
 0,4,3,3,0,0,0,0,0,0,0,3,2,1,0,0,0,0,0,0,
 0,1,1,1,2,3,3,3,2,2,1,2,0,0,1,1,4,3,3,0,
 0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,3,3,0,0,2,4,1,2,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 1,1,2,3,1,4,3,2,2,3,4,4,0,1,0,0,0,0,1,1,
 2,3,4,4,3,3,2,1,1,1,1,2,2,3,4,4,3,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,1,4,3,
 3,3,3,2,1,1,4,3,3,2,1,2,1,4,4,0,0,0,0,1,
 4,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short dice[83][3] = {
{3,3,1420},{1,1,2140},{0,1,5640},{2,2,5130},{2,5,4620},{5,3,3260},{6,2,5640},{5,2,3120},{6,4,1420},{6,1,6320},{2,4,4620},{2,6,4620},{4,3,1540},{3,5,6320},{0,6,1230},{5,1,5130},{1,3,4210},{1,5,6530},{1,1,3120},{2,1,3120},{2,2,3120},{3,3,4150},{1,1,3120},{2,1,3120},{2,2,3120},{3,3,4150},{2,1,3120},{3,1,3120},{1,2,1420},{3,2,2630},{2,3,6450},{4,3,4150},{1,0,1540},{6,1,6320},{3,0,2310},{3,3,3650},{5,2,3260},{5,3,1230},{1,0,1230},{2,1,5360},{3,4,6320},{3,5,4620},{4,3,5640},{5,6,1230},{6,1,3260},{6,2,1230},{1,6,1350},{1,1,1420},{1,2,5130},{6,4,3650},{6,5,1230},{0,0,1420},{0,1,6530},{0,4,1540},{5,1,1540},{2,2,4560},{2,3,4620},{2,4,6320},{4,0,1230},{6,6,2630},{4,2,1420},{3,0,5640},{2,0,5130},{0,2,1230},{0,3,5130},{3,1,2630},{0,5,1540},{0,6,1350},{6,0,1540},{3,2,2630},{1,3,3120},{1,4,3650},{1,5,6240},{4,4,3510},{2,5,1230},{2,6,5130},{3,6,3510},{6,3,2460},{5,4,3260},{5,5,6450},{4,5,4150},{4,6,5640},{5,0,1230},
 };
#if DD_HAS_KANJI_KROM
 char labels[23][DD_TUTORIAL_MSG_LEN] = {
     /* ＴＲＩＡＬモードでは、　　　　　ダイスが次々と生えてきます */
     "\x82\x73\x82\x71\x82\x68\x82\x60\x82\x6b\x83\x82\x81\x5b\x83\x68"
     "\x82\xc5\x82\xcd\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x83\x5f\x83\x43\x83\x58\x82\xaa\x8e\x9f\x81\x58\x82\xc6\x90\xb6"
     "\x82\xa6\x82\xc4\x82\xab\x82\xdc\x82\xb7",
     /* 素早い判断で目をつなげて　　　　消していってください */
     "\x91\x66\x91\x81\x82\xa2\x94\xbb\x92\x66\x82\xc5\x96\xda\x82\xf0"
     "\x82\xc2\x82\xc8\x82\xb0\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8f\xc1\x82\xb5\x82\xc4\x82\xa2\x82\xc1\x82\xc4\x82\xad\x82\xbe"
     "\x82\xb3\x82\xa2",
     /* 消したダイスの目に応じて　　　　得点が入ります */
     "\x8f\xc1\x82\xb5\x82\xbd\x83\x5f\x83\x43\x83\x58\x82\xcc\x96\xda"
     "\x82\xc9\x89\x9e\x82\xb6\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x93\xbe\x93\x5f\x82\xaa\x93\xfc\x82\xe8\x82\xdc\x82\xb7",
     /* フィールドがダイスで埋まると、　ゲームオーバーです */
     "\x83\x74\x83\x42\x81\x5b\x83\x8b\x83\x68\x82\xaa\x83\x5f\x83\x43"
     "\x83\x58\x82\xc5\x96\x84\x82\xdc\x82\xe9\x82\xc6\x81\x41\x81\x40"
     "\x83\x51\x81\x5b\x83\x80\x83\x49\x81\x5b\x83\x6f\x81\x5b\x82\xc5"
     "\x82\xb7",
     /* フィールドがダイスで埋まると、　ゲームオーバーです */
     "\x83\x74\x83\x42\x81\x5b\x83\x8b\x83\x68\x82\xaa\x83\x5f\x83\x43"
     "\x83\x58\x82\xc5\x96\x84\x82\xdc\x82\xe9\x82\xc6\x81\x41\x81\x40"
     "\x83\x51\x81\x5b\x83\x80\x83\x49\x81\x5b\x83\x6f\x81\x5b\x82\xc5"
     "\x82\xb7",
     /* チェインルールをうまく使うと、　効率よく得点することができます */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x83\x8b\x81\x5b\x83\x8b\x82\xf0"
     "\x82\xa4\x82\xdc\x82\xad\x8e\x67\x82\xa4\x82\xc6\x81\x41\x81\x40"
     "\x8c\xf8\x97\xa6\x82\xe6\x82\xad\x93\xbe\x93\x5f\x82\xb7\x82\xe9"
     "\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* ふつう３を４つつなげて消すと、　３×４＝１２点入ります */
     "\x82\xd3\x82\xc2\x82\xa4\x82\x52\x82\xf0\x82\x53\x82\xc2\x82\xc2"
     "\x82\xc8\x82\xb0\x82\xc4\x8f\xc1\x82\xb7\x82\xc6\x81\x41\x81\x40"
     "\x82\x52\x81\x7e\x82\x53\x81\x81\x82\x50\x82\x51\x93\x5f\x93\xfc"
     "\x82\xe8\x82\xdc\x82\xb7",
     /* ふつう３を４つつなげて消すと、　３×４＝１２点入ります */
     "\x82\xd3\x82\xc2\x82\xa4\x82\x52\x82\xf0\x82\x53\x82\xc2\x82\xc2"
     "\x82\xc8\x82\xb0\x82\xc4\x8f\xc1\x82\xb7\x82\xc6\x81\x41\x81\x40"
     "\x82\x52\x81\x7e\x82\x53\x81\x81\x82\x50\x82\x51\x93\x5f\x93\xfc"
     "\x82\xe8\x82\xdc\x82\xb7",
     /* 同じ配置で、チェインしてみます */
     "\x93\xaf\x82\xb6\x94\x7a\x92\x75\x82\xc5\x81\x41\x83\x60\x83\x46"
     "\x83\x43\x83\x93\x82\xb5\x82\xc4\x82\xdd\x82\xdc\x82\xb7",
     /* 始めの３個で３×３＝９点入り、　チェインの時３×４×２＝２４点で */
     "\x8e\x6e\x82\xdf\x82\xcc\x82\x52\x8c\xc2\x82\xc5\x82\x52\x81\x7e"
     "\x82\x52\x81\x81\x82\x58\x93\x5f\x93\xfc\x82\xe8\x81\x41\x81\x40"
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xcc\x8e\x9e\x82\x52\x81\x7e"
     "\x82\x53\x81\x7e\x82\x51\x81\x81\x82\x51\x82\x53\x93\x5f\x82\xc5",
     /* 合計３３点が入りました */
     "\x8d\x87\x8c\x76\x82\x52\x82\x52\x93\x5f\x82\xaa\x93\xfc\x82\xe8"
     "\x82\xdc\x82\xb5\x82\xbd",
     /* チェインすると（チェイン数＋１）が得点にかけられるので */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xb7\x82\xe9\x82\xc6\x81\x69"
     "\x83\x60\x83\x46\x83\x43\x83\x93\x90\x94\x81\x7b\x82\x50\x81\x6a"
     "\x82\xaa\x93\xbe\x93\x5f\x82\xc9\x82\xa9\x82\xaf\x82\xe7\x82\xea"
     "\x82\xe9\x82\xcc\x82\xc5",
     /* チェインを重ねるたびに得点は　　倍増していきます */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xf0\x8f\x64\x82\xcb\x82\xe9"
     "\x82\xbd\x82\xd1\x82\xc9\x93\xbe\x93\x5f\x82\xcd\x81\x40\x81\x40"
     "\x94\x7b\x91\x9d\x82\xb5\x82\xc4\x82\xa2\x82\xab\x82\xdc\x82\xb7",
     /* チェインを重ねるたびに得点は　　倍増していきます */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xf0\x8f\x64\x82\xcb\x82\xe9"
     "\x82\xbd\x82\xd1\x82\xc9\x93\xbe\x93\x5f\x82\xcd\x81\x40\x81\x40"
     "\x94\x7b\x91\x9d\x82\xb5\x82\xc4\x82\xa2\x82\xab\x82\xdc\x82\xb7",
     /* チェインを重ねるたびに得点は　　倍増していきます */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xf0\x8f\x64\x82\xcb\x82\xe9"
     "\x82\xbd\x82\xd1\x82\xc9\x93\xbe\x93\x5f\x82\xcd\x81\x40\x81\x40"
     "\x94\x7b\x91\x9d\x82\xb5\x82\xc4\x82\xa2\x82\xab\x82\xdc\x82\xb7",
     /* また、フィールドがダイスで　　　埋まりそうになったときは */
     "\x82\xdc\x82\xbd\x81\x41\x83\x74\x83\x42\x81\x5b\x83\x8b\x83\x68"
     "\x82\xaa\x83\x5f\x83\x43\x83\x58\x82\xc5\x81\x40\x81\x40\x81\x40"
     "\x96\x84\x82\xdc\x82\xe8\x82\xbb\x82\xa4\x82\xc9\x82\xc8\x82\xc1"
     "\x82\xbd\x82\xc6\x82\xab\x82\xcd",
     /* ハッピーワンで　　　　　　　　　ピンチを脱出しましょう */
     "\x83\x6e\x83\x62\x83\x73\x81\x5b\x83\x8f\x83\x93\x82\xc5\x81\x40"
     "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x83\x73\x83\x93\x83\x60\x82\xf0\x92\x45\x8f\x6f\x82\xb5\x82\xdc"
     "\x82\xb5\x82\xe5\x82\xa4",
     /* 手軽に消せる目を探しだして　　　このように１を付けます */
     "\x8e\xe8\x8c\x79\x82\xc9\x8f\xc1\x82\xb9\x82\xe9\x96\xda\x82\xf0"
     "\x92\x54\x82\xb5\x82\xbe\x82\xb5\x82\xc4\x81\x40\x81\x40\x81\x40"
     "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x82\x50\x82\xf0\x95\x74"
     "\x82\xaf\x82\xdc\x82\xb7",
     /* なるべく大きい目を　　　　　　　効率よくチェインして、 */
     "\x82\xc8\x82\xe9\x82\xd7\x82\xad\x91\xe5\x82\xab\x82\xa2\x96\xda"
     "\x82\xf0\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8c\xf8\x97\xa6\x82\xe6\x82\xad\x83\x60\x83\x46\x83\x43\x83\x93"
     "\x82\xb5\x82\xc4\x81\x41",
     /* ハイスコアに挑戦してください */
     "\x83\x6e\x83\x43\x83\x58\x83\x52\x83\x41\x82\xc9\x92\xa7\x90\xed"
     "\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
     /* 消した数に応じて難しくなっていくエンドレス */
     "\x8f\xc1\x82\xb5\x82\xbd\x90\x94\x82\xc9\x89\x9e\x82\xb6\x82\xc4"
     "\x93\xef\x82\xb5\x82\xad\x82\xc8\x82\xc1\x82\xc4\x82\xa2\x82\xad"
     "\x83\x47\x83\x93\x83\x68\x83\x8c\x83\x58",
     /* 一定時間内のスコアを競う、　　　タイムリミテッド */
     "\x88\xea\x92\xe8\x8e\x9e\x8a\xd4\x93\xe0\x82\xcc\x83\x58\x83\x52"
     "\x83\x41\x82\xf0\x8b\xa3\x82\xa4\x81\x41\x81\x40\x81\x40\x81\x40"
     "\x83\x5e\x83\x43\x83\x80\x83\x8a\x83\x7e\x83\x65\x83\x62\x83\x68",
     /* ２人協力のエキシビジョンと、　　３種類共にお楽しみください */
     "\x82\x51\x90\x6c\x8b\xa6\x97\xcd\x82\xcc\x83\x47\x83\x4c\x83\x56"
     "\x83\x72\x83\x57\x83\x87\x83\x93\x82\xc6\x81\x41\x81\x40\x81\x40"
     "\x82\x52\x8e\xed\x97\xde\x8b\xa4\x82\xc9\x82\xa8\x8a\x79\x82\xb5"
     "\x82\xdd\x82\xad\x82\xbe\x82\xb3\x82\xa2",
 };
#else
 char labels[23][DD_TUTORIAL_MSG_LEN] = {
     "033","034","035","036","036","037","038","038","039","040","041","042","043","043","043","044","045","046","047","048","049","050","051",
 };
#endif
 int added, position, frame, result, buffer, cell, i;
 frame=cell=added=0; position=0;
 player_config->theme=0;
 result=0;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 initialize_manual_demo_scene(mode,3,3);
 do {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)&&frame>=3) {play_demo_sound_effect(34);result=frame;VSync(0);break;}
  position=advance_demo_input_script(active_player,seq,position,DD_CUE(24));
  if(frame==0) players[active_player].history[0]=0x6000;
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  if(frame/DD_CUE(600)<3&&frame%DD_CUE(100)==0) {
   place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);added++;
   if(added<6) set_player_animation(active_player,added+6,30);
  }
  if(frame>=DD_CUE(1860)&&frame%DD_CUE(15)==0) {
   if(frame%DD_CUE(45)<11) set_player_animation(active_player,17,30);
   else if(frame%DD_CUE(45)<22) set_player_animation(active_player,18,30);
   else if(frame%DD_CUE(45)<33) set_player_animation(active_player,19,30);
   else set_player_animation(active_player,18,30);
   for(added=0;dice_pool[added].state!=DIE_STATE_UNUSED;added++);
   while(board_squares[cell/player_config->width][cell%player_config->width].value) cell++;
   if(cell/player_config->width<player_config->depth)
    place_die_with_orientation(added,cell%player_config->width,cell/player_config->width,random_resource_orientation(0));
   else set_player_animation(active_player,18,30);
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[frame/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(30, "  TRIAL MODE"),&ordering_tables[buffer],mode);
  if (!DD_HAS_MULTI_LANGUAGE) draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),4096,0,&ordering_tables[buffer],5);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  frame++;
 } while(frame!=DD_CUE(2800));
 stop_all_spu_voices();
 added=18;
 demo_init_game_round(mode);
 frame=0;
 player_config->theme=0;
 position=125;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(active_player,3,3);
 players[!active_player].active=0;
 players[!active_player].object.attribute=players[!active_player].object.attribute|0x80000000;
 while(frame!=DD_CUE(6000)&&result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(3000);VSync(0);break;}
  position=advance_demo_input_script(active_player,seq,position,DD_CUE(24));
  if(frame==DD_CUE(300)||frame==DD_CUE(1900)) {
   place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);
   place_die_with_orientation(added+1,dice[added+1][0],dice[added+1][1],dice[added+1][2]);
   place_die_with_orientation(added+2,dice[added+2][0],dice[added+2][1],dice[added+2][2]);
   place_die_with_orientation(added+3,dice[added+3][0],dice[added+3][1],dice[added+3][2]);
   added+=4;
  }
  if(frame==DD_CUE(3700)||frame==DD_CUE(3900)||frame==DD_CUE(4100)) {
   place_die_with_orientation(added,dice[added][0],dice[added][1],dice[added][2]);
   place_die_with_orientation(added+1,dice[added+1][0],dice[added+1][1],dice[added+1][2]);
   place_die_with_orientation(added+2,dice[added+2][0],dice[added+2][1],dice[added+2][2]);
   added+=3;
  }
  if(frame==DD_CUE(3600)) {players[active_player].coordinate.coord.t[0]=4770;players[active_player].coordinate.coord.t[2]=3710;}
  else if(frame==DD_CUE(800)) set_player_animation(active_player,10,45);
  else if(frame==DD_CUE(2000)) set_player_animation(active_player,10,30);
  else if(frame==DD_CUE(3450)||frame==DD_CUE(3550)) set_player_animation(active_player,6,30);
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);
  if(!(frame>DD_CUE(4518)&&frame<DD_CUE(4718))&&!(frame>DD_CUE(4766)&&frame<DD_CUE(4966))&&!(frame>DD_CUE(5000)&&frame<DD_CUE(5200))) {
   update_all_player_actions();
   update_demo_dice_motion();
  }
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  if(frame>DD_CUE(1500)&&frame<DD_CUE(1700)) draw_hud_score_digits(DD_CUE(1500)-54-frame,-180,players[0].score,active_player);
  if(frame==DD_CUE(1700)||frame==DD_CUE(4200)) players[0].score=0;
  if(frame>=DD_CUE(1700)&&frame<DD_CUE(4200)) draw_hud_score_digits(DD_VIDEO_PAL ? -220 : -254,-180,12,5);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(3000))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(30, "  TRIAL MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(1200)&&frame<DD_CUE(1500)) draw_menu_direction_indicator(-70,-130,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(3000)&&frame<DD_CUE(3600)) draw_menu_direction_indicator(-70,-130,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(4527)&&frame<DD_CUE(4692)) {
   int rise=(frame-DD_CUE(4512))/3+75;
   draw_menu_direction_indicator(board_squares[2][2].small.x1+5,board_squares[2][2].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(4775)&&frame<DD_CUE(4940)) {
   int rise=(frame-DD_CUE(4760))/3+75;
   draw_menu_direction_indicator(board_squares[1][1].small.x1+5,board_squares[1][1].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(5023)&&frame<DD_CUE(5188)) {
   int rise=(frame-DD_CUE(5008))/3+75;
   draw_menu_direction_indicator(board_squares[0][2].small.x1+5,board_squares[0][2].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(5343)&&frame<DD_CUE(5508)) {
   int rise=(frame-DD_CUE(5328))/3+75;
   draw_menu_direction_indicator(board_squares[2][3].small.x1+5,board_squares[2][3].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(5463)&&frame<DD_CUE(5628)) {
   int rise=(frame-DD_CUE(5448))/3+75;
   draw_menu_direction_indicator(board_squares[1][5].small.x1+5,board_squares[1][5].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(5631)&&frame<DD_CUE(5796)) {
   int rise=(frame-DD_CUE(5616))/3+75;
   draw_menu_direction_indicator(board_squares[2][5].small.x1+5,board_squares[2][5].small.y1-rise,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  }
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  frame++;
 }
 stop_all_spu_voices();
 added=35;
 demo_init_game_round(mode);
 frame=0;
 player_config->theme=0;
 position=375;
 init_board_geometry_and_theme(mode_configs[0].width,mode_configs[0].depth);
 initialize_board_wall_geometry();
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(active_player,3,3);
 players[!active_player].active=0;
 players[!active_player].object.attribute=players[!active_player].object.attribute|0x80000000;
 while(frame!=DD_CUE(4800)&&result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(9000);VSync(0);break;}
  position=advance_demo_input_script(active_player,seq,position,DD_CUE(24));
  if(frame>DD_CUE(1656)&&frame<DD_CUE(1672)) players[active_player].history[0]=16384;
  if(frame>=DD_CUE(1673)&&frame<DD_CUE(1688)) players[active_player].history[0]=4096;
  if(frame==DD_CUE(4400)) players[active_player].history[0]=24576;
  if(frame>=1&&frame<=48*(DD_VIDEO_PAL ? 13 : 15)&&frame%(DD_VIDEO_PAL ? 13 : 15)==0) {place_die_with_orientation(added-35,dice[added][0],dice[added][1],dice[added][2]);added++;}
  else if(frame==DD_CUE(4400)) set_player_animation(active_player,16,60);
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_active_player_score_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(9000))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(30, "  TRIAL MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(100,160,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  frame++;
 }
 stop_all_spu_voices();
 if(result==-2) return -2;
 if(result==0||result>=DD_CUE(13200)) return 0;
 return 1;
}

/* Battle-mode manual demo: both players follow scripted pads over two
   scenes (6600 and 2400 frames). Returns -2 on reset, 1 when exited before
   frame 8400 of the whole demo, else 0. */
int run_battle_manual_demo(int mode)
{
 short seq_a[376] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,1,4,1,2,3,4,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,0,1,0,1,4,4,3,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,3,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,2,3,3,0,0,0,3,2,2,1,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,3,3,4,4,0,0,1,2,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,2,3,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,4,1,1,1,1,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short seq_b[376] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,3,2,3,3,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,4,4,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,3,2,3,3,4,4,4,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,4,4,3,4,1,4,1,2,1,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,1,4,3,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1
 };
 struct BOARD_TRIPLE dice[40] = {
{2,2,6530},
{5,5,2460},
{0,1,3260},
{1,0,5640},
{4,1,2310},
{7,6,5410},
{6,7,5360},
{3,5,2310},
{2,4,2630},
{2,6,6450},
{3,2,1350},
{4,5,1230},
{6,2,2630},
{5,7,5640},
{7,4,4210},
{4,0,3260},
{6,6,5360},
{3,6,4620},
{2,5,3510},
{6,1,1350},
{1,1,2310},
{3,0,1350},
{3,3,6530},
{4,1,4210},
{5,3,1350},
{5,6,3260},
{3,2,6450},
{4,3,6530},
{6,6,4210},
{1,7,1230},
{1,0,3260},
{2,5,5360},
{3,0,1230},
{5,0,4210},
{7,0,1350},
{0,3,3260},
{1,3,5360},
{2,3,1230},
{3,3,4210},
{4,3,1350},
 };
#if DD_HAS_KANJI_KROM
 char labels[15][DD_TUTORIAL_MSG_LEN] = {
     /* ＢＡＴＴＬＥモードは、二人で目の権利を奪い合う対戦モードです */
     "\x82\x61\x82\x60\x82\x73\x82\x73\x82\x6b\x82\x64\x83\x82\x81\x5b"
     "\x83\x68\x82\xcd\x81\x41\x93\xf1\x90\x6c\x82\xc5\x96\xda\x82\xcc"
     "\x8c\xa0\x97\x98\x82\xf0\x92\x44\x82\xa2\x8d\x87\x82\xa4\x91\xce"
     "\x90\xed\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7",
     /* ダイスをつなげることによって　　目の権利をゲットします */
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x82\xc2\x82\xc8\x82\xb0\x82\xe9"
     "\x82\xb1\x82\xc6\x82\xc9\x82\xe6\x82\xc1\x82\xc4\x81\x40\x81\x40"
     "\x96\xda\x82\xcc\x8c\xa0\x97\x98\x82\xf0\x83\x51\x83\x62\x83\x67"
     "\x82\xb5\x82\xdc\x82\xb7",
     /* つなげたダイスの目は移動して　　画面上部のマスにはまります */
     "\x82\xc2\x82\xc8\x82\xb0\x82\xbd\x83\x5f\x83\x43\x83\x58\x82\xcc"
     "\x96\xda\x82\xcd\x88\xda\x93\xae\x82\xb5\x82\xc4\x81\x40\x81\x40"
     "\x89\xe6\x96\xca\x8f\xe3\x95\x94\x82\xcc\x83\x7d\x83\x58\x82\xc9"
     "\x82\xcd\x82\xdc\x82\xe8\x82\xdc\x82\xb7",
     /* もう一度ご覧ください */
     "\x82\xe0\x82\xa4\x88\xea\x93\x78\x82\xb2\x97\x97\x82\xad\x82\xbe"
     "\x82\xb3\x82\xa2",
     /* ただし、同じ目をつなげても　　　権利を増やすことはできません */
     "\x82\xbd\x82\xbe\x82\xb5\x81\x41\x93\xaf\x82\xb6\x96\xda\x82\xf0"
     "\x82\xc2\x82\xc8\x82\xb0\x82\xc4\x82\xe0\x81\x40\x81\x40\x81\x40"
     "\x8c\xa0\x97\x98\x82\xf0\x91\x9d\x82\xe2\x82\xb7\x82\xb1\x82\xc6"
     "\x82\xcd\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1",
     /* もう片方のプレイヤーも　　　　　同じように目の権利を集めて、 */
     "\x82\xe0\x82\xa4\x95\xd0\x95\xfb\x82\xcc\x83\x76\x83\x8c\x83\x43"
     "\x83\x84\x81\x5b\x82\xe0\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x93\xaf\x82\xb6\x82\xe6\x82\xa4\x82\xc9\x96\xda\x82\xcc\x8c\xa0"
     "\x97\x98\x82\xf0\x8f\x57\x82\xdf\x82\xc4\x81\x41",
     /* 先にマスを埋めた　　　　　　　　プレイヤーの勝ちです */
     "\x90\xe6\x82\xc9\x83\x7d\x83\x58\x82\xf0\x96\x84\x82\xdf\x82\xbd"
     "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b\x82\xcc\x8f\x9f\x82\xbf"
     "\x82\xc5\x82\xb7",
     /* なお、相手が持つ目を消すことで、目の権利を奪うことができます */
     "\x82\xc8\x82\xa8\x81\x41\x91\x8a\x8e\xe8\x82\xaa\x8e\x9d\x82\xc2"
     "\x96\xda\x82\xf0\x8f\xc1\x82\xb7\x82\xb1\x82\xc6\x82\xc5\x81\x41"
     "\x96\xda\x82\xcc\x8c\xa0\x97\x98\x82\xf0\x92\x44\x82\xa4\x82\xb1"
     "\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* もちろんチェインしても奪えます */
     "\x82\xe0\x82\xbf\x82\xeb\x82\xf1\x83\x60\x83\x46\x83\x43\x83\x93"
     "\x82\xb5\x82\xc4\x82\xe0\x92\x44\x82\xa6\x82\xdc\x82\xb7",
     /* さらに相手の持つ目のダイスで　　ふんで目を奪うこともできます */
     "\x82\xb3\x82\xe7\x82\xc9\x91\x8a\x8e\xe8\x82\xcc\x8e\x9d\x82\xc2"
     "\x96\xda\x82\xcc\x83\x5f\x83\x43\x83\x58\x82\xc5\x81\x40\x81\x40"
     "\x82\xd3\x82\xf1\x82\xc5\x96\xda\x82\xf0\x92\x44\x82\xa4\x82\xb1"
     "\x82\xc6\x82\xe0\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* さらに相手の持つ目のダイスで　　ふんで目を奪うこともできます */
     "\x82\xb3\x82\xe7\x82\xc9\x91\x8a\x8e\xe8\x82\xcc\x8e\x9d\x82\xc2"
     "\x96\xda\x82\xcc\x83\x5f\x83\x43\x83\x58\x82\xc5\x81\x40\x81\x40"
     "\x82\xd3\x82\xf1\x82\xc5\x96\xda\x82\xf0\x92\x44\x82\xa4\x82\xb1"
     "\x82\xc6\x82\xe0\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* あと１つでマスが埋まる状態を　　チェックといいます */
     "\x82\xa0\x82\xc6\x82\x50\x82\xc2\x82\xc5\x83\x7d\x83\x58\x82\xaa"
     "\x96\x84\x82\xdc\x82\xe9\x8f\xf3\x91\xd4\x82\xf0\x81\x40\x81\x40"
     "\x83\x60\x83\x46\x83\x62\x83\x4e\x82\xc6\x82\xa2\x82\xa2\x82\xdc"
     "\x82\xb7",
     /* あと１つでマスが埋まる状態を　　チェックといいます */
     "\x82\xa0\x82\xc6\x82\x50\x82\xc2\x82\xc5\x83\x7d\x83\x58\x82\xaa"
     "\x96\x84\x82\xdc\x82\xe9\x8f\xf3\x91\xd4\x82\xf0\x81\x40\x81\x40"
     "\x83\x60\x83\x46\x83\x62\x83\x4e\x82\xc6\x82\xa2\x82\xa2\x82\xdc"
     "\x82\xb7",
     /* 相手がチェックになったら、　　　目を奪ってチェックを消しましょう */
     "\x91\x8a\x8e\xe8\x82\xaa\x83\x60\x83\x46\x83\x62\x83\x4e\x82\xc9"
     "\x82\xc8\x82\xc1\x82\xbd\x82\xe7\x81\x41\x81\x40\x81\x40\x81\x40"
     "\x96\xda\x82\xf0\x92\x44\x82\xc1\x82\xc4\x83\x60\x83\x46\x83\x62"
     "\x83\x4e\x82\xf0\x8f\xc1\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
     /* 対人対戦、対ＣＯＭ対戦ともに　　お楽しみください */
     "\x91\xce\x90\x6c\x91\xce\x90\xed\x81\x41\x91\xce\x82\x62\x82\x6e"
     "\x82\x6c\x91\xce\x90\xed\x82\xc6\x82\xe0\x82\xc9\x81\x40\x81\x40"
     "\x82\xa8\x8a\x79\x82\xb5\x82\xdd\x82\xad\x82\xbe\x82\xb3\x82\xa2",
 };
#else
 char labels[15][DD_TUTORIAL_MSG_LEN] = {
     "052","053","054","055","056","057","058","059","060","061","061","062","062","063","064",
 };
#endif
 int added, pos_b, pos_a, frame, result, buffer, i;
 added=20; pos_b=0; result=0; frame=pos_a=0;
 initialize_manual_demo_scene(mode,2,2);
 reset_player_at_board_cell(1,5,5);
 place_manual_demo_dice(dice,20);
 do {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_input_has_all_buttons(active_player,DD_PAD_CANCEL)&&frame>=3) {play_demo_sound_effect(34);VSync(0);result=frame;break;}
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  if(frame==DD_CUE(60)) players[0].history[0]=0x3000;
  if(frame==DD_CUE(60)+2) players[0].history[0]=0x2000;
  if(frame==DD_CUE(60)+4) players[0].history[0]=0x6000;
  if(frame==DD_CUE(60)+6) players[0].history[0]=0x4000;
  if(frame==DD_CUE(60)+8) players[0].history[0]=0xc000;
  if(frame==DD_CUE(60)+10) players[0].history[0]=0x8000;
  if(frame==DD_CUE(60)+12) players[0].history[0]=0x9000;
  if(frame==DD_CUE(60)+14) players[0].history[0]=0x1000;
  if(frame==DD_CUE(60)+16) players[0].history[0]=0x3000;
  if(frame==DD_CUE(60)+18) players[0].history[0]=0x2000;
  if(frame==DD_CUE(60)+20) {players[0].history[0]=0x6000;set_player_animation(0,16,220);}
  if(frame==DD_CUE(200)) players[1].history[0]=0xc000;
  if(frame==DD_CUE(200)+2) players[1].history[0]=0x8000;
  if(frame==DD_CUE(200)+4) players[1].history[0]=0x9000;
  if(frame==DD_CUE(200)+6) players[1].history[0]=0x1000;
  if(frame==DD_CUE(200)+8) players[1].history[0]=0x3000;
  if(frame==DD_CUE(200)+10) players[1].history[0]=0x2000;
  if(frame==DD_CUE(200)+12) {players[1].history[0]=0x6000;set_player_animation(1,16,88);}
  if(frame==DD_CUE(600)) {players[0].history[0]=0x3000;players[1].history[0]=0xc000;}
  else if(frame==DD_CUE(700)) {set_player_animation(0,16,45);set_player_animation(1,16,45);}
  else if(frame==DD_CUE(1260)) set_player_animation(0,7,120);
  else if(frame==DD_CUE(2240)) set_player_animation(0,8,120);
  else if(frame==DD_CUE(3440)) set_player_animation(1,10,120);
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  if(frame>=DD_CUE(2800)&&frame<DD_CUE(4800)&&frame%DD_CUE(200)==0) {
   place_die_with_orientation(added,dice[added].x,dice[added].y,dice[added].value);added++;
  }
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_slot_panel_layer(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[frame/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(31, " BATTLE MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(-260,140,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(1200)&&frame<DD_CUE(1800)) draw_menu_direction_indicator(-274,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(2100)&&frame<DD_CUE(2400)) draw_menu_direction_indicator(-232,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(3300)&&frame<DD_CUE(3600)) draw_menu_direction_indicator(72,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(4400)&&frame<DD_CUE(5400)) {
   draw_menu_direction_indicator(-274,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
   draw_menu_direction_indicator(114,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  }
  if(frame>DD_CUE(5800)&&frame<DD_CUE(6200)) {
   draw_menu_direction_indicator(-232,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
   draw_menu_direction_indicator(114,-116,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  }
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 } while(frame!=DD_CUE(6600));
 stop_all_spu_voices();
 frame=0;pos_a=pos_b=275;
 demo_init_game_round(mode);
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(0,2,2);
 reset_player_at_board_cell(1,5,5);
 place_manual_demo_dice(dice,20);
 while(frame!=(DD_VIDEO_PAL ? 2200 : 2400)&&result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(6600);VSync(0);break;}
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_slot_panel_layer(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(6600))/DD_CUE(600)],0);
  if(!DD_VIDEO_PAL || frame<DD_CUE(2400))
   draw_manual_message_panel(MENU_CAPTION(31, " BATTLE MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(-260,140,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(800)&&frame<DD_CUE(1200)) draw_menu_direction_indicator(130,-100,0x1000,DIR_DOWN,&ordering_tables[buffer],(frame/30)%2,4);
  else if(frame==DD_CUE(590)||frame==DD_CUE(1990)) set_player_animation(1,6,60);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 if(result==-2) return -2;
 if(result==0||result>=DD_CUE(8400)) return 0;
 return 1;
}

/* Puzzle-mode manual demo: two scripted scenes run until the puzzle's own
   update reports an end, then a closing count of 180 frames. Returns -2 on
   reset, 1 when exited before frame 6000 of the whole demo, else 0. */
static inline void draw_wars_exit(GsOT *ot)
{
#if DD_HAS_MULTI_LANGUAGE
    draw_scaled_text(100,160,menu_text[24],2730,0,ot,5);
#else
    draw_large_hud_text(87,144,"<",ot,DD_CANCEL_ICON_COLOR);
    draw_large_hud_text(139,144,"EXIT",ot,5);
#endif
}

/* Wars-mode manual demo: five scenes of up to five scripted pads on a
   ten-by-ten board, drawn two frames per pass. Returns -2 on reset, 1 when
   exited before frame 13200 of the whole demo, else 0. */
int run_multiplayer_manual_demo(int mode)
{
 short seq_a[576] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,2,1,1,1,4,3,3,2,1,2,1,0,2,2,3,4,1,4,
 4,4,1,4,1,1,1,1,2,2,2,2,3,4,3,3,2,2,1,4,0,1,2,1,
 2,3,3,0,4,1,0,2,2,3,4,4,1,0,0,0,0,0,4,3,3,3,0,0,
 0,0,0,0,0,0,0,0,0,0,3,2,0,0,0,3,2,0,0,0,0,0,3,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,2,1,1,4,3,2,2,1,4,4,3,2,2,2,3,4,4,
 1,1,1,1,1,2,3,3,2,1,4,4,1,1,2,3,2,3,3,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,2,1,1,4,3,2,2,1,4,4,3,2,2,2,
 3,4,4,1,1,1,1,1,2,3,3,2,2,1,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
 2,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,4,4,4,3,
 2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,1,2,2,3,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,4,3,2,1,
 2,3,2,1,2,1,4,3,4,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,
 2,3,3,2,1,4,3,0,0,0,0,0,4,1,1,2,0,0,3,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short seq_b[576] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,
 0,0,3,3,3,3,4,4,4,0,0,0,2,3,0,0,0,0,2,3,3,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,1,1,2,3,3,4,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,
 2,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,4,
 3,2,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,3,2,2,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 1,1,1,4,4,1,2,3,0,0,0,0,0,0,4,0,0,0,0,2,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short seq_c[276] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
 1,1,1,4,4,3,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
 1,1,2,1,4,4,1,2,3,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,3,3,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short seq_d[276] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,1,2,1,4,3,3,0,0,0,0,0,0,0,0,0,0,0,3,2,2,1,
 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,1,2,1,4,3,3,3,2,1,4,1,2,1,2,3,0,
 0,0,0,0,4,4,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,-1
 };
 short seq_e[276] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,2,4,0,1,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,-1
 };
 struct BOARD_TRIPLE dice[60] = {{1,1,6530},{2,4,4560},{4,2,1230},{6,6,4560},{8,4,3510},{1,4,4560},{0,8,3260},{4,8,3260},{0,5,1350},{8,8,1350},{6,8,1540},{7,0,1230},{1,3,3120},{6,7,1350},{9,6,1350},{4,4,1230},{2,1,1350},{1,8,1230},{1,9,2630},{2,6,3260},{3,8,6450},{4,1,5640},{7,8,5360},{3,2,5640},{4,5,3260},{2,9,4150},{3,6,1540},{1,5,6450},{1,2,1540},{9,2,1230},{5,10,1420},{10,1,4620},{6,6,3650},{9,9,5410},{1,10,4210},{6,3,6450},{5,4,1540},{7,1,5410},{8,0,4620},{10,3,4620},{8,7,6240},{0,10,5410},{7,5,3510},{10,6,4150},{10,9,2460},{8,2,6320},{7,4,2310},{6,10,6530},{2,3,5410},{9,7,6240},{8,6,6320},{0,3,3510},{2,10,4620},{7,3,1230},{10,2,2630},{0,4,1350},{7,2,5130},{5,7,5130},{8,5,5130},{4,0,2310}};
#if DD_HAS_KANJI_KROM
 char labels[23][DD_TUTORIAL_MSG_LEN] = {
     /* ＷＡＲＳモードは５人同時プレイの生き残りゲームです */
     "\x82\x76\x82\x60\x82\x71\x82\x72\x83\x82\x81\x5b\x83\x68\x82\xcd"
     "\x82\x54\x90\x6c\x93\xaf\x8e\x9e\x83\x76\x83\x8c\x83\x43\x82\xcc"
     "\x90\xb6\x82\xab\x8e\x63\x82\xe8\x83\x51\x81\x5b\x83\x80\x82\xc5"
     "\x82\xb7",
     /* プレイヤーはライフ値を持っておりグラフで示されています */
     "\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b\x82\xcd\x83\x89\x83\x43"
     "\x83\x74\x92\x6c\x82\xf0\x8e\x9d\x82\xc1\x82\xc4\x82\xa8\x82\xe8"
     "\x83\x4f\x83\x89\x83\x74\x82\xc5\x8e\xa6\x82\xb3\x82\xea\x82\xc4"
     "\x82\xa2\x82\xdc\x82\xb7",
     /* ダイスをつなげると得点に応じて　他のプレイヤーへの攻撃が発生し、 */
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x82\xc2\x82\xc8\x82\xb0\x82\xe9"
     "\x82\xc6\x93\xbe\x93\x5f\x82\xc9\x89\x9e\x82\xb6\x82\xc4\x81\x40"
     "\x91\xbc\x82\xcc\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b\x82\xd6"
     "\x82\xcc\x8d\x55\x8c\x82\x82\xaa\x94\xad\x90\xb6\x82\xb5\x81\x41",
     /* 等分のダメージを与えます */
     "\x93\x99\x95\xaa\x82\xcc\x83\x5f\x83\x81\x81\x5b\x83\x57\x82\xf0"
     "\x97\x5e\x82\xa6\x82\xdc\x82\xb7",
     /* チェインした時は、ダイスが消え終わるまで攻撃力がたまっていきます */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xb5\x82\xbd\x8e\x9e\x82\xcd"
     "\x81\x41\x83\x5f\x83\x43\x83\x58\x82\xaa\x8f\xc1\x82\xa6\x8f\x49"
     "\x82\xed\x82\xe9\x82\xdc\x82\xc5\x8d\x55\x8c\x82\x97\xcd\x82\xaa"
     "\x82\xbd\x82\xdc\x82\xc1\x82\xc4\x82\xa2\x82\xab\x82\xdc\x82\xb7",
     /* また、ダイスでふみつぶすことで　直接攻撃することもできます */
     "\x82\xdc\x82\xbd\x81\x41\x83\x5f\x83\x43\x83\x58\x82\xc5\x82\xd3"
     "\x82\xdd\x82\xc2\x82\xd4\x82\xb7\x82\xb1\x82\xc6\x82\xc5\x81\x40"
     "\x92\xbc\x90\xda\x8d\x55\x8c\x82\x82\xb7\x82\xe9\x82\xb1\x82\xc6"
     "\x82\xe0\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* このように攻撃しあい、最後まで　生き残ったプレイヤーの勝ちです */
     "\x82\xb1\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x8d\x55\x8c\x82\x82\xb5"
     "\x82\xa0\x82\xa2\x81\x41\x8d\xc5\x8c\xe3\x82\xdc\x82\xc5\x81\x40"
     "\x90\xb6\x82\xab\x8e\x63\x82\xc1\x82\xbd\x83\x76\x83\x8c\x83\x43"
     "\x83\x84\x81\x5b\x82\xcc\x8f\x9f\x82\xbf\x82\xc5\x82\xb7",
     /* 大きい目を消すほど、　　　　　　そしてたくさんチェインするほど */
     "\x91\xe5\x82\xab\x82\xa2\x96\xda\x82\xf0\x8f\xc1\x82\xb7\x82\xd9"
     "\x82\xc7\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x82\xbb\x82\xb5\x82\xc4\x82\xbd\x82\xad\x82\xb3\x82\xf1\x83\x60"
     "\x83\x46\x83\x43\x83\x93\x82\xb7\x82\xe9\x82\xd9\x82\xc7",
     /* 攻撃力は大きくなります */
     "\x8d\x55\x8c\x82\x97\xcd\x82\xcd\x91\xe5\x82\xab\x82\xad\x82\xc8"
     "\x82\xe8\x82\xdc\x82\xb7",
     /* 攻撃力は大きくなります */
     "\x8d\x55\x8c\x82\x97\xcd\x82\xcd\x91\xe5\x82\xab\x82\xad\x82\xc8"
     "\x82\xe8\x82\xdc\x82\xb7",
     /* ライバルがつなげたダイスへのチェインで攻撃の権利を横取りできます */
     "\x83\x89\x83\x43\x83\x6f\x83\x8b\x82\xaa\x82\xc2\x82\xc8\x82\xb0"
     "\x82\xbd\x83\x5f\x83\x43\x83\x58\x82\xd6\x82\xcc\x83\x60\x83\x46"
     "\x83\x43\x83\x93\x82\xc5\x8d\x55\x8c\x82\x82\xcc\x8c\xa0\x97\x98"
     "\x82\xf0\x89\xa1\x8e\xe6\x82\xe8\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* 横取りすると、ダイスの色が　　　そのプレイヤーの色に変わります */
     "\x89\xa1\x8e\xe6\x82\xe8\x82\xb7\x82\xe9\x82\xc6\x81\x41\x83\x5f"
     "\x83\x43\x83\x58\x82\xcc\x90\x46\x82\xaa\x81\x40\x81\x40\x81\x40"
     "\x82\xbb\x82\xcc\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b\x82\xcc"
     "\x90\x46\x82\xc9\x95\xcf\x82\xed\x82\xe8\x82\xdc\x82\xb7",
     /* 消える瞬間の色のプレイヤーの攻撃が発生するので、 */
     "\x8f\xc1\x82\xa6\x82\xe9\x8f\x75\x8a\xd4\x82\xcc\x90\x46\x82\xcc"
     "\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b\x82\xcc\x8d\x55\x8c\x82"
     "\x82\xaa\x94\xad\x90\xb6\x82\xb7\x82\xe9\x82\xcc\x82\xc5\x81\x41",
     /* どんどん横取りして、　　　　　　ダイスを自分の色にしましょう */
     "\x82\xc7\x82\xf1\x82\xc7\x82\xf1\x89\xa1\x8e\xe6\x82\xe8\x82\xb5"
     "\x82\xc4\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x8e\xa9\x95\xaa\x82\xcc\x90\x46"
     "\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
     /* どんどん横取りして、　　　　　　ダイスを自分の色にしましょう */
     "\x82\xc7\x82\xf1\x82\xc7\x82\xf1\x89\xa1\x8e\xe6\x82\xe8\x82\xb5"
     "\x82\xc4\x81\x41\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x8e\xa9\x95\xaa\x82\xcc\x90\x46"
     "\x82\xc9\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
     /* チェインでたまった攻撃力は、　　ダイスでふみつぶすことによって */
     "\x83\x60\x83\x46\x83\x43\x83\x93\x82\xc5\x82\xbd\x82\xdc\x82\xc1"
     "\x82\xbd\x8d\x55\x8c\x82\x97\xcd\x82\xcd\x81\x41\x81\x40\x81\x40"
     "\x83\x5f\x83\x43\x83\x58\x82\xc5\x82\xd3\x82\xdd\x82\xc2\x82\xd4"
     "\x82\xb7\x82\xb1\x82\xc6\x82\xc9\x82\xe6\x82\xc1\x82\xc4",
     /* 早く発生させることもできます */
     "\x91\x81\x82\xad\x94\xad\x90\xb6\x82\xb3\x82\xb9\x82\xe9\x82\xb1"
     "\x82\xc6\x82\xe0\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* ライバルのダイスをつぶすと、　　つぶした本人は攻撃を受けません */
     "\x83\x89\x83\x43\x83\x6f\x83\x8b\x82\xcc\x83\x5f\x83\x43\x83\x58"
     "\x82\xf0\x82\xc2\x82\xd4\x82\xb7\x82\xc6\x81\x41\x81\x40\x81\x40"
     "\x82\xc2\x82\xd4\x82\xb5\x82\xbd\x96\x7b\x90\x6c\x82\xcd\x8d\x55"
     "\x8c\x82\x82\xf0\x8e\xf3\x82\xaf\x82\xdc\x82\xb9\x82\xf1",
     /* ライバルのチェインを防ぐために　自分の色のダイスを踏み潰したり */
     "\x83\x89\x83\x43\x83\x6f\x83\x8b\x82\xcc\x83\x60\x83\x46\x83\x43"
     "\x83\x93\x82\xf0\x96\x68\x82\xae\x82\xbd\x82\xdf\x82\xc9\x81\x40"
     "\x8e\xa9\x95\xaa\x82\xcc\x90\x46\x82\xcc\x83\x5f\x83\x43\x83\x58"
     "\x82\xf0\x93\xa5\x82\xdd\x92\xd7\x82\xb5\x82\xbd\x82\xe8",
     /* ライバルの色のダイスをつぶして　攻撃を無効にしたりと */
     "\x83\x89\x83\x43\x83\x6f\x83\x8b\x82\xcc\x90\x46\x82\xcc\x83\x5f"
     "\x83\x43\x83\x58\x82\xf0\x82\xc2\x82\xd4\x82\xb5\x82\xc4\x81\x40"
     "\x8d\x55\x8c\x82\x82\xf0\x96\xb3\x8c\xf8\x82\xc9\x82\xb5\x82\xbd"
     "\x82\xe8\x82\xc6",
     /* 状況に応じて使い分けてください */
     "\x8f\xf3\x8b\xb5\x82\xc9\x89\x9e\x82\xb6\x82\xc4\x8e\x67\x82\xa2"
     "\x95\xaa\x82\xaf\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
     /* また、ＷＡＲＳではハッピーワンでライフを回復することができます */
     "\x82\xdc\x82\xbd\x81\x41\x82\x76\x82\x60\x82\x71\x82\x72\x82\xc5"
     "\x82\xcd\x83\x6e\x83\x62\x83\x73\x81\x5b\x83\x8f\x83\x93\x82\xc5"
     "\x83\x89\x83\x43\x83\x74\x82\xf0\x89\xf1\x95\x9c\x82\xb7\x82\xe9"
     "\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7",
     /* これらをうまく使って　　　　　　勝利をめざして戦ってください */
     "\x82\xb1\x82\xea\x82\xe7\x82\xf0\x82\xa4\x82\xdc\x82\xad\x8e\x67"
     "\x82\xc1\x82\xc4\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40"
     "\x8f\x9f\x97\x98\x82\xf0\x82\xdf\x82\xb4\x82\xb5\x82\xc4\x90\xed"
     "\x82\xc1\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
 };
#else
 char labels[23][DD_TUTORIAL_MSG_LEN] = {
     "065","066","067","068","069","070","071","072","073","073","074","075","076","077","077","078","079","080","081","082","083","084","085"
 };
#endif
 int pos_a, pos_b, pos_c, pos_d, pos_e, frame, result, buffer, i;
 pos_b=pos_a=0;
 result=0;
 initialize_manual_demo_scene(mode,1,1);
 reset_player_at_board_cell(1,2,4);
 reset_player_at_board_cell(2,4,2);
 reset_player_at_board_cell(3,6,6);
 reset_player_at_board_cell(4,8,4);
 frame=0;
 place_manual_demo_dice(dice,player_config->initial_dice);
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 update_hud_projection();
 for(;;) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)&&frame>=3) {play_demo_sound_effect(34);result=frame;VSync(0);break;}
  if(frame==DD_CUE(4200)) break;
  buffer=!buffer;
  players[1].history[0]=players[2].history[0]=players[3].history[0]=players[4].history[0]=0;
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  if(frame==DD_CUE(60)) players[0].history[0]=0x4000;
  if(frame==DD_CUE(60)+2) players[0].history[0]=0xc000;
  if(frame==DD_CUE(60)+4) players[0].history[0]=0x8000;
  if(frame==DD_CUE(60)+6) players[0].history[0]=0x9000;
  if(frame==DD_CUE(60)+8) players[0].history[0]=0x1000;
  if(frame==DD_CUE(60)+10) players[0].history[0]=0x3000;
  if(frame==DD_CUE(60)+12) players[0].history[0]=0x2000;
  if(frame==DD_CUE(60)+14) {players[0].history[0]=0x6000;set_player_animation(0,6,100);}
  if(frame==(DD_CUE(160)&~1)) players[1].history[0]=0x4000;
  if(frame==(DD_CUE(160)&~1)+2) players[1].history[0]=0xc000;
  if(frame==(DD_CUE(160)&~1)+4) players[1].history[0]=0x8000;
  if(frame==(DD_CUE(160)&~1)+6) players[1].history[0]=0x9000;
  if(frame==(DD_CUE(160)&~1)+8) players[1].history[0]=0x1000;
  if(frame==(DD_CUE(160)&~1)+10) players[1].history[0]=0x3000;
  if(frame==(DD_CUE(160)&~1)+12) players[1].history[0]=0x2000;
  if(frame==(DD_CUE(160)&~1)+14) {players[1].history[0]=0x6000;set_player_animation(1,7,100);}
  if(frame==DD_CUE(260)) players[2].history[0]=0x4000;
  if(frame==DD_CUE(260)+2) players[2].history[0]=0xc000;
  if(frame==DD_CUE(260)+4) players[2].history[0]=0x8000;
  if(frame==DD_CUE(260)+6) players[2].history[0]=0x9000;
  if(frame==DD_CUE(260)+8) players[2].history[0]=0x1000;
  if(frame==DD_CUE(260)+10) players[2].history[0]=0x3000;
  if(frame==DD_CUE(260)+12) players[2].history[0]=0x2000;
  if(frame==DD_CUE(260)+14) {players[2].history[0]=0x6000;set_player_animation(2,8,100);}
  if(frame==DD_CUE(360)) players[3].history[0]=0x4000;
  if(frame==DD_CUE(360)+2) players[3].history[0]=0xc000;
  if(frame==DD_CUE(360)+4) players[3].history[0]=0x8000;
  if(frame==DD_CUE(360)+6) players[3].history[0]=0x9000;
  if(frame==DD_CUE(360)+8) players[3].history[0]=0x1000;
  if(frame==DD_CUE(360)+10) players[3].history[0]=0x3000;
  if(frame==DD_CUE(360)+12) players[3].history[0]=0x2000;
  if(frame==DD_CUE(360)+14) {players[3].history[0]=0x6000;set_player_animation(3,9,100);}
  if(frame==(DD_CUE(460)&~1)) players[4].history[0]=0x4000;
  if(frame==(DD_CUE(460)&~1)+2) players[4].history[0]=0xc000;
  if(frame==(DD_CUE(460)&~1)+4) players[4].history[0]=0x8000;
  if(frame==(DD_CUE(460)&~1)+6) players[4].history[0]=0x9000;
  if(frame==(DD_CUE(460)&~1)+8) players[4].history[0]=0x1000;
  if(frame==(DD_CUE(460)&~1)+10) players[4].history[0]=0x3000;
  if(frame==(DD_CUE(460)&~1)+12) players[4].history[0]=0x2000;
  if(frame==(DD_CUE(460)&~1)+14) {players[4].history[0]=0x6000;set_player_animation(4,10,100);}
  for(i=0;i<5;i++) clear_player_pad_bits(i,DD_PAD_CONFIRM);
  update_all_player_actions();
  if(frame%DD_CUE(600)==0) load_help_message(labels[frame/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(32, "  WARS MODE"),&ordering_tables[buffer],mode);
  draw_wars_exit(&ordering_tables[buffer]);
  update_demo_dice_motion();
  if(frame>DD_CUE(600)&&frame<DD_CUE(1200)) draw_menu_direction_indicator(-140,-180,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(1800)&&frame<DD_CUE(2400)) draw_menu_direction_indicator(-140,-180,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(player_config->mode==0) ginfo.frame++;
  else if(--ginfo.frame==0) break;
  frame++;
  update_sinking_and_falling_dice_and_player_animations();
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_player_marker_layer(&ordering_tables[buffer]);
  draw_puzzle_hud_effects(&ordering_tables[buffer]);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 pos_a=pos_b=175;
 demo_init_game_round(mode);
 demo_clear_all_board_cells();
 frame=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(1,2,4);
 reset_player_at_board_cell(2,4,2);
 reset_player_at_board_cell(3,6,6);
 reset_player_at_board_cell(4,8,4);
 place_manual_demo_dice(dice,player_config->initial_dice);
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 update_hud_projection();
 while(result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(4200);VSync(0);break;}
  if(frame==DD_CUE(1800)) break;
  buffer=!buffer;
  players[1].history[0]=players[2].history[0]=players[3].history[0]=players[4].history[0]=0;
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  for(i=0;i<5;i++) clear_player_pad_bits(i,DD_PAD_CONFIRM);
  update_all_player_actions();
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(4200))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(32, "  WARS MODE"),&ordering_tables[buffer],mode);
  draw_wars_exit(&ordering_tables[buffer]);
  update_demo_dice_motion();
  if(frame>DD_CUE(1000)&&frame<DD_CUE(1600)) draw_menu_direction_indicator(-140,-180,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(player_config->mode==0) ginfo.frame++;
  else if(--ginfo.frame==0) break;
  frame++;
  update_sinking_and_falling_dice_and_player_animations();
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_player_marker_layer(&ordering_tables[buffer]);
  draw_puzzle_hud_effects(&ordering_tables[buffer]);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 pos_a=pos_b=250;
 pos_e=pos_d=pos_c=0;
 demo_init_game_round(mode);
 demo_clear_all_board_cells();
 frame=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(1,2,4);
 reset_player_at_board_cell(2,4,2);
 reset_player_at_board_cell(3,6,6);
 reset_player_at_board_cell(4,8,4);
 place_manual_demo_dice(dice,player_config->initial_dice);
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 update_hud_projection();
 while(result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(6000);VSync(0);break;}
  if(frame==DD_CUE(3000)) break;
  buffer=!buffer;
  players[1].history[0]=players[2].history[0]=players[3].history[0]=players[4].history[0]=0;
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  pos_c=advance_demo_input_script(2,seq_c,pos_c,DD_CUE(24));
  pos_d=advance_demo_input_script(3,seq_d,pos_d,DD_CUE(24));
  pos_e=advance_demo_input_script(4,seq_e,pos_e,DD_CUE(24));
  for(i=0;i<5;i++) clear_player_pad_bits(i,DD_PAD_CONFIRM);
  if(!(frame>DD_CUE(710)&&frame<DD_CUE(1010))&&!(frame>DD_CUE(1070)&&frame<DD_CUE(1370))) {update_all_player_actions();update_demo_dice_motion();}
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(6000))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(32, "  WARS MODE"),&ordering_tables[buffer],mode);
  draw_wars_exit(&ordering_tables[buffer]);
  if(frame>DD_CUE(710)&&frame<DD_CUE(1010)) draw_menu_direction_indicator(-80,-30,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(1070)&&frame<DD_CUE(1370)) draw_menu_direction_indicator(-60,60,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(player_config->mode==0) ginfo.frame++;
  else if(--ginfo.frame==0) break;
  frame++;
  if(!(frame>DD_CUE(710)&&frame<DD_CUE(1010))&&!(frame>DD_CUE(1070)&&frame<DD_CUE(1370))) update_sinking_and_falling_dice_and_player_animations();
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_player_marker_layer(&ordering_tables[buffer]);
  draw_puzzle_hud_effects(&ordering_tables[buffer]);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 pos_a=pos_b=375;
 pos_e=pos_d=pos_c=125;
 demo_init_game_round(mode);
 demo_clear_all_board_cells();
 frame=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(1,2,4);
 reset_player_at_board_cell(2,4,2);
 reset_player_at_board_cell(3,6,6);
 reset_player_at_board_cell(4,8,4);
 place_manual_demo_dice(dice,player_config->initial_dice);
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 update_hud_projection();
 while(result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(9000);VSync(0);break;}
  if(frame==DD_CUE(3600)) break;
  buffer=!buffer;
  players[1].history[0]=players[2].history[0]=players[3].history[0]=players[4].history[0]=0;
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  pos_b=advance_demo_input_script(1,seq_b,pos_b,DD_CUE(24));
  pos_c=advance_demo_input_script(2,seq_c,pos_c,DD_CUE(24));
  pos_d=advance_demo_input_script(3,seq_d,pos_d,DD_CUE(24));
  pos_e=advance_demo_input_script(4,seq_e,pos_e,DD_CUE(24));
  for(i=0;i<5;i++) clear_player_pad_bits(i,DD_PAD_CONFIRM);
  if(!(frame>DD_CUE(815)&&frame<DD_CUE(1115))&&!(frame>DD_CUE(1130)&&frame<DD_CUE(1410))) {update_all_player_actions();update_demo_dice_motion();}
  /* This scene scales the remainder, not the message period. */
  if((frame%600)*(VIDEO_HZ/10)/6==0) load_help_message(labels[(frame+DD_CUE(9000))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(32, "  WARS MODE"),&ordering_tables[buffer],mode);
  draw_wars_exit(&ordering_tables[buffer]);
  if(frame>DD_CUE(815)&&frame<DD_CUE(1330)) draw_menu_direction_indicator(-110,60,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(1600)&&frame<DD_CUE(1800)) draw_menu_direction_indicator(-40,-120,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(player_config->mode==0) ginfo.frame++;
  else if(--ginfo.frame==0) break;
  frame++;
  if(!(frame>DD_CUE(815)&&frame<DD_CUE(1115))&&!(frame>DD_CUE(1130)&&frame<DD_CUE(1410))) update_sinking_and_falling_dice_and_player_animations();
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_player_marker_layer(&ordering_tables[buffer]);
  draw_puzzle_hud_effects(&ordering_tables[buffer]);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 pos_a=525;
 demo_init_game_round(mode);
 demo_clear_all_board_cells();
 frame=0;
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 reset_player_at_board_cell(1,2,4);
 reset_player_at_board_cell(2,4,2);
 reset_player_at_board_cell(3,6,6);
 reset_player_at_board_cell(4,8,4);
 place_manual_demo_dice(dice,player_config->initial_dice);
 GsSwapDispBuff();
 buffer=GsGetActiveBuff();
 update_hud_projection();
 players[0].active=players[1].active=players[2].active=players[3].active=players[4].active=50;
 while(result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(12600);VSync(0);break;}
  if(frame==DD_CUE(1200)) break;
  buffer=!buffer;
  players[1].history[0]=players[2].history[0]=players[3].history[0]=players[4].history[0]=0;
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  pos_a=advance_demo_input_script(0,seq_a,pos_a,DD_CUE(24));
  for(i=0;i<5;i++) clear_player_pad_bits(i,DD_PAD_CONFIRM);
  update_all_player_actions();
  update_demo_dice_motion();
  if(frame%DD_CUE(600)==0) load_help_message(labels[(frame+DD_CUE(12600))/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(32, "  WARS MODE"),&ordering_tables[buffer],mode);
  draw_wars_exit(&ordering_tables[buffer]);
  if(frame>DD_CUE(480)&&frame<DD_CUE(880)) draw_menu_direction_indicator(-250,-180,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsDrawOt(buffer?&ordering_tables[0]:&ordering_tables[1]);
  if(player_config->mode==0) ginfo.frame++;
  else if(--ginfo.frame==0) break;
  frame++;
  update_sinking_and_falling_dice_and_player_animations();
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_player_marker_layer(&ordering_tables[buffer]);
  draw_puzzle_hud_effects(&ordering_tables[buffer]);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  frame++;
  if(--ginfo.frame==0) break;
 }
 stop_all_spu_voices();
 if(result==-2) return -2;
 if(result==0||result>=DD_CUE(13200)) return 0;
 return 1;
}

#if DD_HAS_KANJI_KROM
#define DD_PUZZLE_DECL_LABELS() \
 char labels[5][DD_PUZZLE_MSG_LEN] = { \
     /* ＰＵＺＺＬＥモードは画面上の　　ダイスを全て消す問題集です */ \
     "\x82\x6f\x82\x74\x82\x79\x82\x79\x82\x6b\x82\x64\x83\x82\x81\x5b" \
     "\x83\x68\x82\xcd\x89\xe6\x96\xca\x8f\xe3\x82\xcc\x81\x40\x81\x40" \
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x91\x53\x82\xc4\x8f\xc1\x82\xb7" \
     "\x96\xe2\x91\xe8\x8f\x57\x82\xc5\x82\xb7", \
     /* 画面右下の「ＳＴＥＰ」が手数です */ \
     "\x89\xe6\x96\xca\x89\x45\x89\xba\x82\xcc\x81\x75\x82\x72\x82\x73" \
     "\x82\x64\x82\x6f\x81\x76\x82\xaa\x8e\xe8\x90\x94\x82\xc5\x82\xb7", \
     /* ダイスを１マス移動させるごとに、手数が１つ減っていきます */ \
     "\x83\x5f\x83\x43\x83\x58\x82\xf0\x82\x50\x83\x7d\x83\x58\x88\xda" \
     "\x93\xae\x82\xb3\x82\xb9\x82\xe9\x82\xb2\x82\xc6\x82\xc9\x81\x41" \
     "\x8e\xe8\x90\x94\x82\xaa\x82\x50\x82\xc2\x8c\xb8\x82\xc1\x82\xc4" \
     "\x82\xa2\x82\xab\x82\xdc\x82\xb7", \
     /* 手数以内で解けなかった時は　　　はじめからやりなおしです */ \
     "\x8e\xe8\x90\x94\x88\xc8\x93\xe0\x82\xc5\x89\xf0\x82\xaf\x82\xc8" \
     "\x82\xa9\x82\xc1\x82\xbd\x8e\x9e\x82\xcd\x81\x40\x81\x40\x81\x40" \
     "\x82\xcd\x82\xb6\x82\xdf\x82\xa9\x82\xe7\x82\xe2\x82\xe8\x82\xc8" \
     "\x82\xa8\x82\xb5\x82\xc5\x82\xb7", \
     "", \
 }
#define DD_PUZZLE_DECL_FOLLOWUP_LABELS() \
 char followup_labels[7][DD_PUZZLE_MSG_LEN] = { \
     /* なお、穴の空いている床には　　　このとおり進めません */ \
     "\x82\xc8\x82\xa8\x81\x41\x8c\x8a\x82\xcc\x8b\xf3\x82\xa2\x82\xc4" \
     "\x82\xa2\x82\xe9\x8f\xb0\x82\xc9\x82\xcd\x81\x40\x81\x40\x81\x40" \
     "\x82\xb1\x82\xcc\x82\xc6\x82\xa8\x82\xe8\x90\x69\x82\xdf\x82\xdc" \
     "\x82\xb9\x82\xf1", \
     /* また面が進むと色々な種類のダイスが登場します */ \
     "\x82\xdc\x82\xbd\x96\xca\x82\xaa\x90\x69\x82\xde\x82\xc6\x90\x46" \
     "\x81\x58\x82\xc8\x8e\xed\x97\xde\x82\xcc\x83\x5f\x83\x43\x83\x58" \
     "\x82\xaa\x93\x6f\x8f\xea\x82\xb5\x82\xdc\x82\xb7", \
     /* 鉄のダイスは　　　　　　　　　　まったく動かせませんし */ \
     "\x93\x53\x82\xcc\x83\x5f\x83\x43\x83\x58\x82\xcd\x81\x40\x81\x40" \
     "\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40" \
     "\x82\xdc\x82\xc1\x82\xbd\x82\xad\x93\xae\x82\xa9\x82\xb9\x82\xdc" \
     "\x82\xb9\x82\xf1\x82\xb5", \
     /* そのほかのダイスは、地上で押した時の動きが違います */ \
     "\x82\xbb\x82\xcc\x82\xd9\x82\xa9\x82\xcc\x83\x5f\x83\x43\x83\x58" \
     "\x82\xcd\x81\x41\x92\x6e\x8f\xe3\x82\xc5\x89\x9f\x82\xb5\x82\xbd" \
     "\x8e\x9e\x82\xcc\x93\xae\x82\xab\x82\xaa\x88\xe1\x82\xa2\x82\xdc" \
     "\x82\xb7", \
     /* 右上にヒントとして、最初に消す　目の組み合わせが示されています */ \
     "\x89\x45\x8f\xe3\x82\xc9\x83\x71\x83\x93\x83\x67\x82\xc6\x82\xb5" \
     "\x82\xc4\x81\x41\x8d\xc5\x8f\x89\x82\xc9\x8f\xc1\x82\xb7\x81\x40" \
     "\x96\xda\x82\xcc\x91\x67\x82\xdd\x8d\x87\x82\xed\x82\xb9\x82\xaa" \
     "\x8e\xa6\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7", \
     /* これを参考にして解いてください */ \
     "\x82\xb1\x82\xea\x82\xf0\x8e\x51\x8d\x6c\x82\xc9\x82\xb5\x82\xc4" \
     "\x89\xf0\x82\xa2\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2", \
     "", \
 }
#else
#define DD_PUZZLE_DECL_LABELS() \
 char labels[5][DD_PUZZLE_MSG_LEN] = { \
     "086","087","088","089","089" \
 }
#define DD_PUZZLE_DECL_FOLLOWUP_LABELS() \
 char followup_labels[7][DD_PUZZLE_MSG_LEN] = { \
     "090","091","092","093","094","095","095" \
 }
#endif

/* Run the step-limit and special-dice lessons, then show the closing animation on completion. Return -2 on reset, 1 for an early exit, or 0 otherwise. */
int run_puzzle_manual_demo(int mode)
{
 short seq[101] = {
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,4,
 0,0,0,3,0,0,0,4,0,0,0,0,3,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,
 -1
 };
 short dice[24][3] = {{3,3,1420},{1,1,2140},{0,1,5640},{2,2,5130},{2,5,4620},{5,3,3260},{6,2,5640},{5,2,3120},{6,4,1420},{6,1,6320},{2,4,4620},{2,6,4620},{4,3,1540},{3,5,6320},{0,6,1230},{5,1,5130},{1,3,4210},{1,5,6530},{4,6,6240},{5,6,6320},{0,5,6240},{5,5,6530},{6,4,6240},{6,0,1230}};
 DD_PUZZLE_DECL_LABELS();
 short seq_b[151] = {
 0,0,0,0,0,0,0,0,0,3,3,3,0,0,0,3,3,3,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,4,0,0,
 4,4,4,0,0,4,4,4,4,0,0,0,2,0,0,0,0,0,0,0,
 1,4,0,0,3,3,3,4,4,1,1,1,3,3,2,2,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
 0,0,0,0,0,0,0,0,0,0,0,0,1,4,4,3,4,0,0,1,
 1,0,0,0,0,0,0,0,0,0,-1
 };
 DD_PUZZLE_DECL_FOLLOWUP_LABELS();
 int pos, frame, result, buffer, i;
 frame=pos=0; result=0;
 initialize_manual_demo_scene(mode,4,3);
 while(!player_config->update()) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_pad_just_pressed(active_player,DD_PAD_CANCEL)&&frame>=3) {play_demo_sound_effect(34);result=frame;VSync(0);break;}
  pos=advance_demo_input_script(active_player,seq,pos,DD_CUE(24));
  if(frame==0) {players[active_player].history[0]=0x6000;set_player_animation(active_player,18,999);}
  else if(frame==DD_CUE(1000)) set_player_animation(active_player,6,60);
  else if(frame==DD_CUE(1800)) set_player_animation(active_player,20,300);
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_selection_and_steps_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(labels[frame/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(33, " PUZZLE MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(-260,150,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(600)&&frame<DD_CUE(1800)) draw_menu_direction_indicator(140,90,0x1000,DIR_RIGHT,&ordering_tables[buffer],(frame/30)%2,4);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  frame++;
 }
 stop_all_spu_voices();
 demo_init_game_round(mode);
 frame=pos=0;
 demo_clear_all_board_cells();
 for(i=0;i<player_config->object_count;i++) deactivate_pool_die(i);
 set_puzzle_camera_preset(mode);
 setup_second_puzzle_manual_lesson();
 while(!player_config->update()&&result==0) {
  if(!poll_game_continue()) {result=-2;break;}
  if(player_or_combined_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);result=frame+DD_CUE(2400);VSync(0);break;}
  pos=advance_demo_input_script(active_player,seq_b,pos,DD_CUE(24));
  if(frame>DD_CUE(600)&&frame<DD_CUE(DD_PUZZLE_DIR_END1)) players[active_player].history[0]=0x1000;
  if(frame==DD_CUE(612)) players[active_player].history[0]=0x8000;
  else if(frame==DD_CUE(300)) set_player_animation(active_player,12,30);
  else if(frame==DD_CUE(490)) set_player_animation(active_player,12,30);
  else if(frame==DD_CUE(2500)) set_player_animation(active_player,20,470);
  else if(frame==DD_CUE(3000)) set_player_animation(active_player,10,120);
  if(frame>DD_CUE(3312)&&frame<DD_CUE(DD_PUZZLE_DIR_END2)) players[active_player].history[0]=0x2000;
  clear_player_pad_bits(0,DD_PAD_CONFIRM);clear_player_pad_bits(1,DD_PAD_CONFIRM);update_all_player_actions();
  update_demo_dice_motion();
  buffer=GsGetActiveBuff();
  GsSetWorkBase(packets[buffer]);
  GsClearOt(0,0,&ordering_tables[buffer]);
  sort_visible_player_models(&ordering_tables[buffer]);
  render_board_dice_and_player_highlights(&ordering_tables[buffer]);
  sort_all_board_cells(&ordering_tables[buffer]);
  draw_cached_board_walls(&ordering_tables[buffer]);
  draw_selection_and_steps_hud(&ordering_tables[buffer]);
  player_config->draw(&ordering_tables[buffer]);
  if(frame%DD_CUE(600)==0) load_help_message(followup_labels[frame/DD_CUE(600)],0);
  draw_manual_message_panel(MENU_CAPTION(33, " PUZZLE MODE"),&ordering_tables[buffer],mode);
  draw_scaled_text(-260,150,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
  if(frame>DD_CUE(100)&&frame<DD_CUE(600)) draw_menu_direction_indicator(120,110,0x1000,DIR_LEFT,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(1200)&&frame<DD_CUE(1700)) draw_menu_direction_indicator(40,-60,0x1000,DIR_UP,&ordering_tables[buffer],(frame/30)%2,4);
  if(frame>DD_CUE(2400)&&frame<DD_CUE(3300)) draw_menu_direction_indicator(140,-140,0x1000,DIR_RIGHT,&ordering_tables[buffer],(frame/30)%2,4);
  ordering_tags[buffer][1021].p=ordering_tags[buffer][ot_first].p;
  ordering_tags[buffer][ot_limit-1].p=ordering_tags[buffer][1].p;
  VSync(0);ResetGraph(1);GsSwapDispBuff();
  GsSortClear(0,0,0,&ordering_tables[buffer]);
  GsDrawOt(&ordering_tables[buffer]);
  ginfo.frame++;
  frame++;
 }
 stop_all_spu_voices();
 if(result==0) {
  set_actor_animation_scale(player_config->offset,6,0x1000);
  ((void (*)(int, int, int, int))start_left_sound_voice)(17,ginfo.sound_volume,0,0);
  for(i=180;i>0;i--) {
   if(!poll_game_continue()) break;
   if(player_or_combined_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {play_demo_sound_effect(34);VSync(0);break;}
   buffer=GsGetActiveBuff();
   GsSetWorkBase(packets[buffer]);
   GsClearOt(0,0,&ordering_tables[buffer]);
   sort_visible_player_models(&ordering_tables[buffer]);
   render_board_dice_and_player_highlights(&ordering_tables[buffer]);
   sort_all_board_cells(&ordering_tables[buffer]);
   draw_cached_board_walls(&ordering_tables[buffer]);
   draw_selection_and_steps_hud(&ordering_tables[buffer]);
   player_config->draw(&ordering_tables[buffer]);
   draw_manual_message_panel(MENU_CAPTION(33, " PUZZLE MODE"),&ordering_tables[buffer],mode);
   draw_scaled_text(-260,150,MENU_CAPTION(24, "< EXIT"),DD_HAS_MULTI_LANGUAGE ? 2730 : 4096,0,&ordering_tables[buffer],5);
   if(i>120) draw_scaled_setup_panel_sprite(&ordering_tables[buffer],0x1000,active_player,64);
   GsSortClear(0,0,0,&ordering_tables[buffer]);
   VSync(0);ResetGraph(1);GsSwapDispBuff();
   GsDrawOt(&ordering_tables[buffer]);
  }
  stop_left_sound_voice();
 }
 if(result==-2) return -2;
 if(result==0||result>=DD_CUE(6000)) return 0;
 return 1;
}
#endif
