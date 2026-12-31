/* Interpolation helpers retained alongside their inlined rolling copies. */
#include "dd/state.h"
#include <libmath.h>

int demo_roll_position(int x,int y)
{
    int row;
    row=x*1060/(1060/display_state.speed)+530;
    return row+y*1060;
}

int demo_roll_height(int x)
{
    int step,s;
    step=1060/display_state.speed;
    s=csin((x>=0 ? 4096*x : -4096*x)/4/step+512);
    return 1000-s*1000/csqrt(8192);
}

int demo_roll_angle(int x,int y)
{
    return x*1024/(1060/display_state.speed)+y;
}
