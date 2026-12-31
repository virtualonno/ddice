/* Visual effects, colour fading, cursor boxes, and HUD overlays. */
#include <rand.h>
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/dice.h"
#include "dd/tim_slots.h"
#include <stdio.h>
#include "dd/main_config.h"
#include "dd/locale.h"
#include "dd/font.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/menus.h"
#include "dd/demo.h"

struct EFFECT_FADE effect_fade;
static struct EFFECT_CLOCK effect_clock;
GsSPRITE hud_sprite, tim_sprite;
struct EFFECT_SELECTION effect_selection;
struct EFFECT_HUD slot_panels[2];
POLY_FT4 rotating_die;
GsSPRITE bonus_sprite, menu_sprites[6];
POLY_FT4 hud_icon;
POLY_F4 box_fill;
POLY_FT4 hud_highlight, effect_square, cursor_border, menu_direction;
GsOT *effect_order_table;

/* Localized and shared HUD text labels. */
#if !DD_HAS_MIDPOINT_TEXT
const char hud_exhibition_text[16] = "EXHIBITION";
#endif


long project_matrix_origin(MATRIX *m, short *x, short *y);
void layout_hud_slot_panels(void);

int unpack_screen_x(long xy);
int unpack_screen_y(long xy);
static void initialize_hud_die_graphics(int, int);
static void initialize_box_fill(void);
static void initialize_hud_highlight(int);
static void initialize_menu_direction_indicator(int);
static void initialize_effect_square(int);
static void initialize_hud_icon(int);
static void initialize_cursor_border(int);
static void initialize_menu_marker_sprites(int, int);
static void initialize_tim_sprite_geometry(void);
static void initialize_hud_slot_panels(void);
static void initialize_step_bonus_sprite(int, int);

void initialize_board_wall_geometry(void)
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
        effect_wall_textures[i].clut=GetClut(DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 504 : 482);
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
        setXY4(&wall_quads[i],unpack_screen_x(xy0),unpack_screen_y(xy0),unpack_screen_x(xy1),unpack_screen_y(xy1),unpack_screen_x(xy2),unpack_screen_y(xy2),unpack_screen_x(xy3),unpack_screen_y(xy3));
        setXY4(&effect_wall_textures[i],unpack_screen_x(xy0),unpack_screen_y(xy0),unpack_screen_x(xy1),unpack_screen_y(xy1),unpack_screen_x(xy2),unpack_screen_y(xy2),unpack_screen_x(xy3),unpack_screen_y(xy3));
    }
    PopMatrix();
}
int unpack_screen_x(long xy)
{
    return xy & 65535;
}
int unpack_screen_y(long xy)
{
    return xy >> 16;
}
int project_and_draw_visible_board_walls(GsOT *ot)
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
            setXY4(pf,unpack_screen_x(xy0),unpack_screen_y(xy0),unpack_screen_x(xy1),unpack_screen_y(xy1),unpack_screen_x(xy2),unpack_screen_y(xy2),unpack_screen_x(xy3),unpack_screen_y(xy3));
            GsSortPoly(pf,ot,ot_limit+1);
        } else {
            pt=&effect_wall_textures[i];
            RotTransPers4(&effect_wall_vertices[i*4],&effect_wall_vertices[i*4+1],&effect_wall_vertices[i*4+2],&effect_wall_vertices[i*4+3],&xy0,&xy1,&xy2,&xy3,&p,&flag);
            setXY4(pt,unpack_screen_x(xy0),unpack_screen_y(xy0),unpack_screen_x(xy1),unpack_screen_y(xy1),unpack_screen_x(xy2),unpack_screen_y(xy2),unpack_screen_x(xy3),unpack_screen_y(xy3));
            GsSortPoly(pt,ot,ot_limit+1);
        }
    }
    PopMatrix();
}
int draw_cached_board_walls(GsOT *ot)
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

void initialize_hud_and_menu_effects(void)
{
    u_short tpage;
    tpage=GetTPage(0,1,960,0);
    init_hud_digit_and_clock_sprites(tpage,0);
    init_hud_font_sprites_and_quad(tpage,0);
    initialize_hud_die_graphics(GetTPage(0,1,640,0),0);
    init_status_wheel(GetTPage(0,0,704,0));
    init_status_panels();
    init_hud_clock_sprites(ginfo.mode);
    initialize_hud_slot_panels();
    initialize_box_fill();
    initialize_hud_highlight(GetTPage(0,0,704,0));
    initialize_menu_direction_indicator(GetTPage(0,0,704,0));
    initialize_cursor_border(GetTPage(0,0,704,0));
    start_effect_fade();
    initialize_menu_marker_sprites(GetTPage(0,0,704,0),0);
    initialize_step_bonus_sprite(GetTPage(0,1,704,0),0);
    initialize_tim_sprite_geometry();
    init_player_die_displays();
    initialize_effect_square(GetTPage(1,0,832,0));
    initialize_hud_icon(GetTPage(0,0,704,0));
}

