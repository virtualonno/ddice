/* Older die drawing snapshot; surrounding routines remain unrecovered. */
#include "dd/board.h"
#include "dd/hud.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/dice.h"

/* Draws a resting die's top face and the three side faces its packed cell value
   names, flat-shading a side that touches a resting neighbour. */
void draw_cached_resting_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    int x = demo_dice_pool[die].column, y = demo_dice_pool[die].row;
    int value = board_squares[y][x].value;
    int top = value / 1000;
    int back, right;
    value %= 1000;
    back = value / 100;
    value %= 100;
    right = value / 10;
    if (demo_dice_pool[die].depth[top] >= 0)
        GsOUT_PACKET_P = submit_cached_textured_die_face(&demo_dice_pool[die].polygons[top], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[top]);
    if (x == player_config->width - 1 || board_squares[y][x + 1].dice == -1 ||
        demo_dice_pool[board_squares[y][x + 1].dice].state != DIE_STATE_STANDING) {
        if (demo_dice_pool[die].depth[right] >= 0)
            GsOUT_PACKET_P = submit_cached_textured_die_face(&demo_dice_pool[die].polygons[right], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[right]);
    } else {
        if (demo_dice_pool[die].depth[right] >= 0)
            GsOUT_PACKET_P = submit_cached_flat_die_face(&demo_dice_pool[die].untextured[right], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[right]);
    }
    if (y == 0 || board_squares[y - 1][x].dice == -1 ||
        demo_dice_pool[board_squares[y - 1][x].dice].state != DIE_STATE_STANDING) {
        if (demo_dice_pool[die].depth[back] >= 0)
            GsOUT_PACKET_P = submit_cached_textured_die_face(&demo_dice_pool[die].polygons[back], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[back]);
    } else {
        if (demo_dice_pool[die].depth[back] >= 0)
            GsOUT_PACKET_P = submit_cached_flat_die_face(&demo_dice_pool[die].untextured[back], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[back]);
    }
    if (x == 0 || board_squares[y][x - 1].dice == -1 ||
        demo_dice_pool[board_squares[y][x - 1].dice].state != DIE_STATE_STANDING) {
        if (demo_dice_pool[die].depth[7 - right] >= 0)
            GsOUT_PACKET_P = submit_cached_textured_die_face(&demo_dice_pool[die].polygons[7 - right], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[7 - right]);
    } else {
        if (demo_dice_pool[die].depth[7 - right] >= 0)
            GsOUT_PACKET_P = submit_cached_flat_die_face(&demo_dice_pool[die].untextured[7 - right], GsOUT_PACKET_P, ot, demo_dice_pool[die].depth[7 - right]);
    }
}

/* Prepare the top, right, back and left faces of a resting die using the orientation encoded in its board cell. */
static void prepare_resting_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    struct DEMO_DICE_MODEL *p = demo_dice_pool;
    int x = p[die].column, y = p[die].row;
    int value = board_squares[y][x].value;
    int top = value / 1000;
    int back, right;
    struct TMD_OBJECT *tmd = (struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex = tmd->vertex, *normal = tmd->normal;
    unsigned long *primitive = tmd->primitive;
    value %= 1000;
    back = value / 100;
    value %= 100;
    right = value / 10;
    GsOUT_PACKET_P = demo_sort_lit_die_face_ft4(primitive + (top - 1) * 8, vertex, normal, GsOUT_PACKET_P, die, shift, ot, top);
    GsOUT_PACKET_P = demo_sort_lit_die_face_ft4(primitive + (right - 1) * 8, vertex, normal, GsOUT_PACKET_P, die, shift, ot, right);
    GsOUT_PACKET_P = demo_sort_lit_die_face_ft4(primitive + (back - 1) * 8, vertex, normal, GsOUT_PACKET_P, die, shift, ot, back);
    GsOUT_PACKET_P = demo_sort_lit_die_face_ft4(primitive + (6 - right) * 8, vertex, normal, GsOUT_PACKET_P, die, shift, ot, 7 - right);
}

