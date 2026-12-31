/* The six title faces put the flags in a different order from the IDs
 * read back by MOVIE. The first word survives the handoff in VRAM. */
#include <sys/types.h>
#include <libetc.h>
#include "dd/menus.h"
#include "../fragments/localized_loop.inc"
#include "../fragments/frame_loop.inc"
#include "dd/paths.h"
#include "dd/tim_slots.h"
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/player.h"
#include "dd/hud.h"
#include "dd/font.h"
#include "dd/effects.h"
#include "dd/resource.h"
#include "dd/card.h"
#include "dd/sound.h"
#include "dd/demo.h"

int main(void)
{
    int i;
    u_long language[16];
    RECT rect = DD_LANGUAGE_RECT;

    SetVideoMode(MODE_PAL);
    init_game_systems();
    load_tim((u_long *)TIM_TITLE_ADDR);
    for (i = 15; i >= 0; i--) language[i] = 0;
    while (!language[0]) {
        i = run_title_menu();
        if (i == 4) language[0] = DD_LANGUAGE_UK;
        if (i == 5) language[0] = DD_LANGUAGE_FR;
        if (i == 0) language[0] = DD_LANGUAGE_DE;
        if (i == 2) language[0] = DD_LANGUAGE_IT;
        if (i == 3) language[0] = DD_LANGUAGE_SP;
    }
    LoadImage(&rect, language);
    DrawSync(0);
    load_menu_tims();
    shutdown_game_subsystems();
    patch();
    LoadExec("cdrom:\\MOVIE1.EXE;1", 0x801ffff8, 0x8000);
    run_game();
}
