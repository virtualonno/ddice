/* Consecutive digit rendering and message-slot helpers. */
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/sound.h"
void draw_floating_digit(int, int, GsOT *);

/* Draw the score as two factors while the display value is at least 200, then show their product or the overflow glyph. */
void draw_floating_score(int die, int y, int intensity, GsOT *ot)
{
    int x = setup_digits_back[die].x;
    int number, multiplier;
    digit_sprite.y = y;
    number = setup_digits_back[die].timer;
    multiplier = setup_digits_back[die].phase;
    shade_effect_sprite(&digit_sprite, setup_digits_back[die].color, intensity);
    switch (setup_digits_back[die].value < 200) {
    case 0:
        if (number < 10) {
            draw_floating_digit(x - 28, number, ot);
        } else if (number < 100) {
            draw_floating_digit(x - 44, number / 10, ot);
            draw_floating_digit(x - 28, number % 10, ot);
        } else {
            draw_floating_digit(x - 60, number / 100, ot);
            draw_floating_digit(x - 44, (number % 100) / 10, ot);
            draw_floating_digit(x - 28, number % 10, ot);
        }
        set_font_color_and_transparency(setup_digits_back[die].color, intensity, 1);
        draw_player_label_glyph(x - 13, digit_sprite.y - 6, 93, ot);
        if (multiplier < 10) {
            draw_floating_digit(x + 10, multiplier % 10, ot);
        } else if (multiplier < 100) {
            draw_floating_digit(x + 10, multiplier / 10, ot);
            draw_floating_digit(x + 26, multiplier % 10, ot);
        } else if (multiplier < 1000) {
            draw_floating_digit(x + 10, multiplier / 100, ot);
            draw_floating_digit(x + 26, (multiplier % 100) / 10, ot);
            draw_floating_digit(x + 42, multiplier % 10, ot);
        } else {
            draw_floating_digit(x + 10, multiplier / 1000, ot);
            draw_floating_digit(x + 26, (multiplier % 1000) / 100, ot);
            draw_floating_digit(x + 42, (multiplier % 100) / 10, ot);
            draw_floating_digit(x + 58, multiplier % 10, ot);
        }
        break;
    case 1:
        number *= multiplier;
        if (number < 10) {
            draw_floating_digit(x - 8, number % 10, ot);
        } else if (number < 100) {
            draw_floating_digit(x - 16, (number % 100) / 10, ot);
            draw_floating_digit(x, number % 10, ot);
        } else if (number < 1000) {
            draw_floating_digit(x - 24, (number % 1000) / 100, ot);
            draw_floating_digit(x - 8, (number % 100) / 10, ot);
            draw_floating_digit(x + 8, number % 10, ot);
        } else if (number < 10000) {
            draw_floating_digit(x - 32, number / 1000, ot);
            draw_floating_digit(x - 16, (number % 1000) / 100, ot);
            draw_floating_digit(x, (number % 100) / 10, ot);
            draw_floating_digit(x + 16, number % 10, ot);
        } else if (number <= 99999) {
            draw_floating_digit(x - 40, number / 10000, ot);
            draw_floating_digit(x - 24, (number % 10000) / 1000, ot);
            draw_floating_digit(x - 8, (number % 1000) / 100, ot);
            draw_floating_digit(x + 8, (number % 100) / 10, ot);
            draw_floating_digit(x + 24, number % 10, ot);
        } else {
            set_font_color_and_transparency(setup_digits_back[die].color, intensity, 1);
            draw_player_label_glyph(x - 13, digit_sprite.y - 6, 95, ot);
        }
        break;
    }
}

void draw_floating_digit(int x_arg, int digit_arg, GsOT *ot)
{
    short x = x_arg;
    short digit = digit_arg;
    digit_sprite.x = x;
    digit_sprite.u = (short)(digit % 4) * 16;
    digit_sprite.v = (digit / 4) * 21;
    GsSortFastSprite(&digit_sprite, ot, ot_limit);
}


void start_front_digit_effect(int die, int timer_arg, int scale_arg, int color_arg)
{
    u_char timer = timer_arg;
    short scale = scale_arg;
    u_char color = color_arg;
    front_digits[die].x =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
    front_digits[die].y =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2;
    front_digits[die].timer = timer;
    front_digits[die].initial_scale = scale;
    front_digits[die].value = scale;
    front_digits[die].color = color;
}


