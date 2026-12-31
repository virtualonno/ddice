/* Consecutive final fragment of the menu TU, ending at the card boundary. */
#include "dd/state.h"
#include "dd/font.h"
#include "dd/menus.h"

int menu_color_frame;

void draw_fading_menu_label(short selected, GsOT *ot, short time)
{
    struct MENU_LABELS labels = menu_labels;
    short r, g, b;
    compute_menu_cycling_rgb(&r, &g, &b);
    draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? -30 : -52, OFFSET_FIRST_LABEL && selected == 0 ? 112 : 102,
        labels.text[selected], LABEL_SCALE, 0x15000, r * time / 32, g * time / 32, b * time / 32, ot);
}

void draw_descending_rotated_menu_label(short selected, GsOT *ot, short time)
{
    struct MENU_LABELS labels = menu_labels;
    short r, g, b;
    int offset = 0, i;
    for (i = 10; i < time; i++) offset += i * 2;
    compute_menu_cycling_rgb(&r, &g, &b);
    draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? -30 : -52, OFFSET_FIRST_LABEL && selected == 0 ? 112 + offset : 102 + offset,
        labels.text[selected], LABEL_SCALE, 0x15000, r, g, b, ot);
}

void draw_menu_label_rotation_transition(int selected_arg, GsOT *ot, int time_arg)
{
    short selected = selected_arg;
    short time = time_arg;
    struct MENU_LABELS labels = menu_labels;
    short r, g, b;
    compute_menu_cycling_rgb(&r, &g, &b);
    if (time == 16) {
        draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? -14 : -36, OFFSET_FIRST_LABEL && selected == 0 ? 112 : 102,
            labels.text[selected], LABEL_SCALE + 16 * 128, 0, r, g, b, ot);
        draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? -16 : -38, OFFSET_FIRST_LABEL && selected == 0 ? 112 : 102,
            labels.text[selected], LABEL_SCALE + 14 * 128, 0x2a00, 0, 0, 0, ot);
    } else {
        draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? time - 30 : time - 52, OFFSET_FIRST_LABEL && selected == 0 ? 112 : 102,
            labels.text[selected], LABEL_SCALE + time * 128, 0x15000 - time * 5376, r, g, b, ot);
        draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? time - 32 : time - 54, OFFSET_FIRST_LABEL && selected == 0 ? 112 : 102,
            labels.text[selected], LABEL_SCALE + (time - 2) * 128, 0x15000 - (time - 2) * 5376, 0, 0, 0, ot);
    }
}

void draw_descending_upright_menu_label(int selected_arg, GsOT *ot, int time_arg)
{
    short selected = selected_arg;
    short time = time_arg;
    struct MENU_LABELS labels = menu_labels;
    short r, g, b;
    int offset = 0, i;
    for (i = 10; i < time; i++) offset += i * 2;
    compute_menu_cycling_rgb(&r, &g, &b);
    draw_rotated_text(OFFSET_FIRST_LABEL && selected == 0 ? -14 : -36, OFFSET_FIRST_LABEL && selected == 0 ? 112 + offset : 102 + offset,
        labels.text[selected], LABEL_SCALE + 16 * 128, 0, r, g, b, ot);
}

void compute_menu_cycling_rgb(short *red, short *green, short *blue)
{
    int hue;
    *red = *green = *blue = 32;
    hue = (menu_color_frame / 12) % 180;
    if (hue < 15) *red = 128;
    else if (hue < 30) {
        *red = 128;
        *green = 32 + (hue - 15) * 64 / 10;
    } else if (hue < 45) {
        *red = 128;
        *green = 128;
    } else if (hue < 60) {
        *red = 32 + (60 - hue) * 64 / 10;
        *green = 128;
    } else if (hue < 75) *green = 128;
    else if (hue < 90) {
        *green = 128;
        *blue = 32 + (hue - 75) * 64 / 10;
    } else if (hue < 105) {
        *green = 128;
        *blue = 128;
    } else if (hue < 120) {
        *green = 32 + (120 - hue) * 64 / 10;
        *blue = 128;
    } else if (hue < 135) *blue = 128;
    else if (hue < 150) {
        *blue = 128;
        *red = 32 + (hue - 135) * 64 / 10;
    } else if (hue < 165) {
        *blue = 128;
        *red = 128;
    } else if (hue < 180) {
        *blue = 32 + (180 - hue) * 64 / 10;
        *red = 128;
    }
    *red += 80;
    *green += 80;
    *blue += 80;
}
