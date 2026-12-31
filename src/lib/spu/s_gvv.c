/* LIBSPU S_GVV: read current left/right voice volume registers. */

#include "psyq/spu_int.h"

void SpuGetVoiceVolume(int vNum, short *volL, short *volR)
{
    unsigned short *voice_reg = (unsigned short *)&_spu_RXX[vNum * SPU_VREG_COUNT];
    unsigned short raw_l = voice_reg[SPU_VREG_VOL_L];
    unsigned short raw_r = voice_reg[SPU_VREG_VOL_R];
    unsigned int l = raw_l & 0xffff;
    unsigned int r;

    if (l >= 0x4000) {
        int wrap = 0x8000;
        *volL = l - wrap;
    } else {
        *volL = raw_l;
    }

    r = raw_r & 0xffff;
    if (r >= 0x4000) {
        int wrap = 0x8000;
        *volR = r - wrap;
    } else {
        *volR = raw_r;
    }
}
