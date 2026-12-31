/* View camera setup and directional lighting for resource and gameplay screens. */
#include "dd/resource.h"
#include "dd/state.h"

void set_camera_reference_z_for_board_width(struct RESOURCE_CAMERA *);


void set_resource_light(int n, VECTOR *v, CVECTOR *c)
{
 resource_lights[n].vx = v->vx;
 resource_lights[n].vy = v->vy;
 resource_lights[n].vz = v->vz;
 resource_lights[n].r = c->r;
 resource_lights[n].g = c->g;
 resource_lights[n].b = c->b;
 GsSetFlatLight(n, &resource_lights[n]);
}

void update_resource_lights(void)
{
 VECTOR v;
 CVECTOR c;
 v.vx = resource_view.vrx - resource_view.vpx;
 v.vy = resource_view.vry - resource_view.vpy;
 v.vz = resource_view.vrz - resource_view.vpz;
 c.r = 192; c.g = 192; c.b = 192;
 set_resource_light(0, &v, &c);
 v.vx = -v.vx;
 v.vy = -v.vy;
 v.vz = -v.vz;
 c.r = 80; c.g = 80; c.b = 80;
 set_resource_light(1, &v, &c);
 v.vz = 0;
 v.vx = 0;
 v.vy = 1;
 c.r = c.g = c.b = (player_config->camera.pitch + 1024) / 8;
 set_resource_light(2, &v, &c);
}

void init_resource_lighting(void)
{
 GsSetAmbient(0, 0, 0);
 GsSetLightMode(GS_LIGHT_MODE_NORMAL);
}

void set_resource_view(int x, int z)
{
 resource_view.vpx = x * 2000;
 resource_view.vpy = -800 - (x + z) * 400;
 resource_view.vpz = -z * 1000;
 resource_view.vrx = x * 530;
 resource_view.vry = 0;
 resource_view.vrz = z * 530;
}

void update_resource_view(int width, int depth, struct RESOURCE_CAMERA *c)
{
 c->pitch = c->pitch < -1016 ? -1016 : c->pitch > 0 ? 0 : c->pitch;
 c->distance = c->distance < 5000 ? 5000 : c->distance > 45000 ? 45000 : c->distance;
 if (player_config->camera.yaw < 0) player_config->camera.yaw = player_config->camera.yaw % 4096 + 4096;
 else player_config->camera.yaw %= 4096;
 resource_view.vrx = c->x;
 resource_view.vry = c->y;
 resource_view.vrz = c->z;
 resource_view.vpx = resource_view.vrx + c->distance * rcos(c->pitch) / 4096 * rsin(c->yaw) / 4096;
 resource_view.vpy = resource_view.vry + c->distance * rsin(c->pitch) / 4096;
 resource_view.vpz = resource_view.vrz + c->distance * rcos(c->pitch) / 4096 * rcos(c->yaw) / 4096;
 update_resource_lights();
}

/* Set the front camera for game-mode index n (0-3). Each mode supplies its own pitch, positive yaw, distance and target height. */
void resource_view_front(int n, struct RESOURCE_CAMERA *c)
{
 mode_configs[n].camera.x = mode_configs[n].width * 530;
 mode_configs[n].camera.z = mode_configs[n].depth * 530;
 switch (n) {
 case GAME_MODE_TRIAL:
  mode_configs[n].camera.pitch = -364;
  mode_configs[n].camera.yaw = 1616;
  mode_configs[n].camera.distance = 17840;
  mode_configs[n].camera.y = 488;
  break;
 case GAME_MODE_BATTLE:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.yaw = 1650;
  mode_configs[n].camera.distance = 18480;
  mode_configs[n].camera.y = 424;
  break;
 case GAME_MODE_WARS:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.yaw = 1752;
  mode_configs[n].camera.distance = 24640;
  mode_configs[n].camera.y = 349;
  break;
 case GAME_MODE_PUZZLE:
  mode_configs[n].camera.pitch = -341;
  mode_configs[n].camera.yaw = 1638;
  mode_configs[n].camera.distance = 13872;
  mode_configs[n].camera.y = 168;
  break;
 }
 set_camera_reference_z_for_board_width(&player_config->camera);
}