static void initialize_hud_die_graphics(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    hud_sprite.attribute=(mode<<24)|0x10000000;
    hud_sprite.w=32;
    hud_sprite.h=32;
    if (DD_VIDEO_PAL) hud_sprite.cx=640;
    hud_sprite.cy=DD_VIDEO_PAL ? 160 : 480;
    hud_sprite.mx=16;
    hud_sprite.my=16;
    hud_sprite.tpage=tpage;
    hud_sprite.scalex=4096;
    hud_sprite.scaley=4096;
    hud_sprite.rotate=0;
    hud_sprite.r=128;hud_sprite.g=128;hud_sprite.b=128;
    SetPolyFT4(&rotating_die);
    SetShadeTex(&rotating_die,0);
    SetSemiTrans(&rotating_die,0);
    rotating_die.tpage=tpage;
    rotating_die.clut=GetClut(DD_VIDEO_PAL ? 640 : 0, DD_VIDEO_PAL ? 180 : 480);
    setRGB0(&rotating_die,128,128,128);
}
static void initialize_box_fill(void)
{
    SetPolyF4(&box_fill);
    SetSemiTrans(&box_fill,1);
    setRGB0(&box_fill,0,32,64);
}
static void initialize_hud_highlight(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&hud_highlight);
    SetShadeTex(&hud_highlight,0);
    SetSemiTrans(&hud_highlight,0);
    hud_highlight.tpage=tpage;
    hud_highlight.clut=GetClut(HUD_CLUT_X,HUD_CLUT_Y);
    setRGB0(&hud_highlight,128,128,128);
    setUV4(&hud_highlight,96,128,119,128,96,159,119,159);
}
static void initialize_menu_direction_indicator(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&menu_direction);
    SetShadeTex(&menu_direction,0);
    SetSemiTrans(&menu_direction,0);
    menu_direction.tpage=tpage;
    menu_direction.clut=GetClut(HUD_CLUT_X,HUD_CLUT_Y);
    setRGB0(&menu_direction,128,128,128);
    setUV4(&menu_direction,32,224,63,224,32,255,63,255);
}
static void initialize_effect_square(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&effect_square);
    SetShadeTex(&effect_square,0);
    SetSemiTrans(&effect_square,0);
    effect_square.tpage=tpage;
    effect_square.clut=GetClut(DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 506 : 498);
    setRGB0(&effect_square,128,128,128);
    setUV4(&effect_square,0,0,127,0,0,127,127,127);
}
static void initialize_hud_icon(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&hud_icon);
    SetShadeTex(&hud_icon,0);
    SetSemiTrans(&hud_icon,0);
    hud_icon.tpage=tpage;
    hud_icon.clut=GetClut(HUD_CLUT_X,HUD_CLUT_Y);
    setRGB0(&hud_icon,128,128,128);
}
static void initialize_cursor_border(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&cursor_border);
    SetShadeTex(&cursor_border,0);
    SetSemiTrans(&cursor_border,1);
    cursor_border.tpage=tpage;
    cursor_border.clut=GetClut(HUD_CLUT_X,HUD_CLUT_Y);
    setRGB0(&cursor_border,80,100,120);
    setUV4(&cursor_border,96,224,247,224,96,255,247,255);
}
static void initialize_menu_marker_sprites(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    int i, width;
    for(i=0;i<6;i++) {
        menu_sprites[i].attribute=mode<<24;
        menu_sprites[i].tpage=tpage;
        menu_sprites[i].h=16;
        menu_sprites[i].w=16;
        menu_sprites[i].cx=HUD_CLUT_X;
        menu_sprites[i].cy=HUD_CLUT_Y;
        menu_sprites[i].mx=0;
        menu_sprites[i].my=0;
        menu_sprites[i].scaley=4096;
        menu_sprites[i].scalex=4096;
        menu_sprites[i].rotate=0;
        menu_sprites[i].r=128;menu_sprites[i].g=128;menu_sprites[i].b=128;
    }
    width=16;
    menu_sprites[0].u=128; menu_sprites[0].v=64;
    menu_sprites[1].u=96; menu_sprites[1].v=64;
    menu_sprites[2].u=112; menu_sprites[2].v=64;
    menu_sprites[3].u=112; menu_sprites[3].v=80;
    menu_sprites[4].u=96; menu_sprites[4].v=80;
    menu_sprites[5].u=96; menu_sprites[5].v=96;
    for(i=4;i>=0;i--) menu_sprites[i].w=width;
    menu_sprites[5].w=48;
}
static void initialize_tim_sprite_geometry(void)
{
    tim_sprite.w=256;
    tim_sprite.h=DD_VIDEO_PAL ? 248 : 256;
    tim_sprite.u=0;
    tim_sprite.v=0;
    tim_sprite.mx=128;
    tim_sprite.my=128;
    tim_sprite.rotate=0;
}
int update_order_table_near_limit(void)
{
    MATRIX m;
    int x,y;
    m=world_matrix;
    m.t[2]-=11000;
    ot_limit=project_matrix_origin(&m,(short *)&x,(short *)&y)/16-1;
    if(ot_limit<2) ot_limit=2;
}
int update_order_table_far_limit(void)
{
    MATRIX m;
    int x,y;
    m=world_matrix;
    m.t[2]+=8000;
    ot_first=project_matrix_origin(&m,(short *)&x,(short *)&y)/16;
    if(ot_first>=1024) ot_first=1023;
}

void init_hud_clock_sprites(int mode_arg)
{
    short mode = mode_arg;
    int i,angle;
    if(mode==1) {
        effect_clock.x=0; effect_clock.y=-162; effect_clock.scale=3276;
    } else if(mode==2 && display_state.ready==0) {
        effect_clock.x=-230; effect_clock.y=-140; effect_clock.scale=4096;
    } else {
        effect_clock.x=230; effect_clock.y=-140; effect_clock.scale=4096;
    }
    if(player_config->mode) {
        for(i=0;i<12;i++) {
            effect_clock.sprites[i].attribute=0x50000000;
            angle=i*4096/12;
            effect_clock.sprites[i].x=effect_clock.x-(rsin(angle)*50/4096)*effect_clock.scale/4096-16;
            effect_clock.sprites[i].y=effect_clock.y-(rcos(angle)*50/4096)*effect_clock.scale/4096-16;
            effect_clock.sprites[i].w=32;
            effect_clock.sprites[i].h=32;
            effect_clock.sprites[i].tpage=GetTPage(0,1,704,0);
            effect_clock.sprites[i].u=0;
            effect_clock.sprites[i].v=0;
            effect_clock.sprites[i].cx=HUD_CLUT_X;
            effect_clock.sprites[i].cy=HUD_CLUT_Y;
        }
    }
}
static void initialize_hud_slot_panels(void)
{
    int i,j;
    layout_hud_slot_panels();
    for(i=0;i<2;i++) {
        for(j=0;j<6;j++) {
            SetPolyG4(&slot_panels[i].tiles[j]);
            SetShadeTex(&slot_panels[i].tiles[j],1);
            SetSemiTrans(&slot_panels[i].tiles[j],0);
            SetPolyF4(&slot_panels[i].shadows[j]);
            SetShadeTex(&slot_panels[i].shadows[j],1);
            SetSemiTrans(&slot_panels[i].shadows[j],0);
            setRGB0(&slot_panels[i].tiles[j],64-32*i,32,32+32*i);
            setRGB1(&slot_panels[i].tiles[j],32-16*i,16,16+16*i);
            setRGB2(&slot_panels[i].tiles[j],32-16*i,16,16+16*i);
            setRGB3(&slot_panels[i].tiles[j],4-4*i,0,4*i);
            setRGB0(&slot_panels[i].shadows[j],192-16*i,176,176+16*i);
            slot_panels[1].values[j]=0;
            slot_panels[0].values[j]=0;
        }
    }
}
int get_hud_slot_panel_x(int side_arg)
{
    short side = side_arg;
    return slot_panels[side].x;
}
void layout_hud_slot_panels(void)
{
    int i,j,x,y;
    slot_panels[0].y=slot_panels[1].y=-180;
    slot_panels[0].x=(6-players[0].mode_counters[0])*20-286;
    slot_panels[1].x=(6-players[1].mode_counters[0])*20+54;
    for(i=0;i<2;i++) {
        for(j=0;j<6;j++) {
            x=slot_panels[i].x+40*j;
            y=slot_panels[i].y;
            setXY4(&slot_panels[i].tiles[j],x,y,x+32,y,x,y+32,x+32,y+32);
            if(players[i].alert) {
                setXY4(&slot_panels[i].shadows[j],x-3,y-3,x+35,y-3,x-3,y+35,x+35,y+35);
            } else {
                setXY4(&slot_panels[i].shadows[j],x-2,y-2,x+34,y-2,x-2,y+34,x+34,y+34);
            }
        }
    }
}

