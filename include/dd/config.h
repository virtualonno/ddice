#ifndef DD_CONFIG_H
#define DD_CONFIG_H

/*
 * Build capability configuration translating territory and video-standard
 * defines into orthogonal 0/1 feature macros tested with `#if`.
 */

/* Video standard */
#if defined(REGION_PAL) || defined(VERSION_EU)
#define DD_VIDEO_PAL 1
#define DD_VIDEO_NTSC 0
#else
#define DD_VIDEO_PAL 0
#define DD_VIDEO_NTSC 1
#endif

#if defined(DEMO_NO) && DD_VIDEO_PAL
#define DD_PAL_ATTRACT 1
#else
#define DD_PAL_ATTRACT 0
#endif

/* Territory-derived build capabilities and evidenced quirks */
#if defined(VERSION_JP)
#define DD_BOOT_FILE "SCPS_100.51"
#define DD_HAS_THQ_512_INTRO 0
#define DD_HAS_KANJI_KROM 1
#define DD_HAS_SCE_SPLASH 1
#define DD_FACE_BUTTON_SKIP 0
#define DD_HAS_SKIPPABLE_INTRO 0
#define DD_HAS_MULTI_LANGUAGE 0
#define DD_DEMO_FROM_MAIN 0
#define DD_CIRCLE_CONFIRM 1
#define DD_TITLE_XI 1
#define DD_HAS_PRESS_PROMPT 0
#define DD_DIRECT_PAUSE_EXIT 1
#define DD_SINGLE_SOUND_BALANCE 1
#define DD_HAS_ACCENTED_FONT 0
#define DD_QUIRK_USA_DOS_ENV_BLOCK 0
#define DD_QUIRK_EU_BOOT_NA_MARKER 0
#elif defined(VERSION_EU)
#define DD_BOOT_FILE "SCES_013.12"
#define DD_HAS_THQ_512_INTRO 0
#define DD_HAS_KANJI_KROM 0
#define DD_HAS_SCE_SPLASH 0
#define DD_FACE_BUTTON_SKIP 1
#define DD_HAS_SKIPPABLE_INTRO 1
#define DD_HAS_MULTI_LANGUAGE 1
#define DD_DEMO_FROM_MAIN 1
#define DD_CIRCLE_CONFIRM 0
#define DD_TITLE_XI 0
#define DD_HAS_PRESS_PROMPT 1
#define DD_DIRECT_PAUSE_EXIT 0
#define DD_SINGLE_SOUND_BALANCE 0
#define DD_HAS_ACCENTED_FONT 1
#define DD_QUIRK_USA_DOS_ENV_BLOCK 0
#define DD_QUIRK_EU_BOOT_NA_MARKER 1
#else
#define DD_BOOT_FILE "SLUS_006.72"
#define DD_HAS_THQ_512_INTRO 1
#define DD_HAS_KANJI_KROM 0
#define DD_HAS_SCE_SPLASH 0
#define DD_FACE_BUTTON_SKIP 1
#define DD_HAS_SKIPPABLE_INTRO 1
#define DD_HAS_MULTI_LANGUAGE 0
#define DD_DEMO_FROM_MAIN 0
#define DD_CIRCLE_CONFIRM 0
#define DD_TITLE_XI 0
#define DD_HAS_PRESS_PROMPT 1
#define DD_DIRECT_PAUSE_EXIT 0
#define DD_SINGLE_SOUND_BALANCE 0
#define DD_HAS_ACCENTED_FONT 0
#define DD_QUIRK_USA_DOS_ENV_BLOCK 1
#define DD_QUIRK_EU_BOOT_NA_MARKER 0
#endif

/* European language-selector overlay (DD_LANG=5). */
#if DD_HAS_MULTI_LANGUAGE && defined(DD_LANG) && (DD_LANG == 5)
#define DD_LANG_SELECTOR 1
#else
#define DD_LANG_SELECTOR 0
#endif

/* Attract-mode solo capture capabilities derived from DEMO_NO (1..4). */
#if defined(DEMO_NO) && (DEMO_NO == 2)
#define DD_DEMO_CAPTURE_DEFAULT 0
#define DD_DEMO_CAPTURE_SOLO_A  1
#define DD_DEMO_CAPTURE_SOLO_B  0
#elif defined(DEMO_NO) && (DEMO_NO == 4)
#define DD_DEMO_CAPTURE_DEFAULT 0
#define DD_DEMO_CAPTURE_SOLO_A  0
#define DD_DEMO_CAPTURE_SOLO_B  1
#elif defined(DEMO_NO)
#define DD_DEMO_CAPTURE_DEFAULT 1
#define DD_DEMO_CAPTURE_SOLO_A  0
#define DD_DEMO_CAPTURE_SOLO_B  0
#else
#define DD_DEMO_CAPTURE_DEFAULT 0
#define DD_DEMO_CAPTURE_SOLO_A  0
#define DD_DEMO_CAPTURE_SOLO_B  0
#endif

#define DD_HAS_LANGUAGE_BOOT (DD_HAS_MULTI_LANGUAGE && !DD_PAL_ATTRACT)
#define DD_HAS_MIDPOINT_TEXT (DD_HAS_MULTI_LANGUAGE && !DD_PAL_ATTRACT)
#define DD_HAS_PAUSE_MENU_TEXT (DD_HAS_MULTI_LANGUAGE && !DD_PAL_ATTRACT)
#define DD_MENU_TEXT_STRIDE (DD_PAL_ATTRACT ? 16 : 25)
#define DD_DEMO_PACKET_BUFFER_SIZE (DD_PAL_ATTRACT ? 120000 : 24000)
#define DD_HAS_TUTORIAL_PANEL (!DD_PAL_ATTRACT)
#define DD_EXIT_KEYS_OFF_VOICES (DD_HAS_MULTI_LANGUAGE && !DD_PAL_ATTRACT)
#define DD_PAL_GAMEPLAY_TIMING (DD_VIDEO_PAL && !DD_PAL_ATTRACT)

#if DD_HAS_PRESS_PROMPT
#define DD_DRAW_PRESS_PROMPT(ot, fallback) \
	draw_scaled_text(-45, 208, MENU_CAPTION(37, (fallback)), 2457, 0, (ot), 5)
#else
#define DD_DRAW_PRESS_PROMPT(ot, fallback) ((void)0)
#endif

#endif /* DD_CONFIG_H */
