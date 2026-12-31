/* Play a list of CD-DA tracks one after another (CdPlay). */

#include <sys/types.h>
#include <stdio.h>
#include <libetc.h>
#include <libcd.h>

static int play_count = 0;	/* tracks started; nothing in the library reads it */
static int Tracks[100] = {0};	/* the tracks to play, ending with 0 */
static int track = -1;		/* index in Tracks of the track playing, -1 when stopped */
static int need_restart = 0;	/* the drive stopped or failed: CdPlay(3) starts the track again */
static int repeat = 0;		/* start again from the first track after the last */

static CdlLOC toc[100];		/* each track's start, from CdGetToc */
static int ntoc;		/* the disc's track count */

static void cbdataready(u_char intr, u_char *result);
static void play_next(void);

/* mode 0 stops, 1 plays tracks (a list ending with 0) once from index offset, 2 plays them
   over and over, 3 restarts playing when the drive has stopped. Returns the index of the
   track playing, -1 when none is. */
int CdPlay(int mode, int *tracks, int offset)
{
	u_char param[4];
	u_char result[8];
	int n;

	if (mode == 3) {
		if (track == -1)
			return -1;
		CdControl(CdlNop, 0, 0);
		if (CdSync(1, result) == 0)
			return track;
		if (!(result[0] & (CdlStatPlay | CdlStatSeek)))
			need_restart = 1;
		if (need_restart && !(result[0] & CdlStatShellOpen))
			play_next();
		else
			CdControlF(CdlNop, 0);
		return track;
	}

	if (mode == 0) {
		need_restart = 0;
		CdReadyCallback(0);
		CdControl(CdlNop, 0, 0);
		while (CdControlB(CdlPause, 0, result) == 0 && !(result[0] & CdlStatShellOpen))
			;
		return track = -1;
	}

	if ((ntoc = CdGetToc(toc)) == 0) {
		printf("No TOC found: please use CD-DA disc...\n");
		return track = -1;
	}
	repeat = (mode != 1);
	for (n = 0; n < 99; n++) {
		if (tracks[n] == 0)
			break;
		Tracks[n] = tracks[n];
	}
	Tracks[n] = 0;

	track = offset;
	track = track < 0 ? 0 : (track > n ? n : track);

	param[0] = CdlModeDA | CdlModeAP;
	CdControl(CdlSetmode, param, 0);
	CdReadyCallback((CdlCB)cbdataready);
	play_next();
	return track;
}

/* Called at the end of each track and on errors while playing */
static void cbdataready(u_char intr, u_char *result)
{
	if (intr == CdlDataEnd) {
		printf("cbdataready: CdlDataEnd (track=%d,time=%d)\n", track, VSync(-1));
		track++;
		play_next();
	} else if (intr == CdlDiskError && !(result[0] & CdlStatError)) {
		need_restart = 1;
		printf("CdPlay Error:%s:%02x,%02x\n", CdIntstr(CdlDiskError), result[0], result[1]);
		if (!(result[0] & (CdlStatShellOpen | CdlStatError)))
			play_next();
	}
}

/* Starts Tracks[track], wrapping to the first track or stopping after the last */
static void play_next(void)
{
	need_restart = 0;
	if (Tracks[track] == 0) {
		if (repeat)
			track = 0;
		else
			track = -1;
	}
	if (track >= 0) {
		play_count++;
		if (Tracks[track] > ntoc) {
			printf("%d: track overflow\n", Tracks[track]);
			Tracks[track] = ntoc;
		}
		CdControl(CdlPlay, (u_char *)&toc[Tracks[track]], 0);
	}
}
