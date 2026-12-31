/* Player state flags, option toggles, and session helpers. */
#include "dd/dice.h"
#include "dd/main_config.h"
#include "dd/state.h"
#include "dd/cd.h"
#include "dd/hud.h"
#include <stdlib.h>
#include "dd/controls.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/player.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/sound.h"

#if !DD_PAL_ATTRACT
int player_values[13];
#endif

void prepare_persistent_data_for_validation(void)
{
    clamp_mode_config_zero();
    clamp_mode_config_one();
    clamp_mode_preset_two();
    normalize_mode_preset_three();
}

/* Limits for the existing persistent score records. */

void clamp_persistent_score_records(void)
{
    int i,j;
    for(i=0;i<2;i++)for(j=0;j<8;j++)
        display_state.records[i][j].score=(unsigned)display_state.records[i][j].score>999999?999999:display_state.records[i][j].score;
    for(j=0;j<8;j++) {
        if(j<3)
            display_state.records[2][j].score=(unsigned)display_state.records[2][j].score>999?999:display_state.records[2][j].score;
        else if(j<6)
            display_state.records[2][j].score=(unsigned)display_state.records[2][j].score>99999?99999:display_state.records[2][j].score;
        else if(j==6)
            display_state.records[2][j].score=(unsigned)display_state.records[2][j].score>99?99:display_state.records[2][j].score;
    }
    for(i=0;i<8;i++)
        display_state.times[i]=display_state.times[i]<0?0:(display_state.times[i]>444?444:display_state.times[i]);
}

void player_flags_noop(void)
{
}

/* Validate the existing persistent display and sound settings. */

void validate_persistent_records_and_settings(void)
{
    clamp_persistent_score_records();
    limitRange(display_state.speed,SPEED_MIN,2*SPEED_MIN-1);
    limitRange(display_state.bgm_volume,0,128);
    limitRange(display_state.se_volume,0,127);
    limitRange(display_state.sound_mode,0,16);
    limitRange(display_state.width,280,360);
    limitRange(display_state.height,200,280);
    limitRange(display_state.ready,0,1);
    limitRange(display_state.screen_y,SCREEN_Y_DEFAULT,SCREEN_Y_MAX);
}

/* Prepare and validate persistent records and settings before recomputing gallery unlocks. */
void refresh_persistent_data_and_gallery_unlocks(void)
{
    prepare_persistent_data_for_validation();
    validate_persistent_records_and_settings();
    refresh_gallery_unlock_flags();
}

/* Activate a marked group and synchronize its chain before announcing it. */

