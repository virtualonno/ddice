#ifndef DD_PATHS_H
#define DD_PATHS_H

#include "dd/config.h"

enum {
    ATTRACT_LAUNCH_DEMO1 = 0,
    ATTRACT_LAUNCH_DEMO2 = 1,
    ATTRACT_LAUNCH_DEMO3 = 2,
    ATTRACT_LAUNCH_DEMO4 = 3
};

/* CdSearchFile checks the boot file, not the volume label. */
#define DD_DISC_BOOT "\\" DD_BOOT_FILE ";1"
#define DD_DISC_BOOT_FIRST (DD_PAL_ATTRACT ? "\\SLUS_006.72;1" : DD_DISC_BOOT)

#if DD_HAS_LANGUAGE_BOOT
/* The selector stores one-based IDs, unlike the zero-based DD_LANG builds. */
#define DD_LANGUAGE_UK 1
#define DD_LANGUAGE_FR 2
#define DD_LANGUAGE_DE 3
#define DD_LANGUAGE_IT 4
#define DD_LANGUAGE_SP 5
#define DD_LANGUAGE_RECT {960, 256, 16, 1}

#define DD_BOOT_NEXT   "cdrom:\\MAIN\\LANGS.EXE;1"
#define DD_TIM_MENU_PATH  "\\TIM\\FLAG.TIM;1"
#define DD_TIM_TITLE_PATH "\\TIM\\LANGS.TIM;1"
#define DD_BOOT_SPLASH_PATH "\\TIM\\WARNING.TIM;1"
#define DD_CHU(lang)   "\\STR\\" lang "\\CHU.STR;1"
#define DD_TECK(lang)  "\\STR\\" lang "\\TECK1.STR;1"
#define DD_MAIN(lang)  "cdrom:\\MAIN\\" lang ".EXE;1"
#else
#define DD_BOOT_NEXT   "cdrom:\\MOVIE1.EXE;1"
#define DD_TIM_MENU_PATH  "\\TIM\\MENU.TIM;1"
#define DD_TIM_TITLE_PATH "\\TIM\\TITLE.TIM;1"
#define DD_BOOT_SPLASH_PATH "\\TIM\\SCE.TIM;1"
#endif

/* Regional video mode, intro playback, and executable-chaining policy steps. */
#if DD_VIDEO_PAL
#define DD_MOVIE_SET_VIDEO_MODE() SetVideoMode(MODE_PAL)
#else
#define DD_MOVIE_SET_VIDEO_MODE()
#endif

#if DD_HAS_THQ_512_INTRO
#define DD_MOVIE_PLAY_THQ_INTRO(skip, retry, ret) \
	do { \
		(retry) = 0; \
		(ret) = play_interlaced_movie((u_char *)"\\STR\\THQ1.STR;1", 100); \
		if ((ret) == 1) \
			(skip) = 1; \
		else if ((ret) == 2) \
			; \
		else if ((ret) == 3) \
			(retry) = 1; \
		else { \
			VSync(60); \
			SetDispMask(0); \
			VSync(45); \
		} \
	} while (retry)
#else
#define DD_MOVIE_PLAY_THQ_INTRO(skip, retry, ret)
#endif

#if DD_HAS_MULTI_LANGUAGE
#define DD_MOVIE_DECL_LANGUAGE() \
	u_long language[16]; \
	RECT language_rect = DD_LANGUAGE_RECT
#define DD_MOVIE_LOAD_LANGUAGE() \
	StoreImage(&language_rect, language); \
	DrawSync(0)
#define DD_MOVIE_PLAY_ATTRACT(movie_no, ret) \
	if (!((u_short)(movie_no) % 2)) { \
		switch (language[0]) { \
		case DD_LANGUAGE_UK: (ret) = play_standard_movie((u_char *)DD_CHU("UK"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_FR: (ret) = play_standard_movie((u_char *)DD_CHU("FR"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_DE: (ret) = play_standard_movie((u_char *)DD_CHU("DE"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_IT: (ret) = play_standard_movie((u_char *)DD_CHU("IT"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_SP: (ret) = play_standard_movie((u_char *)DD_CHU("SP"), DD_END_ATTRACT); break; \
		default: (ret) = play_standard_movie((u_char *)DD_CHU("UK"), DD_END_ATTRACT); break; \
		} \
	} else { \
		switch (language[0]) { \
		case DD_LANGUAGE_UK: (ret) = play_standard_movie((u_char *)DD_TECK("UK"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_FR: (ret) = play_standard_movie((u_char *)DD_TECK("FR"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_DE: (ret) = play_standard_movie((u_char *)DD_TECK("DE"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_IT: (ret) = play_standard_movie((u_char *)DD_TECK("IT"), DD_END_ATTRACT); break; \
		case DD_LANGUAGE_SP: (ret) = play_standard_movie((u_char *)DD_TECK("SP"), DD_END_ATTRACT); break; \
		default: (ret) = play_standard_movie((u_char *)DD_TECK("UK"), DD_END_ATTRACT); break; \
		} \
	}
#define DD_MOVIE_EXEC_MAIN() \
	switch (language[0]) { \
	case DD_LANGUAGE_UK: LoadExec(DD_MAIN("UK"), 0x801ffff8, 0x8000); \
	case DD_LANGUAGE_FR: LoadExec(DD_MAIN("FR"), 0x801ffff8, 0x8000); \
	case DD_LANGUAGE_DE: LoadExec(DD_MAIN("DE"), 0x801ffff8, 0x8000); \
	case DD_LANGUAGE_IT: LoadExec(DD_MAIN("IT"), 0x801ffff8, 0x8000); \
	case DD_LANGUAGE_SP: \
		LoadExec(DD_MAIN("SP"), 0x801ffff8, 0x8000); \
		LoadExec(DD_MAIN("UK"), 0x801ffff8, 0x8000); \
	}
#else
#define DD_MOVIE_DECL_LANGUAGE()
#define DD_MOVIE_LOAD_LANGUAGE()
#define DD_MOVIE_PLAY_ATTRACT(movie_no, ret) \
	if (!((u_short)(movie_no) % 2)) \
		(ret) = play_standard_movie((u_char *)"\\STR\\CHU.STR;1", DD_END_ATTRACT); \
	else \
		(ret) = play_standard_movie((u_char *)"\\STR\\TECK1.STR;1", DD_END_ATTRACT)
#define DD_MOVIE_EXEC_MAIN() \
	LoadExec("cdrom:\\MAIN.EXE;1", 0x801ffff8, 0x8000)
#endif

#endif /* DD_PATHS_H */
