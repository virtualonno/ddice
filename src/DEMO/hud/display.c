/* Older display snapshot. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/effects.h"
#include "dd/card.h"
#include "dd/demo.h"
#include "dd/state.h"
#include <libetc.h>
#include <libsnd.h>
#include <libapi.h>
#include <stdlib.h>

#include "dd/tim_slots.h"
#include "dd/cd.h"
#include <sys/types.h>
#include <memory.h>
#include <rand.h>
#include "dd/game_state.h"
#include "dd/resource.h"

void demo_project_board_cells(void)
{
    int x, y;
    long screen_tl, screen_tr, screen_bl, screen_br, p, flag;
    GsGetLs(&resource_world, &world_matrix);
    GsSetLsMatrix(&world_matrix);
    for (y = 0; y < player_config->depth; y++) {
        for (x = 0; x < player_config->width; x++) {
            struct CELL *cell = &board_squares[y][x];
            cell->depth = RotAverage4(&cell->vertices[0],
                &cell->vertices[1], &cell->vertices[2],
                &cell->vertices[3], &screen_tl, &screen_tr, &screen_bl, &screen_br, &p, &flag) / 16;
            cell->small.x0 = demo_unpack_screen_x(screen_tl);
            cell->small.y0 = demo_unpack_screen_y(screen_tl);
            cell->small.x1 = demo_unpack_screen_x(screen_tr);
            cell->small.y1 = demo_unpack_screen_y(screen_tr);
            cell->small.x2 = demo_unpack_screen_x(screen_bl);
            cell->small.y2 = demo_unpack_screen_y(screen_bl);
            cell->small.x3 = demo_unpack_screen_x(screen_br);
            cell->small.y3 = demo_unpack_screen_y(screen_br);
            cell->surface.textured.x0 = demo_unpack_screen_x(screen_tl);
            cell->surface.textured.y0 = demo_unpack_screen_y(screen_tl);
            cell->surface.textured.x1 = demo_unpack_screen_x(screen_tr);
            cell->surface.textured.y1 = demo_unpack_screen_y(screen_tr);
            cell->surface.textured.x2 = demo_unpack_screen_x(screen_bl);
            cell->surface.textured.y2 = demo_unpack_screen_y(screen_bl);
            cell->surface.textured.x3 = demo_unpack_screen_x(screen_br);
            cell->surface.textured.y3 = demo_unpack_screen_y(screen_br);
        }
    }
}

/* Colours every board cell's flat polygon for player_config->theme: grey (0 and
   other themes), one random tint (1), vertical gradients (2-5), two checkerboards
   (6, 7), a diagonal cross whose neighbours are lighter (8) and a random walk (9). */
#define CELL_DISTANCE(d) ((d) < 0 ? 0 - (d) : (d))
void demo_apply_board_theme_colors(int width, int height)
{
    int x, y;
    u_char r, g, b;
    switch (player_config->theme) {
    case 0:
        b = 160;
        g = b;
        r = b;
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    case 1:
        r = rand() % 128 - 128;
        g = rand() % 128 - 128;
        b = rand() % 128 - 128;
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    case 2:
        g = 127;
        r = g;
        b = 255;
        for (y = 0; y < height; y++) {
            int q = 50 / height;
            int v = y * q / 2;
            r += v;
            g += v;
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[height - 1 - y][x].small, r, g, b);
            }
        }
        break;
    case 3:
        g = 127;
        b = g;
        r = 255;
        for (y = 0; y < height; y++) {
            int q = 50 / height;
            int v = y * q / 2;
            b += v;
            g += v;
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[height - 1 - y][x].small, r, g, b);
            }
        }
        break;
    case 4:
        r = 127;
        b = r;
        g = 255;
        for (y = 0; y < height; y++) {
            int q = 50 / height;
            int v = y * q / 2;
            b += v;
            r += v;
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[height - 1 - y][x].small, r, g, b);
            }
        }
        break;
    case 5:
        g = 255;
        r = g;
        b = 127;
        for (y = 0; y < height; y++) {
            int q = 50 / height;
            int v = y * q / 2;
            b += v;
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[height - 1 - y][x].small, r, g, b);
            }
        }
        break;
    case 6:
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                if ((x + y) & 1) {
                    r = 255;
                    g = 200;
                    b = 200;
                } else {
                    r = 200;
                    g = 200;
                    b = 255;
                }
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    case 7:
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                if ((x + y) & 1) {
                    r = 255;
                    g = 255;
                    b = 200;
                } else {
                    r = 200;
                    g = 255;
                    b = 200;
                }
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    case 8:
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                int yy = y + 1;
                /* the diagonal x == y and the anti-diagonal width - x - 1 == y */
                if (x == y || width - x - 1 == y)
                    r = g = b = 128;
                else if (abs(x - y) == 1 || CELL_DISTANCE(-x + width - yy) == 1)
                    r = g = b = 192;
                else
                    r = g = b = 255;
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    case 9:
        b = 128;
        g = b;
        r = b;
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                r += rand() % 9 - 4;
                g += rand() % 9 - 4;
                b += rand() % 9 - 4;
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    default:
        b = 160;
        g = b;
        r = b;
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    }
}

