/* Local-depth player draw for attract-mode playback. */
#include "dd/board.h"
#include "dd/hud.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/dice.h"
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/player.h"
#include "dd/menus.h"

/* Unidentified small data before the CD volume state. */
unsigned char unidentified_sbss_field[8];
GAMESTATE ginfo;
struct PLAYER_CONFIG mode_configs[4];
struct CELL board_squares[11][11];
GsRVIEW2 resource_view;
/* Unidentified storage between the view and the AI state in the attract build. */
unsigned char unidentified_buffer[0x40000];

/* Tint the selected player's upright die face: indices 0-4 are red, blue, green, magenta and yellow. Other indices use neutral gray. */
static void sort_selected_player_die_highlight(struct DEMO_DICE_MODEL *p, GsOT *ot)
{
    int color, face;
    POLY_FT4 *q;
    if (p->state != DIE_STATE_STANDING) return;
    color = find_active_player_on_die(board_squares[p->row][p->column].dice);
    if (color < 0 || p->depth[0] < 0) return;
    face = p->orientation_code / 1000;
    q = &p->polygons[face];
    if (p->depth[face] < 0) return;
    if (!players[color].show_player_label) return;
    switch (color) {
    case EFFECT_COLOR_RED: setRGB0(&p->polygons[0],255,128,128); break;
    case EFFECT_COLOR_BLUE: setRGB0(&p->polygons[0],128,128,255); break;
    case EFFECT_COLOR_GREEN: setRGB0(&p->polygons[0],128,255,128); break;
    case EFFECT_COLOR_MAGENTA: setRGB0(&p->polygons[0],255,128,255); break;
    case EFFECT_COLOR_YELLOW: setRGB0(&p->polygons[0],255,255,128); break;
    default: setRGB0(&p->polygons[0],128,128,128); break;
    }
    p->polygons[0].x0=q->x0; p->polygons[0].y0=q->y0;
    p->polygons[0].x1=q->x1; p->polygons[0].y1=q->y1;
    p->polygons[0].x2=q->x2; p->polygons[0].y2=q->y2;
    p->polygons[0].x3=q->x3; p->polygons[0].y3=q->y3;
    GsSortPoly(&p->polygons[0],ot,p->depth[face]);
}

/* Apply ambient intensity to the player-color channels: 0 red, 1 blue, 2 green, 3 magenta, 4 yellow; otherwise use all three channels. */
void set_demo_player_color_ambient(int color, int value)
{
    switch(color) {
    case EFFECT_COLOR_RED: GsSetAmbient(value,0,0); break;
    case EFFECT_COLOR_BLUE: GsSetAmbient(0,0,value); break;
    case EFFECT_COLOR_GREEN: GsSetAmbient(0,value,0); break;
    case EFFECT_COLOR_MAGENTA: GsSetAmbient(value,0,value); break;
    case EFFECT_COLOR_YELLOW: GsSetAmbient(value,value,0); break;
    default: GsSetAmbient(value,value,value); break;
    }
}

void set_demo_die_ambient_by_index(int n)
{
    struct DEMO_DICE_MODEL *base = demo_dice_pool;
    struct DEMO_DICE_MODEL *p = base + n;
    if (p->state == DIE_STATE_SINKING) {
        if (p->flash > 0) {
            GsSetAmbient(4096,4096,4096);
            p->flash--;
        } else set_demo_player_color_ambient(p->color,2048);
    } else if (p->state == DIE_STATE_FALLING) {
        if ((unsigned)p->timer > 115) GsSetAmbient(4096,4096,4096);
        else GsSetAmbient(2048,2048,2048);
    } else {
        if (find_active_player_on_die(n) >= 0 && p->state == DIE_STATE_STANDING) GsSetAmbient(128,128,128);
        else GsSetAmbient(512,512,512);
    }
}

static void set_demo_die_ambient_from_cell(struct DEMO_DICE_MODEL *p)
{
    if (p->state == DIE_STATE_SINKING) {
        if (p->flash > 0) {
            GsSetAmbient(4096,4096,4096);
            p->flash--;
        } else set_demo_player_color_ambient(p->color,2048);
    } else if (p->state == DIE_STATE_FALLING) {
        if ((unsigned)p->timer > 115) GsSetAmbient(4096,4096,4096);
        else GsSetAmbient(2048,2048,2048);
    } else {
        if (p->state == DIE_STATE_STANDING && find_active_player_on_die(board_squares[p->row][p->column].dice) >= 0)
            GsSetAmbient(128,128,128);
        else GsSetAmbient(512,512,512);
    }
}