/* Return the first unused player message index, or -1 if the pool is full. */
int find_free_player_message_slot(void)
{
    int i;
    for (i = 0; i < 10; i++) if (player_messages[i].value == 0) return i;
    return -1;
}

/* Return the first message index with the requested value, or -1 if absent. */
int find_player_message_by_value(int kind)
{
    int i;
    for (i = 0; i < 10; i++) if (player_messages[i].value == kind) return i;
    return -1;
}

int are_player_setup_slots_full(short player)
{
    int count = 0, i;
    struct PLAYER_STATE *records = players;
    for (i = 0; i < 6; i++) if (records[player].mode_counters[i + 1] == 0) count++;
    return count == 0;
}

short setup_panel_offset;
short setup_particle_active;



/* Send a die value toward a player's HUD slot, redirecting an existing message from its current position. Negate the slot value if no message is available. */
void start_or_retarget_player_slot_message(int die, int kind, int slot, int player)
{
    int index = find_player_message_by_value(kind);
    int i;
    if (index == -1) {
        index = find_free_player_message_slot();
        if (index == -1) {
            players[player].mode_counters[slot] = -players[player].mode_counters[slot];
            return;
        }
        player_messages[index].x0 =
            (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
             board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
        player_messages[index].y0 =
            (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
             board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2 +
            setup_panel_offset * 2;
        player_messages[index].x1 = (slot - 1) * 40 + 16;
        if (!player) player_messages[index].x1 += get_hud_slot_panel_x(0);
        else player_messages[index].x1 += get_hud_slot_panel_x(1);
        player_messages[index].y1 = -164;
        player_messages[index].value = kind;
        player_messages[index].player = player;
        player_messages[index].slot = slot;
        player_messages[index].time = 0;
        if (are_player_setup_slots_full(player)) player_messages[index].kind = 1;
        else player_messages[index].kind = 0;
    } else {
        play_demo_sound_at_player(53, ginfo.sound_volume, 99, player);
        player_messages[index].x0 +=
            (player_messages[index].x1 - player_messages[index].x0) *
            player_messages[index].time / 240;
        player_messages[index].y0 +=
            (player_messages[index].y1 - player_messages[index].y0) *
            player_messages[index].time / 240;
        player_messages[index].x1 = (slot - 1) * 40 + 16;
        if (!player) player_messages[index].x1 += get_hud_slot_panel_x(0);
        else player_messages[index].x1 += get_hud_slot_panel_x(1);
        player_messages[index].y1 = -164;
        player_messages[index].player = player;
        player_messages[index].slot = slot;
        player_messages[index].time = 0;
        if (are_player_setup_slots_full(player)) player_messages[index].kind = 1;
        else player_messages[index].kind = 0;
        for (i = 0; i < 10; i++) {
            if (player_messages[i].player == !player) player_messages[i].kind = 0;
        }
    }
}

/* For a positive slot value, start a 120-tick HUD alert and clear the player's message completion flags. */
void trigger_player_slot_hud_alert(int player, int slot)
{
    int i;
    if (players[player].mode_counters[slot] > 0) {
        hud_alerts[player][slot - 1].timer = 120;
        hud_alerts[player][slot - 1].value = players[player].mode_counters[slot];
        players[player].alert = 0;
        play_demo_sound_at_player(53, ginfo.sound_volume, 99, !player);
        for (i = 0; i < 10; i++) {
            if (player_messages[i].player == player) player_messages[i].kind = 0;
        }
        layout_hud_slot_panels();
    }
}

/* Start a 30-tick particle just in front of the die's board square. Play the onset sound only when the particle effect was inactive. */
void start_die_setup_particle(int die)
{
    if (ginfo.mode == GAME_MODE_WARS) return;
    if (dice_pool[die].face == 1) return;
    if (frame_accumulator > 32) return;
    setup_particles[die].depth =
        board_squares[dice_pool[die].row][dice_pool[die].column].depth - 1;
    if (setup_particles[die].depth < 0) setup_particles[die].depth = 0;
    setup_particles[die].x =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.x0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.x3) / 2;
    setup_particles[die].y =
        (board_squares[dice_pool[die].row][dice_pool[die].column].small.y0 +
         board_squares[dice_pool[die].row][dice_pool[die].column].small.y3) / 2;
    setup_particles[die].timer = 30;
    if (!setup_particle_active) play_sound_at_die_position(11, ginfo.sound_volume, 0, die);
    setup_particle_active = 1;
}
