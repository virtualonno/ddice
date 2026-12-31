/* CD-ROM drive and disc checks (CdDiskReady, CdGetDiskType). */

#include <sys/types.h>
#include <stdio.h>
#include <libetc.h>
#include <libcd.h>
#include <strings.h>


/* Waits up to 10 tries for the disc to spin up, mode 1 asks once. Returns
   CdlStatShellOpen, CdlComplete when the drive reports standby and its
   table of contents, else CdlDiskError. */
int CdDiskReady(int mode)
{
	u_char result[8];
	int ret;
	int i;

	CdControlB(CdlNop, 0, result);
	if (result[0] & CdlStatShellOpen)
		return CdlStatShellOpen;

	ret = CdControlB(CdlGetTN, 0, result);
	if (mode == 1) {
		if (result[0] == CdlStatStandby && ret)
			return CdlComplete;
		return CdlDiskError;
	}

	for (i = 0; i < 10; i++) {
		if (result[0] & CdlStatStandby) {
			while (result[0] != CdlStatStandby || ret == 0) {
				VSync(30);
				ret = CdControlB(CdlGetTN, 0, result);
			}
			return CdlComplete;
		}
		VSync(30);
		ret = CdControlB(CdlGetTN, 0, result);
	}
	return CdlDiskError;
}

/* Reads sector 16 in the drive's current mode, trying up to 10 times:
   CdlCdromFormat when it holds an ISO 9660 volume descriptor ("CD001"),
   CdlOtherFormat for another readable disc, CdlStatShellOpen with the lid
   open, CdlStatNoDisk when nothing spins. */
int CdGetDiskType(void)
{
	CdlLOC loc;
	u_long buf[512];
	u_char result[8];
	int ret;
	int i;

	CdControl(CdlNop, 0, result);
	if (result[0] & CdlStatShellOpen)
		return CdlStatShellOpen;

	CdIntToPos(16, &loc);
	CdControl(CdlReadS, (u_char *)&loc, 0);

	i = 0;
	while ((ret = CdReady(0, result)) != CdlDataReady && ++i < 10)
		CdControl(CdlReadS, (u_char *)&loc, 0);

	if (ret != CdlDataReady) {
		if (result[0] & CdlStatShellOpen)
			return CdlStatShellOpen;
		if ((result[0] & CdlStatError) && (result[1] & 0x40)) {
			printf("Command Error: ");
			return CdlOtherFormat;
		}
		if (result[0] & CdlStatStandby)
			return CdlOtherFormat;
		return CdlStatNoDisk;
	}

	CdControl(CdlPause, 0, 0);
	CdGetSector(buf, 512);
	if (strncmp((char *)buf + 1, "CD001", 5) != 0)
		return CdlOtherFormat;
	return CdlCdromFormat;
}