void start_effect_fade(void)
{
    effect_fade.active = 1;
    effect_fade.ticks = 10;
}

void set_effect_color(GsSPRITE *p, int color_arg)
{
    u_char color = color_arg;
    switch (color) {
    case EFFECT_COLOR_RED: p->r = 128; p->g = 80; p->b = 80; break;
    case EFFECT_COLOR_BLUE: p->r = 80; p->g = 80; p->b = 128; break;
    case EFFECT_COLOR_GREEN: p->r = 80; p->g = 128; p->b = 80; break;
    case EFFECT_COLOR_MAGENTA: p->r = 128; p->g = 80; p->b = 128; break;
    case EFFECT_COLOR_YELLOW: p->r = 128; p->g = 128; p->b = 80; break;
    case EFFECT_COLOR_WHITE: p->r = 128; p->g = 128; p->b = 128; break;
    case EFFECT_COLOR_GRAY: p->r = 80; p->g = 80; p->b = 80; break;
    default: p->r = 128; p->g = 128; p->b = 128; break;
    }
}

void shade_effect_sprite(GsSPRITE *p, int color_arg, int intensity_arg)
{
    u_char color = color_arg;
    u_char intensity = intensity_arg;
    switch (color) {
    case EFFECT_COLOR_RED: p->r = intensity; p->g = intensity * 5 / 8; p->b = intensity * 5 / 8; break;
    case EFFECT_COLOR_BLUE: p->r = intensity * 5 / 8; p->g = intensity * 5 / 8; p->b = intensity; break;
    case EFFECT_COLOR_GREEN: p->r = intensity * 5 / 8; p->g = intensity; p->b = intensity * 5 / 8; break;
    case EFFECT_COLOR_MAGENTA: p->r = intensity; p->g = intensity * 5 / 8; p->b = intensity; break;
    case EFFECT_COLOR_YELLOW: p->r = intensity; p->g = intensity; p->b = intensity * 5 / 8; break;
    case EFFECT_COLOR_GRAY: p->r = intensity * 3 / 4; p->g = intensity * 3 / 4; p->b = intensity * 3 / 4; break;
    case EFFECT_COLOR_BLACK: p->r = 0; p->g = 0; p->b = 0; break;
    default: p->r = intensity; p->g = intensity; p->b = intensity; break;
    }
}

void shade_effect_primitive(POLY_FT4 *p, int color_arg, int intensity_arg)
{
    u_char color = color_arg;
    u_char intensity = intensity_arg;
    switch (color) {
    case EFFECT_COLOR_RED: p->r0 = intensity; p->g0 = intensity * 5 / 8; p->b0 = intensity * 5 / 8; break;
    case EFFECT_COLOR_BLUE: p->r0 = intensity * 5 / 8; p->g0 = intensity * 5 / 8; p->b0 = intensity; break;
    case EFFECT_COLOR_GREEN: p->r0 = intensity * 5 / 8; p->g0 = intensity; p->b0 = intensity * 5 / 8; break;
    case EFFECT_COLOR_MAGENTA: p->r0 = intensity; p->g0 = intensity * 5 / 8; p->b0 = intensity; break;
    case EFFECT_COLOR_YELLOW: p->r0 = intensity; p->g0 = intensity; p->b0 = intensity * 5 / 8; break;
    case EFFECT_COLOR_GRAY: p->r0 = intensity * 3 / 4; p->g0 = intensity * 3 / 4; p->b0 = intensity * 3 / 4; break;
    case EFFECT_COLOR_BLACK: p->r0 = 0; p->g0 = 0; p->b0 = 0; break;
    default: p->r0 = intensity; p->g0 = intensity; p->b0 = intensity; break;
    }
}

void shade_effect_quarter(POLY_FT4 *p, int color_arg, int intensity_arg)
{
    u_char color = color_arg;
    u_char intensity = intensity_arg;
    switch (color) {
    case EFFECT_COLOR_RED: p->r0 = intensity; p->g0 = intensity / 4; p->b0 = intensity / 4; break;
    case EFFECT_COLOR_BLUE: p->r0 = intensity / 4; p->g0 = intensity / 4; p->b0 = intensity; break;
    case EFFECT_COLOR_GREEN: p->r0 = intensity / 4; p->g0 = intensity; p->b0 = intensity / 4; break;
    case EFFECT_COLOR_MAGENTA: p->r0 = intensity; p->g0 = intensity / 4; p->b0 = intensity; break;
    case EFFECT_COLOR_YELLOW: p->r0 = intensity; p->g0 = intensity; p->b0 = intensity / 4; break;
    case EFFECT_COLOR_GRAY: p->r0 = intensity * 3 / 4; p->g0 = intensity * 3 / 4; p->b0 = intensity * 3 / 4; break;
    case EFFECT_COLOR_BLACK: p->r0 = 0; p->g0 = 0; p->b0 = 0; break;
    default: p->r0 = intensity; p->g0 = intensity; p->b0 = intensity; break;
    }
}

void draw_hud_die_sprite(short x, short y, short color, GsOT *ot)
{
    int v;
    v = player_config->model - 5;
    hud_sprite.x = x;
    hud_sprite.y = y;
    hud_sprite.u = (color - 1) * 32;
    hud_sprite.v = v * 32;
    /* PAL uses successive CLUT rows instead of horizontal banks. */
    if (DD_VIDEO_PAL) {
        if (v == 0) hud_sprite.cy = 160 + color - 1;
        else {
            hud_sprite.cy = 160 + v;
            if (color == 1) hud_sprite.cy = v * 2 + 166;
            else hud_sprite.cy = v * 2 + 167;
        }
    } else if (v == 0) hud_sprite.cx = (color - 1) * 16;
    else if (color == 1) hud_sprite.cx = v * 32 + 64;
    else hud_sprite.cx = v * 32 + 80;
    GsSortFastSprite(&hud_sprite, ot, ot_limit);
}

