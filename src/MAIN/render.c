/* Consecutive rendering routines; larger original-unit extent is still open. */
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/main_config.h"
#include "dd/dice.h"
#include "dd/state.h"
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/player.h"
#include "dd/menus.h"

GAMESTATE ginfo;
struct PLAYER_CONFIG mode_configs[4];
struct CELL board_squares[11][11];
GsRVIEW2 resource_view;

/* Sort the face overlay at the selected face's depth. Player colors 0-4 are red, blue, green, magenta and yellow; other indices use neutral gray. */
void sort_die_face_highlight(struct DICE_MODEL *p, int color, GsOT *ot)
{
    POLY_FT4 *q = &p->polygons[p->face];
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
    GsSortPoly(&p->polygons[0],ot,p->depth[p->face]);
}

/* Apply the requested intensity to red, blue, green, magenta or yellow for color indices 0-4 respectively. Other indices enable all three channels. */
void set_die_ambient_color(int color, int value)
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

void set_die_ambient_by_index(int n)
{
    struct DICE_MODEL *base = dice_pool;
    struct DICE_MODEL *p = base + n;
    if (p->state == DIE_STATE_SINKING) {
        if (p->flash > 0) {
            GsSetAmbient(4096,4096,4096);
            p->flash--;
        } else set_die_ambient_color(p->color,2048);
    } else if (p->state == DIE_STATE_FALLING) {
        if ((unsigned)p->timer > 2 * VIDEO_HZ - 5) GsSetAmbient(4096,4096,4096);
        else GsSetAmbient(2048,2048,2048);
    } else {
        if (find_active_player_riding_die(n) >= 0 && p->state == DIE_STATE_STANDING) GsSetAmbient(128,128,128);
        else GsSetAmbient(512,512,512);
    }
}

static void set_board_die_ambient(struct DICE_MODEL *p)
{
    if (p->state == DIE_STATE_SINKING) {
        if (p->flash > 0) {
            GsSetAmbient(4096,4096,4096);
            p->flash--;
        } else set_die_ambient_color(p->color,2048);
    } else if (p->state == DIE_STATE_FALLING) {
        if ((unsigned)p->timer > 2 * VIDEO_HZ - 5) GsSetAmbient(4096,4096,4096);
        else GsSetAmbient(2048,2048,2048);
    } else {
        if (p->state == DIE_STATE_STANDING && find_active_player_riding_die(board_squares[p->row][p->column].dice) >= 0)
            GsSetAmbient(128,128,128);
        else GsSetAmbient(512,512,512);
    }
}

void update_and_sort_die_model(struct DICE_MODEL *p, int value, GsOT *ot)
{
    struct DICE_MODEL *q;
    MATRIX light;
    set_board_die_ambient(p);
    q=p;
    if(q->state > DIE_STATE_STANDING) GsGetLws(q->object.coord2, &q->world, &q->screen);
    else if(q->state < DIE_STATE_STANDING) GsGetLs(q->object.coord2, &q->screen);
    light=p->world;
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&p->screen);
    draw_die_by_state(&q->object,ot,4,value);
}

/* Halve the local Y axis for faces 1/6, Z for 2/5 and X for 3/4. State -1 staggers matrix updates across five frames. */
void update_flattened_die_screen_matrix(struct DICE_MODEL *p, int n)
{
    VECTOR scale;
    if(p->state != DIE_STATE_SINKING || ginfo.frame % 5 == n % 5) {
    p->coordinate.coord.t[1] -= 250;
    GsGetLs(p->object.coord2,&p->screen);
    switch(p->face) {
    case 1: case 6: scale.vx=4096;scale.vy=2048;scale.vz=4096;break;
    case 2: case 5: scale.vx=4096;scale.vy=4096;scale.vz=2048;break;
    case 3: case 4: scale.vx=2048;scale.vy=4096;scale.vz=4096;break;
    }
    ScaleMatrix(&p->screen,&scale);
    p->coordinate.coord.t[1] += 250;
    }
}

