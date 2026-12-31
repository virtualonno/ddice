/*
 * Memory card initialization, start, and stop routines.
 */
#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include "psyq/api_int.h"


/* "Ps", a byte that differs by library, then five more; nothing reads them */
static long card_id[2] = {0x19037350, 0x00413bc4};

void InitCARD(long val)
{
    ChangeClearPAD(0);
    EnterCriticalSection();
    if (!ReadInitPadFlag()) {
        val = 0;
    }
    InitCARD2(val);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

/* returns no value */
long StartCARD(void)
{
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

/* returns no value */
long StopCARD(void)
{
    StopCARD2();
    _ExitCard();
}
