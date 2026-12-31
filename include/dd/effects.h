/* Visual effects, shading, fade control, cursors, highlights, and wall packet buffers. */
#ifndef DD_EFFECTS_H
#define DD_EFFECTS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"

struct EFFECT_FADE {
    u_char active;
    short ticks;
};

struct EFFECT_CLOCK {
    /* 12 radial clock-tick sprites (0..11) plus one unused trailing sprite slot. */
    GsSPRITE sprites[13];
    short x, y, scale;
};

struct EFFECT_HUD {
    POLY_G4 tiles[6];
    POLY_F4 shadows[6];
    short x, y;
    short values[6];
};

struct EFFECT_SELECTION {
    short color, count, x, y, best, extra;
};

extern struct EFFECT_FADE effect_fade;
extern GsOT *effect_order_table;
extern int effect_camera_velocity;
extern int effect_inactivity_ticks;
extern POLY_FT4 effect_wall_textures[4];
extern SVECTOR effect_wall_vertices[16];
extern POLY_F4 wall_quads[4];

void start_effect_fade(void);
void set_effect_fade_direction(int dir);
void demo_set_effect_fade_direction(int dir);
/* The original callers pass default-promoted color/intensity arguments. */
void set_effect_color(GsSPRITE *sprite, int color);
void shade_effect_sprite(GsSPRITE *sprite, int color, int intensity);
void shade_effect_primitive(POLY_FT4 *poly, int color, int intensity);
void shade_effect_quarter(POLY_FT4 *poly, int color, int intensity);

void init_effect_panel_fill(void);
void init_hud_highlight_quad(int tpage);
void init_menu_direction_quad(int tpage);
void init_effect_square_quad(int tpage);
void init_hud_icon_quad(int tpage);
void init_cursor_border_quad(int tpage);
void init_player_frame_sprite(int tpage, int abr);
void init_tim_overlay_sprite_geometry(void);

int draw_fading_cursor_box(int x, int y, int w, int h, GsOT *ot);
int demo_draw_fading_cursor_box(int x, int y, int w, int h, GsOT *ot);
void draw_flashing_direction_highlights(int x, int y, int scale, int state, GsOT *ot, int time, int color);
void demo_draw_flashing_direction_highlights(int x, int y, int scale, int state, GsOT *ot, int time, int color);
void draw_scaled_effect_square(int x, int y, int size, int color, GsOT *ot);
void demo_draw_scaled_effect_square(int x, int y, int size, int color, GsOT *ot);
void draw_menu_direction_indicator(int x, int y, int w, int h, GsOT *ot, int dir, int color);
void draw_upper_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void draw_lower_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void draw_left_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void draw_right_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void demo_draw_upper_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void demo_draw_lower_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void demo_draw_left_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void demo_draw_right_hud_highlight(int x, int y, int w, int h, int flash, GsOT *ot, int color);
void tint_menu_marker_sprites(int color, int intensity);
void draw_menu_marker_sprites(int x, int y, int size, GsOT *ot);
void tint_player_frame_sprite(int color, int intensity);
void draw_player_frame_sprite_segments(int x, int y, int size, GsOT *ot);
void set_effect_selection_goal(int x, int y, int color);
void set_effect_selection_position(int x, int y);
void set_hud_selection_position(int x, int y);
void configure_tim_sprite(int mode, int tpage, int cx, int cy, int x, int y, int sx, int sy, int trans);
void draw_tim_sprite_with_intensity(GsOT *ot, int intensity);
void demo_draw_tim_sprite_with_intensity(GsOT *ot, int intensity);
void load_and_configure_tim_overlay(u_long *addr, int mode, int tpage, int cx, int cy, int x, int y, int sx, int sy, int trans);

#endif /* DD_EFFECTS_H */