int activate_marked_dice_and_announce_chain(int player,int x,int y)
{
    int i, chain=0, delay=0, result=0, dx, dy, voice;
    struct DICE_MODEL *d;
    for(i=player_config->object_count-1,d=&dice_pool[i];i>=0;i--,d--) {
        if(d->state>=DIE_STATE_FALLING && board_squares[d->row][d->column].value<0) {
            result+=start_or_extend_die_sink(i,player);
            if(chain<d->chain_extension_count && d->chain_extension_count<1000)chain=d->chain_extension_count;
            dx=x-d->column;
            if(dx<0)dx=-dx;
            dy=y-d->row;
            start_die_spark_particle(i,(dx+(dy<0?-dy:dy))*5);
        }
    }
    if(ginfo.mode!=GAME_MODE_BATTLE) {
        for(i=player_config->object_count-1,d=&dice_pool[i];i>=0;i--,d--) {
            if(d->state>=DIE_STATE_FALLING && board_squares[d->row][d->column].value<0) {
                if(chain<d->chain_extension_count && d->chain_extension_count<1000)chain=d->chain_extension_count;
            }
        }
        for(i=player_config->object_count-1,d=&dice_pool[i];i>=0;i--,d--) {
            if(d->state>=DIE_STATE_FALLING && board_squares[d->row][d->column].value<0)
                d->chain_extension_count=chain;
        }
    }
    if(chain) {
        set_player_animation(player,(chain-1)%5+6,120);
        if(ginfo.mode!=GAME_MODE_BATTLE) {
            voice=chain%100;
            if(voice>=45 && voice%10==0)play_demo_sound_at_player(41,ginfo.sound_volume,99,player);
            else if(voice>=36) {dx=voice-36; dx=dx<0?0:(dx>5?5:dx);play_demo_sound_at_player(45,ginfo.sound_volume,dx,player);}
            else if(voice>=31) {dx=voice-31; dx=dx<0?0:(dx>5?5:dx);play_demo_sound_at_player(41,ginfo.sound_volume,dx,player);}
            else if(voice==0)play_demo_sound_at_player(50,ginfo.sound_volume,99,player);
            else if(voice==1)play_demo_sound_at_player(36,ginfo.sound_volume,99,player);
            else if(voice==2)play_demo_sound_at_player(37,ginfo.sound_volume,99,player);
            else if(voice==3)play_demo_sound_at_player(38,ginfo.sound_volume,99,player);
            else if(voice==4)play_demo_sound_at_player(42,ginfo.sound_volume,99,player);
            else if(voice==5)play_demo_sound_at_player(39,ginfo.sound_volume,99,player);
            else {
                switch((voice-1)/5) {
                case CHAIN_VOICE_SIX_TO_TEN:play_demo_sound_at_player(46,ginfo.sound_volume,99,player);delay=10;break;
                case CHAIN_VOICE_ELEVEN_TO_FIFTEEN:play_demo_sound_at_player(43,ginfo.sound_volume,99,player);delay=14;break;
                case CHAIN_VOICE_SIXTEEN_TO_TWENTY:play_demo_sound_at_player(40,ginfo.sound_volume,99,player);delay=16;break;
                case CHAIN_VOICE_TWENTY_ONE_TO_TWENTY_FIVE:play_demo_sound_at_player(44,ginfo.sound_volume,99,player);delay=18;break;
                case CHAIN_VOICE_TWENTY_SIX_TO_THIRTY:
                    switch(voice%5) {
                    case CHAIN_VOICE_FIRST:play_demo_sound_at_player(36,ginfo.sound_volume,99,player);delay=18;break;
                    case CHAIN_VOICE_SECOND:play_demo_sound_at_player(37,ginfo.sound_volume,99,player);delay=20;break;
                    case CHAIN_VOICE_THIRD:play_demo_sound_at_player(38,ginfo.sound_volume,99,player);delay=20;break;
                    case CHAIN_VOICE_FOURTH:play_demo_sound_at_player(42,ginfo.sound_volume,99,player);delay=18;break;
                    case CHAIN_VOICE_FIFTH:play_demo_sound_at_player(39,ginfo.sound_volume,99,player);delay=20;break;
                    }
                    break;
                }
                switch(voice%5) {
                case CHAIN_VOICE_FIRST:schedule_sound_at_player_position(36,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_SECOND:schedule_sound_at_player_position(37,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_THIRD:schedule_sound_at_player_position(38,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_FOURTH:schedule_sound_at_player_position(42,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_FIFTH:schedule_sound_at_player_position(39,ginfo.sound_volume,99,player,delay);break;
                }
            }
            if(ginfo.mode==GAME_MODE_TRIAL)show_chain_count_panel(chain,player);
        }
    }
    players[player].combo=chain;
    if(players[player].best_chain<chain)players[player].best_chain=chain;
    return result;
}

/* Visit a connected group, retaining the game's signed cell markers. */
int mark_and_count_connected_dice(int x,int y,int count,int group)
{
    int entity=board_squares[y][x].dice;
    if(board_squares[y][x].value<0 ||
       (dice_pool[entity].state==DIE_STATE_FALLING && (dice_pool[entity].object.attribute&0x40000000)))
        return count-1;
    board_squares[y][x].value=-board_squares[y][x].value;
    if(y>0 && board_squares[y-1][x].value/1000==group)
        count=mark_and_count_connected_dice(x,y-1,count+1,group);
    if(y<player_config->depth-1 && board_squares[y+1][x].value/1000==group)
        count=mark_and_count_connected_dice(x,y+1,count+1,group);
    if(x>0 && board_squares[y][x-1].value/1000==group)
        count=mark_and_count_connected_dice(x-1,y,count+1,group);
    if(x<player_config->width-1 && board_squares[y][x+1].value/1000==group)
        count=mark_and_count_connected_dice(x+1,y,count+1,group);
    return count;
}

/* Resolve a connected cell group and its mode-specific player effects. */

int resolve_dice_group_match(int player,int x,int y)
{
    int group=board_squares[y][x].value/1000;
    int count,result,score,amount,other,action;
    if(group==1) {
        if(!any_adjacent_cell_matches_die_state(x,y,-1))return 0;
        result=clear_eligible_ones_and_announce(player);
        if(result>0)start_die_digit_effect(board_squares[y][x].dice,1,result,player);
        return 1;
    }
    count=mark_and_count_connected_dice(x,y,1,group);
    if(count>=group) {
        result=activate_marked_dice_and_announce_chain(player,x,y);
        if(ginfo.mode==GAME_MODE_WARS) {
            if(!result)dispatch_die_score_or_damage_popups(board_squares[y][x].dice,group*count,player,5);
        } else if(ginfo.mode==GAME_MODE_TRIAL) {
            score=group*count*(players[player].combo+1);
            dispatch_die_score_or_damage_popups(board_squares[y][x].dice,score,player,5);
            if(players[player].best_match_score<score)players[player].best_match_score=score;
        }
        if(count>=group+1 || result)
            start_die_digit_effect(board_squares[y][x].dice,group*count,players[player].combo+1,player);
        if(ginfo.mode==GAME_MODE_BATTLE) {
            amount=reserve_player_face_slot(player,group);
            if(amount) {
                start_or_retarget_player_slot_message(board_squares[y][x].dice,group,amount,player);
                other=!player;
                action=find_player_face_slot(other,group);
                if(action) {
                    trigger_player_slot_hud_alert(other,action);
                    players[!player].mode_counters[action]=0;
                }
            }
        }
        play_tracked_sound_at_die_position(17,ginfo.sound_volume,count-group,board_squares[y][x].dice);
    }
    normalize_board_cell_values();
    return count;
}

void reset_player_at_board_cell(int player,int x,int y)
{
    int die=board_squares[y][x].dice;
    players[player].active=99;
    players[player].score=0;
    players[player].step=display_state.speed;
    players[player].cpu=0;
    players[player].animation=0;
    players[player].column=players[player].target_x=x;
    players[player].row=players[player].target_y=y;
    players[player].object.attribute=0;
    if(die>=0 && dice_pool[die].state<=DIE_STATE_STANDING && dice_pool[die].state>=DIE_STATE_FALLING)
        players[player].ridden_die_index=die;
    else players[player].ridden_die_index=-1;
    players[player].rotation.vx=0;
    players[player].rotation.vy=0;
    players[player].rotation.vz=0;
    players[player].coordinate.coord.t[0]=x*1060+530;
    players[player].coordinate.coord.t[2]=y*1060+530;
    if(die<0)players[player].coordinate.coord.t[1]=1000;
    else players[player].coordinate.coord.t[1]=dice_pool[die].coordinate.coord.t[1]-500;
    apply_rotation_to_coordinate(&players[player].rotation,&players[player].coordinate);
    GsGetLws(players[player].object.coord2,&players[player].world,&players[player].screen);
}

/* Select the player model from pad input, advancing the four-model cycle every five frames. */
void update_player_model_from_input(int player)
{
    if(!get_player_pad_state(player)) {
        if(player_pad_just_released(player,0xf000))
            GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],5);
    } else {
        if(ginfo.frame%20==0)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],14);
        else if(ginfo.frame%20==5)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],15);
        else if(ginfo.frame%20==10)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],16);
        else if(ginfo.frame%20==15)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],17);
    }
}

