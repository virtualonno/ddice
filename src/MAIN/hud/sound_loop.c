/* Sound effects, delayed playback and looping voices. */
#include "dd/sound.h"
#include "dd/player.h"
#include <stdio.h>
#include <sys/types.h>
#include <libsnd.h>
#include "dd/tim_slots.h"
#include "dd/state.h"
#include "dd/dice.h"

/* Program, tone, note and fine-tuning values for the game's sound effects. */
struct SOUND_PARAMETER sound_parameters[82] = {
    {0,0,50,59}, {0,1,52,57}, {0,2,53,59}, {0,3,54,57},
    {0,4,57,59}, {0,5,59,62}, {0,6,60,69}, {0,7,60,49},
    {0,8,62,69}, {0,9,62,49},
    {1,0,48,59}, {1,1,50,59}, {1,2,52,59}, {1,3,53,59},
    {1,4,55,59}, {1,5,57,57}, {1,6,59,57}, {1,7,60,59},
    {1,8,62,57}, {1,9,64,59}, {1,10,65,57}, {1,11,67,59},
    {1,12,69,59}, {1,13,71,59}, {1,14,72,59},
    {2,0,48,59}, {2,1,50,59}, {2,2,52,59}, {2,3,53,59},
    {2,4,55,59}, {2,5,57,59}, {2,6,59,59}, {2,7,60,59},
    {2,8,61,59}, {2,9,64,57}, {2,10,65,59},
    {3,0,48,59}, {3,1,50,59}, {3,2,52,59}, {3,3,53,59},
    {3,4,55,59}, {3,5,57,59}, {3,6,59,59}, {3,7,60,59},
    {3,8,62,59}, {3,9,64,59}, {3,10,65,59}, {3,11,67,59},
    {4,0,60,59}, {4,1,62,59}, {4,2,64,59}, {4,3,65,59},
    {4,4,67,59}, {4,5,69,59},
    {5,0,48,59}, {5,1,50,59}, {5,2,52,59}, {5,3,53,59},
    {5,4,55,59}, {5,5,57,59}, {5,6,59,57}, {5,7,60,59},
    {5,8,62,59},
    {6,0,60,59}, {6,1,62,59}, {6,2,64,59}, {6,3,65,59},
    {6,4,67,59}, {6,5,69,59}, {6,6,71,59}, {6,7,72,59},
    {6,8,74,59}
};
struct DELAYED_SOUND sound_delays[5];
short sound_voices[100][2];
struct SOUND_LOOP scloop[2];
short sound_vab = 0;
short sound_left_voice = 0;
short sound_right_voice = 0;

