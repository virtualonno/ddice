/* Memory-card menus: the load/save/format controller and auto-loader, the
 * asynchronous completion of card reads and writes, the save header, and the
 * option-menu card screen. Localized prompts use message numbers. */
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/state.h"
#include <libetc.h>
#include <string.h>
#include <stdio.h>
#include <sys/file.h>
#include "dd/card.h"
#include "dd/controls.h"
#include "dd/main_config.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/demo.h"

/* Card menu state shared by the load, save and status screens. */
static int card_poll_result = CARD_STATUS_PENDING;
static int card_last_result = CARD_STATUS_PENDING;
static int card_menu_state = CARD_MENU_IDLE;
static int card_menu_counter = 0;
static int card_operation_result = CARD_RESULT_PENDING;
static int card_format_choice = 1;
static int card_check_retries = 0;
static int card_io_retries = 0;
unsigned char card_save_buffer[8192];

/* The single-line status notices and regional dialog layouts. */
#if DD_HAS_MULTI_LANGUAGE
#define CARD_STATUS(message, x, text, ot) draw_card_message(message, ot, 0)
#define CARD_DECL_MENU_LABELS typedef int dd_card_no_labels_t
#define CARD_DRAW_STATUS_PANEL(ot) draw_card_message(CARD_MSG_STATUS_PANEL, (ot), 1)
#define CARD_DRAW_AUTO_TITLE(ot) \
	draw_card_message(CARD_MSG_AUTO_TITLE, ot, 1)
#define CARD_DRAW_AUTO_LOADING(ot) \
	draw_card_message(CARD_MSG_AUTO_LOADING, ot, 0)
#define CARD_DRAW_AUTO_NO_CARD(ot) \
	draw_card_message(CARD_MSG_AUTO_TITLE, ot, 1); \
	draw_card_message(CARD_MSG_AUTO_NO_CARD, ot, 0)
#define CARD_DRAW_AUTO_NO_DATA(ot) \
	draw_card_message(CARD_MSG_AUTO_TITLE, ot, 1); \
	draw_card_message(CARD_MSG_AUTO_NO_DATA, ot, 0)
#define CARD_DRAW_AUTO_ERROR(ot) \
	draw_card_message(CARD_MSG_AUTO_TITLE, ot, 4); \
	draw_card_message(CARD_MSG_AUTO_ERROR, ot, 0)
#define CARD_DRAW_AUTO_BROKEN(ot) \
	draw_card_message(CARD_MSG_AUTO_TITLE, ot, 4); \
	draw_card_message(CARD_MSG_AUTO_BROKEN, ot, 0)
#define CARD_DRAW_OPT_OVERWRITE(ot, shade) \
	draw_card_message(CARD_MSG_OVERWRITE, ot, shade)
#define CARD_DRAW_OPT_FORMAT(ot) \
	draw_card_message(CARD_MSG_FORMAT, ot, card_format_choice)
#define CARD_DRAW_ASK_SAVE(ot) \
	draw_card_message(CARD_MSG_ASK_SAVE, ot, 0); \
	draw_card_message(CARD_MSG_DIALOG_PANEL, ot, 8)
#define CARD_DRAW_CHECK_FORMAT(ot) \
	draw_card_message(CARD_MSG_ASK_FORMAT, ot, card_format_choice); \
	draw_card_message(CARD_MSG_DIALOG_PANEL, ot, 4); \
	draw_card_message(CARD_MSG_STATUS_FORMATTING, ot, 0); \
	draw_card_message(CARD_MSG_STATUS_PANEL, ot, 8)
#define CARD_DRAW_DATA_EXIST(ot) ((void)0)
#define CARD_DRAW_ASK_OVERWRITE(ot, shade) \
	draw_card_message(CARD_MSG_ASK_OVERWRITE, ot, shade); \
	draw_card_message(CARD_MSG_DIALOG_PANEL, ot, 8)
#define CARD_DRAW_CONFIRM_FORMAT(ot) \
	draw_card_message(CARD_MSG_WARN_FORMAT, ot, card_format_choice); \
	draw_card_message(CARD_MSG_ASK_FORMAT, ot, card_format_choice); \
	draw_card_message(CARD_MSG_DIALOG_PANEL, ot, 8)
#define CARD_DRAW_EMPTY_STATUS(ot) ((void)0)
#define CARD_DRAW_STATUS_FULL(ot) \
	draw_card_message(CARD_MSG_STATUS_FULL, ot, 0)
#define CARD_DRAW_UNKNOWN_RESULT(x, ot) ((void)0)
#else
#define CARD_STATUS(message, x, text, ot) draw_scaled_text(x, 160, text, 4096, 0, ot, 0)
#define CARD_DECL_MENU_LABELS char labels[3][16] = {"SAVE", "LOAD", "EXIT"}
#define CARD_DRAW_STATUS_PANEL(ot) draw_fading_cursor_box(-180, 135, 490, 50, (ot))
#define CARD_DRAW_AUTO_TITLE(ot) \
	draw_scaled_text(-290, 160, "MEMORY CARD", 0xb33, 0, ot, 1); \
	draw_scaled_text(-74, 160, "AUTO LOADING SYSTEM", 0xb33, 0, ot, 1)
#define CARD_DRAW_AUTO_LOADING(ot) \
	draw_scaled_text(-100, 190, " [[[ NOW LOADING", 0xb33, 0, ot, 5)
#define CARD_DRAW_AUTO_NO_CARD(ot) \
	draw_scaled_text(-290, 160, "MEMORY CARD", 0xb33, 0, ot, 1); \
	draw_scaled_text(-74, 160, "AUTO LOADING SYSTEM", 0xb33, 0, ot, 1); \
	draw_scaled_text(-100, 190, " [[[ NO MEMORY CARD", 0xb33, 0, ot, 5)
#define CARD_DRAW_AUTO_NO_DATA(ot) \
	draw_scaled_text(-290, 160, "MEMORY CARD", 0xb33, 0, ot, 1); \
	draw_scaled_text(-100, 190, " [[[ NO GAME DATA", 0xb33, 0, ot, 5); \
	draw_scaled_text(-74, 160, "AUTO LOADING SYSTEM", 0xb33, 0, ot, 1)
#define CARD_DRAW_AUTO_ERROR(ot) \
	draw_scaled_text(-290, 160, "MEMORY CARD", 0xb33, 0, ot, 4); \
	draw_scaled_text(-74, 160, "AUTO LOADING SYSTEM", 0xb33, 0, ot, 4); \
	draw_scaled_text(-280, 190, "AUTO LOAD FAILED [[[ LOAD ERROR", 0xb33, 0, ot, 0)
#define CARD_DRAW_AUTO_BROKEN(ot) \
	draw_scaled_text(-290, 160, "MEMORY CARD", 0xb33, 0, ot, 4); \
	draw_scaled_text(-74, 160, "AUTO LOADING SYSTEM", 0xb33, 0, ot, 4); \
	draw_scaled_text(-280, 190, "AUTO LOAD FAILED [[[ DATA BROKEN", 0xb33, 0, ot, 0)
