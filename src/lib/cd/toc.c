/* Read the disc's table of contents (CdGetToc, CdGetToc2). */

#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>

extern int CD_debug;

int CdGetToc2(int sess, CdlLOC *loc);

int CdGetToc(CdlLOC *loc)
{
	return CdGetToc2(1, loc);
}

/* Fills loc[0] with the lead-out's position (CdlGetTD of track 0) and loc[1]..
   with each track's start, first to last as CdlGetTN gives them; sectors are
   left 0. Returns the number of tracks, 0 when a command fails. The session
   argument is not used: the drive is always asked about session 1. */
int CdGetToc2(int sess, CdlLOC *loc)
{
	u_char param[4];
	u_char result[8];
	CdlCB old_callback;
	int first, last;
	int i, n, ntracks;

	param[0] = 1;
	old_callback = CdSyncCallback(0);
	if (CdControlB(CdlGetTN, 0, result)) {
		first = btoi(result[1]);
		last = btoi(result[2]);
		if (CD_debug > 1)
			printf("track=%d,%d\n", first, last);

		param[0] = 0;
		if (CdControlB(CdlGetTD, param, result)) {
			loc[0].minute = result[1];
			loc[0].second = result[2];
			loc[0].sector = 0;

			n = 1;
			for (i = first; i <= last; i++) {
				param[0] = itob(i);
				if (CdControlB(CdlGetTD, param, result) == 0)
					goto error;
				loc[n].minute = result[1];
				loc[n].second = result[2];
				loc[n].sector = 0;
				n++;
			}
			ntracks = n - 1;

			if (CD_debug > 1) {
				for (n = 0; n <= ntracks; n++)
					printf("CdGetToc2: %02x:%02x:00\n", loc[n].minute, loc[n].second);
			}
			CdSyncCallback(old_callback);
			return ntracks;
		}
	}
error:
	if (CD_debug)
		printf("CdGetToc2: error\n");
	CdSyncCallback(old_callback);
	return 0;
}
