/* LIBGS GS_126: GsCutOt, unlinks the registered packets of an ordering table. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

/* Walks ot_src's chain from its tag and splices out every empty tag (packet
 * length byte 0), leaving ot_src's chain holding only the packets. ot_dest
 * receives that packet chain and is returned; with no packets its tag is the
 * terminator and the result is 0. */
GsOT *GsCutOt(GsOT *ot_src, GsOT *ot_dest)
{
    u_long *last, *p, *first;
    u_long addr;
    int empty;

    last = (u_long *)ot_src->tag;
    empty = 1;
    p = last;
    while (1) {
        if ((addr = (u_long)p & 0xffffff) == 0xffffff) {
            *last |= addr;
            break;
        }
        if (((u_char *)p)[3] == 0) {
            p = (u_long *)((*p & 0xffffff) | 0x80000000);
        } else {
            if (empty) {
                first = p;
                empty = 0;
            }
            *last = (*last & 0xff000000) | addr;
            last = p;
            p = (u_long *)((*last & 0xffffff) | 0x80000000);
        }
    }
    ot_dest->length = 0;
    ot_dest->org = 0;
    if (empty) {
        ot_dest->tag = (GsOT_TAG *)0xffffff;
        return 0;
    }
    ot_dest->tag = (GsOT_TAG *)first;
    return ot_dest;
}
