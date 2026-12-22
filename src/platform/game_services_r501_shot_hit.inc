/* Original cannon5C28 shake,5154 world ray and52B8 ship OBB. */
static int r501_cannon_sine(float phase, float *sn, uint32_t *pc)
{
  float cs;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(phase, sn, &cs, GH_STATIC_BINARY32_REFERENCE, pc)) {
    *pc = 0x1f7ef0;
    return 1;
  }
  return 0;
}
static int r501_cannon_shake_5c28(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  if (c->shake60) {
    float phase = r501_cannon_div((float)c->selected, 15);
    phase = room_r501_first_add(phase, -(float)(int32_t)phase);
    phase = room_r501_first_add(room_r501_first_mul(phase, room_r501_first_float(0x40c90fdb)),
                                -room_r501_first_float(0x40490fdb));
    float sn;
    if (r501_cannon_sine(phase, &sn, pc))
      return 1;
    float strength = r501_cannon_div((float)c->shake60, 15);
    float x = room_r501_first_mul(room_r501_first_mul(sn, strength), room_r501_first_float(0x3e99999a));
    phase = r501_cannon_div((float)c->shake60, 5);
    phase = room_r501_first_add(phase, -(float)(int32_t)phase);
    phase = room_r501_first_add(room_r501_first_mul(phase, room_r501_first_float(0x40c90fdb)),
                                -room_r501_first_float(0x40490fdb));
    if (r501_cannon_sine(phase, &sn, pc))
      return 1;
    float y = room_r501_first_mul(room_r501_first_mul(sn, strength), room_r501_first_float(0x3e19999a));
    gh_game_pl_camera *camera = &s->fixed_camera.camera;
    if (!camera->constructed || s->b.init->active_camera != camera->identity) {
      *pc = 0x5d08;
      return 1;
    }
    float eye[3] = {x, room_r501_first_add(room_r501_first_float(0x40aa8f5c), y),
                    room_r501_first_float(0x41c28f5c)};
    float target[3] = {x, room_r501_first_add(room_r501_first_float(0x40aa3d71), y),
                       room_r501_first_float(0x420b147b)};
    /* Same displacement on eye/target: original does not reset rotation. */
    memcpy(camera->fields + 0x210, eye, 12);
    memcpy(camera->fields + 0x200, target, 12);
    ++c->shake60;
    if (c->shake60 >= 15)
      c->shake60 = 0;
  }
  if (c->selected == 0) {
    if (!s->b.display || !s->b.display->initialized) {
      *pc = 0x5df0;
      return 1;
    }
    c->base0->flags &= ~0x20000000u;
    room_r501_cannon_alpha(c->base0, 128);
    c->base0->pos_x = (float)s->b.display->screen_width * .5f;
    c->base0->pos_y =
        room_r501_first_mul((float)s->b.display->screen_lines, room_r501_first_float(0x3ee66666));
    c->number_speed = -3.5f;
    c->number_offset = 0;
    c->selected = 1;
  } else if (c->selected > 0) {
    float amplitude = room_r501_first_mul(r501_cannon_div((float)(30 - c->selected), 30), 7);
    if (amplitude < 0)
      amplitude = 0;
    float alpha =
        room_r501_first_mul((float)(c->base0->color_base >> 24), room_r501_first_float(0x3f47ae14));
    room_r501_cannon_alpha(c->base0, (int32_t)alpha);
    float phase = room_r501_first_mul((float)(c->selected * 456), room_r501_first_float(0x3c8efa35)), angle,
          sn;
    if (gh_id_angle_reference_001f7d48(phase, &angle)) {
      *pc = 0x1f7d48;
      return 1;
    }
    if (r501_cannon_sine(angle, &sn, pc))
      return 1;
    c->base0->pos_x =
        room_r501_first_add((float)s->b.display->screen_width * .5f, room_r501_first_mul(sn, amplitude));
    phase = room_r501_first_mul((float)(c->selected * 234), room_r501_first_float(0x3c8efa35));
    if (gh_id_angle_reference_001f7d48(phase, &angle)) {
      *pc = 0x1f7d48;
      return 1;
    }
    float cs;
    if (gh_id_cos_reference_001f7fb8(angle, &cs)) {
      *pc = 0x1f7fb8;
      return 1;
    }
    c->base0->pos_y =
        room_r501_first_add(room_r501_first_add(room_r501_first_mul((float)s->b.display->screen_lines,
                                                                    room_r501_first_float(0x3ee66666)),
                                                c->number_offset),
                            room_r501_first_mul(cs, amplitude));
    c->number_offset = room_r501_first_add(c->number_offset, c->number_speed);
    c->number_speed = room_r501_first_mul(c->number_speed, room_r501_first_float(0x3f6147ae));
    if (++c->selected >= 60) {
      c->selected = -1;
      c->base0->flags |= 0x20000000u;
    }
  }
  return 0;
}
static int r501_cannon_impact_scaled(gh_game_services *s, unsigned index, uint32_t scale,
                                     const float position[3], unsigned bank, unsigned program, uint32_t *pc)
{
  gh_effect_create_call *call = &s->r501_cannon.impact_effect;
  uint32_t xyz[3];
  memcpy(xyz, position, 12);
  if (!call->active || call->complete) {
    if (gh_effect_create_r501_cannon_impact_scaled_begin_00306838(call, index, xyz, scale)) {
      *pc = 0x306838;
      return 1;
    }
  } else if (call->request.index != index || call->configuration_nested_scale != scale ||
             memcmp(call->configuration_positioned_position, xyz, 12)) {
    *pc = 0x306838;
    return 1;
  }
  const gh_effect_create_bindings bindings = {
      .storage = player_effect_storage(s),
      .work = s->b.work,
      .random = &s->b.init->random,
      .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
  if (gh_game_effect_create_00306528(call, &bindings) || !call->complete) {
    *pc = call->frontier ? call->frontier : 0x306528;
    return 1;
  }
  const gh_r020_move_callbacks *cb = &s->b.title_callbacks;
  *pc = 0x2cb8a0;
  if (!cb->program_se || cb->program_se(cb->context, bank, program, pc))
    return 1;
  return 0;
}
static int r501_cannon_impact(gh_game_services *s, unsigned index, const float position[3], unsigned bank,
                              unsigned program, uint32_t *pc)
{
  return r501_cannon_impact_scaled(s, index, index == 0x12 ? 0x40000000u : 0x3f800000u, position, bank,
                                   program, pc);
}
/* UFO state8 original7270 splash and72A0 SE2/50. */
static int room_r501_ufo_ground_7270(gh_game_services *s, const float position[3], uint32_t *pc)
{
  return r501_cannon_impact_scaled(s, 0x55, 0x40000000u, position, 2, 0x50, pc);
}
static int r501_cannon_world_hit_5154(gh_game_services *s, gh_om_object *shot, uint8_t *p, uint32_t *pc)
{
  gh_scene_ray_report report = {0};
  float point[4] = {0, 0, 0, 1};
  gh_scene_ray_request ray = {.mask = 7,
                              .flags = 0,
                              .segmented = 1,
                              .hit_position = point,
                              .report_limit = 1,
                              .native_reports = &report};
  memcpy(ray.from, shot->view.bytes + 0x490, 12);
  ray.from[3] = 1;
  memcpy(ray.to, shot->view.alias_f0, 12);
  ray.to[3] = 1;
  int hit;
  if (gh_scene_ray_query_00131e10(&s->scene_tables, &ray, &hit, pc))
    return 1;
  if (!hit)
    return 0;
  p[0x24] = 1;
  if (!report.attributes || report.attribute_bytes < 8) {
    *pc = 0x516c;
    return 1;
  }
  int water = (u32(report.attributes + 4) & 0x400) != 0;
  if (r501_cannon_impact(s, water ? 0x55 : 0x12, point, water ? 2 : 0, water ? 0x50 : 0x5b, pc))
    return 1;
  memset(shot->view.alias_f0, 0, 12);
  return 0;
}
/* 2BDA20 constructs the eight transformed corners: X/Z are half extents,
 * local Y runs0..height. Native binary32 plane tests retain that geometry. */
static int r501_cannon_rectbox_2bda20(const float matrix[16], const float size[3], const float point[3],
                                      int *inside, uint32_t *pc)
{
  float corners[8][4], center[4], local[3] = {0, room_r501_first_mul(size[1], .5f), 0};
  if (gh_scene_at_apply_world_001508d8(matrix, local, center)) {
    *pc = 0x1508d8;
    return 1;
  }
  for (unsigned i = 0; i < 8; i++) {
    local[0] = room_r501_first_mul(size[0], (i & 1) ? .5f : -.5f);
    local[1] = (i & 4) ? size[1] : 0;
    local[2] = room_r501_first_mul(size[2], (i & 2) ? .5f : -.5f);
    if (gh_scene_at_apply_world_001508d8(matrix, local, corners[i])) {
      *pc = 0x1508d8;
      return 1;
    }
  }
  static const uint8_t faces[6][3] = {{0, 1, 3}, {4, 6, 7}, {0, 4, 5}, {2, 3, 7}, {0, 2, 6}, {1, 5, 7}};
  *inside = 1;
  for (unsigned f = 0; f < 6; f++) {
    const float *a = corners[faces[f][0]], *b = corners[faces[f][1]], *c = corners[faces[f][2]];
    float u[3], v[3], normal[3];
    for (unsigned i = 0; i < 3; i++) {
      u[i] = room_r501_first_add(b[i], -a[i]);
      v[i] = room_r501_first_add(c[i], -a[i]);
    }
    for (unsigned i = 0; i < 3; i++) {
      unsigned j = (i + 1) % 3, k = (i + 2) % 3;
      normal[i] = room_r501_first_add(room_r501_first_mul(u[j], v[k]), -room_r501_first_mul(u[k], v[j]));
    }
    float side = 0, reference = 0;
    for (unsigned i = 0; i < 3; i++) {
      side =
          room_r501_first_add(side, room_r501_first_mul(normal[i], room_r501_first_add(point[i], -a[i])));
      reference = room_r501_first_add(
          reference, room_r501_first_mul(normal[i], room_r501_first_add(center[i], -a[i])));
    }
    if (!isfinite(side) || !isfinite(reference) || reference == 0) {
      *pc = 0x2bda20;
      return 1;
    }
    if ((reference > 0 && side < 0) || (reference < 0 && side > 0)) {
      *inside = 0;
      return 0;
    }
  }
  return 0;
}
static int r501_cannon_ship_hit_52b8(gh_game_services *s, gh_om_object *shot, uint8_t *p, uint32_t *pc)
{
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  float center[3];
  if (ship->state == 5 || ship->state == 6)
    memcpy(center, ship->offset, 12);
  else {
    for (unsigned i = 0; i < 3; i++)
      center[i] = room_r501_first_add(ship->base_position[i], ship->offset[i]);
    center[1] = room_r501_first_add(center[1], ship->vertical_wave);
  }
  const float scale[3] = {1, 1, 1};
  float matrix[16];
  if (gh_actor_matrix_compose_00147a48(center, ship->rotation, scale, 0, matrix,
                                       GH_STATIC_BINARY32_REFERENCE, pc))
    return 1;
  const float factor = room_r501_first_float(0x3eb33333);
  float size[3] = {room_r501_first_mul(10.5f, factor), room_r501_first_mul(9, factor),
                   room_r501_first_mul(33, factor)},
        point[3];
  memcpy(point, shot->view.alias_f0, 12);
  int hit;
  if (r501_cannon_rectbox_2bda20(matrix, size, point, &hit, pc))
    return 1;
  if (!hit)
    return 0;
  if (r501_cannon_impact(s, 0x12, point, 0, 0x5b, pc))
    return 1;
  int number = ship->destroyed94 + 1;
  if (number < 0)
    number = 0;
  if (number > 15)
    number = 15;
  ship->destroyed94 = number;
  if (number >= 15) {
    ship->state = 7;
    ship->dead9a = 1;
    ship->timer = 120;
    ship->cannon_enabled_a0 = 0;
    ship->opacity = 1;
  }
  p[0x2c] = p[0x24] = 1;
  memset(shot->view.alias_f0, 0, 12);
  s->r501_cannon.selected = 0;
  return 0;
}
static int r501_cannon_ufo_hit_5518(gh_game_services *s, gh_om_object *shot, uint8_t *p, uint32_t *pc)
{
  gh_r501_first_ufo_state *u = &s->r501_first_ufo;
  float center[3];
  for (unsigned i = 0; i < 3; i++)
    center[i] = room_r501_first_add(u->base_position[i], u->offset[i]);
  float phase = room_r501_first_add(room_r501_first_mul(u->bob_phase, room_r501_first_float(0x40c90fdb)),
                                    -room_r501_first_float(0x40490fdb)),
        sn;
  if (r501_cannon_sine(phase, &sn, pc))
    return 1;
  center[1] = room_r501_first_add(center[1], sn);
  /* 553C..5674: size40*.21, lower corner at centerY-halfheight. */
  float extent = room_r501_first_mul(40, room_r501_first_float(0x3e570a3d));
  center[1] = room_r501_first_add(center[1], -room_r501_first_mul(extent, .5f));
  const float size[3] = {extent, extent, extent}, rotation[3] = {0}, scale[3] = {1, 1, 1};
  float matrix[16], point[3];
  memcpy(point, shot->view.alias_f0, 12);
  if (gh_actor_matrix_compose_00147a48(center, rotation, scale, 0, matrix, GH_STATIC_BINARY32_REFERENCE,
                                       pc))
    return 1;
  int hit;
  if (r501_cannon_rectbox_2bda20(matrix, size, point, &hit, pc))
    return 1;
  if (!hit)
    return 0;
  if (r501_cannon_impact(s, 0x12, point, 0, 0x5b, pc))
    return 1;
  ++u->escape_count60;
  if (u->escape_count60 >= 2) {
    gh_actor_model *model = NULL;
    if (gh_om_factory_model_at(&s->om_factory, u->model, &model) || !model || !model->ready ||
        model->root.original_vtable214 != 0x428a20) {
      *pc = 0x56f4;
      return 1;
    }
    static const uint8_t names[4][8] = {
        {'u', 'f', 'o', '1'}, {'u', 'f', 'o', '2'}, {'u', 'f', 'o', '3'}, {'u', 'f', 'o', '4'}};
    for (unsigned i = 0; i < 4; i++) {
      int found;
      if (gh_actor_model_set_mesh_visible_0014a338(model, names[i], 8, i == 0, &found)) {
        *pc = 0x14a338;
        return 1;
      }
    }
    u->state = 8;
    u->mesh_cursor = -1;
    u->opacity = 1;
    if (!s->b.save.bytes || s->b.save.size < 0x18) {
      *pc = 0x577c;
      return 1;
    }
    w32(s->b.save.bytes + 0x14, u32(s->b.save.bytes + 0x14) | 0x10000000u);
    const gh_r020_move_callbacks *cb = &s->b.title_callbacks;
    *pc = 0x2cb8a0;
    if (!cb->program_se || cb->program_se(cb->context, 2, 0xf1, pc))
      return 1;
  } else if (u->state == 3)
    u->state = 4;
  p[0x2c] = p[0x24] = 1;
  memset(shot->view.alias_f0, 0, 12);
  s->r501_cannon.selected = 0;
  return 0;
}
