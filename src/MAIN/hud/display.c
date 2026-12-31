/* Board projection, cell colors, display effects and mode setup. */
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/effects.h"
#include "dd/card.h"
#include "dd/demo.h"
#include "dd/main_config.h"
#include "dd/cd.h"
#include <libetc.h>
#include <libsnd.h>
#include <string.h>
#include <stdlib.h>
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/resource.h"

/* Return success without changing any die state. */
int noop_die_update(int unused)
{
    return 1;
}

/* Project active board cells into flat and textured screen quads, storing the scaled average depth for each cell. */
void project_board_cells(void)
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
            cell->small.x0 = unpack_screen_x(screen_tl);
            cell->small.y0 = unpack_screen_y(screen_tl);
            cell->small.x1 = unpack_screen_x(screen_tr);
            cell->small.y1 = unpack_screen_y(screen_tr);
            cell->small.x2 = unpack_screen_x(screen_bl);
            cell->small.y2 = unpack_screen_y(screen_bl);
            cell->small.x3 = unpack_screen_x(screen_br);
            cell->small.y3 = unpack_screen_y(screen_br);
            cell->surface.textured.x0 = unpack_screen_x(screen_tl);
            cell->surface.textured.y0 = unpack_screen_y(screen_tl);
            cell->surface.textured.x1 = unpack_screen_x(screen_tr);
            cell->surface.textured.y1 = unpack_screen_y(screen_tr);
            cell->surface.textured.x2 = unpack_screen_x(screen_bl);
            cell->surface.textured.y2 = unpack_screen_y(screen_bl);
            cell->surface.textured.x3 = unpack_screen_x(screen_br);
            cell->surface.textured.y3 = unpack_screen_y(screen_br);
        }
    }
}

/* Set the flat board quads to a uniform RGB color without changing their textured counterparts. */
void set_uniform_board_color(int width, int height, CVECTOR *color)
{
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            setRGB0(&board_squares[y][x].small, color->r, color->g, color->b);
        }
    }
}

/* Flat themes: 0 gray, 1 random solid, 2-5 blue/red/green/yellow gradients, 6 red-blue checks, 7 yellow-green checks, 8 shaded diagonals, 9 random color walk. Other themes use a random solid color. */
void apply_board_theme_colors(int width, int height)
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
                else if (((x - y) < 0 ? 0 - (x - y) : (x - y)) == 1 || ((-x + width - yy) < 0 ? 0 - (-x + width - yy) : (-x + width - yy)) == 1)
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
        r = rand() % 128 - 128;
        g = rand() % 128 - 128;
        b = rand() % 128 - 128;
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                setRGB0(&board_squares[y][x].small, r, g, b);
            }
        }
        break;
    }
}

/* Load one TIM and distribute its texture coordinates across the board, reversing the row order. */
void load_full_board_texture(int width, int height)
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
            p->clut = GetClut(DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 504 : 482);
            u = x * w;
            v = (height - y - 1) * h;
            if (u + w >= 256) u = 255 - w;
            if (v + h >= 256) v = 255 - h;
            setUVWH(&board_squares[y][x].surface.textured, u, v, w, h);
        }
    }
}

/* Assign every cell the same tile and palette selected by the active board theme. */
void apply_board_tile_texture(int width, int height)
{
    int x, y;
    int w = 31, h = 31;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            POLY_FT4 *p = &board_squares[y][x].surface.textured;
            setRGB0(p, 128, 128, 128);
            SetShadeTex(p, 1);
            p->tpage = GetTPage(0, 0, 640, 0);
            p->clut = DD_VIDEO_PAL ? GetClut(640, player_config->theme + 171) :
                GetClut((player_config->theme - 9) * 16, 487);
            if ((unsigned int)player_config->theme < 14) {
                setUVWH(&board_squares[y][x].surface.textured, -64, (player_config->theme - 9) * 32, w, h);
            } else {
                setUVWH(&board_squares[y][x].surface.textured, -33, (player_config->theme - 14) * 32, w, h);
            }
        }
    }
}

/* Themes 0-8 need no texture setup; 9-18 repeat a tile and higher themes map one image across the board. */
void apply_board_theme_texture(int width, int height)
{
    unsigned int level = player_config->theme;
    if (level > 8) {
        if (level < 19) apply_board_tile_texture(width, height);
        else load_full_board_texture(width, height);
    }
}

void init_board_geometry_and_theme(int width, int height)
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
    apply_board_theme_colors(width, height);
    apply_board_theme_texture(width, height);
}