static void demo_map_full_board_texture(int width, int height)
{
    int x, y, u, v;
    int w = 256 / width;
    int h = 256 / height;
    load_tim((unsigned long *)TIM_PSY_ADDR);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            POLY_FT4 *p = &board_squares[y][x].surface.textured;
            setRGB0(p, 128, 128, 128);
            SetShadeTex(p, 1);
            p->tpage = GetTPage(1, 0, 640, 256);
            p->clut = GetClut(0, 482);
            u = x * w;
            v = (height - y - 1) * h;
            if (u + w >= 256) u = 255 - w;
            if (v + h >= 256) v = 255 - h;
            setUVWH(&board_squares[y][x].surface.textured, u, v, w, h);
        }
    }
}

void demo_apply_board_tile_texture(int width, int height)
{
    int x, y;
    int w = 31, h = 31;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            POLY_FT4 *p = &board_squares[y][x].surface.textured;
            setRGB0(p, 128, 128, 128);
            SetShadeTex(p, 1);
            p->tpage = GetTPage(0, 0, 640, 0);
            p->clut = GetClut((player_config->theme - 9) * 16, 487);
            if ((unsigned int)player_config->theme < 14) {
                setUVWH(&board_squares[y][x].surface.textured, -64, (player_config->theme - 9) * 32, w, h);
            } else {
                setUVWH(&board_squares[y][x].surface.textured, -33, (player_config->theme - 14) * 32, w, h);
            }
        }
    }
}

void demo_apply_board_theme_texture(int width, int height)
{
    unsigned int level = player_config->theme;
    if (level > 8) {
        if (level < 19) demo_apply_board_tile_texture(width, height);
        else demo_map_full_board_texture(width, height);
    }
}

void demo_init_board_geometry_and_theme(int width, int height)
{
    int x, y, xx, zz;
    player_config->theme = (unsigned int)player_config->theme < 20 ? player_config->theme : 19;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            POLY_FT4 *textured = &board_squares[y][x].surface.textured;
            SetPolyF4(&board_squares[y][x].small);
            SetPolyFT4(textured);
            xx = x * 1060 - width * 530;
            zz = y * 1060 - height * 530;
            setVector(&board_squares[y][x].vertices[0], xx + 30, 0, zz + 1030);
            setVector(&board_squares[y][x].vertices[1], xx + 1030, 0, zz + 1030);
            setVector(&board_squares[y][x].vertices[2], xx + 30, 0, zz + 30);
            setVector(&board_squares[y][x].vertices[3], xx + 1030, 0, zz + 30);
        }
    }
    demo_apply_board_theme_colors(width, height);
    demo_apply_board_theme_texture(width, height);
}

void demo_clear_board_cell(int x, int y)
{
    board_squares[y][x].value = 0;
    board_squares[y][x].dice = -1;
}

void demo_clear_active_board_cells(void)
{
    int x, y;
    for (y = 0; y < player_config->depth; y++)
        for (x = 0; x < player_config->width; x++) demo_clear_board_cell(x, y);
}

void demo_clear_all_board_cells(void)
{
    int x, y;
    for (y = 0; y < 11; y++)
        for (x = 0; x < 11; x++) demo_clear_board_cell(x, y);
}

void demo_make_board_values_nonnegative(void)
{
    int x, y;
    for (y = 0; y < player_config->depth; y++)
        for (x = 0; x < player_config->width; x++)
            if (board_squares[y][x].value < 0) board_squares[y][x].value = -board_squares[y][x].value;
}

