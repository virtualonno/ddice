/* High-score name entry and trial records screen. */
#include "dd/player.h"
#include "dd/resource.h"
#include <sys/types.h>
#include <libetc.h>
#include <memory.h>
#include <stdio.h>
#include "dd/controls.h"
#include "dd/font.h"
#include <string.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/sound.h"
#if DD_HAS_MIDPOINT_TEXT
#define DD_REC_DRAW_NAME_PROMPT(ot) \
    if ((unsigned)strlen(MENU_CAPTION(127, "NAME?")) >= 6) \
        draw_scaled_text(-198, -70, MENU_CAPTION(127, "NAME?"), 4096, 0, (ot), 5); \
    else \
        draw_scaled_text(-120, -70, MENU_CAPTION(127, "NAME?"), 4096, 0, (ot), 5)
#define DD_REC_DRAW_SCORE_HEADING(ot, kind) \
    if ((unsigned)strlen(MENU_CAPTION(7, "SCORE")) >= 10) \
        draw_stretched_text(-241, -120, MENU_CAPTION(7, "SCORE"), 8*2730/(unsigned)strlen(MENU_CAPTION(7, "SCORE")), 2730, 0, (ot), (kind)); \
    else if ((unsigned)strlen(MENU_CAPTION(7, "SCORE")) >= 6) \
        draw_stretched_text(-190, -120, MENU_CAPTION(7, "SCORE"), 5*2730/(unsigned)strlen(MENU_CAPTION(7, "SCORE")), 2730, 0, (ot), (kind)); \
    else \
        draw_scaled_text(-190, -120, MENU_CAPTION(7, "SCORE"), 2730, 0, (ot), (kind))
#define DD_REC_DRAW_CHAIN_HEADING(ot) \
    if ((unsigned)strlen(MENU_CAPTION(9, "CHAIN")) >= 6) \
        draw_stretched_text(-90, -120, MENU_CAPTION(9, "CHAIN"), 5*2730/(unsigned)strlen(MENU_CAPTION(9, "CHAIN")), 2730, 0, (ot), 2); \
    else \
        draw_scaled_text(-90, -120, MENU_CAPTION(9, "CHAIN"), 2730, 0, (ot), 2)
#else
#define DD_REC_DRAW_NAME_PROMPT(ot) \
    draw_scaled_text(-120, -70, MENU_CAPTION(127, "NAME?"), 4096, 0, (ot), 5)
#define DD_REC_DRAW_SCORE_HEADING(ot, kind) \
    draw_scaled_text(-190, -120, MENU_CAPTION(7, "SCORE"), 2730, 0, (ot), (kind))
#define DD_REC_DRAW_CHAIN_HEADING(ot) \
    draw_scaled_text(-90, -120, MENU_CAPTION(9, "CHAIN"), 2730, 0, (ot), 2)
#endif

int effect_record_index;
void format_packed_result_grades(char *, int);
void show_postgame_records(void);
int draw_scaled_palette_font_glyph(int, int, int, int, GsOT *);
int check_gallery_record_unlocks(int);
static int run_trial_ranking_screen(void);
int grade_result_metric(int, int, int, int);
int calculate_packed_result_grades(int, int, int);