/* Mark a cell empty by clearing its value and setting its die index to -1. */
void clear_board_cell(int x, int y)
{
    board_squares[y][x].value = 0;
    board_squares[y][x].dice = -1;
}

/* Clear occupancy only within the configured board width and depth. */
void clear_active_board_cells(void)
{
    int x, y;
    for (y = 0; y < player_config->depth; y++)
        for (x = 0; x < player_config->width; x++) clear_board_cell(x, y);
}

void demo_clear_all_board_cells(void)
{
    int x, y;
    for (y = 0; y < 11; y++)
        for (x = 0; x < 11; x++) clear_board_cell(x, y);
}

/* Remove negative signs from active cell values without changing die indices. */
void normalize_board_cell_values(void)
{
    int x, y;
    for (y = 0; y < player_config->depth; y++)
        for (x = 0; x < player_config->width; x++)
            if (board_squares[y][x].value < 0) board_squares[y][x].value = -board_squares[y][x].value;
}

/* Sets up the board for a round: centres the board coordinate, clears every cell and scatters the
   initial dice on empty board_squares.  Mode 2 places its first five dice on a fixed pattern, mode 1 its two
   on opposite thirds; in mode 0 the first dice start on fixed board_squares (two for kind 2, else one in the
   centre). */
void init_round_board(void)
{
    int cx, cy;
    int x, y;
    int i;
    init_board_geometry_and_theme(player_config->width, player_config->depth);
    GsInitCoordinate2(0, &resource_world);
    world_angles.vx = 0;
    world_angles.vy = 0;
    world_angles.vz = 0;
    resource_world.coord.t[0] = player_config->width * 530;
    resource_world.coord.t[1] = 1000;
    resource_world.coord.t[2] = player_config->depth * 530;
    apply_rotation_to_coordinate(&world_angles, &resource_world);
    GsGetLs(&resource_world, &world_matrix);
    project_board_cells();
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
            y = (i * (player_config->depth - 1)) / 10 + 1 + (i % 2) * 3;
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
                    dice_pool[i].column = x;
                    dice_pool[i].row = y;
                    continue;
                }
                if (i == 1) {
                    x = player_config->width - (player_config->width - 1) / 3 - 1;
                    y = player_config->depth - (player_config->depth - 1) / 3 - 1;
                    board_squares[y][x].value = 1230;
                    board_squares[y][x].dice = i;
                    dice_pool[i].column = x;
                    dice_pool[i].row = y;
                    continue;
                }
            } else if (i == 0) {
                x = (player_config->width - 1) / 2;
                y = (player_config->depth - 1) / 2;
                board_squares[y][x].value = 1230;
                board_squares[y][x].dice = i;
                dice_pool[i].column = x;
                dice_pool[i].row = y;
                continue;
            }
        }
        if (board_squares[y][x].value == 0) {
            board_squares[y][x].value = random_resource_orientation(0);
            board_squares[y][x].dice = i;
            dice_pool[i].column = x;
            dice_pool[i].row = y;
        } else
            i--;
    }
}

/* Return true when none of the four cardinal neighbors reports a die orientation. */
int has_no_adjacent_dice(int x, int y)
{
    if (resource_die_orientation(x - 1, y)) return 0;
    if (resource_die_orientation(x + 1, y)) return 0;
    if (resource_die_orientation(x, y - 1)) return 0;
    if (resource_die_orientation(x, y + 1)) return 0;
    return 1;
}

/* Return true when every cardinal neighbor inside the board is occupied. */
int has_no_empty_board_neighbors(int x, int y)
{
    if (x > 0 && board_squares[y][x - 1].value == 0) return 0;
    if (x < player_config->width - 1 && board_squares[y][x + 1].value == 0) return 0;
    if (y > 0 && board_squares[y - 1][x].value == 0) return 0;
    if (y < player_config->depth - 1 && board_squares[y + 1][x].value == 0) return 0;
    return 1;
}

/* Return the cell's die index, or -1 for an empty cell. */
int board_cell_die_index(int x, int y)
{
    return board_squares[y][x].dice;
}

unsigned short display_cluts[2];
static POLY_FT4 display_effect_quads[100];
static struct DISPLAY_EFFECT display_effects[100];