static int scale_effect_axis(int value, int scale)
{
    long t;
    t=value*23;
    return scale*t/16777216;
}

void draw_rotated_hud_die_quad(int x_arg, int y_arg, int color_arg, GsOT *ot, int scale_arg,
                               int angle, int tint_arg, int intensity_arg)
{
    short x = x_arg;
    short y = y_arg;
    short color = color_arg;
    short scale = scale_arg;
    short tint = tint_arg;
    short intensity = intensity_arg;
    int u, v, clut, s, c, a, row;
    u = (color - 1) * 32;
    row = player_config->model - 5;
    v = row * 32;
    if (row == 0) clut = (color - 1) * 16;
    else if (color == 1) clut = v + 64;
    else clut = v + 80;
    shade_effect_primitive(&rotating_die, tint, intensity);
    rotating_die.clut = DD_VIDEO_PAL ? GetClut(640, 160 + clut / 16) : GetClut(clut, 480);
    setUV4(&rotating_die, u,v,u+31,v,u,v+31,u+31,v+31);
    a = 512 + angle / 360;
    s=scale_effect_axis(rsin(a),scale);
    c=scale_effect_axis(rcos(a),scale);
    setXY4(&rotating_die, x-s,y-c,x+c,y-s,x-c,y+s,x+s,y+c);
    GsSortPoly(&rotating_die, ot, ot_limit);
}

long project_matrix_origin(MATRIX *m, short *x, short *y)
{
    SVECTOR v;
    long xy, p, flag, depth;
    v.vx = 0; v.vy = 0; v.vz = 0;
    GsSetLsMatrix(m);
    depth = RotTransPers(&v, &xy, &p, &flag);
    *x = xy;
    *y = xy >> 16;
    return depth;
}

long project_matrix_y_offset(MATRIX *m, short *x, short *y, int h_arg)
{
    short h = h_arg;
    SVECTOR v;
    long xy, p, flag, depth;
    v.vx = 0; v.vy = h; v.vz = 0;
    GsSetLsMatrix(m);
    depth = RotTransPers(&v, &xy, &p, &flag);
    *x = xy;
    *y = xy >> 16;
    return depth;
}

void set_effect_fade_direction(int active_arg)
{
    short active = active_arg;
    effect_fade.active = active;
    if (active) effect_fade.ticks = 10;
    else effect_fade.ticks = 0;
}

static void draw_bordered_cursor_box(int, int, int, int, int, int, int, GsOT *);
static void draw_cursor_border_corners(int, int, int, int, GsOT *);
int draw_fading_cursor_box(int x_arg, int y_arg, int w_arg, int h_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short w = w_arg;
    short h = h_arg;
    if (effect_fade.ticks == 0)
        draw_bordered_cursor_box(x,y,w,h,0,16,32,ot);
    else
        draw_bordered_cursor_box(x,y,w,h,128*effect_fade.ticks/10,16+112*effect_fade.ticks/10,32+96*effect_fade.ticks/10,ot);
    if (effect_fade.active) {
        if (effect_fade.ticks > 0) effect_fade.ticks -= 1;
    } else {
        if (effect_fade.ticks < 10) effect_fade.ticks += 1;
    }
}

static void draw_bordered_cursor_box(int x_arg, int y_arg, int w_arg, int h_arg, int r_arg, int g_arg,
                             int b_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short w = w_arg;
    short h = h_arg;
    short r = r_arg;
    short g = g_arg;
    short b = b_arg;
    setXY4(&box_fill,x,y,x+w,y,x,y+h,x+w,y+h);
    setRGB0(&box_fill,r,g,b);
    GsSortPoly(&box_fill,ot,ot_limit);
    draw_cursor_border_corners(x-3,y-3,w+6,h+6,ot);
}

