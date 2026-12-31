#include <libtap.h>
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libapi.h>
#include "dd/cd.h"
#include "dd/state.h"
#include "dd/sound.h"

void shutdown_demo_and_reload_psx_exe(void)
{
	VSync(15);
	cd_mute();
	cd_pause();
	VSync(15);
	/* The original passes the mode bits as the parameter pointer. */
	while (CdControlB(CdlSetmode, (u_char *)(CdlModeSpeed | CdlModeRept), 0) != 1);
	VSync(15);
	while (CdInit() != 1);
	VSync(15);
	shutdown_demo_sound_system();
	StopTAP();
	ResetGraph(3);
	StopCallback();
	patch();
	LoadExec("cdrom:\\PSX.EXE;1", 0x80090000, 0);
}
