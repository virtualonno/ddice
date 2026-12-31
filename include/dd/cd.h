/*
 * Shared CD-ROM table of contents, game state, and audio mixing storage.
 * Units needing only prototypes include `dd/cd_api.h` directly.
 */
#ifndef DD_CD_H
#define DD_CD_H

#include <sys/types.h>
#include <libcd.h>
#include "dd/game_state.h"
#include "dd/cd_api.h"

/* Disc table of contents populated by the CD-ROM loader. */
CdlLOC toc[100];

/* Shared session, mode, and progression state across executables. */
GAMESTATE ginfo;

/* Stereo attenuation matrix applied to Red Book CD-DA playback. */
CdlATV atv;

#endif /* DD_CD_H */
