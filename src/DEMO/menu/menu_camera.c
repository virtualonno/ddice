/* Older menu camera and lighting snapshot, in original definition order. */
#include "dd/menu_choices.h"
#include <stdlib.h>
#include <abs.h>
#include "dd/state.h"
#include "dd/menus.h"
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/sound.h"
int menu_color_frame = 0;

/* Decode the packed animation and countdown, blend the actor's mime channels and rebuild its vertices. States 7-12 pulse idle poses, 13 spins, and 17, 18, 20 and 21 hold their pose channels. */
void animate_menu_actor(int who, int action)
{
    int animation, previous;
    int remaining;
    animation = players[who].animation / 1000;
    previous = animation - 1;
    remaining = players[who].animation % 1000;
    clear_demo_player_mime_inputs(who);
    switch (animation) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        if (action == -1 && ginfo.frame % 29 < 15)
            set_mime_filter_input(who, previous, 0x1000);
        break;
    case 13:
        set_mime_filter_input(who, previous, 0x1000);
        players[who].rotation.vy += 128;
        break;
    case 17: case 18: case 20: case 21:
        set_mime_filter_input(who, previous, 0x1000);
        break;
    }
    if (action == 0) {
        if (ginfo.frame % 24 < 6) set_mime_filter_input(who, 0, 0x1666);
        else if (ginfo.frame % 24 < 12) set_mime_filter_input(who, 1, 0x1666);
        else if (ginfo.frame % 24 < 18) set_mime_filter_input(who, 2, 0x1666);
        else set_mime_filter_input(who, 3, 0x1666);
    } else {
        if (previous == 20) {
            if (ginfo.frame % 64 < 48) set_mime_filter_input(who, 18, 0x155);
        } else if (previous == 19 || previous == 16) {
            if (ginfo.frame % 96 < 64) set_mime_filter_input(who, 18, 0x155);
        } else {
            if ((ginfo.frame * 10) % 288 < 144) set_mime_filter_input(who, 15, 0x1000);
        }
        if (previous == 20) {
            if (ginfo.frame % 1000 < 80) set_mime_filter_input(who, 21, 0x1000);
        }
    }
    update_mime_blend_weights(who, ginfo.frame);
    rebuild_actor_mime_vertices(who + player_config->offset);
    if (remaining == 0 || players[who].animation < 1000)
        players[who].animation = 0;
    else players[who].animation--;
}


/* Frames the menu actor has stood still; drives its idle animations. */
int menu_idle_time = 0;

/* Coordinate and heading differences are returned by value. */
static int menu_difference(int value, int reference)
{
    return value - reference;
}

/* Walks the menu actor toward the selected mode model and plays its idle,
 * fidget and turn animations; the demo turns at random 1 in 300 frames
 * where the retail build uses 1 in 1000. */