static void update_board_die_render_matrices(struct DICE_MODEL *p, int n, GsOT *ot)
{
    struct DICE_MODEL *q = p;
    if(p->state > DIE_STATE_STANDING) GsGetLws(q->object.coord2, &p->world, &p->screen);
    else {
        if(player_config->theme == 19 && (p->object.attribute & 0x40000000))
            update_flattened_die_screen_matrix(p,n);
        else {
            if (p->state == DIE_STATE_SINKING && ginfo.frame % 5 == n % 5)
                GsGetLs(q->object.coord2, &p->screen);
            else if (p->state == DIE_STATE_FALLING)
                GsGetLs(q->object.coord2, &p->screen);
        }
    }
}

void sort_die_with_cached_matrices(struct DICE_MODEL *p, int value, GsOT *ot)
{
    MATRIX light;
    set_board_die_ambient(p);
    light=p->world;
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&p->screen);
    draw_die_by_state(&p->object,ot,4,value);
}

void render_board_dice_and_player_highlights(GsOT *ot)
{
    int i,n;
    struct DICE_MODEL *p;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].show_player_label && players[i].active>0) {
            n=players[i].ridden_die_index;
            if(n>=0) {
                if(dice_pool[n].state==DIE_STATE_STANDING && dice_pool[n].depth[0]>=0)sort_die_face_highlight(&dice_pool[n],i,ot);
            }
        }
    }
    p=dice_pool;
    for(n=0;n<player_config->object_count;n++,p++) {
        if(p->state>=DIE_STATE_FALLING && p->depth[0]<0)update_board_die_render_matrices(p,n,ot);
    }
    p=dice_pool;
    for(n=0;n<player_config->object_count;n++,p++) {
        if(p->state>=DIE_STATE_FALLING) {
            if(p->state==DIE_STATE_STANDING && p->depth[0]>=0)submit_cached_die_faces(&p->object,ot,4,n);
            else sort_die_with_cached_matrices(p,n,ot);
        }
    }
}
void render_menu_dice_and_reset_depths(GsOT *ot)
{
    int i;
    for(i=0;i<player_config->object_count-15;i++) {
        update_and_sort_die_model(&dice_pool[i],i,ot);
        dice_pool[i].depth[0]=-1;
    }
}
void render_all_active_dice(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    for(i=0;i<player_config->object_count;i++) {
        q=&dice_pool[i].object;
        if(dice_pool[i].state>=DIE_STATE_FALLING) {
            set_die_ambient_by_index(i);
            q->attribute=0;
            GsGetLs(q->coord2,&dice_pool[i].screen);
            light=dice_pool[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&dice_pool[i].screen);
            draw_full_die_model(q,ot,4,i);
        }
    }
}
void render_filtered_active_dice(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    for(i=0;i<player_config->object_count;i++) {
        q=&dice_pool[i].object;
        if(dice_pool[i].state>=DIE_STATE_FALLING && find_active_player_riding_die(i)>=0) {
            set_die_ambient_by_index(i);
            q->attribute=0;
            GsGetLs(q->coord2,&dice_pool[i].screen);
            light=dice_pool[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&dice_pool[i].screen);
            draw_full_die_model(q,ot,4,i);
        }
    }
}
void render_five_rotated_dice(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    GsSetAmbient(512,512,512);
    for(i=0;i<5;i++) {
        q=&dice_pool[i].object;
        q->attribute=0;
        demo_apply_rotation_to_coordinate(&dice_pool[i].rotation,&dice_pool[i].coordinate,dice_pool[i].state);
        GsGetLws(q->coord2,&dice_pool[i].world,&dice_pool[i].screen);
        light=dice_pool[i].world;
        GsSetLightMatrix2(&light);GsSetLsMatrix(&dice_pool[i].screen);
        draw_full_die_model(q,ot,4,i);
    }
}

void sort_player_model(int n, GsDOBJ2 *q, GsOT *ot)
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
            sort_player_model(i,q,ot);
        }
    }
}
void sort_player_models_with_cached_matrices(GsOT *ot)
{
    int i;
    GsDOBJ2 *q;
    MATRIX light;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 || (long)players[i].object.attribute>=0) {
            q=&players[i].object;
            light=players[i].world;
            GsSetLightMatrix2(&light);GsSetLsMatrix(&players[i].screen);
            GsSortObject4(q,ot,4,(u_long *)PSX_SCRATCHPAD_ADDR);
        }
    }
}
void sort_player_models_at_fixed_depth(GsOT *ot, int buffer)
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
            sort_player_model(i,q,local);
            GsSortOt(local,ot);
        }
    }
}

