/* PAL menu, HUD and gallery captions. Each slot occupies 25 bytes. */
char menu_text[158][25] = {
    "RULES",
    "GAME MODE",
    "TECHNIQUES",
    "TIPS",
    "CREDITS",
    "EXIT",
    "OPERATION",
    "SCORE",
    "FLOOR",
    "CHAIN",
    "HAPPY ONE",
    "EXIT",
    "TRIAL",
    "BATTLE",
    "WARS",
    "PUZZLE",
    "EXIT",
    "SEVEN",
    "SLIDE",
    "EXIT",
    "DICE",
    "KEY",
    "EXIT",
    "; NEXT",
    "< EXIT",
    "  OPERATION",
    "    SCORE",
    "    FLOOR",
    "    CHAIN",
    "  HAPPY ONE",
    "  TRIAL MODE",
    " BATTLE MODE",
    "  WARS MODE",
    " PUZZLE MODE",
    "    SEVEN",
    "    SLIDE",
    ";^< EXIT",
    "PRESS ;",
    "RANKING",
    "MEMORY CARD",
    "CONFIG",
    "SOUND",
    "EXIT",
    "SAVE",
    "LOAD",
    "EXIT",
    "ENDLESS",
    "TIME LIMITED",
    "CHAIN RANKING",
    "MCS RANKING",
    "LEVEL",
    "GALLERY",
    "SPEED",
    "ADJUST",
    "EXIT",
    "BGM VOL",
    "SE VOL",
    "BGM",
    "SE",
    "EXIT",
    "NO ",
    "MAX",
    "MIN",
    "; TEST",
    "= DEFAULT",
    "ADJUST SCREEN",
    "DEFAULT",
    "     < EXIT",
    "ENDLESS",
    "TIME LIMITED",
    "EXHIBITION",
    "EXIT",
    "VS MAN",
    "VS COM",
    "SETTING",
    "EXIT",
    "FIGHT",
    "SETTING",
    "EXIT",
    "STAGE SELECT",
    "STEP",
    "RECORD",
    "CONGRATULATIONS",
    "STAGE",
    "RANDOM",
    "TIME",
    "DICE",
    "FIELD",
    "EXIT",
    "MATCHES",
    "TIME",
    "DICE",
    "FIELD",
    "GAUGE",
    "EXIT",
    "aaaaaaaaaaa",
    "NORMAL",
    " ICE",
    "STONE",
    "REGULAR",
    "SMALL",
    "CHANGE",
    "   GRID",
    "SELECT",
    "ENTRY",
    "CANCEL",
    "  EASY HARD",
    "HARD",
    "COMPUTER",
    "RANDOM STAGE",
    "CHECK",
    "COM",
    "PAUSE",
    "DRAW",
    "TIME UP",
    "PERFECT",
    "AGAIN",
    "REST",
    "EXCELLENT",
    "DD VALUE",
    "DATA =",
    "MAX CHAIN",
    "MAXIMUM CHAIN SCORE",
    "AVERAGE",
    "WINNER SELECT",
    "CONGRATULATIONS!",
    "NAME ENTRY",
    "NAME?",
    "; ADD",
    "< DEL",
    "MCS",
    "PRESS ;^<^=",
    "RETRY ;",
    "EXIT  <",
    "DEMO PLAY",
    "CLEAR",
    "%dP",
    "NO[%d",
    "%dP WIN",
    "PLAYER",
    "IS 1ST",
    " 1P",
    " 2P",
    "START",
    " TO",
    "EXHIBITION",
    "DATA",
    "E",
    "N",
    "T",
    "R",
    "Y",
    " ",
    " ",
    "REALLY EXIT?",
    ";YES  <NO",
    "EXHIBITION",
    "",
};

char manual_gallery_text[11][25] = {
    "              1P ONLY",
    "     TRIAL AND PUZZLE",
    "       WARS MODE ONLY",
    "     PUZZLE MODE ONLY",
    "\\DD GALLERY IN OPTION\\",
    "CHOOSE PICTURE",
    "; LOAD ^ < EXIT",
    "NOW LOADING[[[[[",
    " LOAD FINISHED",
    "CONGRATULATIONS@",
    "GET NEW PICTURE@",
};

