/* Per-tick sequence volume decrescendo step. */

#include <sys/types.h>
#include <libsnd.h>

#include "psyq/snd_int.h"
#include "psyq/snd_vm.h"

void _SsSndDecrescendo(short sep_no, short seq_no)
{
    SndSeqScore *score;
    unsigned short voll;
    unsigned short volr;

    score = &_ss_score[sep_no][seq_no];
    score->vol_cnt--;

    if ((long)score->vol_cnt < 0) {
        _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
    } else if (score->vol_step > 0) {
        if ((long)score->vol_cnt % score->vol_step == 0) {
            score->vol_remain--;
            if (score->vol_remain >= 0) {
                _SsVmGetSeqVol(sep_no | (seq_no << 8), &voll, &volr);
                if (voll - 1 >= voll - score->vol_remain || volr - 1 >= volr - score->vol_remain) {
                    if (voll == 0 || volr == 0) {
                        _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
                    } else {
                        _SsVmSetSeqVol(sep_no | (seq_no << 8), voll - 1, volr - 1, 1);
                    }
                }
            } else {
                _SsVmSetSeqVol(sep_no | (seq_no << 8), 0, 0, 1);
                _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
            }
            if (score->vol_cnt == 0 || score->vol_remain <= 0) {
                _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
            }
        }
    } else if (score->vol_step < 0) {
        score->vol_remain += score->vol_step;
        if (score->vol_remain >= 0) {
            _SsVmGetSeqVol(sep_no | (seq_no << 8), &voll, &volr);
            if (voll + score->vol_step <= 0 && volr + score->vol_step <= 0) {
                _SsVmSetSeqVol(sep_no | (seq_no << 8), 0, 0, 1);
                _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
            }
            if ((long)(score->vol_time - score->vol_cnt) * (-score->vol_step) < score->vol_delta) {
                if (voll == 0 || volr == 0) {
                    _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
                } else {
                    _SsVmSetSeqVol(sep_no | (seq_no << 8), voll + score->vol_step, volr + score->vol_step, 1);
                }
            }
        } else {
            _SsVmSetSeqVol(sep_no | (seq_no << 8), 0, 0, 1);
            _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
        }
        if (score->vol_cnt == 0 || score->vol_remain <= 0) {
            _ss_score[sep_no][seq_no].flags &= ~SND_SEQ_FLAG_DECRES;
        }
    }

    _SsVmGetSeqVol(sep_no | (seq_no << 8), &score->saved_voll, &score->saved_volr);
}
