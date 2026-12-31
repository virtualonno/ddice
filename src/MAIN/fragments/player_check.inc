/* Shared by the popup and the one-slot-left alert. */
static inline void format_player_check(short player)
{
#if DD_HAS_PAUSE_MENU_TEXT
    sprintf(gauge_front.text, menu_text[136], player + 1);
    strcat(gauge_front.text, popup_word_space);
    strcat(gauge_front.text, menu_text[110]);
#else
    sprintf(gauge_front.text, setup_player_check_format, player + 1);
#endif
}
