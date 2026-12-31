/* The mode caption and restart path survive, but the selectable menu does not. */
#include "dd/menus.h"
#include "dd/sound.h"
#include "../../MAIN/fragments/mode_names.inc"
#include "../../MAIN/fragments/title_display.inc"
#include "../../MAIN/fragments/title_caption.inc"
#include "../../MAIN/fragments/restart_game.inc"
#if DD_PAL_ATTRACT
/* The PAL attract build keeps the title loop's unused random seed slot. */
static int title_seed = 0;
#endif