/* Places the five players on their start dice at the start of a round: object, rotation, counts,
   flags and scores.  In mode 0 (except kind 2) and mode 3 the player other than active_player is
   switched off; when player 1 is the active one it takes over player 0's start position. */
void initialize_round_players(void)
{
    int i, j;
    u_long tmd = 0x8002400c;
    for(i=0;i<5;i++) {
        GsLinkObject4(tmd, (GsDOBJ2 *)&players[i], i + player_config->offset);
        players[i].object.coord2 = &players[i].coordinate;
        GsInitCoordinate2(0, &players[i].coordinate);
        players[i].rotation.vx = 0;
        players[i].rotation.vz = 0;
        if(ginfo.mode==GAME_MODE_BATTLE)
            players[i].rotation.vy = (i<<11)+2560;
        else if(ginfo.mode==GAME_MODE_TRIAL && player_config->kind==2)
            players[i].rotation.vy = (i==0?4608:2560);
        else
            players[i].rotation.vy = 0;
        player_target_angle[i] = players[i].rotation.vy;
        players[i].coordinate.coord.t[0] = dice_pool[i].coordinate.coord.t[0];
        players[i].coordinate.coord.t[1] = 0;
        players[i].coordinate.coord.t[2] = dice_pool[i].coordinate.coord.t[2];
        apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate);
        GsGetLws(players[i].object.coord2, &players[i].world, &players[i].screen);
        clear_older_player_input_history(i);
        if(ginfo.mode==GAME_MODE_BATTLE) {
            if(players[i].mode_counters[0]<3 || players[i].mode_counters[0]>6)
                players[i].mode_counters[0]=6;
            for(j=1;j<7;j++) {
                if(players[i].mode_counters[0]>=j)
                    players[i].mode_counters[j]=0;
                else
                    players[i].mode_counters[j]=7;
            }
        } else {
            for(j=0;j<7;j++)
                players[i].mode_counters[j]=0;
        }
        players[i].column = players[i].target_x = dice_pool[i].column;
        players[i].row = players[i].target_y = dice_pool[i].row;
        players[i].ridden_die_index = i;
        players[i].score = 0;
        players[i].step = display_state.speed;
        players[i].animation = 0;
        if(ginfo.mode!=GAME_MODE_BATTLE && ginfo.mode!=GAME_MODE_WARS)
            players[i].cpu = 0;
        if(i < player_config->player_count) {
            players[i].active = 99;
            if(ginfo.mode==GAME_MODE_WARS)
                players[i].object.attribute |= 0x40;
            else
                players[i].object.attribute = 0;
        } else {
            players[i].active = 0;
            players[i].object.attribute |= 0x80000000;
        }
        if(ginfo.mode==GAME_MODE_TRIAL && player_config->kind!=2) {
            players[!active_player].active = 0;
            players[!active_player].object.attribute |= 0x80000000;
            if(active_player==i && i==1) {
                players[active_player].ridden_die_index = 0;
                players[active_player].column = players[active_player].target_x = dice_pool[0].column;
                players[active_player].row = players[active_player].target_y = dice_pool[0].row;
                players[active_player].coordinate = players[0].coordinate;
                players[i].rotation = players[0].rotation;
            }
        } else if(ginfo.mode==GAME_MODE_PUZZLE) {
            players[!active_player].active = 0;
            players[!active_player].object.attribute |= 0x80000000;
        }
        players[i].best_chain = 0;
        players[i].combo = 0;
        players[i].best_match_score = 0;
        players[i].alert = 0;
    }
}

