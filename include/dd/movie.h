/* MDEC streaming movie decoder environment and boot/movie/title helpers. */
#ifndef DD_MOVIE_H
#define DD_MOVIE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include "dd/cd_api.h"

typedef struct {
	u_long	*vlcbuf[2];
	int	vlcid;
	u_short	*imgbuf[2];
	int	imgid;
	RECT	rect[2];
	int	rectid;
	RECT	slice;
	int	isdone;
} DECENV;

extern u_long StCdIntrFlag;

void patch(void);
void snd_init(void);
void snd_set(void);
int play_standard_movie(u_char *name, u_long end);
int play_interlaced_movie(u_char *name, u_long end);
void strSetDefDecEnv(DECENV *env, int x0, int y0, int x1, int y1);
void strInit(CdlLOC *loc, void (*callback)(void));
void strCallback(void);
void strNextVlc(DECENV *env);
u_long *strNext(DECENV *env);
void strSync(DECENV *env, int mode);
void strKickCD(CdlLOC *loc);

#endif /* DD_MOVIE_H */
