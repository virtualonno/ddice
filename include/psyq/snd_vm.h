/*
 * Internal voice-manager state, VAB descriptors, and flush/key-on routines for LIBSND.
 */
#ifndef _PSYQ_SND_VM_H_
#define _PSYQ_SND_VM_H_

#include <libspu.h>
#include <libsnd.h>
#include "psyq/psx_hw.h"

/* VAB table limits. */
#define VAB_TONES_PER_PROG      16
#define VAB_MAX_VAGS            256

/* Envelope history depth and full envelope level. */
#define SVM_ENVX_HIST_MAX       16
#define SVM_ENVX_MAX            0x7fff

#define SVM_MODE_STEREO         0
#define SVM_MODE_MONO           1
#define TONE_MODE_REVERB        0x04
#define SVM_SEQ_UTILITY         33      /* seq_sep_no of a voice SsUtKeyOnV keys on */
#define SVM_VAG_NOISE           0xff    /* VAG index selecting the SPU's noise generator */

/* VAB slots, and the states of _svm_vab_used[]. */
#define SVM_VAB_MAX             16
#define SVM_VAB_FREE            0
#define SVM_VAB_ACTIVE          1
#define SVM_VAB_HEAD_OPEN       2

/* _svm_sreg_dirty[] bits: the shadow registers _SsVmFlush/SpuVmFlush copies to the SPU. */
#define SREG_DIRTY_VOL_L        0x01
#define SREG_DIRTY_VOL          0x03
#define SREG_DIRTY_PITCH        0x04
#define SREG_DIRTY_START_ADDR   0x08
#define SREG_DIRTY_ADSR1        0x10
#define SREG_DIRTY_ADSR         0x30

/* SpuVmVoice.keystat */
#define KEYSTAT_OFF             0
#define KEYSTAT_TONE            1
#define KEYSTAT_NOISE           2

/* The voice being set up (_svm_cur, 0x20 bytes in LIBSND 4.1). */
typedef struct {
    unsigned char tones;
    unsigned char vab_id;
    signed char note;
    unsigned char fine;
    signed char vol;
    unsigned char pan;
    signed char prog;
    signed char prog_index;     /* the program's block of 16 tones in _svm_tn */
    unsigned char unused[2];    /* nothing reads them */
    signed char prog_mvol;
    unsigned char prog_mpan;
    signed char tone;
    signed char tone_vol;
    unsigned char tone_pan;
    signed char tone_prior;
    unsigned char tone_center;
    unsigned char tone_shift;
    unsigned char tone_min;
    unsigned char tone_max;
    unsigned char tone_mode;    /* TONE_MODE_* */
    short seq_sep_no;           /* sep number in the low byte, seq number in the high byte */
    short vag_idx;              /* 1-based VAG index, or SVM_VAG_NOISE */
    short voice;
    short sreg_offset;          /* voice * SPU_VREG_COUNT */
    short tone_index;           /* prog_index * 16 + tone */
} SpuVmCur;

/* One voice's state (_svm_voice[24], 0x36 bytes each in LIBSND 4.1+). */
typedef struct {
    short vag_id;
    short age;                  /* allocations since it was last assigned */
    short pitch;
    unsigned short envx;
    short vol;
    unsigned char pan;          /* 0x40 = center */
    short channel;
    short note;
    short seq_sep_no;           /* the owner's SpuVmCur.seq_sep_no, -1 for none */
    short prog_index;
    short prog;
    short tone;
    short vab_id;
    short prior;                /* assigned tone priority */
    unsigned char unused;       /* nothing reads it */
    signed char keystat;        /* KEYSTAT_* */
    short auto_vol;             /* nonzero: _SsVmFlush calls _autovol for the voice */
    short auto_vol_state[5];
    short auto_pan;             /* nonzero: _SsVmFlush calls _autopan for the voice */
    short auto_pan_state[5];
} SpuVmVoice;

extern SpuVmCur _svm_cur;
extern unsigned char _svm_vab_used[SVM_VAB_MAX];
extern unsigned long _svm_vab_total[SVM_VAB_MAX];
extern unsigned long _svm_vab_start[SVM_VAB_MAX];

extern short _svm_vab_count;
extern short kMaxPrograms;
extern VabHdr *_svm_vh;
extern ProgAtr *_svm_pg;
extern VagAtr *_svm_tn;
extern VabHdr *_svm_vab_vh[SVM_VAB_MAX];
extern ProgAtr *_svm_vab_pg[SVM_VAB_MAX];
extern VagAtr *_svm_vab_tn[SVM_VAB_MAX];
extern SpuReverbAttr _svm_rattr;

extern signed char _SsVmMaxVoice;
extern signed char _svm_auto_kof_mode;
extern short _svm_stereo_mono;
extern short _svm_damper;

extern unsigned short _svm_sreg_buf[SPU_VOICE_COUNT * SPU_VREG_COUNT];
extern unsigned char _svm_sreg_dirty[SPU_VOICE_COUNT];
extern unsigned short _svm_okon1;
extern unsigned short _svm_okon2;
extern unsigned short _svm_okof1;
extern unsigned short _svm_okof2;
extern unsigned short _svm_onos1;
extern unsigned short _svm_onos2;
extern unsigned short _svm_orev1;
extern unsigned short _svm_orev2;
extern SpuVmVoice _svm_voice[SPU_VOICE_COUNT];
extern long _svm_envx_ptr;
extern unsigned long _svm_envx_hist[SVM_ENVX_HIST_MAX];
extern void (*_autovol)(int);
extern void (*_autopan)(int);
extern long _snd_vmask;

extern void SeAutoVol(short vc, short start_vol, short end_vol, short delta_time);
extern void SetAutoVol(int vc);

extern void _SsVmInit(char max_voice);
extern void _SsVmDamperOff(void);
extern unsigned char _SsVmAlloc(short ignored);
extern void _SsVmDoAllocate(void);
extern void _SsVmKeyOnNow(short count, unsigned short pitch);
extern void _SsVmKeyOffNow(short unused);
extern short _SsVmGetSeqVol(short seq_sep_no, unsigned short *voll, unsigned short *volr);
extern short _SsVmSetSeqVol(short seq_sep_no, unsigned short voll, unsigned short volr, short unused);
extern void _SsVmSeqKeyOff(short seq_sep_no);
extern int _SsVmVSetUp(short vab_id, short prog);
extern unsigned short note2pitch(void);
extern unsigned short note2pitch2(unsigned short note, unsigned short fine);
extern void vmNoiseOn(unsigned char voice);
extern void vmNoiseOff(unsigned char voice);
extern void SpuVmFlush(void);
extern void _SsVmFlush(void);

#endif /* _PSYQ_SND_VM_H_ */
