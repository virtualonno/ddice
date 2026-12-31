/* LIBGS GS_103: GsDefDispBuff, the double buffer's two display areas. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

extern short PSDGPU;
extern short PSDOFSX[2], PSDOFSY[2];

/* Buffer 0 at (x0,y0), buffer 1 at (x1,y1). Offsets are always kept; in GPU
 * offset mode (PSDGPU) the drawing bases are zero, otherwise the same. */
void GsDefDispBuff(u_short x0, u_short y0, u_short x1, u_short y1)
{
    PSDOFSX[0] = x0;
    PSDOFSX[1] = x1;
    PSDOFSY[0] = y0;
    PSDOFSY[1] = y1;
    if (PSDGPU) {
        PSDBASEX[0] = 0;
        PSDBASEX[1] = 0;
        PSDBASEY[0] = 0;
        PSDBASEY[1] = 0;
    } else {
        PSDBASEX[0] = x0;
        PSDBASEX[1] = x1;
        PSDBASEY[0] = y0;
        PSDBASEY[1] = y1;
    }
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}
