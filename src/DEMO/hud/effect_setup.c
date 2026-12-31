/* Board-effect packet, sprite and HUD setup. */
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/card.h"
#include "dd/demo.h"
#include <rand.h>
#include "dd/tim_slots.h"
#include <stdio.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"

struct EFFECT_FADE effect_fade;
static struct EFFECT_CLOCK effect_clock;
GsSPRITE hud_sprite, tim_sprite;
struct EFFECT_SELECTION effect_selection;
struct EFFECT_HUD slot_panels[2];
POLY_FT4 rotating_die;
GsSPRITE bonus_sprite, menu_sprites[1];
POLY_FT4 hud_icon;
POLY_F4 box_fill;
POLY_FT4 hud_highlight, effect_square, cursor_border, menu_direction;
static void demo_initialize_step_bonus_sprite(int, int);
static const char hud_exhibition_text[16] = "EXHIBITION";

void demo_initialize_hud_and_menu_effects(void)
{
    u_short tpage;
    tpage=GetTPage(0,1,960,0);
    init_hud_digit_and_clock_sprites(tpage,0);
    init_hud_font_sprites_and_quad(tpage,0);
    init_hud_die_sprite_and_quad(GetTPage(0,1,640,0),0);
    init_status_wheel(GetTPage(0,0,704,0));
    init_status_panels();
    init_hud_clock_sprites(ginfo.mode);
    init_hud_slot_panels();
    init_effect_panel_fill();
    init_hud_highlight_quad(GetTPage(0,0,704,0));
    init_menu_direction_quad(GetTPage(0,0,704,0));
    init_cursor_border_quad(GetTPage(0,0,704,0));
    start_effect_fade();
    init_player_frame_sprite(GetTPage(0,0,704,0),0);
    demo_initialize_step_bonus_sprite(GetTPage(0,1,704,0),0);
    init_tim_overlay_sprite_geometry();
    demo_init_player_die_displays();
    init_effect_square_quad(GetTPage(1,0,832,0));
    init_hud_icon_quad(GetTPage(0,0,704,0));
}

void init_hud_die_sprite_and_quad(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    hud_sprite.attribute=(mode<<24)|0x10000000;
    hud_sprite.w=32;
    hud_sprite.h=32;
    hud_sprite.cy=480;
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
    rotating_die.clut=GetClut(0,480);
    setRGB0(&rotating_die,128,128,128);
}
void init_effect_panel_fill(void)
{
    SetPolyF4(&box_fill);
    SetSemiTrans(&box_fill,1);
    setRGB0(&box_fill,0,32,64);
}
void init_hud_highlight_quad(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&hud_highlight);
    SetShadeTex(&hud_highlight,0);
    SetSemiTrans(&hud_highlight,0);
    hud_highlight.tpage=tpage;
    hud_highlight.clut=GetClut(0,500);
    setRGB0(&hud_highlight,128,128,128);
    setUV4(&hud_highlight,96,128,119,128,96,159,119,159);
}
void init_menu_direction_quad(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&menu_direction);
    SetShadeTex(&menu_direction,0);
    SetSemiTrans(&menu_direction,0);
    menu_direction.tpage=tpage;
    menu_direction.clut=GetClut(0,500);
    setRGB0(&menu_direction,128,128,128);
    setUV4(&menu_direction,32,224,63,224,32,255,63,255);
}
void init_effect_square_quad(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&effect_square);
    SetShadeTex(&effect_square,0);
    SetSemiTrans(&effect_square,0);
    effect_square.tpage=tpage;
    effect_square.clut=GetClut(0,498);
    setRGB0(&effect_square,128,128,128);
    setUV4(&effect_square,0,0,127,0,0,127,127,127);
}
void init_hud_icon_quad(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&hud_icon);
    SetShadeTex(&hud_icon,0);
    SetSemiTrans(&hud_icon,0);
    hud_icon.tpage=tpage;
    hud_icon.clut=GetClut(0,500);
    setRGB0(&hud_icon,128,128,128);
}
void init_cursor_border_quad(int tpage_arg)
{
    short tpage = tpage_arg;
    SetPolyFT4(&cursor_border);
    SetShadeTex(&cursor_border,0);
    SetSemiTrans(&cursor_border,1);
    cursor_border.tpage=tpage;
    cursor_border.clut=GetClut(0,500);
    setRGB0(&cursor_border,80,100,120);
    setUV4(&cursor_border,96,224,247,224,96,255,247,255);
}
void init_player_frame_sprite(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    menu_sprites[0].attribute=mode<<24;
    menu_sprites[0].tpage=tpage;
    menu_sprites[0].h=16;
    menu_sprites[0].w=16;
    menu_sprites[0].cx=0;
    menu_sprites[0].cy=500;
    menu_sprites[0].mx=0;
    menu_sprites[0].my=0;
    menu_sprites[0].scaley=4096;
    menu_sprites[0].scalex=4096;
    menu_sprites[0].rotate=0;
    menu_sprites[0].r=128;menu_sprites[0].g=128;menu_sprites[0].b=128;
}
void init_tim_overlay_sprite_geometry(void)
{
    tim_sprite.w=256;
    tim_sprite.h=256;
    tim_sprite.u=0;
    tim_sprite.v=0;
    tim_sprite.mx=128;
    tim_sprite.my=128;
    tim_sprite.rotate=0;
}
int demo_update_order_table_near_limit(void)
{
    MATRIX m;
    int x,y;
    m=world_matrix;
    m.t[2]-=11000;
    ot_limit=project_matrix_origin(&m,(short *)&x,(short *)&y)/16-1;
    if(ot_limit<2) ot_limit=2;
}
int demo_update_order_table_far_limit(void)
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
            effect_clock.sprites[i].cx=0;
            effect_clock.sprites[i].cy=500;
        }
    }
}
void init_hud_slot_panels(void)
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

