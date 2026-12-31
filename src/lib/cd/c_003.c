/* Unregister the CD-ROM streaming ring buffer and stop sector data transfers. */

#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include <libcd.h>

#define CD_STREAM_REGS
#include "cd_int.h"
#include <libds.h>

/* LIBDS's flag: the streaming callbacks belong to LIBDS while it drives the drive */
extern int DS_active;
extern void (*DsDataCallback(void (*func)()));

void StUnSetRing(void)
{
	EnterCriticalSection();
	if (DS_active == 1) {
		DsDataCallback(0);
		DsReadyCallback(0);
	} else {
		CdDataCallback(0);
		CdReadyCallback(0);
	}
	*CD_REG0 = CD_BANK_COMMAND;
	*CD_REG3 = CD_REQ_CLEAR;	/* index 0 request register: clear BFRD to stop sector data transfers */
	ExitCriticalSection();
}
