/*
 * Opening and attract STR movie player; chains to the main game executable or
 * to the attract demo selected by MOVIE_NO (0..3).
 */
#define DD_MOVIE_INTRO_BLOCK(skip, retry, ret, movie_no) \
	DD_MOVIE_PLAY_THQ_INTRO((skip), (retry), (ret)); \
	if (!DD_HAS_SKIPPABLE_INTRO || !(skip)) { \
		do { \
			(retry) = 0; \
			(ret) = play_standard_movie((u_char *)"\\STR\\LOGO3.STR;1", DD_END_LOGO); \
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
		} while (retry); \
		if (!(skip)) { \
			do { \
				if (!((movie_no) & 1)) \
					(ret) = play_standard_movie((u_char *)"\\STR\\OPEN3.STR;1", DD_END_OPEN); \
				else \
					(ret) = play_standard_movie((u_char *)"\\STR\\OP.STR;1", DD_END_OP); \
				(skip) = 0; \
				if ((ret) == 3) \
					(skip) = 1; \
			} while (skip); \
		} \
	}

#include "../shared/str_player.inc"
