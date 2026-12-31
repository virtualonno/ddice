/* Key on an SPU voice as a noise generator using current voice-manager state. */

#include <sys/types.h>
#include <libspu.h>
#include <libsnd.h>

#include "psyq/snd_int.h"
#include "psyq/snd_vm.h"

void vmNoiseOn(unsigned char voice)
{
    long vab_vol;
    unsigned long lvol;
    unsigned long rvol;
    unsigned long voll;
    unsigned long volr;
    unsigned short mask_lo;
    unsigned short mask_hi;
    short seq_sep_no;
    unsigned long pan;
    unsigned int voice_idx;
    short i;
    SndSeqScore *score;

    seq_sep_no = _svm_cur.seq_sep_no;
    vab_vol = _svm_vh->mvol * 0x3fff;
    lvol = (_svm_cur.vol * vab_vol) / (127 * 127);
    rvol = (lvol * _svm_cur.prog_mvol * _svm_cur.tone_vol) / (127 * 127);

    /* SsUtKeyOnV's voices (33) read _ss_score[33], past its 32 entries; score goes unused */
    score = &_ss_score[seq_sep_no & 0xff][(seq_sep_no & 0xff00) >> 8];

    lvol = rvol;
    if (seq_sep_no != SVM_SEQ_UTILITY) {
        lvol = (rvol * score->voll) / 127;
        rvol = (rvol * score->volr) / 127;
    }

    pan = (signed char)_svm_cur.tone_pan;
    if (pan < 64) {
        voll = lvol;
        volr = (rvol * pan) / 63;
    } else {
        voll = (lvol * (127 - pan)) / 63;
        volr = rvol;
    }

    pan = (signed char)_svm_cur.prog_mpan;
    if (pan < 64) {
        volr = (volr * pan) / 63;
    } else {
        voll = (voll * (127 - pan)) / 63;
    }

    pan = (signed char)_svm_cur.pan;
    if (pan < 64) {
        volr = (pan * volr) / 63;
    } else {
        voll = (voll * (127 - pan)) / 63;
    }

    if (_svm_stereo_mono == SVM_MODE_MONO) {
        if (voll < volr) {
            voll = volr;
        } else {
            volr = voll;
        }
    }

    if (_svm_cur.seq_sep_no != SVM_SEQ_UTILITY) {
        voll = (voll * voll) / 0x3fff;
        volr = (volr * volr) / 0x3fff;
    }

    voice_idx = voice;
    SpuSetNoiseClock((_svm_cur.note - (signed char)_svm_cur.tone_center) & SPUCNT_NOISE_CLK_MASK);

    _svm_sreg_buf[voice_idx * SPU_VREG_COUNT + SPU_VREG_VOL_R] = volr;
    _svm_sreg_buf[voice_idx * SPU_VREG_COUNT + SPU_VREG_VOL_L] = voll;
    _svm_sreg_dirty[voice_idx] |= SREG_DIRTY_VOL;

    if (voice_idx < 16) {
        mask_lo = 1 << voice_idx;
        mask_hi = 0;
    } else {
        mask_lo = 0;
        mask_hi = 1 << (voice_idx - 16);
    }

    _svm_voice[voice].pitch = 10;
    for (i = 0; i < _SsVmMaxVoice; i++) {
        if ((_snd_vmask & (1 << i)) == 0) {
            _svm_voice[i].keystat &= KEYSTAT_TONE;
        }
    }
    _svm_voice[voice].keystat = KEYSTAT_NOISE;

    _svm_okon1 |= mask_lo;
    _svm_okon2 |= mask_hi;
    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;

    if (_svm_cur.tone_mode & TONE_MODE_REVERB) {
        _svm_orev1 |= mask_lo;
        _svm_orev2 |= mask_hi;
    } else {
        _svm_orev1 &= ~mask_lo;
        _svm_orev2 &= ~mask_hi;
    }

    _svm_onos1 = mask_lo;
    _svm_onos2 = mask_hi;
}