#define CARD_DRAW_OPT_OVERWRITE(ot, shade) \
	draw_scaled_text_rgb(-170, 160, "OVERWRITE?", 4096, shade * 2 + 48, shade + 16, shade + 16, ot); \
	draw_scaled_text(104, 160, ";YES <NO", 4096, 0, ot, 3)
#define CARD_DRAW_OPT_FORMAT(ot) \
	draw_scaled_text(-225, 130, "MEMORY CARD IS NOT FORMATTED@", 3072, 0, ot, 0); \
	draw_scaled_text(-200, 160, "FORMAT OK?", 4096, 0, ot, 4); \
	if (card_format_choice) { \
		draw_scaled_text(86, 160, " YES", 4096, 0, ot, 0); \
		draw_scaled_text(242, 160, " NO", 4096, 0, ot, 3); \
		draw_oriented_indicator(86, 160, ot, 4096, 1, active_player); \
	} else { \
		draw_scaled_text(86, 160, " YES", 4096, 0, ot, 3); \
		draw_scaled_text(242, 160, " NO", 4096, 0, ot, 0); \
		draw_oriented_indicator(242, 160, ot, 4096, 1, active_player); \
	}
#define CARD_DRAW_ASK_SAVE(ot) \
	draw_scaled_text(-117, -20, "SAVE DATA?", 0x1000, 0, ot, 4); \
	draw_scaled_text(-104, 20, ";YES  <NO", 0x1000, 0, ot, 3); \
	shade_card_panel(-150, -50, 300, 100, ot); \
	shade_card_panel(-150, -50, 300, 100, ot)
#define CARD_DRAW_CHECK_FORMAT(ot) \
	draw_scaled_text(-111, -20, "FORMAT OK?", 0x1000, 0, ot, 1); \
	if (card_format_choice) { \
		draw_scaled_text(-104, 20, " YES", 0x1000, 0, ot, 0); \
		draw_scaled_text(52, 20, " NO", 0x1000, 0, ot, 3); \
		draw_oriented_indicator(-104, 20, ot, 0x1000, 1, active_player); \
	} else { \
		draw_scaled_text(-104, 20, " YES", 0x1000, 0, ot, 3); \
		draw_scaled_text(52, 20, " NO", 0x1000, 0, ot, 0); \
		draw_oriented_indicator(52, 20, ot, 0x1000, 1, active_player); \
	} \
	shade_card_panel(-150, -50, 300, 100, ot); \
	draw_scaled_text(-150, 160, "FORMATTING NOW", 0x1000, 0, ot, 0); \
	shade_card_panel(-180, 135, 490, 50, ot); \
	shade_card_panel(-180, 135, 490, 50, ot)
#define CARD_DRAW_DATA_EXIST(ot) \
	draw_scaled_text(-150, 160, "DATA EXIST@@", 0x1000, 0, ot, 0)
#define CARD_DRAW_ASK_OVERWRITE(ot, shade) \
	draw_scaled_text_rgb(-112, -20, "OVERWRITE?", 0x1000, \
		shade * 2 + 48, shade + 16, shade + 16, ot); \
	draw_scaled_text(-104, 20, ";YES  <NO", 0x1000, 0, ot, 3); \
	shade_card_panel(-150, -50, 300, 100, ot); \
	shade_card_panel(-150, -50, 300, 100, ot)
#define CARD_DRAW_CONFIRM_FORMAT(ot) \
	draw_scaled_text(-165, 160, "MEMORY", 0xb33, 0, ot, 0); \
	draw_scaled_text(-48, 160, "CARD", 0xb33, 0, ot, 0); \
	draw_scaled_text(33, 160, "IS", 0xb33, 0, ot, 0); \
	draw_scaled_text(78, 160, "NOT", 0xb33, 0, ot, 0); \
	draw_scaled_text(141, 160, "FORMATTED@", 0xb33, 0, ot, 0); \
	draw_scaled_text(-111, -20, "FORMAT OK?", 0x1000, 0, ot, 1); \
	if (card_format_choice) { \
		draw_scaled_text(-104, 20, " YES", 0x1000, 0, ot, 0); \
		draw_scaled_text(52, 20, " NO", 0x1000, 0, ot, 3); \
		draw_oriented_indicator(-104, 20, ot, 0x1000, 1, active_player); \
	} else { \
		draw_scaled_text(-104, 20, " YES", 0x1000, 0, ot, 3); \
		draw_scaled_text(52, 20, " NO", 0x1000, 0, ot, 0); \
		draw_oriented_indicator(52, 20, ot, 0x1000, 1, active_player); \
	} \
	shade_card_panel(-150, -50, 300, 100, ot); \
	shade_card_panel(-150, -50, 300, 100, ot)
#define CARD_DRAW_EMPTY_STATUS(ot) \
	draw_scaled_text(-150, 160, "", 0x1000, 0, ot, 0)
#define CARD_DRAW_STATUS_FULL(ot) \
	draw_scaled_text(-160, 160, "MEMORY", 0x1000, 0, ot, 0); \
	draw_scaled_text(14, 160, "CARD", 0x1000, 0, ot, 0); \
	draw_scaled_text(136, 160, "IS", 0x1000, 0, ot, 0); \
	draw_scaled_text(206, 160, "FULL", 0x1000, 0, ot, 0)
#define CARD_DRAW_UNKNOWN_RESULT(x, ot) \
	draw_scaled_text(x, 160, "?????", 4096, 0, ot, 0)
#endif

static inline void draw_card_status_panel(GsOT *ot)
{
	CARD_DRAW_STATUS_PANEL(ot);
}

#if DD_TITLE_XI
#define CARD_DRAW_OPTION_BANNER(ot) \
	draw_scaled_text(DD_OPTION_BANNER_X, DD_OPTION_BANNER_Y, DD_OPTION_BANNER_TEXT, DD_OPTION_BANNER_SCALE, 0, ot, 5)
#define CARD_APPEND_PROGRESS_TITLE(title, digits, cleared, perfect, all) \
	if ((cleared) != 100) { \
		strcat(title, "\x83\x70\x83\x59\x83\x8b\x82\xa0\x82\xc6"); \
		sprintf(digits, "%2d", 100 - (cleared)); \
		if ((digits)[0] != ' ') append_card_title_character((digits)[0], title); \
		append_card_title_character((digits)[1], title); \
		strcat(title, "\x96\xca"); \
	} else { \
		(all) = count_puzzles_above_status(0); \
		if (!(all)) { \
			strcat(title, "\x83\x70\x83\x59\x83\x8b\x95\x53\x96\xca\x83\x4e\x83\x8a\x83\x41\x81\x49"); \
		} else if ((all) != 1000) { \
			strcat(title, "\x83\x70\x83\x59\x83\x8b\x82\x71\x82\xa0\x82\xc6"); \
			sprintf(digits, "%3d", 1000 - (all)); \
			if ((digits)[0] != ' ') append_card_title_character((digits)[0], title); \
			if ((digits)[1] != ' ') append_card_title_character((digits)[1], title); \
			append_card_title_character((digits)[2], title); \
			strcat(title, "\x96\xca"); \
		} else { \
			(perfect) = (perfect) + count_puzzles_above_status(1) + count_puzzles_above_status(2); \
			strcat(title, "\x81\x99"); \
			sprintf(digits, "%4d", perfect); \
			if ((digits)[0] != ' ') append_card_title_character((digits)[0], title); \
			if ((digits)[1] != ' ') append_card_title_character((digits)[1], title); \
			if ((digits)[2] != ' ') append_card_title_character((digits)[2], title); \
			append_card_title_character((digits)[3], title); \
		} \
	}
