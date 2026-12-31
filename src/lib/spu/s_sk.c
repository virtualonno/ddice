/*
 * Key voices on or off. With SPU_ENV_EVENT_QUEUEING the request waits in
 * _spu_RQ (KON at [0..1], KOFF at [2..3]) for SpuFlush; otherwise it goes
 * straight to the KON/KOFF registers. _spu_keystat tracks keyed-on voices.
 */
#include <sys/types.h>
#include <libspu.h>

#include "psyq/spu_int.h"

void SpuSetKey(long on_off, unsigned long voice_bit)
{
    unsigned short lo;
    unsigned short hi;

    voice_bit &= SPU_ALLCH;
    lo = voice_bit;
    hi = voice_bit >> 16;

    switch (on_off) {
    case SPU_ON:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[SPU_REG_KON_L - SPU_REG_KON_L] = lo;
            _spu_RQ[SPU_REG_KON_H - SPU_REG_KON_L] = hi;
            _spu_RQmask |= 1;
            _spu_RQvoice |= voice_bit;
            if (_spu_RQ[SPU_REG_KOFF_L - SPU_REG_KON_L] & voice_bit) {
                _spu_RQ[SPU_REG_KOFF_L - SPU_REG_KON_L] &= ~voice_bit;
            }
            if (_spu_RQ[SPU_REG_KOFF_H - SPU_REG_KON_L] & (voice_bit >> 16)) {
                _spu_RQ[SPU_REG_KOFF_H - SPU_REG_KON_L] &= ~(voice_bit >> 16);
            }
        } else {
            _spu_RXX[SPU_REG_KON_L] = lo;
            _spu_RXX[SPU_REG_KON_H] = hi;
            _spu_keystat |= voice_bit;
        }
        break;
    case SPU_OFF:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[SPU_REG_KOFF_L - SPU_REG_KON_L] = lo;
            _spu_RQ[SPU_REG_KOFF_H - SPU_REG_KON_L] = hi;
            _spu_RQmask |= 1;
            _spu_RQvoice &= ~voice_bit;
            if (_spu_RQ[SPU_REG_KON_L - SPU_REG_KON_L] & voice_bit) {
                _spu_RQ[SPU_REG_KON_L - SPU_REG_KON_L] &= ~voice_bit;
            }
            if (_spu_RQ[SPU_REG_KON_H - SPU_REG_KON_L] & (voice_bit >> 16)) {
                _spu_RQ[SPU_REG_KON_H - SPU_REG_KON_L] &= ~(voice_bit >> 16);
            }
        } else {
            _spu_RXX[SPU_REG_KOFF_L] = lo;
            _spu_RXX[SPU_REG_KOFF_H] = hi;
            _spu_keystat &= ~voice_bit;
        }
        break;
    }
}