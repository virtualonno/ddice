/* Dice slot, countdown, activation, cleanup, and placement routines. */
#include "dd/dice.h"
#include "dd/sound.h"
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/resource.h"

/* Reserve a unique face as a negative slot entry. Return zero if no eligible slot exists or the face is already present. */
int reserve_player_face_slot(int player, int face)
{
    int slot = 0, i;
    for (i = 1; i <= players[player].mode_counters[0]; i++) {
        if (players[player].mode_counters[i] == 7 && slot == 0) return 0;
        if (players[player].mode_counters[i] >= 0 ?
            players[player].mode_counters[i] == face :
            -players[player].mode_counters[i] == face) return 0;
        if (players[player].mode_counters[i] == 0 && slot == 0) slot = i;
    }
    return slot ? (players[player].mode_counters[slot] = -face, slot) : 0;
}

/* Find a face among both reserved and positive slot entries, returning zero when absent. */
int find_player_face_slot(int player, int face)
{
    int i;
    for (i = 1; i <= players[player].mode_counters[0]; i++) {
        if (players[player].mode_counters[i] >= 0 ?
            players[player].mode_counters[i] == face :
            -players[player].mode_counters[i] == face) return i;
    }
    return 0;
}

/* Count one activation toward the face and overall totals except in the mode that uses face slots. */
void increment_player_face_and_total_counts(int player, int slot)
{
    if (ginfo.mode != GAME_MODE_BATTLE) {
        players[player].mode_counters[slot]++;
        players[player].mode_counters[0]++;
    }
}

/* Post a slot message for an expired die only if its owner can reserve the face. */
void reserve_and_announce_expired_die_face(int die, int face)
{
    int slot;
    if (demo_dice_pool[die].timer <= 0) {
        slot = reserve_player_face_slot(demo_dice_pool[die].color, face);
        if (slot) {
            post_or_retarget_player_slot_message(die, face, slot, demo_dice_pool[die].color);
            find_player_face_slot(!demo_dice_pool[die].color, face);
        }
    }
}

/* Detach the die from the board and trigger its removal effects before releasing the model. */
void remove_board_die_with_effects(int die)
{
    int x = demo_dice_pool[die].column;
    int z = demo_dice_pool[die].row;
    int player = demo_dice_pool[die].color;
    board_squares[z][x].value -= demo_dice_pool[die].orientation_code;
    board_squares[z][x].dice = -1;
    if (ginfo.mode == GAME_MODE_WARS && demo_dice_pool[die].timer <= 0 &&
        demo_dice_pool[die].chain_extension_count && demo_dice_pool[die].orientation_code >= 2001)
        spawn_die_score_or_damage_popups(die, (demo_dice_pool[die].orientation_code/1000) * (demo_dice_pool[die].chain_extension_count + 1), player, 5);
    start_die_message_particle_and_sound(die);
    demo_dice_pool[die].state = DIE_STATE_UNUSED;
    demo_dice_pool[die].row = -1;
    demo_dice_pool[die].column = -1;
    demo_dice_pool[die].color = -1;
    demo_dice_pool[die].orientation_code = 0;
    demo_dice_pool[die].object.attribute = 0x80000000;
    stop_demo_tracked_die_sound(die);
    detach_demo_players_from_die_and_play_sound(die);
    ginfo.dice_count--;
}

/* Advance the sinking animation one tick, or remove the die if its countdown has expired. */
void update_sinking_die_countdown(int die)
{
    if (demo_dice_pool[die].timer <= 0) remove_board_die_with_effects(die);
    else {
        if (demo_dice_pool[die].timer <= 240)
            demo_dice_pool[die].object.attribute |= 0x50000000;
        else demo_dice_pool[die].object.attribute = 0;
        demo_dice_pool[die].coordinate.coord.t[1] = 1500 - demo_dice_pool[die].timer * 1000 / 480;
        demo_dice_pool[die].timer--;
    }
}

/* Start sinking a newly activated die and schedule its player-specific display effect. */
static void activate_die_with_display_effect(int die, int player)
{
    if (demo_dice_pool[die].state == DIE_STATE_STANDING) demo_dice_pool[die].timer = 480;
    else demo_dice_pool[die].timer *= 4;
    demo_dice_pool[die].state = DIE_STATE_SINKING;
    demo_dice_pool[die].flash = 10;
    demo_dice_pool[die].color = player;
    increment_player_face_and_total_counts(player, demo_dice_pool[die].orientation_code / 1000);
    schedule_die_display_effect(die, player);
}