/* Board reset: centres the board frame, clears every cell and scatters the
 * initial dice at random free board_squares, with fixed starting board_squares per mode. */
void demo_reset_board_and_place_dice(void)
{
    int cx, cy;
    int x, y;
    int i;
    demo_init_board_geometry_and_theme(player_config->width, player_config->depth);
    GsInitCoordinate2(0, &resource_world);
    world_angles.vx = 0;
    world_angles.vy = 0;
    world_angles.vz = 0;
    resource_world.coord.t[0] = player_config->width * 530;
    resource_world.coord.t[1] = 1000;
    resource_world.coord.t[2] = player_config->depth * 530;
    demo_apply_rotation_to_coordinate(&world_angles, &resource_world, DIE_STATE_STANDING);
    GsGetLs(&resource_world, &world_matrix);
    demo_project_board_cells();
    for (cy = 0; cy < 11; cy++) {
        for (cx = 0; cx < 11; cx++) {
            board_squares[cy][cx].value = 0;
            board_squares[cy][cx].dice = -1;
        }
    }
    for (i = 0; i < player_config->initial_dice; i++) {
        x = rand() % player_config->width;
        y = rand() % player_config->depth;
        if (ginfo.mode == GAME_MODE_WARS && i < 5) {
            x = (i * (player_config->width - 1)) / 5 + 1;
            y = (i * (player_config->depth - 1)) / 10 + 1 + 3 * (i % 2);
        } else if (ginfo.mode == GAME_MODE_BATTLE && i < 2) {
            if (i == 0) {
                x = (player_config->width - 1) / 3;
                y = (player_config->depth - 1) / 3;
            }
            if (i == 1) {
                x = player_config->width - (player_config->width - 1) / 3 - 1;
                y = player_config->depth - (player_config->depth - 1) / 3 - 1;
            }
        } else if (ginfo.mode == GAME_MODE_TRIAL && i < 2) {
            if (player_config->kind == 2) {
                if (i == 0) {
                    x = (player_config->width - 1) / 3;
                    y = (player_config->depth - 1) / 3;
                    board_squares[y][x].value = 1230;
                    board_squares[y][x].dice = i;
                    demo_dice_pool[i].column = x;
                    demo_dice_pool[i].row = y;
                    continue;
                }
                if (i == 1) {
                    x = player_config->width - (player_config->width - 1) / 3 - 1;
                    y = player_config->depth - (player_config->depth - 1) / 3 - 1;
                    board_squares[y][x].value = 1230;
                    board_squares[y][x].dice = i;
                    demo_dice_pool[i].column = x;
                    demo_dice_pool[i].row = y;
                    continue;
                }
            } else if (i == 0) {
                x = (player_config->width - 1) / 2;
                y = (player_config->depth - 1) / 2;
                board_squares[y][x].value = 1230;
                board_squares[y][x].dice = i;
                demo_dice_pool[i].column = x;
                demo_dice_pool[i].row = y;
                continue;
            }
        }
        if (board_squares[y][x].value == 0) {
            board_squares[y][x].value = random_resource_orientation(0);
            board_squares[y][x].dice = i;
            demo_dice_pool[i].column = x;
            demo_dice_pool[i].row = y;
        } else
            i--;
    }
}

int cell_has_no_adjacent_dice(int x, int y)
{
    if (resource_die_orientation(x - 1, y)) return 0;
    if (resource_die_orientation(x + 1, y)) return 0;
    if (resource_die_orientation(x, y - 1)) return 0;
    if (resource_die_orientation(x, y + 1)) return 0;
    return 1;
}

int all_adjacent_board_cells_occupied(int x, int y)
{
    if (x > 0 && board_squares[y][x - 1].value == 0) return 0;
    if (x < player_config->width - 1 && board_squares[y][x + 1].value == 0) return 0;
    if (y > 0 && board_squares[y - 1][x].value == 0) return 0;
    if (y < player_config->depth - 1 && board_squares[y + 1][x].value == 0) return 0;
    return 1;
}

int demo_board_cell_die_index(int x, int y)
{
    return board_squares[y][x].dice;
}

unsigned short display_cluts[2];
POLY_FT4 die_effect_quad;
struct DEMO_DISPLAY_EFFECT display_effects[100];

