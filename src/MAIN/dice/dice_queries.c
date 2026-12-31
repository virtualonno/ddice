#include "dd/dice.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/main_config.h"
/* Consecutive dice and board-state queries; surrounding file still incomplete. */
#include "dd/cd.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"

int count_dice_in_state(int state)
{
    struct DICE_MODEL *die;
    int count = 0;
    for (die = &dice_pool[player_config->object_count - 1]; die >= dice_pool; die--)
        if (die->state == state) count++;
    return count;
}

int count_dice_in_state_by_mark(int state, int marked)
{
    struct DICE_MODEL *die;
    int count = 0, flags;
    for (die = &dice_pool[player_config->object_count - 1]; die >= dice_pool; die--) {
        if (die->state == state) {
            flags = die->object.attribute & 0x40000000;
            if ((marked && flags) || (!marked && !flags)) count++;
        }
    }
    return count;
}

/* Return the die state at a board cell, or -4 for an invalid cell or missing die. */
int board_cell_die_state(int x, int z)
{
    int die;
    if (board_cell_in_bounds(x, z)) {
        die = board_squares[z][x].dice;
        if (die >= 0) return dice_pool[die].state;
    }
    return -4;
}

int board_cell_matches_die_state(int x, int z, int state)
{
    return board_cell_die_state(x, z) == state;
}

int any_adjacent_cell_matches_die_state(int x, int z, int state)
{
    if (board_cell_matches_die_state(x - 1, z, state) ||
        board_cell_matches_die_state(x + 1, z, state) ||
        board_cell_matches_die_state(x, z - 1, state)) return 1;
    return board_cell_matches_die_state(x, z + 1, state);
}

int find_active_player_riding_die(int die)
{
    int player;
    for (player = 0; player < player_config->player_count; player++) {
        if (players[player].active > 0 && players[player].ridden_die_index == die)
            return player;
    }
    return -1;
}

/* Select player audio by die code: 6 plays sound 20, 7 plays sound 18 with parameter 5, and 8 plays sound 19. Code 9 is silent; 5 and other codes play sound 18 normally. */
void play_die_sound_for_player(int die, int player)
{
    switch (dice_pool[die].model_index) {
    case DIE_MODEL_QUICK_PUSH:
        play_demo_sound_at_player(20, ginfo.sound_volume, 0, player);
        break;
    case DIE_MODEL_ICE:
        play_demo_sound_at_player(18, ginfo.sound_volume, 5, player);
        break;
    case DIE_MODEL_HAZARD:
        play_demo_sound_at_player(19, ginfo.sound_volume, 0, player);
        break;
    case DIE_MODEL_STEP:
        break;
    case DIE_MODEL_STANDARD:
    default:
        play_demo_sound_at_player(18, ginfo.sound_volume, 0, player);
        break;
    }
}

void decode_die_orientation(struct DICE_MODEL *die)
{
    die->face = die->orientation_code / 1000;
    die->side_y = (die->orientation_code - die->face * 1000) / 100;
    die->side_x = (die->orientation_code - die->face * 1000 - die->side_y * 100) / 10;
}

/* Dispatch movement states 1–4 and special handlers for -1 and -2; count -1 dice and stagger their transform refreshes over five frames. State -3 uses the setup callback until it succeeds; 0 and -4 are skipped. */
int update_dice_by_state(void)
{
    int updated = 0, count = 0, i;
    for (i = player_config->object_count - 1; i >= 0; i--) {
        switch (dice_pool[i].state) {
        case DIE_STATE_SINKING:
            update_sinking_die(i);
            count++;
            if (ginfo.frame % 5 != i % 5) continue;
            break;
        case DIE_STATE_FALLING:
            update_falling_die(i);
            break;
        case DIE_STATE_ROLL_DOWN:
            dispatch_die_movement(i, DIR_DOWN);
            break;
        case DIE_STATE_ROLL_UP:
            dispatch_die_movement(i, DIR_UP);
            break;
        case DIE_STATE_ROLL_RIGHT:
            dispatch_die_movement(i, DIR_RIGHT);
            break;
        case DIE_STATE_ROLL_LEFT:
            dispatch_die_movement(i, DIR_LEFT);
            break;
        case DIE_STATE_UNUSED:
            if (!updated) updated = player_config->update_die(i);
            continue;
        case DIE_STATE_STANDING:
        case DIE_STATE_ABSENT:
            continue;
        }
        demo_apply_rotation_to_coordinate(&dice_pool[i].rotation, &dice_pool[i].coordinate,
                     dice_pool[i].state);
    }
    return count;
}