void init_sound_system(void)
{
    SsInitHot();
    sound_vab = SsVabOpenHead((unsigned char *)SPU_VAB_HEAD_ADDR, 0);
    SsVabFakeBody(0);
    SsSetTableSize((char *)scloop, 0, 0);
    SsSetTickMode(2);
}
void start_sound_with_reverb(void)
{
    SsStart();
    SsUtSetReverbType(4);
    SsUtReverbOn();
}
void set_master_volume_and_reverb(short volume)
{
    SsSetMVol(volume,volume);
    SsUtSetReverbFeedback(0);
    SsUtSetReverbDelay(0);
    SsUtSetReverbDepth(15,15);
    SsSetRVol(8,8);
}
void configure_serial_audio_input(unsigned char mode)
{
    SsSetSerialAttr(0,0,mode);
    SsSetSerialAttr(0,1,0);
}
void play_demo_sound_effect(int sound)
{
    SsUtKeyOn(sound_vab, sound_parameters[sound].program, sound_parameters[sound].tone,
        sound_parameters[sound].note, sound_parameters[sound].fine,
        ginfo.sound_volume, ginfo.sound_volume);
}
void play_demo_sound_at_volume(int sound, int volume_arg)
{
    short volume = volume_arg;
    volume = volume < 0 ? 0 : volume > 127 ? 127 : volume;
    SsUtKeyOn(sound_vab, sound_parameters[sound].program, sound_parameters[sound].tone,
        sound_parameters[sound].note, sound_parameters[sound].fine, volume,volume);
}
void play_stereo_sound_effect_with_pitch(int sound, int left_arg, int right_arg, int pitch_arg)
{
    short left = left_arg;
    short right = right_arg;
    short pitch = pitch_arg;
    left = left < 0 ? 0 : left > 127 ? 127 : left;
    right = right < 0 ? 0 : right > 127 ? 127 : right;
    if(SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
        sound_parameters[sound].note+pitch,sound_parameters[sound].fine,left,right)==scloop[0].voice)
        restart_score_sound_loop();
}
void play_demo_sound_at_player(sound, base, pitch, player)
int sound;
short base, pitch, player;
{
    short left,right,volume=base,offset;
    int pan,depth;
    if(volume>0) {
        pan=get_player_screen_x(player)/10;
        depth=get_player_screen_y(player)/8;
        left=volume+depth-pan;
        right=pan+(volume+depth);
        if(pitch==99) {
            left+=10; right+=10;
            switch(player) {
            case PLAYER_SLOT_FIRST: offset=0; break;
            case PLAYER_SLOT_SECOND: offset=2; break;
            case PLAYER_SLOT_THIRD: offset=-2; break;
            case PLAYER_SLOT_FOURTH: offset=1; break;
            case PLAYER_SLOT_FIFTH: offset=-4; break;
            }
        } else offset=pitch;
        left = left < 0 ? 0 : left > base+32 ? base+32 : left;
        right = right < 0 ? 0 : right > base+32 ? base+32 : right;
        if(SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
            sound_parameters[sound].note+offset,sound_parameters[sound].fine,left,right)==scloop[0].voice)
            restart_score_sound_loop();
    }
}
void clear_delayed_sounds(void)
{
    int i; for(i=0;i<5;i++) sound_delays[i].delay=-1;
}
void schedule_sound_at_player_position(sound, base, pitch, player, delay)
int sound;
short base, pitch, player, delay;
{
    short left,right,volume=base,offset;
    int pan,depth;
    if(volume>0) {
        pan=get_player_screen_x(player)/10;
        depth=get_player_screen_y(player)/8;
        left=volume+depth-pan;
        right=pan+(volume+depth);
        if(pitch==99) {
            left+=10; right+=10;
            switch(player) {
            case PLAYER_SLOT_FIRST: offset=0; break;
            case PLAYER_SLOT_SECOND: offset=2; break;
            case PLAYER_SLOT_THIRD: offset=-2; break;
            case PLAYER_SLOT_FOURTH: offset=1; break;
            case PLAYER_SLOT_FIFTH: offset=-4; break;
            }
        } else offset=pitch;
        left = left < 0 ? 0 : left > base+32 ? base+32 : left;
        right = right < 0 ? 0 : right > base+32 ? base+32 : right;
        sound_delays[player].delay=delay;
        sound_delays[player].vab=sound_vab;
        sound_delays[player].program=sound_parameters[sound].program;
        sound_delays[player].tone=sound_parameters[sound].tone;
        sound_delays[player].note=sound_parameters[sound].note+offset;
        sound_delays[player].fine=sound_parameters[sound].fine;
        sound_delays[player].left=left;
        sound_delays[player].right=right;
    }
}
void update_delayed_sounds(void)
{
    int i;
    for(i=0;i<player_config->player_count;i++) {
        if(sound_delays[i].delay>=0) {
            if(sound_delays[i].delay==0) {
                if(SsUtKeyOn(sound_delays[i].vab,sound_delays[i].program,
                    sound_delays[i].tone,sound_delays[i].note,sound_delays[i].fine,
                    sound_delays[i].left,sound_delays[i].right)==scloop[0].voice)
                    restart_score_sound_loop();
            }
            sound_delays[i].delay--;
            if(ginfo.mode==GAME_MODE_WARS) sound_delays[i].delay--;
        }
    }
}
void play_tracked_sound_at_die_position(sound, base, pitch, player)
int sound;
short base, pitch, player;
{
    short left,right,volume=base;
    int pan,depth;
    if(volume>0) {
        pan=(board_squares[dice_pool[player].row][dice_pool[player].column].small.x0+board_squares[dice_pool[player].row][dice_pool[player].column].small.x3)/20;
        depth=(board_squares[dice_pool[player].row][dice_pool[player].column].small.y0+board_squares[dice_pool[player].row][dice_pool[player].column].small.y3)/16;
        left=volume+depth-pan;
        right=pan+(volume+depth);
        left = left < 0 ? 0 : left > base+32 ? base+32 : left;
        right = right < 0 ? 0 : right > base+32 ? base+32 : right;
        pitch = pitch < 0 ? 0 : pitch > 20 ? 20 : pitch;
        sound_voices[player][1]=SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
            sound_parameters[sound].note+pitch,sound_parameters[sound].fine,left,right);
        if(sound_voices[player][1]==-1) sound_voices[player][0]=-1;
        else sound_voices[player][0]=sound;
        if(sound_voices[player][1]==scloop[0].voice) restart_score_sound_loop();
    }
}
void stop_tracked_die_sound(int player_arg)
{
    short player = player_arg;
    if(sound_voices[player][0]!=-1 && sound_voices[player][1]!=scloop[0].voice) {
        SsUtKeyOffV(sound_voices[player][1]);
        sound_voices[player][0]=-1;
    }
}
void init_sound_loops(void)
{
    int i;
    stop_all_spu_voices();
    for (i = 0; i < 100; i++) sound_voices[i][0] = -1;
    scloop[1].sound = -1;
    scloop[0].sound = -1;
    scloop[1].voice = -2;
    scloop[0].voice = -2;
}
void print_sound_loop(void)
{
    printf("scloop.vc:%d   scloop.sound:%d\n", scloop[0].voice, scloop[0].sound);
}
void start_demo_sound_loop_if_changed(int sound,int volume_arg,int pitch_arg,int loop_arg)
{
    short volume = volume_arg;
    short pitch = pitch_arg;
    short loop = loop_arg;
    if(scloop[loop].sound!=sound) {
        scloop[loop].voice=SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
            sound_parameters[sound].note+pitch,sound_parameters[sound].fine,volume,volume);
        if(scloop[loop].voice==-1) scloop[loop].sound=-1;
        else scloop[loop].sound=sound;
    }
}
void restart_score_sound_loop(void)
{
    int sound=12;
    int volume=ginfo.sound_volume/3;
    scloop[0].voice=SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
        sound_parameters[sound].note,sound_parameters[sound].fine,volume,volume);
    if(scloop[0].voice==-1) scloop[0].sound=-1;
    else scloop[0].sound=12;
}
void stop_demo_sound_loop(short loop)
{
    if(scloop[loop].sound!=-1) {
        if(scloop[loop].voice>=0) SsUtKeyOffV(scloop[loop].voice);
        scloop[loop].voice=-2;
        scloop[loop].sound=-1;
    }
}
void mute_sound_loops_and_die_voices(void)
{
    int i;
    if(scloop[0].voice>=0) SsUtSetVVol(scloop[0].voice,0,0);
    if(scloop[1].voice>=0) SsUtSetVVol(scloop[1].voice,0,0);
    for(i=0;i<100;i++) SsUtSetVVol(sound_voices[i][1],0,0);
}
void restore_sound_loop_and_die_volumes(void)
{
    int i;
    if(scloop[0].sound!=-1) SsUtSetVVol(scloop[0].voice,ginfo.sound_volume/3,ginfo.sound_volume/3);
    if(scloop[1].sound!=-1) SsUtSetVVol(scloop[1].voice,ginfo.sound_volume/3,ginfo.sound_volume/3);
    for(i=0;i<100;i++) if(sound_voices[i][0]!=-1)
        SsUtSetVVol(sound_voices[i][1],ginfo.sound_volume/2,ginfo.sound_volume/2);
}
void start_left_sound_voice(int sound,int volume_arg)
{
    short volume = volume_arg;
    sound_left_voice=SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
        sound_parameters[sound].note,sound_parameters[sound].fine,volume,volume);
}
void stop_left_sound_voice(void) { SsUtKeyOffV(sound_left_voice); }
void start_right_sound_voice(int sound,int volume_arg)
{
    short volume = volume_arg;
    sound_right_voice=SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
        sound_parameters[sound].note,sound_parameters[sound].fine,volume,volume);
}
void stop_right_sound_voice(void) { SsUtKeyOffV(sound_right_voice); }
void fade_out_paired_sound_voices(int volume_arg,int time_arg)
{
    short volume = volume_arg;
    short time = time_arg;
    SsUtAutoVol(sound_left_voice,volume,0,time);
    SsUtAutoVol(sound_right_voice,volume,0,time);
}
void set_paired_sound_stereo_volume(int volume_arg)
{
    short volume = volume_arg;
    SsUtSetVVol(sound_left_voice,volume,0);
    SsUtSetVVol(sound_right_voice,0,volume);
}
void play_sound_at_die_position(sound, base, pitch, player)
int sound;
short base, pitch, player;
{
    short left,right,volume=base;
    int pan,depth;
    if(volume>0) {
        pan=(board_squares[dice_pool[player].row][dice_pool[player].column].small.x0+board_squares[dice_pool[player].row][dice_pool[player].column].small.x3)/20;
        depth=(board_squares[dice_pool[player].row][dice_pool[player].column].small.y0+board_squares[dice_pool[player].row][dice_pool[player].column].small.y3)/16;
        left=volume+depth-pan;
        right=pan+(volume+depth);
        left = left < 0 ? 0 : left > base+32 ? base+32 : left;
        right = right < 0 ? 0 : right > base+32 ? base+32 : right;
        pitch = pitch < 0 ? 0 : pitch > 20 ? 20 : pitch;
        if(SsUtKeyOn(sound_vab,sound_parameters[sound].program,sound_parameters[sound].tone,
            sound_parameters[sound].note+pitch,sound_parameters[sound].fine,left,right)==scloop[0].voice)
            restart_score_sound_loop();
    }
}
void stop_all_spu_voices(void)
{
    int i;
    for(i=0;i<24;i++) SsUtKeyOffV(i);
}
void shutdown_sound_system(void)
{
    SsVabClose(sound_vab);
    SsEnd();
    SsQuit();
}
