/* Packed puzzle completion flags and celebration particles. */
#include <stdlib.h>
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/state.h"

#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

int progress_particle_total=-1;
static int progress_particle_remaining=-1;
static int progress_particle_phase=0;
/* The records screen's highlighted row; the name entry sets it. */
int effect_record_index;
/* Only the active prefix is known; storage and full extents remain external. */
static int progress_particle_x[50], progress_particle_y[50], progress_particle_scale[50];

#define PUZZLE_FLAGS_OFFSET 0x1a0

void clear_puzzle_progress_flags(void)
{
    int i=249;
    u_char *p=(u_char *)&display_state+i;
    do {
        p[PUZZLE_FLAGS_OFFSET]=0;
        p--;
    } while(--i>=0);
}

int get_puzzle_status(int id)
{
    int bits;
    id=-id;
    bits=display_state.packed[(id-1)/4];
    switch((id-1)%4) {
    case 0: break;
    case 1: bits=(u_int)bits>>2;break;
    case 2: bits=(u_int)bits>>4;break;
    case 3: bits=(u_int)bits>>6;break;
    }
    switch(bits&3) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    }
}

void set_puzzle_status(int id, int status)
{
    int states[4];
    u_char bits[4];
    int group,i;
    id=-id-1;
    group=id-id%4;
    for(i=0;i<4;i++) states[i]=get_puzzle_status(-(group+i)-1);
    states[id%4]=status;
    for(i=0;i<4;i++) {
        switch(states[i]) {
        case 0: bits[i]=0;break;
        case 1: bits[i]=1;break;
        case 2: bits[i]=2;break;
        case 3: bits[i]=3;break;
        }
    }
    display_state.packed[group/4]=(bits[3]<<6)+(bits[2]<<4)+(bits[1]<<2)+bits[0];
}
int count_puzzles_above_status(int kind)
{
    int count=0,i;
    for(i=0;i<1000;i++) {
        switch(get_puzzle_status(-i-1)) {
        case PUZZLE_STATUS_UNCLEARED: break;
        case PUZZLE_STATUS_CLEARED: if(kind>0) break; /* fallthrough */
        case PUZZLE_STATUS_ONE_MARK: if(kind>=2) break; /* fallthrough */
        case PUZZLE_STATUS_TWO_MARKS: count++;break;
        }
    }
    return count;
}

void init_progress_particles(void)
{
    int i=0, count=0;
    if(count_puzzles_above_status(0)!=1000) {
        progress_particle_remaining=progress_particle_total=-1;
    } else {
        for(i=0;i<100;i++) if(display_state.enabled[i]<0) count++;
        progress_particle_remaining=progress_particle_total=count+count_puzzles_above_status(1)+count_puzzles_above_status(2);
        for(i=0;i<50;i++) {
            progress_particle_x[i]=rand()%640-320;
            progress_particle_y[i]=rand()%(2 * PARTICLE_EDGE) - 3 * PARTICLE_EDGE;
            if(i>=progress_particle_total) progress_particle_y[i]=-1000;
            progress_particle_scale[i]=4096-50*(rand()%50);
        }
    }
}
void update_and_draw_progress_particles(GsOT *ot)
{
    int i;
    if(progress_particle_remaining>0) {
        progress_particle_phase++;
        for(i=0;i<50;i++) {
            if(progress_particle_y[i]>-1000) { progress_particle_y[i]++;progress_particle_x[i]++; }
            if(progress_particle_x[i]>=320) progress_particle_x[i]=-320;
            if(progress_particle_y[i]>=PARTICLE_EDGE) {
                progress_particle_remaining--;
                if(progress_particle_remaining>=50) progress_particle_y[i]=-PARTICLE_EDGE;
                else progress_particle_y[i]=-1000;
            }
            draw_pulsing_notice(progress_particle_x[i],progress_particle_y[i],ot,progress_particle_scale[i],progress_particle_phase+i*5);
        }
    }
}
