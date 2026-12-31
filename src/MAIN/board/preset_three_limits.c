/* Normalize the existing configuration record with index three. */
#include "dd/state.h"

void normalize_mode_preset_three(void)
{
    int i=3,value;
    limitRange(mode_configs[i].mode,0,0);
    limitRange(mode_configs[i].width,7,7);
    limitRange(mode_configs[i].depth,7,7);
    limitRange(mode_configs[i].player_count,2,2);
    limitRange(mode_configs[i].object_count,6,6);
    limitRange(mode_configs[i].initial_dice,6,6);
    limitRange(mode_configs[i].model,5,5);
    limitRange(mode_configs[i].mode_param,0,10);
    limitRange(mode_configs[i].offset,0,5);
    value=mode_configs[i].extra_flag;
    if(value!=0)value=0;
    mode_configs[i].extra_flag=value;
    mode_configs[i].theme=(unsigned)mode_configs[i].theme>19?19:mode_configs[i].theme;
    limitRange(mode_configs[i].bgm_track,12,12);
    limitRange(mode_configs[i].alt_bgm_track,12,12);
    limitRange(mode_configs[i].kind,0,0);
}