void enter_trial_record_name_and_update_rankings(void)
{
    int entering_player = -1;
    enum { BLANK = DD_HAS_MIDPOINT_TEXT ? ' ' : 200,
           FILL = DD_HAS_MIDPOINT_TEXT ? ' ' : 0 };
    int name[5][2] = {
        {BLANK, BLANK}, {BLANK, BLANK}, {FILL, FILL}, {FILL, FILL}, {FILL, FILL}
    };
    int keys[2];
    int lens[2];
    int cursor_x[2];
    int cursor_y[2];
    int name_x[2];
    int name_y[2];
    int entering[2];
    int digits[2];
    int changed[4];
    int kind;
    int frame;
    int buffer;
    int i;
    int rank;
    int k;
    int value;

    kind = 0;
    if (player_config->kind != 2)
        kind = player_config->kind;
    frame = 0;
    memset((unsigned char *)changed, 0, sizeof(changed));

    effect_record_index = 8;
    keys[0] = keys[1] = 65;
    lens[0] = lens[1] = 0;
    cursor_x[0] = cursor_x[1] = -185;
    entering[0] = entering[1] = 0;
    digits[0] = (display_state.times[7] % 100) / 10;
    cursor_y[0] = cursor_y[1] = -20;
    name_x[0] = name_x[1] = 24;
    name_y[0] = name_y[1] = -72;
    digits[1] = (display_state.times[7] % 100) % 10;

    if (players[0].active == 99) {
        if ((unsigned int)display_state.records[kind][7].score < (unsigned int)players[0].score) {
            entering_player = 0;
            entering[0] = 1;
            changed[0] = 1;
        } else if (kind == 0 && display_state.records[0][7].score == players[0].score &&
                   digits[0] + digits[1] >
                   grade_result_metric(METRIC_COUNT, players[0].score, players[0].best_chain, players[0].best_match_score) +
                   grade_result_metric(METRIC_TIME, players[0].score, players[0].best_chain, players[0].best_match_score)) {
            entering_player = 0;
            entering[0] = 1;
            changed[0] = 1;
        }
        if ((unsigned int)display_state.records[2][2].score < (unsigned int)players[0].best_chain) {
            entering_player = 0;
            entering[0] = 1;
            changed[1] = 1;
        }
        if ((unsigned int)display_state.records[2][5].score < (unsigned int)players[0].best_match_score) {
            entering_player = 0;
            entering[0] = 1;
            changed[2] = 1;
        }
        if ((unsigned int)display_state.records[2][6].score < (unsigned int)ginfo.level) {
            entering_player = 0;
            entering[0] = 1;
            changed[3] = 1;
        }
    } else if (players[1].active == 99) {
        if ((unsigned int)display_state.records[kind][7].score < (unsigned int)players[0].score) {
            entering_player = 1;
            entering[1] = 1;
            changed[0] = 1;
        } else if (kind == 0 && display_state.records[0][7].score == players[0].score &&
                   digits[0] + digits[1] >
                   grade_result_metric(METRIC_COUNT, players[1].score, players[1].best_chain, players[1].best_match_score) +
                   grade_result_metric(METRIC_TIME, players[1].score, players[1].best_chain, players[1].best_match_score)) {
            entering_player = 0;
            entering[0] = 1;
            changed[0] = 1;
        }
        if ((unsigned int)display_state.records[2][2].score < (unsigned int)players[1].best_chain) {
            entering_player = 1;
            entering[1] = 1;
            changed[1] = 1;
        }
        if ((unsigned int)display_state.records[2][5].score < (unsigned int)players[1].best_match_score) {
            entering_player = 1;
            entering[1] = 1;
            changed[2] = 1;
        }
        if ((unsigned int)display_state.records[2][6].score < (unsigned int)ginfo.level) {
            entering_player = 1;
            entering[1] = 1;
            changed[3] = 1;
        }
    }

    if (players[0].active == 99 && players[1].active == 99) {
        entering_player = -1;
        changed[0] = changed[1] = changed[2] = changed[3] = 0;
    }

    k = entering_player;
    if (entering_player == -1)
        goto done;

    while (1) {
        if (frame == 30)
            play_demo_sound_effect(64);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_scaled_effect_square(0, 0, 8192, 100, &ordering_tables[buffer]);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 16 : -240, -170, MENU_CAPTION(125, "CONGRATULATIONS@"), 5120, 0, &ordering_tables[buffer], 4);
        DD_REC_DRAW_NAME_PROMPT(&ordering_tables[buffer]);
        /* Reduce the horizontal scale to keep translated headings within
         * their columns. A long first heading can extend to the left. */
        if (changed[0]) {
            DD_REC_DRAW_SCORE_HEADING(&ordering_tables[buffer], kind);
        }
        if (changed[1]) {
            DD_REC_DRAW_CHAIN_HEADING(&ordering_tables[buffer]);
        }
        if (changed[2])
            draw_scaled_text(10, -120, MENU_CAPTION(DD_PAL_ATTRACT ? 122 : 130, " MCS"), 2730, 0, &ordering_tables[buffer], 3);
        if (changed[3])
            draw_scaled_text(110, -120, MENU_CAPTION(50, "LEVEL"), 2730, 0, &ordering_tables[buffer], 4);

        poll_game_continue();
        if (entering[entering_player] == 1) {
            if (player_pad_just_pressed(k, DD_PAD_CONFIRM)) {
                if (keys[entering_player] == 96) {
                    play_demo_sound_effect(33);
                    keys[entering_player] = BLANK;
                    entering[entering_player] = 0;
                }
            }
            if (player_pad_just_pressed(k, DD_PAD_CONFIRM)) {
                if (lens[entering_player] < 4) {
                    int *letter;
                    play_demo_sound_effect(33);
                    letter = name[lens[entering_player]];
                    letter[entering_player] = keys[entering_player];
                    lens[entering_player]++;
                    if (lens[entering_player] == 4) {
                        cursor_x[entering_player] = 179;
                        cursor_y[entering_player] = 100;
                        keys[entering_player] = 96;
                    }
                }
            }
            if (player_pad_just_pressed(k, DD_PAD_CANCEL)) {
                if (lens[entering_player] > 0) {
                    int last;
                    int *letter;
                    play_demo_sound_effect(34);
                    last = lens[entering_player] - 1;
                    letter = name[last];
                    letter[entering_player] = 32;
                    lens[entering_player]--;
                }
            }
            if (player_pad_just_pressed(k, 8192)) {
                play_demo_sound_effect(31);
                cursor_x[entering_player] += 52;
                keys[entering_player]++;
            } else if (player_pad_just_pressed(k, 0x8000)) {
                play_demo_sound_effect(31);
                cursor_x[entering_player] -= 52;
                keys[entering_player]--;
            }
            if (player_pad_just_pressed(k, 4096)) {
                play_demo_sound_effect(31);
                cursor_y[entering_player] -= 40;
                keys[entering_player] -= 8;
            } else if (player_pad_just_pressed(k, 16384)) {
                play_demo_sound_effect(31);
                cursor_y[entering_player] += 40;
                keys[entering_player] += 8;
            }
            if (cursor_x[entering_player] < -185) {
                cursor_x[entering_player] = 179;
                keys[entering_player] += 8;
            }
            if (cursor_x[entering_player] > 179) {
                cursor_x[entering_player] = -185;
                keys[entering_player] -= 8;
            }
            if (cursor_y[entering_player] < -20) {
                cursor_y[entering_player] = 100;
                keys[entering_player] += 32;
            }
            if (cursor_y[entering_player] > 100) {
                cursor_y[entering_player] = -20;
                keys[entering_player] -= 32;
            }
            draw_scaled_text(cursor_x[entering_player], cursor_y[entering_player], ":", 4096, 0, &ordering_tables[buffer], k);
        }

        if (lens[entering_player] == 0) {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player], name_y[entering_player], 58, 4096, &ordering_tables[buffer]);
        } else {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player], name_y[entering_player], name[0][entering_player], 4096, &ordering_tables[buffer]);
        }
        if (lens[entering_player] == 1) {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 28, name_y[entering_player], 58, 4096, &ordering_tables[buffer]);
        } else {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 28, name_y[entering_player], name[1][entering_player], 4096, &ordering_tables[buffer]);
        }
        if (lens[entering_player] == 2) {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 56, name_y[entering_player], 58, 4096, &ordering_tables[buffer]);
        } else {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 56, name_y[entering_player], name[2][entering_player], 4096, &ordering_tables[buffer]);
        }
        if (lens[entering_player] == 3) {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 84, name_y[entering_player], 58, 4096, &ordering_tables[buffer]);
        } else {
            set_font_color_and_transparency(k, 128, 0);
            draw_scaled_palette_font_glyph(name_x[entering_player] + 84, name_y[entering_player], name[3][entering_player], 4096, &ordering_tables[buffer]);
        }

        for (i = 0; i < 4; i++)
            draw_scaled_text(24 + i * 28, -50, "\\", 4096, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-185, -20, "A B C D E F G H", 4096, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-185, 20, "I J K L M N O P", 4096, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-185, 60, "Q R S T U V W X", 4096, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-185, 100, "Y Z [ \\ ] ^ _ `", 4096, 0, &ordering_tables[buffer], 5);
        draw_scaled_text(-130, 170, MENU_CAPTION(128, "ADD ;"), 3276, 0, &ordering_tables[buffer], 3);
        draw_scaled_text(DD_HAS_MIDPOINT_TEXT ? -130 : 60, DD_HAS_MIDPOINT_TEXT ? 200 : 170, MENU_CAPTION(129, "DEL <"), 3276, 0, &ordering_tables[buffer], 3);

        if (entering[entering_player] == 0)
            break;

        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(0, 0, 0, &ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        frame++;
    }

    if (entering_player != -1) {
        rank = 8;
        for (i = 7; i >= 0; i--) {
            digits[0] = (display_state.times[i] % 100) / 10;
            digits[1] = (display_state.times[i] % 100) - digits[0] * 10;
            if ((unsigned int)display_state.records[kind][i].score < (unsigned int)players[0].score) {
                rank = i;
            } else if (kind == 0 && display_state.records[0][i].score == players[0].score &&
                       digits[0] + digits[1] >
                       grade_result_metric(METRIC_COUNT, players[0].score, players[0].best_chain, players[0].best_match_score) +
                       grade_result_metric(METRIC_TIME, players[0].score, players[0].best_chain, players[0].best_match_score)) {
                rank = i;
            } else {
                break;
            }
        }
        for (i = 7; rank < i; i--) {
            for (k = 0; k < 5; k++)
                display_state.records[kind][i].name[k] = display_state.records[kind][i - 1].name[k];
            display_state.records[kind][i].score = display_state.records[kind][i - 1].score;
            if (kind == 0)
                display_state.times[i] = display_state.times[i - 1];
        }
        if (rank < 8) {
            display_state.records[kind][rank].name[0] = name[0][entering_player];
            display_state.records[kind][rank].name[1] = name[1][entering_player];
            display_state.records[kind][rank].name[2] = name[2][entering_player];
            display_state.records[kind][rank].name[3] = name[3][entering_player];
            display_state.records[kind][rank].score = players[0].score;
            if (kind == 0) {
                display_state.times[rank] = calculate_packed_result_grades(
                    players[0].score,
                    players[active_player].best_chain,
                    players[active_player].best_match_score);
            }
            effect_record_index = rank;
        }
        check_gallery_record_unlocks(player_config->kind);

        if (player_config->kind == 0 && (unsigned int)display_state.records[2][6].score < (unsigned int)ginfo.level) {
            display_state.records[2][6].name[0] = name[0][entering_player];
            display_state.records[2][6].name[1] = name[1][entering_player];
            display_state.records[2][6].name[2] = name[2][entering_player];
            display_state.records[2][6].name[3] = name[3][entering_player];
            display_state.records[2][6].score = ginfo.level;
        }
        check_gallery_record_unlocks(player_config->kind);

        rank = 3;
        value = players[entering_player].best_chain;
        for (i = 2; i >= 0; i--) {
            if ((unsigned int)display_state.records[2][i].score < (unsigned int)value)
                rank = i;
        }
        for (i = 2; rank < i; i--) {
            display_state.records[2][i] = display_state.records[2][i - 1];
        }
        if (rank < 3) {
            display_state.records[2][rank].name[0] = name[0][entering_player];
            display_state.records[2][rank].name[1] = name[1][entering_player];
            display_state.records[2][rank].name[2] = name[2][entering_player];
            display_state.records[2][rank].name[3] = name[3][entering_player];
            display_state.records[2][rank].score = value;
        }
        check_gallery_record_unlocks(player_config->kind);

        rank = 3;
        value = players[entering_player].best_match_score;
        for (i = 2; i >= 0; i--) {
            if ((unsigned int)display_state.records[2][i + 3].score < (unsigned int)value)
                rank = i;
        }
        for (i = 2; rank < i; i--) {
            display_state.records[2][i + 3] = display_state.records[2][i + 2];
        }
        if (rank < 3) {
            display_state.records[2][rank + 3].name[0] = name[0][entering_player];
            display_state.records[2][rank + 3].name[1] = name[1][entering_player];
            display_state.records[2][rank + 3].name[2] = name[2][entering_player];
            display_state.records[2][rank + 3].name[3] = name[3][entering_player];
            display_state.records[2][rank + 3].score = value;
        }
    }

