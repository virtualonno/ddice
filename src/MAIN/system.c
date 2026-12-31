#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/card.h"
#include "dd/sound.h"
#include "dd/demo.h"
/* System setup and frame loop, 60 Hz. */
#define FRAMES_PER_SECOND 60
#define INITIAL_SPEED 54
#define MIN_SPEED 50
#define MAX_SPEED 198
#include "fragments/system_state.inc"
#include "fragments/frame_loop.inc"
#include "fragments/game_start.inc"
