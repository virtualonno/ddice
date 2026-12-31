/* Read a whole file, or a PS-X executable, from the disc by name (CdReadFile, CdReadExec). */

#include <sys/types.h>
#include <kernel.h>
#include <libcd.h>
#include <strings.h>

/* The file CdReadFile last found; a later call with no name reads on from where the last
   read ended. */
static CdlFILE file;
static struct EXEC exec;

/* Reads nbyte bytes (the whole file when 0 or more than the file holds) of the named file
   into addr at double speed, adding ";1" to a name without a version; a NULL name continues
   the previous file. Returns the bytes requested, 0 when the file is not found or the read
   does not start. The read runs on in the background: CdReadSync waits for it. */
int CdReadFile(char *name, u_long *addr, int nbyte)
{
	char fname[80];
	int n;	/* the name's length, then the sectors to read */

	if (name) {
		strcpy(fname, name);
		for (n = 0; fname[n] != 0; n++) {
			if (fname[n] >= 'a' && fname[n] <= 'z')
				fname[n] -= 'a' - 'A';
		}
		if (fname[n - 2] != ';')
			strcat(fname, ";1");
		if (CdSearchFile(&file, fname) == 0)
			return 0;
	}

	if (nbyte == 0 || file.size < nbyte)
		nbyte = file.size;
	if (CdControl(CdlSetloc, (u_char *)&file.pos, 0) == 0)
		return 0;
	n = (nbyte + 2047) / 2048;
	if (CdRead(n, addr, CdlModeSpeed) == 0)
		return 0;
	CdIntToPos(CdPosToInt(&file.pos) + n, &file.pos);
	file.size -= n;
	return nbyte;
}

/* Loads the named PS-X executable: its first sector's header, then its text to the address
   the header gives. Returns its EXEC block, with no stack set, for Exec; 0 on any failure. */
struct EXEC *CdReadExec(char *name)
{
	u_long sector[512];
	struct XF_HDR *header = (struct XF_HDR *)sector;

	if (CdReadFile(name, sector, 2048) == 0)
		return 0;
	if (CdReadSync(0, 0) != 0)
		return 0;
	if (CdReadFile(0, (u_long *)header->exec.t_addr, 0) == 0)
		return 0;
	if (CdReadSync(0, 0) != 0)
		return 0;
	exec = header->exec;
	exec.s_addr = 0;
	exec.s_size = 0;
	return &exec;
}
