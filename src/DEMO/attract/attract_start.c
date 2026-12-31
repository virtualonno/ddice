/* PAL playback enters the selected mode directly, without the title menu. */
#include <sys/types.h>
#include <libetc.h>
#include "../../MAIN/fragments/localized_loop.inc"
#include "../../MAIN/fragments/frame_loop.inc"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/menus.h"
#include "dd/resource.h"
#include "dd/card.h"
#include "dd/sound.h"
#include "dd/demo.h"

int main(void)
{
    int mode;

    SetVideoMode(MODE_PAL);
    init_game_systems();
    for (;;) {
        mode = get_demo_mode();
        demo_select_mode_and_init_scene(mode);
        run_game_mode_rounds(mode);
    }
}