void init_die_clear_effects(int tpage, int abr)
{
    int i;
    display_cluts[DISPLAY_CLUT_NORMAL] = GetClut(DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 510 : 501);
    display_cluts[DISPLAY_CLUT_ALTERNATE] = GetClut(DD_VIDEO_PAL ? 768 : 0, DD_VIDEO_PAL ? 511 : 502);
    for (i = 0; i < 100; i++) {
        SetPolyFT4(&display_effect_quads[i]);
        SetShadeTex(&display_effect_quads[i], 0);
        SetSemiTrans(&display_effect_quads[i], 1);
        display_effect_quads[i].tpage = tpage;
        display_effect_quads[i].clut = display_cluts[DISPLAY_CLUT_NORMAL];
    }
    for (i = 0; i < 100; i++) {
        display_effects[i].countdown = 0;
        display_effects[i].delay_ticks = 0;
        display_effects[i].x = 0;
        display_effects[i].y = 0;
    }
}
static struct MODEL_DISPLAY model_displays[2];
static VECTOR display_model_scale;

/* Store the delay added to the die-clear animation countdown. */
static void set_effect_delay(struct DISPLAY_EFFECT *effect, int delay)
{
    effect->delay_ticks = delay;
}

/* Delay the clear animation according to the die's Manhattan distance from the player and size it to the projected cell. */
void schedule_die_clear_effect(int entity, int player)
{
    int dx = dice_pool[entity].column - players[player].column;
    struct DISPLAY_EFFECT *base = display_effects;
    struct DISPLAY_EFFECT *effect = base + entity;
    int dy;
    short value;
    if (dx < 0) dx = -dx;
    dy = dice_pool[entity].row - players[player].row;
    set_effect_delay(effect, (dx + (dy < 0 ? -dy : dy)) * 24 | 2);
    value = display_effects[entity].half_height = (unsigned int)((board_cell_effect_scale(dice_pool[entity].column, dice_pool[entity].row) * 192 / 5) * setup_hud_scale) >> 24;
    display_effects[entity].countdown = 48;
    display_effects[entity].shade_intensity = 64;
    display_effects[entity].frame_index = 4;
    display_effects[entity].player = player;

    display_effects[entity].half_width = value / 2;
}

static int effect_x(struct DISPLAY_EFFECT *effect) { return effect->x; }
static int effect_y(struct DISPLAY_EFFECT *effect) { return effect->y; }

/* The effect pass has an unused non-void result. */
int update_and_draw_die_clear_effects(GsOT *ot)
{
    struct DISPLAY_EFFECT *effect;
    int i, changed = 0, ticks;
    update_delayed_sounds();
    effect = display_effects;
    for (i = 0; i < player_config->object_count; i++, effect++) {
        ticks = effect->countdown + effect->delay_ticks;
        effect->draw_ticks = ticks;
        if (ticks > 0) {
            if (ticks <= 48) {
                if (ticks == 48) {
                    effect->depth = project_matrix_y_offset(&dice_pool[i].screen,
                        &effect->x, &effect->y, effect->delay_ticks) * 2 / 33;
                } else if (ticks > 36) {
                    effect->shade_intensity = (48 - ticks) * 10 + 8;
                    effect->frame_index = (48 - ticks) / 3;
                    update_die_clear_effect_quad(i);
                    changed = 1;
                } else if (ticks > 12) {
                    if (ticks % 6 == 0) {
                        effect->frame_index = (effect->frame_index + rand() % 2 + 1) % 4 + 4;
                        effect->shade_intensity = rand() % 8 + 128;
                    }
                    update_die_clear_effect_quad(i);
                    changed = 1;
                } else if (ticks > 0) {
                    effect->shade_intensity = ticks * 10 + 8;
                    effect->frame_index = ticks / 3;
                    update_die_clear_effect_quad(i);
                    changed = 1;
                }
            }
            effect->countdown--;
            if (ginfo.mode == GAME_MODE_WARS) effect->countdown--;
        }
    }
    if (changed) {
        effect = display_effects;
        for (i = 0; i < player_config->object_count; i++, effect++) {
            if (effect->draw_ticks > 0 && effect->draw_ticks < 48 && dice_pool[i].state == DIE_STATE_SINKING)
                GsSortPoly(&display_effect_quads[i], ot, effect->depth);
        }
    }
}

