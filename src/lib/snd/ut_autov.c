/* Schedule automatic volume fade on a single SPU voice channel.
 * Sony compiled SsUtAutoVol returning int rather than the short in <libsnd.h>. */
#include <sys/types.h>
#include "psyq/psx_hw.h"
#include "psyq/snd_autovol.h"

int SsUtAutoVol(short vc, short start_vol, short end_vol, short delta_time)
{
    int ret;

    _autovol = SetAutoVol;
    if ((u_short)vc >= SPU_VOICE_COUNT) {
        ret = -1;
    } else {
        SeAutoVol(vc, start_vol, end_vol, delta_time);
        ret = 0;
    }
    return ret;
}
