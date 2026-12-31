/* Consecutive banner routines; larger original-unit extent remains open. */
#include "dd/main_config.h"
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/hud.h"
GsSPRITE banner_sprite;

void init_banner_sprite(int tpage,int blend)
{
    banner_sprite.attribute=0x10000000|(blend<<24);
    banner_sprite.x=0;
    banner_sprite.y=DD_VIDEO_PAL ? -240 : -220;
    banner_sprite.w=212;
    banner_sprite.h=64;
    banner_sprite.tpage=tpage;
    banner_sprite.u=0;banner_sprite.v=128;
    banner_sprite.cx=DD_VIDEO_PAL ? 864 : 0;
    banner_sprite.cy=DD_VIDEO_PAL ? 251 : 491;
    banner_sprite.mx=0;banner_sprite.my=0;
    banner_sprite.scalex=4096;banner_sprite.scaley=4096;
    banner_sprite.rotate=0;
    update_order_table_near_limit();update_order_table_far_limit();
}
void draw_fading_color_cycle_banner(GsOT *ot)
{
    int r,g,b;
    if(frame_accumulator<33) {
        r=(rsin(ginfo.frame%256*16)/64+96)*(32-frame_accumulator)/32;
        g=(rsin((ginfo.frame+8)%256*16)/64+144)*(32-frame_accumulator)/32;
        b=(rsin((ginfo.frame+32)%256*16)/64+144)*(32-frame_accumulator)/32;
        banner_sprite.r=r;banner_sprite.g=g;banner_sprite.b=b;
        banner_sprite.x=-318;GsSortFastSprite(&banner_sprite,ot,ot_first);
        banner_sprite.x=-106;GsSortFastSprite(&banner_sprite,ot,ot_first);
        banner_sprite.x=106;GsSortFastSprite(&banner_sprite,ot,ot_first);
    }
}
void draw_pulsing_blue_banner(GsOT *ot)
{
    int color=rsin(ginfo.frame%256*16)/64+96;
    banner_sprite.r=color*5/8;
    banner_sprite.g=color*5/8;
    banner_sprite.b=color;
    banner_sprite.x=-318;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=-106;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=106;GsSortFastSprite(&banner_sprite,ot,ot_first);
}