/* Draw the textured top and flat side faces not blocked by resting neighbors. */
void draw_die_with_flat_exposed_sides(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    struct DEMO_DICE_MODEL *p = demo_dice_pool;
    int x = p[die].column, y = p[die].row;
    int value = board_squares[y][x].value;
    int top = value / 1000;
    int back, right;
    struct TMD_OBJECT *tmd = (struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex = tmd->vertex, *normal = tmd->normal;
    unsigned long *primitive = tmd->primitive, *flat = primitive + 48;
    value %= 1000;
    back = value / 100;
    value %= 100;
    right = value / 10;
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (top - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (x == player_config->width - 1 || board_squares[y][x + 1].dice == -1 || demo_dice_pool[board_squares[y][x + 1].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastF4L(flat + (right - 1) * 5, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (y == 0 || board_squares[y - 1][x].dice == -1 || demo_dice_pool[board_squares[y - 1][x].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastF4L(flat + (back - 1) * 5, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (x == 0 || board_squares[y][x - 1].dice == -1 || demo_dice_pool[board_squares[y][x - 1].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastF4L(flat + (6 - right) * 5, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
}

/* Draw the textured top and omit textured sides that touch resting neighbors. */
void draw_exposed_textured_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    struct DEMO_DICE_MODEL *p = demo_dice_pool;
    int x = p[die].column, y = p[die].row;
    int value = board_squares[y][x].value;
    int top = value / 1000;
    int back, right;
    struct TMD_OBJECT *tmd = (struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex = tmd->vertex, *normal = tmd->normal;
    unsigned long *primitive = tmd->primitive;
    value %= 1000;
    back = value / 100;
    value %= 100;
    right = value / 10;
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (top - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (x == player_config->width - 1 || board_squares[y][x + 1].dice == -1 || demo_dice_pool[board_squares[y][x + 1].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (right - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (y == 0 || board_squares[y - 1][x].dice == -1 || demo_dice_pool[board_squares[y - 1][x].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (back - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    if (x == 0 || board_squares[y][x - 1].dice == -1 || demo_dice_pool[board_squares[y][x - 1].dice].state != DIE_STATE_STANDING)
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - right) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
}

/* Use the die's stored orientation while rolling. States 1 and 4 add the bottom face, 3 adds the front, and 2 adds the bottom and left before the common face pass. */
void draw_rolling_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    struct DEMO_DICE_MODEL *p = demo_dice_pool;
    int value = p[die].orientation_code;
    int top = value / 1000;
    int back, right;
    struct TMD_OBJECT *tmd = (struct TMD_OBJECT *)object->tmd;
    SVECTOR *vertex = tmd->vertex, *normal = tmd->normal;
    unsigned long *primitive = tmd->primitive;
    value %= 1000;
    back = value / 100;
    value %= 100;
    right = value / 10;
    switch (p[die].state) {
    case DIE_STATE_ROLL_DOWN:
    case DIE_STATE_ROLL_LEFT:
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - top) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
        break;
    case DIE_STATE_ROLL_UP:
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - back) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
        break;
    case DIE_STATE_ROLL_RIGHT:
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - top) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
        GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - right) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
        break;
    }
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (top - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (right - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (back - 1) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
    GsOUT_PACKET_P = GsTMDfastTF4L(primitive + (6 - right) * 8, vertex, normal, GsOUT_PACKET_P, 1, shift, ot);
}

void draw_all_textured_die_faces(GsDOBJ2 *object, GsOT *ot, int shift, int index)
{
    struct TMD_OBJECT *tmd;
    SVECTOR *vertex, *normal;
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
    GsOUT_PACKET_P=GsTMDfastTF4L(primitive,vertex,normal,GsOUT_PACKET_P,6,shift,ot);
}

/* State 0 prepares resting faces; states -2 and -1 draw exposed faces, and states 1 through 4 draw rolling faces. Direct draws invalidate depth slot zero. */
void render_die_by_state(GsDOBJ2 *object, GsOT *ot, int shift, int die)
{
    GsLMODE=(object->attribute>>3)&3;
    GsLIGNR=(object->attribute>>5)&1;
    GsLIOFF=(object->attribute>>6)&1;
    GsNDIV=(object->attribute>>9)&7;
    GsTON=(object->attribute>>30)&1;
    switch(demo_dice_pool[die].state) {
    case DIE_STATE_STANDING:
        prepare_resting_die_faces(object,ot,shift,die);
        return;
    case DIE_STATE_FALLING: case DIE_STATE_SINKING:
        if(object->attribute&0x40000000) draw_die_with_flat_exposed_sides(object,ot,shift,die);
        else draw_exposed_textured_die_faces(object,ot,shift,die);
        break;
    case DIE_STATE_ROLL_DOWN: case DIE_STATE_ROLL_RIGHT: case DIE_STATE_ROLL_UP: case DIE_STATE_ROLL_LEFT:
        draw_rolling_die_faces(object,ot,shift,die);
        break;
    default:
        return;
    }
    demo_dice_pool[die].depth[0]=-1;
}

void draw_visible_textured_board_runs(GsDOBJ2 *object,GsOT *ot,int shift)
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
                (board_squares[y][x].dice>=0 && demo_dice_pool[board_squares[y][x].dice].state<DIE_STATE_STANDING)) run++;
            else {
                if(run>0) GsOUT_PACKET_P=GsTMDfastTF4NL(primitive+(number-run)*8,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
                run=0;
            }
        }
    }
    if(run>0) GsOUT_PACKET_P=GsTMDfastTF4NL(primitive+(number-run)*8,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
}

void draw_visible_flat_board_runs(GsDOBJ2 *object,GsOT *ot,int shift)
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
                (board_squares[y][x].dice>=0 && demo_dice_pool[board_squares[y][x].dice].state<DIE_STATE_STANDING)) run++;
            else {
                if(run>0) GsOUT_PACKET_P=GsTMDfastF4NL(primitive+(number-run)*5,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
                run=0;
            }
        }
    }
    if(run>0) GsOUT_PACKET_P=GsTMDfastF4NL(primitive+(number-run)*5,vertex,normal,GsOUT_PACKET_P,run,shift,ot);
}