void demo_draw_hud_die_sprite(short x, short y, short color, GsOT *ot)
{
    int v;
    v = player_config->model - 5;
    hud_sprite.x = x;
    hud_sprite.y = y;
    hud_sprite.u = (color - 1) * 32;
    hud_sprite.v = v * 32;
    if (v == 0) hud_sprite.cx = (color - 1) * 16;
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
    rotating_die.clut = GetClut(clut, 480);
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

void demo_set_effect_fade_direction(int active_arg)
{
    short active = active_arg;
    effect_fade.active = active;
    if (active) effect_fade.ticks = 10;
    else effect_fade.ticks = 0;
}

static void draw_effect_panel_with_border(int, int, int, int, int, int, int, GsOT *);
int demo_draw_fading_cursor_box(int x_arg, int y_arg, int w_arg, int h_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short w = w_arg;
    short h = h_arg;
    if (effect_fade.ticks == 0)
        draw_effect_panel_with_border(x,y,w,h,0,16,32,ot);
    else
        draw_effect_panel_with_border(x,y,w,h,128*effect_fade.ticks/10,16+112*effect_fade.ticks/10,32+96*effect_fade.ticks/10,ot);
    if (effect_fade.active) {
        if (effect_fade.ticks > 0) effect_fade.ticks -= 1;
    } else {
        if (effect_fade.ticks < 10) effect_fade.ticks += 1;
    }
}

/* Fill a panel, then draw its expanded border. */
static void draw_effect_panel_corners(int, int, int, int, GsOT *);
static void draw_effect_panel_with_border(int x_arg, int y_arg, int w_arg, int h_arg, int r_arg,
                                         int g_arg, int b_arg, GsOT *ot)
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
    draw_effect_panel_corners(x-3,y-3,w+6,h+6,ot);
}