void move_menu_actor(int who, int selected)
{
    struct MENU_MODEL *target = &menu_models[selected];
    struct PLAYER_STATE *p = &players[who];
    MATRIX *matrix = &p->coordinate.coord;
    int step = 42;
    int facing = 0, action = -1;
    int x = matrix->t[0], y = matrix->t[1];
    if (ginfo.frame < 180) menu_idle_time = 0;
    if (ABS(menu_difference(matrix->t[0], menu_models[1].x)) < step) {
        if (matrix->t[1] - step > target->y) {
            matrix->t[1] -= step;
            facing = 2048;
            action = 0;
        } else if (matrix->t[1] + step < target->y) {
            matrix->t[1] += step;
            facing = 0;
            action = 0;
        } else matrix->t[1] = target->y;
    }
    if (ABS(menu_difference(matrix->t[1], menu_models[1].y)) < step) {
        if (matrix->t[0] + step < target->x) {
            matrix->t[0] += step;
            facing = 3072;
            action = 0;
        } else if (matrix->t[0] - step > target->x) {
            matrix->t[0] -= step;
            facing = 1024;
            action = 0;
        } else matrix->t[0] = target->x;
    }
    if (action == 0) {
        if (rand() % 180 == 0) {
            set_player_animation(0, 17, 30);
            action = -1;
            if ((int)p->object.attribute >= 0) play_demo_sound_effect(57);
        }
    }
    if (p->animation / 1000 - 1 == 17 || p->animation / 1000 - 1 == 19) {
        p->coordinate.coord.t[0] = x;
        p->coordinate.coord.t[1] = y;
        animate_menu_actor(0, -1);
    } else {
        if (p->animation == 0 && action != 0 && menu_idle_time <= 1200) {
            if (rand() % 300 == 0) p->rotation.vy += 256;
            else if (rand() % 300 == 0) p->rotation.vy -= 256;
        }
        if (x == matrix->t[0] && y == matrix->t[1]) {
            if (++menu_idle_time > 960) {
                if (menu_idle_time > 3600) {
                    action = 19;
                    set_player_animation(0, action, 120);
                } else if (menu_idle_time > 1200) {
                    action = 20;
                    set_player_animation(0, action, 1);
                } else if (menu_idle_time > 1050 && menu_idle_time < 1100) {
                    set_player_animation(0, 16, 1);
                }
            } else if (ginfo.frame >= 180) {
                if (p->animation == 0 && ginfo.frame % 29 == 0) {
                    action = selected + 6;
                    if (ginfo.frame % 58 == 0) action = rand() % 6 + 6;
                    set_player_animation(0, action, 28);
                } else if (action != 0 && p->rotation.vy == 0 && ginfo.frame % 29 == 27 && rand() % 30 == 0) {
                    set_player_animation(0, 12, 32);
                }
            }
        } else menu_idle_time = 0;
        animate_menu_actor(0, action);
        if (p->rotation.vy != facing) {
            if (ABS(menu_difference(p->rotation.vy, facing)) == 4096) p->rotation.vy = 0;
            else {
                if (ABS(menu_difference(facing, p->rotation.vy)) > 2048) {
                    if (facing < p->rotation.vy) p->rotation.vy += 64;
                    else if (facing > p->rotation.vy) p->rotation.vy -= 64;
                } else {
                    if (facing < p->rotation.vy) p->rotation.vy -= 64;
                    else if (facing > p->rotation.vy) p->rotation.vy += 64;
                }
                if (p->rotation.vy < 0) p->rotation.vy += 4096;
                else if (p->rotation.vy > 4096) p->rotation.vy -= 4096;
                if (ABS(menu_difference(facing, p->rotation.vy)) > 1024) {
                    p->coordinate.coord.t[0] = x;
                    p->coordinate.coord.t[1] = y;
                }
            }
        }
    }
}

/* Advance the frame counter and sort the first menu actor directly into the caller's ordering table. */
void sort_menu_actor_direct(GsOT *ot)
{
    struct PLAYER_STATE *p;
    MATRIX light;
    VECTOR scale;
    scale.vx = 585;
    scale.vy = 585;
    scale.vz = 585;
    ginfo.frame++;
    GsSetAmbient(2048, 2048, 2048);
    p = players;
    demo_apply_rotation_to_coordinate(&p->rotation, &p->coordinate, DIE_STATE_STANDING);
    GsGetLws(p->object.coord2, &p->world, &p->screen);
    light = p->world;
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&p->screen);
    GsSortObject4(&p->object, ot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
}

/* Advance the frame counter and link the actor's buffered ordering table just beyond the scene depth limit. */
void sort_menu_actor_beyond_ot_limit(GsOT *ot, int buffer)
{
    struct PLAYER_STATE *p;
    MATRIX light;
    GsOT *subot;
    ginfo.frame++;
    GsSetAmbient(2048, 2048, 2048);
    p = players;
    subot = &players[0].tables[buffer];
    GsClearOt(0, 0, subot);
    subot->point = ot_limit + 1;
    demo_apply_rotation_to_coordinate(&p->rotation, &p->coordinate, DIE_STATE_STANDING);
    GsGetLws(p->object.coord2, &p->world, &p->screen);
    light = p->world;
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&p->screen);
    GsSortObject4(&p->object, subot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
    GsSortOt(subot, ot);
}


/* Set or clear the requested object attribute bits on all six menu faces. */
void set_menu_model_attribute_bits(unsigned long mask, int set)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (set) menu_models[i].object.attribute |= mask;
        else menu_models[i].object.attribute &= ~mask;
    }
}


