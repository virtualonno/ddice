/* Memory-card event control, file I/O, localized card messages, and save-dialog UI. */
#ifndef DD_CARD_H
#define DD_CARD_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libapi.h>

enum {
    CARD_STEP_INFO = 0,
    CARD_STEP_WAIT_INFO = 1,
    CARD_STEP_LOAD = 2,
    CARD_STEP_WAIT_LOAD = 3,
    CARD_STEP_PUBLISH = 4
};

enum {
    CARD_EVENT_PENDING = 0,
    CARD_EVENT_COMPLETE = 1,
    CARD_EVENT_ERROR = 2,
    CARD_EVENT_TIMEOUT = 3,
    CARD_EVENT_NEW_CARD = 4
};

enum {
    CARD_STATUS_ERROR = -3,
    CARD_STATUS_UNFORMATTED = -2,
    CARD_STATUS_ABSENT = -1,
    CARD_STATUS_PENDING = 0,
    CARD_STATUS_READY = 1,
    CARD_STATUS_CHANGED = 2
};

enum {
    CARD_MENU_IDLE = 0,
    CARD_MENU_CHECK_SAVE = 1,
    CARD_MENU_CHECK_LOAD = 2,
    CARD_MENU_CHECK_OVERWRITE = 3,
    CARD_MENU_CHECK_FORMAT = 4,
    CARD_MENU_CHECK_FORMATTED = 5,
    CARD_MENU_CONFIRM_OVERWRITE = 6,
    CARD_MENU_CONFIRM_FORMAT = 7,
    CARD_MENU_BEGIN_SAVE = 8,
    CARD_MENU_WAIT_WRITE = 9,
    CARD_MENU_BEGIN_LOAD = 10,
    CARD_MENU_WAIT_READ = 11,
    CARD_MENU_FORMAT = 12,
    CARD_MENU_OVERWRITE = 13
};

enum {
    CARD_RESULT_PENDING = -1,
    CARD_RESULT_NO_CARD = 2,
    CARD_RESULT_SAVE_OK = 4,
    CARD_RESULT_LOAD_OK = 6,
    CARD_RESULT_NO_DATA = 9,
    CARD_RESULT_FULL = 10,
    CARD_RESULT_SAVE_ERROR = 11,
    CARD_RESULT_LOAD_ERROR = 12,
    CARD_RESULT_FORMAT_ERROR = 13,
    CARD_RESULT_CORRUPT = 15
};

enum {
    CARD_AUTOLOAD_INIT = 0,
    CARD_AUTOLOAD_POLLING = 1,
    CARD_AUTOLOAD_DONE = 2,
    CARD_AUTOLOAD_FAILED = 3
};

/* Message numbers passed to the localized card renderer. A status strip
 * and a modal dialog can display different versions of the same prompt. */
enum CARD_MESSAGE {
    CARD_MSG_AUTO_TITLE,
    CARD_MSG_UNUSED,
    CARD_MSG_AUTO_LOADING,
    CARD_MSG_AUTO_NO_CARD,
    CARD_MSG_AUTO_NO_DATA,
    CARD_MSG_AUTO_ERROR,
    CARD_MSG_AUTO_BROKEN,
    CARD_MSG_SAVING,
    CARD_MSG_LOADING,
    CARD_MSG_OVERWRITE,
    CARD_MSG_FORMAT,
    CARD_MSG_CHECKING,
    CARD_MSG_FORMATTING,
    CARD_MSG_INSERT,
    CARD_MSG_SLOT_ERROR,
    CARD_MSG_SAVED,
    CARD_MSG_LOADED,
    CARD_MSG_NO_DATA,
    CARD_MSG_FULL,
    CARD_MSG_SAVE_ERROR,
    CARD_MSG_LOAD_ERROR,
    CARD_MSG_FORMAT_ERROR,
    CARD_MSG_BROKEN,
    CARD_MSG_UNKNOWN,
    CARD_MSG_STATUS_PANEL,
    CARD_MSG_DIALOG_PANEL,
    CARD_MSG_ASK_SAVE,
    CARD_MSG_ASK_FORMAT,
    CARD_MSG_STATUS_FORMATTING,
    CARD_MSG_STATUS_SAVING,
    CARD_MSG_ASK_OVERWRITE,
    CARD_MSG_WARN_FORMAT,
    CARD_MSG_STATUS_CHECKING,
    CARD_MSG_SELECT,
    CARD_MSG_STATUS_INSERT,
    CARD_MSG_STATUS_SLOT_ERROR,
    CARD_MSG_STATUS_SAVED,
    CARD_MSG_STATUS_FULL,
    CARD_MSG_STATUS_SAVE_ERROR,
    CARD_MSG_STATUS_FORMAT_ERROR,
};

enum CARD_CAPTION {
    CARD_AUTO_TITLE, CARD_CHECKING, CARD_NOW_LOADING, CARD_SAVING,
    CARD_LOADING, CARD_SAVED, CARD_LOADED, CARD_SAVE_ERROR,
    CARD_LOAD_ERROR, CARD_NO_CARD, CARD_NO_DATA, CARD_INSERT,
    CARD_FAILED, CARD_BROKEN, CARD_SAVE_QUESTION, CARD_EXISTS,
    CARD_OVERWRITE, CARD_SELECT, CARD_FULL, CARD_UNFORMATTED,
    CARD_FORMAT, CARD_FORMATTING, CARD_FORMAT_ERROR, CARD_SLOT_ERROR,
    CARD_FAILED_LOAD, CARD_FAILED_BROKEN, CARD_BUTTONS, CARD_YES,
    CARD_NO, CARD_AUTO_SUBTITLE, CARD_AUTO_NO_DATA, CARD_SAVE_BUTTONS,
    CARD_MEMORY, CARD_WORD_CARD, CARD_IS, CARD_NOT,
    CARD_FORMATTED, CARD_FULL_WORD, CARD_DOTS,
};

extern int card_timeout, card_result, card_status, card_step, card_loaded, card_fd;
extern unsigned long card_ev0, card_ev1, card_ev2, card_ev3;
extern unsigned long card_ev10, card_ev11, card_ev12, card_ev13;
extern struct DIRENTRY card_directory[];

void card_init(long mode);
void card_close_events(void);
int card_poll_software_events_timed(void); /* poll all software events, with timeout */
int card_poll_software_event(void); /* poll first software event */
void card_clear_software_events(void);
int card_wait_hardware_event(void);
void card_clear_hardware_events(void);
int card_scan_directory(int port, int slot); /* read directory */
int card_count_free_blocks(int count);
int card_directory_has_name_prefix(int count, char *name); /* find filename prefix */
int card_begin_file_read(int port, int slot, char *file, unsigned char *buffer, int blocks);
int card_begin_file_write(int port, int slot, char *file, unsigned char *buffer, int blocks, int create);
int card_poll_status(int port, int slot); /* advance asynchronous card status */
int card_format(int port, int slot);
void card_noop(void);
int card_get_status(void);
int card_get_poll_step(void);
void reset_card_status(void);

int update_card_autoload(void);
void build_card_save_header(void);
void run_options_card_menu(void);
void run_card_save_dialog(void);
void start_card_menu_operation(void);
void poll_card_menu_io_completion(void);
void draw_memory_card_menu(short selected, GsOT *ot);
void draw_card_save_dialog_status(GsOT *ot, int status);
void draw_card_message(int message, GsOT *ot, int mode);

#endif /* DD_CARD_H */
