/* Consecutive setup and view helpers; surrounding original TU remains under study. */
#include "dd/main_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/game_state.h"
#include "dd/board.h"
#include "dd/hud.h"
#include "dd/resource.h"


void apply_round_time_setting(int mode_arg, int player_arg)
{
    short mode = mode_arg;
    short player = player_arg;
    switch(mode) {
    case ROUND_TIME_THREE_MINUTES: mode_configs[player].mode=3; break;
    case ROUND_TIME_FIVE_MINUTES: mode_configs[player].mode=5; break;
    case ROUND_TIME_UNLIMITED: mode_configs[player].mode=0; break;
    }
    ginfo.frame=player_config->mode*(60*VIDEO_HZ);
    init_hud_clock_sprites(player);
}
void set_camera_reference_z_for_board_width(struct RESOURCE_CAMERA *camera)
{
    switch(ginfo.mode) {
    case GAME_MODE_BATTLE: camera->distance=(player_config->width-8)*2500+18480; break;
    case GAME_MODE_WARS: camera->distance=(player_config->width-11)*2000+24640; break;
    }
}