void demo_init_die_display_effects(int tpage, int abr)
{
    int i;
    SetPolyFT4(&die_effect_quad);
    SetShadeTex(&die_effect_quad, 0);
    SetSemiTrans(&die_effect_quad, 1);
    die_effect_quad.tpage = tpage;
    display_cluts[DISPLAY_CLUT_NORMAL] = GetClut(0, 501);
    display_cluts[DISPLAY_CLUT_ALTERNATE] = GetClut(0, 502);
    die_effect_quad.clut = display_cluts[DISPLAY_CLUT_NORMAL];
    for (i = 0; i < 100; i++) {
        display_effects[i].countdown = 0;
        display_effects[i].delay_ticks = 0;
        display_effects[i].x = 0;
        display_effects[i].y = 0;
    }
}

static void set_effect_delay(struct DEMO_DISPLAY_EFFECT *effect, int delay)
{
    effect->delay_ticks = delay;
}

static int effect_x(struct DEMO_DISPLAY_EFFECT *effect) { return effect->x; }
static int effect_y(struct DEMO_DISPLAY_EFFECT *effect) { return effect->y; }

static void sort_die_effect_quad(int index, GsOT *ot)
{
    struct DEMO_DISPLAY_EFFECT *base = display_effects;
    struct DEMO_DISPLAY_EFFECT *effect = base + index;
    int type = effect->frame_index;
    int u = (type / 4) * 32 + 64;
    POLY_FT4 *p = &die_effect_quad;
    int v = (type % 4) * 64;
    int w = effect->half_width, h = effect->half_height;
    int x = effect_x(effect), y = effect_y(effect);
    setUVWH(p, u, v, 31, 63);
    y -= h;
    setXY4(p, x - w, y - h, x + w, y - h,
           x - w, y + h, x + w, y + h);
    p->clut = display_cluts[effect->frame_index / 4];
    shade_effect_primitive(p, effect->player, effect->shade_intensity);
    GsSortPoly(p, ot, (unsigned short)effect->depth);
}

void schedule_die_display_effect(int entity, int player)
{
    int dx = demo_dice_pool[entity].column - players[player].column;
    struct DEMO_DISPLAY_EFFECT *base = display_effects;
    struct DEMO_DISPLAY_EFFECT *effect = base + entity;
    int dy;
    unsigned short value;
    if (dx < 0) dx = -dx;
    dy = demo_dice_pool[entity].row - players[player].row;
    set_effect_delay(effect, (dx + (dy < 0 ? -dy : dy)) * 20 | 2);
    value = display_effects[entity].half_height = (unsigned int)((board_cell_hud_scale(demo_dice_pool[entity].column, demo_dice_pool[entity].row) * 192 / 5) * setup_hud_scale) >> 24;
    display_effects[entity].countdown = 80;
    display_effects[entity].shade_intensity = 64;
    display_effects[entity].frame_index = 4;
    display_effects[entity].player = player;
    display_effects[entity].half_width = value / 2;
}

void demo_update_and_draw_die_display_effects(GsOT *ot)
{
    struct DEMO_DISPLAY_EFFECT *effect;
    int i, ticks;
    update_demo_delayed_sounds();
    effect = display_effects;
    for (i = 0; i < player_config->object_count; i++, effect++) {
        ticks = effect->countdown + effect->delay_ticks;
        if (ticks > 0) {
            if (ticks <= 80) {
                if (ticks == 80) {
                    effect->depth = project_matrix_y_offset(&demo_dice_pool[i].screen, &effect->x, &effect->y, effect->delay_ticks) * 2 / 33;
                } else if (ticks > 60) {
                    effect->shade_intensity = (80 - ticks) * 6 + 8;
                    effect->frame_index = (80 - ticks) / 5;
                    sort_die_effect_quad(i, ot);
                } else if (ticks > 20) {
                    if (ticks % 6 == 0) {
                        effect->frame_index = (effect->frame_index + rand() % 2 + 1) % 4 + 4;
                        effect->shade_intensity = rand() % 8 + 128;
                    }
                    sort_die_effect_quad(i, ot);
                } else if (ticks > 0) {
                    effect->shade_intensity = ticks * 6 + 8;
                    effect->frame_index = ticks / 5;
                    sort_die_effect_quad(i, ot);
                }
            }
            effect->countdown--;
            if (ginfo.mode == GAME_MODE_WARS)
                effect->countdown--;
        }
    }
}

struct MODEL_DISPLAY die_displays[2];

