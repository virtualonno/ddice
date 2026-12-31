/* Schedule automatic volume fade on a single SPU voice channel. */
#include <sys/types.h>
#include <libspu.h>
#include <libsnd.h>
#include "psyq/snd_vm.h"

short SsUtAutoVol(short vc, short start_vol, short end_vol, short delta_time)
{
    _autovol = SetAutoVol;
    if ((u_short)vc >= SPU_VOICE_COUNT) {
        return -1;
    }
    SeAutoVol(vc, start_vol, end_vol, delta_time);
    return 0;
}
