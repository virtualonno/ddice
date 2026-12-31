#include "dd/dice.h"
#include "dd/state.h"
#include "dd/cd.h"
#include "dd/hud.h"
#include "dd/player.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/menus.h"
#include "dd/sound.h"

/* Run the four preliminary steps in order before validating persistent settings. */
void demo_run_prevalidation_steps(void)
{
    clamp_mode_config_zero();
    clamp_mode_config_one();
    clamp_mode_preset_two();
    normalize_mode_preset_three();
}

/* Limits for the existing persistent score records. */

static void demo_clamp_score_records(void)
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

/* Persistent-settings hook, preceding the player routines in this snapshot. */
void demo_persistent_settings_noop(void)
{
}

/* Clamp persistent record values and display settings to their supported ranges. */
static void demo_clamp_records_and_display_settings(void)
{
    demo_clamp_score_records();
    limitRange(display_state.speed,50,99);
    limitRange(display_state.bgm_volume,0,128);
    limitRange(display_state.se_volume,0,127);
    limitRange(display_state.sound_mode,0,16);
    limitRange(display_state.width,280,360);
    limitRange(display_state.height,200,280);
    limitRange(display_state.ready,0,1);
    limitRange(display_state.screen_y,0,6);
}

/* Validate persistent settings before recomputing gallery unlock flags. */
void demo_validate_settings_and_refresh_gallery(void)
{
    demo_run_prevalidation_steps();
    demo_clamp_records_and_display_settings();
    refresh_demo_gallery_unlock_flags();
}

/* Activate a marked group, synchronize its chain, and scale spark delay by four per Manhattan step. */
int demo_activate_marked_dice_and_announce_chain(int player,int x,int y)
{
    int i, chain=0, delay=0, result=0, dx, dy, voice;
    struct DEMO_DICE_MODEL *d;
    for(i=player_config->object_count-1,d=&demo_dice_pool[i];i>=0;i--,d--) {
        if(d->state>=DIE_STATE_FALLING && board_squares[d->row][d->column].value<0) {
            result+=activate_or_extend_sinking_die(i,player);
            if(chain<d->chain_extension_count && d->chain_extension_count<1000)chain=d->chain_extension_count;
            dx=x-d->column;
            if(dx<0)dx=-dx;
            dy=y-d->row;
            start_die_spark_particle(i,(dx+(dy<0?-dy:dy))*4);
        }
    }
    if(ginfo.mode!=GAME_MODE_BATTLE) {
        for(i=player_config->object_count-1,d=&demo_dice_pool[i];i>=0;i--,d--) {
            if(d->state>=DIE_STATE_FALLING && board_squares[d->row][d->column].value<0) {
                if(chain<d->chain_extension_count && d->chain_extension_count<1000)chain=d->chain_extension_count;
            }
        }
        for(i=player_config->object_count-1,d=&demo_dice_pool[i];i>=0;i--,d--) {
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
                case CHAIN_VOICE_FIRST:schedule_demo_sound_at_player(36,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_SECOND:schedule_demo_sound_at_player(37,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_THIRD:schedule_demo_sound_at_player(38,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_FOURTH:schedule_demo_sound_at_player(42,ginfo.sound_volume,99,player,delay);break;
                case CHAIN_VOICE_FIFTH:schedule_demo_sound_at_player(39,ginfo.sound_volume,99,player,delay);break;
                }
            }
            if(ginfo.mode==GAME_MODE_TRIAL)show_chain_count_panel(chain,player);
        }
    }
    players[player].combo=chain;
    if(players[player].best_chain<chain)players[player].best_chain=chain;
    return result;
}

/* Mark matching four-connected cells by negating their values and return the accumulated count, excluding ineligible dice. */
int demo_mark_and_count_connected_dice(int x,int y,int count,int group)
{
    int entity=board_squares[y][x].dice;
    if(board_squares[y][x].value<0 ||
       (demo_dice_pool[entity].state==DIE_STATE_FALLING && (demo_dice_pool[entity].object.attribute&0x40000000)))
        return count-1;
    board_squares[y][x].value=-board_squares[y][x].value;
    if(y>0 && board_squares[y-1][x].value/1000==group)
        count=demo_mark_and_count_connected_dice(x,y-1,count+1,group);
    if(y<player_config->depth-1 && board_squares[y+1][x].value/1000==group)
        count=demo_mark_and_count_connected_dice(x,y+1,count+1,group);
    if(x>0 && board_squares[y][x-1].value/1000==group)
        count=demo_mark_and_count_connected_dice(x-1,y,count+1,group);
    if(x<player_config->width-1 && board_squares[y][x+1].value/1000==group)
        count=demo_mark_and_count_connected_dice(x+1,y,count+1,group);
    return count;
}

/* Resolve the group at a board cell using the special adjacency rule for ones or the face-value threshold for other dice. */
int demo_resolve_die_group_at_cell(int player,int x,int y)
{
    int group=board_squares[y][x].value/1000;
    int count,result,score,amount,other,action;
    if(group==1) {
        if(!demo_any_adjacent_cell_matches_die_state(x,y,-1))return 0;
        result=activate_matching_dice_and_announce_count(player,1);
        if(result>0)demo_start_die_digit_effect(board_squares[y][x].dice,1,result,player);
        return 1;
    }
    count=demo_mark_and_count_connected_dice(x,y,1,group);
    if(count>=group) {
        result=demo_activate_marked_dice_and_announce_chain(player,x,y);
        if(ginfo.mode==GAME_MODE_WARS) {
            if(!result)spawn_die_score_or_damage_popups(board_squares[y][x].dice,group*count,player,5);
        } else if(ginfo.mode==GAME_MODE_TRIAL) {
            score=group*count*(players[player].combo+1);
            spawn_die_score_or_damage_popups(board_squares[y][x].dice,score,player,5);
            if(players[player].best_match_score<score)players[player].best_match_score=score;
        }
        if(count>=group+1 || result)
            demo_start_die_digit_effect(board_squares[y][x].dice,group*count,players[player].combo+1,player);
        if(ginfo.mode==GAME_MODE_BATTLE) {
            amount=reserve_player_face_slot(player,group);
            if(amount) {
                post_or_retarget_player_slot_message(board_squares[y][x].dice,group,amount,player);
                other=!player;
                action=find_player_face_slot(other,group);
                if(action) {
                    start_player_slot_alert_and_sound(other,action);
                    players[!player].mode_counters[action]=0;
                }
            }
        }
        play_demo_tracked_die_sound(17,ginfo.sound_volume,count-group,board_squares[y][x].dice);
    }
    demo_make_board_values_nonnegative();
    return count;
}

void demo_reset_player_at_board_cell(int player, int x, int y)
{
    int die = board_squares[y][x].dice;
    players[player].active = 99;
    players[player].score = 0;
    players[player].step = display_state.speed;
    players[player].cpu = 0;
    players[player].animation = 0;
    players[player].column = players[player].target_x = x;
    players[player].row = players[player].target_y = y;
    players[player].object.attribute = 0;
    if (die >= 0 && demo_dice_pool[die].state <= DIE_STATE_STANDING && demo_dice_pool[die].state >= DIE_STATE_FALLING)
        players[player].ridden_die_index = die;
    else
        players[player].ridden_die_index = -1;
    players[player].rotation.vx = 0;
    players[player].rotation.vy = 0;
    players[player].rotation.vz = 0;
    players[player].coordinate.coord.t[0] = x * 1060 + 530;
    players[player].coordinate.coord.t[2] = y * 1060 + 530;
    if (die < 0)
        players[player].coordinate.coord.t[1] = 1000;
    else
        players[player].coordinate.coord.t[1] = demo_dice_pool[die].coordinate.coord.t[1] - 500;
    demo_apply_rotation_to_coordinate(&players[player].rotation, &players[player].coordinate, DIE_STATE_STANDING);
    GsGetLws(players[player].object.coord2, &players[player].world, &players[player].screen);
}

/* Cycle the player model every five frames during pad input and restore the resting model on release. */
void demo_update_player_model_from_pad(int player)
{
    if(!demo_get_player_pad_state(player)) {
        if(demo_player_pad_just_released(player,0xf000))
            GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],5);
    } else {
        if(ginfo.frame%20==0)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],14);
        else if(ginfo.frame%20==5)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],15);
        else if(ginfo.frame%20==10)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],16);
        else if(ginfo.frame%20==15)GsLinkObject4(0x8002400c,(GsDOBJ2 *)&players[player],17);
    }
}