VECTOR display_model_scale;
void demo_position_and_scale_player_die_display(int player)
{
    int offset, distance;
    switch (ginfo.mode) {
    case GAME_MODE_TRIAL:
        offset = 108;
        distance = 600;
        setVector(&display_model_scale, 819, 819, 819);
        break;
    case GAME_MODE_BATTLE:
        offset = 73;
        distance = 1350;
        setVector(&display_model_scale, 682, 682, 682);
        break;
    case GAME_MODE_PUZZLE:
        offset = 80;
        distance = 1100;
        setVector(&display_model_scale, 1024, 1024, 1024);
        break;
    }
    die_displays[player].coord.coord.t[0] = resource_view.vpx -
        (rcos(player_config->camera.pitch + offset) * 5000 / 4096) * rsin(player_config->camera.yaw) / 4096;
    die_displays[player].coord.coord.t[1] = resource_view.vpy -
        rsin(player_config->camera.pitch + offset) * 5000 / 4096;
    die_displays[player].coord.coord.t[2] = resource_view.vpz -
        (rcos(player_config->camera.pitch + offset) * 5000 / 4096) * rcos(player_config->camera.yaw) / 4096;
    if (player == 0 || ginfo.mode == GAME_MODE_PUZZLE) {
        die_displays[player].coord.coord.t[0] += distance * rsin(player_config->camera.yaw + 1024) / 4096;
        die_displays[player].coord.coord.t[2] += distance * rcos(player_config->camera.yaw + 1024) / 4096;
    } else {
        die_displays[player].coord.coord.t[0] -= distance * rsin(player_config->camera.yaw + 1024) / 4096;
        die_displays[player].coord.coord.t[2] -= distance * rcos(player_config->camera.yaw + 1024) / 4096;
    }
}

void demo_init_player_die_displays(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        die_displays[i].ordering[0].length = 1;
        die_displays[i].ordering[0].org = die_displays[i].tags[0];
        die_displays[i].ordering[0].point = ot_limit - 1;
        die_displays[i].ordering[1].length = 1;
        die_displays[i].ordering[1].org = die_displays[i].tags[1];
        die_displays[i].ordering[1].point = ot_limit - 1;
        demo_link_configured_die_model(&die_displays[i].object);
        die_displays[i].object.coord2 = &die_displays[i].coord;
        die_displays[i].object.attribute = 0;
        GsInitCoordinate2(WORLD, &die_displays[i].coord);
        resource_die_angles(board_squares[demo_dice_pool[i].row][demo_dice_pool[i].column].value,
                      &die_displays[i].rotate);
        demo_position_and_scale_player_die_display(i);
        demo_apply_rotation_to_coordinate(&die_displays[i].rotate, &die_displays[i].coord, demo_dice_pool[i].state);
        GsGetLws(die_displays[i].object.coord2, &die_displays[i].local, &die_displays[i].light);
    }
}

void demo_link_player_die_display_model(int player)
{
    int entity = players[player].ridden_die_index;
    if (entity >= 0)
        GsLinkObject4(TMD_DICE_OBJECTS_ADDR, &die_displays[player].object,
                      demo_dice_pool[entity].model_index);
}

/* Draws each visible player's die model into that player's own ordering
 * table and sorts it into the frame's display ordering table. */
void demo_draw_player_die_displays(int buffer)
{
    int i;
    MATRIX light;
    GsOT *ot;
    GsDOBJ2 *object;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0 && players[i].ridden_die_index >= 0) {
            int entity = players[i].ridden_die_index;
            object = &die_displays[i].object;
            GsSetAmbient(682, 682, 682);
            if (demo_dice_pool[entity].state)
                die_displays[i].rotate = demo_dice_pool[entity].rotation;
            else
                resource_die_angles(demo_dice_pool[entity].orientation_code, &die_displays[i].rotate);
            demo_apply_rotation_to_coordinate(&die_displays[i].rotate, &die_displays[i].coord, demo_dice_pool[entity].state);
            GsGetLws(object->coord2, &die_displays[i].local, &die_displays[i].light);
            light = die_displays[i].local;
            ScaleMatrix(&die_displays[i].light, &display_model_scale);
            GsSetLightMatrix2(&light);
            GsSetLsMatrix(&die_displays[i].light);
            ot = &die_displays[i].ordering[buffer];
            GsClearOt(0, 0, ot);
            draw_all_textured_die_faces(object, ot, 13, -1);
            GsSortOt(ot, &ordering_tables[buffer]);
        }
    }
}

