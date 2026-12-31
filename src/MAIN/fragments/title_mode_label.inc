/* Draw the highlighted title-mode label and present the frame. */
void draw_title_mode_label(short mode, GsOT *ot, int frame)
{
	struct MENU_LABELS labels = title_labels;
	if (frame % 5 == 0)
		draw_scaled_effect_square(0, 0, 0x2000, 128, ot);
	draw_scaled_text_rgb(10, 150, labels.text[mode], 0x2000, 20, 30, 40, ot);
	present_frame_with_periodic_black_clear(ot, frame);
}
