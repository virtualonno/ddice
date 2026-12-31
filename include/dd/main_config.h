#ifndef DD_MAIN_CONFIG_H
#define DD_MAIN_CONFIG_H

#include "dd/config.h"

/* Tutorial and manual help-box geometry (KROM 2-row vs bitmap 4-row). */
#if DD_HAS_KANJI_KROM
#define DD_HELP_BOX_W       300
#define DD_HELP_BOX_H       80
#define DD_HELP_BOX_SLIDE   160
#define DD_HELP_TOP_Y       -140
#define DD_MANUAL_BG_SHADE  64
#define DD_MANUAL_KEY_X1    103
#define DD_MANUAL_KEY_X2    64
#define DD_MANUAL_KEY_X3    90
#define DD_MANUAL_KEY_Y5    158
#define DD_TUTORIAL_MSG_LEN   100
#define DD_DICE_SLIDE_MSG_LEN 100
#define DD_PUZZLE_MSG_LEN     128
#define DD_TRIAL_DEMO_THEME 11
#define DD_PUZZLE_DIR_END1  608
#define DD_PUZZLE_DIR_END2  3328
#define DD_FLOOR_SEQ_STEP   0
#else
#define DD_HELP_BOX_W       312
#define DD_HELP_BOX_H       104
#define DD_HELP_BOX_SLIDE   148
#define DD_HELP_TOP_Y       -152
#define DD_MANUAL_BG_SHADE  32
#define DD_MANUAL_KEY_X1    135
#define DD_MANUAL_KEY_X2    96
#define DD_MANUAL_KEY_X3    122
#define DD_MANUAL_KEY_Y5    182
#define DD_TUTORIAL_MSG_LEN   5
#define DD_DICE_SLIDE_MSG_LEN 6
#define DD_PUZZLE_MSG_LEN     5
#define DD_TRIAL_DEMO_THEME 15
#define DD_PUZZLE_DIR_END1  612
#define DD_PUZZLE_DIR_END2  3324
#define DD_FLOOR_SEQ_STEP   4
#endif

/* Title branding, menu banners, and memory-card header metadata. */
#if DD_TITLE_XI
#define DD_MANUAL_BANNER_X     -26
#define DD_MANUAL_BANNER_Y     -170
#define DD_MANUAL_BANNER_TEXT  "XI"
#define DD_MANUAL_BANNER_SCALE 8192
#define DD_OPTION_BANNER_X     -26
#define DD_OPTION_BANNER_Y     -160
#define DD_OPTION_BANNER_TEXT  "XI"
#define DD_OPTION_BANNER_SCALE 8192
#define DD_LABEL_TECHNIQUES    "TECHNICS"
#define DD_LABEL_CREDITS       "CREDIT"
#define DD_LABEL_FLOOR         "GROUND"
#define DD_TUTORIAL_FLOOR      "  3 GROUND"
#define DD_VALUE_LABEL         "XI VALUE"
#define DD_SHORT_TITLE         "XI  "
#define DD_CARD_ICON_TYPE      0x13
#define DD_CARD_GAME_FILENAME  "BISCPS-10051XI"
#define DD_CARD_TITLE_PREFIX   "\x82\x77\x82\x68\x81\x6d\x82\x93\x82\x81\x82\x89\x81\x6e"
#define DD_CARD_ICON_PALETTE \
	0x8421ffff, 0x90848c63, 0xa1089ce7, 0xad6ba94a, \
	0xc210b5ad, 0xca52c631, 0xd294ce73, 0x0000def7