void demo_init_graphics(int width, int height)
{
    RECT rect = {0, 0, 640, 480};
    ResetGraph(0);
    if (height == 480) {
        GsInitGraph(width, height, 5, 0, 0);
        GsDefDispBuff(0, 0, 0, 0);
    } else {
        GsInitGraph(width, height, 4, 0, 0);
        GsDefDispBuff(0, 0, 0, height);
    }
    GsInit3D();
    tims_all();
    ClearImage2(&rect, 0, 0, 0);
    SetDispMask(0);
}

static void init_frame_and_player_ordering_tables(void)
{
    int i;
    ordering_tables[0].length = 10;
    ordering_tables[0].org = ordering_tags[0];
    ordering_tables[1].length = 10;
    ordering_tables[1].org = ordering_tags[1];
    for (i = 0; i < 5; i++) {
        players[i].tables[0].length = 10;
        players[i].tables[0].org = players[i].tags[0];
        players[i].tables[0].point = 0;
        players[i].tables[1].length = 10;
        players[i].tables[1].org = players[i].tags[1];
        players[i].tables[1].point = 0;
        players[i].sort_depth = 0;
    }
}

void map_demo_model_data(void)
{
    GsMapModelingData((unsigned long *)TMD_DICE_HEADER_ADDR);
}

void demo_init_game_round(int state)
{
    ginfo.frame = player_config->mode * 3600;
    if (state != 3) ginfo.stage++;
    ginfo.level = 1;
    ginfo.active_players = player_config->player_count;
    ginfo.dice_count = player_config->initial_dice;
    ginfo.cd_volume = display_state.bgm_volume;
    ginfo.sound_volume = display_state.se_volume;
    if (ginfo.mode == GAME_MODE_TRIAL) {
        switch (player_config->kind) {
        case 0:
            ginfo.active_players = 1;
            ginfo.high = display_state.records[0][0].score;
            player_config->mode = 0;
            player_config->theme = 1;
            player_config->update_die = demo_update_trial_spawn;
            break;
        case 1:
            ginfo.active_players = 1;
            ginfo.high = display_state.records[1][0].score;
            player_config->mode = 3;
            player_config->theme = 19;
            player_config->update_die = demo_update_capped_trial_spawn;
            break;
        case 2:
            ginfo.active_players = 2;
            ginfo.high = display_state.records[0][0].score;
            player_config->mode = 0;
            player_config->theme = 19;
            player_config->update_die = demo_update_trial_spawn;
            break;
        }
        ginfo.frame = player_config->mode * 3600;
        player_config->model = 5;
        demo_init_player_die_displays();
    } else if (ginfo.mode == GAME_MODE_PUZZLE) {
        if (ginfo.stage > 0) player_config->theme = (ginfo.stage - 1) / 10 + 9;
        ginfo.active_players = 1;
    }
    demo_reset_board_and_place_dice();
    demo_init_dice();
    demo_init_players();
    if (ginfo.mode == GAME_MODE_PUZZLE) setup_demo_puzzle_stage_preview(ginfo.stage);
    demo_init_display_effects_and_audio();
    initialize_demo_ai_state();
    demo_initialize_board_wall_geometry();
    init_mime_filters();
    restore_first_mime_model_vertices();
    if (ginfo.mode == GAME_MODE_BATTLE) demo_reset_all_hud_slot_counters();
    set_demo_master_volume_and_reverb(127);
    configure_demo_serial_audio_mix(1);
    VSync(0);
}

static void init_demo_solo_preset(void)
{
    mode_configs[0].mode = 0;
    mode_configs[0].width = 7;
    mode_configs[0].depth = 7;
    mode_configs[0].player_count = 1;
    mode_configs[0].object_count = 49;
    mode_configs[0].initial_dice = 20;
    mode_configs[0].model = 5;
    mode_configs[0].mode_param = 10;
    mode_configs[0].offset = 0;
    mode_configs[0].extra_flag = 0;
    mode_configs[0].theme = 0;
    mode_configs[0].bgm_track = 6;
    mode_configs[0].alt_bgm_track = 13;
    mode_configs[0].kind = 0;
    mode_configs[0].camera.pitch = -364;
    mode_configs[0].camera.yaw = 1616;
    mode_configs[0].camera_aux = 0;
    mode_configs[0].camera.distance = 17840;
    mode_configs[0].camera.x = 3710;
    mode_configs[0].camera.y = 488;
    mode_configs[0].camera.z = 3710;
    mode_configs[0].update_die = demo_update_trial_spawn;
    mode_configs[0].update = check_demo_solo_completion;
    mode_configs[0].draw = draw_demo_solo_hud;
    mode_configs[0].draw_overlay = demo_draw_score_and_join_hud_layer;
}

