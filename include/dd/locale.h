#ifndef DD_LOCALE_H
#define DD_LOCALE_H

#include "dd/config.h"

/* Six 16-byte flag labels in face order; the font uses p for the cedilla. */
#define DD_FLAG_NAMES_INIT {"DEUTSCH", "LANGUAGE", "ITALIANO", "ESPA\321OL", "ENGLISH", "FRANpAIS"}

/* European locale data selection from DD_LANG (0=UK, 1=FR, 2=DE, 3=IT, 4=SP, 5=LANGS). */
#if DD_HAS_MULTI_LANGUAGE
#if defined(DD_LANG) && (DD_LANG == 1)
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_fr.h"
#define DD_CLOCK_TOP_TEXT "TEMPS"
#define DD_CLOCK_BOTTOM_TEXT "LIMIT\311"
enum { CLOCK_TOP_X = -259, CLOCK_BOTTOM_X = -266 };
#define DD_SCORE_LABEL_X -33
#define DD_TIME_LABEL_LEFT_X -156
#define DD_TIME_LABEL_RIGHT_X 84
#define DD_LEVEL_LABEL_X -278
#define DD_CAMERA_BOX_WIDTH 210
#define DD_PAUSE_WIDTH 250
#define DD_PAUSE_STAGE_WIDTH DD_PAUSE_WIDTH
#define DD_CAMERA_LABELS { "ANGLE", "ZOOM a", "ZOOM \\", "NORMAL", "QUITTER", "CAM\311RA", "SELECT" }
#define DD_PAUSE_LABELS { "ANNULER", "SON", "CAM\311RA", "RECOMMENCER", "QUITTER", "\311TAPE", "OFF" }
#define DD_CHAIN_LABEL "CHA\316NE"
#define DD_PLAYER_LETTER 'J'
#define DD_PLAYER_PREFIX 1
#define DD_HELP_TEXT_FILE "dd/locale/help_text_fr.h"
#elif defined(DD_LANG) && (DD_LANG == 2)
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_de.h"
#define DD_CLOCK_TOP_TEXT "ZEIT"
#define DD_CLOCK_BOTTOM_TEXT "LIMIT"
enum { CLOCK_TOP_X = -252, CLOCK_BOTTOM_X = -259 };
#define DD_SCORE_LABEL_X -39
#define DD_TIME_LABEL_LEFT_X -150
#define DD_TIME_LABEL_RIGHT_X 90
#define DD_LEVEL_LABEL_X -272
#define DD_CAMERA_BOX_WIDTH 230
#define DD_PAUSE_WIDTH 215
#define DD_PAUSE_STAGE_WIDTH DD_PAUSE_WIDTH
#define DD_CAMERA_LABELS { "WINKEL", "ZOOM a", "ZOOM \\", "STANDARD", "BEENDEN", "KAMERA", "SELECT" }
#define DD_PAUSE_LABELS { "ABBRECHEN", "HGM", "KAMERA", "NEUSTART", "BEENDEN", "EBENE", "AUS" }
#define DD_CHAIN_LABEL "KETTE"
#define DD_PLAYER_LETTER 'S'
#define DD_PLAYER_PREFIX 0
#define DD_HELP_TEXT_FILE "dd/locale/help_text_de.h"
#elif defined(DD_LANG) && (DD_LANG == 3)
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_it.h"
#define DD_CLOCK_TOP_TEXT "TEMPO"
#define DD_CLOCK_BOTTOM_TEXT "LIMITATO"
enum { CLOCK_TOP_X = -259, CLOCK_BOTTOM_X = -278 };
#define DD_SCORE_LABEL_X -33
#define DD_TIME_LABEL_LEFT_X -156
#define DD_TIME_LABEL_RIGHT_X 84
#define DD_LEVEL_LABEL_X -285
#define DD_CAMERA_BOX_WIDTH 210
#define DD_PAUSE_WIDTH 230
#define DD_PAUSE_STAGE_WIDTH 200
#define DD_CAMERA_LABELS { "ANGOLO", "ZOOM a", "ZOOM \\", "NORMALE", "ESCI", "TELECAMERA", "SELECT" }
#define DD_PAUSE_LABELS { "ANNULLA", "BGM", "TELECAMERA", "RIPRENDI", "ESCI", "SCENARIO", "OFF" }
#define DD_CHAIN_LABEL "CATENA"
#define DD_PLAYER_LETTER 'G'
#define DD_PLAYER_PREFIX 1
#define DD_HELP_TEXT_FILE "dd/locale/help_text_it.h"
#elif defined(DD_LANG) && (DD_LANG == 4)
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_sp.h"
#define DD_CLOCK_TOP_TEXT "CRONO"
#define DD_CLOCK_BOTTOM_TEXT "METRADO"
enum { CLOCK_TOP_X = -259, CLOCK_BOTTOM_X = -272 };
#define DD_SCORE_LABEL_X -65
#define DD_TIME_LABEL_LEFT_X -163
#define DD_TIME_LABEL_RIGHT_X 77
#define DD_LEVEL_LABEL_X -272
#define DD_CAMERA_BOX_WIDTH 210
#define DD_PAUSE_WIDTH 200
#define DD_PAUSE_STAGE_WIDTH 214
#define DD_CAMERA_LABELS { "\301NGULO", "ZOOM a", "ZOOM \\", "PREDET.", "SALIR", "C\301MARA", "SELECT" }
#define DD_PAUSE_LABELS { "CANCELAR", "BMG", "C\301MARA", "REINICIO", "SALIR", "ESCENARIO", "OFF" }
#define DD_CHAIN_LABEL "CADENA"
#define DD_PLAYER_LETTER 'J'
#define DD_PLAYER_PREFIX 0
#define DD_HELP_TEXT_FILE "dd/locale/help_text_sp.h"
#elif defined(DD_LANG) && (DD_LANG == 5)
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_uk.h"
#define DD_CLOCK_TOP_TEXT "TIME"
#define DD_CLOCK_BOTTOM_TEXT "LIMITED"
enum { CLOCK_TOP_X = -252, CLOCK_BOTTOM_X = -272 };
#define DD_SCORE_LABEL_X -33
#define DD_TIME_LABEL_LEFT_X -150
#define DD_TIME_LABEL_RIGHT_X 90
#define DD_LEVEL_LABEL_X -272
#define DD_CAMERA_BOX_WIDTH 210
#define DD_PAUSE_WIDTH 180
#define DD_PAUSE_STAGE_WIDTH DD_PAUSE_WIDTH
#define DD_CAMERA_LABELS { "ANGLE", "ZOOM a", "ZOOM \\", "DEFAULT", "EXIT", "CAMERA", "SELECT" }
#define DD_PAUSE_LABELS { "CANCEL", "BGM", "CAMERA", "RESTART", "EXIT", "STAGE", "OFF" }
#define DD_CHAIN_LABEL "CHAIN"
#define DD_PLAYER_LETTER 'G'
#define DD_PLAYER_PREFIX 1
#define DD_HELP_TEXT_FILE "dd/locale/help_text_fr.h"
#else
#if DD_PAL_ATTRACT
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_pal_demo.h"
#else
#define DD_MENU_TEXT_FILE "dd/locale/menu_text_uk.h"
#endif
#define DD_CLOCK_TOP_TEXT "TIME"
#define DD_CLOCK_BOTTOM_TEXT "LIMITED"
enum { CLOCK_TOP_X = -252, CLOCK_BOTTOM_X = -272 };
#define DD_SCORE_LABEL_X -33
#define DD_TIME_LABEL_LEFT_X -150
#define DD_TIME_LABEL_RIGHT_X 90
#define DD_LEVEL_LABEL_X -272
#define DD_CAMERA_BOX_WIDTH 210
#define DD_PAUSE_WIDTH 180
#define DD_PAUSE_STAGE_WIDTH DD_PAUSE_WIDTH
#define DD_CAMERA_LABELS { "ANGLE", "ZOOM a", "ZOOM \\", "DEFAULT", "EXIT", "CAMERA", "SELECT" }
#define DD_PAUSE_LABELS { "CANCEL", "BGM", "CAMERA", "RESTART", "EXIT", "STAGE", "OFF" }
#define DD_CHAIN_LABEL "CHAIN"
#define DD_PLAYER_LETTER 'P'
#define DD_PLAYER_PREFIX 0
#define DD_HELP_TEXT_FILE "dd/locale/help_text_uk.h"
#endif
#else
#define DD_CLOCK_TOP_TEXT "TIME"
#define DD_CLOCK_BOTTOM_TEXT "LIMITED"
enum { CLOCK_TOP_X = -252, CLOCK_BOTTOM_X = -272 };
#define DD_SCORE_LABEL_X -33
#define DD_TIME_LABEL_LEFT_X -150
#define DD_TIME_LABEL_RIGHT_X 90
#define DD_LEVEL_LABEL_X -272
#define DD_CAMERA_BOX_WIDTH 210
#define DD_CHAIN_LABEL "CHAIN"
#define DD_PLAYER_LETTER 'P'
#define DD_PLAYER_PREFIX 0
#endif

#endif /* DD_LOCALE_H */
