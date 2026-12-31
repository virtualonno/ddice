/* Older text and achievement-display snapshot; other routines remain unrecovered. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/cd.h"
#include <libetc.h>
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/font.h"
#include "dd/sound.h"
#include "dd/demo.h"

POLY_FT4 display_border, achievement_panel;

int display_achievements[15] = { 0 };

/* Picture slots 0-9 require all ten stages in their group to have status 2 or higher. Slots 10-14 use record thresholds. */
void refresh_demo_gallery_unlock_flags(void)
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

void init_demo_gallery_frame_quad(unsigned short tpage)
{
    SetPolyFT4(&achievement_panel);
    SetShadeTex(&achievement_panel, 0);
    SetSemiTrans(&achievement_panel, 1);
    achievement_panel.tpage = tpage;
    achievement_panel.clut = GetClut(0, 500);
    setRGB0(&achievement_panel, 80, 100, 120);
    setUV4(&achievement_panel, 96, 224, 247, 224, 96, 255, 247, 255);
}

void init_demo_gallery_thumbnail_quad(unsigned short tpage, int x, int y)
{
    SetPolyFT4(&display_border);
    SetShadeTex(&display_border, 0);
    SetSemiTrans(&display_border, 0);
    display_border.tpage = tpage;
    display_border.clut = GetClut(x, y);
    setRGB0(&display_border, 128, 128, 128);
}

static void demo_draw_gallery_corner_brackets(int x_arg, int y_arg, int width_arg, int height_arg,
                                       GsOT *ot)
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

static void demo_draw_rotated_gallery_tile(int x, int y, int tile_arg, int scale_arg, int shade_arg,
                                   int phase, GsOT *ot)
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
    v = row * 64;
    setUVWH(&display_border, u, v, 63, 63);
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
int check_demo_gallery_record_unlocks(int mode)
{
    if (mode == 0) {
        if ((unsigned int)display_state.records[0][0].score > 10000 && !display_achievements[10])
            show_demo_gallery_unlock_animation(10);
        if ((unsigned int)display_state.records[2][6].score > 30 && !display_achievements[11])
            show_demo_gallery_unlock_animation(11);
    } else if (mode == 1) {
        if ((unsigned int)display_state.records[1][0].score > 4210 && !display_achievements[12])
            show_demo_gallery_unlock_animation(12);
    }
    if ((unsigned int)display_state.records[2][0].score > 20 && !display_achievements[13])
        show_demo_gallery_unlock_animation(13);
    if ((unsigned int)display_state.records[2][3].score > 250 && !display_achievements[14])
        show_demo_gallery_unlock_animation(14);
}

void check_demo_gallery_stage_group_unlock(int item)
{
    item = (item - 1) / 10;
    if (!display_achievements[item]) show_demo_gallery_unlock_animation(item);
}

/* Load the unlocked picture (or the default grid image), allow dismissal from frame 61 onward, and hold the final reveal from frame 192 until dismissal or the 300-frame timeout. */
void show_demo_gallery_unlock_animation(int item)
{
    int i = 0;
    int next = 0;
    refresh_demo_gallery_unlock_flags();
    {
        unsigned short tpage = GetTPage(1, 1, 896, 256);
        SetPolyFT4(&display_border);
        SetShadeTex(&display_border, 0);
        SetSemiTrans(&display_border, 0);
        display_border.tpage = tpage;
        display_border.clut = GetClut(0, 506);
        setRGB0(&display_border, 128, 128, 128);
    }
    {
        unsigned short tpage = GetTPage(0, 0, 704, 0);
        SetPolyFT4(&achievement_panel);
        SetShadeTex(&achievement_panel, 0);
        SetSemiTrans(&achievement_panel, 1);
        achievement_panel.tpage = tpage;
        achievement_panel.clut = GetClut(0, 500);
        setRGB0(&achievement_panel, 80, 100, 120);
        setUV4(&achievement_panel, 96, 224, 247, 224, 96, 255, 247, 255);
    }
    start_demo_left_sound_voice(6, ginfo.sound_volume);
    start_demo_right_sound_voice(7, ginfo.sound_volume);
    while (1) {
        poll_demo_pads();
        if (i == 300) break;
        if (demo_player_pad_just_pressed(active_player, 96) && i >= 61) {
            play_demo_sound_effect(33);
            break;
        }
        if (i == 192) play_demo_sound_effect(24);
        {
            int buffer = GsGetActiveBuff();
            GsOT *ot;
            GsSetWorkBase(demo_packets[buffer]);
            ot = &ordering_tables[buffer];
            GsClearOt(0, 0, ot);
            draw_demo_gallery_grid(i <= 192 ? i : 192, item, ot);
            VSync(0);
            ResetGraph(1);
            GsSwapDispBuff();
            GsSortClear(0, 0, 0, ot);
            GsDrawOt(ot);
            i++;
        }
    }
    stop_demo_left_sound_voice();
    stop_demo_right_sound_voice();
    if (next) show_demo_gallery_unlock_animation(next);
}