done:
    check_gallery_record_unlocks(player_config->kind);
    run_trial_ranking_screen();
}

static int run_trial_ranking_screen(void)
{
    int frame=0,buffer,i,color;
    char text[20];
    for(;;) {
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        draw_scaled_effect_square(0,0,8192,100,&ordering_tables[buffer]);
        draw_scaled_text(-74,-170,"TRIAL",6144,0,&ordering_tables[buffer],5);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 19 : -72,-120,MENU_CAPTION(38, "RANKING"),4096,0,&ordering_tables[buffer],4);
        for(i=0;i<8;i++) {
            color=5;
            sprintf(text,"%2d %06d %s",i+1,display_state.records[player_config->kind==2?0:player_config->kind][i].score,display_state.records[player_config->kind==2?0:player_config->kind][i].name);
            if(effect_record_index==i) {
                if(players[0].active==99) color=0;
                if(players[1].active==99) color=1;
            }
            draw_scaled_text(player_config->kind==0?-176:-140,-80+i*30,text,3276,0,&ordering_tables[buffer],color);
            if(player_config->kind==0) {
                format_packed_result_grades(text,display_state.times[i]);
                draw_scaled_text(124,-80+i*30,text,3276,0,&ordering_tables[buffer],color);
            }
        }
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 0 : -230,170,MENU_CAPTION(132, "RETRY ;"),3276,0,&ordering_tables[buffer],3);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 0 : -40,DD_HAS_MIDPOINT_TEXT ? 200 : 170,MENU_CAPTION(120, "DATA ="),3276,0,&ordering_tables[buffer],3);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 0 : 130,DD_HAS_MIDPOINT_TEXT ? 230 : 170,MENU_CAPTION(133, "EXIT <"),3276,0,&ordering_tables[buffer],3);
        VSync(0);ResetGraph(1);GsSwapDispBuff();
        GsSortClear(0,0,0,&ordering_tables[buffer]);
        GsDrawOt(&ordering_tables[buffer]);
        if(!poll_game_continue()) return 0;
        if(player_pad_just_pressed(0,DD_PAD_CONFIRM)) {
            active_player=0;play_demo_sound_effect(33);return 1;
        } else if(player_pad_just_pressed(1,DD_PAD_CONFIRM)) {
            active_player=1;play_demo_sound_effect(33);return 1;
        }
        if((player_pad_just_pressed(active_player,DD_PAD_CANCEL) || (player_config->kind==2 && any_player_pad_just_pressed(DD_PAD_CANCEL))) && frame>=2) {
            play_demo_sound_effect(34);VSync(0);return 0;
        }
        if(player_pad_just_pressed(active_player,DD_PAD_ALT) || (player_config->kind==2 && any_player_pad_just_pressed(DD_PAD_ALT))) {
            play_demo_sound_effect(33);show_postgame_records();frame=0;
        }
        frame++;
        if(first_player_holds_start_select()) return 0;
    }
}
