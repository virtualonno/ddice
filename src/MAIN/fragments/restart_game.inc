#include "dd/state.h"
#include "dd/cd_api.h"
#include "dd/sound.h"
#include <libtap.h>
#include "dd/sound.h"

void reboot_to_psx_exe(void)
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
	shutdown_sound_system();
	StopTAP();
	ResetGraph(3);
	StopCallback();
	_96_init();
	LoadExec("cdrom:\\PSX.EXE;1", 0x80090000, 0);
}
