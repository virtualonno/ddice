/*
 * Locates the BIOS "jr ra; nop" stub, installs it at 0x484 and reinitialises
 * the CD subsystem before LoadExec.
 */
#include <sys/types.h>
#include <libapi.h>
#include "psyq/psx_hw.h"

static unsigned long saved = 0;

void patch(void)
{
	unsigned long *p;

	if (!saved)
		saved = *(unsigned long *)PSX_CD_PATCH_HOOK_ADDR;
	p = (unsigned long *)PSX_BIOS_ROM_BASE;
	while (!(p[0] == PSX_MIPS_JR_RA_INSN && p[1] == 0))
		p++;
	*(unsigned long **)PSX_CD_PATCH_HOOK_ADDR = p;
	_96_init();
}
