/* Original R501 active cannon input6218 and no-hit frame path4FD4..6068. */
static void room_r501_cannon_alpha(gh_id_entry *, int);
static int room_r501_cannon_ui_frame(gh_game_services *, uint32_t *);
static float r501_cannon_div(float a, float b)
{
  volatile float f = a / b;
  return f;
}
static gh_om_object *r501_cannon_shot_object(gh_game_services *s, uint32_t handle)
{
  for (size_t i = 0; i < s->om_factory.count; i++) {
    gh_om_object *o = s->om_factory.objects + i;
    if (o->handle == handle && o->registered && o->runtime_created && o->runtime_kind == 0x3b2 &&
        o->view.original_vtable214 == 0x428650 && o->view.bytes && o->view.size >= 0x770 &&
        o->view.alias_f0)
      return o;
  }
  return NULL;
}
static int r501_cannon_velocity(gh_r501_cannon_task *c, float v[3], uint32_t *pc)
{
  const float angles[4] = {c->pitch, c->yaw, 0, 1};
  float matrix[16];
  if (gh_actor_matrix_rotation_00147728(angles, 4, matrix, GH_STATIC_BINARY32_REFERENCE, pc))
    return 1;
  for (unsigned i = 0; i < 3; i++)
    v[i] = room_r501_first_mul(matrix[8 + i], room_r501_first_float(0x40733333));
  return 0;
}
static int r501_cannon_input_6218(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  const uint8_t *w = (uint8_t *)s->b.work;
  float vertical = (float)((int)w[0x63] - 128) * .0078125f,
        horizontal = (float)((int)w[0x62] - 128) * .0078125f;
  if (fabsf(vertical) < .25f)
    vertical = 0;
  if (fabsf(horizontal) < .25f)
    horizontal = 0;
  if (c->cooldown > 0) {
    --c->cooldown;
    return 0;
  }
  if (c->shot_delay > 0)
    --c->shot_delay;
  unsigned level;
  if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
    *pc = 0x1fa010;
    return 1;
  }
  float pitch_acc = room_r501_first_float(level < 4 ? 0x3aa02279 : 0x3a64c388),
        yaw_acc = room_r501_first_float(level < 4 ? 0x3ab702d3 : 0x3a89421e);
  float pitch_damping = room_r501_first_float(level < 4 ? 0x3f4ccccd : 0x3f6b851f),
        yaw_damping = room_r501_first_float(level < 4 ? 0x3f4ccccd : 0x3f6b851f);
  float pv = room_r501_first_add(c->pitch_speed, -room_r501_first_mul(vertical, pitch_acc)),
        yv = room_r501_first_add(c->yaw_speed, room_r501_first_mul(horizontal, yaw_acc));
  c->pitch = room_r501_first_add(c->pitch, pv);
  c->yaw = room_r501_first_add(c->yaw, yv);
  c->pitch_speed = room_r501_first_mul(pv, pitch_damping);
  c->yaw_speed = room_r501_first_mul(yv, yaw_damping);
  float low = room_r501_first_float(0xbeb2b8c2), high = room_r501_first_float(0xbd567750),
        yaw_high = room_r501_first_float(0x3eb2b8c2);
  if (c->pitch < low)
    c->pitch = low;
  if (c->pitch > high)
    c->pitch = high;
  if (c->yaw < low)
    c->yaw = low;
  if (c->yaw > yaw_high)
    c->yaw = yaw_high;
  if (c->shot_delay > 0 || !(u32(w + 8) & 0xf0u))
    return 0;
  unsigned slot = 0;
  while (slot < 15 && c->projectile[slot].pointer)
    ++slot;
  if (slot == 15)
    return 0;
  const gh_r020_move_callbacks *cb = &s->b.title_callbacks;
  *pc = 0x2cb8a0;
  if (!cb->program_se || cb->program_se(cb->context, 0, 0x104, pc))
    return 1;
  c->cooldown = 1;
  c->shot_delay = 35;
  gh_r207_allocation memory = {0};
  if (gh_heap_allocate(s->b.assets->heap, 0x30, 16, &memory)) {
    *pc = 0x64a0;
    return 1;
  }
  c->projectile[slot] = memory;
  float v[3];
  if (r501_cannon_velocity(c, v, pc))
    return 1;
  uint32_t handle = u32((uint8_t *)s->r501_work.pointer + 0x344 + slot * 4);
  gh_om_object *o = handle ? r501_cannon_shot_object(s, handle) : NULL;
  if (handle && !o) {
    *pc = 0x653c;
    return 1;
  }
  const float start[4] = {0, room_r501_first_float(0x4090a3d7), room_r501_first_float(0x41d228f6), 1};
  /* Actual VT428650+70=(delta0,1B7E50), shared with3EB. */
  if (o && gh_om3eb_set_position_001b7e50(o, start)) {
    *pc = 0x1b7e50;
    return 1;
  }
  uint8_t *p = memory.pointer;
  w32(p, handle);
  memcpy(p + 0x10, v, 12);
  w32(p + 0x1c, 0x3f800000);
  w32(p + 0x20, 90);
  p[0x24] = 0;
  w32(p + 0x28, 10);
  p[0x2c] = 0;
  c->shake60 = 1;
  return 0;
}
static int r501_cannon_target_57f8(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  float velocity[3];
  if (r501_cannon_velocity(c, velocity, pc))
    return 1;
  float target[3];
  if (ship->state == 5 || ship->state == 6)
    memcpy(target, ship->offset, 12);
  else {
    for (unsigned i = 0; i < 3; i++)
      target[i] = room_r501_first_add(ship->base_position[i], ship->offset[i]);
    target[1] = room_r501_first_add(target[1], ship->vertical_wave);
  }
  float point[4] = {0, room_r501_first_float(0x4090a3d7), room_r501_first_float(0x41d228f6), 1},
        previous[3] = {0};
  for (unsigned step = 0;; step++) {
    int side = point[2] - target[2] >= 0, oldside = previous[2] - target[2] >= 0;
    if (side != oldside || fabsf(point[2]) >= 300)
      break;
    if (step >= 1000) {
      *pc = 0x5950;
      return 1;
    }
    memcpy(previous, point, 12);
    velocity[1] = room_r501_first_add(velocity[1], room_r501_first_float(0xbca3d70a));
    for (unsigned i = 0; i < 3; i++)
      point[i] = room_r501_first_add(point[i], velocity[i]);
  }
  gh_game_pl_camera *camera = enemy_scene_camera(s);
  if (!camera || !camera->constructed || !s->b.display || !s->b.display->initialized) {
    *pc = 0x59e4;
    return 1;
  }
  float projected[4];
  for (unsigned row = 0; row < 4; row++) {
    float value = room_r501_first_mul(room_r501_first_float(u32(camera->fields + row * 4)), point[0]);
    value = room_r501_first_add(
        value, room_r501_first_mul(room_r501_first_float(u32(camera->fields + (4 + row) * 4)), point[1]));
    value = room_r501_first_add(
        value, room_r501_first_mul(room_r501_first_float(u32(camera->fields + (8 + row) * 4)), point[2]));
    projected[row] =
        room_r501_first_add(value, room_r501_first_float(u32(camera->fields + (12 + row) * 4)));
  }
  if (!isfinite(projected[3]) || projected[3] == 0) {
    *pc = 0x59fc;
    return 1;
  }
  float reciprocal = r501_cannon_div(1, projected[3]);
  for (unsigned i = 0; i < 3; i++)
    projected[i] = room_r501_first_mul(projected[i], reciprocal);
  projected[0] = room_r501_first_add(room_r501_first_add(projected[0], -2048),
                                     (float)(s->b.display->screen_width / 2));
  projected[1] = room_r501_first_add(room_r501_first_add(projected[1], -2048),
                                     (float)(s->b.display->screen_lines / 2));
  float scale = room_r501_first_add(r501_cannon_div(room_r501_first_add(projected[2], -20), 30),
                                    room_r501_first_float(0x3f19999a));
  if (scale < .1f)
    scale = .1f;
  if (scale > 1)
    scale = 1;
  c->aim_scale[0] = ship->cannon_enabled_a0 ? scale : 0;
  c->aim[0]->pos_x = projected[0];
  c->aim[0]->pos_y = projected[1];
  c->aim[0]->scale_x = c->aim[0]->scale_y = c->aim_scale[1];
  c->aim_scale[1] = room_r501_first_add(c->aim_scale[1], c->aim_step);
  float difference = room_r501_first_add(c->aim_scale[1], -c->aim_scale[0]);
  if (difference < room_r501_first_float(0xbe4ccccd))
    c->aim_step = room_r501_first_float(0x3d4ccccd);
  difference = room_r501_first_add(c->aim_scale[1], -c->aim_scale[0]);
  if (difference >= 0)
    c->aim_step = -room_r501_first_float(0x3d4ccccd);
  int alpha = (int)nearbyintf(room_r501_first_mul(room_r501_first_mul(c->aim_alpha, c->aim_scale[1]), 128));
  if (alpha < 0)
    alpha = 0;
  if (alpha > 128)
    alpha = 128;
  room_r501_cannon_alpha(c->aim[0], alpha);
  alpha = (int)nearbyintf(room_r501_first_mul(c->aim_scale[1], 128));
  if (alpha < 0)
    alpha = 0;
  if (alpha > 128)
    alpha = 128;
  room_r501_cannon_alpha(c->aim[1], alpha);
  room_r501_cannon_alpha(c->aim[2], alpha);
  return 0;
}
#include "game_services_r501_shot_hit.inc"
static int r501_cannon_battle_frame(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  if (c->input_state == 0 && r501_cannon_input_6218(s, pc))
    return 1;
  float yaw, pitch;
  if (gh_id_angle_reference_001f7d48(c->yaw, &yaw) || gh_id_angle_reference_001f7d48(c->pitch, &pitch)) {
    *pc = 0x1f7d48;
    return 1;
  }
  const gh_scene_mesh_object *o;
  gh_title_player_view dai, cannon;
  if (gh_scene_meshes_registered_root(&s->meshes, c->dai, &o, &dai) ||
      gh_scene_meshes_registered_root(&s->meshes, c->cannon, &o, &cannon)) {
    *pc = 0x5028;
    return 1;
  }
  memcpy(dai.bytes + 0x104, &yaw, 4);
  memcpy(cannon.bytes + 0x104, &yaw, 4);
  memcpy(cannon.bytes + 0x100, &pitch, 4);
  if (gh_scene_meshes_root_refresh_00149eb8(&s->meshes, c->dai, pc) ||
      gh_scene_meshes_root_refresh_00149eb8(&s->meshes, c->cannon, pc))
    return 1;
  for (unsigned i = 0; i < 15; i++)
    if (c->projectile[i].pointer) {
      uint8_t *p = c->projectile[i].pointer;
      uint32_t handle = u32(p);
      gh_om_object *shot = handle ? r501_cannon_shot_object(s, handle) : NULL;
      if (handle && !shot) {
        *pc = 0x50e4;
        return 1;
      }
      float vy =
          room_r501_first_add(room_r501_first_float(u32(p + 0x14)), room_r501_first_float(0xbca3d70a));
      memcpy(p + 0x14, &vy, 4);
      if (shot) {
        float point[3], velocity[3];
        memcpy(point, shot->view.alias_f0, 12);
        memcpy(velocity, p + 0x10, 12);
        for (unsigned j = 0; j < 3; j++)
          point[j] = room_r501_first_add(point[j], velocity[j]);
        memcpy(shot->view.alias_f0, point, 12);
        if ((int32_t)u32(p + 0x28) <= 0 && r501_cannon_world_hit_5154(s, shot, p, pc))
          return 1;
      }
      int32_t warmup = (int32_t)u32(p + 0x28);
      if (warmup > 0)
        w32(p + 0x28, (uint32_t)(warmup - 1));
      int32_t life = (int32_t)u32(p + 0x20) - 1;
      w32(p + 0x20, (uint32_t)life);
      if (life <= 0)
        p[0x24] = 1;
      if (p[0x24]) {
        if (gh_heap_release(s->b.assets->heap, c->projectile[i])) {
          *pc = 0x5270;
          return 1;
        }
        c->projectile[i] = (gh_r207_allocation){0};
        continue;
      }
      if (!p[0x2c]) {
        if (!shot) {
          *pc = 0x529c;
          return 1;
        }
        if (s->r501_first_ship.opacity > room_r501_first_float(0x3e4ccccd) &&
            r501_cannon_ship_hit_52b8(s, shot, p, pc))
          return 1;
        if (!p[0x2c] && s->r501_first_ufo.opacity > room_r501_first_float(0x3e4ccccd) &&
            r501_cannon_ufo_hit_5518(s, shot, p, pc))
          return 1;
      }
    }
  if (r501_cannon_target_57f8(s, pc))
    return 1;
  if (r501_cannon_shake_5c28(s, pc))
    return 1;
  unsigned n = s->r501_first_ship.destroyed94 < 10 ? 2 : 3;
  c->hud[2]->flags |= 0x08000000u;
  c->hud[3]->flags |= 0x08000000u;
  c->hud[n]->flags &= ~0x08000000u;
  c->hud[n]->seed = (uint32_t)s->r501_first_ship.destroyed94;
  return room_r501_cannon_ui_frame(s, pc);
}