/* Draw the four corner accents around a menu cursor highlight box. */
static void draw_cursor_border_corners(int x_arg, int y_arg, int w_arg, int h_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short w = w_arg;
    short h = h_arg;
    int x0 = x;
    int y0 = y;
    int vy = y0 - 3;
    int y1;
    SetSemiTrans(&cursor_border, 1);
    setXY4(&cursor_border, x0, vy, x0 + 30, vy, x0, y0 + 3, x0 + 30, y0 + 3);
    GsSortPoly(&cursor_border, ot, ot_limit);
    SetSemiTrans(&cursor_border, 0);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x + w - 30;
    setXY4(&cursor_border, x0 + 30, vy, x0, vy, x0 + 30, y0 + 3, x0, y0 + 3);
    GsSortPoly(&cursor_border, ot, ot_limit);
    y1 = y + h;
    vy = y1 - 3;
    setXY4(&cursor_border, x0 + 30, y1 + 3, x0, y1 + 3, x0 + 30, vy, x0, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x;
    setXY4(&cursor_border, x0, y1 + 3, x0 + 30, y1 + 3, x0, vy, x0 + 30, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x - 3;
    setXY4(&cursor_border, x0, y0, x0, y0 + 30, x0 + 6, y0, x0 + 6, y0 + 30);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x + w - 3;
    setXY4(&cursor_border, x0 + 6, y0, x0 + 6, y0 + 30, x0, y0, x0, y0 + 30);
    GsSortPoly(&cursor_border, ot, ot_limit);
    vy = y1 - 30;
    setXY4(&cursor_border, x0 + 6, y1, x0 + 6, vy, x0, y1, x0, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x - 3;
    setXY4(&cursor_border, x0, y1, x0, vy, x0 + 6, y1, x0 + 6, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
}

void tint_menu_marker_sprites(int side_arg, int intensity_arg)
{
    short side = side_arg;
    short intensity = intensity_arg;
    int i;
    switch (side) {
    case 0:
        for(i=0;i<6;i++) { menu_sprites[i].r=255; menu_sprites[i].g=intensity; menu_sprites[i].b=intensity; }
        break;
    case 1:
        for(i=0;i<6;i++) { menu_sprites[i].r=intensity; menu_sprites[i].g=intensity; menu_sprites[i].b=255; }
        break;
    }
}

void draw_menu_marker_sprites(int x, int y, int size, GsOT *ot)
{
    int i;
    menu_sprites[0].x=x+size/2-8;
    menu_sprites[0].y=y+size/2-8;
    menu_sprites[1].x=x;
    menu_sprites[1].y=y;
    menu_sprites[2].x=x+size-16;
    menu_sprites[2].y=y;
    menu_sprites[3].x=x+size-16;
    menu_sprites[3].y=y+size-16;
    menu_sprites[4].x=x;
    menu_sprites[4].y=y+size-16;
    menu_sprites[5].x=x+size/2-24;
    menu_sprites[5].y=y+size-8;
    for(i=0;i<6;i++) GsSortFastSprite(&menu_sprites[i],ot,ot_limit);
}

void draw_flashing_direction_highlights(x,y,scale,state,ot,time,color)
short x,y,scale,state,color;
GsOT *ot;
int time;
{
    int w,h;
    w=scale*12/4096;
    h=scale/128;
    draw_upper_hud_highlight(x,y,w,h,((time/30&1) && (u_short)(state-1)<3),ot,color);
    draw_lower_hud_highlight(x,y,w,h,((time/30&1) && (((u_short)(state-1)<2)||state==4)),ot,color);
    draw_left_hud_highlight(x,y,w,h,((time/30&1) && (state==0||state==2||state==5)),ot,color);
    draw_right_hud_highlight(x,y,w,h,((time/30&1) && (state==0||state==2||state==6)),ot,color);
}
void draw_upper_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    y -= 4;
    setXY4(&hud_highlight,x-w,y-h,x+w,y-h,x-w,y,x+w,y);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void draw_lower_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    y += 4;
    setXY4(&hud_highlight,x-w,y+h,x+w,y+h,x-w,y,x+w,y);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void draw_left_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    x -= 4;
    setXY4(&hud_highlight,x-h,y+w,x-h,y-w,x,y+w,x,y-w);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void draw_right_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    x += 4;
    setXY4(&hud_highlight,x+h,y+w,x+h,y-w,x,y+w,x,y-w);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}

void draw_menu_direction_indicator(int x_arg, int y_arg, int scale_arg, int dir_arg, GsOT *ot, int visible, int color_arg)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short dir = dir_arg;
    short color = color_arg;
    int w,h;
    w=scale/256;
    h=scale/256;
    switch(dir) {
    case DIR_DOWN: setXY4(&menu_direction,x+w,y+h,x-w,y+h,x+w,y-h,x-w,y-h);break;
    case DIR_RIGHT: setXY4(&menu_direction,x-w,y+h,x-w,y-h,x+w,y+h,x+w,y-h);break;
    case DIR_UP: setXY4(&menu_direction,x-w,y-h,x+w,y-h,x-w,y+h,x+w,y+h);break;
    case DIR_LEFT: setXY4(&menu_direction,x+w,y-h,x+w,y+h,x-w,y-h,x-w,y+h);break;
    }
    shade_effect_primitive(&menu_direction,color,128);
    if(visible) GsSortPoly(&menu_direction,ot,ot_limit);
}
void draw_effect_square(short x, short y, GsOT *ot)
{
    setXY4(&effect_square,x-64,y-64,x+64,y-64,x-64,y+64,x+64,y+64);
    GsSortPoly(&effect_square,ot,ot_first);
}

void draw_active_player_labels_and_indicators(GsOT *);
static void draw_score_and_join_hud(GsOT *);
void draw_scaled_effect_square(int x_arg, int y_arg, int scale_arg, int intensity_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short scale = scale_arg;
    short intensity = intensity_arg;
    int w,h;
    w=scale/64; h=scale/64;
    setRGB0(&effect_square,intensity,intensity,intensity);
    setXY4(&effect_square,x-w,y-h,x+w,y-h,x-w,y+h,x+w,y+h);
    GsSortPoly(&effect_square,ot,ot_first);
}

void draw_hud_icon_frame(int x_arg, int y_arg, int frame_arg, int scale_arg, int r_arg, int g_arg,
                        int b_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short frame = frame_arg;
    short scale = scale_arg;
    short r = r_arg;
    short g = g_arg;
    short b = b_arg;
    int w,h,u,v;
    if(frame==0) {
        w=scale/64; h=scale/256;
        setUV4(&hud_icon,128,192,255,192,128,223,255,223);
    } else {
        w=scale/256; h=scale/256;
        u=(frame-1)%4*32+128;
        v=(frame-1)/4*32+128;
        setUV4(&hud_icon,u,v,u+31,v,u,v+31,u+31,v+31);
    }
    setRGB0(&hud_icon,r,g,b);
    setXY4(&hud_icon,x-w,y-h,x+w,y-h,x-w,y+h,x+w,y+h);
    GsSortPoly(&hud_icon,ot,ot_first);
}

void draw_pause_label_and_box(int x_arg, int y_arg, GsOT *ot, int scale_x, int scale_y,
                             int unused_a, int unused_b)
{
    short x = x_arg;
    short y = y_arg;
#if DD_PAL_ATTRACT
    char text[] = "PAUSE";
    draw_large_hud_text(x-65,y-16,text,ot,5);
    draw_large_hud_text(x-64,y-15,text,ot,6);
    draw_large_hud_text(x-63,y-14,text,ot,7);
#else
    draw_large_hud_text(x-65,y-16,MENU_CAPTION(112, hud_pause_text),ot,5);
    draw_large_hud_text(x-64,y-15,MENU_CAPTION(112, hud_pause_text),ot,6);
    draw_large_hud_text(x-63,y-14,MENU_CAPTION(112, hud_pause_text),ot,7);
#endif
    draw_fading_cursor_box(x-89,y+38,180,160,ot);
}

void configure_tim_sprite(mode,tpage,cx,cy,x,y,sx,sy,trans)
short mode,tpage,cx,cy,x,y,sx,sy,trans;
{
    if(trans) tim_sprite.attribute=0x50000000|(mode<<24);
    else tim_sprite.attribute=0x10000000|(mode<<24);
    tim_sprite.tpage=tpage;
    tim_sprite.cx=cx;
    tim_sprite.cy=cy;
    tim_sprite.x=x;
    tim_sprite.y=y;
    tim_sprite.scalex=sx;
    tim_sprite.scaley=sy;
}
void load_and_configure_tim_sprite(u_long *addr, short mode, short tpage, short cx, short cy, short x, short y, short sx, short sy, short trans)
{
    load_tim(addr);
    configure_tim_sprite(mode,tpage,cx,cy,x,y,sx,sy,trans);
}
void draw_tim_sprite_with_intensity(GsOT *ot, int intensity_arg)
{
    short intensity = intensity_arg;
    tim_sprite.r=intensity;
    tim_sprite.g=intensity;
    tim_sprite.b=intensity;
    GsSortSprite(&tim_sprite,ot,ot_first);
}
void draw_hud_clock(GsOT *ot, int depth)
{
    int i,index,time,row;
    if(player_config->mode==0) {
        draw_scaled_text(effect_clock.x,effect_clock.y-2,clock_untimed_text,4096,0,ot,5);
    } else {
        row=96;
        for(i=11;i>=0;i--) effect_clock.sprites[i].v=row;
        time=60-ginfo.frame%((60*VIDEO_HZ)*player_config->mode)/60/player_config->mode%60;
        index=time/5;
        effect_clock.sprites[index].v=0;
        for(i=0;i<index;i++) {
            effect_clock.sprites[i].r=48;
            effect_clock.sprites[i].g=48;
            effect_clock.sprites[i].b=48;
        }
        shade_effect_sprite(&effect_clock.sprites[index],EFFECT_COLOR_RED,rsin((ginfo.frame%64)*64)/64+128);
        for(i=index+1;i<12;i++) {
            effect_clock.sprites[i].r=192;
            effect_clock.sprites[i].g=120;
            effect_clock.sprites[i].b=120;
        }
        for(i=0;i<12;i++) GsSortFastSprite(&effect_clock.sprites[i],ot,depth);
        draw_hud_time_to_ot(effect_clock.x,ot);
    }
}

void draw_round_result_label(int y_arg, int side_arg, GsOT *ot)
{
    short y = y_arg;
    short side = side_arg;
    char text[DD_HAS_MIDPOINT_TEXT ? 16 : 8];
    if(side==-1) DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 10 : (DD_PAL_ATTRACT ? -94 : -120),y,MENU_CAPTION(113, hud_draw_result_text),8192,0,ot,side);
    else {
        sprintf(text,MENU_CAPTION_EXT(138, hud_player_win_format),side+1);
        DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 36 : -120,y,text,8192,0,ot,side);
    }
}