static void init_demo_two_player_preset(void)
{
    mode_configs[1].mode = 5;
    mode_configs[1].width = 8;
    mode_configs[1].depth = 8;
    mode_configs[1].player_count = 2;
    mode_configs[1].object_count = 36;
    mode_configs[1].initial_dice = 20;
    mode_configs[1].model = 5;
    mode_configs[1].mode_param = 10;
    mode_configs[1].offset = 0;
    mode_configs[1].extra_flag = 0;
    mode_configs[1].theme = 19;
    mode_configs[1].bgm_track = 9;
    mode_configs[1].alt_bgm_track = 13;
    mode_configs[1].kind = 5;
    mode_configs[1].camera.pitch = -375;
    mode_configs[1].camera.yaw = 1650;
    mode_configs[1].camera_aux = 0;
    mode_configs[1].camera.distance = 18480;
    mode_configs[1].camera.x = 4240;
    mode_configs[1].camera.y = 424;
    mode_configs[1].camera.z = 4240;
    mode_configs[1].update_die = demo_update_periodic_fixed_spawn;
    mode_configs[1].update = check_demo_two_player_result;
    mode_configs[1].draw = draw_battle_hud_effects_pass;
    mode_configs[1].draw_overlay = demo_draw_clock_and_slot_hud;
}

static void init_demo_five_player_preset(void)
{
    mode_configs[2].mode = 3;
    mode_configs[2].width = 11;
    mode_configs[2].depth = 11;
    mode_configs[2].player_count = 5;
    mode_configs[2].object_count = 55;
    mode_configs[2].initial_dice = 55;
    mode_configs[2].model = 5;
    mode_configs[2].mode_param = 12;
    mode_configs[2].offset = 0;
    mode_configs[2].extra_flag = 0;
    mode_configs[2].theme = 2;
    mode_configs[2].bgm_track = 10;
    mode_configs[2].alt_bgm_track = 13;
    mode_configs[2].kind = 3;
    mode_configs[2].camera.pitch = -375;
    mode_configs[2].camera.yaw = 1752;
    mode_configs[2].camera_aux = 0;
    mode_configs[2].camera.distance = 24640;
    mode_configs[2].camera.x = 5830;
    mode_configs[2].camera.y = 349;
    mode_configs[2].camera.z = 5830;
    mode_configs[2].update_die = demo_update_alternate_spawn;
    mode_configs[2].update = check_demo_last_player_standing;
    mode_configs[2].draw = draw_hud_with_die_light_columns_and_notices;
    mode_configs[2].draw_overlay = demo_draw_player_status_and_clock_hud;
}

static void init_demo_puzzle_preset(void)
{
    mode_configs[3].mode = 0;
    mode_configs[3].width = 7;
    mode_configs[3].depth = 7;
    mode_configs[3].player_count = 2;
    mode_configs[3].object_count = 6;
    mode_configs[3].initial_dice = 6;
    mode_configs[3].model = 5;
    mode_configs[3].mode_param = 10;
    mode_configs[3].offset = 0;
    mode_configs[3].extra_flag = 0;
    mode_configs[3].theme = 9;
    mode_configs[3].bgm_track = 12;
    mode_configs[3].alt_bgm_track = 13;
    mode_configs[3].kind = 0;
    mode_configs[3].camera.pitch = -341;
    mode_configs[3].camera.yaw = 1638;
    mode_configs[3].camera_aux = 0;
    mode_configs[3].camera.distance = 13872;
    mode_configs[3].camera.x = 3710;
    mode_configs[3].camera.y = 168;
    mode_configs[3].camera.z = 3710;
    mode_configs[3].update_die = demo_noop_spawn_update;
    mode_configs[3].update = update_demo_puzzle_result;
    mode_configs[3].draw = draw_demo_light_columns_and_front_message;
    mode_configs[3].draw_overlay = demo_draw_puzzle_progress_hud;
}

