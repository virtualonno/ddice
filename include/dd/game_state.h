#ifndef DEVILDICE_GAME_STATE_H
#define DEVILDICE_GAME_STATE_H

enum {
    GAME_MODE_TRIAL = 0,
    GAME_MODE_BATTLE = 1,
    GAME_MODE_WARS = 2,
    GAME_MODE_PUZZLE = 3
};

/* ABSENT is the board query sentinel; UNUSED is an allocated but free slot. */
enum {
    DIE_STATE_ABSENT = -4,
    DIE_STATE_UNUSED = -3,
    DIE_STATE_FALLING = -2,
    DIE_STATE_SINKING = -1,
    DIE_STATE_STANDING = 0,
    DIE_STATE_ROLL_DOWN = 1,
    DIE_STATE_ROLL_RIGHT = 2,
    DIE_STATE_ROLL_UP = 3,
    DIE_STATE_ROLL_LEFT = 4
};

enum {
    DIE_MODEL_STANDARD = 5,
    DIE_MODEL_QUICK_PUSH = 6,
    DIE_MODEL_ICE = 7,
    DIE_MODEL_HAZARD = 8,
    DIE_MODEL_STEP = 9
};

/* Movement and die rolls use the same one-based directions. */
enum {
    DIR_DOWN = 1,
    DIR_RIGHT = 2,
    DIR_UP = 3,
    DIR_LEFT = 4
};

/* The AI indexes its step tables from zero, in pad-bit order. */
enum {
    AI_DIR_UNSET = -1,
    AI_DIR_UP = 0,
    AI_DIR_RIGHT = 1,
    AI_DIR_DOWN = 2,
    AI_DIR_LEFT = 3,
    AI_DIR_NONE = 4
};

enum {
    DISC_TYPE_NONE = 0,
    DISC_TYPE_GAME = 1,
    DISC_TYPE_OTHER_CDROM = 2,
    DISC_TYPE_AUDIO = 3
};

enum {
    EFFECT_COLOR_RED = 0,
    EFFECT_COLOR_BLUE = 1,
    EFFECT_COLOR_GREEN = 2,
    EFFECT_COLOR_MAGENTA = 3,
    EFFECT_COLOR_YELLOW = 4,
    EFFECT_COLOR_WHITE = 5,
    EFFECT_COLOR_GRAY = 6,
    EFFECT_COLOR_BLACK = 7
};

enum {
    RESOURCE_VIEW_FRONT = 0,
    RESOURCE_VIEW_SIDE = 1,
    RESOURCE_VIEW_BACK = 2,
    RESOURCE_VIEW_ABOVE = 3
};

enum {
    ROUND_TIME_THREE_MINUTES = 0,
    ROUND_TIME_FIVE_MINUTES = 1,
    ROUND_TIME_UNLIMITED = 2
};

enum {
    DIE_TURN_NEGATIVE_QUARTER = -1,
    DIE_TURN_HALF = 0,
    DIE_TURN_POSITIVE_QUARTER = 1
};

enum {
    DIE_FACE_ONE = 1,
    DIE_FACE_TWO = 2,
    DIE_FACE_THREE = 3,
    DIE_FACE_FOUR = 4,
    DIE_FACE_FIVE = 5,
    DIE_FACE_SIX = 6
};

enum {
    GRADE_X = 0,
    GRADE_A = 1,
    GRADE_B = 2,
    GRADE_C = 3,
    GRADE_D = 4
};

enum {
    METRIC_SCORE = 0,
    METRIC_COUNT = 1,
    METRIC_TIME = 2
};

enum {
    PLAYER_SLOT_FIRST = 0,
    PLAYER_SLOT_SECOND = 1,
    PLAYER_SLOT_THIRD = 2,
    PLAYER_SLOT_FOURTH = 3,
    PLAYER_SLOT_FIFTH = 4
};

enum {
    CHAIN_VOICE_SIX_TO_TEN = 1,
    CHAIN_VOICE_ELEVEN_TO_FIFTEEN = 2,
    CHAIN_VOICE_SIXTEEN_TO_TWENTY = 3,
    CHAIN_VOICE_TWENTY_ONE_TO_TWENTY_FIVE = 4,
    CHAIN_VOICE_TWENTY_SIX_TO_THIRTY = 5
};

enum {
    CHAIN_VOICE_FIFTH = 0,
    CHAIN_VOICE_FIRST = 1,
    CHAIN_VOICE_SECOND = 2,
    CHAIN_VOICE_THIRD = 3,
    CHAIN_VOICE_FOURTH = 4
};

enum {
    PUZZLE_GROUP_STAGES_1_TO_10 = 0,
    PUZZLE_GROUP_STAGES_11_TO_20 = 1,
    PUZZLE_GROUP_STAGES_21_TO_30 = 2,
    PUZZLE_GROUP_STAGES_31_TO_40 = 3,
    PUZZLE_GROUP_STAGES_41_TO_50 = 4,
    PUZZLE_GROUP_STAGES_51_TO_60 = 5,
    PUZZLE_GROUP_STAGES_61_TO_70 = 6,
    PUZZLE_GROUP_STAGES_71_TO_80 = 7,
    PUZZLE_GROUP_STAGES_81_TO_90 = 8,
    PUZZLE_GROUP_STAGES_91_TO_100 = 9
};

/* The stage builders take the puzzle number modulo ten. */
enum {
    PUZZLE_SLOT_TENTH = 0,
    PUZZLE_SLOT_FIRST = 1,
    PUZZLE_SLOT_SECOND = 2,
    PUZZLE_SLOT_THIRD = 3,
    PUZZLE_SLOT_FOURTH = 4,
    PUZZLE_SLOT_FIFTH = 5,
    PUZZLE_SLOT_SIXTH = 6,
    PUZZLE_SLOT_SEVENTH = 7,
    PUZZLE_SLOT_EIGHTH = 8,
    PUZZLE_SLOT_NINTH = 9
};

enum {
    PUZZLE_STATUS_UNCLEARED = 0,
    PUZZLE_STATUS_CLEARED = 1,
    PUZZLE_STATUS_ONE_MARK = 2,
    PUZZLE_STATUS_TWO_MARKS = 3
};

/* Shared forty-byte state block. */
typedef struct {
    int mode;
    int frame;
    int stage;
    int level;
    int high;
    int active_players;
    int dice_count;
    int cd_status;
    int cd_volume;
    int sound_volume;
} GAMESTATE;

extern GAMESTATE ginfo;

#endif
