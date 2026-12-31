/*
 * Write data from main memory to SPU sound RAM (SpuWrite).
 */
#include <stddef.h>
#include <sys/types.h>
#include <libspu.h>

#include "psyq/spu_int.h"

extern unsigned long _spu_Fw(unsigned char *addr, unsigned long size);

#define SPU_MAX_TRANSFER_SIZE (SPU_RAM_SIZE - SPU_MALLOC_START_ADDR)

unsigned long SpuWrite(unsigned char *addr, unsigned long size)
{
    if (size > SPU_MAX_TRANSFER_SIZE) {
        size = SPU_MAX_TRANSFER_SIZE;
    }
    _spu_Fw(addr, size);
    if (_spu_transferCallback == NULL) {
        _spu_inTransfer = 0;
    }
    return size;
}
