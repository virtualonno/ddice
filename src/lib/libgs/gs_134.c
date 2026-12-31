#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "psyq/libgs_int.h"

/* GsGetLs: the local-screen matrix of coord. Walks up the parent chain to
 * the first coordinate whose cached local-world matrix (workm) is current for
 * this frame (flg == PSDCNT), recomputes the stale ones below it, then
 * multiplies by the world-screen matrix. */
void GsGetLs(GsCOORDINATE2 *coord, MATRIX *m)
{
    GsCOORDINATE2 *entry = coord;
    int depth = 0;
    int changed = 100;
    GsCOORDINATE2 *parent;

    for (;; entry = parent, depth++) {
        DSTACK[depth] = entry;
        parent = entry->super;
        if (parent == WORLD) {
            if (entry->flg == PSDCNT || entry->flg == 0) {
                entry->workm = entry->coord;
                *m = entry->workm;
                entry->flg = PSDCNT;
            } else if (changed == 100) {
                *m = DSTACK[0]->workm;
                depth = 0;
            } else {
                depth = changed + 1;
                *m = DSTACK[depth]->workm;
            }
            break;
        }
        if (entry->flg == PSDCNT) {
            *m = entry->workm;
            break;
        }
        if (entry->flg == 0)
            changed = depth;
    }

    while (depth > 0) {
        GsMulCoord3(m, &DSTACK[depth - 1]->coord);
        DSTACK[depth - 1]->workm = *m;
        DSTACK[depth - 1]->flg = PSDCNT;
        depth--;
    }
    GsMulCoord2(&GsWSMATRIX, m);
}
