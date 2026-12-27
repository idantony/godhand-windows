/* R301 REL 3760..38F0 and 23A8 both rotate a local velocity by
 * MtxInitRotVec (Y only). Use the game's table and original matrix order. */
static int room_r301_velocity(gh_game_services *s, const float from[3], const float to[3],
                              const float local[4], float rotation[4], float velocity[4], uint32_t *pc)
{
  const float zero[3] = {0}, unit[3] = {1, 1, 1};
  float matrix[16];
  rotation[0] = rotation[2] = 0;
  rotation[3] = 1;
  if (gh_player_target_angle_002da038(s->b.boot_elf, s->b.boot_elf_bytes, from, to, 0,
                                      room_r301_float(0x40490fdb), rotation + 1, pc) ||
      gh_actor_matrix_compose_00147a48(zero, rotation, unit, 0, matrix, GH_STATIC_BINARY32_REFERENCE, pc))
    return 1;
  for (unsigned i = 0; i < 4; i++) {
    volatile float x = matrix[i] * local[0], y = matrix[4 + i] * local[1], z = matrix[8 + i] * local[2],
                   w = matrix[12 + i] * local[3];
    volatile float xy = x + y, xyz = xy + z;
    velocity[i] = xyz + w;
    if (!isfinite(velocity[i])) {
      *pc = 0x3858;
      return 1;
    }
  }
  return 0;
}

/* One CreateObj/Init/SetMove/SetEffect/SeCall per shot, even when a
 * downstream call suspends after publishing its original object. */