/* Tint the older single-sprite player frame. */
static void draw_effect_panel_corners(int x_arg, int y_arg, int width_arg, int height_arg,
                                     GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short width = width_arg;
    short height = height_arg;
    int x0 = x;
    int y0 = y;
    int vy = y0 - 3;
    int y1;
    SetSemiTrans(&cursor_border, 1);
    setXY4(&cursor_border, x0, vy, x0 + 30, vy, x0, y0 + 3, x0 + 30, y0 + 3);
    GsSortPoly(&cursor_border, ot, ot_limit);
    SetSemiTrans(&cursor_border, 0);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x + width - 30;
    setXY4(&cursor_border, x0 + 30, vy, x0, vy, x0 + 30, y0 + 3, x0, y0 + 3);
    GsSortPoly(&cursor_border, ot, ot_limit);
    y1 = y + height;
    vy = y1 - 3;
    setXY4(&cursor_border, x0 + 30, y1 + 3, x0, y1 + 3, x0 + 30, vy, x0, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x;
    setXY4(&cursor_border, x0, y1 + 3, x0 + 30, y1 + 3, x0, vy, x0 + 30, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x - 3;
    setXY4(&cursor_border, x0, y0, x0, y0 + 30, x0 + 6, y0, x0 + 6, y0 + 30);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x + width - 3;
    setXY4(&cursor_border, x0 + 6, y0, x0 + 6, y0 + 30, x0, y0, x0, y0 + 30);
    GsSortPoly(&cursor_border, ot, ot_limit);
    vy = y1 - 30;
    setXY4(&cursor_border, x0 + 6, y1, x0 + 6, vy, x0, y1, x0, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
    x0 = x - 3;
    setXY4(&cursor_border, x0, y1, x0, vy, x0 + 6, y1, x0 + 6, vy);
    GsSortPoly(&cursor_border, ot, ot_limit);
}

void tint_player_frame_sprite(int side_arg, int intensity_arg)
{
    short side = side_arg;
    short intensity = intensity_arg;
    switch(side) {
    case 0:
        menu_sprites[0].r=255;
        menu_sprites[0].g=intensity;
        menu_sprites[0].b=intensity;
        break;
    case 1:
        menu_sprites[0].r=intensity;
        menu_sprites[0].g=intensity;
        menu_sprites[0].b=255;
        break;
    }
}

/* Draw the older frame by reusing its single sprite. */
void draw_player_frame_sprite_segments(int x, int y, int size, GsOT *ot)
{
    menu_sprites[0].attribute=0x40000000;
    menu_sprites[0].u=128;
    menu_sprites[0].v=64;
    menu_sprites[0].w=16;
    menu_sprites[0].x=x+size/2-8;
    menu_sprites[0].y=y+size/2-8;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
    menu_sprites[0].attribute=0x10000000;
    menu_sprites[0].u=96;
    menu_sprites[0].x=x;
    menu_sprites[0].y=y;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
    menu_sprites[0].u=112;
    menu_sprites[0].x=x+size-16;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
    menu_sprites[0].v=80;
    menu_sprites[0].y=y+size-16;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
    menu_sprites[0].u=96;
    menu_sprites[0].x=x;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
    menu_sprites[0].u=96;
    menu_sprites[0].v=96;
    menu_sprites[0].w=48;
    menu_sprites[0].x=x+size/2-24;
    menu_sprites[0].y=y+size-8;
    GsSortFastSprite(&menu_sprites[0],ot,ot_limit);
}

void demo_draw_flashing_direction_highlights(x,y,scale,state,ot,time,color)
short x,y,scale,state,color;
GsOT *ot;
int time;
{
    int w,h;
    w=scale*12/4096;
    h=scale/128;
    demo_draw_upper_hud_highlight(x,y,w,h,((time/30&1) && (u_short)(state-1)<3),ot,color);
    demo_draw_lower_hud_highlight(x,y,w,h,((time/30&1) && (((u_short)(state-1)<2)||state==4)),ot,color);
    demo_draw_left_hud_highlight(x,y,w,h,((time/30&1) && (state==0||state==2||state==5)),ot,color);
    demo_draw_right_hud_highlight(x,y,w,h,((time/30&1) && (state==0||state==2||state==6)),ot,color);
}

void demo_draw_upper_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    y -= 4;
    setXY4(&hud_highlight,x-w,y-h,x+w,y-h,x-w,y,x+w,y);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void demo_draw_lower_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    y += 4;
    setXY4(&hud_highlight,x-w,y+h,x+w,y+h,x-w,y,x+w,y);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void demo_draw_left_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    x -= 4;
    setXY4(&hud_highlight,x-h,y+w,x-h,y-w,x,y+w,x,y-w);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}
void demo_draw_right_hud_highlight(x,y,w,h,flash,ot,color)
short x,y,w,h,flash,color;
GsOT *ot;
{
    x += 4;
    setXY4(&hud_highlight,x+h,y+w,x+h,y-w,x,y+w,x,y-w);
    if (flash) shade_effect_primitive(&hud_highlight,color,255);
    else setRGB0(&hud_highlight,128,128,128);
    GsSortPoly(&hud_highlight,ot,ot_limit);
}

void draw_menu_direction_quad(int x_arg, int y_arg, int scale_arg, int dir_arg, GsOT *ot,
                             int visible, int color_arg)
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
void draw_effect_square(int x_arg, int y_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    setXY4(&effect_square,x-64,y-64,x+64,y-64,x-64,y+64,x+64,y+64);
    GsSortPoly(&effect_square,ot,ot_first);
}

void demo_draw_scaled_effect_square(int x_arg, int y_arg, int scale_arg, int intensity_arg,
                                   GsOT *ot)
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

/* Three-pass title and its background panel. */
void demo_draw_pause_label_and_box(int x_arg, int y_arg, GsOT *ot, int scale_x, int scale_y,
                                  int color, int intensity)
{
    short x = x_arg;
    short y = y_arg;
    draw_large_hud_text(x-65,y-16,hud_pause_title,ot,5);
    draw_large_hud_text(x-64,y-15,hud_pause_title,ot,6);
    draw_large_hud_text(x-63,y-14,hud_pause_title,ot,7);
    demo_draw_fading_cursor_box(x-89,y+38,180,160,ot);
}

void configure_tim_overlay_sprite(short mode, short tpage, short cx, short cy, short x,
                                 short y, short sx, short sy, short trans)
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

void load_and_configure_tim_overlay(u_long *addr, int mode_arg, int tpage_arg, int cx_arg,
                                   int cy_arg, int x_arg, int y_arg, int sx_arg, int sy_arg,
                                   int trans_arg)
{
    short mode = mode_arg;
    short tpage = tpage_arg;
    short cx = cx_arg;
    short cy = cy_arg;
    short x = x_arg;
    short y = y_arg;
    short sx = sx_arg;
    short sy = sy_arg;
    short trans = trans_arg;
    load_tim(addr);
    configure_tim_overlay_sprite(mode,tpage,cx,cy,x,y,sx,sy,trans);
}

/* Queue the overlay sprite with a uniform colour intensity. */
void demo_draw_tim_sprite_with_intensity(GsOT *ot, int intensity_arg)
{
    short intensity = intensity_arg;
    tim_sprite.r=intensity;
    tim_sprite.g=intensity;
    tim_sprite.b=intensity;
    GsSortSprite(&tim_sprite,ot,ot_first);
}

/* Player label at the left edge of the HUD. */

void demo_draw_pending_hud_score(int, int, int);
void draw_six_hud_digits(int, int, int, int);
void demo_draw_hud_clock(GsOT *ot, int depth)
{
    int i,index,time,row;
    if(player_config->mode==0) {
        draw_scaled_palette_text(effect_clock.x,effect_clock.y-2,hud_untimed_clock_text,4096,0,ot,5);
    } else {
        row=96;
        for(i=11;i>=0;i--) effect_clock.sprites[i].v=row;
        time=60-ginfo.frame%(3600*player_config->mode)/60/player_config->mode%60;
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
        draw_short_game_clock(effect_clock.x,ot);
    }
}

void draw_hud_match_result(int y_arg, int side_arg, GsOT *ot)
{
    short y = y_arg;
    short side = side_arg;
    char text[8];
    if(side==-1) draw_scaled_palette_text(-120,y,hud_draw_result_text,8192,0,ot,side);
    else {
        sprintf(text,hud_player_win_format,side+1);
        draw_scaled_palette_text(-120,y,text,8192,0,ot,side);
    }
}

void demo_draw_hud_slot_panels(GsOT *ot)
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
            if(front_gauge_message_finished()) {
                if(i==0) {
                    if(ginfo.frame/10&1) draw_small_palette_text(-212,-130,hud_check_text,ot,0);
                } else {
                    if(ginfo.frame/10&1) draw_small_palette_text(164,-130,hud_check_text,ot,1);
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

void draw_hud_slot_dice_and_advance_counters(GsOT *ot)
{
    int i;
    for(i=0;i<6;i++) {
        if(players[0].mode_counters[i + 1]<0) slot_panels[0].values[i]++;
        else if(players[0].mode_counters[i + 1]!=0 && players[0].mode_counters[i + 1]<7)
            demo_draw_hud_die_sprite(slot_panels[0].x+40*i,-180,(short)players[0].mode_counters[i + 1],ot);
        if(players[1].mode_counters[i + 1]<0) slot_panels[1].values[i]++;
        else if(players[1].mode_counters[i + 1]!=0 && players[1].mode_counters[i + 1]<7)
            demo_draw_hud_die_sprite(slot_panels[1].x+40*i,-180,(short)players[1].mode_counters[i + 1],ot);
    }
}
/* Clear one side's HUD slot animation counter. */
void reset_hud_slot_counter(int side_arg, int slot_arg)
{
    short side = side_arg;
    short slot = slot_arg;
    slot_panels[side].values[slot]=0;
}
void demo_reset_all_hud_slot_counters(void)
{
    int i;
    for(i=0;i<6;i++) {
        reset_hud_slot_counter(0,i);
        reset_hud_slot_counter(1,i);
    }
}

static void demo_initialize_step_bonus_sprite(int tpage_arg, int mode_arg)
{
    short tpage = tpage_arg;
    short mode = mode_arg;
    bonus_sprite.attribute=0x10000000;
    bonus_sprite.w=31;
    bonus_sprite.h=18;
    bonus_sprite.u=32;
    bonus_sprite.v=206;
    bonus_sprite.cy=500;
    bonus_sprite.mx=16;
    bonus_sprite.my=9;
    bonus_sprite.tpage=tpage;
    bonus_sprite.cx=0;
    bonus_sprite.scalex=4096;
    bonus_sprite.scaley=4096;
    bonus_sprite.rotate=0;
}

void demo_draw_hud_step_count(GsOT *ot)
{
    char text[8];
    int i;
    draw_scaled_palette_text(168,114,hud_step_text,2730,0,ot,5);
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
    if(players[active_player].mode_counters[7]<4) draw_scaled_palette_text(140,160,text,8192,0,ot,0);
    else draw_scaled_palette_text(players[active_player].mode_counters[7]>=10?166:140,160,text,8192,0,ot,5);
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

/* Position of the selection display. */
void set_hud_selection_position(int x_arg, int y_arg)
{
    short x = x_arg;
    short y = y_arg;
    effect_selection.x=x;
    effect_selection.y=y;
}

/* Two-player score, record, prompt and level pass. */
GsOT *effect_order_table;
int back_gauge_message_finished(void);
void draw_lower_hud_label(int, char *, GsOT *, int);
void draw_two_colored_hud_digits(int, int, int, int);
void demo_draw_score_and_join_hud(GsOT *ot)
{
    effect_order_table=ot;
    if(players[0].active & players[1].active) {
        if(score_pending[0]) demo_draw_pending_hud_score(-54,players[0].score,5);
        else draw_six_hud_digits(-54,-180,players[0].score,5);
        if(ginfo.frame/60&1) {
            if(back_gauge_message_finished()) draw_lower_hud_label(188,hud_exhibition_text,ot,5);
        }
        draw_upper_hud_label(-33,hud_score_text,ot,5);
        tint_player_frame_sprite(0,128);
        draw_player_frame_sprite_segments(-158,-202,72,ot);
        tint_player_frame_sprite(1,128);
        draw_player_frame_sprite_segments(86,-202,72,ot);
    } else {
        draw_upper_hud_label(201,hud_record_text,ot,5);
        draw_six_hud_digits(186,-180,ginfo.high,5);
        if(players[0].active) {
            if(score_pending[0]) demo_draw_pending_hud_score(-54,players[0].score,0);
            else draw_six_hud_digits(-54,-180,players[0].score,0);
            draw_upper_hud_label(-33,hud_score_text,ot,0);
            tint_player_frame_sprite(0,128);
            draw_player_frame_sprite_segments(-158,-202,72,ot);
        } else if(player_config->kind==1) {
            draw_upper_hud_label(-150,hud_time_text,ot,5);
            draw_short_game_clock(-128,ot);
        } else {
            if(ginfo.frame/60&1) {
                draw_upper_hud_label(-172,hud_exhibition_to_text,ot,0);
                draw_lower_hud_label(-185,hud_exhibition_text,ot,0);
            } else {
                draw_upper_hud_label(-172,hud_player_one_prompt_text,ot,0);
                draw_lower_hud_label(-185,hud_start_prompt_text,ot,0);
            }
        }
        if(players[1].active) {
            if(score_pending[0]) demo_draw_pending_hud_score(-54,players[0].score,1);
            else draw_six_hud_digits(-54,-180,players[0].score,1);
            draw_upper_hud_label(-33,hud_score_text,ot,1);
            tint_player_frame_sprite(1,128);
            draw_player_frame_sprite_segments(86,-202,72,ot);
        } else if(player_config->kind==1) {
            draw_upper_hud_label(90,hud_time_text,ot,5);
            draw_short_game_clock(112,ot);
        } else {
            if(ginfo.frame/60&1) {
                draw_upper_hud_label(68,hud_exhibition_to_text,ot,1);
                draw_lower_hud_label(55,hud_exhibition_text,ot,1);
            } else {
                draw_upper_hud_label(68,hud_player_two_prompt_text,ot,1);
                draw_lower_hud_label(55,hud_start_prompt_text,ot,1);
            }
        }
    }
    if(player_config->kind==1) {
        draw_upper_hud_label(-252,hud_time_text,ot,5);
        draw_lower_hud_label(-272,hud_time_limited_text,ot,5);
    } else {
        draw_upper_hud_label(-272,hud_level_text,ot,5);
        draw_two_colored_hud_digits(-258,-180,ginfo.level,5);
    }
}

/* Replay, player labels, score display and banner pass. */
void demo_draw_score_and_join_hud_layer(GsOT *ot)
{
    demo_draw_replay(ot);
    draw_demo_active_player_labels_and_refresh_markers(ot);
    demo_draw_score_and_join_hud(ot);
    draw_color_cycling_banner(ot);
}

/* Single-player score and label pass. */
void draw_demo_single_player_score(GsOT *ot)
{
    effect_order_table=ot;
    if(score_pending[0]) demo_draw_pending_hud_score(-54,players[0].score,active_player);
    else draw_six_hud_digits(-54,-180,players[0].score,active_player);
    draw_upper_hud_label(-33,hud_score_text,ot,active_player);
}

/* Single-player selection, score and tinted frame pass. */
void demo_draw_puzzle_progress_hud(GsOT *ot)
{
    update_and_draw_progress_particles(ot);
    draw_demo_active_player_labels_and_refresh_markers(ot);
    demo_draw_puzzle_stage_and_selection_hud(ot);
    demo_draw_hud_step_count(ot);
    tint_player_frame_sprite(active_player,128);
    draw_player_frame_sprite_segments(-270,-170,92,ot);
    draw_color_cycling_banner(ot);
}

/* Selection icon, count and optional bonus marker. */
void draw_hud_selection_and_steps(GsOT *ot)
{
    set_hud_digit_color(5);
    demo_draw_hud_die_sprite(160,-110,effect_selection.color,ot);
    draw_large_hud_text(198,-106,hud_selection_count_separator,ot,5);
    draw_hud_digit_to_ot(226,-98,effect_selection.count,ot);
    if(effect_selection.extra) {
        draw_small_palette_text(170,-58,selection_first_place_text,ot,6);
        draw_hud_digit_to_ot(200,-71,1,ot);
    }
    demo_draw_hud_step_count(ot);
}

/* Stage number, selection icon and optional bonus marker. */
int demo_draw_puzzle_stage_and_selection_hud(GsOT *ot)
{
    set_hud_digit_color(5);
    draw_scaled_palette_text(164,-170,selection_stage_text,2730,0,ot,5);
    if(ginfo.stage>0) draw_three_hud_digits_to_ot(172,-150,ginfo.stage,ot,5);
    else demo_draw_puzzle_stage_code_and_status(ginfo.stage,ot);
    if(ginfo.stage>0) {
        demo_draw_hud_die_sprite(160,-110,effect_selection.color,ot);
        draw_large_hud_text(198,-106,hud_selection_count_separator,ot,5);
        draw_hud_digit_to_ot(226,-98,effect_selection.count,ot);
    }
    if(effect_selection.extra) {
        draw_small_palette_text(170,-58,selection_first_place_text,ot,6);
        draw_hud_digit_to_ot(200,-71,1,ot);
    }
}

/* Two-player score display and blinking player frames. */
void demo_draw_clock_and_slot_hud(GsOT *ot)
{
    demo_draw_replay(ot);
    draw_demo_active_player_labels_and_refresh_markers(ot);
    demo_draw_hud_clock(ot,ot_limit);
    demo_draw_hud_slot_panels(ot);
    if(players[0].alert==1 && (ginfo.frame/10&1)) tint_player_frame_sprite(0,160);
    else tint_player_frame_sprite(0,128);
    draw_player_frame_sprite_segments(-306,-144,64,ot);
    if(players[1].alert==1 && (ginfo.frame/10&1)) tint_player_frame_sprite(1,160);
    else tint_player_frame_sprite(1,128);
    draw_player_frame_sprite_segments(238,-144,64,ot);
    draw_color_cycling_banner(ot);
}

/* HUD-only pass. */
void draw_demo_slot_panel_pass(GsOT *ot)
{
    demo_draw_hud_slot_panels(ot);
}

/* Replay and player status pass. */
void demo_draw_player_status_and_clock_hud(GsOT *ot)
{
    demo_draw_replay(ot);
    draw_player_markers(ot);
    draw_demo_active_player_labels_and_refresh_markers(ot);
    if(display_state.ready) draw_status_wheel(ot,ot_first,0);
    else draw_status_panels(ot,ot_first,0);
    demo_draw_hud_clock(ot,ot_limit);
    demo_draw_pulsing_blue_banner(ot);
}

/* Player markers and the front status panel. */
void draw_demo_player_markers_and_front_panel(GsOT *ot)
{
    draw_player_markers(ot);
    draw_status_wheel(ot,ot_first,0);
}

/* Labels of the effect screens, defined after their uses as the absolute references show. */
char hud_pause_title[] = "PAUSE";
char hud_untimed_clock_text[] = "_";
char hud_draw_result_text[] = " DRAW ";
char hud_player_win_format[] = "%dP WIN";
char hud_check_text[] = "CHECK";
char hud_step_text[] = "STEP";
char hud_step_count_format[] = "%2d";
char hud_score_text[] = "SCORE";
char hud_record_text[] = "RECORD";
char hud_time_text[] = "TIME";
char hud_exhibition_to_text[] = "TO";
char hud_player_one_prompt_text[] = "1P";
char hud_start_prompt_text[] = "START";
char hud_player_two_prompt_text[] = "2P";
char hud_time_limited_text[] = "LIMITED";
char hud_level_text[] = "LEVEL";
char hud_selection_count_separator[] = "]";
char selection_first_place_text[] = "IS  ST";
char selection_stage_text[] = "STAGE";
