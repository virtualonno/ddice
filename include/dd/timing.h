#ifndef DD_TIMING_H
#define DD_TIMING_H

#include "dd/config.h"

/* End frame numbers and display layout constants for PAL vs NTSC builds. */
#if DD_VIDEO_PAL
#define DD_END_LOGO    120
#define DD_END_OPEN    262
#define DD_END_OP      612
#define DD_END_START   270
#define DD_END_ATTRACT 1166
#define DD_ALEA_Y      112
#else
#define DD_END_LOGO    145
#define DD_END_OPEN    320
#define DD_END_OP      735
#define DD_END_START   326
#define DD_END_ATTRACT 1400
#define DD_ALEA_Y      96
#endif

/* Boot splash image geometry and hold timing (EU warning vs SCE logo). */
#if DD_HAS_MULTI_LANGUAGE
#define DD_BOOT_SPLASH_RECT  {0, 0, 640, 256}
#define DD_BOOT_SPLASH_H     256
#define DD_BOOT_SPLASH_VSYNC 10
#else
#define DD_BOOT_SPLASH_RECT  {24, 96, 590, 47}
#define DD_BOOT_SPLASH_H     240
#define DD_BOOT_SPLASH_VSYNC 4
#endif

/* Attract demo spark fade duration (earlier XI draws 10 fade ticks). */
#if DD_HAS_KANJI_KROM
#define DD_DEMO_SPARK_FADE_TICKS 10
#else
#define DD_DEMO_SPARK_FADE_TICKS 30
#endif

/* Selected attract or title movie slot index (0..3, supplied by MOVIE_NO). */
#ifdef MOVIE_NO
#define DD_MOVIE_NO MOVIE_NO
#endif

#endif /* DD_TIMING_H */
