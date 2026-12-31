/* The initialized cells at the start of the frame-loop object's .sdata. */
#include "dd/dice.h"
#include "dd/state.h"
#include <libetc.h>
#include <stdlib.h>
#include "dd/controls.h"

SVECTOR world_angles;
struct PLAYER_CONFIG *player_config;

int ot_first=0;
int ot_limit=0;
int game_menu_active=JOIN_NEW_MATCH;
unsigned char system_request=0;
unsigned char active_player=0;
unsigned char previous_active_player=255;
int saved_speed=INITIAL_SPEED;
int frame_accumulator=0;