void demo_init_mode_presets_and_origin(void)
{
    init_demo_solo_preset();
    init_demo_two_player_preset();
    init_demo_five_player_preset();
    init_demo_puzzle_preset();
    GsSetOrign(display_state.width, display_state.height);
}

/* Restore one mode preset: 0 solo, 1 two-player, 2 five-player, or 3 puzzle. Other indices leave all presets unchanged. */
void demo_reset_mode_preset(int mode)
{
    switch (mode) {
    case GAME_MODE_TRIAL: init_demo_solo_preset(); break;
    case GAME_MODE_BATTLE: init_demo_two_player_preset(); break;
    case GAME_MODE_WARS: init_demo_five_player_preset(); break;
    case GAME_MODE_PUZZLE: init_demo_puzzle_preset(); break;
    }
}

void demo_select_mode_and_init_scene(int mode)
{
    int i, n;
    struct PLAYER_CONFIG *config = &mode_configs[mode];
    player_config = config;
    ginfo.mode = mode;
    if (mode == 0) config->kind = 0;
    if (mode != 3) ginfo.stage = 0;
    if (mode == 1) {
        n = mode_configs[1].kind;
        players[0].cpu = 0;
        players[1].cpu = 0;
        players[0].mode_counters[0] = n / 4 + 3;
        players[1].mode_counters[0] = n % 4 + 3;
    }
    if (mode == 2) {
        if (display_state.speed < 100) display_state.speed *= 2;
    } else {
        if (display_state.speed >= 100) display_state.speed /= 2;
    }
    for (i = 0; i < 5; i++) {
        players[i].wins = 0;
        players[i].show_player_label = 0;
    }
    ginfo.cd_status = player_config->bgm_track;
    init_frame_and_player_ordering_tables();
    GsMapModelingData((unsigned long *)TMD_DICE_HEADER_ADDR);
    init_resource_view();
    init_resource_lighting();
    demo_initialize_hud_and_menu_effects();
    refresh_demo_gallery_unlock_flags();
    restore_first_mime_model_vertices();
    for (i = 0; i < 5; i++)
        init_mime_model(i + player_config->offset,
                        (unsigned long *)TMD_DICE_ADDR, (unsigned long *)VDF_CAT0_ADDR, 0,
                        (SVECTOR *)MIME_VERTEX_SCRATCH_ADDR, (SVECTOR *)MIME_VERTEX_SCRATCH_ADDR);
    GsSetOrign(display_state.width, display_state.height);
}

void init_display_state(void)
{
    int i;
    display_state.speed = 50;
    display_state.bgm_volume = 0x80;
    display_state.se_volume = 0x57;
    display_state.sound_mode = 0;
    display_state.width = 320;
    display_state.height = 240;
    display_state.screen_y = 0;
    display_state.screen_option_b = 0;
    display_state.screen_option_a = 0;
    for (i = 0; i < 10; i++) display_state.enabled[i] = 1;
    for (i = 10; i < 100; i++) display_state.enabled[i] = 0;
    clear_puzzle_progress_flags();
    initialize_demo_default_score_records();
    display_state.ready = 1;
}

void reset_display_state(void)
{
    display_state.speed = 50;
    display_state.ready = 1;
}

void demo_init_runtime(void)
{
    ResetCallback();
    SetDispMask(0);
    init_demo_sound_bank();
    cd_boot_c(128);
    start_demo_sound_with_reverb();
    {
        RECT rect = {0, 0, 640, 480};
        ResetGraph(0);
        GsInitGraph(640, 480, 5, 0, 0);
        GsDefDispBuff(0, 0, 0, 0);
        GsInit3D();
        tims_all();
        ClearImage2(&rect, 0, 0, 0);
        SetDispMask(0);
    }
    init_demo_multitap();
    init_display_state();
    init_demo_solo_preset();
    init_demo_two_player_preset();
    init_demo_five_player_preset();
    init_demo_puzzle_preset();
    GsSetOrign(display_state.width, display_state.height);
    InitHeap3((unsigned long *)HEAP3_BASE_ADDR, 0x4000);
    ginfo.cd_status = 2;
    ginfo.cd_volume = display_state.bgm_volume;
    ginfo.sound_volume = display_state.se_volume;
}