#else
#define CARD_DRAW_OPTION_BANNER(ot) ((void)0)
#define CARD_APPEND_PROGRESS_TITLE(title, digits, cleared, perfect, all) \
	if ((cleared) == 100) { \
		(all) = count_puzzles_above_status(0); \
		if (all) { \
			if ((all) == 1000) { \
				(perfect) = (perfect) + count_puzzles_above_status(1) + count_puzzles_above_status(2); \
				strcat(title, "\x82\x93\x82\x94\x82\x81\x82\x92"); \
				sprintf(digits, "%4d", perfect); \
				if ((digits)[0] != ' ') append_card_title_character((digits)[0], title); \
				if ((digits)[1] != ' ') append_card_title_character((digits)[1], title); \
				if ((digits)[2] != ' ') append_card_title_character((digits)[2], title); \
				append_card_title_character((digits)[3], title); \
			} \
		} \
	}
#endif

#if DD_HAS_PRESS_PROMPT
#define CARD_DRAW_LABEL_SHADOW(n, labels, ot) \
	draw_scaled_text(-47, (n) * 36 - 40 + ((n) == 2 ? 13 : 3), MENU_CAPTION(43 + (n), (labels)[n]), 4915, 0, ot, 7)
#define CARD_DRAW_PRESS_PROMPT_IF_IDLE(ot) \
	if (!card_menu_state) \
		DD_DRAW_PRESS_PROMPT(ot, "PRESS ;")
#else
#define CARD_DRAW_LABEL_SHADOW(n, labels, ot) ((void)0)
#define CARD_DRAW_PRESS_PROMPT_IF_IDLE(ot) ((void)0)
#endif

/* Layer four identical rectangles to darken the card dialog background. */
static inline void shade_card_panel(int x, int y, int w, int h, GsOT *ot)
{
	draw_fading_cursor_box(x, y, w, h, ot);
	draw_fading_cursor_box(x, y, w, h, ot);
	draw_fading_cursor_box(x, y, w, h, ot);
	draw_fading_cursor_box(x, y, w, h, ot);
}

static inline int card_absolute(int value)
{
	if (value >= 0) return value;
	return -value;
}

/* The save icon: a 16-colour CLUT and three 4-bit 16x16 animation frames. */
static const unsigned long card_icon_palette[8] = {
	DD_CARD_ICON_PALETTE,
};
static const unsigned long card_icon_frames[3][32] = {
	DD_CARD_ICON_FRAMES_01,
	{
		0xffffffff, 0xffffffff, 0xffffffff, 0xfffff252,
		0x53ffffff, 0xfffff575, 0x5443ffff, 0xffff28c7,
		0x974452ff, 0xffff49ed, 0x7b97552f, 0xfff25dcb,
		0x337bb85f, 0xfff3acbb, 0xa112bb92, 0xfff5dbab,
		0x7149bba2, 0xff39cbaa, 0x11abab7f, 0xff4dbaaa,
		0x17baa92f, 0xff8cbba6, 0x2aaaa5ff, 0xffaba891,
		0x7bba82ff, 0xff49a511, 0x5aaa3fff, 0xfff25993,
		0xaaa7ffff, 0xffffff37, 0x234fffff, 0xffffffff,
	},
};
/* Full-width title prefix for save headers. */
static const char card_title_prefix[] = DD_CARD_TITLE_PREFIX;
static const char card_game_filename[] = DD_CARD_GAME_FILENAME;

/* Run the options card menu until Exit or Cancel, servicing pending card operations between input and drawing. */
void run_options_card_menu(void)
{
    short selection=0;
    int i,buffer;
    card_poll_result=CARD_STATUS_PENDING;
    card_last_result=CARD_STATUS_PENDING;
    card_menu_state=CARD_MENU_IDLE;
    card_menu_counter=0;
    card_operation_result=CARD_RESULT_PENDING;
    card_noop();
    for(i=0;i<4;i++) {
        card_poll_result=card_poll_status(0,0);
        VSync(0);
    }
    for(;;) {
        poll_game_continue();
        if(card_menu_state==CARD_MENU_IDLE) {
            if(player_pad_just_pressed(active_player,0x1000)) {
                card_operation_result=CARD_RESULT_PENDING;
                play_demo_sound_effect(31);
                selection--;
                if(selection<0)selection=2;
            } else if(player_pad_just_pressed(active_player,0x4000)) {
                card_operation_result=CARD_RESULT_PENDING;
                play_demo_sound_effect(31);
                selection++;
                if(selection>2)selection=0;
            } else if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
                card_operation_result=CARD_RESULT_PENDING;
                if(selection==0) {
                    play_demo_sound_effect(33);
                    card_menu_state=CARD_MENU_CHECK_SAVE;
                    card_check_retries=0;
                    card_io_retries=0;
                }
                if(selection==1) {
                    play_demo_sound_effect(33);
                    card_menu_state=CARD_MENU_CHECK_LOAD;
                    card_io_retries=0;
                }
                if(selection==2) {play_demo_sound_effect(34);break;}
            } else if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
                play_demo_sound_effect(34);
                while(player_input_has_all_buttons(active_player,DD_PAD_CANCEL)) {
                    poll_game_continue();
                    VSync(0);
                }
                break;
            }
        }
        if(card_menu_state==CARD_MENU_CONFIRM_OVERWRITE) {
            if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM)) {
                play_demo_sound_effect(33);
                card_menu_state=CARD_MENU_CHECK_OVERWRITE;
            } else if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
                play_demo_sound_effect(34);
                card_menu_state=CARD_MENU_IDLE;
            }
        }
        if(card_menu_state==CARD_MENU_CONFIRM_FORMAT) {
            if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && card_format_choice) {
                play_demo_sound_effect(33);
                card_menu_state=CARD_MENU_CHECK_FORMAT;
            } else if(player_pad_just_pressed(active_player,DD_PAD_CONFIRM) && !card_format_choice) {
                play_demo_sound_effect(34);
                card_menu_state=CARD_MENU_IDLE;
            } else if(player_pad_just_pressed(active_player,0x2000) && card_format_choice) {
                play_demo_sound_effect(31);
                card_format_choice=0;
            } else if(player_pad_just_pressed(active_player,0x8000) && !card_format_choice) {
                play_demo_sound_effect(31);
                card_format_choice=1;
            } else if(player_pad_just_pressed(active_player,DD_PAD_CANCEL)) {
                play_demo_sound_effect(34);
                card_menu_state=CARD_MENU_IDLE;
            }
        }
        if(card_menu_state==CARD_MENU_IDLE || card_menu_state==CARD_MENU_CONFIRM_OVERWRITE || card_menu_state==CARD_MENU_CONFIRM_FORMAT ||
           card_menu_state==CARD_MENU_CHECK_SAVE || card_menu_state==CARD_MENU_CHECK_LOAD || card_menu_state==CARD_MENU_CHECK_OVERWRITE ||
           card_menu_state==CARD_MENU_CHECK_FORMAT || card_menu_state==CARD_MENU_CHECK_FORMATTED) {
            card_poll_result=card_poll_status(0,0);
            if(card_poll_result)card_last_result=card_poll_result;
            else if(card_get_status()==2)card_last_result=CARD_STATUS_PENDING;
            if(card_poll_result==CARD_STATUS_ABSENT) {
                card_menu_state=CARD_MENU_IDLE;
                if(card_operation_result==CARD_RESULT_SAVE_OK || card_operation_result==CARD_RESULT_LOAD_OK ||
                   card_operation_result==CARD_RESULT_NO_DATA || card_operation_result==CARD_RESULT_FULL)
                    card_operation_result=CARD_RESULT_PENDING;
            }
        }
        buffer=GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0,0,&ordering_tables[buffer]);
        start_card_menu_operation();
        poll_card_menu_io_completion();
        draw_memory_card_menu(selection,&ordering_tables[buffer]);
        draw_menu_faces_and_advance_color(5,&ordering_tables[buffer],buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        cd_set_vol(display_state.bgm_volume);
        ginfo.sound_volume=display_state.se_volume;
        GsSetOrign(display_state.width,display_state.height);
    }
}