/* Memory-card text, spacing and dialogue dimensions. */
enum {
    CARD_TEXT_WIDTH = 180,
    LOADING_TEXT_X = -100, NO_CARD_TEXT_X = -100,
    FAILURE_COLOR = 0, DIALOG_INSERT_SCALE = 4096,
    CARD_ROWS = 0, TITLE_SCALE = 2867, SPLIT_TITLE = 1,
    LOADING_PREFIX = 0, NO_CARD_X = -100,
    FAILURE_LINES = 1, FAILURE_PREFIX_X = -100,
    OVERWRITE_BUTTON_X = 104, OVERWRITE_BUTTON_Y = 160,
    WARNING_X = -225, FORMAT_X = -200,
    FORMAT_Y = 160, YES_X = 86,
    NO_X = 242, CURSOR_OFFSET = 0,
    INSERT_X = -160, INSERT_SCALE = 4096,
    SLOT_ERROR_X = -140, SAVED_X = -140,
    FULL_X = -170, ERROR_X = -140,
    FORMAT_ERROR_X = -140, PANEL_X = -180,
    DIALOG_HALF_WIDTH = 150, SAVE_QUESTION_X = -117,
    SAVE_QUESTION_SCALE = 4096, DIALOG_FORMAT_X = -111,
    STATUS_X = -150, EXISTS_X = -150,
    EXISTS_SCALE = 4096, DIALOG_OVERWRITE_X = -112,
    DIALOG_WARNING_X = -165, WARNING_SCALE = 2867,
    DIALOG_INSERT_X = -160, DIALOG_SLOT_SCALE = 4096,
    DIALOG_FULL_X = -160, DIALOG_FULL_SCALE = 4096,
};

typedef struct { char **line; } CARD_CAPTIONS;
static inline const CARD_CAPTIONS *card_caption_table(void) { return 0; }

static inline char *caption(char *line, enum CARD_CAPTION id)
{
    switch (id) {
    case CARD_AUTO_TITLE: return "MEMORY CARD";
    case CARD_AUTO_SUBTITLE: return "AUTO LOADING SYSTEM";
    case CARD_NOW_LOADING: return " [[[ NOW LOADING";
    case CARD_NO_CARD: return " [[[ NO MEMORY CARD";
    case CARD_AUTO_NO_DATA: return " [[[ NO GAME DATA";
    case CARD_FAILED_LOAD: return "AUTO LOAD FAILED [[[ LOAD ERROR";
    case CARD_FAILED_BROKEN: return "AUTO LOAD FAILED [[[ DATA BROKEN";
    case CARD_SAVING: return "SAVING NOW";
    case CARD_LOADING: return "LOADING NOW";
    case CARD_OVERWRITE: return "OVERWRITE?";
    case CARD_BUTTONS: return ";YES <NO";
    case CARD_UNFORMATTED: return "MEMORY CARD IS NOT FORMATTED@";
    case CARD_FORMAT: return "FORMAT OK?";
    case CARD_YES: return " YES";
    case CARD_NO: return " NO";
    case CARD_CHECKING: return "CHECKING[[[[[";
    case CARD_FORMATTING: return "FORMATTING NOW";
    case CARD_INSERT: return "INSERT MEMORY CARD ";
    case CARD_SLOT_ERROR: return "SLOT TRANS ERROR";
    case CARD_SAVED: return "SAVE FINISHED";
    case CARD_LOADED: return "LOAD FINISHED";
    case CARD_NO_DATA: return "NO GAME DATA";
    case CARD_FULL: return "MEMORY CARD IS FULL";
    case CARD_SAVE_ERROR: return "SAVE ERROR";
    case CARD_LOAD_ERROR: return "LOAD ERROR";
    case CARD_FORMAT_ERROR: return "FORMAT ERROR";
    case CARD_BROKEN: return "DATA BROKEN";
    case CARD_SAVE_QUESTION: return "SAVE DATA?";
    case CARD_SAVE_BUTTONS: return ";YES  <NO";
    case CARD_EXISTS: return "DATA EXIST@@";
    case CARD_MEMORY: return "MEMORY";
    case CARD_WORD_CARD: return "CARD";
    case CARD_IS: return "IS";
    case CARD_NOT: return "NOT";
    case CARD_FORMATTED: return "FORMATTED@";
    case CARD_SELECT: return "PLEASE SELECT ";
    case CARD_FULL_WORD: return "FULL";
    default: return 0;
    }
}
