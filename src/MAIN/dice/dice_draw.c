/* Consecutive face and board drawing routines; the original TU starts earlier. */
#include "dd/board.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/dice.h"

void submit_cached_die_faces(GsDOBJ2 *object,GsOT *ot,int shift,int player)
{
    struct DICE_MODEL *p=dice_pool;
    int x=p[player].column,y=p[player].row,top=p[player].face,back=p[player].side_y,right=p[player].side_x;
    int color;
    if((color=p[player].depth[top])>=0) {
        POLY_FT4 *poly=p->polygons;
        poly=(POLY_FT4 *)((char *)poly+player*sizeof(*p));
        GsOUT_PACKET_P=submit_cached_textured_die_face(&poly[top],GsOUT_PACKET_P,ot,color);
    }
    if((color=dice_pool[player].depth[back])>=0) {
        if(y==0 || board_squares[y-1][x].dice==-1 ||
            dice_pool[board_squares[y-1][x].dice].state!=DIE_STATE_STANDING)
            GsOUT_PACKET_P=submit_cached_textured_die_face(&dice_pool[player].polygons[back],GsOUT_PACKET_P,ot,dice_pool[player].depth[back]);
        else GsOUT_PACKET_P=((PACKET *(*)(POLY_F4 *, PACKET *, GsOT *))submit_cached_flat_die_face)(&dice_pool[player].flat[back],GsOUT_PACKET_P,ot);
    }
    if((color=dice_pool[player].depth[right])>=0) {
        if(x==player_config->width-1 || board_squares[y][x+1].dice==-1 ||
            dice_pool[board_squares[y][x+1].dice].state!=DIE_STATE_STANDING)
            GsOUT_PACKET_P=submit_cached_textured_die_face(&dice_pool[player].polygons[right],GsOUT_PACKET_P,ot,dice_pool[player].depth[right]);
        else GsOUT_PACKET_P=((PACKET *(*)(POLY_F4 *, PACKET *, GsOT *))submit_cached_flat_die_face)(&dice_pool[player].flat[right],GsOUT_PACKET_P,ot);
    } else if((color=dice_pool[player].depth[7-right])>=0) {
        if(x==0 || board_squares[y][x-1].dice==-1 ||
            dice_pool[board_squares[y][x-1].dice].state!=DIE_STATE_STANDING)
            GsOUT_PACKET_P=submit_cached_textured_die_face(&dice_pool[player].polygons[7-right],GsOUT_PACKET_P,ot,dice_pool[player].depth[7-right]);
        else GsOUT_PACKET_P=((PACKET *(*)(POLY_F4 *, PACKET *, GsOT *))submit_cached_flat_die_face)(&dice_pool[player].flat[7-right],GsOUT_PACKET_P,ot);
    }
}