#define DD_CARD_ICON_FRAMES_01 \
	{ \
		0xffffffff, 0xffffffff, 0x43ffffff, 0xfffffff3, \
		0xa63fffff, 0xffffff7d, 0xa5443fff, 0xffff2add, \
		0xa52553ff, 0xfff481dd, 0xa613423f, 0xff4914de, \
		0xa752114f, 0xff94ffde, 0xa751125f, 0xffcd1cdd, \
		0xb721245f, 0xffdd17de, 0xc2171462, 0xf3d711de, \
		0x67774153, 0xf4d14ea7, 0x44567253, 0xf5ddb754, \
		0x32145652, 0xf4b75231, 0x2124443f, 0xff344221, \
		0x44432fff, 0xffff2344, 0x32ffffff, 0xfffffff2, \
	}, \
	{ \
		0xffffffff, 0xffffffff, 0xf34fffff, 0xffffffff, \
		0x7842ffff, 0xfffffff3, 0xb9322fff, 0xfffff368, \
		0xed412fff, 0xfff267ad, 0x6d8312ff, 0xff28bdda, \
		0x3dc412ff, 0xf3addc81, 0x8cc8312f, 0xfcd98931, \
		0x9ccc412f, 0xfa831651, 0x9cdc932f, 0xf5a18211, \
		0x17cbc52f, 0xff9ccc31, 0x8311982f, 0xff2ccc31, \
		0x9828b5ff, 0xfff6cb61, 0x5cb72fff, 0xffff9a31, \
		0x842fffff, 0xffff295a, 0xffffffff, 0xfffff242, \
	}
#else
#define DD_MANUAL_BANNER_X     -45
#define DD_MANUAL_BANNER_Y     208
#define DD_MANUAL_BANNER_TEXT  "PRESS ;"
#define DD_MANUAL_BANNER_SCALE 2457
#define DD_OPTION_BANNER_X     -45
#define DD_OPTION_BANNER_Y     208
#define DD_OPTION_BANNER_TEXT  "PRESS ;"
#define DD_OPTION_BANNER_SCALE 2457
#define DD_LABEL_TECHNIQUES    "TECHNIQUES"
#define DD_LABEL_CREDITS       "CREDITS"
#define DD_LABEL_FLOOR         "FLOOR"
#define DD_TUTORIAL_FLOOR      "  3 FLOOR"
#define DD_VALUE_LABEL         "DD VALUE"
#define DD_SHORT_TITLE         "DD  "
#define DD_CARD_ICON_TYPE      0x11
#if DD_HAS_LANGUAGE_BOOT
#define DD_CARD_GAME_FILENAME  "BESCES-01312XI"
#else
#define DD_CARD_GAME_FILENAME  "BASLUS-00672XI"
#endif
#define DD_CARD_TITLE_PREFIX   "\x82\x63\x82\x85\x82\x96\x82\x89\x82\x8c\x82\x63\x82\x89\x82\x83\x82\x85"
#define DD_CARD_ICON_PALETTE \
	0x295d7fff, 0x08470423, 0x14d3109c, 0x10b614d4, \
	0x3a3b18ec, 0x31f429b8, 0x73df535f, 0x80004a51
#define DD_CARD_ICON_FRAMES_01 \
	{ \
		0x663fffff, 0xfffff366, 0xaa663f8e, 0xb82255aa, \
		0x9aaa6790, 0xc946aaa9, 0xc999b449, 0xe14bb999, \
		0xc999b648, 0x8668b99c, 0xcc99b68f, 0xf268bb9c, \
		0xccfbb8ff, 0xff28bfcc, 0xc9fbb2ff, 0xfff8bfcc, \
		0x99bb8fff, 0xfff8bb9c, 0x6bb82fff, 0xffff8896, \
		0x8882ffff, 0xfffff888, 0x666fffff, 0xfffff846, \
		0x441effff, 0xffff8944, 0x141d8fff, 0xfff29141, \
		0xd94cc2ff, 0xff2ec61d, 0xd0190c2f, 0xfff2ed96, \
	}, \
	{ \
		0x858bffff, 0xfffff988, 0xdd6cffff, 0xffff76ee, \
		0xdb711fff, 0xffa99bdd, 0xdbc545ff, 0xfffc7abd, \
		0xa1c135ff, 0xffff575e, 0xca5345ff, 0xffff5adb, \
		0x75331fff, 0xfffff555, 0x884affff, 0xffffff29, \
		0x88ffffff, 0xfffff2c8, 0x069f20ff, 0xfff54ec0, \
		0x36985fff, 0xfff5e123, 0x429fffff, 0xffffffc2, \
		0x555fffff, 0xfffffff5, 0x79ffffff, 0xfffffff5, \
		0x25ffffff, 0xfffffff5, 0xa5ffffff, 0xfffffff5, \
	}