static int card_autoload_state = CARD_AUTOLOAD_INIT;
static int card_format_retries = 0;

/* Advance automatic loading and display any failure notice. Return 1 while active, 2 when finished, or 3 for a latched failure on multilingual builds. */
int update_card_autoload(void)
{
    int i, buffer;
    if (card_autoload_state == CARD_AUTOLOAD_DONE) return 2;
    if (card_autoload_state == CARD_AUTOLOAD_FAILED) return 3;
    if (card_autoload_state == CARD_AUTOLOAD_INIT) {
        card_poll_result = CARD_STATUS_PENDING;
        card_last_result = CARD_STATUS_PENDING;
        card_menu_state = CARD_MENU_CHECK_LOAD;
        card_menu_counter = 0;
        card_operation_result = CARD_RESULT_PENDING;
        card_autoload_state = CARD_AUTOLOAD_POLLING;
        card_io_retries = 0;
        demo_select_mode_and_init_scene(0);
    }
    /* A failed automatic load must not turn into success on the idle poll. */
    if (card_menu_state == CARD_MENU_IDLE && (!DD_HAS_MULTI_LANGUAGE || card_autoload_state != CARD_AUTOLOAD_FAILED))
        card_autoload_state = CARD_AUTOLOAD_DONE;
    if (card_menu_state == CARD_MENU_IDLE || card_menu_state == CARD_MENU_CONFIRM_OVERWRITE || card_menu_state == CARD_MENU_CONFIRM_FORMAT ||
        card_menu_state == CARD_MENU_CHECK_SAVE || card_menu_state == CARD_MENU_CHECK_LOAD || card_menu_state == CARD_MENU_CHECK_OVERWRITE ||
        card_menu_state == CARD_MENU_CHECK_FORMAT || card_menu_state == CARD_MENU_CHECK_FORMATTED) {
        card_poll_result = card_poll_status(0,0);
        if (card_poll_result) card_last_result = card_poll_result;
        if (card_poll_result == CARD_STATUS_ABSENT) {
            card_menu_state = CARD_MENU_IDLE;
            card_operation_result = CARD_RESULT_NO_CARD;
        }
    }
    start_card_menu_operation();
    poll_card_menu_io_completion();
    poll_game_continue();
    ResetGraph(1);
    GsSwapDispBuff();
    buffer = GsGetActiveBuff();
    GsSetWorkBase(packets[buffer]);
    GsClearOt(0,0,&ordering_tables[buffer]);
    GsSortClear(0,0,0,&ordering_tables[buffer]);
    CARD_DRAW_AUTO_TITLE(&ordering_tables[buffer]);
    if (card_menu_state == CARD_MENU_WAIT_READ) {
        CARD_DRAW_AUTO_LOADING(&ordering_tables[buffer]);
    }
    GsDrawOt(&ordering_tables[buffer]);
    if (card_operation_result == CARD_RESULT_NO_CARD) {
        for (i=0;i<60;i++) {
            VSync(0);
            poll_game_continue();
            ResetGraph(1);
            GsSwapDispBuff();
            buffer = GsGetActiveBuff();
            GsSetWorkBase(packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            CARD_DRAW_AUTO_NO_CARD(&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if (DD_HAS_MULTI_LANGUAGE) card_autoload_state = CARD_AUTOLOAD_FAILED;
        }
    }
    if (card_operation_result == CARD_RESULT_NO_DATA) {
        for (i=0;i<60;i++) {
            VSync(0);
            poll_game_continue();
            ResetGraph(1);
            GsSwapDispBuff();
            buffer = GsGetActiveBuff();
            GsSetWorkBase(packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            CARD_DRAW_AUTO_NO_DATA(&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if (DD_HAS_MULTI_LANGUAGE) card_autoload_state = CARD_AUTOLOAD_FAILED;
        }
    }
    if (card_operation_result == CARD_RESULT_LOAD_ERROR || card_operation_result == CARD_RESULT_CORRUPT) play_demo_sound_effect(33);
    if (card_operation_result == CARD_RESULT_LOAD_ERROR) {
        while (!get_player_pad_state(0) && !get_player_pad_state(1)) {
            VSync(0);
            poll_game_continue();
            ResetGraph(1);
            GsSwapDispBuff();
            buffer = GsGetActiveBuff();
            GsSetWorkBase(packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            CARD_DRAW_AUTO_ERROR(&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if (DD_HAS_MULTI_LANGUAGE) card_autoload_state = CARD_AUTOLOAD_FAILED;
        }
        play_demo_sound_effect(33);
    }
    if (card_operation_result == CARD_RESULT_CORRUPT) {
        while (!get_player_pad_state(0) && !get_player_pad_state(1)) {
            VSync(0);
            poll_game_continue();
            ResetGraph(1);
            GsSwapDispBuff();
            buffer = GsGetActiveBuff();
            GsSetWorkBase(packets[buffer]);
            GsClearOt(0,0,&ordering_tables[buffer]);
            GsSortClear(0,0,0,&ordering_tables[buffer]);
            CARD_DRAW_AUTO_BROKEN(&ordering_tables[buffer]);
            GsDrawOt(&ordering_tables[buffer]);
            if (DD_HAS_MULTI_LANGUAGE) card_autoload_state = CARD_AUTOLOAD_FAILED;
        }
        play_demo_sound_effect(33);
    }
    return card_autoload_state;
}

/* Start card operations; asynchronous completion is handled by poll_card_menu_io_completion. */

void start_card_menu_operation(void)
{
    int i, count, free_blocks, create, result;
    unsigned char *p;
    if (card_menu_state == CARD_MENU_CHECK_SAVE) {
        if (card_poll_result == CARD_STATUS_READY || card_poll_result == CARD_STATUS_CHANGED)
            card_menu_state = CARD_MENU_BEGIN_SAVE;
        else if (card_poll_result == CARD_STATUS_UNFORMATTED) {
            if (card_check_retries++ < 3) reset_card_status();
            else {
                card_menu_state = CARD_MENU_CONFIRM_FORMAT;
                card_format_choice = 0;
                card_format_retries = 0;
            }
        }
    } else if (card_menu_state == CARD_MENU_CHECK_LOAD) {
        if (card_poll_result == CARD_STATUS_READY || card_poll_result == CARD_STATUS_CHANGED)
            card_menu_state = CARD_MENU_BEGIN_LOAD;
        else if (card_poll_result == CARD_STATUS_UNFORMATTED) {
            card_operation_result = CARD_RESULT_NO_DATA;
            card_menu_state = CARD_MENU_IDLE;
        }
    } else if (card_menu_state == CARD_MENU_CHECK_OVERWRITE) {
        if (card_poll_result == CARD_STATUS_READY || card_poll_result == CARD_STATUS_CHANGED)
            card_menu_state = CARD_MENU_OVERWRITE;
    } else if (card_menu_state == CARD_MENU_CHECK_FORMAT) {
        if (card_poll_result == CARD_STATUS_READY || card_poll_result == CARD_STATUS_CHANGED)
            card_menu_state = CARD_MENU_IDLE;
        if (card_poll_result == CARD_STATUS_UNFORMATTED) {
            if (card_format_retries++ >= 3) card_menu_state = CARD_MENU_FORMAT;
        }
    } else if (card_menu_state == CARD_MENU_CHECK_FORMATTED) {
        if (card_poll_result == CARD_STATUS_READY || card_poll_result == CARD_STATUS_CHANGED)
            card_menu_state = CARD_MENU_BEGIN_SAVE;
        else if (card_poll_result == CARD_STATUS_UNFORMATTED) {
            card_menu_state = CARD_MENU_CONFIRM_FORMAT;
            card_format_choice = 0;
            card_format_retries = 0;
        }
    }
    switch (card_menu_state) {
    case CARD_MENU_BEGIN_SAVE: case CARD_MENU_OVERWRITE:
        count = card_scan_directory(0,0);
        for (i=0;i<3;i++) {
            free_blocks = card_count_free_blocks(count);
            if (free_blocks) break;
        }
        if (card_directory_has_name_prefix(count,card_game_filename)) {
            if (card_menu_state != CARD_MENU_OVERWRITE) {
                card_menu_state = CARD_MENU_CONFIRM_OVERWRITE;
                break;
            }
            create = 0;
        } else {
            create = 1;
            if (!free_blocks) {
                card_operation_result = CARD_RESULT_FULL;
                card_menu_state = CARD_MENU_IDLE;
                break;
            }
        }
        for (i=8191,p=card_save_buffer+i;i>=0;i--) *p--=0;
        build_card_save_header();
        memcpy(card_save_buffer+512,&display_state,1024);
        memcpy(card_save_buffer+1536,mode_configs,400);
        for (i=512;i<2000;i++) card_save_buffer[2000] += card_save_buffer[i];
        card_save_buffer[2000]++;
        memcpy(card_save_buffer+2001,&display_state,1024);
        memcpy(card_save_buffer+3025,mode_configs,400);
        for (i=2001;i<3500;i++) card_save_buffer[3500] += card_save_buffer[i];
        card_save_buffer[3500]++;
        for (i=0;i<3;i++) {
            if (!card_begin_file_write(0,0,card_game_filename,card_save_buffer,1,create)) break;
        }
        if (i==3) {
            close(card_fd);
            card_operation_result = CARD_RESULT_SAVE_ERROR;
            reset_card_status();
            card_menu_state = CARD_MENU_IDLE;
        } else card_menu_state = CARD_MENU_WAIT_WRITE;
        break;
    case CARD_MENU_BEGIN_LOAD:
        for (i=8191,p=card_save_buffer+i;i>=0;i--) *p--=0;
        for (i=0;i<3;i++) {
            if (!card_begin_file_read(0,0,card_game_filename,card_save_buffer,1)) break;
        }
        if (i==3) {
            close(card_fd);
            card_operation_result = CARD_RESULT_NO_DATA;
            reset_card_status();
            card_menu_state = CARD_MENU_IDLE;
        } else card_menu_state = CARD_MENU_WAIT_READ;
        break;
    case CARD_MENU_FORMAT:
        for (i=0;i<3;i++) {
            result = card_format(0,0);
            if (result != CARD_STATUS_ERROR) break;
        }
        switch (result) {
        case CARD_STATUS_ABSENT: card_menu_state = CARD_MENU_IDLE; break;
        case CARD_EVENT_COMPLETE:
            card_menu_state = CARD_MENU_CHECK_FORMATTED;
            card_last_result = CARD_STATUS_PENDING;
            break;
        case CARD_STATUS_ERROR:
            card_operation_result = CARD_RESULT_FORMAT_ERROR;
            card_menu_state = CARD_MENU_IDLE;
            /* fallthrough */
        default:
            card_operation_result = CARD_RESULT_FORMAT_ERROR;
            card_menu_state = CARD_MENU_IDLE;
        }
        break;
    }
}

/* Finish an asynchronous card write (state 9) or read (state 11). A read
 * accepts the first of the two progress copies whose checksum holds. */
void poll_card_menu_io_completion(void)
{
    int result, i;
    switch (card_menu_state) {
    case CARD_MENU_WAIT_WRITE:
        result = card_poll_software_event();
        if (!result) break;
        close(card_fd);
        if (result == 1) {
            card_operation_result = CARD_RESULT_SAVE_OK;
            card_menu_state = CARD_MENU_IDLE;
        } else if (++card_io_retries >= 3) {
            card_operation_result = CARD_RESULT_SAVE_ERROR;
            reset_card_status();
            card_menu_state = CARD_MENU_IDLE;
        } else card_menu_state = CARD_MENU_OVERWRITE;
        break;
    case CARD_MENU_WAIT_READ:
        result = card_poll_software_event();
        if (!result) break;
        close(card_fd);
        if (result == 1) {
            for (i = 512; i < 2000; i++) card_save_buffer[2000] -= card_save_buffer[i];
            for (i = 2001; i < 3500; i++) card_save_buffer[3500] -= card_save_buffer[i];
            card_save_buffer[2000]--;
            card_save_buffer[3500]--;
            if (card_save_buffer[2000] && card_save_buffer[3500]) {
                if (++card_io_retries >= 3) {
                    card_operation_result = CARD_RESULT_CORRUPT;
                    card_menu_state = CARD_MENU_IDLE;
                } else card_menu_state = CARD_MENU_BEGIN_LOAD;
            } else {
                if (!card_save_buffer[2000]) {
                    memcpy(&display_state, card_save_buffer + 512, 1024);
                    memcpy(mode_configs, card_save_buffer + 1536, 400);
                } else {
                    memcpy(&display_state, card_save_buffer + 2001, 1024);
                    memcpy(mode_configs, card_save_buffer + 3025, 400);
                }
                restore_mode_config_callbacks();
                card_operation_result = CARD_RESULT_LOAD_OK;
                card_menu_state = CARD_MENU_IDLE;
            }
        } else if (++card_io_retries >= 3) {
            card_operation_result = CARD_RESULT_LOAD_ERROR;
            reset_card_status();
            card_menu_state = CARD_MENU_IDLE;
        } else card_menu_state = CARD_MENU_BEGIN_LOAD;
        break;
    }
}

/* Construct the standard 512-byte card header and progress-dependent title. */
struct CARD_HEADER {
	unsigned char id[2], icon_type, blocks;
	char title[64];
	unsigned char zero_fill[28];
	unsigned long palette[8];
	unsigned long icons[3][32];
};
static void append_card_title_character(unsigned char c, char *out);

/* Append a rank digit 0-4 as its full-width grade letter X, A, B, C or D. */
#define APPEND_RANK_DIGIT(out, digit) \
	switch (digit) { \
	case 0: strcat(out, "\x82\x77"); break; \
	case 1: strcat(out, "\x82\x60"); break; \
	case 2: strcat(out, "\x82\x61"); break; \
	case 3: strcat(out, "\x82\x62"); break; \
	case 4: strcat(out, "\x82\x63"); break; \
	}

void build_card_save_header(void)
{
	struct CARD_HEADER header;
	char digits[200 + 1];
	int cleared, perfect, all = 0;
	int i = 63;
	char *cursor = header.title + 63;
	char *clear_cursor;
	header.id[0] = 'S';
	header.id[1] = 'C';
	header.icon_type = DD_CARD_ICON_TYPE;
	header.blocks = 1;
	for (; i >= 0; i--) *cursor-- = 0;
	strcpy(header.title, card_title_prefix);
	cleared = 0;
	perfect = 0;
	for (i = 0; i < 100; i++) {
		if (display_state.enabled[i] == 2) cleared++;
		if (display_state.enabled[i] < 0) { cleared++; perfect++; }
	}
	if (!cleared) {
		/* full-width " Alea jacta est!" */
		strcat(header.title, "\x81\x40\x82\x60\x82\x8c\x82\x85\x82\x81\x81\x40\x82\x8a\x82\x81\x82\x83\x82\x94\x82\x81\x81\x40\x82\x85\x82\x93\x82\x94\x81\x49");
	} else {
		strcat(header.title, "\x81\x40"); /* full-width space */
		i = display_state.times[0];
		APPEND_RANK_DIGIT(header.title, i / 100);
		i %= 100;
		APPEND_RANK_DIGIT(header.title, i / 10);
		i %= 10;
		APPEND_RANK_DIGIT(header.title, i);
		strcat(header.title, "\x81\x40");
		CARD_APPEND_PROGRESS_TITLE(header.title, digits, cleared, perfect, all);
		if (display_state.times[0] == 0 && perfect >= 1000) /* " No Dice!" */
			strcat(header.title, "\x81\x40\x82\x6d\x82\x8f\x81\x40\x82\x63\x82\x89\x82\x83\x82\x85\x81\x49");
		else if (display_state.times[0] == 0 || perfect >= 1000) /* " WH Master!" */
			strcat(header.title, "\x81\x40\x82\x77\x82\x68\x81\x40\x82\x6c\x82\x81\x82\x93\x82\x94\x82\x85\x82\x92\x81\x49");
		else if (display_state.times[0] < 100 || all == 1000) /* " Superior!" */
			strcat(header.title, "\x81\x40\x82\x72\x82\x95\x82\x90\x82\x85\x82\x92\x82\x89\x82\x8f\x82\x92\x81\x49");
	}
	for (i = 27, clear_cursor = (char *)header.zero_fill + 27; i >= 0; i--) *clear_cursor-- = 0;
	memcpy(header.palette, card_icon_palette, 32);
	memcpy(header.icons[0], card_icon_frames[0], 128);
	if (header.icon_type >= 0x12) memcpy(header.icons[1], card_icon_frames[1], 128);
	if (header.icon_type >= 0x13) memcpy(header.icons[2], card_icon_frames[2], 128);
	memcpy(card_save_buffer, &header, 512);
}

/* Blink counter of the option-menu card screen's overwrite prompt. */
static int card_option_pulse = 0;

/* The option menu's MEMORY CARD screen: SAVE/LOAD/EXIT with the cursor on
 * selection, then the prompt or result of the card operation. */
void draw_memory_card_menu(short selection, GsOT *ot)
{
    CARD_DECL_MENU_LABELS;
    short r, g, b;
    short n = 0;
    int shade;
    card_option_pulse++;
    shade = card_absolute(rcos((card_option_pulse / 2) * 64) / 128);
    draw_scaled_effect_square(0, 0, 8192, 128, ot);
    CARD_DRAW_OPTION_BANNER(ot);
    draw_scaled_text(-100, -100, MENU_CAPTION(39, "MEMORY CARD"), 4096, 0, ot, 0);
    compute_menu_cycling_rgb(&r, &g, &b);
    draw_scaled_text_rgb(-256, -40, "OPTION", 3276, r, g, b, ot);
    draw_oriented_indicator(-90, selection * 36 - 40 + (selection >= 2 ? 10 : 0), ot, 4096, 1, active_player);
    for (; n < 3; n++) {
        if (n == selection) {
            draw_scaled_text(-50, n * 36 - 40 + (n == 2 ? 10 : 0), MENU_CAPTION(43+n, labels[n]), 4915, 0, ot, 4);
            CARD_DRAW_LABEL_SHADOW(n, labels, ot);
        } else {
            draw_scaled_text(-50, n * 36 - 40 + (n == 2 ? 10 : 0), MENU_CAPTION(43+n, labels[n]), 4096, 0, ot, 5);
        }
    }
    if (card_operation_result == CARD_RESULT_PENDING) {
        if (card_menu_state == CARD_MENU_WAIT_WRITE) {
            CARD_STATUS(CARD_MSG_SAVING, -140, "SAVING NOW", ot);
        } else if (card_menu_state == CARD_MENU_WAIT_READ) {
            CARD_STATUS(CARD_MSG_LOADING, -140, "LOADING NOW", ot);
        } else if (card_menu_state == CARD_MENU_CONFIRM_OVERWRITE) {
            CARD_DRAW_OPT_OVERWRITE(ot, shade);
        } else if (card_menu_state == CARD_MENU_CONFIRM_FORMAT) {
            CARD_DRAW_OPT_FORMAT(ot);
        } else {
            switch (card_last_result) {
            case CARD_STATUS_PENDING:
                if (card_menu_state) {
                    CARD_STATUS(CARD_MSG_CHECKING, -140, "CHECKING[[[[[", ot);
                } else {
                    DD_DRAW_PRESS_PROMPT(ot, "PRESS ;");
                }
                break;
            case CARD_STATUS_UNFORMATTED: case CARD_STATUS_READY: case CARD_STATUS_CHANGED:
                CARD_DRAW_PRESS_PROMPT_IF_IDLE(ot);
                if (card_menu_state == CARD_MENU_CHECK_FORMAT)
                    CARD_STATUS(CARD_MSG_FORMATTING, -140, "FORMATTING NOW", ot);
                break;
            case CARD_STATUS_ABSENT:
                CARD_STATUS(CARD_MSG_INSERT, -160, "INSERT MEMORY CARD ", ot);
                DD_DRAW_PRESS_PROMPT(ot, "PRESS ;");
                break;
            case CARD_STATUS_ERROR:
                CARD_STATUS(CARD_MSG_SLOT_ERROR, -140, "SLOT TRANS ERROR", ot);
                break;
            }
        }
    } else {
        switch (card_operation_result) {
        case CARD_RESULT_SAVE_OK:
            CARD_STATUS(CARD_MSG_SAVED, -140, "SAVE FINISHED", ot);
            break;
        case CARD_RESULT_LOAD_OK:
            CARD_STATUS(CARD_MSG_LOADED, -140, "LOAD FINISHED", ot);
            break;
        case CARD_RESULT_NO_DATA:
            CARD_STATUS(CARD_MSG_NO_DATA, -140, "NO GAME DATA", ot);
            break;
        case CARD_RESULT_FULL:
            CARD_STATUS(CARD_MSG_FULL, -170, "MEMORY CARD IS FULL", ot);
            break;
        case CARD_RESULT_SAVE_ERROR:
            CARD_STATUS(CARD_MSG_SAVE_ERROR, -140, "SAVE ERROR", ot);
            break;
        case CARD_RESULT_LOAD_ERROR:
            CARD_STATUS(CARD_MSG_LOAD_ERROR, -140, "LOAD ERROR", ot);
            break;
        case CARD_RESULT_FORMAT_ERROR:
            CARD_STATUS(CARD_MSG_FORMAT_ERROR, -140, "FORMAT ERROR", ot);
            break;
        case CARD_RESULT_CORRUPT:
            CARD_STATUS(CARD_MSG_BROKEN, -140, "DATA BROKEN", ot);
            break;
        default:
            CARD_DRAW_UNKNOWN_RESULT(-140, ot);
            break;
        }
    }
}

/* Install each game's die-update, victory and drawing callbacks. */

static inline void set_callbacks(struct PLAYER_CONFIG *mode,
	int (*update_die)(int), int (*update)(void),
	void (*draw)(GsOT *), void (*draw_overlay)(GsOT *))
{
	mode->update_die = update_die;
	mode->update = update;
	mode->draw = draw;
	mode->draw_overlay = draw_overlay;
}

void restore_mode_config_callbacks(void)
{
	set_callbacks(mode_configs, update_trial_die_spawn_and_warning_music, check_trial_stage_completion, draw_score_hud_pass, draw_score_and_join_hud_layer);
	set_callbacks(mode_configs + 1, update_fixed_interval_die_spawn, determine_two_player_round_result, draw_battle_hud_effects_pass, draw_clock_and_slot_hud);
	set_callbacks(mode_configs + 2, update_multiplayer_interior_die_spawn, check_last_surviving_player, draw_puzzle_hud_pass, draw_player_status_and_clock_hud);
	set_callbacks(mode_configs + 3, noop_die_update, check_round_end_and_update_player_audio, draw_minimal_hud_pass, draw_puzzle_progress_hud);
}

/* Append a supported card-name character in the original full-width encoding. */
static void append_card_title_character(unsigned char c, char *out)
{
	switch (c) {
	case '0': strcat(out, "\x82\x4f"); break;
	case '1': strcat(out, "\x82\x50"); break;
	case '2': strcat(out, "\x82\x51"); break;
	case '3': strcat(out, "\x82\x52"); break;
	case '4': strcat(out, "\x82\x53"); break;
	case '5': strcat(out, "\x82\x54"); break;
	case '6': strcat(out, "\x82\x55"); break;
	case '7': strcat(out, "\x82\x56"); break;
	case '8': strcat(out, "\x82\x57"); break;
	case '9': strcat(out, "\x82\x58"); break;
	case ' ': strcat(out, "\x81\x40"); break;
	case 'A': strcat(out, "\x82\x60"); break;
	case 'B': strcat(out, "\x82\x61"); break;
	case 'C': strcat(out, "\x82\x62"); break;
	case 'D': strcat(out, "\x82\x63"); break;
	case 'E': strcat(out, "\x82\x64"); break;
	case 'F': strcat(out, "\x82\x65"); break;
	case 'G': strcat(out, "\x82\x66"); break;
	case 'H': strcat(out, "\x82\x67"); break;
	case 'I': strcat(out, "\x82\x68"); break;
	case 'J': strcat(out, "\x82\x69"); break;
	case 'K': strcat(out, "\x82\x6a"); break;
	case 'L': strcat(out, "\x82\x6b"); break;
	case 'M': strcat(out, "\x82\x6c"); break;
	case 'N': strcat(out, "\x82\x6d"); break;
	case 'O': strcat(out, "\x82\x6e"); break;
	case 'P': strcat(out, "\x82\x6f"); break;
	case 'Q': strcat(out, "\x82\x70"); break;
	case 'R': strcat(out, "\x82\x71"); break;
	case 'S': strcat(out, "\x82\x72"); break;
	case 'T': strcat(out, "\x82\x73"); break;
	case 'U': strcat(out, "\x82\x74"); break;
	case 'V': strcat(out, "\x82\x75"); break;
	case 'W': strcat(out, "\x82\x76"); break;
	case 'X': strcat(out, "\x82\x77"); break;
	case 'Y': strcat(out, "\x82\x78"); break;
	case 'Z': strcat(out, "\x82\x79"); break;
	case '[': strcat(out, "\x81\x44"); break;
	case '\\': strcat(out, "\x81\x7c"); break;
	case ']': strcat(out, "\x81\x7e"); break;
	case '^': strcat(out, "\x81\x5e"); break;
	case '_': strcat(out, "\x81\x87"); break;
	}
}

/* Run the interactive memory-card save and format dialog state machine. */
void run_card_save_dialog(void)
{
	int started = 0;
	int active, i;

	start_effect_fade();
	card_poll_result = CARD_STATUS_PENDING;
	card_last_result = CARD_STATUS_PENDING;
	card_menu_state = CARD_MENU_IDLE;
	card_menu_counter = 0;
	card_operation_result = CARD_RESULT_PENDING;
	if (!poll_game_continue()) return;
	card_noop();
	for (;;) {
		poll_game_continue();
		if (card_menu_state == CARD_MENU_IDLE) {
			if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM)) {
				card_operation_result = CARD_RESULT_PENDING;
				play_demo_sound_effect(0x21);
				started = 1;
				card_check_retries = 0;
				card_io_retries = 0;
				card_menu_state = CARD_MENU_CHECK_SAVE;
			}
			if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
				play_demo_sound_effect(0x22);
				break;
			}
		}
		if (card_menu_state == CARD_MENU_CONFIRM_OVERWRITE) {
			if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM)) {
				play_demo_sound_effect(0x21);
				card_menu_state = CARD_MENU_CHECK_OVERWRITE;
			}
			if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
				play_demo_sound_effect(0x22);
				card_menu_state = CARD_MENU_IDLE;
			}
		}
		if (card_menu_state == CARD_MENU_CONFIRM_FORMAT) {
			if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) && card_format_choice) {
				play_demo_sound_effect(0x21);
				card_menu_state = CARD_MENU_CHECK_FORMAT;
			} else if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) && !card_format_choice) {
				play_demo_sound_effect(0x22);
				card_menu_state = CARD_MENU_IDLE;
			} else if (player_pad_just_pressed(active_player, 0x2000) && card_format_choice) {
				play_demo_sound_effect(0x1f);
				card_format_choice = 0;
			} else if (player_pad_just_pressed(active_player, 0x8000) && !card_format_choice) {
				play_demo_sound_effect(0x1f);
				card_format_choice = 1;
			} else if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
				play_demo_sound_effect(0x22);
				card_menu_state = CARD_MENU_IDLE;
			}
		}
		if (card_menu_state == CARD_MENU_IDLE || card_menu_state == CARD_MENU_CONFIRM_OVERWRITE || card_menu_state == CARD_MENU_CONFIRM_FORMAT ||
		    card_menu_state == CARD_MENU_CHECK_SAVE || card_menu_state == CARD_MENU_CHECK_OVERWRITE || card_menu_state == CARD_MENU_CHECK_FORMAT || card_menu_state == CARD_MENU_CHECK_FORMATTED) {
			card_poll_result = card_poll_status(0, 0);
			if (card_poll_result) card_last_result = card_poll_result;
			else if (card_get_status() == 2) card_last_result = CARD_STATUS_PENDING;
			if (card_poll_result == CARD_STATUS_ABSENT) {
				card_menu_state = CARD_MENU_IDLE;
				if (card_operation_result == CARD_RESULT_SAVE_OK || card_operation_result == CARD_RESULT_NO_DATA || card_operation_result == CARD_RESULT_FULL)
					card_operation_result = CARD_RESULT_PENDING;
			}
		}
		active = GsGetActiveBuff();
		GsSetWorkBase(packets[active]);
		GsClearOt(0, 0, &ordering_tables[active]);
		start_card_menu_operation();
		poll_card_menu_io_completion();
		if (card_operation_result == CARD_RESULT_SAVE_OK) {
			for (i = 0; i < 20; i++) {
				draw_card_save_dialog_status(&ordering_tables[active], started);
				draw_card_status_panel(&ordering_tables[active]);
				VSync(0);
				ResetGraph(1);
				GsSwapDispBuff();
				GsDrawOt(&ordering_tables[active]);
				active = GsGetActiveBuff();
				GsSetWorkBase(packets[active]);
				GsClearOt(0, 0, &ordering_tables[active]);
			}
			VSync(0);
			ResetGraph(1);
			GsSwapDispBuff();
			GsDrawOt(&ordering_tables[active]);
			break;
		}
		if (card_menu_state == CARD_MENU_IDLE || card_menu_state == CARD_MENU_CHECK_SAVE) {
			CARD_DRAW_ASK_SAVE(&ordering_tables[active]);
		}
		if (card_menu_state == CARD_MENU_CHECK_FORMAT) {
			CARD_DRAW_CHECK_FORMAT(&ordering_tables[active]);
		} else draw_card_save_dialog_status(&ordering_tables[active], started);
		if (started == 1) {
			draw_card_status_panel(&ordering_tables[active]);
		}
		VSync(0);
		ResetGraph(1);
		GsSwapDispBuff();
		GsDrawOt(&ordering_tables[active]);
	}
}

