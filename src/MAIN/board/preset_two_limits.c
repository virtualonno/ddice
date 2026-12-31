/* Normalize the existing configuration record with index two. */
#include "dd/state.h"

void clamp_mode_preset_two(void)
{
    int i=2,value;
    limitRange(mode_configs[i].mode,0,5);
    limitRange(mode_configs[i].width,9,11);
    limitRange(mode_configs[i].depth,9,11);
    limitRange(mode_configs[i].player_count,5,5);
    limitRange(mode_configs[i].object_count,40,55);
    limitRange(mode_configs[i].initial_dice,40,55);
    limitRange(mode_configs[i].model,5,8);
    limitRange(mode_configs[i].mode_param,0,10);
    limitRange(mode_configs[i].offset,0,5);
    value=mode_configs[i].extra_flag;
    if(value!=0)value=0;
    mode_configs[i].extra_flag=value;
    mode_configs[i].theme=(unsigned)mode_configs[i].theme>9?9:mode_configs[i].theme;
    limitRange(mode_configs[i].bgm_track,10,12);
    limitRange(mode_configs[i].alt_bgm_track,12,12);
    limitRange(mode_configs[i].kind,1,5);
}