void draw_hud_slot_panels(GsOT *ot)
{
    int i,j;
    for(i=0;i<2;i++) {
        if(players[i].alert==1) {
            for(j=0;j<6;j++) {
                slot_panels[i].tiles[j].r0=rand()%128;
                slot_panels[i].tiles[j].g0=rand()%128;
                slot_panels[i].tiles[j].b0=rand()%128;
                setRGB3(&slot_panels[i].tiles[j],slot_panels[i].tiles[j].r0,slot_panels[i].tiles[j].g0,slot_panels[i].tiles[j].b0);
                ((POLY_F4 *)((char *)slot_panels[0].shadows+i*sizeof(struct EFFECT_HUD)))[j].r0=rand()%128+128;
                ((POLY_F4 *)((char *)slot_panels[0].shadows+i*sizeof(struct EFFECT_HUD)))[j].g0=rand()%128+128;
                ((POLY_F4 *)((char *)slot_panels[0].shadows+i*sizeof(struct EFFECT_HUD)))[j].b0=rand()%128+128;
            }
            if(is_player_check_message_finished()) {
                if(i==0) {
                    if(ginfo.frame/10&1) draw_centered_small_text(-212,-130,MENU_CAPTION(110, hud_check_text),ot,0);
                } else {
                    if(ginfo.frame/10&1) draw_centered_small_text(164,-130,MENU_CAPTION(110, hud_check_text),ot,1);
                }
            }
        }
    }
    for(i=0;i<6;i++) {
        if(players[0].mode_counters[i + 1]<=0) GsSortPoly(&slot_panels[0].tiles[i],ot,ot_limit+1);
        if(players[1].mode_counters[i + 1]<=0) GsSortPoly(&slot_panels[1].tiles[i],ot,ot_limit+1);
        if(players[0].mode_counters[i + 1]<7) GsSortPoly(&slot_panels[0].shadows[i],ot,ot_limit+1);
        if(players[1].mode_counters[i + 1]<7) GsSortPoly(&slot_panels[1].shadows[i],ot,ot_limit+1);
        setRGB0(&slot_panels[0].tiles[i],64,32,32);
        setRGB0(&slot_panels[1].tiles[i],32,32,64);
        setRGB3(&slot_panels[0].tiles[i],4,0,0);
        setRGB3(&slot_panels[1].tiles[i],0,0,4);
        setRGB0(&slot_panels[0].shadows[i],192,176,176);
        setRGB0(&slot_panels[1].shadows[i],176,176,192);
    }
}
void draw_hud_slot_dice(GsOT *ot)
{
    int i;
    for(i=0;i<6;i++) {
        if(players[0].mode_counters[i + 1]<0) slot_panels[0].values[i]++;
        else if(players[0].mode_counters[i + 1]!=0 && players[0].mode_counters[i + 1]<7)
            draw_hud_die_sprite(slot_panels[0].x+40*i,-180,(short)players[0].mode_counters[i + 1],ot);
        if(players[1].mode_counters[i + 1]<0) slot_panels[1].values[i]++;
        else if(players[1].mode_counters[i + 1]!=0 && players[1].mode_counters[i + 1]<7)
            draw_hud_die_sprite(slot_panels[1].x+40*i,-180,(short)players[1].mode_counters[i + 1],ot);
    }
}
void reset_hud_slot_counter(short side, short slot)
{
    slot_panels[side].values[slot]=0;
}
void reset_all_hud_slot_counters(void)
{
    int i;
    for(i=0;i<6;i++) {
        reset_hud_slot_counter(0,i);
        reset_hud_slot_counter(1,i);
    }
}
static void initialize_step_bonus_sprite(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    bonus_sprite.attribute=0x10000000;
    bonus_sprite.w=31;
    bonus_sprite.h=18;
    bonus_sprite.u=32;
    bonus_sprite.v=206;
    if (DD_VIDEO_PAL) bonus_sprite.cx=HUD_CLUT_X;
    bonus_sprite.cy=HUD_CLUT_Y;
    bonus_sprite.mx=16;
    bonus_sprite.my=9;
    bonus_sprite.tpage=tpage;
    if (!DD_VIDEO_PAL) bonus_sprite.cx=0;
    bonus_sprite.scalex=4096;
    bonus_sprite.scaley=4096;
    bonus_sprite.rotate=0;
}
void draw_hud_step_count(GsOT *ot)
{
    char text[8];
    int i;
    DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 202 : 168,114,MENU_CAPTION(80, hud_step_text),2730,0,ot,5);
    for(i=0;i<effect_selection.best;i++) {
        bonus_sprite.x=110-(i%12)*34-(i/12)*16;
        bonus_sprite.y=160+(i/12)*36+(i%2)*12;
        if(i<players[active_player].mode_counters[7]) {
            bonus_sprite.r=128;bonus_sprite.g=96;bonus_sprite.b=64;
        } else {
            bonus_sprite.r=24;bonus_sprite.g=24;bonus_sprite.b=24;
        }
        if(i&1) bonus_sprite.scaley=4096;
        else bonus_sprite.scaley=-4096;
        GsSortSprite(&bonus_sprite,ot,ot_limit);
    }
    sprintf(text,hud_step_count_format,players[active_player].mode_counters[7]);
    if(players[active_player].mode_counters[7]<4) draw_scaled_text(140,160,text,8192,0,ot,0);
    else draw_scaled_text(players[active_player].mode_counters[7]>=10?166:140,160,text,8192,0,ot,5);
}
void set_effect_selection_goal(int color_arg, int count_arg, int extra_arg)
{
    short color = color_arg;
    short count = count_arg;
    short extra = extra_arg;
    effect_selection.color=color;
    effect_selection.count=count;
    effect_selection.best=players[active_player].mode_counters[7];
    effect_selection.extra=extra;
    effect_selection.x=0;
    effect_selection.y=0;
}

