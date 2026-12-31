int draw_title_mode_caption(short mode, GsOT *ot, int frame)
{
	struct MENU_LABELS labels = title_labels;
	short r, g, b;
	compute_menu_cycling_rgb(&r, &g, &b);
	if (frame < 12)
		draw_rotated_text(mode == 0 ? -30 : -52, mode == 0 ? 112 : 102,
			labels.text[mode], 0x1800, 0x15000,
			r * (frame + 4) / 16, g * (frame + 4) / 16,
			b * (frame + 4) / 16, ot);
	else
		draw_rotated_text(mode == 0 ? -30 : -52, mode == 0 ? 112 : 102,
			labels.text[mode], 0x1800, 0x15000, r, g, b, ot);
#if DD_HAS_PRESS_PROMPT
	draw_scaled_text_rgb(-260, 200, (SELECT_FLAGS || DD_PAL_ATTRACT) ? "PRESS ;" : MENU_CAPTION(37, "PRESS ;"), 0x999, r, g, b, ot);
#endif
#if SELECT_FLAGS
    if (mode == 1)
        draw_rotated_text(-60, 52, (unsigned char *)language_prompt, 2048, 0x15000, r, g, b, ot);
#endif
}