/* Return one for a repeat activation, which adds 50 ticks up to the 480-tick limit. */
int activate_or_extend_sinking_die(int die, int player)
{
    int repeat = 0;
    if (demo_dice_pool[die].state == DIE_STATE_STANDING) {
        demo_dice_pool[die].timer = 480;
        demo_dice_pool[die].state = DIE_STATE_SINKING;
        increment_player_face_and_total_counts(player, (demo_dice_pool[die].orientation_code/1000));
    } else if (demo_dice_pool[die].state == DIE_STATE_SINKING) {
        demo_dice_pool[die].chain_extension_count++;
        demo_dice_pool[die].timer += 50;
        if (demo_dice_pool[die].timer > 480) demo_dice_pool[die].timer = 480;
        repeat = 1;
    } else if (demo_dice_pool[die].state == DIE_STATE_FALLING) {
        demo_dice_pool[die].state = DIE_STATE_SINKING;
        demo_dice_pool[die].timer *= 4;
        increment_player_face_and_total_counts(player, (demo_dice_pool[die].orientation_code/1000));
    }
    demo_dice_pool[die].flash = 10;
    demo_dice_pool[die].color = player;
    return repeat;
}

/* Activate eligible matching dice other than the player's own die and return the number activated. Pending health is capped at a combined total of 99. */
int activate_matching_dice_and_announce_count(int player, int face)
{
    int i, slot, paired_slot, count = 0, last_die = 0, delay;
    for (i = 0; i < player_config->object_count; i++) {
        if ((demo_dice_pool[i].state == DIE_STATE_STANDING ||
            (demo_dice_pool[i].state == DIE_STATE_FALLING && !(demo_dice_pool[i].object.attribute & 0x40000000))) &&
            (demo_dice_pool[i].orientation_code/1000) == face && players[player].ridden_die_index != i) {
            if (ginfo.mode == GAME_MODE_WARS) {
                if (players[player].active + health_pending[player] >= 99) break;
                health_pending[player]++;
            } else {
                score_pending[0]++;
            }
            activate_die_with_display_effect(i, player);
            count++;
            last_die = i;
        }
    }
    if (count > 0) {
        if (ginfo.mode == GAME_MODE_BATTLE) {
            slot = reserve_player_face_slot(player, face);
            if (slot) {
                post_or_retarget_player_slot_message(last_die, face, slot, player);
                paired_slot = find_player_face_slot(!player, face);
                if (paired_slot) {
                    post_or_retarget_player_slot_message(last_die, face, slot, player);
                    start_player_slot_alert_and_sound(!player, paired_slot);
                    players[!player].mode_counters[paired_slot] = 0;
                }
            }
        }
        set_player_animation(player, 16, 20);
        play_demo_tracked_die_sound(17, ginfo.sound_volume, 0, last_die);
        play_demo_sound_at_player(10, ginfo.sound_volume, 0, player);
        if (ginfo.mode != GAME_MODE_BATTLE) {
            if (count < 4) {
                play_demo_sound_at_player(36, ginfo.sound_volume, 99, player);
                delay = 18;
            } else if (count < 7) {
                play_demo_sound_at_player(37, ginfo.sound_volume, 99, player);
                delay = 20;
            } else if (count < 10) {
                play_demo_sound_at_player(38, ginfo.sound_volume, 99, player);
                delay = 26;
            } else if (count < 13) {
                play_demo_sound_at_player(42, ginfo.sound_volume, 99, player);
                delay = 18;
            } else if (count < 16) {
                play_demo_sound_at_player(39, ginfo.sound_volume, 99, player);
                delay = 20;
            } else {
                play_demo_sound_at_player(40, ginfo.sound_volume, 99, player);
                delay = 24;
            }
            schedule_demo_sound_at_player(47, ginfo.sound_volume, 99, player, delay);
        }
    }
    return count;
}

/* Apply neutral activation to remaining dice that carry no active player. */
void activate_unoccupied_dice_for_cleanup(void)
{
    int i;
    for (i = 0; i < player_config->object_count; i++) {
        if (demo_dice_pool[i].state != DIE_STATE_UNUSED && find_active_player_on_die(i) == -1)
            activate_or_extend_sinking_die(i, -1);
    }
}

void place_die_at_cell(int die, int x, int z, int code)
{
    demo_dice_pool[die].orientation_code = code;
    board_squares[z][x].value = code;
    board_squares[z][x].dice = die;
    demo_dice_pool[die].column = x;
    demo_dice_pool[die].coordinate.coord.t[1] = 500;
    demo_dice_pool[die].row = z;
    demo_dice_pool[die].coordinate.coord.t[0] = demo_dice_pool[die].column * 1060 + 530;
    demo_dice_pool[die].coordinate.coord.t[2] = demo_dice_pool[die].row * 1060 + 530;
    demo_dice_pool[die].state = DIE_STATE_STANDING;
    resource_die_angles(code, &demo_dice_pool[die].rotation);
    demo_apply_rotation_to_coordinate(&demo_dice_pool[die].rotation, &demo_dice_pool[die].coordinate, DIE_STATE_STANDING);
    GsGetLws(demo_dice_pool[die].object.coord2, &demo_dice_pool[die].world,
             &demo_dice_pool[die].screen);
}
