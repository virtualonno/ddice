/* Allocate a block from the InitHeap3 free list. */
#include <sys/types.h>
#include <malloc.h>
#include "psyq/api_int.h"

void *malloc3(size_t nbytes)
{
    HEADER *p;
    HEADER *q;
    long nunits;

    if (nbytes == 0) {
        return NULL;
    }
    while (nbytes & (sizeof(HEADER) - 1)) {
        nbytes++;
    }
    nunits = (nbytes + sizeof(HEADER) - 1) / sizeof(HEADER) + 1;
    q = _freep;
    for (p = q->ptr; ; q = p, p = p->ptr) {
        if ((long)p->size >= nunits) {
            if ((long)p->size == nunits) {
                q->ptr = p->ptr;
            } else {
                p->size -= nunits;
                p += p->size;
                p->size = nunits;
            }
            _freep = q;
            return (void *)(p + 1);
        }
        if (p == _freep) {
            return NULL;
        }
    }
}
