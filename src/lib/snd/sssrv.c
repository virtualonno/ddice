/* Scale 0..127 reverb volume levels into SPU reverb depth attributes. */
#include <sys/types.h>
#include <libspu.h>

void SsSetRVol(short voll, short volr)
{
    SpuReverbAttr attr;

    attr.mask = SPU_REV_DEPTHL | SPU_REV_DEPTHR;
    attr.depth.left = (short)((voll * 0x7fff) / 127);
    attr.depth.right = (short)((volr * 0x7fff) / 127);
    SpuSetReverbDepth(&attr);
}
