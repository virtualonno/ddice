#include "dd/main_config.h"
void refresh_gallery_unlock_flags(void)
{
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++)
            if ((unsigned int)display_state.enabled[i * 10 + j] < 2) break;
        if (j == 10) display_achievements[i] = 1;
        else display_achievements[i] = 0;
    }
    if ((unsigned int)display_state.records[0][0].score > 10000) display_achievements[10] = 1;
    else display_achievements[10] = 0;
    if ((unsigned int)display_state.records[2][6].score > 30) display_achievements[11] = 1;
    else display_achievements[11] = 0;
    if ((unsigned int)display_state.records[1][0].score > 4210) display_achievements[12] = 1;
    else display_achievements[12] = 0;
    if ((unsigned int)display_state.records[2][0].score > 20) display_achievements[13] = 1;
    else display_achievements[13] = 0;
    if ((unsigned int)display_state.records[2][3].score > 250) display_achievements[14] = 1;
    else display_achievements[14] = 0;
}

void init_gallery_corner_bracket_quad(unsigned short tpage)
{
    SetPolyFT4(&achievement_panel);
    SetShadeTex(&achievement_panel, 0);
    SetSemiTrans(&achievement_panel, 1);
    achievement_panel.tpage = tpage;
    achievement_panel.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
    setRGB0(&achievement_panel, 80, 100, 120);
    setUV4(&achievement_panel, 96, 224, 247, 224, 96, 255, 247, 255);
}

void init_gallery_tile_quad(unsigned short tpage, int x, int y)
{
    SetPolyFT4(&display_border);
    SetShadeTex(&display_border, 0);
    SetSemiTrans(&display_border, 0);
    display_border.tpage = tpage;
    display_border.clut = GetClut(x, y);
    setRGB0(&display_border, 128, 128, 128);
}

void draw_gallery_corner_brackets(int x_arg, int y_arg, int width_arg, int height_arg, GsOT *ot)
{
    short x = x_arg;
    short y = y_arg;
    short width = width_arg;
    short height = height_arg;
    int x0 = x;
    int y0 = y;
    int vy = y0 - 3;
    int y1;
    SetSemiTrans(&achievement_panel, 1);
    setXY4(&achievement_panel, x0, vy, x0 + 30, vy, x0, y0 + 3, x0 + 30, y0 + 3);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    SetSemiTrans(&achievement_panel, 0);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    x0 = x + width - 30;
    setXY4(&achievement_panel, x0 + 30, vy, x0, vy, x0 + 30, y0 + 3, x0, y0 + 3);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    y1 = y + height;
    vy = y1 - 3;
    setXY4(&achievement_panel, x0 + 30, y1 + 3, x0, y1 + 3, x0 + 30, vy, x0, vy);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    x0 = x;
    setXY4(&achievement_panel, x0, y1 + 3, x0 + 30, y1 + 3, x0, vy, x0 + 30, vy);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    x0 = x - 3;
    setXY4(&achievement_panel, x0, y0, x0, y0 + 30, x0 + 6, y0, x0 + 6, y0 + 30);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    x0 = x + width - 3;
    setXY4(&achievement_panel, x0 + 6, y0, x0 + 6, y0 + 30, x0, y0, x0, y0 + 30);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    vy = y1 - 30;
    setXY4(&achievement_panel, x0 + 6, y1, x0 + 6, vy, x0, y1, x0, vy);
    GsSortPoly(&achievement_panel, ot, ot_limit);
    x0 = x - 3;
    setXY4(&achievement_panel, x0, y1, x0, vy, x0 + 6, y1, x0 + 6, vy);
    GsSortPoly(&achievement_panel, ot, ot_limit);
}

void draw_rotated_gallery_tile(int x, int y, int tile_arg, int scale_arg, int shade_arg, int phase, GsOT *ot)
{
    short tile = tile_arg;
    short scale = scale_arg;
    unsigned short shade = shade_arg;
    short col, row;
    int u, v;
    int angle;
    int dx, dy, s, c, sc;
    col = tile % 4;
    u = col * 64;
    row = tile / 4;
    v = row * GALLERY_TILE_HEIGHT;
    setUVWH(&display_border, u, v, 63, GALLERY_TILE_HEIGHT - 1);
    angle = phase / 360 + 512;
    s = rsin(angle);
    sc = scale;
    s = s * 45;
    dx = sc * s / 16777216;
    c = rcos(angle) * 45;
    dy = sc * c / 16777216;
    setXY4(&display_border, x - dx, y - dy, x + dy, y - dx, x - dy, y + dx, x + dx, y + dy);
    setRGB0(&display_border, shade, shade, shade);
    GsSortPoly(&display_border, ot, ot_limit);
}
/* The original non-void helper leaves its result unused. */
int check_gallery_record_unlocks(int mode)
{
    if (mode == 0) {
        if ((unsigned int)display_state.records[0][0].score > 10000 && !display_achievements[10])
            show_gallery_unlock(10);
        if ((unsigned int)display_state.records[2][6].score > 30 && !display_achievements[11])
            show_gallery_unlock(11);
    } else if (mode == 1) {
        if ((unsigned int)display_state.records[1][0].score > 4210 && !display_achievements[12])
            show_gallery_unlock(12);
    }
    if ((unsigned int)display_state.records[2][0].score > 20 && !display_achievements[13])
        show_gallery_unlock(13);
    if ((unsigned int)display_state.records[2][3].score > 250 && !display_achievements[14])
        show_gallery_unlock(14);
}

void check_gallery_stage_group_unlock(int item)
{
    item = (item - 1) / 10;
    if (!display_achievements[item]) show_gallery_unlock(item);
}

void show_gallery_unlock(int item)
{
    int frame = 0;
    int next = 0;
    int buffer;
    GsOT *ot;
    refresh_gallery_unlock_flags();
    init_gallery_tile_quad(GetTPage(1, 1, 896, 256), GALLERY_CLUT_X, GALLERY_CLUT_Y);
    init_gallery_corner_bracket_quad(GetTPage(0, 0, 704, 0));
    start_left_sound_voice(6, ginfo.sound_volume);
    start_right_sound_voice(7, ginfo.sound_volume);
    for (;;) {
        poll_game_continue();
        if (frame == 300) break;
        if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM_CANCEL) && frame > 60) {
            play_demo_sound_effect(33);
            break;
        }
        if (frame == 192) play_demo_sound_effect(24);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(&packets[buffer][0]);
        ot = &ordering_tables[buffer];
        GsClearOt(0, 0, ot);
        draw_gallery_grid_and_captions(frame <= 192 ? frame : 192, item, ot);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        frame++;
        GsSortClear(0, 0, 0, ot);
        GsDrawOt(ot);
    }
    stop_left_sound_voice();
    stop_right_sound_voice();
    if (next) show_gallery_unlock(next);
}
