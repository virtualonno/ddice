/* Write a reverb preset's registers to the SPU (_spu_setReverbAttr). */
#include <sys/types.h>
#include <libspu.h>

#include "psyq/spu_int.h"

/* A zero mask writes every register; otherwise only the registers whose mask bit is set. */
void _spu_setReverbAttr(SpuReverbPreset *param)
{
    unsigned long mask = param->mask;
    long all = mask == 0;

    if (all || (mask & SPU_REV_MASK_dAPF1)) {
        _spu_RXX[SPU_REG_REV_dAPF1] = param->dAPF1;
    }
    if (all || (mask & SPU_REV_MASK_dAPF2)) {
        _spu_RXX[SPU_REG_REV_dAPF2] = param->dAPF2;
    }
    if (all || (mask & SPU_REV_MASK_vIIR)) {
        _spu_RXX[SPU_REG_REV_vIIR] = param->vIIR;
    }
    if (all || (mask & SPU_REV_MASK_vCOMB1)) {
        _spu_RXX[SPU_REG_REV_vCOMB1] = param->vCOMB1;
    }
    if (all || (mask & SPU_REV_MASK_vCOMB2)) {
        _spu_RXX[SPU_REG_REV_vCOMB2] = param->vCOMB2;
    }
    if (all || (mask & SPU_REV_MASK_vCOMB3)) {
        _spu_RXX[SPU_REG_REV_vCOMB3] = param->vCOMB3;
    }
    if (all || (mask & SPU_REV_MASK_vCOMB4)) {
        _spu_RXX[SPU_REG_REV_vCOMB4] = param->vCOMB4;
    }
    if (all || (mask & SPU_REV_MASK_vWALL)) {
        _spu_RXX[SPU_REG_REV_vWALL] = param->vWALL;
    }
    if (all || (mask & SPU_REV_MASK_vAPF1)) {
        _spu_RXX[SPU_REG_REV_vAPF1] = param->vAPF1;
    }
    if (all || (mask & SPU_REV_MASK_vAPF2)) {
        _spu_RXX[SPU_REG_REV_vAPF2] = param->vAPF2;
    }
    if (all || (mask & SPU_REV_MASK_mLSAME)) {
        _spu_RXX[SPU_REG_REV_mLSAME] = param->mLSAME;
    }
    if (all || (mask & SPU_REV_MASK_mRSAME)) {
        _spu_RXX[SPU_REG_REV_mRSAME] = param->mRSAME;
    }
    if (all || (mask & SPU_REV_MASK_mLCOMB1)) {
        _spu_RXX[SPU_REG_REV_mLCOMB1] = param->mLCOMB1;
    }
    if (all || (mask & SPU_REV_MASK_mRCOMB1)) {
        _spu_RXX[SPU_REG_REV_mRCOMB1] = param->mRCOMB1;
    }
    if (all || (mask & SPU_REV_MASK_mLCOMB2)) {
        _spu_RXX[SPU_REG_REV_mLCOMB2] = param->mLCOMB2;
    }
    if (all || (mask & SPU_REV_MASK_mRCOMB2)) {
        _spu_RXX[SPU_REG_REV_mRCOMB2] = param->mRCOMB2;
    }
    if (all || (mask & SPU_REV_MASK_dLSAME)) {
        _spu_RXX[SPU_REG_REV_dLSAME] = param->dLSAME;
    }
    if (all || (mask & SPU_REV_MASK_dRSAME)) {
        _spu_RXX[SPU_REG_REV_dRSAME] = param->dRSAME;
    }
    if (all || (mask & SPU_REV_MASK_mLDIFF)) {
        _spu_RXX[SPU_REG_REV_mLDIFF] = param->mLDIFF;
    }
    if (all || (mask & SPU_REV_MASK_mRDIFF)) {
        _spu_RXX[SPU_REG_REV_mRDIFF] = param->mRDIFF;
    }
    if (all || (mask & SPU_REV_MASK_mLCOMB3)) {
        _spu_RXX[SPU_REG_REV_mLCOMB3] = param->mLCOMB3;
    }
    if (all || (mask & SPU_REV_MASK_mRCOMB3)) {
        _spu_RXX[SPU_REG_REV_mRCOMB3] = param->mRCOMB3;
    }
    if (all || (mask & SPU_REV_MASK_mLCOMB4)) {
        _spu_RXX[SPU_REG_REV_mLCOMB4] = param->mLCOMB4;
    }
    if (all || (mask & SPU_REV_MASK_mRCOMB4)) {
        _spu_RXX[SPU_REG_REV_mRCOMB4] = param->mRCOMB4;
    }
    if (all || (mask & SPU_REV_MASK_dLDIFF)) {
        _spu_RXX[SPU_REG_REV_dLDIFF] = param->dLDIFF;
    }
    if (all || (mask & SPU_REV_MASK_dRDIFF)) {
        _spu_RXX[SPU_REG_REV_dRDIFF] = param->dRDIFF;
    }
    if (all || (mask & SPU_REV_MASK_mLAPF1)) {
        _spu_RXX[SPU_REG_REV_mLAPF1] = param->mLAPF1;
    }
    if (all || (mask & SPU_REV_MASK_mRAPF1)) {
        _spu_RXX[SPU_REG_REV_mRAPF1] = param->mRAPF1;
    }
    if (all || (mask & SPU_REV_MASK_mLAPF2)) {
        _spu_RXX[SPU_REG_REV_mLAPF2] = param->mLAPF2;
    }
    if (all || (mask & SPU_REV_MASK_mRAPF2)) {
        _spu_RXX[SPU_REG_REV_mRAPF2] = param->mRAPF2;
    }
    if (all || (mask & SPU_REV_MASK_vLIN)) {
        _spu_RXX[SPU_REG_REV_vLIN] = param->vLIN;
    }
    if (all || (mask & SPU_REV_MASK_vRIN)) {
        _spu_RXX[SPU_REG_REV_vRIN] = param->vRIN;
    }
}
