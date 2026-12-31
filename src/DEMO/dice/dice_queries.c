/* Consecutive dice and board-state queries; surrounding file still incomplete. */
#include "dd/dice.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"

int demo_die_has_state(int die,int state)
{
    return demo_dice_pool[die].state==state;
}

int demo_count_dice_in_state(int state)
{
    int i,count=0;
    for(i=0;i<player_config->object_count;i++)
        if(demo_dice_pool[i].state==state) count++;
    return count;
}

int demo_count_dice_by_state_and_mark(int state,int marked)
{
    int i,count=0,flags;
    for(i=0;i<player_config->object_count;i++) {
        if(demo_dice_pool[i].state==state) {
            flags=demo_dice_pool[i].object.attribute & 0x40000000;
            if((marked && flags) || (!marked && !flags)) count++;
        }
    }
    return count;
}

/* Return the die state at the board cell, or -4 if the cell is outside the board or has no die. */
int demo_board_cell_die_state(int x, int z)
{
    int die;
    if (board_cell_in_bounds(x, z)) {
        die = board_squares[z][x].dice;
        if (die >= 0) return demo_dice_pool[die].state;
    }
    return -4;
}

int demo_board_cell_matches_die_state(int x, int z, int state)
{
    return demo_board_cell_die_state(x, z) == state;
}

int demo_any_adjacent_cell_matches_die_state(int x, int z, int state)
{
    if (demo_board_cell_matches_die_state(x - 1, z, state) ||
        demo_board_cell_matches_die_state(x + 1, z, state) ||
        demo_board_cell_matches_die_state(x, z - 1, state)) return 1;
    return demo_board_cell_matches_die_state(x, z + 1, state);
}

/* Return the first active player assigned to this die, or -1 if none is assigned. */
int find_active_player_on_die(int die)
{
    int player;
    for (player = 0; player < player_config->player_count; player++) {
        if (players[player].active > 0 && players[player].ridden_die_index == die)
            return player;
    }
    return -1;
}

/* Relocation selectors 5 and default play sound 18; 6 plays 20, 7 plays 18 with parameter 5, 8 plays 19, and 9 is silent. */
void demo_play_die_relocation_sound(int die, int player)
{
    switch (demo_dice_pool[die].model_index) {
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

/* States 1-4 control directional motion; -2 and -1 use dedicated handlers. Skip 0 and -4, and try the -3 callback only until it returns nonzero for this pass. */
void demo_update_dice_by_state(void)
{
    int updated = 0, i;
    for (i = 0; i < player_config->object_count; i++) {
        switch (demo_dice_pool[i].state) {
        case DIE_STATE_UNUSED:
            if (!updated) updated = player_config->update_die(i);
            continue;
        case DIE_STATE_FALLING:
            update_falling_die_animation(i);
            break;
        case DIE_STATE_SINKING:
            update_sinking_die_countdown(i);
            break;
        case DIE_STATE_ROLL_DOWN:
            demo_control_die(i, DIR_DOWN);
            break;
        case DIE_STATE_ROLL_UP:
            demo_control_die(i, DIR_UP);
            break;
        case DIE_STATE_ROLL_RIGHT:
            demo_control_die(i, DIR_RIGHT);
            break;
        case DIE_STATE_ROLL_LEFT:
            demo_control_die(i, DIR_LEFT);
            break;
        case DIE_STATE_STANDING:
        case DIE_STATE_ABSENT:
            continue;
        }
        demo_apply_rotation_to_coordinate(&demo_dice_pool[i].rotation, &demo_dice_pool[i].coordinate,
                     demo_dice_pool[i].state);
    }
}

void demo_init_display_effects_and_audio(void)
{
    GetTPage(0, 1, 832, 256);
    init_setup_shadow_quad_and_pool(GetTPage(0, 1, 768, 0), 0);
    demo_init_die_display_effects(GetTPage(1, 1, 768, 0), 1);
    init_setup_digit_sprite_and_pools(GetTPage(0, 1, 960, 0), 0);
    initialize_demo_hud_trail_and_score_popups(GetTPage(0, 1, 704, 0), 0);
    initialize_score_flashes(GetTPage(0, 1, 704, 0), 0);
    clear_demo_pending_score_and_health();
    reset_player_messages_and_hud_alerts();
    init_player_notice_quad(GetTPage(0, 1, 704, 0), 0);
    init_indicator_quad(GetTPage(0, 1, 704, 0));
    init_message_particles(GetTPage(0, 1, 704, 0), 0);
    init_setup_spark_particles(GetTPage(0, 1, 768, 0), 0);
    reset_setup_text_gauges();
    clear_player_markers();
    init_setup_panel_sprite(GetTPage(0, 1, 704, 0), 0);
    reset_hud_panel_state();
    demo_init_banner_sprite(GetTPage(0, 1, 832, 0), 0);
    update_hud_projection_and_scale();
    init_sound_loops();
    clear_demo_delayed_sounds();
}

struct SETUP_PARTICLE setup_particles[100], setup_spark_particles[100];
GsSPRITE setup_panel_sprite;

POLY_FT4 setup_shadow_quad;
struct SETUP_SHADOW setup_shadows[100];

void init_setup_shadow_quad_and_pool(u_short tpage, int abr)
{
    int i;
    SetPolyFT4(&setup_shadow_quad);
    SetShadeTex(&setup_shadow_quad, 0);
    SetSemiTrans(&setup_shadow_quad, 1);
    setup_shadow_quad.tpage = tpage;
    setup_shadow_quad.clut = GetClut(16, 500);
    for (i = 0; i < 100; i++) {
        setup_shadows[i].timer = 0;
        setup_shadows[i].x = 0;
        setup_shadows[i].y = 0;
    }
}

struct SETUP_DIGIT front_digits[100], setup_digits_back[100];

void init_setup_digit_sprite_and_pools(u_short tpage, int abr)
{
    int i;
    digit_sprite.attribute = 0x50000000 | (abr << 24);
    digit_sprite.w = 16;
    digit_sprite.h = 21;
    digit_sprite.cy = 486;
    digit_sprite.mx = 8;
    digit_sprite.my = 10;
    digit_sprite.tpage = tpage;
    digit_sprite.cx = 0;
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
