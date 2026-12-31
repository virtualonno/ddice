/* High-level controller wrapper over LIBAPI's pad routines. */
#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "psyq/etc_int.h"

int PadIdentifier;
static u_long pad_buf;

void PadInit(int mode)
{
    PadIdentifier = mode;
    pad_buf = ~0UL;
    ResetCallback();
    /* LIBAPI's PAD_init forwards $a2/$a3 untouched, and LIBETC:PAD calls it with 2 args. */
    ((long (*)(long, long *))PAD_init)(0x20000001, (long *)&pad_buf);
    ChangeClearPAD(0);
}

u_long PadRead(int id)
{
    PAD_dr();
    return ~pad_buf;
}

void PadStop(void)
{
    StopPAD();
}