#endif

/* Sound option menu layout (single balance slider vs separate BGM/SE sliders). */
#if DD_SINGLE_SOUND_BALANCE
#define DD_SOUND_MENU_COUNT 4
#define DD_SOUND_ROW_BGM    1
#define DD_SOUND_ROW_SE     2
#define DD_SOUND_ROW_EXIT   3
#define DD_SOUND_BGM_Y      32
#define DD_SOUND_SE_Y       68
#define DD_SOUND_TEST_Y     -110
#define DD_SOUND_DEFAULT_Y  -80
#define DD_SOUND_ROW(n)     ((n)*36-40+((n)>0?36:0))
#define DD_SOUND_FRAME_TYPE unsigned int
#else
#define DD_SOUND_MENU_COUNT 5
#define DD_SOUND_ROW_BGM    2
#define DD_SOUND_ROW_SE     3
#define DD_SOUND_ROW_EXIT   4
#define DD_SOUND_BGM_Y      94
#define DD_SOUND_SE_Y       130
#define DD_SOUND_TEST_Y     -130
#define DD_SOUND_DEFAULT_Y  -100
#define DD_SOUND_ROW(n)     ((n)*36-50+((n)>0?36:0)+((n)>=2?36:0))
#define DD_SOUND_FRAME_TYPE int
#endif

/* Bitmap help-font tile capacity, glyph count, and CLUT placement. */
#if DD_HAS_ACCENTED_FONT
#define DD_HELP_TILE_COUNT  120
#define DD_HELP_GLYPH_COUNT 224
#define DD_HELP_CLUT_X      640
#define DD_HELP_CLUT_Y      190
#else
#define DD_HELP_TILE_COUNT  72
#define DD_HELP_GLYPH_COUNT 192
#define DD_HELP_CLUT_X      0
#define DD_HELP_CLUT_Y      508
#endif

/* The display is interlaced during play. The game clock counts whole
 * video frames; the speed control advances the simulation separately. */
#if DD_VIDEO_PAL
#define VIDEO_HZ 50
#define DISPLAY_LINES 511
#define SPEED_DEFAULT 65
#define SPEED_MIN 60
#define SCREEN_Y_DEFAULT (-1)
#define SCREEN_Y_MAX 8
#else
#define VIDEO_HZ 60
#define DISPLAY_LINES 480
#define SPEED_DEFAULT 54
#define SPEED_MIN 50
#define SCREEN_Y_DEFAULT 0
#define SCREEN_Y_MAX 6
#endif

/* The taller framebuffer displaces the CLUTs from the bottom of VRAM. */
#if DD_VIDEO_PAL
#define FONT_CLUT_X 864
#define FONT_CLUT_Y 253
#define FONT_UV_WIDTH (DD_PAL_ATTRACT ? 24 : 23)
#define FONT_UV_HEIGHT (DD_PAL_ATTRACT ? 32 : 31)
#define HUD_CLUT_X 864
#define HUD_CLUT_Y 252
#define SPARK_CLUT_X 864
#define SPARK_CLUT_Y 250
#define GALLERY_CLUT_X 768
#define GALLERY_CLUT_Y 505
#define GALLERY_TILE_HEIGHT (DD_PAL_ATTRACT ? 64 : 62)
#else
#define FONT_CLUT_X 0
#define FONT_CLUT_Y 486
#define FONT_UV_WIDTH 24
#define FONT_UV_HEIGHT 32
#define HUD_CLUT_X 0
#define HUD_CLUT_Y 500
#define SPARK_CLUT_X 16
#define SPARK_CLUT_Y 500
#define GALLERY_CLUT_X 0
#define GALLERY_CLUT_Y 506
#define GALLERY_TILE_HEIGHT 64
#endif

/* Tutorial scripts use a 60 Hz timeline. Convert cue positions, not
 * the per-animation tick parameters or the flashing pointer phase. */
#define DD_CUE(tick) ((tick) * VIDEO_HZ / 60)

