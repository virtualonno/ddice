/* Older menu transition snapshot. */
#include "dd/menu_choices.h"
#include "dd/menus.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/effects.h"
#include "dd/sound.h"
#include "dd/demo.h"

static void set_menu_model_attributes(unsigned long mask, int set)
{
    int i;
    for(i=0;i<6;i++) {
        if(set)menu_models[i].object.attribute|=mask;
        else menu_models[i].object.attribute&=~mask;
    }
}

void animate_menu_fold_and_selected_face_drop(short selected, short mode)
{
    int i, j, y, buffer;
    layout_menu_faces(selected, mode);
    init_menu_pivots();
    set_menu_model_attributes(0x40000000,1);
    set_player_flags(0x80000000, 1);
    for (i = 0; i < 32; i++) {
        demo_return_menu_camera_to_front_view();
        demo_animate_menu_fold_and_zoom(selected, i);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i <= 16) draw_menu_label_rotation_transition(selected, &ordering_tables[buffer], i);
        else draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        if (i < 8) demo_draw_tim_sprite_with_intensity(&ordering_tables[buffer], 128 - i * 16);
        present_transition_frame_with_periodic_clear(&ordering_tables[buffer], i);
        if (i == 28) play_demo_sound_effect(24);
        cd_fade(i * 2);
    }
    set_menu_model_attributes(0x40000000,0);
    for (i = 0; i < 8; i++) {
        demo_animate_menu_fold_and_zoom(selected, 32);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        present_transition_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade(64 + i * 2);
    }
    for (i = -10; i < 30; i++) {
        demo_animate_menu_fold_and_zoom(selected, 32);
        y = 0;
        for (j = -10; j <= i; j++) y -= j * 2;
        menu_models[selected].pivot.coord.t[1] = y * 7;
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i < 0) draw_descending_upright_menu_label(selected, &ordering_tables[buffer], 0);
        else draw_descending_upright_menu_label(selected, &ordering_tables[buffer], i);
        present_transition_frame_with_black_clear(&ordering_tables[buffer]);
        if (i == 10) {
            switch (selected) {
            case TITLE_FACE_TRIAL: play_demo_sound_effect(25); break;
            case TITLE_FACE_BATTLE: play_demo_sound_effect(26); break;
            case TITLE_FACE_WARS: play_demo_sound_effect(27); break;
            case TITLE_FACE_PUZZLE: play_demo_sound_effect(28); break;
            case TITLE_FACE_MANUAL: play_demo_sound_effect(29); break;
            case TITLE_FACE_OPTION: play_demo_sound_effect(30); break;
            }
        }
        cd_fade(100 + i * 2);
    }
}

void animate_menu_face_slide_and_unfold(short selected, short mode)
{
    int i, buffer;
    set_player_flags(0x80000000, 1);
    layout_menu_faces(selected, mode);
    init_menu_pivots();
    for (i = -32; i <= 0; i++) {
        demo_animate_menu_fold_and_zoom(selected, 32);
        menu_models[selected].pivot.coord.t[0] = 1400 + -(i * 224);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        present_transition_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade((i + 32) * 2);
    }
    for (i = 0; i < 8; i++) {
        demo_animate_menu_fold_and_zoom(selected, 32);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        present_transition_frame_with_black_clear(&ordering_tables[buffer]);
        cd_fade(64 + i * 2);
    }
    set_menu_model_attributes(0x40000000,1);
    for (i = 0; i < 32; i++) {
        demo_advance_menu_camera_to_angled_view();
        demo_animate_menu_fold_and_zoom(selected, 31 - i);
        buffer = GsGetActiveBuff();
        GsSetWorkBase(demo_packets[buffer]);
        GsClearOt(0, 0, &ordering_tables[buffer]);
        demo_draw_menu_faces_at_current_color(selected, &ordering_tables[buffer], buffer);
        if (i >= 25) demo_draw_tim_sprite_with_intensity(&ordering_tables[buffer], (i - 24) * 16);
        present_transition_frame_with_periodic_clear(&ordering_tables[buffer], i);
        cd_fade(80 + i * 2);
    }
    play_demo_sound_effect(19);
    set_menu_model_attributes(0x40000000,0);
    set_player_flags(0x80000000, 0);
}
