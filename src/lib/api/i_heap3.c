/*
 * InitHeap3: sets up the free list the *3 allocators (malloc3, free3, ...) share.
 */
#include <sys/types.h>
#include <malloc.h>
#include "psyq/api_int.h"

HEADER *_freep = NULL;		/* where the allocators start their search */

/* Rounds the heap's length down to a whole number of units, then makes it one free block
 * whose list closes through a zero-sized header in the heap's last unit. */
void InitHeap3(unsigned long *head, unsigned long size)
{
    HEADER *base;
    HEADER *last;

    if (head == NULL || size == 0) {
        return;
    }
    while (size & (sizeof(HEADER) - 1)) {
        size--;
    }
    base = (HEADER *)head;
    last = (HEADER *)((char *)head + size) - 1;
    last->ptr = base;
    last->size = 0;
    base->ptr = last;
    _freep = base;
    base->size = (size + sizeof(HEADER) - 1) / sizeof(HEADER) - 1;
}