void sort_player_models_by_board_and_die_depth(GsOT *ot,int buffer)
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
                sort_player_model(i,q,ot);
                continue;
            }
            if(n<0) {
                if((board_squares[y][x].value-1)%10==0 && dice_pool[n].color==i) {
                    n=board_squares[y][x].dice;
                    if(dice_pool[n].state==DIE_STATE_ROLL_DOWN)local->point=board_squares[y-1][x].depth-1;
                    else if(dice_pool[n].state==DIE_STATE_ROLL_LEFT)local->point=board_squares[y][x+1].depth-1;
                    else if(dice_pool[n].state==DIE_STATE_ROLL_RIGHT)local->point=board_squares[y][x-1].depth-1;
                    else local->point=board_squares[y][x].depth-1;
                } else {
                    if(y==0) {
                        sort_player_model(i,q,ot);
                        continue;
                    }
                    local->point=board_squares[y-1][x].depth-1;
                }
            } else {
                if(dice_pool[n].state==DIE_STATE_STANDING)
                    local->point=dice_pool[n].depth[dice_pool[n].face]-1;
                else {
                    sort_player_model(i,q,ot);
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

void sort_player_at_board_square_depth(int n,GsOT *ot,int buffer)
{
    struct PLAYER_STATE *p=&players[n];
    int x=p->column,y=p->row;
    GsOT *local=&players[n].tables[buffer];
    GsClearOt(0,0,local);
    local->point=board_squares[y][x].depth-1;
    p->sort_depth=local->point;
    sort_player_model(n,&p->object,local);
    GsSortOt(local,ot);
}

static void sort_player_at_die_face_depth(int n,int dice,GsOT *ot,int buffer)
{
    struct PLAYER_STATE *p=&players[n];
    GsOT *local=&players[n].tables[buffer];
    dice=p->ridden_die_index;
    GsClearOt(0,0,local);
    local->point=dice_pool[dice].depth[dice_pool[dice].face]-1;
    p->sort_depth=local->point;
    sort_player_model(n,&p->object,local);
    GsSortOt(local,ot);
}

void sort_player_models_with_die_depth(GsOT *ot, int buffer)
{
    int i,n;
    GsSetAmbient(2048,2048,2048);
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active<=0) {
            if((long)players[i].object.attribute>=0) {
                sort_player_model(i,&players[i].object,ot);
            }
        } else {
            n=players[i].ridden_die_index;
            if(n<0) {
                sort_player_model(i,&players[i].object,ot);
            } else {
                if(dice_pool[n].state==DIE_STATE_STANDING && dice_pool[n].depth[0]>=0)
                    sort_player_at_die_face_depth(i,n,ot,buffer);
                else {
                    sort_player_model(i,&players[i].object,ot);
                }
            }
        }
    }
}

void sort_visible_large_board_square(struct CELL *p,GsOT *ot)
{
    if(p->value==0 || p->value%10==1 || p->value%10==2 || (p->dice>=0 && (dice_pool[p->dice].object.attribute&0x40000000)))
        GsOUT_PACKET_P=submit_cached_textured_die_face(&p->surface.textured,GsOUT_PACKET_P,ot,p->depth);
}

void sort_visible_small_board_square(struct CELL *p,GsOT *ot)
{
    if(p->value==0 || p->value%10==1 || p->value%10==2 || (p->dice>=0 && (dice_pool[p->dice].object.attribute&0x40000000)))
        GsOUT_PACKET_P=submit_cached_flat_die_face(&p->small,GsOUT_PACKET_P,ot,p->depth);
}

void sort_all_board_cells(GsOT *ot)
{
    int x,y;
    int small=(unsigned)player_config->theme<9;
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(small)sort_visible_small_board_square(&board_squares[y][x],ot);
        else sort_visible_large_board_square(&board_squares[y][x],ot);
    }
}