/* Restore the front-facing menu camera with zero roll and no parent coordinate. */
void reset_menu_camera_view(void)
{
    resource_view.vpx = 2780;
    resource_view.vpy = 0;
    resource_view.vpz = -2000;
    resource_view.vrx = 2780;
    resource_view.vry = 0;
    resource_view.vrz = 1000;
    resource_view.vpx = 2660;
    resource_view.vpy = 0;
    resource_view.vpz = -14000;
    resource_view.vrx = 2660;
    resource_view.vry = 0;
    resource_view.vrz = 0;
    resource_view.rz = 0;
    resource_view.super = 0;
    GsSetRefView2(&resource_view);
}

void demo_advance_menu_camera_to_angled_view(void)
{
    GsRVIEW2 *view = &resource_view;
    if (view->rz > -102400) {
        view->rz -= 4096;
        view->vpx += 90;
        view->vpy += 300;
        view->vpz += 245;
        view->vrx -= 10;
        view->vry -= 15;
    } else {
        view->vpx = 4932;
        view->vpy = 7520;
        view->vpz = -10128;
        view->vrx = 2932;
        view->vry = 384;
        view->vrz = 0;
        view->rz = -102400;
    }
    GsSetRefView2(view);
}

void demo_return_menu_camera_to_front_view(void)
{
    if (resource_view.rz < 0) {
        resource_view.rz += 4096;
        resource_view.vpx -= 90;
        resource_view.vpy -= 300;
        resource_view.vpz -= 245;
        resource_view.vrx += 10;
        resource_view.vry += 15;
        GsSetRefView2(&resource_view);
    } else {
        reset_menu_camera_view();
    }
}

/* Original zero-initialized lighting phase for the menu renderer. */
int menu_light_phase = 0;

/* Snapshot the world matrix before GsGetLws updates it. */
static MATRIX saved_menu_light(const struct MENU_MODEL *model)
{
    return model->local_world;
}

/* Advance the selection color cycle and sort the moving actor and six faces, highlighting only the selected face. */
void sort_menu_scene_with_cycling_highlight(short selected, GsOT *ot, int buffer)
{
    MATRIX light;
    VECTOR scale;
    int r = 2048, g = 2048, b = 2048;
    int i; struct MENU_MODEL *p, *other;
    MATRIX *world_base, *screen_base;
    int hue;
    menu_color_frame++;
    hue = (menu_color_frame / 12) % 180;
    scale.vx = 0x7000;
    scale.vy = 0x7000;
    scale.vz = 0x7000;
    move_menu_actor(0, selected);
    sort_menu_actor_beyond_ot_limit(ot, buffer);
    if (hue < 15) r = 8192;
    else if (hue < 30) { r = 8192; g = 2048 + ((hue - 15) << 12) / 10; }
    else if (hue < 45) { g = r = 8192; }
    else if (hue < 60) { r = 2048 + ((60 - hue) << 12) / 10; g = 8192; }
    else if (hue < 75) g = 8192;
    else if (hue < 90) { g = 8192; b = 2048 + ((hue - 75) << 12) / 10; }
    else if (hue < 105) { b = g = 8192; }
    else if (hue < 120) { g = 2048 + ((120 - hue) << 12) / 10; b = 8192; }
    else if (hue < 135) b = 8192;
    else if (hue < 150) { b = 8192; r = 2048 + ((hue - 135) << 12) / 10; }
    else if (hue < 165) { r = b = 8192; }
    else if (hue < 180) { b = 2048 + ((180 - hue) << 12) / 10; r = 8192; }
    GsSetAmbient(2048, 2048, 2048);
    i = selected;
    p = &menu_models[i];
    light = saved_menu_light(p);
    GsSetAmbient(r, g, b);
    world_base = &menu_models[0].local_world;
    screen_base = &menu_models[0].local_screen;
    GsGetLws(p->object.coord2, &menu_models[i].local_world, &menu_models[i].local_screen);
    ScaleMatrix(&menu_models[i].local_screen, &scale);
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&menu_models[i].local_screen);
    GsSortObject4(&p->object, ot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
    for (i = 0; i < 6; i++) {
        other = &menu_models[i];
        if (i != selected) {
            light = saved_menu_light(other);
            GsSetAmbient(2048, 2048, 2048);
            GsGetLws(other->object.coord2, (MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)world_base), (MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base));
            ScaleMatrix((MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base), &scale);
            GsSetLightMatrix2(&light);
            GsSetLsMatrix((MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base));
            GsSortObject4(&other->object, ot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
        }
    }
}