/* Detach each active rider from the die and play the dismount cue for that player. */
void detach_players_from_die_with_sound(int entity)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0 && players[i].ridden_die_index == entity) {
            players[i].ridden_die_index = -1;
            play_demo_sound_at_player(57, ginfo.sound_volume, 99, i);
            set_player_animation(i, 20, 10);
        }
    }
}

/* Attach all active players occupying the cell to the supplied die. */
void attach_players_at_cell_to_die(int entity, int x, int y)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].active > 0 && players[i].column == x && players[i].row == y)
            players[i].ridden_die_index = entity;
}

/* Compare current cell coordinates regardless of whether the player is active. */
int player_is_at_cell(int player, int x, int y)
{
    if (players[player].column == x && players[player].row == y) return 1;
    return 0;
}

/* Return whether any active player blocks placement at this board cell. */
int any_active_player_blocks_cell(int x, int y)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].active > 0 && player_is_at_cell(i, x, y)) return 1;
    return 0;
}

/* Ground players block only their own cell; riders block cells within the supplied Manhattan radius. */
int cell_has_ground_player_or_nearby_rider(int x, int y, int radius)
{
    int i, dx, dy;
    for (i = 0; i < player_config->player_count; i++) {
        if (players[i].active > 0) {
            if (players[i].ridden_die_index < 0) {
                if (x == players[i].column && y == players[i].row) return 1;
            } else {
                dx = players[i].column - x;
                if (dx < 0) dx = -dx;
                dy = players[i].row - y;
                if (dx + (dy < 0 ? -dy : dy) <= radius) return 1;
            }
        }
    }
    return 0;
}

