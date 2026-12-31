/* Attract-mode entry point without disc-check or menu initialisation. */
#include "dd/menus.h"
#include "dd/board.h"
#include "dd/dice.h"
#include "dd/hud.h"
#include "dd/effects.h"
#include "dd/card.h"
#include "dd/demo.h"
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include <sys/file.h>
#include "dd/state.h"

GsOT sub_tables[2], ordering_tables[2];
struct PLAYER_STATE players[5];
MATRIX world_matrix;
int score_pending[5];
char tap_data0[34], tap_data1[34];
struct DEMO_DICE_MODEL demo_dice_pool[100];

void create_sim_test_file_or_halt(void)
{
    char message[] = "This is XI";
    int fd;
    fd = open("sim:\\PSY\\C\\TEST.TXT", O_CREAT);
    if (fd == -1) for (;;) {}
    close(fd);
}

int main(void)
{
    int mode;
    demo_init_runtime();
    for (;;) {
        mode = get_demo_mode();
        demo_select_mode_and_init_scene(mode);
        run_demo_mode(mode);
    }
}