void init_gameplay_hud_effects_and_audio(void)
{
    GetTPage(0, 1, 832, 256);
    init_setup_shadow_pool(GetTPage(0, 1, 768, 0), 0);
    init_die_clear_effects(GetTPage(1, 1, 768, 0), 1);
    init_setup_digit_pools(GetTPage(0, 1, 960, 0), 0);
    initialize_score_popup_graphics_and_pool(GetTPage(0, 1, 704, 0), 0);
    initialize_score_flashes(GetTPage(0, 1, 704, 0), 0);
    clear_pending_score_and_health();
    reset_player_messages_and_hud_alerts();
    init_player_notice_quad(GetTPage(0, 1, 704, 0), 0);
    init_hud_indicator_quad(GetTPage(0, 1, 704, 0));
    init_message_particle_pool(GetTPage(0, 1, 704, 0), 0);
    init_setup_spark_pool(GetTPage(0, 1, 768, 0), 0);
    reset_text_gauges();
    clear_player_markers();
    init_setup_panel_sprite(GetTPage(0, 1, 704, 0), 0);
    reset_hud_panel_state();
    init_banner_sprite(GetTPage(0, 1, 832, 0), 0);
    update_hud_projection();
    init_sound_loops();
    clear_delayed_sounds();
}

struct SETUP_PARTICLE setup_particles[100], setup_spark_particles[100];
GsSPRITE setup_panel_sprite;

POLY_FT4 setup_shadow_quad;
struct SETUP_SHADOW setup_shadows[100];

void init_setup_shadow_pool(u_short tpage, int abr)
{
    int i;
    SetPolyFT4(&setup_shadow_quad);
    SetShadeTex(&setup_shadow_quad, 0);
    SetSemiTrans(&setup_shadow_quad, 1);
    setup_shadow_quad.tpage = tpage;
    setup_shadow_quad.clut = GetClut(SPARK_CLUT_X, SPARK_CLUT_Y);
    for (i = 0; i < 100; i++) {
        setup_shadows[i].timer = 0;
        setup_shadows[i].x = 0;
        setup_shadows[i].y = 0;
    }
}

struct SETUP_DIGIT front_digits[100], setup_digits_back[100];

void init_setup_digit_pools(u_short tpage, int abr)
{
    int i;
    digit_sprite.attribute = 0x50000000 | (abr << 24);
    digit_sprite.w = 16;
    digit_sprite.h = 21;
    if (DD_VIDEO_PAL) digit_sprite.cx = FONT_CLUT_X;
    digit_sprite.cy = FONT_CLUT_Y;
    digit_sprite.mx = 8;
    digit_sprite.my = 10;
    digit_sprite.tpage = tpage;
    if (!DD_VIDEO_PAL) digit_sprite.cx = 0;
    digit_sprite.scalex = 4096;
    digit_sprite.scaley = 4096;
    digit_sprite.rotate = 0;
    for (i = 0; i < 100; i++) {
        front_digits[i].x = 0;
        setup_digits_back[i].x = 0;
        front_digits[i].y = 0;
        setup_digits_back[i].y = 0;
        front_digits[i].value = 0;
        setup_digits_back[i].value = 0;
        front_digits[i].timer = 0;
        setup_digits_back[i].timer = 0;
        front_digits[i].phase = 0;
        setup_digits_back[i].phase = 0;
    }
}

struct DISPLAY_MESSAGE player_messages[10];
struct ALERT_MARK hud_alerts[2][6];

void reset_player_messages_and_hud_alerts(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        player_messages[i].time = 0;
        player_messages[i].x0 = 0;
        player_messages[i].y0 = 0;
        player_messages[i].x1 = 0;
        player_messages[i].y1 = 0;
        player_messages[i].value = 0;
        player_messages[i].kind = 0;
    }
    for (i = 0; i < 6; i++) {
        hud_alerts[1][i].timer = 0;
        hud_alerts[0][i].timer = 0;
    }
}