/* Anchor the animation quad above the projected die position and select its frame, palette and player tint. */
void update_die_clear_effect_quad(int index)
{
    struct DISPLAY_EFFECT *base = display_effects;
    struct DISPLAY_EFFECT *effect = base + index;
    int type = effect->frame_index;
    int u = (type / 4) * 32 + 64;
    POLY_FT4 *quads = display_effect_quads;
    POLY_FT4 *p = quads + index;
    int v = (type % 4) * 64;
    int w = effect->half_width, h = effect->half_height;
    int x = effect_x(effect), y = effect_y(effect);
    setUVWH(p, u, v, 31, 63);
    y -= h;
    setXY4(p, x - w, y - h, x + w, y - h,
           x - w, y + h, x + w, y + h);
    p->clut = display_cluts[effect->frame_index / 4];
    shade_effect_primitive(p, effect->player, effect->shade_intensity);
}

void position_and_scale_player_die_display(int player)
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
    model_displays[player].coord.coord.t[0] = resource_view.vpx -
        (rcos(player_config->camera.pitch + offset) * 5000 / 4096) * rsin(player_config->camera.yaw) / 4096;
    model_displays[player].coord.coord.t[1] = resource_view.vpy -
        rsin(player_config->camera.pitch + offset) * 5000 / 4096;
    model_displays[player].coord.coord.t[2] = resource_view.vpz -
        (rcos(player_config->camera.pitch + offset) * 5000 / 4096) * rcos(player_config->camera.yaw) / 4096;
    if (player == 0 || ginfo.mode == GAME_MODE_PUZZLE) {
        model_displays[player].coord.coord.t[0] += distance * rsin(player_config->camera.yaw + 1024) / 4096;
        model_displays[player].coord.coord.t[2] += distance * rcos(player_config->camera.yaw + 1024) / 4096;
    } else {
        model_displays[player].coord.coord.t[0] -= distance * rsin(player_config->camera.yaw + 1024) / 4096;
        model_displays[player].coord.coord.t[2] -= distance * rcos(player_config->camera.yaw + 1024) / 4096;
    }
}

void init_player_die_displays(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        model_displays[i].ordering[0].length = 1;
        model_displays[i].ordering[0].org = model_displays[i].tags[0];
        model_displays[i].ordering[0].point = ot_limit - 1;
        model_displays[i].ordering[1].length = 1;
        model_displays[i].ordering[1].org = model_displays[i].tags[1];
        model_displays[i].ordering[1].point = ot_limit - 1;
        link_configured_die_model(&model_displays[i].object);
        model_displays[i].object.coord2 = &model_displays[i].coord;
        model_displays[i].object.attribute = 0;
        GsInitCoordinate2(WORLD, &model_displays[i].coord);
        resource_die_angles(board_squares[dice_pool[i].row][dice_pool[i].column].value,
                      &model_displays[i].rotate);
        position_and_scale_player_die_display(i);
        demo_apply_rotation_to_coordinate(&model_displays[i].rotate, &model_displays[i].coord, dice_pool[i].state);
        GsGetLws(model_displays[i].object.coord2, &model_displays[i].local, &model_displays[i].light);
    }
}

void link_player_die_display_model(int player)
{
    int entity = players[player].ridden_die_index;
    if (entity >= 0)
        GsLinkObject4(TMD_DICE_OBJECTS_ADDR, &model_displays[player].object,
                      dice_pool[entity].model_index);
}

void draw_player_die_displays(int buffer)
{
    int i;
    MATRIX light;
    GsOT *ot;
    GsSetAmbient(682, 682, 682);
    ot = &model_displays[0].ordering[buffer];
    GsClearOt(0, 0, ot);
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0 && players[i].ridden_die_index >= 0) {
            struct DICE_MODEL *entity = &dice_pool[players[i].ridden_die_index];
            model_displays[i].rotate = entity->rotation;
            demo_apply_rotation_to_coordinate(&model_displays[i].rotate, &model_displays[i].coord, entity->state);
            GsGetLs(model_displays[i].object.coord2, &model_displays[i].light);
            light = entity->world;
            ScaleMatrix(&model_displays[i].light, &display_model_scale);
            GsSetLightMatrix2(&light);
            GsSetLsMatrix(&model_displays[i].light);
            draw_full_die_model(&model_displays[i].object, ot, 13, -1);
        }
    }
    GsSortOt(ot, &ordering_tables[buffer]);
}

#if DD_VIDEO_PAL
#define DD_PAL_DECL_CLIP() RECT clip = {0, 2, 640, 509}
#define DD_PAL_APPLY_CLIP() \
    GsDISPENV.screen.x = 0; \
    GsDISPENV.screen.y = 24; \
    GsDISPENV.screen.w = 0; \
    GsDISPENV.screen.h = 255; \
    GsSetClip2D(&clip)