void sort_demo_die_with_player_highlight(struct DEMO_DICE_MODEL *p, int value, GsOT *ot)
{
    struct DEMO_DICE_MODEL *q;
    MATRIX light;
    set_demo_die_ambient_from_cell(p);
    q=p;
    if(q->state > DIE_STATE_STANDING) GsGetLws(q->object.coord2, &q->world, &q->screen);
    else if(q->state < DIE_STATE_STANDING) GsGetLs(q->object.coord2, &q->screen);
    light=p->world;
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&p->screen);
    sort_selected_player_die_highlight(p,ot);
    render_die_by_state(&q->object,ot,4,value);
}

void sort_demo_dice_by_cached_depth(GsOT *ot)
{
    int n;
    struct DEMO_DICE_MODEL *p = demo_dice_pool;
    for (n = 0; n < player_config->object_count; n++, p++) {
        if (p->state >= DIE_STATE_FALLING) {
            if (p->state == DIE_STATE_STANDING && p->depth[0] >= 0)
                draw_cached_resting_die_faces(&p->object, ot, 4, n);
            else
                sort_demo_die_with_player_highlight(p, n, ot);
        }
    }
}

void sort_demo_dice_and_invalidate_depth(GsOT *ot)
{
    int i;
    for (i = 0; i < player_config->object_count - 15; i++) {
        sort_demo_die_with_player_highlight(&demo_dice_pool[i], i, ot);
        demo_dice_pool[i].depth[0] = -1;
    }
}

void sort_demo_dice_with_state_lighting(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    for(i=0;i<player_config->object_count;i++) {
        if(demo_dice_pool[i].state>=DIE_STATE_FALLING) {
            set_demo_die_ambient_by_index(i);
            q=&demo_dice_pool[i].object;
            q->attribute=0;
            if(demo_dice_pool[i].state>DIE_STATE_STANDING)
                GsGetLws(q->coord2,&demo_dice_pool[i].world,&demo_dice_pool[i].screen);
            else GsGetLs(q->coord2,&demo_dice_pool[i].screen);
            light=demo_dice_pool[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&demo_dice_pool[i].screen);
            draw_all_textured_die_faces(q,ot,4,i);
        }
    }
}

void sort_demo_player_associated_dice(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    for(i=0;i<player_config->object_count;i++) {
        q=&demo_dice_pool[i].object;
        if(demo_dice_pool[i].state>=DIE_STATE_FALLING && find_active_player_on_die(i)>=0) {
            set_demo_die_ambient_by_index(i);
            q->attribute=0;
            GsGetLs(q->coord2,&demo_dice_pool[i].screen);
            light=demo_dice_pool[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&demo_dice_pool[i].screen);
            draw_all_textured_die_faces(q,ot,4,i);
        }
    }
}

void rotate_and_sort_first_five_demo_dice(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    GsSetAmbient(512,512,512);
    for(i=0;i<5;i++) {
        q=&demo_dice_pool[i].object;
        q->attribute=0;
        demo_apply_rotation_to_coordinate(&demo_dice_pool[i].rotation,&demo_dice_pool[i].coordinate,demo_dice_pool[i].state);
        GsGetLws(q->coord2,&demo_dice_pool[i].world,&demo_dice_pool[i].screen);
        light=demo_dice_pool[i].world;
        GsSetLightMatrix2(&light);GsSetLsMatrix(&demo_dice_pool[i].screen);
        draw_all_textured_die_faces(q,ot,4,i);
    }
}

void sort_demo_player_model(int n, GsDOBJ2 *q, GsOT *ot)
{
    MATRIX light;
    if(ginfo.mode==GAME_MODE_PUZZLE)GsGetLws(q->coord2,&players[n].world,&players[n].screen);
    else GsGetLs(q->coord2,&players[n].screen);
    light=players[n].world;
    GsSetLightMatrix2(&light);GsSetLsMatrix(&players[n].screen);
    GsSortObject4(q,ot,4,(u_long *)PSX_SCRATCHPAD_ADDR);
}
void sort_visible_player_models(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 || (long)players[i].object.attribute>=0) {
            q=&players[i].object;
            sort_demo_player_model(i,q,ot);
        }
    }
}
void sort_demo_players_beyond_ot_limit(GsOT *ot, int buffer)
{
    int i;
    GsDOBJ2 *q;
    GsOT *local;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 || (long)players[i].object.attribute>=0) {
            local=&players[i].tables[buffer];
            GsClearOt(0,0,local);
            local->point=ot_limit+1;
            q=&players[i].object;
            sort_demo_player_model(i,q,local);
            GsSortOt(local,ot);
        }
    }
}

/* Sorts each player figure behind the cell or die it stands on; the older
 * die record keeps its upright face as orientation_code / 1000. */