/* Flashing overwrite prompt and card-operation result messages. */
static int card_menu_pulse = 0;

void draw_card_save_dialog_status(GsOT *ot, int started)
{
	int shade;
	if (card_operation_result == CARD_RESULT_PENDING) {
		if (card_menu_state == CARD_MENU_WAIT_WRITE) {
			CARD_STATUS(CARD_MSG_STATUS_SAVING, -150, "SAVING NOW", ot);
		} else if (card_menu_state == CARD_MENU_CONFIRM_OVERWRITE || card_menu_state == CARD_MENU_CHECK_OVERWRITE) {
			CARD_DRAW_DATA_EXIST(ot);
			card_menu_pulse++;
			shade = card_absolute(rcos((card_menu_pulse / 2) * 64) / 128);
			CARD_DRAW_ASK_OVERWRITE(ot, shade);
		} else if (card_menu_state == CARD_MENU_CONFIRM_FORMAT) {
			CARD_DRAW_CONFIRM_FORMAT(ot);
		} else if (started == 1) {
			if (card_menu_state == CARD_MENU_IDLE) {
				switch (card_last_result) {
				case CARD_STATUS_PENDING:
					CARD_STATUS(CARD_MSG_STATUS_CHECKING, -150, "CHECKING[[[[[", ot);
					break;
				case CARD_STATUS_UNFORMATTED: case CARD_STATUS_READY: case CARD_STATUS_CHANGED:
					CARD_STATUS(CARD_MSG_SELECT, -150, "PLEASE SELECT ", ot);
					break;
				case CARD_STATUS_ABSENT:
					CARD_STATUS(CARD_MSG_STATUS_INSERT, -160, "INSERT MEMORY CARD ", ot);
					break;
				case CARD_STATUS_ERROR:
					CARD_STATUS(CARD_MSG_STATUS_SLOT_ERROR, -150, "SLOT TRANS ERROR", ot);
					break;
				}
			} else {
				switch (card_last_result) {
				case CARD_STATUS_PENDING:
					CARD_STATUS(CARD_MSG_STATUS_CHECKING, -150, "CHECKING[[[[[", ot);
					break;
				case CARD_STATUS_UNFORMATTED: case CARD_STATUS_READY: case CARD_STATUS_CHANGED:
					CARD_DRAW_EMPTY_STATUS(ot);
					break;
				case CARD_STATUS_ABSENT:
					CARD_STATUS(CARD_MSG_STATUS_INSERT, -160, "INSERT MEMORY CARD ", ot);
					break;
				case CARD_STATUS_ERROR:
					CARD_STATUS(CARD_MSG_STATUS_SLOT_ERROR, -150, "SLOT TRANS ERROR", ot);
					break;
				}
			}
		}
	} else {
		switch (card_operation_result) {
		case CARD_RESULT_SAVE_OK:
			CARD_STATUS(CARD_MSG_STATUS_SAVED, -150, "SAVE FINISHED", ot);
			break;
		case CARD_RESULT_FULL:
			CARD_DRAW_STATUS_FULL(ot);
			break;
		case CARD_RESULT_SAVE_ERROR:
			CARD_STATUS(CARD_MSG_STATUS_SAVE_ERROR, -150, "SAVE ERROR", ot);
			break;
		case CARD_RESULT_FORMAT_ERROR:
			CARD_STATUS(CARD_MSG_STATUS_FORMAT_ERROR, -150, "FORMAT ERROR", ot);
			break;
		default:
			CARD_DRAW_UNKNOWN_RESULT(-150, ot);
			break;
		}
	}
}
