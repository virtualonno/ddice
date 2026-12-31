#include <sys/types.h>
#include <libspu.h>

#include "psyq/spu_int.h"

long SpuSetReverbDepth(SpuReverbAttr *attr)
{
    unsigned long mask = attr->mask;
    long all = (mask == 0);

    if (all || (mask & SPU_REV_DEPTHL)) {
        _spu_RXX[SPU_REG_RVOL_L] = attr->depth.left;
        _spu_rev_attr.depth.left = attr->depth.left;
    }
    if (all || (mask & SPU_REV_DEPTHR)) {
        _spu_RXX[SPU_REG_RVOL_R] = attr->depth.right;
        _spu_rev_attr.depth.right = attr->depth.right;
    }
    return 0;
}