/* Picture IDs 0-14 select the corresponding numbered gallery TIM. Any other ID, including -1, restores the default grid texture. */
static void load_demo_gallery_picture(int item)
{
    VSync(15);
    cd_mute();
    while (CdControlB(14, (unsigned char *)0x84, 0) != 1) {}
    VSync(15);
    switch (item) {
    case GALLERY_PUZZLES_1_TO_10: load_file("\\GALLERY\\0.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_11_TO_20: load_file("\\GALLERY\\1.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_21_TO_30: load_file("\\GALLERY\\2.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_31_TO_40: load_file("\\GALLERY\\3.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_41_TO_50: load_file("\\GALLERY\\4.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_51_TO_60: load_file("\\GALLERY\\5.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_61_TO_70: load_file("\\GALLERY\\6.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_71_TO_80: load_file("\\GALLERY\\7.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_81_TO_90: load_file("\\GALLERY\\8.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_PUZZLES_91_TO_100: load_file("\\GALLERY\\9.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_SCORE: load_file("\\GALLERY\\10.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_LEVEL: load_file("\\GALLERY\\11.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_TIME_LIMIT: load_file("\\GALLERY\\12.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_CHAIN: load_file("\\GALLERY\\13.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    case GALLERY_MCS: load_file("\\GALLERY\\14.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    default: load_file("\\GRID\\PSY.TIM;1", (unsigned long *)TIM_PSY_ADDR); break;
    }
    load_tim((unsigned long *)TIM_PSY_ADDR);
    cd_set_da();
    VSync(15);
    cd_play(4);
    play_demo_sound_effect(35);
}

void present_demo_gallery_frame(int frame, int item)
{
    int buffer = GsGetActiveBuff();
    GsOT *ot;
    GsSetWorkBase(demo_packets[buffer]);
    ot = &ordering_tables[buffer];
    GsClearOt(0, 0, ot);
    draw_demo_gallery_grid(frame, item, ot);
    VSync(0);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, ot);
    GsDrawOt(ot);
}

void run_demo_gallery_menu(void)
{
    short selected = 0;
    int i;
    refresh_demo_gallery_unlock_flags();
    {
        unsigned short tpage = GetTPage(1, 1, 896, 256);
        SetPolyFT4(&display_border);
        SetShadeTex(&display_border, 0);
        SetSemiTrans(&display_border, 0);
        display_border.tpage = tpage;
        display_border.clut = GetClut(0, 506);
        setRGB0(&display_border, 128, 128, 128);
    }
    {
        unsigned short tpage = GetTPage(0, 0, 704, 0);
        SetPolyFT4(&achievement_panel);
        SetShadeTex(&achievement_panel, 0);
        SetSemiTrans(&achievement_panel, 1);
        achievement_panel.tpage = tpage;
        achievement_panel.clut = GetClut(0, 500);
        setRGB0(&achievement_panel, 80, 100, 120);
        setUV4(&achievement_panel, 96, 224, 247, 224, 96, 255, 247, 255);
    }
    while (poll_demo_pads()) {
        if (demo_player_pad_just_pressed(active_player, 0x1000)) {
            play_demo_sound_effect(31);
            selected -= 5;
            if (selected < 0) selected += 15;
        } else if (demo_player_pad_just_pressed(active_player, 0x4000)) {
            play_demo_sound_effect(31);
            selected += 5;
            if (selected >= 15) selected -= 15;
        }
        if (demo_player_pad_just_pressed(active_player, 0x8000)) {
            short col;
            play_demo_sound_effect(31);
            col = selected % 5;
            if (col == 0) selected += 4;
            else selected--;
        } else if (demo_player_pad_just_pressed(active_player, 0x2000)) {
            short col;
            play_demo_sound_effect(31);
            col = selected % 5;
            if (col == 4) selected -= 4;
            else selected++;
        }
        if (disk_type != DISC_TYPE_NONE && disk_type != DISC_TYPE_AUDIO) {
            if (demo_player_pad_just_pressed(active_player, 0x20) && display_achievements[selected]) {
                play_demo_sound_effect(33);
                if (disk_type == DISC_TYPE_OTHER_CDROM) {
                    for (i = 0; i < 2; i++) present_demo_gallery_frame(-2, selected);
                    VSync(15);
                    cd_mute();
                    while (CdControlB(14, (unsigned char *)0x84, 0) != 1) {}
                    VSync(15);
                    load_file("\\GALLERY\\GALLERY.TIM;1", (unsigned long *)TIM_PSY_ADDR);
                    load_tim((unsigned long *)TIM_GALLERY_ADDR);
                }
                for (i = 0; i < 2; i++) present_demo_gallery_frame(-2, selected);
                load_demo_gallery_picture(selected);
                for (i = 0; i < 60; i++) present_demo_gallery_frame(-3, selected);
            } else if (demo_player_pad_just_released(active_player, 0x100)) {
                for (i = 0; i < 15; i++)
                    if (display_achievements[i]) break;
                if (i < 15) {
                    play_demo_sound_effect(32);
                    for (i = 0; i < 2; i++) present_demo_gallery_frame(-2, selected);
                    load_demo_gallery_picture(GALLERY_BACKGROUND);
                    for (i = 0; i < 60; i++) present_demo_gallery_frame(-3, selected);
                }
            }
        }
        if (demo_player_pad_just_pressed(active_player, 0x40)) {
            play_demo_sound_effect(34);
            return;
        }
        present_demo_gallery_frame(-1, selected);
    }
}

int draw_demo_gallery_grid(int frame, int item, GsOT *ot)
{
    int i, x, y;
    draw_scaled_palette_text(-202, -196, "\\XI GALLERY IN OPTION\\", 3072, 0, ot, 0);
    if (frame == -1) {
        draw_scaled_palette_text(-300, 196, "CHOOSE PICTURE ^   LOAD ^   EXIT", 3072, 0, ot, 5);
        draw_scaled_palette_text(20, 196, ";", 4096, 0, ot, 5);
        draw_scaled_palette_text(196, 196, "<", 4096, 0, ot, 5);
    } else if (frame == -2) {
        draw_scaled_palette_text(-120, 196, "NOW LOADING[[[[[", 3072, 0, ot, 0);
    } else if (frame == -3) {
        draw_scaled_palette_text(-120, 196, " LOAD FINISHED", 3072, 0, ot, 0);
    } else if (frame < 192 && frame % 16 < 8) {
        draw_scaled_palette_text(-120, 196, "CONGRATULATIONS@", 3072, 0, ot, 4);
    } else if (frame == 192) {
        draw_scaled_palette_text(-120, 196, "GET NEW PICTURE@", 3072, 0, ot, 4);
    }
    for (i = 0; i < 15; i++) {
        x = (i % 5) * 120 - 240;
        y = (i / 5) * 120 - 120;
        if (display_achievements[i]) {
            if (item == i) {
                if ((unsigned int)(frame - 189) < 3)
                    demo_draw_rotated_gallery_tile(x, y, i, 6144 - (192 - frame) * 32, 240, (192 - frame) * 8192, ot);
                else if (frame >= 0)
                    demo_draw_rotated_gallery_tile(x, y, i, 6144 - (192 - frame) * 32, 128, (192 - frame) * 8192, ot);
                else demo_draw_rotated_gallery_tile(x, y, i, 6144, 128, 0, ot);
            } else demo_draw_rotated_gallery_tile(x, y, i, 6144, 32, 0, ot);
        } else draw_scaled_palette_text(x, y, "?", 8192, 0, ot, i % 7);
        if (item == i) {
            if (active_player == 0) setRGB0(&achievement_panel, 160, 100, 80);
            else setRGB0(&achievement_panel, 80, 100, 200);
        } else setRGB0(&achievement_panel, 40, 50, 60);
        demo_draw_gallery_corner_brackets(x - 52, y - 52, 104, 104, ot);
    }
}
