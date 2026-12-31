#ifndef DD_TIM_SLOTS_H
#define DD_TIM_SLOTS_H

#include <sys/types.h>
#include "dd/config.h"
#include "psyq/psx_hw.h"

/*
 * PlayStation Scratchpad and resident low-RAM asset arena (0x80010000..0x8008FFFF),
 * preserved across LoadExec. Each TIM slot after TIM_FONTS_ADDR spans the file plus
 * eight bytes; Europe's larger multilingual FONTS.TIM shifts subsequent TIM slots
 * upward by 0x1700.
 */

#define SPU_VAB_HEAD_ADDR       0x80010000
#define TIM_PSY_ADDR            0x80012000
#define BOOT_WARNING_ADDR       0x80020000

#define TMD_MENU_ADDR           0x80023000
#define TMD_MENU_HEADER_ADDR    (TMD_MENU_ADDR + 0x04)
#define TMD_MENU_OBJECTS_ADDR   (TMD_MENU_ADDR + 0x0c)

#define TMD_DICE_ADDR           0x80024000
#define TMD_DICE_HEADER_ADDR    (TMD_DICE_ADDR + 0x04)
#define TMD_DICE_OBJECTS_ADDR   (TMD_DICE_ADDR + 0x0c)
#define MIME_VERTEX_SCRATCH_ADDR 0x8002d000
#define VDF_CAT0_ADDR           0x80036000

#define TIM_TITLE_ADDR          0x8003c000

#define TIM_DICE_C1_ADDR        0x8004d000
#define TIM_DICE_C2_ADDR        0x8004d248
#define TIM_DICE_C3_ADDR        0x8004d490
#define TIM_DICE_C4_ADDR        0x8004d6d8
#define TIM_DICE_C5_ADDR        0x8004d920
#define TIM_DICE_C6_ADDR        0x8004db68
#define TIM_DICE_W1_ADDR        0x8004ddb0
#define TIM_DICE_W2_ADDR        0x8004dff8
#define TIM_DICE_I1_ADDR        0x8004ea40
#define TIM_DICE_I2_ADDR        0x8004ec88
#define TIM_DICE_S1_ADDR        0x8004f6d0
#define TIM_DICE_S2_ADDR        0x8004f918
#define TIM_DICE_T1_ADDR        0x80050360
#define TIM_DICE_T2_ADDR        0x800505a8

#define TIM_GRID0_ADDR          0x80050ff0
#define TIM_GRID1_ADDR          0x80051238
#define TIM_GRID2_ADDR          0x80051480
#define TIM_GRID3_ADDR          0x800516c8
#define TIM_GRID4_ADDR          0x80051910
#define TIM_GRID5_ADDR          0x80051b58
#define TIM_GRID6_ADDR          0x80051da0
#define TIM_GRID7_ADDR          0x80051fe8
#define TIM_GRID8_ADDR          0x80052230
#define TIM_GRID9_ADDR          0x80052478
#define TIM_GALLERY_ADDR        0x80052700

#define TIM_ALL_ADDR            0x80062928
#define TIM_AQUI_ADDR           0x8006a970
#define TIM_ATTACKB_ADDR        0x8006afb8
#define TIM_BACK_ADDR           0x8006c000
#define TIM_FONTS_ADDR          0x8006dac8
#if DD_HAS_MULTI_LANGUAGE
#define TIM_HEAL1_ADDR          (TIM_FONTS_ADDR + 0x8040 + 8)
#else
#define TIM_HEAL1_ADDR          (TIM_FONTS_ADDR + 0x6940 + 8)
#endif
#define TIM_HEAL2_ADDR          (TIM_HEAL1_ADDR + 0x2220 + 8)
#define TIM_LOGO_ADDR           (TIM_HEAL2_ADDR + 0x2220 + 8)
#define TIM_MENU_ADDR           (TIM_LOGO_ADDR  + 0x4220 + 8)
#define TIM_SPARK_ADDR          (TIM_MENU_ADDR  + 0x6220 + 8)
#define TIM_STAFF_ADDR          (TIM_SPARK_ADDR + 0x4040 + 8)

#define SPU_VAB_BODY_STAGE_ADDR 0x80175000
#define HEAP3_BASE_ADDR         0x801e0000
#define BOOT_SPLASH_STAGE_ADDR  0x801f0000

enum { DISPLAY_CLUT_NORMAL = 0, DISPLAY_CLUT_ALTERNATE = 1 };

void load_tim(u_long *addr);
void tims_dice(void);
void tims_grid(void);
void tims_all(void);

#endif /* DD_TIM_SLOTS_H */
