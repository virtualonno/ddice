/* Menu 3D model and texture setup. */
#include "dd/menus.h"
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/demo.h"


struct MENU_MODEL menu_models[6];

void load_menu_tim(void)
{
    load_tim((u_long *)TIM_MENU_ADDR);
}

void link_menu_models(void)
{
    int i = 0, offset;
    GsDOBJ2 *p;
    struct MENU_MODEL *models = menu_models;
    GsCOORDINATE2 *coordinate = &models[0].coordinate;
    for (offset = 0; i < 6; i++, offset += sizeof(struct MENU_MODEL)) {
        GsMapModelingData((u_long *)TMD_MENU_HEADER_ADDR);
        p = (GsDOBJ2 *)(offset + (u_long)models);
        GsLinkObject4(TMD_MENU_OBJECTS_ADDR, p, i);
        p->coord2 = coordinate;
        coordinate = (GsCOORDINATE2 *)((char *)coordinate + sizeof(struct MENU_MODEL));
    }
}

void init_menu_selection_actor(int selected)
{
    struct PLAYER_STATE *p;
    demo_select_mode_and_init_scene(0);
    demo_init_game_round(0);
    p = players;
    GsInitCoordinate2(0, &p->coordinate);
    p->coordinate.coord.t[0] = 0;
    p->coordinate.coord.t[1] = 0;
    p->coordinate.coord.t[2] = 0;
    p->object.attribute = 0;
    ginfo.frame = 0;
    ginfo.active_players = 1;
    p->rotation.vx += 1024;
}

void position_menu_actor_at_selection(short selected)
{
    if (selected < 4) {
        players[0].coordinate.coord.t[0] = selected * 1400;
        players[0].coordinate.coord.t[1] = 0;
    } else if (selected == 4) {
        players[0].coordinate.coord.t[0] = 1400;
        players[0].coordinate.coord.t[1] = -1400;
    } else if (selected == 5) {
        players[0].coordinate.coord.t[0] = 1400;
        players[0].coordinate.coord.t[1] = 1400;
    }
}
