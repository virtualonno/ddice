/* Attract-mode build variant manifest: sequence links and capture start state. */
#ifndef DD_DEMO_CONFIG_H
#define DD_DEMO_CONFIG_H

#include "dd/config.h"

#define DEMO_SOLO 0
#define DEMO_TWO_PLAYER 1
#define DEMO_FIVE_PLAYER 2

#ifdef DEMO_NO
/* Next executable links and attract mode selected for each of the four attract slots. */
#if DEMO_NO == 1
#define DEMO_NEXT_MOVIE "cdrom:\\MOVIE2.EXE;1"
#define DEMO_NEXT_TITLE "cdrom:\\TITLE1.EXE;1"
enum { DEMO_MODE = DEMO_FIVE_PLAYER };
#elif DEMO_NO == 2
#define DEMO_NEXT_MOVIE "cdrom:\\MOVIE3.EXE;1"
#define DEMO_NEXT_TITLE "cdrom:\\TITLE2.EXE;1"
enum { DEMO_MODE = DEMO_SOLO };
#elif DEMO_NO == 3
#define DEMO_NEXT_MOVIE "cdrom:\\MOVIE4.EXE;1"
#define DEMO_NEXT_TITLE "cdrom:\\TITLE3.EXE;1"
enum { DEMO_MODE = DEMO_TWO_PLAYER };
#else
#define DEMO_NEXT_MOVIE "cdrom:\\MOVIE1.EXE;1"
#define DEMO_NEXT_TITLE "cdrom:\\TITLE4.EXE;1"
enum { DEMO_MODE = DEMO_SOLO };
#endif

/* The recorder dumps player state partway through a three-minute game.
 * The pad cursor counts up from zero while the game clock counts down. */
#if DD_PAL_ATTRACT
#if DD_DEMO_CAPTURE_SOLO_A
enum {
    DEMO_PAD_START = 4937, DEMO_START_FRAME = 4035,
    DEMO_WORLD_X = 2294, DEMO_WORLD_Z = 5574,
    DEMO_COLUMN = 2, DEMO_ROW = 5, DEMO_SCORE = 37, DEMO_DIE = 41
};
#elif DD_DEMO_CAPTURE_SOLO_B
enum {
    DEMO_PAD_START = 1042, DEMO_START_FRAME = 7814,
    DEMO_WORLD_X = 2742, DEMO_WORLD_Z = 5330,
    DEMO_COLUMN = 2, DEMO_ROW = 5, DEMO_SCORE = 190, DEMO_DIE = 46
};
#else
enum {
    DEMO_PAD_START = 5907, DEMO_START_FRAME = 3036,
    DEMO_WORLD_X = 505, DEMO_WORLD_Z = 3325,
    DEMO_COLUMN = 0, DEMO_ROW = 3, DEMO_SCORE = 35, DEMO_DIE = 19
};
#endif
enum {
    DEMO_CAPTURE_FRAMES = 1,
    DEMO_CAPTURE_PLAYERS = 5,
    DEMO_SPAWN_LOG_CAP = 100
};
#else
#if DD_DEMO_CAPTURE_SOLO_A
enum {
    DEMO_PAD_START = 5578, DEMO_WORLD_X = 6180, DEMO_WORLD_Z = 5999,
    DEMO_COLUMN = 5, DEMO_ROW = 5, DEMO_SCORE = 13, DEMO_DIE = 2
};
#elif DD_DEMO_CAPTURE_SOLO_B
enum {
    DEMO_PAD_START = 1983, DEMO_WORLD_X = 2794, DEMO_WORLD_Z = 4160,
    DEMO_COLUMN = 2, DEMO_ROW = 3, DEMO_SCORE = 1382, DEMO_DIE = 2
};
#else
enum {
    DEMO_PAD_START = 7156, DEMO_WORLD_X = 505, DEMO_WORLD_Z = 3325,
    DEMO_COLUMN = 0, DEMO_ROW = 3, DEMO_SCORE = 35, DEMO_DIE = 19
};
#endif
enum {
    DEMO_CAPTURE_FRAMES = 3 * 60 * 60,
    DEMO_CAPTURE_PLAYERS = 1,
    DEMO_SPAWN_LOG_CAP = 1000
};
enum { DEMO_START_FRAME = DEMO_CAPTURE_FRAMES - DEMO_PAD_START };
#endif
#endif /* DEMO_NO */

#endif /* DD_DEMO_CONFIG_H */
