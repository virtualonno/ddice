/* Older banner snapshot. */
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/hud.h"
GsSPRITE banner_sprite;

void demo_init_banner_sprite(int tpage,int blend)
{
    banner_sprite.attribute=0x10000000|(blend<<24);
    banner_sprite.x=0;
    banner_sprite.y=-220;
    banner_sprite.w=212;
    banner_sprite.h=64;
    banner_sprite.tpage=tpage;
    banner_sprite.u=0;banner_sprite.v=128;
    banner_sprite.cx=0;banner_sprite.cy=491;
    banner_sprite.mx=0;banner_sprite.my=0;
    banner_sprite.scalex=4096;banner_sprite.scaley=4096;
    banner_sprite.rotate=0;
    demo_update_order_table_near_limit();demo_update_order_table_far_limit();
}

void draw_color_cycling_banner(GsOT *ot)
{
    int r,g,b;
    r=rsin(ginfo.frame%256*16)/64+96;
    g=rsin((ginfo.frame+8)%256*16)/64+144;
    b=rsin((ginfo.frame+32)%256*16)/64+144;
    banner_sprite.r=r;banner_sprite.g=g;banner_sprite.b=b;
    banner_sprite.x=-318;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=-106;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=106;GsSortFastSprite(&banner_sprite,ot,ot_first);
}

void demo_draw_pulsing_blue_banner(GsOT *ot)
{
    int color=rsin(ginfo.frame%256*16)/64+96;
    banner_sprite.r=color*5/8;
    banner_sprite.g=color*5/8;
    banner_sprite.b=color;
    banner_sprite.x=-318;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=-106;GsSortFastSprite(&banner_sprite,ot,ot_first);
    banner_sprite.x=106;GsSortFastSprite(&banner_sprite,ot,ot_first);
}