/* Set the side camera at yaw 2048. Game-mode indices 0-3 select the same pitch, distance and target height as the front preset. */
void resource_view_side(int n, struct RESOURCE_CAMERA *c)
{
 mode_configs[n].camera.yaw = 2048;
 mode_configs[n].camera.x = mode_configs[n].width * 530;
 mode_configs[n].camera.z = mode_configs[n].depth * 530;
 switch (n) {
 case GAME_MODE_TRIAL:
  mode_configs[n].camera.pitch = -364;
  mode_configs[n].camera.distance = 17840;
  mode_configs[n].camera.y = 488;
  break;
 case GAME_MODE_BATTLE:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.distance = 18480;
  mode_configs[n].camera.y = 424;
  break;
 case GAME_MODE_WARS:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.distance = 24640;
  mode_configs[n].camera.y = 349;
  break;
 case GAME_MODE_PUZZLE:
  mode_configs[n].camera.pitch = -341;
  mode_configs[n].camera.distance = 13872;
  mode_configs[n].camera.y = 168;
  break;
 }
 set_camera_reference_z_for_board_width(&player_config->camera);
}

/* Set the back camera for game-mode index n (0-3), negating the corresponding front yaw while retaining its framing. */
void resource_view_back(int n, struct RESOURCE_CAMERA *c)
{
 mode_configs[n].camera.x = mode_configs[n].width * 530;
 mode_configs[n].camera.z = mode_configs[n].depth * 530;
 switch (n) {
 case GAME_MODE_TRIAL:
  mode_configs[n].camera.pitch = -364;
  mode_configs[n].camera.yaw = -1616;
  mode_configs[n].camera.distance = 17840;
  mode_configs[n].camera.y = 488;
  break;
 case GAME_MODE_BATTLE:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.yaw = -1650;
  mode_configs[n].camera.distance = 18480;
  mode_configs[n].camera.y = 424;
  break;
 case GAME_MODE_WARS:
  mode_configs[n].camera.pitch = -375;
  mode_configs[n].camera.yaw = -1752;
  mode_configs[n].camera.distance = 24640;
  mode_configs[n].camera.y = 349;
  break;
 case GAME_MODE_PUZZLE:
  mode_configs[n].camera.pitch = -341;
  mode_configs[n].camera.yaw = -1638;
  mode_configs[n].camera.distance = 13872;
  mode_configs[n].camera.y = 168;
  break;
 }
 set_camera_reference_z_for_board_width(&player_config->camera);
}

/* Set a near-overhead camera at pitch -1016 and yaw 2048. Game modes 0-3 use distances 17840, 18480, 24640 and 13872 respectively. */
void resource_view_above(int n, struct RESOURCE_CAMERA *c)
{
 mode_configs[n].camera.pitch = -1016;
 mode_configs[n].camera.yaw = 2048;
 mode_configs[n].camera.x = mode_configs[n].width * 530;
 mode_configs[n].camera.z = mode_configs[n].depth * 530;
 switch (n) {
 case GAME_MODE_TRIAL:
  mode_configs[n].camera.distance = 17840;
  mode_configs[n].camera.y = 488;
  break;
 case GAME_MODE_BATTLE:
  mode_configs[n].camera.distance = 18480;
  mode_configs[n].camera.y = 424;
  break;
 case GAME_MODE_WARS:
  mode_configs[n].camera.distance = 24640;
  mode_configs[n].camera.y = 349;
  break;
 case GAME_MODE_PUZZLE:
  mode_configs[n].camera.distance = 13872;
  mode_configs[n].camera.y = 168;
  break;
 }
 set_camera_reference_z_for_board_width(&player_config->camera);
}

/* Select a view for game-mode index n: mode 0 is front, 1 side, 2 back and 3 overhead. Clear roll and parent coordinates after selection. */
void select_resource_view(int n, int mode, struct RESOURCE_CAMERA *value)
{
 switch (mode) {
 case RESOURCE_VIEW_FRONT: resource_view_front(n, value); break;
 case RESOURCE_VIEW_SIDE: resource_view_side(n, value); break;
 case RESOURCE_VIEW_BACK: resource_view_back(n, value); break;
 case RESOURCE_VIEW_ABOVE: resource_view_above(n, value); break;
 }
 resource_view.rz = 0;
 resource_view.super = 0;
}

void init_resource_view(void)
{
 GsSetProjection(1000);
 resource_view_front(ginfo.mode, &player_config->camera);
 resource_view.rz = 0;
 resource_view.super = 0;
 GsSetOrign(display_state.width, display_state.height);
 update_resource_view(player_config->width, player_config->depth, &mode_configs[ginfo.mode].camera);
 resource_view.rz = 0;
 resource_view.super = 0;
 GsSetRefView2(&resource_view);
}
