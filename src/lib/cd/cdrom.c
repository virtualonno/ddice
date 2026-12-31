/* Register the CD-ROM streaming ring buffer and reset its state (StSetRing). */

#include <sys/types.h>
#include <libcd.h>

#define CD_STREAM_REGS
#include "cd_int.h"

/* This module's object defines the stream ring's state as commons (StSetStream's defines the
 * frame callbacks). */
u_long Stframe_no;
u_long StFinalSector;
short Stsector_offset;
u_long StRgb24;
u_long StEmu_Idx;
u_long StCdIntrFlag;
u_long StRingIdx1;
u_long StRingIdx2;
u_long StRingIdx3;
u_long StStartFrame;
u_long StCHANNEL;
u_long *StEmu_Addr;
u_long StEndFrame;
u_long StSTART_FLAG;
u_long *StRingAddr;
u_long *StRingBase;
u_long StRingSize;
u_long CChannel;

void StSetRing(u_long *ring_addr, u_long ring_size)
{
    StRingAddr = ring_addr;
    StRingSize = ring_size;
    StClearRing();
}