void demo_draw_menu_faces_at_current_color(short selected, GsOT *ot, int buffer)
{
    MATRIX light;
    VECTOR scale;
    int r = 2048, g = 2048, b = 2048;
    int i; struct MENU_MODEL *p, *other;
    MATRIX *world_base, *screen_base;
    menu_light_phase = (menu_color_frame / 12) % 180;
    scale.vx = 0x7000;
    scale.vy = 0x7000;
    scale.vz = 0x7000;
    move_menu_actor(0, selected);
    sort_menu_actor_beyond_ot_limit(ot, buffer);
    if (menu_light_phase < 15) r = 8192;
    else if (menu_light_phase < 30) { r = 8192; g = 2048 + ((menu_light_phase - 15) << 12) / 10; }
    else if (menu_light_phase < 45) { g = r = 8192; }
    else if (menu_light_phase < 60) { r = 2048 + ((60 - menu_light_phase) << 12) / 10; g = 8192; }
    else if (menu_light_phase < 75) g = 8192;
    else if (menu_light_phase < 90) { g = 8192; b = 2048 + ((menu_light_phase - 75) << 12) / 10; }
    else if (menu_light_phase < 105) { b = g = 8192; }
    else if (menu_light_phase < 120) { g = 2048 + ((120 - menu_light_phase) << 12) / 10; b = 8192; }
    else if (menu_light_phase < 135) b = 8192;
    else if (menu_light_phase < 150) { b = 8192; r = 2048 + ((menu_light_phase - 135) << 12) / 10; }
    else if (menu_light_phase < 165) { r = b = 8192; }
    else if (menu_light_phase < 180) { b = 2048 + ((180 - menu_light_phase) << 12) / 10; r = 8192; }
    GsSetAmbient(2048, 2048, 2048);
    i = selected;
    p = &menu_models[i];
    light = saved_menu_light(p);
    GsSetAmbient(r, g, b);
    world_base = &menu_models[0].local_world;
    screen_base = &menu_models[0].local_screen;
    GsGetLws(p->object.coord2, &menu_models[i].local_world, &menu_models[i].local_screen);
    ScaleMatrix(&menu_models[i].local_screen, &scale);
    GsSetLightMatrix2(&light);
    GsSetLsMatrix(&menu_models[i].local_screen);
    GsSortObject4(&p->object, ot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
    for (i = 0; i < 6; i++) {
        other = &menu_models[i];
        if (i != selected) {
            light = saved_menu_light(other);
            GsSetAmbient(2048, 2048, 2048);
            GsGetLws(other->object.coord2, (MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)world_base), (MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base));
            ScaleMatrix((MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base), &scale);
            GsSetLightMatrix2(&light);
            GsSetLsMatrix((MATRIX *)(i * sizeof(struct MENU_MODEL) + (char *)screen_base));
            GsSortObject4(&other->object, ot, 4, (u_long *)PSX_SCRATCHPAD_ADDR);
        }
    }
}


/* Assign the face's parent and hinge: 0 anchors the root; 1, 2, 3 and 4 extend right, down, left and up. */
void set_menu_hinge(short index, short parent, short hinge)
{
    menu_models[index].parent = parent;
    menu_models[index].hinge = hinge;
}

/* Store the planar origin used when this face anchors the menu layout. */
void set_menu_origin(short index, int x, int y)
{
    menu_models[index].x = x;
    menu_models[index].y = y;
}