void demo_init_players(void)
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
        players[i].coordinate.coord.t[0] = demo_dice_pool[i].coordinate.coord.t[0];
        players[i].coordinate.coord.t[1] = 0;
        players[i].coordinate.coord.t[2] = demo_dice_pool[i].coordinate.coord.t[2];
        demo_apply_rotation_to_coordinate(&players[i].rotation, &players[i].coordinate, DIE_STATE_STANDING);
        GsGetLws(players[i].object.coord2, &players[i].world, &players[i].screen);
        clear_demo_older_player_input_history(i);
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
        players[i].column = players[i].target_x = demo_dice_pool[i].column;
        players[i].row = players[i].target_y = demo_dice_pool[i].row;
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
        /* One-player modes hide the other pad's player; the second pad takes
           over the first player's start. */
        if(ginfo.mode==GAME_MODE_TRIAL && player_config->kind!=2) {
            players[active_player?0:1].active = 0;
            players[active_player?0:1].object.attribute |= 0x80000000;
            if(active_player==i && i==1) {
                players[active_player].ridden_die_index = 0;
                players[active_player].column = players[active_player].target_x = demo_dice_pool[0].column;
                players[active_player].row = players[active_player].target_y = demo_dice_pool[0].row;
                players[active_player].coordinate = players[0].coordinate;
                players[i].rotation = players[0].rotation;
            }
        } else if(ginfo.mode==GAME_MODE_PUZZLE) {
            players[active_player?0:1].active = 0;
            players[active_player?0:1].object.attribute |= 0x80000000;
        }
        players[i].best_chain = 0;
        players[i].combo = 0;
        players[i].best_match_score = 0;
        players[i].alert = 0;
    }
}
