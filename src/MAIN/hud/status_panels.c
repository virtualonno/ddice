#include "dd/hud.h"
#include "dd/main_config.h"
/* Player status-panel colour setup. */
#include "dd/cd.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/effects.h"

struct STATUS_WHEEL {
    POLY_FT4 sectors[5];
    POLY_FT4 center;
    GsLINE lines[5][4];
    short x, y, scale;
    short sine[5], cosine[5];
};
static struct STATUS_WHEEL status_wheel;
static POLY_G4 status_panels[5];
static short status_label_x[5], status_label_y[5];
/* Label offsets around the wheel before scaling. */
static short status_label_base_x[5] = {-42, -54, -16, 22, 10};
static short status_label_base_y[5] = {-40, 2, 30, 2, -42};

/* Lays out the status wheel: five textured sectors, the spoke lines between
   them and the centre badge, scaled from the wheel's position and size. */
void init_status_wheel(int tpage_arg)
{
    u_short tpage = tpage_arg;
    int i, j;
    status_wheel.x = -245;
    status_wheel.y = -120;
    status_wheel.scale = 3686;
    for (i = 0; i < 5; i++) {
        status_label_x[i] = status_label_base_x[i] * status_wheel.scale * 6 / 20480;
        status_label_y[i] = status_label_base_y[i] * status_wheel.scale * 6 / 20480;
    }
    for (i = 0; i < 5; i++) {
        POLY_FT4 *p = &status_wheel.sectors[i];
        SetPolyFT4(p);
        SetShadeTex(p, 0);
        SetSemiTrans(p, 0);
        p->tpage = tpage;
        p->clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
        setUV4(p, 96, 0, 159, 0, 96, 63, 159, 63);
        shade_effect_primitive(p, i, 72);
        for (j = 2; j < 6; j++) {
            status_wheel.lines[i][j - 2].attribute = 0x10000000;
            status_wheel.lines[i][j - 2].x0 = status_wheel.x - rsin(i * 4096 / 5 - 16) * 80 / 4096 * status_wheel.scale / 4096 * j / 5;
            status_wheel.lines[i][j - 2].y0 = status_wheel.y - rcos(i * 4096 / 5 - 16) * 80 / 4096 * status_wheel.scale / 4096 * j / 5;
            status_wheel.lines[i][j - 2].x1 = status_wheel.x - rsin(i * 4096 / 5 + 16) * 80 / 4096 * status_wheel.scale / 4096 * j / 5;
            status_wheel.lines[i][j - 2].y1 = status_wheel.y - rcos(i * 4096 / 5 + 16) * 80 / 4096 * status_wheel.scale / 4096 * j / 5;
            /* kept: the plain `.r` form compiles differently (the colour address must be a pointer sum) */
            (&status_wheel.lines[i][j - 2])->r = 255;
            (&status_wheel.lines[i][j - 2])->g = 255;
            (&status_wheel.lines[i][j - 2])->b = 255;
        }
        status_wheel.sine[i] = rsin(i * 4096 / 5);
        status_wheel.cosine[i] = rcos(i * 4096 / 5);
    }
    SetPolyFT4(&status_wheel.center);
    SetShadeTex(&status_wheel.center, 0);
    SetSemiTrans(&status_wheel.center, 0);
    status_wheel.center.tpage = tpage;
    status_wheel.center.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
    setUV4(&status_wheel.center, 96, 192, 127, 192, 96, 223, 127, 223);
    shade_effect_primitive(&status_wheel.center, EFFECT_COLOR_WHITE, 128);
}

void init_status_panels(void)
{
    short i;
    for (i = 0; i < 5; i++) {
        POLY_G4 *p = &status_panels[i];
        SetPolyG4(p);
        SetShadeTex(p, 1);
        SetSemiTrans(p, 0);
        shade_effect_primitive((POLY_FT4 *)p, i, 255);
        setRGB1(p, p->r0 / 2, p->g0 / 2, p->b0 / 2);
        setRGB2(p, p->r0 / 2, p->g0 / 2, p->b0 / 2);
        setRGB3(p, p->r0 / 8, p->g0 / 8, p->b0 / 8);
    }
}

/* Draw the five-player wheel with sectors sized by player status. Force keeps low-value labels visible during their blink interval. */
void draw_status_wheel(GsOT *ot, int depth, int force)
{
    int i,j, selected, x,y;
    effect_order_table = ot;
    selected = get_leading_player_notice_index();
    for (j = 0; j < 4; j++)
        for (i = 0; i < 5; i++) GsSortLine(&status_wheel.lines[i][j], ot, depth);
    if (selected >= 0) {
        set_hud_digit_color(selected);
        draw_hud_digit_at_depth(status_wheel.x - 7, status_wheel.y - 10, selected + 1, depth);
    }
    for (i = 0; i < 5; i++) {
        if (players[i].active >= 1 && players[i].active < 20 && !force &&
            ((ginfo.frame / (players[i].active + 1)) & 3) == 0) continue;
        if (players[i].active > 0) {
            draw_two_digits(status_wheel.x + status_label_x[i], status_wheel.y + status_label_y[i], players[i].active, depth, i);
            if (players[i].active < 20) set_player_marker(i, 0);
        } else {
            draw_two_digits(status_wheel.x + status_label_x[i], status_wheel.y + status_label_y[i], -players[i].active, depth, 6);
        }
    }
    x = status_wheel.x; y = status_wheel.y;
    setXY4(&status_wheel.center, x - 14, y - 14, x + 14, y - 14, x - 14, y + 14, x + 14, y + 14);
    GsSortPoly(&status_wheel.center, ot, depth);
    for (i = 0; i < 5; i++) {
        int size = status_wheel.scale * ((players[i].active + 25) << 6) / (4096 * 100);
        POLY_FT4 *p = &status_wheel.sectors[i];
        p->x0 = x - size * (status_wheel.sine[i] + status_wheel.cosine[i]) / 4096;
        p->y0 = y + size * (status_wheel.sine[i] - status_wheel.cosine[i]) / 4096;
        p->x1 = x - size * status_wheel.sine[i] / 4096;
        p->y1 = y - size * status_wheel.cosine[i] / 4096;
        p->x2 = x - size * status_wheel.cosine[i] / 4096;
        p->y2 = y + size * status_wheel.sine[i] / 4096;
        p->x3 = x; p->y3 = y;
    }
    for (i = 0; i < 5; i++) GsSortPoly(&status_wheel.sectors[i], ot, depth);
}

void draw_status_panels(GsOT *ot, int depth, int force)
{
    int x = 260;
    int i;
    effect_order_table = ot;
    for (i = 0; i < 5; i++) {
        int y = i * 20 - 170;
        setXY4(&status_panels[i],
            x - players[i].active * 3 / 2, y - players[i].active / 3,
            x, y,
            x - players[i].active * 3 / 2, y - (short)(players[i].active / 3 - 16),
            x, y + 16);
    }
    for (i = 0; i < 5; i++) {
        int value = players[i].active;
        if ((unsigned int)(value - 1) < 19 && !force && (ginfo.frame / (value + 1) & 3) == 0)
            continue;
        draw_two_digits(270, -170 + i * 20, players[i].active, depth, i);
        if (players[i].active < 20) set_player_marker(i, 0);
    }
    for (i = 0; i < 5; i++) GsSortPoly(&status_panels[i], ot, depth);
}
