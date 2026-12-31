/* Board-edge colour and texture projection for the older snapshot. */
#include "dd/effects.h"
#include "dd/dice.h"
#include "dd/hud.h"

int demo_unpack_screen_x(long);
int demo_unpack_screen_y(long);

void demo_initialize_board_wall_geometry(void)
{
    long xy0,xy1,xy2,xy3,p,flag;
    int i,w,h;
    int border=32;
    u_char r,g,b;
    r=board_squares[0][0].small.r0/8;
    g=board_squares[0][0].small.g0/8;
    b=board_squares[0][0].small.b0/8;
    w=player_config->width*530;
    h=player_config->depth*530;
    for(i=0;i<4;i++) {
        SetPolyF4(&wall_quads[i]);
        setRGB0(&wall_quads[i],r,g,b);
        SetPolyFT4(&effect_wall_textures[i]);
        SetShadeTex(&effect_wall_textures[i],0);
        setRGB0(&effect_wall_textures[i],48,48,48);
        effect_wall_textures[i].tpage=GetTPage(1,0,640,256);
        effect_wall_textures[i].clut=GetClut(0,482);
        setUV4(&effect_wall_textures[i],0,213,255,213,0,213+border-1,255,213+border-1);
    }
    setVector(&effect_wall_vertices[0],-w+30,0,-h);
    setVector(&effect_wall_vertices[1],w-30,0,-h);
    setVector(&effect_wall_vertices[2],-w+30,1000,-h);
    setVector(&effect_wall_vertices[3],w-30,1000,-h);
    setUV4(&effect_wall_textures[0],0,255,255,255,0,255-border,255,255-border);
    setVector(&effect_wall_vertices[4],w,0,-h+30);
    setVector(&effect_wall_vertices[5],w,0,h-30);
    setVector(&effect_wall_vertices[6],w,1000,-h+30);
    setVector(&effect_wall_vertices[7],w,1000,h-30);
    setUV4(&effect_wall_textures[1],255,255,255,0,255-border,255,255-border,0);
    setVector(&effect_wall_vertices[8],-w+30,0,h);
    setVector(&effect_wall_vertices[9],w-30,0,h);
    setVector(&effect_wall_vertices[10],-w+30,1000,h);
    setVector(&effect_wall_vertices[11],w-30,1000,h);
    setUV4(&effect_wall_textures[2],0,0,255,0,0,border,255,border);
    setVector(&effect_wall_vertices[12],-w,0,-h+30);
    setVector(&effect_wall_vertices[13],-w,0,h-30);
    setVector(&effect_wall_vertices[14],-w,1000,-h+30);
    setVector(&effect_wall_vertices[15],-w,1000,h-30);
    setUV4(&effect_wall_textures[3],0,255,0,0,border,255,border,0);
    PushMatrix();
    GsSetLsMatrix(&world_matrix);
    for(i=0;i<4;i++) {
        RotTransPers4(&effect_wall_vertices[i*4],&effect_wall_vertices[i*4+1],&effect_wall_vertices[i*4+2],&effect_wall_vertices[i*4+3],&xy0,&xy1,&xy2,&xy3,&p,&flag);
        setXY4(&wall_quads[i],demo_unpack_screen_x(xy0),demo_unpack_screen_y(xy0),demo_unpack_screen_x(xy1),demo_unpack_screen_y(xy1),demo_unpack_screen_x(xy2),demo_unpack_screen_y(xy2),demo_unpack_screen_x(xy3),demo_unpack_screen_y(xy3));
        setXY4(&effect_wall_textures[i],demo_unpack_screen_x(xy0),demo_unpack_screen_y(xy0),demo_unpack_screen_x(xy1),demo_unpack_screen_y(xy1),demo_unpack_screen_x(xy2),demo_unpack_screen_y(xy2),demo_unpack_screen_x(xy3),demo_unpack_screen_y(xy3));
    }
    PopMatrix();
}
int demo_unpack_screen_x(long xy)
{
    return xy & 65535;
}
int demo_unpack_screen_y(long xy)
{
    return xy >> 16;
}

int demo_project_and_draw_visible_board_walls(GsOT *ot)
{
    long xy0,xy1,xy2,xy3,p,flag;
    int i,angle; POLY_F4 *pf; POLY_FT4 *pt;
    if(player_config->camera.pitch < -824) return;
    if(ginfo.mode==GAME_MODE_PUZZLE) return;
    angle=player_config->camera.yaw;
    if(angle<0) angle=angle%4096+4096;
    else angle=angle%4096;
    PushMatrix();
    GsSetLsMatrix(&world_matrix);
    for(i=0;i<4;i++) {
        if(i==0 && (angle<1200 || angle>2912)) continue;
        if(i==1 && (angle<160 || angle>1888)) continue;
        if(i==2 && (angle>=880 && angle<=3232)) continue;
        if(i==3 && (angle<2192 || angle>3952)) continue;
        if((u_int)player_config->theme<=18) {
            pf=&wall_quads[i];
            RotTransPers4(&effect_wall_vertices[i*4],&effect_wall_vertices[i*4+1],&effect_wall_vertices[i*4+2],&effect_wall_vertices[i*4+3],&xy0,&xy1,&xy2,&xy3,&p,&flag);
            setXY4(pf,demo_unpack_screen_x(xy0),demo_unpack_screen_y(xy0),demo_unpack_screen_x(xy1),demo_unpack_screen_y(xy1),demo_unpack_screen_x(xy2),demo_unpack_screen_y(xy2),demo_unpack_screen_x(xy3),demo_unpack_screen_y(xy3));
            GsSortPoly(pf,ot,ot_limit+1);
        } else {
            pt=&effect_wall_textures[i];
            RotTransPers4(&effect_wall_vertices[i*4],&effect_wall_vertices[i*4+1],&effect_wall_vertices[i*4+2],&effect_wall_vertices[i*4+3],&xy0,&xy1,&xy2,&xy3,&p,&flag);
            setXY4(pt,demo_unpack_screen_x(xy0),demo_unpack_screen_y(xy0),demo_unpack_screen_x(xy1),demo_unpack_screen_y(xy1),demo_unpack_screen_x(xy2),demo_unpack_screen_y(xy2),demo_unpack_screen_x(xy3),demo_unpack_screen_y(xy3));
            GsSortPoly(pt,ot,ot_limit+1);
        }
    }
    PopMatrix();
}
int demo_draw_cached_board_walls(GsOT *ot)
{
    int i,angle;
    if(player_config->camera.pitch < -824) return;
    if(ginfo.mode==GAME_MODE_PUZZLE) return;
    angle=player_config->camera.yaw;
    for(i=0;i<4;i++) {
        if(i==0 && (angle<1200 || angle>2912)) continue;
        if(i==1 && (angle<160 || angle>1888)) continue;
        if(i==2) continue;
        if(i==3 && (angle<2192 || angle>3952)) continue;
        if((u_int)player_config->theme<=18) GsSortPoly(&wall_quads[i],ot,ot_limit+1);
        else GsSortPoly(&effect_wall_textures[i],ot,ot_limit+1);
    }
}
