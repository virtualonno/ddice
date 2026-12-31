/* Default score records and shutdown helper in the attract snapshot. */
#include "dd/font.h"
#include "dd/cd.h"
#include "dd/hud.h"
#include <libetc.h>
#include <libsnd.h>
#include <libtap.h>
#include "dd/game_state.h"
#include "dd/state.h"
#include "dd/menus.h"
#include "dd/sound.h"

void initialize_demo_default_score_records(void)
{
    char text[8][5] = {"SHIF", "TNOW", "MAKE", "THIS", "GAME", "XI  ", "HAVE", "FUN "};
    int first[8] = {10000, 4210, 3156, 2525, 1988, 1111, 654, 428};
    int third[8] = {20, 10, 5, 250, 200, 100, 30, 0};
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            display_state.records[i][j].name[0] = text[j][0];
            display_state.records[i][j].name[1] = text[j][1];
            display_state.records[i][j].name[2] = text[j][2];
            display_state.records[i][j].name[3] = text[j][3];
            if (i == 1) {
                display_state.records[i][j].score = j ? 1000 - (j - 1) * 100 : 4210;
            } else if (i == 0) display_state.records[i][j].score = first[j];
            else display_state.records[i][j].score = third[j];
        }
    }
    for (i = 0; i < 8; i++)
        display_state.times[i] = ((int (*)(int, int))demo_grade_result_metric)(METRIC_SCORE, display_state.records[0][i].score) * 100 + 44;
}

void shutdown_hardware(void)
{
    ((void (*)(int, int))play_demo_sound_effect)(57, ginfo.sound_volume);
    VSync(0);
    SsInitHot();
    shutdown_demo_sound_system();
    StopTAP();
    ResetGraph(3);
    cd_pause();
    StopCallback();
    VSync(3);
}

int display_message = 0;
