/* Read the current ADSR envelope level for an SPU voice. */
#include "psyq/spu_int.h"

void SpuGetVoiceEnvelope(int voice_num, short *envx)
{
    *envx = (short)_spu_RXX[voice_num * SPU_VREG_COUNT + SPU_VREG_ENVX];
}