static int room_r301_ball_3760(gh_game_services *s, unsigned source, unsigned *slot, uint32_t *pc)
{
  static const unsigned effect[4] = {1, 3, 4, 2};
  struct r301_ball_call *call = &s->r301_ball_call;
  *slot = UINT_MAX;
  if (source >= 4 || (call->stage && (call->source != source || call->slot >= 5 || call->reflect))) {
    *pc = 0x3760;
    return 1;
  }
  if (!call->stage) {
    for (unsigned i = 0; i < 4; i++)
      if (!s->r301_cannon.scroll[i])
        return 0;
    unsigned i = 0;
    while (i < 5 && (s->r301_cannon.ball[i].flags & 1u))
      i++;
    if (i == 5)
      return 0;
    gh_at_native_unit at = {0};
    float center[3];
    const gh_scene_mesh_object *owner = NULL;
    gh_title_player_view root = {0};
    if (gh_scene_at_find_id_002c3118(&s->scene_at, 1, &at) || !at.bytes ||
        gh_scene_at_center_002c0e78(at, center)) {
      *pc = 0x2c0e78;
      return 1;
    }
    if (gh_scene_meshes_registered_root(&s->meshes, s->r301_cannon.scroll[source], &owner, &root) ||
        !owner || !root.alias_f0) {
      *pc = 0x37e4;
      return 1;
    }
    memcpy(call->pos, root.alias_f0, 12);
    if (room_r301_velocity(s, call->pos, center, s->r301_cannon.vector[source], call->rotation,
                           call->velocity, pc))
      return 1;
    call->stage = 1;
    call->slot = i;
    call->source = source;
  }
  const unsigned i = call->slot;
  if (call->stage == 1) {
    gh_om_object *o = NULL;
    if (gh_om_factory_create_0030fa98(&s->om_factory, &call->create, 0x3b2, 0xffff, &o)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return 1;
    }
    /* 3898 returns the chosen slot even on the 20F0 original NULL path. */
    if (!o) {
      *slot = i;
      memset(call, 0, sizeof(*call));
      return 0;
    }
    s->r301_cannon.ball[i].object = o;
    call->stage = 2;
  }
  gh_om_object *o = s->r301_cannon.ball[i].object;
  if (!o || o != call->create.object) {
    *pc = 0x20ec;
    return 1;
  }
  if (call->stage == 2) {
    if (gh_om_factory_initialize_runtime_3b2_001b37d0(&s->om_factory, o)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1b37d0;
      return 1;
    }
    if (!o->view.alias_f0) {
      *pc = 0x2110;
      return 1;
    }
    memcpy(o->view.alias_f0, call->pos, 12);
    for (unsigned j = 0; j < 3; j++)
      w32(o->view.bytes + 0x110 + 4 * j, 0x3fc00000);
    call->stage = 3;
  }
  if (call->stage == 3) {
    if (gh_om3b2_set_move_001b3910(o, call->rotation, call->velocity, s->r301_cannon.angular_speed, pc))
      return 1;
    s->r301_cannon.ball[i].source = (uint16_t)source;
    s->r301_cannon.ball[i].flags = 1;
    call->stage = 4;
  }
  if (call->stage == 4) {
    const gh_effect_create_request req = {.bank = 1, .index = effect[source], .mode = -1, .selector = -1};
    if (gh_effect_create_begin(&call->effect, &req)) {
      *pc = 0x306528;
      return 1;
    }
    call->stage = 5;
  }
  if (call->stage == 5) {
    const gh_effect_create_bindings b = {
        .storage = player_effect_storage(s),
        .work = s->b.work,
        .random = &s->b.init->random,
        .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
    if (gh_game_effect_create_00306528(&call->effect, &b) || !call->effect.complete) {
      *pc = call->effect.frontier ? call->effect.frontier : 0x306528;
      return 1;
    }
    call->stage = 6;
  }
  if (room_r301_ball_sound_2098(s, o, pc))
    return 1;
  memset(call, 0, sizeof(*call));
  *slot = i;
  return 0;
}

/* 2220 scans the live object array. A marked ball needs no second
 * state write. Dropping the controller reference never frees the object. */
static int room_r301_ball_2220(gh_game_services *s, unsigned i, uint32_t *pc)
{
  if (i >= 5) {
    *pc = 0x2220;
    return 1;
  }
  gh_om_object *o = s->r301_cannon.ball[i].object;
  if (!o)
    return 0;
  if (!room_r301_cannon_ball_live(s, i)) {
    *pc = 0x224c;
    return 1;
  }
  if (!(u32(o->view.bytes + 0x250) & 0x80000000u))
    o->view.bytes[0x2f4] = 2;
  s->r301_cannon.ball[i].object = NULL;
  s->r301_cannon.ball[i].source = 0;
  s->r301_cannon.ball[i].flags = 0;
  return 0;
}
static int room_r301_ball_38f8(gh_game_services *s, unsigned i, uint32_t *pc)
{
  return i < 5 ? room_r301_ball_2220(s, i, pc) : 0;
}

static int room_r301_ball_22a0(gh_game_services *s, unsigned i, uint32_t *pc)
{
  if (i >= 5) {
    *pc = 0x22a0;
    return 1;
  }
  gh_om_object *o = s->r301_cannon.ball[i].object;
  if (!o || !s->r301_cannon.camera)
    return 0;
  if (s->r301_cannon.camera != &s->fixed_camera || !room_r301_cannon_ball_live(s, i) || !o->view.alias_f0) {
    *pc = 0x22e4;
    return 1;
  }
  float eye[3], pos[3];
  volatile float sum = 0;
  memcpy(eye, s->fixed_camera.camera.fields + 0x210, 12);
  memcpy(pos, o->view.alias_f0, 12);
  for (unsigned j = 0; j < 3; j++) {
    volatile float d = pos[j] - eye[j], sq = d * d;
    sum = sum + sq;
  }
  if (!isfinite(sum)) {
    *pc = 0x230c;
    return 1;
  }
  const float distance = sqrtf(sum);
  volatile float d = 25.0f - fminf(distance, 25.0f), relative = d / 25.0f;
  const float scale = relative + 1.0f;
  for (unsigned j = 0; j < 3; j++)
    memcpy(o->view.bytes + 0x110 + 4 * j, &scale, 4);
  return 0;
}

static int room_r301_ball_23a8(gh_game_services *s, unsigned i, uint32_t *pc)
{
  struct r301_ball_call *call = &s->r301_ball_call;
  if (i >= 5 || !room_r301_cannon_ball_live(s, i) || (call->stage && (!call->reflect || call->slot != i))) {
    *pc = 0x23a8;
    return 1;
  }
  gh_om_object *o = s->r301_cannon.ball[i].object;
  if (!call->stage) {
    const float target[3] = {-6, room_r301_float(0x4098f5c3), 0};
    const float local[4] = {0, 0, room_r301_float(0x40155555), 1};
    if (!o->view.alias_f0) {
      *pc = 0x23fc;
      return 1;
    }
    memcpy(call->pos, o->view.alias_f0, 12);
    if (room_r301_velocity(s, call->pos, target, local, call->rotation, call->velocity, pc))
      return 1;
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&s->b.init->random, &draw)) {
      *pc = 0x30f348;
      return 1;
    }
    volatile float lift = (float)(draw % 5) * room_r301_float(0x3e99999a), rise = lift + 10.0f;
    call->velocity[1] = rise / 30.0f;
    call->stage = 1;
    call->slot = i;
    call->reflect = 1;
  }
  if (gh_om3b2_set_move_001b3910(o, call->rotation, call->velocity, room_r301_float(0xbca3d70a), pc))
    return 1;
  s->r301_cannon.ball[i].flags |= 0x10u;
  memset(call, 0, sizeof(*call));
  return 0;
}
