#include <sys/types.h>
#include "psyq/snd_vm.h"

void SsUtSetReverbDelay(short delay)
{
    _svm_rattr.mask = SPU_REV_DELAYTIME;
    _svm_rattr.delay = delay;
    SpuSetReverbModeParam(&_svm_rattr);
}
