#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "psyq/libgs_int.h"

void GsSetClip2D(RECT *rectp)
{
    CLIP2.x = rectp->x;
    CLIP2.y = rectp->y;
    CLIP2.w = rectp->w;
    CLIP2.h = rectp->h;
}
