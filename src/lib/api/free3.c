/* Return a block to the InitHeap3 circular free list, coalescing adjacent blocks. */
#include <sys/types.h>
#include <malloc.h>
#include "psyq/api_int.h"

struct free3_record {
    HEADER *addr;
    HEADER *ptr;
    unsigned long size;
};

struct free3_record _r_bp;
struct free3_record _r_p;
HEADER *_r_freep;

void free3(void *ap)
{
    HEADER *bp;
    HEADER *p;

    bp = (HEADER *)ap - 1;
    for (p = _freep; !(bp > p && bp < p->ptr); p = p->ptr) {
        if (p >= p->ptr && (bp > p || bp < p->ptr)) {
            break;
        }
    }

    _r_bp.addr = bp;
    _r_bp.size = bp->size;
    _r_bp.ptr = bp->ptr;
    _r_p.addr = p;
    _r_p.size = p->size;
    _r_p.ptr = p->ptr;
    _r_freep = _freep;

    if (bp + bp->size == p->ptr && (bp + bp->size)->size != 0) {
        bp->size += p->ptr->size;
        bp->ptr = p->ptr->ptr;
    } else {
        bp->ptr = p->ptr;
    }
    if (p + p->size == bp) {
        p->size += bp->size;
        p->ptr = bp->ptr;
    } else {
        p->ptr = bp;
    }
    _freep = p;
}