void sort_demo_players_by_cell_or_die_depth(GsOT *ot,int buffer)
{
    int i,n,x,y;
    GsDOBJ2 *q;
    MATRIX light;
    GsOT *local;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 || (long)players[i].object.attribute>=0) {
            n=players[i].ridden_die_index;
            x=players[i].column;y=players[i].row;
            local=&players[i].tables[buffer];
            GsClearOt(0,0,local);
            q=&players[i].object;
            if(players[i].active<=0) {
                sort_demo_player_model(i,q,ot);
                continue;
            }
            if(n<0) {
                if((board_squares[y][x].value-1)%10==0 && demo_dice_pool[n].color==i) {
                    n=board_squares[y][x].dice;
                    if(demo_dice_pool[n].state==DIE_STATE_ROLL_DOWN)local->point=board_squares[y-1][x].depth-1;
                    else if(demo_dice_pool[n].state==DIE_STATE_ROLL_LEFT)local->point=board_squares[y][x+1].depth-1;
                    else if(demo_dice_pool[n].state==DIE_STATE_ROLL_RIGHT)local->point=board_squares[y][x-1].depth-1;
                    else local->point=board_squares[y][x].depth-1;
                } else {
                    if(y==0) {
                        sort_demo_player_model(i,q,ot);
                        continue;
                    }
                    local->point=board_squares[y-1][x].depth-1;
                }
            } else {
                if(demo_dice_pool[n].state==DIE_STATE_STANDING)
                    local->point=demo_dice_pool[n].depth[demo_dice_pool[n].orientation_code/1000]-1;
                else {
                    sort_demo_player_model(i,q,ot);
                    continue;
                }
            }
            players[i].sort_depth=local->point;
            if(ginfo.mode==GAME_MODE_PUZZLE)GsGetLws(q->coord2,&players[i].world,&players[i].screen);
            else GsGetLs(q->coord2,&players[i].screen);
            light=players[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&players[i].screen);
            GsSortObject4(q,local,4,(u_long *)PSX_SCRATCHPAD_ADDR);
            GsSortOt(local,ot);
        }
    }
}

void sort_demo_player_at_cell_depth(int n,GsOT *ot,int buffer)
{
    struct PLAYER_STATE *p=&players[n];
    int x=p->column,y=p->row;
    GsOT *local=&players[n].tables[buffer];
    GsClearOt(0,0,local);
    local->point=board_squares[y][x].depth-1;
    p->sort_depth=local->point;
    sort_demo_player_model(n,&p->object,local);
    GsSortOt(local,ot);
}

static void sort_demo_player_at_die_face_depth(int n, int dice, GsOT *ot, int buffer)
{
    struct PLAYER_STATE *p = &players[n];
    GsOT *local = &players[n].tables[buffer];
    dice = p->ridden_die_index;
    GsClearOt(0, 0, local);
    local->point = demo_dice_pool[dice].depth[demo_dice_pool[dice].orientation_code / 1000] - 1;
    p->sort_depth = local->point;
    sort_demo_player_model(n, &p->object, local);
    GsSortOt(local, ot);
}

void sort_demo_players_with_stationary_die_depth(GsOT *ot,int buffer)
{
    int i,n;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active<=0) {
            if((long)players[i].object.attribute>=0) {
                sort_demo_player_model(i,&players[i].object,ot);
            }
        } else {
            n=players[i].ridden_die_index;
            if(n<0) {
                sort_demo_player_model(i,&players[i].object,ot);
            } else {
                if(demo_dice_pool[n].state==DIE_STATE_STANDING && demo_dice_pool[n].depth[0]>=0)
                    sort_demo_player_at_die_face_depth(i,n,ot,buffer);
                else {
                    sort_demo_player_model(i,&players[i].object,ot);
                }
            }
        }
    }
}

void sort_demo_textured_board_cell(struct CELL *p, GsOT *ot)
{
    if (p->value == 0 || p->value % 10 == 1 || p->value % 10 == 2 ||
        (p->dice >= 0 && (demo_dice_pool[p->dice].object.attribute & 0x40000000)))
        GsOUT_PACKET_P = submit_cached_textured_die_face(&p->surface.textured, GsOUT_PACKET_P, ot, p->depth);
}

void sort_demo_flat_board_cell(struct CELL *p, GsOT *ot)
{
    if (p->value == 0 || p->value % 10 == 1 || p->value % 10 == 2 ||
        (p->dice >= 0 && (demo_dice_pool[p->dice].object.attribute & 0x40000000)))
        GsOUT_PACKET_P = submit_cached_flat_die_face(&p->small, GsOUT_PACKET_P, ot, p->depth);
}

void sort_all_board_cells(GsOT *ot)
{
    int x,y;
    int small=(unsigned)player_config->theme<9;
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(small)sort_demo_flat_board_cell(&board_squares[y][x],ot);
        else sort_demo_textured_board_cell(&board_squares[y][x],ot);
    }
}
