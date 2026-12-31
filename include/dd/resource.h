/* Resource screen camera, directional lights, stage selection, join, and options. */
#ifndef DD_RESOURCE_H
#define DD_RESOURCE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/state.h"
#include "dd/dice.h"

/* PsyQ GsSetLightMode() mode selectors (not defined in LIBGS.H). */
enum {
    GS_LIGHT_MODE_NORMAL = 0,
    GS_LIGHT_MODE_FOG = 1,
    GS_LIGHT_MODE_NORMAL_FOG = 2
};

extern GsRVIEW2 resource_view;
extern GsF_LIGHT resource_lights[3];
extern char resource_zero[], resource_vs[];
extern char resource_integer_format[];
extern char resource_press_button[];
extern char resource_record_label[];
extern char resource_time_label[];
extern char resource_player_select_label[];

/* Lighting and camera helpers. */
void set_resource_light(int n, VECTOR *v, CVECTOR *c);
void update_resource_lights(void);
void init_resource_lighting(void);
void set_resource_view(int x, int z);
void update_resource_view(int width, int depth, struct RESOURCE_CAMERA *c);
void resource_view_front(int n, struct RESOURCE_CAMERA *c);
void resource_view_side(int n, struct RESOURCE_CAMERA *c);
void resource_view_back(int n, struct RESOURCE_CAMERA *c);
void resource_view_above(int n, struct RESOURCE_CAMERA *c);
void select_resource_view(int n, int mode, struct RESOURCE_CAMERA *c);
void init_resource_view(void);
void control_resource_view(int pad);
int control_resource_camera(int pad);
void draw_camera_legend(GsOT *ot, int pad);
int transition_resource_camera(struct RESOURCE_CAMERA *from, struct RESOURCE_CAMERA *to);
void set_resource_camera(int pitch, int yaw, int x, int y, int z, int distance, struct RESOURCE_CAMERA *c);
void set_camera_reference_z_for_board_width(struct RESOURCE_CAMERA *c);
void update_resource_matrices(void);
void refresh_resource_world_and_first_player_matrices(void);

/* Stage selection, resource die orientation, join, and options screens. */
int select_resource_stage(struct RESOURCE_CAMERA *camera);
void draw_resource_options(short selected, GsOT *ot);
int show_resource_join(struct RESOURCE_CAMERA *camera, char *ready);
void update_resource_join(char *ready);
void draw_resource_join(int selected, GsOT *ot);
int finish_resource_join(struct RESOURCE_CAMERA *camera, char *ready);
void wait_resource_join(void);
void animate_resource_join_players(char *winner);
void show_player_join_landing_animation(char *ready);
int show_resource_join_settings(struct RESOURCE_CAMERA *camera, int frame);
void assign_multiplayer_ai_ids(void);
void assign_demo_multiplayer_ai_ids(void);
int select_demo_ai_id(int slot, int seed);
int random_resource_orientation(int n);
int roll_resource_die(int n, int direction);
int turn_resource_die(int n, int direction);
void resource_die_angles(int n, SVECTOR *v);
void resource_die_angles_alt(int n, SVECTOR *v);
int resource_die_orientation_from_angles(int x, int y, int z);
int resource_die_orientation_from_face_pair(int n);
int resource_die_face(int x, int y);
int resource_die_orientation(int x, int y);
void set_or_add_resource_die_orientation(int x, int y, int n);

#endif /* DD_RESOURCE_H */
