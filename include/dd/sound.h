/* Sound bank, SPU voice loops, delayed sound cues, and main/demo audio interfaces. */
#ifndef DD_SOUND_H
#define DD_SOUND_H

struct SOUND_LOOP {
    short sound, voice;
};

struct SOUND_PARAMETER { short program, tone, note, fine; };

struct DELAYED_SOUND { short delay, vab, program, tone, note, fine, left, right; };

extern struct SOUND_LOOP scloop[2];
extern short sound_voices[100][2];

/* Main-game sound system. */
void init_sound_system(void);
void init_gameplay_hud_effects_and_audio(void);
void start_sound_with_reverb(void);
void set_master_volume_and_reverb(short volume);
void configure_serial_audio_input(unsigned char mode);
void clear_delayed_sounds(void);
void schedule_sound_at_player_position(int sound, int base, int pitch, int player, int delay);
void update_delayed_sounds(void);
void play_stereo_sound_effect_with_pitch(int sound, int left, int right, int pitch);
void play_sound_at_die_position(int sound, int base, int pitch, int player);
void play_tracked_sound_at_die_position(int sound, int base, int pitch, int player);
void play_die_sound_for_player(int sound, int player);
void stop_tracked_die_sound(int player);
void detach_players_from_die_with_sound(int die);
void start_die_message_particle_and_sound(int die);
void start_falling_die_shadow_and_sound(int die);
void start_left_sound_voice(int sound, int volume);
void stop_left_sound_voice(void);
void start_right_sound_voice(int sound, int volume);
void stop_right_sound_voice(void);
void fade_out_paired_sound_voices(int volume, int time);
void set_paired_sound_stereo_volume(int volume);
void stop_all_spu_voices(void);
void shutdown_sound_system(void);

/* Shared/attract-mode sound bank, loops, and tracked voices. */
void init_demo_sound_bank(void);
void demo_init_display_effects_and_audio(void);
void start_demo_sound_with_reverb(void);
void set_demo_master_volume_and_reverb(short volume);
void configure_demo_serial_audio_mix(unsigned char mode);
void play_demo_sound_effect(int sound);
void play_demo_sound_at_volume(int sound, int volume);
void play_demo_sound_with_stereo_volume_and_pitch(int sound, int left, int right, int pitch);
void play_demo_sound_at_player(int sound, int base, int pitch, int player);
void play_demo_sound_at_die(int sound, int base, int pitch, int player);
void demo_play_die_relocation_sound(int sound, int player);
void clear_demo_delayed_sounds(void);
void schedule_demo_sound_at_player(int sound, int base, int pitch, int player, int delay);
void update_demo_delayed_sounds(void);
void play_demo_tracked_die_sound(int sound, int base, int pitch, int player);
void stop_demo_tracked_die_sound(int player);
void detach_demo_players_from_die_and_play_sound(int die);
void handle_demo_player_toggle_input_and_sound(int player);
void select_demo_pause_cd_track(int track);
void init_sound_loops(void);
void print_sound_loop(void);
void start_demo_sound_loop_if_changed(int sound, int volume, int pitch, int loop);
void restart_score_sound_loop(void);
void stop_demo_sound_loop(short loop);
void mute_sound_loops_and_die_voices(void);
void restore_sound_loop_and_die_volumes(void);
void mute_demo_tracked_sound_voices(void);
void restore_demo_tracked_sound_volumes(void);
void start_demo_left_sound_voice(int sound, int volume);
void stop_demo_left_sound_voice(void);
void start_demo_right_sound_voice(int sound, int volume);
void stop_demo_right_sound_voice(void);
void fade_out_demo_paired_sound_voices(int volume, int time);
void set_demo_paired_sound_stereo_volume(int volume);
void stop_all_demo_spu_voices(void);
void shutdown_demo_sound_system(void);

#endif /* DD_SOUND_H */