/* Root the strip at the selected face (0 Trial, 1 Battle, 2 Wars, 3 Puzzle, 4 Manual, 5 Option), with Manual and Option branching from Trial. */
void layout_menu_strip(short selected, short mode)
{
    switch (selected) {
    case TITLE_FACE_TRIAL:
        set_menu_origin(0, 0, 0);
        set_menu_hinge(0, 0, 0);
        set_menu_hinge(1, 0, 1);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 0, 4);
        set_menu_hinge(5, 0, 2);
        break;
    case TITLE_FACE_BATTLE:
        set_menu_origin(1, 1400, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 1, 0);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 0, 4);
        set_menu_hinge(5, 0, 2);
        break;
    case TITLE_FACE_WARS:
        set_menu_origin(2, 2800, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 3);
        set_menu_hinge(2, 2, 0);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 0, 4);
        set_menu_hinge(5, 0, 2);
        break;
    case TITLE_FACE_PUZZLE:
        set_menu_origin(3, 4200, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 3);
        set_menu_hinge(2, 3, 3);
        set_menu_hinge(3, 3, 0);
        set_menu_hinge(4, 0, 4);
        set_menu_hinge(5, 0, 2);
        break;
    case TITLE_FACE_MANUAL:
        set_menu_origin(4, 0, -1400);
        set_menu_hinge(0, 4, 2);
        set_menu_hinge(1, 0, 1);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 4, 0);
        set_menu_hinge(5, 0, 2);
        break;
    case TITLE_FACE_OPTION:
        set_menu_origin(5, 0, 1400);
        set_menu_hinge(0, 5, 4);
        set_menu_hinge(1, 0, 1);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 0, 4);
        set_menu_hinge(5, 5, 0);
        break;
    }
}

/* Root the alternating right-and-down staircase at the selected face: 0 Trial, 1 Battle, 2 Wars, 3 Puzzle, 4 Manual or 5 Option. */
void layout_menu_steps(short selected, short mode)
{
    switch (selected) {
    case TITLE_FACE_TRIAL:
        set_menu_origin(0, 0, -1400);
        set_menu_hinge(0, 0, 0);
        set_menu_hinge(1, 0, 1);
        set_menu_hinge(2, 1, 2);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 3, 2);
        set_menu_hinge(5, 4, 1);
        break;
    case TITLE_FACE_BATTLE:
        set_menu_origin(1, 1400, -1400);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 1, 0);
        set_menu_hinge(2, 1, 2);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 3, 2);
        set_menu_hinge(5, 4, 1);
        break;
    case TITLE_FACE_WARS:
        set_menu_origin(2, 1400, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 4);
        set_menu_hinge(2, 2, 0);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 3, 2);
        set_menu_hinge(5, 4, 1);
        break;
    case TITLE_FACE_PUZZLE:
        set_menu_origin(3, 2800, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 4);
        set_menu_hinge(2, 3, 3);
        set_menu_hinge(3, 3, 0);
        set_menu_hinge(4, 3, 2);
        set_menu_hinge(5, 4, 1);
        break;
    case TITLE_FACE_MANUAL:
        set_menu_origin(4, 2800, 1400);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 4);
        set_menu_hinge(2, 3, 3);
        set_menu_hinge(3, 4, 4);
        set_menu_hinge(4, 4, 0);
        set_menu_hinge(5, 4, 1);
        break;
    case TITLE_FACE_OPTION:
        set_menu_origin(5, 4200, 1400);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 4);
        set_menu_hinge(2, 3, 3);
        set_menu_hinge(3, 4, 4);
        set_menu_hinge(4, 5, 3);
        set_menu_hinge(5, 5, 0);
        break;
    }
}