#else
#define DD_PAL_DECL_CLIP() typedef int dd_no_pal_clip_t
#define DD_PAL_APPLY_CLIP() ((void)0)
#endif

/* Configure the display buffers, initialize 3D graphics and load textures while leaving display output disabled. */
void init_display_graphics(int width, int height)
{
    RECT rect = {0, 0, 640, DISPLAY_LINES};
    DD_PAL_DECL_CLIP();
    ResetGraph(0);
    if (height == DISPLAY_LINES) {
        GsInitGraph(width, height, 5, 0, 0);
        DD_PAL_APPLY_CLIP();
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

/* Bind both frame ordering tables and the double-buffered ordering tables for all five player slots. */
void init_display_ordering_tables(void)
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

/* Map the display model data for use by the graphics library. */
void map_display_model_data(void)
{
    GsMapModelingData((unsigned long *)TMD_DICE_HEADER_ADDR);
}

void demo_init_game_round(int state)
{
    ginfo.frame = player_config->mode * (60 * VIDEO_HZ);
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
            player_config->initial_dice = 20;
            ginfo.dice_count = 20;
            player_config->theme = 1;
            player_config->update_die = update_trial_die_spawn_and_warning_music;
            break;
        case 1:
            ginfo.active_players = 1;
            ginfo.high = display_state.records[1][0].score;
            player_config->mode = 3;
            player_config->initial_dice = 23;
            ginfo.dice_count = 23;
            player_config->theme = 19;
            player_config->update_die = update_trial_die_spawn_with_forty_die_limit;
            break;
        case 2:
            ginfo.active_players = 2;
            ginfo.high = display_state.records[0][0].score;
            player_config->mode = 0;
            player_config->initial_dice = 20;
            ginfo.dice_count = 20;
            player_config->theme = rand() % 18 + 1;
            player_config->update_die = update_trial_die_spawn_and_warning_music;
            break;
        }
        ginfo.frame = player_config->mode * (60 * VIDEO_HZ);
        player_config->model = 5;
        init_player_die_displays();
    } else if (ginfo.mode == GAME_MODE_PUZZLE) {
        if (ginfo.stage > 0) player_config->theme = (ginfo.stage - 1) / 10 + 9;
        ginfo.active_players = 1;
    }
    init_round_board();
    initialize_round_dice_pool();
    initialize_round_players();
    if (ginfo.mode == GAME_MODE_PUZZLE) initialize_puzzle_stage(ginfo.stage);
    init_gameplay_hud_effects_and_audio();
    initialize_board_ai();
    initialize_board_wall_geometry();
    init_mime_filters();
    restore_first_mime_model_vertices();
    if (ginfo.mode == GAME_MODE_BATTLE) reset_all_hud_slot_counters();
    set_master_volume_and_reverb(127);
    configure_serial_audio_input(1);
    VSync(0);
}

/* Configure the seven-by-seven trial board, initial dice, camera and mode callbacks. */
void init_trial_mode_preset(void)
{
    mode_configs[0].mode = 0;
    mode_configs[0].width = 7;
    mode_configs[0].depth = 7;
    mode_configs[0].player_count = DD_PAL_ATTRACT ? 1 : 2;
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
    mode_configs[0].update_die = update_trial_die_spawn_and_warning_music;
    mode_configs[0].update = check_trial_stage_completion;
    mode_configs[0].draw = draw_score_hud_pass;
    mode_configs[0].draw_overlay = draw_score_and_join_hud_layer;
}

/* Configure the two-player battle preset with an eight-by-eight board and twenty initial dice. */
void init_battle_mode_preset(void)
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
    mode_configs[1].update_die = update_fixed_interval_die_spawn;
    mode_configs[1].update = determine_two_player_round_result;
    mode_configs[1].draw = draw_battle_hud_effects_pass;
    mode_configs[1].draw_overlay = draw_clock_and_slot_hud;
}

/* Configure the five-player preset with an eleven-by-eleven board and fifty-five initial dice. */
void init_five_player_mode_preset(void)
{
    mode_configs[2].mode = 5;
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
    mode_configs[2].update_die = update_multiplayer_interior_die_spawn;
    mode_configs[2].update = check_last_surviving_player;
    mode_configs[2].draw = draw_puzzle_hud_pass;
    mode_configs[2].draw_overlay = draw_player_status_and_clock_hud;
}

