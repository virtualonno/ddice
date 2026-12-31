/* Uploads preloaded TIM images into PlayStation VRAM. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/tim_slots.h"

void load_tim(u_long *addr)
{
	RECT rect;
	GsIMAGE tim;

	GsGetTimInfo(addr + 1, &tim);
	rect.x = tim.px;
	rect.y = tim.py;
	rect.w = tim.pw;
	rect.h = tim.ph;
	LoadImage(&rect, tim.pixel);
	rect.x = tim.cx;
	rect.y = tim.cy;
	rect.w = tim.cw;
	rect.h = tim.ch;
	LoadImage(&rect, tim.clut);
}

void tims_dice(void)
{
	load_tim((u_long *)TIM_DICE_C1_ADDR);
	load_tim((u_long *)TIM_DICE_C2_ADDR);
	load_tim((u_long *)TIM_DICE_C3_ADDR);
	load_tim((u_long *)TIM_DICE_C4_ADDR);
	load_tim((u_long *)TIM_DICE_C5_ADDR);
	load_tim((u_long *)TIM_DICE_C6_ADDR);
	load_tim((u_long *)TIM_DICE_W1_ADDR);
	load_tim((u_long *)TIM_DICE_W2_ADDR);
	load_tim((u_long *)TIM_DICE_I1_ADDR);
	load_tim((u_long *)TIM_DICE_I2_ADDR);
	load_tim((u_long *)TIM_DICE_S1_ADDR);
	load_tim((u_long *)TIM_DICE_S2_ADDR);
	load_tim((u_long *)TIM_DICE_T1_ADDR);
	load_tim((u_long *)TIM_DICE_T2_ADDR);
}

void tims_grid(void)
{
	load_tim((u_long *)TIM_GRID0_ADDR);
	load_tim((u_long *)TIM_GRID1_ADDR);
	load_tim((u_long *)TIM_GRID2_ADDR);
	load_tim((u_long *)TIM_GRID3_ADDR);
	load_tim((u_long *)TIM_GRID4_ADDR);
	load_tim((u_long *)TIM_GRID5_ADDR);
	load_tim((u_long *)TIM_GRID6_ADDR);
	load_tim((u_long *)TIM_GRID7_ADDR);
	load_tim((u_long *)TIM_GRID8_ADDR);
	load_tim((u_long *)TIM_GRID9_ADDR);
	load_tim((u_long *)TIM_PSY_ADDR);
	load_tim((u_long *)TIM_TITLE_ADDR);
}

static inline void tims_load_heal(void)
{
#if !DD_PAL_ATTRACT
	load_tim((u_long *)TIM_HEAL1_ADDR);
	load_tim((u_long *)TIM_HEAL2_ADDR);
#endif
}

static inline void tims_load_gallery(void)
{
#if !DD_PAL_ATTRACT
	load_tim((u_long *)TIM_GALLERY_ADDR);
#endif
}

void tims_all(void)
{
	tims_dice();
	tims_grid();
	load_tim((u_long *)TIM_FONTS_ADDR);
	load_tim((u_long *)TIM_SPARK_ADDR);
	tims_load_heal();
	load_tim((u_long *)TIM_LOGO_ADDR);
	load_tim((u_long *)TIM_ATTACKB_ADDR);
	load_tim((u_long *)TIM_AQUI_ADDR);
	load_tim((u_long *)TIM_BACK_ADDR);
	tims_load_gallery();
	load_tim((u_long *)TIM_ALL_ADDR);
}
