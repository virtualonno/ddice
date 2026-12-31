/* Normalize the existing configuration records with indices zero and one. */
#include "dd/state.h"

void clamp_mode_config_zero(void)
{
    int i=0,value;
    limitRange(mode_configs[i].mode,0,3);
    limitRange(mode_configs[i].width,7,7);
    limitRange(mode_configs[i].depth,7,7);
    limitRange(mode_configs[i].player_count,2,2);
    limitRange(mode_configs[i].object_count,0,49);
    limitRange(mode_configs[i].initial_dice,0,49);
    limitRange(mode_configs[i].model,5,5);
    limitRange(mode_configs[i].mode_param,0,10);
    limitRange(mode_configs[i].offset,0,5);
    value=mode_configs[i].extra_flag;
    if(value!=0)value=0;
    mode_configs[i].extra_flag=value;
    mode_configs[i].theme=(unsigned)mode_configs[i].theme>19?19:mode_configs[i].theme;
    limitRange(mode_configs[i].bgm_track,6,12);
    limitRange(mode_configs[i].alt_bgm_track,12,12);
    limitRange(mode_configs[i].kind,0,2);
}

void clamp_mode_config_one(void)
{
    int i=1,value;
    limitRange(mode_configs[i].mode,0,5);
    limitRange(mode_configs[i].width,6,8);
    limitRange(mode_configs[i].depth,6,8);
    limitRange(mode_configs[i].player_count,2,2);
    limitRange(mode_configs[i].object_count,24,36);
    limitRange(mode_configs[i].initial_dice,14,20);
    limitRange(mode_configs[i].model,5,8);
    limitRange(mode_configs[i].mode_param,0,10);
    limitRange(mode_configs[i].offset,0,5);
    value=mode_configs[i].extra_flag;
    if(value!=0)value=0;
    mode_configs[i].extra_flag=value;
    mode_configs[i].theme=(unsigned)mode_configs[i].theme>19?19:mode_configs[i].theme;
    limitRange(mode_configs[i].bgm_track,9,12);
    limitRange(mode_configs[i].alt_bgm_track,12,12);
    limitRange(mode_configs[i].kind,0,15);
}