/* The staff roll includes an additional European production team. */
#if DD_HAS_MULTI_LANGUAGE
#define DD_STAFF_ROWS 135
#define DD_LAST_CREDIT 135
#define DD_SCROLL_EDGE 280
#define DD_ROLL_BOTTOM 4990
#define DD_ROLL_REWIND 10
#define DD_STAFF_COLUMNS 30
#define DD_STAFF_PROGRAMMER "3PROGRAMMER"
#else
#define DD_STAFF_ROWS 103
#define DD_LAST_CREDIT 102
#define DD_SCROLL_EDGE 240
#define DD_ROLL_BOTTOM 3854
#define DD_ROLL_REWIND 8
#define DD_STAFF_COLUMNS 25
#define DD_STAFF_PROGRAMMER "3PROGRAMER"
#endif

#if DD_HAS_THQ_512_INTRO
#define DD_STAFF_FINALE "4 THE DIE IS CAST@"
#else
#define DD_STAFF_FINALE "0", "4 THE DIE IS CAST@"
#endif

#if DD_HAS_MULTI_LANGUAGE
#define DD_STAFF_OPENING_ROWS DD_STAFF_SCEE_ROWS
#elif DD_TITLE_XI
#define DD_STAFF_OPENING_ROWS "0   XI STAFF"
#else
#define DD_STAFF_OPENING_ROWS \
        "0   DD STAFF", \
        "0", \
        "1THQ CREDITS", \
        "0", \
        "3PRODUCER", \
        "5        JAMES KILLY", \
        "0", \
        "3ASSOCIATE PRODUCER", \
        "5       ANDREW BROWN", \
        "0", \
        "3DIRECTOR OF", \
        "3  QUALITY ASSURANCE", \
        "5        DONN NAUERT", \
        "0", \
        "3TESTERS", \
        "5      ERIK VAN ROOY", \
        "5      EDWARD RAMIRO", \
        "5         SEAN VAHLE", \
        "5     CARLOS RAMIREZ", \
        "5       VICTOR BIRON", \
        "5       ERIC FELDMAN", \
        "5       JAMES RITCHE", \
        "5       TOM ANDERSON", \
        "5         JUN CALIVA", \
        "0", \
        "1SCEI CREDITS"
#endif

#if DD_TITLE_XI
#define DD_STAFF_TROUBLE_ROWS "0"
#define DD_STAFF_JP_SALES_ROWS \
        "0", \
        "3SALES", \
        "5   TETSUROU ASAKAWA", \
        "5         KYOKO KATO", \
        "0", \
        "3PROMOTION", \
        "5    MASATSUKA SAEKI", \
        "5      MEGUMI HOSOYA", \
        "5   HIROSHI TAKEKAWA", \
        "5        SEIGO SUGAI", \
        "0", \
        "3PACKAGE DESIGN", \
        "5    HIRONORI KOMIYA", \
        "5        EIJIRO MORI", \
        "5 HIROE SUZUKI ^ SMC", \
        "5NAOMI NORO ^ BISHOP", \
        "5KENICHIROH YASUHARA", \
        "0", \
        "3SCEI QA TEAM", \
        "5  JUN\\ICHI AKATSUKA", \
        "0", \
        "5      MASAMI OHHIRA", \
        "5KAZUAKI HIGASHIJIMA", \
        "5     AKIKO NAKAMURA", \
        "5     HIDEYUKI IKEDA", \
        "5      ATSUSHI SAKAI", \
        "5          KEI SHIMO", \
        "5    MASAKAZU YAMADA", \
        "5          MIKA ENDO", \
        "5   YOSHIYUKI NOMURA", \
        "0"
#define DD_STAFF_FOREIGN_ROWS "0"
#else
#define DD_STAFF_TROUBLE_ROWS \
        "0", \
        "3TROUBLE-BUSTER", \
        "5        MIKIKO OKAI", \
        "0"
#define DD_STAFF_JP_SALES_ROWS "0"
#define DD_STAFF_FOREIGN_ROWS \
        "0", \
        "3FOREIGN EDITION", \
        "5      MASAHIKO WADA", \
        "0"
#endif

#endif /* DD_MAIN_CONFIG_H */
