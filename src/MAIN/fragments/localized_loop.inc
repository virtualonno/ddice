/* Localized entry unit. The card prompts read active_player through gp,
 * and their switch table follows the simulator test strings. Keep the
 * state, dispatcher and frame loop in one translation unit, in that order. */
#include "dd/state.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/locale.h"

#define FRAMES_PER_SECOND 50
#define INITIAL_SPEED 65
#define MIN_SPEED 60
#define MAX_SPEED 238
#include "system_state.inc"
#include "dd/card.h"
#include DD_MENU_TEXT_FILE


/* A translated bank is copied onto the stack. The English prompts are
 * instead composed from literals, sometimes one word at a time. */
#define CARD_ROW(id) (CARD_ROWS ? labels.line[id] : 0)
#define PROMPT(id) caption(CARD_ROW(id), id)

/* The caller supplies a colour, a pulse amplitude, a format choice or
 * a count of translucent panel passes according to the message. */
void draw_card_message(int message_arg, GsOT *ot, int value_arg)
{
    short message = message_arg;
    short value = value_arg;
    short i;
    CARD_CAPTIONS labels;

    if (CARD_ROWS) labels = *card_caption_table();

    /* Slots 1 and 23 have no drawing command in the jump table. */
    switch (message) {
    case CARD_MSG_AUTO_TITLE:
        if (SPLIT_TITLE) {
            draw_scaled_text(-290, 160, PROMPT(CARD_AUTO_TITLE), 0xb33, 0, ot, value);
            draw_scaled_text(-74, 160, PROMPT(CARD_AUTO_SUBTITLE), 0xb33, 0, ot, value);
        } else if (TITLE_SCALE == 0xb33) {
            draw_scaled_text(-290, 160, PROMPT(CARD_AUTO_TITLE), 0xb33, 0, ot, value);
        } else {
            draw_stretched_text(-290, 160, PROMPT(CARD_AUTO_TITLE), TITLE_SCALE, 0xb33, 0, ot, value);
        }
        break;
    case CARD_MSG_AUTO_LOADING:
        if (LOADING_PREFIX)
            draw_scaled_text(-100, 190, caption(0, CARD_DOTS), 0xb33, 0, ot, 5);
        draw_scaled_text(LOADING_TEXT_X, 190, PROMPT(CARD_NOW_LOADING), 0xb33, 0, ot, 5);
        break;
    case CARD_MSG_AUTO_NO_CARD:
        if (LOADING_PREFIX)
            draw_scaled_text(NO_CARD_X, 190, caption(0, CARD_DOTS), 0xb33, 0, ot, 5);
        draw_scaled_text(NO_CARD_TEXT_X, 190, PROMPT(CARD_NO_CARD), 0xb33, 0, ot, 5);
        break;
    case CARD_MSG_AUTO_NO_DATA:
        if (LOADING_PREFIX)
            draw_scaled_text(-100, 190, caption(0, CARD_DOTS), 0xb33, 0, ot, 5);
        draw_scaled_text(LOADING_TEXT_X, 190, caption(CARD_ROW(CARD_NO_DATA), CARD_AUTO_NO_DATA), 0xb33, 0, ot, 5);
        break;
    case CARD_MSG_AUTO_ERROR:
        if (FAILURE_LINES == 2) {
            draw_scaled_text(-280, 190, PROMPT(CARD_FAILED), 0xb33, 0, ot, 5);
            draw_scaled_text(FAILURE_PREFIX_X, 220, caption(0, CARD_DOTS), 0xb33, 0, ot, 5);
            draw_scaled_text(FAILURE_PREFIX_X + 91, 220, PROMPT(CARD_LOAD_ERROR), 0xb33, 0, ot, 5);
        } else {
            draw_scaled_text(-280, 190, PROMPT(CARD_FAILED_LOAD), 0xb33, 0, ot, FAILURE_COLOR);
        }
        break;
    case CARD_MSG_AUTO_BROKEN:
        if (FAILURE_LINES == 2) {
            draw_scaled_text(-280, 190, PROMPT(CARD_FAILED), 0xb33, 0, ot, 5);
            draw_scaled_text(FAILURE_PREFIX_X, 220, caption(0, CARD_DOTS), 0xb33, 0, ot, 5);
            draw_scaled_text(FAILURE_PREFIX_X + 91, 220, PROMPT(CARD_BROKEN), 0xb33, 0, ot, 5);
        } else {
            draw_scaled_text(-280, 190, PROMPT(CARD_FAILED_BROKEN), 0xb33, 0, ot, FAILURE_COLOR);
        }
        break;
    case CARD_MSG_SAVING:
        draw_scaled_text(-140, 160, PROMPT(CARD_SAVING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_LOADING:
        draw_scaled_text(-140, 160, PROMPT(CARD_LOADING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_OVERWRITE:
        draw_scaled_text_rgb(-170, 160, PROMPT(CARD_OVERWRITE), 4096, value * 2 + 48, value + 16, value + 16, ot);
        draw_scaled_text(OVERWRITE_BUTTON_X, OVERWRITE_BUTTON_Y, PROMPT(CARD_BUTTONS), 4096, 0, ot, 3);
        break;
    case CARD_MSG_FORMAT:
        draw_scaled_text(WARNING_X, 130, PROMPT(CARD_UNFORMATTED), 3072, 0, ot, 0);
        draw_scaled_text(FORMAT_X, FORMAT_Y, PROMPT(CARD_FORMAT), 4096, 0, ot, 4);
        if (value) {
            draw_scaled_text(YES_X, FORMAT_Y, PROMPT(CARD_YES), 4096, 0, ot, 0);
            draw_scaled_text(NO_X, FORMAT_Y, PROMPT(CARD_NO), 4096, 0, ot, 3);
            draw_oriented_indicator(YES_X - CURSOR_OFFSET, FORMAT_Y, ot, 4096, 1, active_player);
        } else {
            draw_scaled_text(YES_X, FORMAT_Y, PROMPT(CARD_YES), 4096, 0, ot, 3);
            draw_scaled_text(NO_X, FORMAT_Y, PROMPT(CARD_NO), 4096, 0, ot, 0);
            draw_oriented_indicator(NO_X - CURSOR_OFFSET, FORMAT_Y, ot, 4096, 1, active_player);
        }
        break;
    case CARD_MSG_CHECKING:
        draw_scaled_text(-140, 160, PROMPT(CARD_CHECKING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_FORMATTING:
        draw_scaled_text(-140, 160, PROMPT(CARD_FORMATTING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_INSERT:
        if (INSERT_SCALE == 4096) {
            draw_scaled_text(INSERT_X, 160, PROMPT(CARD_INSERT), 4096, 0, ot, 0);
        } else {
            draw_stretched_text(INSERT_X, 160, PROMPT(CARD_INSERT), INSERT_SCALE, 4096, 0, ot, 0);
        }
        break;
    case CARD_MSG_SLOT_ERROR:
        draw_scaled_text(SLOT_ERROR_X, 160, PROMPT(CARD_SLOT_ERROR), 4096, 0, ot, 0);
        break;
    case CARD_MSG_SAVED:
        draw_scaled_text(SAVED_X, 160, PROMPT(CARD_SAVED), 4096, 0, ot, 0);
        break;
    case CARD_MSG_LOADED:
        draw_scaled_text(-140, 160, PROMPT(CARD_LOADED), 4096, 0, ot, 0);
        break;
    case CARD_MSG_NO_DATA:
        draw_scaled_text(-140, 160, PROMPT(CARD_NO_DATA), 4096, 0, ot, 0);
        break;
    case CARD_MSG_FULL:
        draw_scaled_text(FULL_X, 160, PROMPT(CARD_FULL), 4096, 0, ot, 0);
        break;
    case CARD_MSG_SAVE_ERROR:
        draw_scaled_text(ERROR_X, 160, PROMPT(CARD_SAVE_ERROR), 4096, 0, ot, 0);
        break;
    case CARD_MSG_LOAD_ERROR:
        draw_scaled_text(ERROR_X, 160, PROMPT(CARD_LOAD_ERROR), 4096, 0, ot, 0);
        break;
    case CARD_MSG_FORMAT_ERROR:
        draw_scaled_text(FORMAT_ERROR_X, 160, PROMPT(CARD_FORMAT_ERROR), 4096, 0, ot, 0);
        break;
    case CARD_MSG_BROKEN:
        draw_scaled_text(FORMAT_ERROR_X, 160, PROMPT(CARD_BROKEN), 4096, 0, ot, 0);
        break;
    case CARD_MSG_STATUS_PANEL:
        for (i = 0; i < value; i++)
            draw_fading_cursor_box(PANEL_X, 135, 310 - PANEL_X, 50, ot);
        break;
    case CARD_MSG_DIALOG_PANEL:
        for (i = 0; i < value; i++)
            draw_fading_cursor_box(-DIALOG_HALF_WIDTH, -50, DIALOG_HALF_WIDTH * 2, 100, ot);
        break;
    case CARD_MSG_ASK_SAVE:
        if (SAVE_QUESTION_SCALE == 4096) {
            draw_scaled_text(SAVE_QUESTION_X, -20, PROMPT(CARD_SAVE_QUESTION), 4096, 0, ot, 4);
        } else {
            draw_stretched_text(SAVE_QUESTION_X, -20, PROMPT(CARD_SAVE_QUESTION), SAVE_QUESTION_SCALE, 4096, 0, ot, 0);
        }
        draw_scaled_text(-104, 20, caption(CARD_ROW(CARD_BUTTONS), CARD_SAVE_BUTTONS), 4096, 0, ot, 3);
        break;
    case CARD_MSG_ASK_FORMAT:
        draw_scaled_text(DIALOG_FORMAT_X, -20, PROMPT(CARD_FORMAT), 4096, 0, ot, 1);
        if (value) {
            draw_scaled_text(-104 + CURSOR_OFFSET, 20, PROMPT(CARD_YES), 4096, 0, ot, 0);
            draw_scaled_text(52 + CURSOR_OFFSET, 20, PROMPT(CARD_NO), 4096, 0, ot, 3);
            draw_oriented_indicator(-104, 20, ot, 4096, 1, active_player);
        } else {
            draw_scaled_text(-104 + CURSOR_OFFSET, 20, PROMPT(CARD_YES), 4096, 0, ot, 3);
            draw_scaled_text(52 + CURSOR_OFFSET, 20, PROMPT(CARD_NO), 4096, 0, ot, 0);
            draw_oriented_indicator(52, 20, ot, 4096, 1, active_player);
        }
        break;
    case CARD_MSG_STATUS_FORMATTING:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_FORMATTING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_STATUS_SAVING:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_SAVING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_ASK_OVERWRITE:
        if (EXISTS_SCALE == 4096) {
            draw_scaled_text(EXISTS_X, 160, PROMPT(CARD_EXISTS), 4096, 0, ot, 0);
        } else {
            draw_stretched_text(EXISTS_X, 160, PROMPT(CARD_EXISTS), EXISTS_SCALE, 4096, 0, ot, 0);
        }
        draw_scaled_text_rgb(DIALOG_OVERWRITE_X, -20, PROMPT(CARD_OVERWRITE), 4096,
                      value * 2 + 48, value + 16, value + 16, ot);
        draw_scaled_text(-104, 20, caption(CARD_ROW(CARD_BUTTONS), CARD_SAVE_BUTTONS), 4096, 0, ot, 3);
        break;
    case CARD_MSG_WARN_FORMAT:
        if (SPLIT_TITLE) {
            draw_scaled_text(-165, 160, PROMPT(CARD_MEMORY), 0xb33, 0, ot, 0);
            draw_scaled_text(-48, 160, PROMPT(CARD_WORD_CARD), 0xb33, 0, ot, 0);
            draw_scaled_text(33, 160, PROMPT(CARD_IS), 0xb33, 0, ot, 0);
            draw_scaled_text(78, 160, PROMPT(CARD_NOT), 0xb33, 0, ot, 0);
            draw_scaled_text(141, 160, PROMPT(CARD_FORMATTED), 0xb33, 0, ot, 0);
        } else {
            if (WARNING_SCALE == 0xb33) {
                draw_scaled_text(DIALOG_WARNING_X, 160, PROMPT(CARD_UNFORMATTED), 0xb33, 0, ot, 0);
            } else {
                draw_stretched_text(DIALOG_WARNING_X, 160, PROMPT(CARD_UNFORMATTED), WARNING_SCALE, 3276, 0, ot, 0);
            }
        }
        break;
    case CARD_MSG_STATUS_CHECKING:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_CHECKING), 4096, 0, ot, 0);
        break;
    case CARD_MSG_SELECT:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_SELECT), 4096, 0, ot, 0);
        break;
    case CARD_MSG_STATUS_INSERT:
        if (DIALOG_INSERT_SCALE != 4096) {
            draw_stretched_text(DIALOG_INSERT_X, 160, PROMPT(CARD_INSERT), DIALOG_INSERT_SCALE, 4096, 0, ot, 0);
        } else {
            draw_scaled_text(-160, 160, PROMPT(CARD_INSERT), 4096, 0, ot, 0);
        }
        break;
    case CARD_MSG_STATUS_SLOT_ERROR:
        if (DIALOG_SLOT_SCALE == 4096) {
            draw_scaled_text(STATUS_X, 160, PROMPT(CARD_SLOT_ERROR), 4096, 0, ot, 0);
        } else {
            draw_stretched_text(-165, 160, PROMPT(CARD_SLOT_ERROR), DIALOG_SLOT_SCALE, 4096, 0, ot, 0);
        }
        break;
    case CARD_MSG_STATUS_SAVED:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_SAVED), 4096, 0, ot, 0);
        break;
    case CARD_MSG_STATUS_FULL:
        if (SPLIT_TITLE) {
            draw_scaled_text(-160, 160, PROMPT(CARD_MEMORY), 4096, 0, ot, 0);
            draw_scaled_text(14, 160, PROMPT(CARD_WORD_CARD), 4096, 0, ot, 0);
            draw_scaled_text(136, 160, PROMPT(CARD_IS), 4096, 0, ot, 0);
            draw_scaled_text(206, 160, PROMPT(CARD_FULL_WORD), 4096, 0, ot, 0);
        } else {
            if (DIALOG_FULL_SCALE == 4096) {
                draw_scaled_text(DIALOG_FULL_X, 160, PROMPT(CARD_FULL), 4096, 0, ot, 0);
            } else {
                draw_stretched_text(DIALOG_FULL_X, 160, PROMPT(CARD_FULL), DIALOG_FULL_SCALE, 4096, 0, ot, 0);
            }
        }
        break;
    case CARD_MSG_STATUS_SAVE_ERROR:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_SAVE_ERROR), 4096, 0, ot, 0);
        break;
    case CARD_MSG_STATUS_FORMAT_ERROR:
        draw_scaled_text(STATUS_X, 160, PROMPT(CARD_FORMAT_ERROR), 4096, 0, ot, 0);
        break;
    }
}

#undef PROMPT
#undef CARD_ROW

/* Locale-dependent halfword following the final card literal. */
short card_text_width = CARD_TEXT_WIDTH;
