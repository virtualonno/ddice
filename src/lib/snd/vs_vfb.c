/* Mark a VAB whose head was opened with SsVabOpenHead as having its body in
 * SPU memory already, without transferring it. */

#include <sys/types.h>
#include <libspu.h>
#include <libsnd.h>

#include "psyq/snd_vm.h"
#include "psyq/spu_int.h"

short SsVabFakeBody(short vabid)
{
    if ((unsigned short)vabid > SVM_VAB_MAX) {
        return -1;
    }
    if (_svm_vab_used[vabid] != SVM_VAB_HEAD_OPEN) {
        return -1;
    }
    _spu_setInTransfer(0);
    _svm_vab_used[vabid] = SVM_VAB_ACTIVE;
    return vabid;
}