void set_effect_selection_position(int x_arg, int y_arg)
{
    short x = x_arg;
    short y = y_arg;
    effect_selection.x=x;
    effect_selection.y=y;
}

/* Foreign word view of game_menu_active; no allocation or full extent implied. */

static void draw_score_and_join_hud(GsOT *ot)
{
    effect_order_table=ot;
    if(players[0].active & players[1].active) {
        if(score_pending[0]) draw_pending_hud_score(-54,players[0].score,5);
        else draw_hud_score_digits(-54,-180,players[0].score,5);
        if(ginfo.frame/60&1) {
            if(is_exhibition_message_finished()) draw_lower_hud_text_label(DD_HAS_MIDPOINT_TEXT ? 162 : 188,MENU_CAPTION(DD_PAL_ATTRACT ? 70 : 156, hud_exhibition_text),ot,5);
        }
        draw_upper_hud_label(DD_SCORE_LABEL_X,MENU_CAPTION(7, hud_score_text),ot,5);
        tint_menu_marker_sprites(0,128);
        draw_menu_marker_sprites(-158,-202,72,ot);
        tint_menu_marker_sprites(1,128);
        draw_menu_marker_sprites(86,-202,72,ot);
    } else {
        draw_upper_hud_label(201,MENU_CAPTION(81, hud_record_text),ot,5);
        draw_hud_score_digits(186,-180,ginfo.high,5);
        if(players[0].active) {
            if(score_pending[0]) draw_pending_hud_score(-54,players[0].score,0);
            else draw_hud_score_digits(-54,-180,players[0].score,0);
            draw_upper_hud_label(DD_SCORE_LABEL_X,MENU_CAPTION(7, hud_score_text),ot,DD_HAS_MIDPOINT_TEXT ? 5 : 0);
            tint_menu_marker_sprites(0,128);
            draw_menu_marker_sprites(-158,-202,72,ot);
        } else if(player_config->kind==1) {
            draw_upper_hud_label(DD_TIME_LABEL_LEFT_X,MENU_CAPTION(85, clock_top_text),ot,5);
            draw_hud_time_to_ot(-128,ot);
        } else {
            if(ginfo.frame/60&1) {
                draw_upper_hud_label(DD_HAS_MIDPOINT_TEXT ? -185 : -172,MENU_CAPTION_EXT(144, hud_exhibition_to_text),ot,0);
                draw_lower_hud_text_label(-185,MENU_CAPTION_EXT(145, hud_exhibition_text),ot,0);
            } else {
                draw_upper_hud_label(DD_HAS_MIDPOINT_TEXT ? -185 : -172,MENU_CAPTION_EXT(141, hud_player_one_start_text),ot,0);
                draw_lower_hud_text_label(-185,MENU_CAPTION_EXT(143, hud_start_text),ot,0);
            }
        }
        if(players[1].active) {
            if(score_pending[0]) draw_pending_hud_score(-54,players[0].score,1);
            else draw_hud_score_digits(-54,-180,players[0].score,1);
            draw_upper_hud_label(DD_SCORE_LABEL_X,MENU_CAPTION(7, hud_score_text),ot,DD_HAS_MIDPOINT_TEXT ? 5 : 1);
            tint_menu_marker_sprites(1,128);
            draw_menu_marker_sprites(86,-202,72,ot);
        } else if(player_config->kind==1) {
            draw_upper_hud_label(DD_TIME_LABEL_RIGHT_X,MENU_CAPTION(85, clock_top_text),ot,5);
            draw_hud_time_to_ot(112,ot);
        } else {
            if(ginfo.frame/60&1) {
                draw_upper_hud_label(DD_HAS_MIDPOINT_TEXT ? 55 : 68,MENU_CAPTION_EXT(144, hud_exhibition_to_text),ot,1);
                draw_lower_hud_text_label(55,MENU_CAPTION_EXT(145, hud_exhibition_text),ot,1);
            } else {
                draw_upper_hud_label(DD_HAS_MIDPOINT_TEXT ? 55 : 68,MENU_CAPTION_EXT(142, hud_player_two_start_text),ot,1);
                draw_lower_hud_text_label(55,MENU_CAPTION_EXT(143, hud_start_text),ot,1);
            }
        }
    }
    if(player_config->kind==1) {
        draw_upper_hud_label(CLOCK_TOP_X,clock_top_text,ot,5);
        draw_lower_hud_text_label(CLOCK_BOTTOM_X,clock_bottom_text,ot,5);
    } else {
        draw_upper_hud_label(DD_LEVEL_LABEL_X,MENU_CAPTION(50, hud_level_text),ot,5);
        draw_colored_hud_digit_pair(-258,-180,ginfo.level,5);
    }
}