/* Project the top and candidate side faces for the cached rendering path. Try the opposite X face if the first emits no packet. */
static void project_and_cache_visible_die_faces(GsDOBJ2 *object,GsOT *ot,int shift,int player)
{
    struct DICE_MODEL *p=&dice_pool[player];
    struct TMD_OBJECT *tmd=(struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex=tmd->vertex,*normal=tmd->normal;
    unsigned long *primitive=tmd->primitive;
    PACKET *last;
    GsOUT_PACKET_P=sort_lit_die_face_ft4(primitive+(p->face-1)*8,vertex,normal,GsOUT_PACKET_P,player,shift,ot,p->face);
    GsOUT_PACKET_P=sort_lit_die_face_ft4(primitive+(dice_pool[player].side_y-1)*8,vertex,normal,GsOUT_PACKET_P,player,shift,ot,dice_pool[player].side_y);
    last=GsOUT_PACKET_P;
    GsOUT_PACKET_P=sort_lit_die_face_ft4(primitive+(dice_pool[player].side_x-1)*8,vertex,normal,GsOUT_PACKET_P,player,shift,ot,dice_pool[player].side_x);
    if(last==GsOUT_PACKET_P)
        GsOUT_PACKET_P=sort_lit_die_face_ft4(primitive+(6-dice_pool[player].side_x)*8,vertex,normal,GsOUT_PACKET_P,player,shift,ot,7-dice_pool[player].side_x);
}
/* Draw the orientation-selected textured faces, falling back to the opposite X face when culled. */
void draw_visible_textured_die_faces(GsDOBJ2 *object,GsOT *ot,int shift,int player)
{
    struct DICE_MODEL *p=&dice_pool[player];
    struct TMD_OBJECT *tmd=(struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex=tmd->vertex,*normal=tmd->normal;
    unsigned long *primitive=tmd->primitive;
    PACKET *last;
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive+(p->face-1)*8,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive+(p->side_y-1)*8,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    last=GsOUT_PACKET_P;
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive+(p->side_x-1)*8,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    if(last==GsOUT_PACKET_P)
        GsOUT_PACKET_P=GsTMDfastTF4L(primitive+(6-p->side_x)*8,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
}
/* Draw the textured top and select side faces from the flat primitive list following the six textured faces. */
static void draw_die_with_textured_top_and_flat_sides(GsDOBJ2 *object,GsOT *ot,int shift,int player)
{
    struct DICE_MODEL *p=&dice_pool[player];
    struct TMD_OBJECT *tmd=(struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex=tmd->vertex,*normal=tmd->normal;
    unsigned long *primitive=tmd->primitive,*flat=primitive+48;
    PACKET *last;
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive+(p->face-1)*8,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    GsOUT_PACKET_P=GsTMDfastF4L(flat+(dice_pool[player].side_y-1)*5,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    last=GsOUT_PACKET_P;
    GsOUT_PACKET_P=GsTMDfastF4L(flat+(dice_pool[player].side_x-1)*5,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
    if(last==GsOUT_PACKET_P)
        GsOUT_PACKET_P=GsTMDfastF4L(flat+(6-dice_pool[player].side_x)*5,vertex,normal,GsOUT_PACKET_P,1,shift,ot);
}
void submit_all_textured_die_faces(GsDOBJ2 *object, GsOT *ot, int shift)
{
    struct TMD_OBJECT *tmd=(struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex=tmd->vertex, *normal=tmd->normal;
    unsigned long *primitive=tmd->primitive;
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive,vertex,normal,GsOUT_PACKET_P,6,shift,ot);
}
/* Apply the object's graphics attributes and draw its complete six-face model. */
void draw_full_die_model(GsDOBJ2 *object, GsOT *ot, int shift, int index)
{
    GsLMODE=(object->attribute>>3)&3;
    GsLIGNR=(object->attribute>>5)&1;
    GsLIOFF=(object->attribute>>6)&1;
    GsNDIV=(object->attribute>>9)&7;
    GsTON=(object->attribute>>30)&1;
    submit_all_textured_die_faces(object,ot,shift);
}
void draw_die_by_state(GsDOBJ2 *object,GsOT *ot,int shift,int player)
{
    GsLMODE=(object->attribute>>3)&3;
    GsLIGNR=(object->attribute>>5)&1;
    GsLIOFF=(object->attribute>>6)&1;
    GsNDIV=(object->attribute>>9)&7;
    GsTON=(object->attribute>>30)&1;
    switch(dice_pool[player].state) {
    case DIE_STATE_FALLING: case DIE_STATE_SINKING:
        if(object->attribute&0x40000000) draw_die_with_textured_top_and_flat_sides(object,ot,shift,player);
        else draw_visible_textured_die_faces(object,ot,shift,player);
        break;
    case DIE_STATE_STANDING:
        project_and_cache_visible_die_faces(object,ot,shift,player);
        return;
    case DIE_STATE_ROLL_DOWN: case DIE_STATE_ROLL_RIGHT: case DIE_STATE_ROLL_UP: case DIE_STATE_ROLL_LEFT:
        submit_all_textured_die_faces(object,ot,shift);
        break;
    default:
        return;
    }
    dice_pool[player].depth[0]=-1;
}

/* Batch consecutive drawable board cells into runs of eight-word textured primitives, including runs spanning rows. */
void draw_textured_board_tile_runs(GsDOBJ2 *object,GsOT *ot,int shift)
{
    int x,y=0,number=0,run=0;
    struct TMD_OBJECT *tmd;
    SVECTOR *vertex,*normal;
    unsigned long *primitive;
    GsLMODE=(object->attribute>>3)&3;
    GsLIGNR=(object->attribute>>5)&1;
    GsLIOFF=(object->attribute>>6)&1;
    GsNDIV=(object->attribute>>9)&7;
    GsTON=(object->attribute>>30)&1;
    tmd=(struct TMD_OBJECT *)object->tmd;
    vertex=tmd->vertex;
    normal=tmd->normal;
    primitive=tmd->primitive;
    for(;y<player_config->depth;y++) {
        for(x=0;x<player_config->width;x++,number++) {
            if(board_squares[y][x].value==0 || board_squares[y][x].value%10==1 || board_squares[y][x].value%10==2 ||
                (board_squares[y][x].dice>=0 && dice_pool[board_squares[y][x].dice].state<DIE_STATE_STANDING)) run++;
            else {
                if(run>0) GsOUT_PACKET_P=GsTMDfastTF4NL(primitive+(number-run)*8,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
                run=0;
            }
        }
    }
    if(run>0) GsOUT_PACKET_P=GsTMDfastTF4NL(primitive+(number-run)*8,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
}

/* Batch consecutive drawable board cells into runs of five-word flat primitives, including runs spanning rows. */
void draw_flat_board_tile_runs(GsDOBJ2 *object,GsOT *ot,int shift)
{
    int x,y=0,number=0,run=0;
    struct TMD_OBJECT *tmd;
    SVECTOR *vertex,*normal;
    unsigned long *primitive;
    GsLMODE=(object->attribute>>3)&3;
    GsLIGNR=(object->attribute>>5)&1;
    GsLIOFF=(object->attribute>>6)&1;
    GsNDIV=(object->attribute>>9)&7;
    GsTON=(object->attribute>>30)&1;
    tmd=(struct TMD_OBJECT *)object->tmd;
    vertex=tmd->vertex;
    normal=tmd->normal;
    primitive=tmd->primitive;
    for(;y<player_config->depth;y++) {
        for(x=0;x<player_config->width;x++,number++) {
            if(board_squares[y][x].value==0 || board_squares[y][x].value%10==1 || board_squares[y][x].value%10==2 ||
                (board_squares[y][x].dice>=0 && dice_pool[board_squares[y][x].dice].state<DIE_STATE_STANDING)) run++;
            else {
                if(run>0) GsOUT_PACKET_P=GsTMDfastF4NL(primitive+(number-run)*5,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
                run=0;
            }
        }
    }
    if(run>0) GsOUT_PACKET_P=GsTMDfastF4NL(primitive+(number-run)*5,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
}