/* Configure preset 3 for two players and six initial dice on a seven-by-seven board, including its camera and rendering callbacks. */
void init_mode_three_preset(void)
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
    mode_configs[3].update_die = noop_die_update;
    mode_configs[3].update = check_round_end_and_update_player_audio;
    mode_configs[3].draw = draw_minimal_hud_pass;
    mode_configs[3].draw_overlay = draw_puzzle_progress_hud;
}

/* Restore all four mode presets and set the graphics origin from the current display dimensions. */
void init_all_mode_presets(void)
{
    init_trial_mode_preset();
    init_battle_mode_preset();
    init_five_player_mode_preset();
    init_mode_three_preset();
    GsSetOrign(display_state.width, display_state.height);
}

/* Reset only the selected preset: 0 uses the standard setup, 1 the paired-player setup, 2 the five-die pattern, and 3 the six-die setup. Other indices have no effect. */
void reset_mode_preset(int mode)
{
    switch (mode) {
    case GAME_MODE_TRIAL: init_trial_mode_preset(); break;
    case GAME_MODE_BATTLE: init_battle_mode_preset(); break;
    case GAME_MODE_WARS: init_five_player_mode_preset(); break;
    case GAME_MODE_PUZZLE: init_mode_three_preset(); break;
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
        if (display_state.speed < 2 * SPEED_MIN) display_state.speed *= 2;
    } else {
        if (display_state.speed >= 2 * SPEED_MIN) display_state.speed /= 2;
    }
    for (i = 0; i < 5; i++) {
        players[i].wins = 0;
        players[i].show_player_label = 0;
    }
    ginfo.cd_status = player_config->bgm_track;
    init_display_ordering_tables();
    GsMapModelingData((unsigned long *)TMD_DICE_HEADER_ADDR);
    init_resource_view();
    init_resource_lighting();
    initialize_hud_and_menu_effects();
    refresh_gallery_unlock_flags();
    restore_first_mime_model_vertices();
    for (i = 0; i < 5; i++)
        init_mime_model(i + player_config->offset,
                        (unsigned long *)TMD_DICE_ADDR, (unsigned long *)VDF_CAT0_ADDR, 0,
                        (SVECTOR *)MIME_VERTEX_SCRATCH_ADDR, (SVECTOR *)MIME_VERTEX_SCRATCH_ADDR);
    GsSetOrign(display_state.width, display_state.height);
}

/* Set display and audio defaults, enable the first ten entries and initialize puzzle progress and score records. */
void init_display_state(void)
{
    int i;
    display_state.speed = SPEED_DEFAULT;
    display_state.bgm_volume = 0x80;
    display_state.se_volume = 0x57;
    display_state.sound_mode = 0;
    display_state.width = 320;
    display_state.height = 240;
    display_state.screen_y = SCREEN_Y_DEFAULT;
    display_state.screen_option_b = 0;
    display_state.screen_option_a = 0;
    for (i = 0; i < 10; i++) display_state.enabled[i] = 1;
    for (i = 10; i < 100; i++) display_state.enabled[i] = 0;
    clear_puzzle_progress_flags();
    init_default_score_records();
    display_state.ready = 1;
}

/* Restore minimum speed and mark the display state ready without resetting other settings. */
void reset_display_state(void)
{
    display_state.speed = SPEED_MIN;
    display_state.ready = 1;
}

/* Initialize platform services, graphics resources, game defaults and heap while keeping display output disabled. */
void init_game_systems(void)
{
    ResetCallback();
    SetDispMask(0);
    init_sound_system();
    cd_boot_c(128);
    start_sound_with_reverb();
    {
        RECT rect = {0, 0, 640, DISPLAY_LINES};
        DD_PAL_DECL_CLIP();
        ResetGraph(0);
        GsInitGraph(640, DISPLAY_LINES, 5, 0, 0);
        DD_PAL_APPLY_CLIP();
        GsDefDispBuff(0, 0, 0, 0);
        GsInit3D();
        tims_all();
        ClearImage2(&rect, 0, 0, 0);
        SetDispMask(0);
    }
    init_multitap_input();
    if (!DD_PAL_ATTRACT) card_init(0);
    init_display_state();
    init_trial_mode_preset();
    init_battle_mode_preset();
    init_five_player_mode_preset();
    init_mode_three_preset();
    GsSetOrign(display_state.width, display_state.height);
    InitHeap3((unsigned long *)HEAP3_BASE_ADDR, 0x4000);
    if (!DD_PAL_ATTRACT) clear_manual_notice_flags();
    ginfo.cd_status = 2;
    ginfo.cd_volume = display_state.bgm_volume;
    ginfo.sound_volume = display_state.se_volume;
}
