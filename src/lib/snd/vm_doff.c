#include <sys/types.h>
#include "psyq/snd_vm.h"

void _SsVmDamperOff(void)
{
    _svm_damper = 0;
}
