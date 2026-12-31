/* Menu screen transition fades and 3D actor wipes. */
#include "dd/cd_api.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/menus.h"
#include "dd/state.h"
#include <libetc.h>


static void set_menu_model_attributes(unsigned long mask, int set)
{
    int i;
    for(i=0;i<6;i++) {
        if(set)menu_models[i].object.attribute|=mask;
        else menu_models[i].object.attribute&=~mask;
    }
}
/* Animate the selected face and its label. When mode voices are enabled, face indices 0 through 5 trigger voice cues 25 through 30 respectively. */
void animate_menu_selection_fold_and_label_descent(short selected, short mode)
{
    int i, j, y, buffer;
    layout_menu_faces(selected, mode);
    init_menu_pivots();
    set_menu_model_attributes(0x40000000,1);
    set_player_flags(0x80000000, 1);
    for (i = 0; i < 32; i++) {
        return_menu_camera_to_front_view();
        animate_menu_fold_and_zoom(selected, i);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i <= 16) draw_menu_label_rotation_transition(selected, &ordering_tables[buffer], i);
        else draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        if (i < 8) draw_tim_sprite_with_intensity(&ordering_tables[buffer], 128 - i * 16);
        present_frame_with_periodic_black_clear(&ordering_tables[buffer], i);
        if (i == 28) play_demo_sound_effect(24);
        cd_fade(i * 2);
    }
    set_menu_model_attributes(0x40000000,0);
    for (i = 0; i < 8; i++) {
        animate_menu_fold_and_zoom(selected, 32);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade(64 + i * 2);
    }
    for (i = -10; i < 30; i++) {
        animate_menu_fold_and_zoom(selected, 32);
        y = 0;
        for (j = -10; j <= i; j++) y -= j * 2;
        menu_models[selected].pivot.coord.t[1] = y * 7;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i < 0) draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        else draw_descending_upright_menu_label(selected, &ordering_tables[buffer], i);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        if (PLAY_MODE_VOICE && i == 10) {
            switch (selected) {
            case 0: play_demo_sound_effect(25); break;
            case 1: play_demo_sound_effect(26); break;
            case 2: play_demo_sound_effect(27); break;
            case 3: play_demo_sound_effect(28); break;
            case 4: play_demo_sound_effect(29); break;
            case 5: play_demo_sound_effect(30); break;
            }
        }
        cd_fade(100 + i * 2);
    }
}

/* Slide the selected face back into place, reverse the menu fold, and clear the player transition flag. */
void animate_menu_return_and_unfold(short selected, short mode)
{
    int i, buffer;
    set_player_flags(0x80000000, 1);
    layout_menu_faces(selected, mode);
    init_menu_pivots();
    for (i = -32; i <= 0; i++) {
        animate_menu_fold_and_zoom(selected, 32);
        menu_models[selected].pivot.coord.t[0] = 1400 + -(i * 224);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade((i + 32) * 2);
    }
    for (i = 0; i < 8; i++) {
        animate_menu_fold_and_zoom(selected, 32);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        present_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade(64 + i * 2);
    }
    set_menu_model_attributes(0x40000000,1);
    for (i = 0; i < 32; i++) {
        advance_menu_camera_to_angled_view();
        animate_menu_fold_and_zoom(selected, 31 - i);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i >= 25) draw_tim_sprite_with_intensity(&ordering_tables[buffer], (i - 24) * 16);
        present_frame_with_periodic_black_clear(&ordering_tables[buffer], i);
        cd_fade(80 + i * 2);
    }
    play_demo_sound_effect(19);
    set_menu_model_attributes(0x40000000,0);
    set_player_flags(0x80000000, 0);
}