void draw_score_and_join_hud_layer(GsOT *ot)
{
#if DD_PAL_ATTRACT
    demo_draw_replay(ot);
#endif
    draw_active_player_labels_and_indicators(ot);
    draw_score_and_join_hud(ot);
    draw_fading_color_cycle_banner(ot);
}
void draw_active_player_score_hud(GsOT *ot)
{
    effect_order_table=ot;
    if(score_pending[0]) draw_pending_hud_score(-54,players[0].score,active_player);
    else draw_hud_score_digits(-54,-180,players[0].score,active_player);
    draw_upper_hud_label(DD_SCORE_LABEL_X,MENU_CAPTION(7, hud_score_text),ot,DD_HAS_MIDPOINT_TEXT ? 5 : active_player);
}

void draw_puzzle_progress_hud(GsOT *ot)
{
    update_and_draw_progress_particles(ot);
    draw_active_player_labels_and_indicators(ot);
    draw_puzzle_stage_and_selection_hud(ot);
    draw_hud_step_count(ot);
    tint_menu_marker_sprites(active_player,128);
    draw_menu_marker_sprites(-270,-170,92,ot);
    draw_fading_color_cycle_banner(ot);
}

void draw_selection_and_steps_hud(GsOT *ot)
{
    set_hud_digit_color(5);
    draw_hud_die_sprite(160,-110,effect_selection.color,ot);
    draw_large_hud_text(198,-106,hud_die_count_separator_text,ot,5);
    draw_hud_digit_to_ot(226,-98,effect_selection.count,ot);
    if(effect_selection.extra) {
        draw_centered_small_text(170,-58,MENU_CAPTION_EXT(140, hud_extra_step_text),ot,DD_HAS_MIDPOINT_TEXT ? 5 : 6);
        if (!DD_HAS_MIDPOINT_TEXT) draw_hud_digit_to_ot(200,-71,1,ot);
    }
    draw_hud_step_count(ot);
}

int draw_puzzle_stage_and_selection_hud(GsOT *ot)
{
    set_hud_digit_color(5);
    DRAW_RESULT_LABEL(DD_HAS_MIDPOINT_TEXT ? 206 : 164,-170,MENU_CAPTION(83, hud_stage_text),2730,0,ot,5);
    if(ginfo.stage>0) draw_numeric_puzzle_stage(172,-150,ginfo.stage,ot,5);
    else draw_puzzle_stage_code_and_status(ginfo.stage,ot);
    if(ginfo.stage>0) {
        draw_hud_die_sprite(160,-110,effect_selection.color,ot);
        draw_large_hud_text(198,-106,hud_die_count_separator_text,ot,5);
        draw_hud_digit_to_ot(226,-98,effect_selection.count,ot);
    }
    if(effect_selection.extra) {
        draw_centered_small_text(170,-58,MENU_CAPTION_EXT(140, hud_extra_step_text),ot,DD_HAS_MIDPOINT_TEXT ? 5 : 6);
        if (!DD_HAS_MIDPOINT_TEXT) draw_hud_digit_to_ot(200,-71,1,ot);
    }
}

void draw_clock_and_slot_hud(GsOT *ot)
{
#if DD_PAL_ATTRACT
    demo_draw_replay(ot);
#endif
    draw_active_player_labels_and_indicators(ot);
    draw_hud_clock(ot,ot_limit);
    draw_hud_slot_panels(ot);
    if(players[0].alert==1 && (ginfo.frame/10&1)) tint_menu_marker_sprites(0,160);
    else tint_menu_marker_sprites(0,128);
    draw_menu_marker_sprites(-306,-144,64,ot);
    if(players[1].alert==1 && (ginfo.frame/10&1)) tint_menu_marker_sprites(1,160);
    else tint_menu_marker_sprites(1,128);
    draw_menu_marker_sprites(238,-144,64,ot);
    draw_fading_color_cycle_banner(ot);
}

void draw_slot_panel_layer(GsOT *ot)
{
    draw_hud_slot_panels(ot);
}
void draw_player_status_and_clock_hud(GsOT *ot)
{
#if DD_PAL_ATTRACT
    demo_draw_replay(ot);
#endif
    draw_player_markers(ot);
    draw_active_player_labels_and_indicators(ot);
    if(display_state.ready) draw_status_wheel(ot,ot_first,0);
    else draw_status_panels(ot,ot_first,0);
    draw_hud_clock(ot,ot_limit);
    draw_pulsing_blue_banner(ot);
}

void draw_player_marker_layer(GsOT *ot)
{
    draw_player_markers(ot);
    draw_status_wheel(ot,ot_first,0);
}
/* Stage-editing helpers continue in stage_editor.c. */

/* Labels of the effect screens, defined after their uses as the absolute references show. */
#if !DD_HAS_MULTI_LANGUAGE
char hud_pause_text[] = "PAUSE";
#endif
char clock_untimed_text[] = "_";
#if !DD_HAS_MULTI_LANGUAGE
char hud_draw_result_text[] = " DRAW ";
#endif
#if !DD_HAS_MIDPOINT_TEXT
char hud_player_win_format[] = "%dP WIN";
#endif
#if !DD_HAS_MULTI_LANGUAGE
char hud_check_text[] = "CHECK";
char hud_step_text[] = "STEP";
#endif
char hud_step_count_format[] = "%2d";
#if !DD_HAS_MULTI_LANGUAGE
char hud_score_text[] = "SCORE";
char hud_record_text[] = "RECORD";
char clock_top_text[] = "TIME";
char hud_exhibition_to_text[] = "TO";
char hud_player_one_start_text[] = "1P";
char hud_start_text[] = "START";
char hud_player_two_start_text[] = "2P";
const char clock_bottom_text[] = "LIMITED";
char hud_level_text[] = "LEVEL";
#else
#if !DD_HAS_MIDPOINT_TEXT
char hud_exhibition_to_text[] = "TO";
char hud_player_one_start_text[] = "1P";
char hud_start_text[] = "START";
char hud_player_two_start_text[] = "2P";
#endif
/* The two rows of the time-limited HUD are laid out independently. */
char clock_top_text[] = DD_CLOCK_TOP_TEXT;
const char clock_bottom_text[] = DD_CLOCK_BOTTOM_TEXT;
#endif
char hud_die_count_separator_text[] = "]";
#if !DD_HAS_MIDPOINT_TEXT
char hud_extra_step_text[] = "IS  ST";
#endif
#if !DD_HAS_MULTI_LANGUAGE
char hud_stage_text[] = "STAGE";
#endif
