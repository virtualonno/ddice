/* Menu-transform fragment. Coalescing with the preceding definition currently changes inlining. */
#include "dd/menus.h"
#include "dd/state.h"
void animate_menu_fold_and_zoom(int selected, int time)
{
    struct MENU_MODEL *p;
    int i;
    fold_menu_faces(time);
    for (i = 0; i < 6; i++) {
        p = &menu_models[i];
        if (p->hinge == 0) {
            p->pivot.coord.t[0] = p->x - (p->x - 1400) * time / 32;
            p->pivot.coord.t[1] = p->y - p->y * time / 32;
            p->pivot.coord.t[2] = -(time * 224);
            p->rotation.vx = time * 128;
            apply_rotation_to_coordinate(&menu_models[i].rotation, &menu_models[i].coordinate);
        }
    }
}