/* An active ground player is enclosed when its cell has no die and every on-board cardinal neighbor contains an idle die. */
int is_ground_player_enclosed_by_idle_dice(int player)
{
    int x = players[player].column;
    int y = players[player].row;
    int n;

    if (players[player].ridden_die_index >= 0 || players[player].active <= 0) return 0;
    n = board_squares[y][x].dice;
    if (n >= 0) return 0;
    if (y > 0) {
        n = board_squares[y-1][x].dice;
        if (n < 0 || dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (x > 0) {
        n = board_squares[y][x-1].dice;
        if (n < 0 || dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (y < player_config->depth-1) {
        n = board_squares[y+1][x].dice;
        if (n < 0 || dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    if (x < player_config->width-1) {
        n = board_squares[y][x+1].dice;
        if (n < 0 || dice_pool[n].state != DIE_STATE_STANDING) return 0;
    }
    return 1;
}

/* Check for an active ground player with no zero-valued cell among the cardinal positions tested at distances one and two. */
int ground_player_has_no_open_cardinal_cell_within_two(int player)
{
    int x = players[player].column;
    int y = players[player].row;

    if (players[player].ridden_die_index >= 0 || players[player].active <= 0) return 0;
    if ((y > 0 && board_squares[y - 1][x].value == 0) ||
        (y >= 2 && board_squares[y - 2][x].value == 0) ||
        (x > 0 && board_squares[y][x - 1].value == 0) ||
        (x >= 2 && board_squares[y][x - 2].value == 0))
        return 0;
    if ((y <= player_config->depth - 1 && board_squares[y + 1][x].value == 0) ||
        (y <= player_config->depth - 2 && board_squares[y + 2][x].value == 0))
        return 0;
    if ((x <= player_config->width - 1 && board_squares[y][x + 1].value == 0) ||
        (x <= player_config->width - 2 && board_squares[y][x + 2].value == 0))
        return 0;
    return 1;
}

/* Place the returning player on an available idle die, creating a die in an empty cell if necessary. */
void reenter_player_on_available_die(int player)
{
    int i,x,y;
    if(player_config->kind==1)return;
    if(ginfo.active_players==1)ginfo.active_players=2;
    ginfo.high=0;
    player_config->kind=2;
    if(player_config->theme==19) {
        player_config->theme=rand()%18+1;
        init_board_geometry_and_theme(player_config->width,player_config->depth);
        initialize_board_wall_geometry();
    }
    for(i=0;i<player_config->object_count;i++) {
        if(dice_pool[i].state==DIE_STATE_STANDING && find_active_player_riding_die(i)<0) {
            reset_player_at_board_cell(player,dice_pool[i].column,dice_pool[i].row);
            return;
        }
    }
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value==0) {
            for(i=0;i<player_config->object_count;i++)if(dice_pool[i].state==DIE_STATE_UNUSED)break;
            reset_player_at_board_cell(player,x,y);
            place_die_with_orientation(i,x,y,random_resource_orientation(0));
            return;
        }
    }
}

/* Advance the spinning removal animation. Once hidden, report completion and handle mode-specific button sounds. */
int update_player_removal_animation(int player)
{
    if(players[player].object.attribute&0x80000000) {
        if(player_pad_just_pressed(player,DD_PAD_CONFIRM) && ginfo.mode==GAME_MODE_WARS)
            play_demo_sound_at_player(48,ginfo.sound_volume/2,99,player);
        else if(player_pad_just_pressed(player,DD_PAD_CANCEL) && ginfo.mode==GAME_MODE_WARS)
            play_demo_sound_at_player(59,ginfo.sound_volume/2,99,player);
        return 1;
    }
    players[player].coordinate.coord.t[1]-=50;
    players[player].rotation.vy+=64;
    if(players[player].coordinate.coord.t[1]<-5000)
        players[player].object.attribute|=0x80000000;
    apply_rotation_to_coordinate(&players[player].rotation,&players[player].coordinate);
    return 0;
}

void eliminate_player(int player)
{
    play_demo_sound_at_player(60, ginfo.sound_volume * 2 / 3, 99, player);
    players[player].column = players[player].row = -1;
    players[player].target_x = players[player].target_y = -1;
    players[player].active = 0;
    players[player].object.attribute |= 0x40000000;
    ginfo.active_players--;
}

/* Apply a die event to other unmounted players at a board cell. */

void apply_die_impact_to_ground_players(int entity,int x,int y)
{
    int i,same,action,amount,other;
    int face=dice_pool[entity].face;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0 && i!=dice_pool[entity].color && players[i].ridden_die_index<0) {
            same=players[i].column==x && players[i].row==y;
            if(same) {
                if(players[dice_pool[entity].color].ridden_die_index==entity) {
                    set_player_animation(i,14,15);
                    play_demo_sound_at_player(58,ginfo.sound_volume,99,i);
                } else play_demo_sound_at_player(54,ginfo.sound_volume,99,i);
                if(dice_pool[entity].model_index!=DIE_MODEL_HAZARD)start_front_digit_effect(entity,face,240,i);
                if(dice_pool[entity].model_index==DIE_MODEL_HAZARD)eliminate_player(i);
                else if(ginfo.mode==GAME_MODE_WARS)health_pending[i]-=face;
                else if(ginfo.mode==GAME_MODE_BATTLE) {
                    action=find_player_face_slot(i,face);
                    if(action) {
                        trigger_player_slot_hud_alert(i,action);
                        other=!i;
                        amount=reserve_player_face_slot(other,face);
                        if(amount)start_or_retarget_player_slot_message(entity,face,amount,other);
                        players[i].mode_counters[action]=0;
                    }
                }
            }
        }
    }
}

/* Run the player handler for each active rider of this die. */
void process_active_die_riders(int entity)
{
    int i;
    for (i = 0; i < player_config->player_count; i++)
        if (players[i].ridden_die_index == entity && players[i].active != 0) adjust_player_position_to_die_or_ground(i);
}

/* For states 1, 2, 3 and 4, place the matching player on the -Z, -X, +Z and +X sides respectively. Other players occupy the opposite side with extra clearance. */
void position_player_by_moving_die(int entity, int player)
{
    if (dice_pool[entity].color == player) {
        switch (dice_pool[entity].state) {
        case DIE_STATE_ROLL_DOWN: players[player].coordinate.coord.t[2] = dice_pool[entity].coordinate.coord.t[2] - 531; break;
        case DIE_STATE_ROLL_UP: players[player].coordinate.coord.t[2] = dice_pool[entity].coordinate.coord.t[2] + 530; break;
        case DIE_STATE_ROLL_RIGHT: players[player].coordinate.coord.t[0] = dice_pool[entity].coordinate.coord.t[0] - 531; break;
        case DIE_STATE_ROLL_LEFT: players[player].coordinate.coord.t[0] = dice_pool[entity].coordinate.coord.t[0] + 530; break;
        }
    } else {
        switch (dice_pool[entity].state) {
        case DIE_STATE_ROLL_DOWN: players[player].coordinate.coord.t[2] = dice_pool[entity].coordinate.coord.t[2] + 530 + display_state.speed; break;
        case DIE_STATE_ROLL_UP: players[player].coordinate.coord.t[2] = -(display_state.speed + 530) + dice_pool[entity].coordinate.coord.t[2] - 1; break;
        case DIE_STATE_ROLL_RIGHT: players[player].coordinate.coord.t[0] = dice_pool[entity].coordinate.coord.t[0] + 530 + display_state.speed; break;
        case DIE_STATE_ROLL_LEFT: players[player].coordinate.coord.t[0] = -(display_state.speed + 530) + dice_pool[entity].coordinate.coord.t[0] - 1; break;
        }
    }
}

/* Check players alongside a moving die. */
#define DIE_ABS(x) ((x)<0?-(x):(x))

void resolve_moving_die_contacts(int entity)
{
    int i, distance, limit;
    for(i=0;i<player_config->player_count;i++) {
        if(players[i].active>0) {
            if(dice_pool[entity].color==i) {
                if(dice_pool[entity].model_index!=DIE_MODEL_ICE)position_player_by_moving_die(entity,i);
            } else if(players[i].ridden_die_index<0) {
                if(dice_pool[entity].state==DIE_STATE_ROLL_DOWN || dice_pool[entity].state==DIE_STATE_ROLL_UP) {
                    if(players[i].column==dice_pool[entity].column) {
                        distance=players[i].row-dice_pool[entity].row;
                        if(DIE_ABS(distance)==1) {
                            limit=display_state.speed+530;
                            distance=players[i].coordinate.coord.t[2]-dice_pool[entity].coordinate.coord.t[2];
                            if(DIE_ABS(distance)<limit)position_player_by_moving_die(entity,i);
                        }
                    }
                } else {
                    if(players[i].row==dice_pool[entity].row) {
                        distance=players[i].column-dice_pool[entity].column;
                        if(DIE_ABS(distance)==1) {
                            limit=display_state.speed+530;
                            distance=players[i].coordinate.coord.t[0]-dice_pool[entity].coordinate.coord.t[0];
                            if(DIE_ABS(distance)<limit)position_player_by_moving_die(entity,i);
                        }
                    }
                }
            }
        }
    }
}

/* Set or clear the requested object attribute bits for all configured players. */
void set_player_flags(unsigned int mask, int set)
{
    int i;
    for (i = 0; i < player_config->player_count; i++) {
        if (set) players[i].object.attribute |= mask;
        else players[i].object.attribute &= ~mask;
    }
}

#if !DD_PAL_ATTRACT
/* Clear all thirteen manual-menu notice indicators. */
void clear_manual_notice_flags(void)
{
    int i;
    for (i = 0; i < 13; i++) player_values[i] = 0;
}
#endif