/* Select the strip (mode 1), staircase (mode 2) or default cross rooted at 0 Trial, 1 Battle, 2 Wars, 3 Puzzle, 4 Manual or 5 Option. The default branches at Battle. */
void layout_menu_faces(short selected, short mode)
{
    if (mode == 1) {
        layout_menu_strip(selected, 1);
    } else if (mode == 2) {
        layout_menu_steps(selected, 2);
    } else {
    switch (selected) {
    case TITLE_FACE_TRIAL:
        set_menu_origin(0, 0, 0);
        set_menu_hinge(0, 0, 0);
        set_menu_hinge(1, 0, 1);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 1, 4);
        set_menu_hinge(5, 1, 2);
        break;
    case TITLE_FACE_BATTLE:
        set_menu_origin(1, 1400, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 1, 0);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 1, 4);
        set_menu_hinge(5, 1, 2);
        break;
    case TITLE_FACE_WARS:
        set_menu_origin(2, 2800, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 3);
        set_menu_hinge(2, 2, 0);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 1, 4);
        set_menu_hinge(5, 1, 2);
        break;
    case TITLE_FACE_PUZZLE:
        set_menu_origin(3, 4200, 0);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 2, 3);
        set_menu_hinge(2, 3, 3);
        set_menu_hinge(3, 3, 0);
        set_menu_hinge(4, 1, 4);
        set_menu_hinge(5, 1, 2);
        break;
    case TITLE_FACE_MANUAL:
        set_menu_origin(4, 1400, -1400);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 4, 2);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 4, 0);
        set_menu_hinge(5, 1, 2);
        break;
    case TITLE_FACE_OPTION:
        set_menu_origin(5, 1400, 1400);
        set_menu_hinge(0, 1, 3);
        set_menu_hinge(1, 5, 4);
        set_menu_hinge(2, 1, 1);
        set_menu_hinge(3, 2, 1);
        set_menu_hinge(4, 1, 4);
        set_menu_hinge(5, 5, 0);
        break;
    }
    }
}

/* Build the face coordinate hierarchy from the root origin and half-face hinge offsets, resetting all rotations. */
void init_menu_pivots(void)
{
    int x[5] = {0, 700, 0, -700, 0};
    int y[5] = {0, 0, 700, 0, -700};
    int i;
    for (i = 0; i < 6; i++) {
        GsInitCoordinate2(&menu_models[i].pivot, &menu_models[i].coordinate);
        if (menu_models[i].hinge == 0) {
            GsInitCoordinate2(0, &menu_models[i].pivot);
            menu_models[i].coordinate.coord.t[0] = menu_models[i].coordinate.coord.t[1] = 0;
            menu_models[i].pivot.coord.t[0] = menu_models[i].x;
            menu_models[i].pivot.coord.t[1] = menu_models[i].y;
        } else {
            GsInitCoordinate2(&menu_models[menu_models[i].parent].coordinate, &menu_models[i].pivot);
            menu_models[i].coordinate.coord.t[0] = x[menu_models[i].hinge];
            menu_models[i].pivot.coord.t[0] = x[menu_models[i].hinge];
            menu_models[i].coordinate.coord.t[1] = y[menu_models[i].hinge];
            menu_models[i].pivot.coord.t[1] = y[menu_models[i].hinge];
        }
        menu_models[i].rotation.vx = menu_models[i].rotation.vy = menu_models[i].rotation.vz =
            menu_models[i].pivot_rotation.vx = menu_models[i].pivot_rotation.vy = menu_models[i].pivot_rotation.vz = 0;
        demo_apply_rotation_to_coordinate(&menu_models[i].rotation, &menu_models[i].coordinate, DIE_STATE_STANDING);
        demo_apply_rotation_to_coordinate(&menu_models[i].pivot_rotation, &menu_models[i].pivot, DIE_STATE_STANDING);
    }
}

/* Choose the face layout and initialize its pivot hierarchy around the selected face. */
void setup_menu_faces(short selected, short mode)
{
    layout_menu_faces(selected, mode);
    init_menu_pivots();
}

/* Rotate each hinged face about its edge by 32 angle units per time step, leaving the root fixed. */
void fold_menu_faces(int time)
{
    int x[5] = {0, 0, 1, 0, -1};
    int y[5] = {0, -1, 0, 1, 0};
    struct MENU_MODEL *p;
    int i;
    for (i = 0; i < 6; i++) {
        p = &menu_models[i];
        p->pivot_rotation.vx = x[p->hinge] * (time << 5);
        p->pivot_rotation.vy = y[p->hinge] * (time << 5);
        demo_apply_rotation_to_coordinate(&menu_models[i].pivot_rotation, &menu_models[i].pivot, DIE_STATE_STANDING);
    }
}

const struct MENU_LABELS menu_labels = {
    {"TRIAL", "BATTLE", " WARS", "PUZZLE", "MANUAL", "OPTION"}
};
