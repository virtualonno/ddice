#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/hud.h"
#include "dd/main_config.h"
#include "dd/font.h"
/* Picture-gallery loading, frame submission, controls and rendering. */
#include "dd/cd.h"
#include <libetc.h>
#include "dd/tim_slots.h"
#include "dd/controls.h"
#include "dd/state.h"
#include "dd/player.h"
#include "dd/sound.h"

static void load_gallery_picture(int item)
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

void submit_gallery_frame(int frame, int item)
{
    int buffer = GsGetActiveBuff();
    GsOT *ot;
    GsSetWorkBase(packets[buffer]);
    ot = &ordering_tables[buffer];
    GsClearOt(0, 0, ot);
    draw_gallery_grid_and_captions(frame, item, ot);
    VSync(0);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, ot);
    GsDrawOt(ot);
}

void run_gallery_menu(void)
{
    short selected = 0;
    int i;
    refresh_gallery_unlock_flags();
    {
        unsigned short tpage = GetTPage(1, 1, 896, 256);
        SetPolyFT4(&display_border);
        SetShadeTex(&display_border, 0);
        SetSemiTrans(&display_border, 0);
        display_border.tpage = tpage;
        display_border.clut = GetClut(GALLERY_CLUT_X, GALLERY_CLUT_Y);
        setRGB0(&display_border, 128, 128, 128);
    }
    {
        unsigned short tpage = GetTPage(0, 0, 704, 0);
        SetPolyFT4(&achievement_panel);
        SetShadeTex(&achievement_panel, 0);
        SetSemiTrans(&achievement_panel, 1);
        achievement_panel.tpage = tpage;
        achievement_panel.clut = GetClut(HUD_CLUT_X, HUD_CLUT_Y);
        setRGB0(&achievement_panel, 80, 100, 120);
        setUV4(&achievement_panel, 96, 224, 247, 224, 96, 255, 247, 255);
    }
    while (poll_game_continue()) {
        if (player_pad_just_pressed(active_player, 0x1000)) {
            play_demo_sound_effect(31);
            selected -= 5;
            if (selected < 0) selected += 15;
        } else if (player_pad_just_pressed(active_player, 0x4000)) {
            play_demo_sound_effect(31);
            selected += 5;
            if (selected >= 15) selected -= 15;
        }
        if (player_pad_just_pressed(active_player, 0x8000)) {
            short col;
            play_demo_sound_effect(31);
            col = selected % 5;
            if (col == 0) selected += 4;
            else selected--;
        } else if (player_pad_just_pressed(active_player, 0x2000)) {
            short col;
            play_demo_sound_effect(31);
            col = selected % 5;
            if (col == 4) selected -= 4;
            else selected++;
        }
        if (disk_type != DISC_TYPE_NONE && disk_type != DISC_TYPE_AUDIO) {
            if (player_pad_just_pressed(active_player, DD_PAD_CONFIRM) && display_achievements[selected]) {
                play_demo_sound_effect(33);
                if (disk_type == DISC_TYPE_OTHER_CDROM) {
                    for (i = 0; i < 2; i++) submit_gallery_frame(-2, selected);
                    VSync(15);
                    cd_mute();
                    while (CdControlB(14, (unsigned char *)0x84, 0) != 1) {}
                    VSync(15);
                    load_file("\\GALLERY\\GALLERY.TIM;1", (unsigned long *)TIM_GALLERY_ADDR);
                    load_tim((unsigned long *)TIM_GALLERY_ADDR);
                }
                for (i = 0; i < 2; i++) submit_gallery_frame(-2, selected);
                load_gallery_picture(selected);
                for (i = 0; i < 60; i++) submit_gallery_frame(-3, selected);
            } else if (player_pad_just_released(active_player, 0x100)) {
                for (i = 0; i < 15; i++)
                    if (display_achievements[i]) break;
                if (i < 15) {
                    play_demo_sound_effect(32);
                    for (i = 0; i < 2; i++) submit_gallery_frame(-2, selected);
                    load_gallery_picture(GALLERY_BACKGROUND);
                    for (i = 0; i < 60; i++) submit_gallery_frame(-3, selected);
                }
            }
        }
        if (player_pad_just_pressed(active_player, DD_PAD_CANCEL)) {
            play_demo_sound_effect(34);
            return;
        }
        submit_gallery_frame(-1, selected);
    }
}

int draw_gallery_grid_and_captions(int frame, int item, GsOT *ot)
{
    int i, x, y;
    draw_scaled_text(-202, -196, GALLERY_CAPTION(4, "\\XI GALLERY IN OPTION\\"), 3072, 0, ot, 0);
    if (frame == -1) {
#if DD_HAS_MULTI_LANGUAGE
        draw_label_centered(0, 196, manual_gallery_text[5], 3072, 0, ot, 5);
        draw_label_centered(0, 232, manual_gallery_text[6], 3072, 0, ot, 5);
#else
        draw_scaled_text(-300, 196, "CHOOSE PICTURE ^   LOAD ^   EXIT", 3072, 0, ot, 5);
        draw_scaled_text(20, 196, ";", 4096, 0, ot, 5);
        draw_scaled_text(196, 196, "<", 4096, 0, ot, 5);
#endif
    } else if (frame == -2) {
        draw_scaled_text(-120, 196, GALLERY_CAPTION(7, "NOW LOADING[[[[["), 3072, 0, ot, 0);
    } else if (frame == -3) {
        draw_scaled_text(-120, 196, GALLERY_CAPTION(8, " LOAD FINISHED"), 3072, 0, ot, 0);
    } else if (frame < 192 && frame % 16 < 8) {
        draw_scaled_text(-120, 196, GALLERY_CAPTION(9, "CONGRATULATIONS@"), 3072, 0, ot, 4);
    } else if (frame == 192) {
        draw_scaled_text(-120, 196, GALLERY_CAPTION(10, "GET NEW PICTURE@"), 3072, 0, ot, 4);
    }
    for (i = 0; i < 15; i++) {
        x = (i % 5) * 120 - 240;
        y = (i / 5) * 120 - 120;
        if (display_achievements[i]) {
            if (item == i) {
                if ((unsigned int)(frame - 189) < 3)
                    draw_rotated_gallery_tile(x, y, i, 6144 - (192 - frame) * 32, 240, (192 - frame) * 8192, ot);
                else if (frame >= 0)
                    draw_rotated_gallery_tile(x, y, i, 6144 - (192 - frame) * 32, 128, (192 - frame) * 8192, ot);
                else draw_rotated_gallery_tile(x, y, i, 6144, 128, 0, ot);
            } else draw_rotated_gallery_tile(x, y, i, 6144, 32, 0, ot);
        } else draw_scaled_text(x, y, "?", 8192, 0, ot, i % 7);
        if (item == i) {
            if (active_player == 0) setRGB0(&achievement_panel, 160, 100, 80);
            else setRGB0(&achievement_panel, 80, 100, 200);
        } else setRGB0(&achievement_panel, 40, 50, 60);
        draw_gallery_corner_brackets(x - 52, y - 52, 104, 104, ot);
    }
}
