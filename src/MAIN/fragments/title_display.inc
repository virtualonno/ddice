#include <sys/types.h>
#include <memory.h>
#include <rand.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <libetc.h>
#include <libcd.h>
#include <libapi.h>
#include "dd/cd.h"
#include "dd/game_state.h"
#include "dd/controls.h"
#include "dd/font.h"
#include "dd/state.h"
#include "dd/resource.h"
#include "dd/menus.h"

/* The preview's one-byte input-routing flag; other files see it unsized. */
unsigned char combined_input[1] = {0};


void present_frame_with_black_clear(GsOT *ot)
{
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	GsSortClear(0, 0, 0, ot);
	GsDrawOt(ot);
}

void present_frame_with_periodic_black_clear(GsOT *ot, int frame)
{
	VSync(0);
	ResetGraph(1);
	GsSwapDispBuff();
	if (frame % 5 == 0)
		GsSortClear(0, 0, 0, ot);
	GsDrawOt(ot);
}
