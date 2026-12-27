/* cOm59 1AA510 damage and1AA6C0 breakup. HP and force remain the
 * original1B7380 fields; this cursor only resumes external calls. */
static const gh_om_frame_state *r201_arm_control_frame(const gh_actor_model *m)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om359_registered_owner(m, &factory);
  if (!o)
    return NULL;
  const gh_om359_state *arm = (const gh_om359_state *)o->initialization;
  const gh_om_frame_state *f = arm->pending_frame;
  return f && f->bound && f->runtime_bound && f->factory == factory && f->object == o &&
                 f->handle == o->handle && f->entry == 0x1aa188 && f->phase == 1 && f->special_phase == 2 &&
                 f->runtime.init == arm->common.bindings->init
             ? f
             : NULL;
}
int gh_om359_control_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_om_frame_state *f = r201_arm_control_frame(m);
  if (!f || q != &f->break_sound || q->model != m || q->actor != &f->object->view || m->part_count <= 5 ||
      q->part != m->parts + 5 || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface)
    return 0;
  static const uint8_t zero[12] = {0};
  if (memcmp(q->sequence_record, zero, 12))
    return 0;
  const uint8_t *p = f->object->view.bytes;
  if (f->r201_damage.stage == 20)
    return !p[0x2f4] && (int16_t)half(p + 0x54a) > 0 && word(p + 0x9e0) == 8 &&
           f->damage_calls[0].actor_bytes == p && f->damage_calls[0].phase == 4 &&
           f->damage_calls[0].original_hit == 1 && q->bank == 2 && q->program == 0x8c;
  if (p[0x2f4] != 1 || p[0x2f5] || (int16_t)half(p + 0x54a) > 0)
    return 0;
  return (f->r201_damage.stage == 4 && !q->bank && q->program == 0x5b) ||
         (f->r201_damage.stage == 5 && q->bank == 2 && q->program == 0x87);
}
int gh_om359_control_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_frame_state *f = r201_arm_control_frame(m);
  if (!f || c != &f->activation_effect || !c->active || c->complete || f->object->view.bytes[0x2f4] != 1 ||
      f->object->view.bytes[0x2f5] || (int16_t)half(f->object->view.bytes + 0x54a) > 0 ||
      c->configuration_model || c->configuration_nested_group || c->configuration_nested_flags ||
      c->configuration_positioned_yaw)
    return 0;
  if (f->r201_damage.stage == 3)
    return !c->request.bank && c->request.index == 7 && !c->request.actor && c->request.mode == -1 &&
           c->request.selector == -1 && !c->attachment_selector && c->configuration_positioned == 1 &&
           c->configuration_nested_scale == 0x3f800000 &&
           !memcmp(c->configuration_positioned_position, f->object->view.alias_f0, 12);
  return f->r201_damage.stage == 7 && c->request.bank == 1 && c->request.index == 0xa &&
         c->request.actor == &f->object->view && c->request.mode == 10 &&
         c->request.selector == INT32_MIN && c->attachment_selector == &f->object->view &&
         !c->configuration_positioned && !c->configuration_nested_scale;
}
static gh_object_step_status r201_arm_control_sound(gh_om_frame_state *f, int bank, int program,
                                                    uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  if (!f->runtime.break_sound || arm->common.model.part_count <= 5)
    return fail(f, 0x2cba48, pc, GH_OBJSTEP_UNSUPPORTED);
  f->break_sound = (gh_motion_sound_request){.model = &arm->common.model,
                                             .actor = &f->object->view,
                                             .part = arm->common.model.parts + 5,
                                             .bank = (int16_t)bank,
                                             .program = (int16_t)program};
  arm->pending_frame = f;
  uint32_t handle = 0;
  const gh_actor_motion_status status =
      f->runtime.break_sound(f->runtime.context, &f->break_sound, &handle, pc);
  arm->pending_frame = NULL;
  return status ? fail(f, *pc ? *pc : 0x2cba48, pc, GH_OBJSTEP_CALLEE) : GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_control_effect(gh_om_frame_state *f, int positioned, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  if (!f->runtime.create_effect || !f->object->view.alias_f0)
    return fail(f, positioned ? 0x306838 : 0x306528, pc, GH_OBJSTEP_UNSUPPORTED);
  gh_effect_create_call *call = &f->activation_effect;
  if (!call->active || call->complete) {
    const gh_effect_create_request request = {.bank = positioned ? 0u : 1u,
                                              .index = positioned ? 7u : 10u,
                                              .actor = positioned ? NULL : &f->object->view,
                                              .mode = positioned ? -1 : 10,
                                              .selector = positioned ? -1 : INT32_MIN};
    const gh_effect_status status =
        positioned
            ? gh_effect_create_om359_break_begin_00306838(call, (const uint32_t *)f->object->view.alias_f0)
            : gh_effect_create_begin(call, &request);
    if (status)
      return fail(f, positioned ? 0x306838 : 0x306528, pc, GH_OBJSTEP_ARGUMENT);
    if (!positioned)
      call->attachment_selector = &f->object->view;
  }
  arm->pending_frame = f;
  const gh_object_step_status status =
      f->runtime.create_effect(f->runtime.context, call, &arm->common.model, pc);
  arm->pending_frame = NULL;
  if (status || !call->complete)
    return fail(f, *pc ? *pc : positioned ? 0x306838 : 0x306528, pc, status ? status : GH_OBJSTEP_CALLEE);
  return GH_OBJSTEP_OK;
}
/* 1AA8D8: records are at400+part*60, unlike the generic610 layout.
 * Stage all extraction/random results before committing the six draws/part. */
static gh_object_step_status r201_arm_seed_fragments(gh_om_frame_state *f, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  gh_actor_model *model = &arm->common.model;
  uint8_t *p = f->object->view.bytes;
  if (!f->runtime.fragment_atan_coeff || model->part_count < 6 || p[0x2b4] != model->part_count)
    return fail(f, 0x1aa8d8, pc, GH_OBJSTEP_UNSUPPORTED);
  const unsigned count = model->part_count < 15 ? model->part_count : 15;
  uint8_t records[9][0x60];
  gh_game_mt random = f->runtime.init->random;
  float kick[3];
  for (unsigned j = 0; j < 3; j++)
    kick[j] = mul(number(p + 0x5c0 + 4 * j), .005f);
  kick[1] = add(kick[1], 0.099999994f);
  for (unsigned i = 6; i < count; i++) {
    uint8_t *r = records[i - 6];
    memcpy(r, p + 0x400 + i * 0x60, 0x60);
    const gh_actor_part *node = model->parts + i;
    float matrix[16], angles[3];
    memcpy(matrix, node->bytes + 0x80, sizeof(matrix));
    if (gh_actor_matrix_extract_euler_00147c88(matrix, f->runtime.fragment_atan_coeff, angles,
                                               GH_STATIC_BINARY32_REFERENCE, pc))
      return fail(f, *pc ? *pc : 0x147c88, pc, GH_OBJSTEP_CALLEE);
    memcpy(r, matrix + 12, 12);
    memcpy(r + 0x10, angles, 12);
    for (unsigned j = 0; j < 3; j++) {
      const float velocity = add(kick[j], mul(fragment_random(&random, j == 1), j == 1 ? .3f : .1f));
      memcpy(r + 0x20 + 4 * j, &velocity, 4);
    }
    for (unsigned j = 0; j < 3; j++) {
      const float spin = mul(fragment_random(&random, 0), .1f);
      memcpy(r + 0x30 + 4 * j, &spin, 4);
    }
    for (unsigned j = 0; j < 3; j++)
      put(r + 0x40 + 4 * j, 0x3f800000);
    put(r + 0x50, 0);
    r[0x54] = 1;
    put(r + 0x58, 0xbca3d70a);
  }
  for (unsigned i = 6; i < count; i++) {
    put(model->parts[i].bytes + 0x154, word(model->parts[i].bytes + 0x154) | 0x18u);
    memcpy(p + 0x400 + i * 0x60, records[i - 6], 0x60);
  }
  f->runtime.init->random = random;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_disable(gh_om_frame_state *f, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  gh_scene_dynamic_box_view boxes[3];
  for (unsigned i = 0; i < 3; i++)
    if (!arm->boxes[i] ||
        gh_scene_dynamic_box_view_at(arm->common.bindings->dynamic, arm->boxes[i], boxes + i) ||
        boxes[i].actor != &f->object->view)
      return fail(f, 0x1aab10, pc, GH_OBJSTEP_ARGUMENT);
  if ((arm->attack_created && gh_hitarea_object_set_active_001fd668(&arm->attack, 0, pc)) ||
      (arm->common.hitarea_created && gh_hitarea_object_set_active_001fd668(&arm->common.hitarea, 0, pc)))
    return fail(f, *pc ? *pc : 0x1fd668, pc, GH_OBJSTEP_CALLEE);
  for (unsigned i = 0; i < 3; i++)
    put(boxes[i].bytes + 8, word(boxes[i].bytes + 8) & ~1u);
  if (gh_collision_solid_set_enabled_001351d8(f->runtime.solids, &f->object->view, 0, pc))
    return fail(f, *pc ? *pc : 0x1351d8, pc, GH_OBJSTEP_CALLEE);
  return r201_arm_seed_fragments(f, pc);
}
static gh_object_step_status r201_arm_break(gh_om_frame_state *f, const gh_boot_work *work, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  uint8_t *p = f->object->view.bytes;
  if (p[0x2f5] > 3 || word(p + 0x560) != 0xffffu)
    return fail(f, 0x1aa6c0, pc, GH_OBJSTEP_UNSUPPORTED);
  gh_object_step_status status;
  if (!p[0x2f5]) {
    if (!f->r201_damage.stage)
      f->r201_damage.stage = 1;
    if (f->r201_damage.stage == 1) {
      if (!f->runtime.release_effect)
        return fail(f, 0x306200, pc, GH_OBJSTEP_UNSUPPORTED);
      if (f->runtime.release_effect(f->runtime.context, &f->object->view, 0xb, 0, pc))
        return fail(f, *pc ? *pc : 0x306200, pc, GH_OBJSTEP_CALLEE);
      f->r201_damage.stage = 2;
    }
    if (f->r201_damage.stage == 2) {
      if (!f->runtime.release_effect_timed)
        return fail(f, 0x3063b8, pc, GH_OBJSTEP_UNSUPPORTED);
      if (f->runtime.release_effect_timed(f->runtime.context, &f->object->view, 3, 2, 30, pc))
        return fail(f, *pc ? *pc : 0x3063b8, pc, GH_OBJSTEP_CALLEE);
      f->r201_damage.stage = 3;
    }
    if (f->r201_damage.stage == 3) {
      status = r201_arm_control_effect(f, 1, pc);
      if (status)
        return status;
      f->r201_damage.stage = 4;
    }
    if (f->r201_damage.stage == 4) {
      status = r201_arm_control_sound(f, 0, 0x5b, pc);
      if (status)
        return status;
      f->r201_damage.stage = 5;
    }
    if (f->r201_damage.stage == 5) {
      status = r201_arm_control_sound(f, 2, 0x87, pc);
      if (status)
        return status;
      f->r201_damage.stage = 6;
    }
    if (f->r201_damage.stage == 6) {
      status = r201_arm_disable(f, pc);
      if (status)
        return status;
      f->r201_damage.stage = 7;
    }
    if (f->r201_damage.stage == 7) {
      status = r201_arm_control_effect(f, 0, pc);
      if (status)
        return status;
      put(p + 0x9d0, word(p + 0x9d0) | 0x80000000u);
      f->r201_damage.base_phase = 3;
      f->r201_damage.stage = 8;
    }
    if (f->r201_damage.stage == 8) {
      f->special_phase = f->r201_damage.base_phase;
      status = om_break_room_object_001b7908(f, work, pc);
      f->r201_damage.base_phase = f->special_phase;
      f->special_phase = 2;
      if (status)
        return status;
      if (f->r201_damage.base_phase != 6)
        return fail(f, 0x1b7908, pc, GH_OBJSTEP_CALLEE);
      arm->solid = NULL;
      sh(p + 0x600, 30);
      p[0x2f5] = 1;
      p[0x2f6] = p[0x2f7] = 0;
      f->r201_damage.stage = 9;
    }
  }
  if (p[0x2f5] == 1 || p[0x2f5] == 2) {
    const int16_t timer = (int16_t)((uint16_t)half(p + 0x600) - 1u);
    sh(p + 0x600, (uint16_t)timer);
    if (timer <= 0) {
      if (p[0x2f5] == 1)
        sh(p + 0x600, 15);
      p[0x2f5]++;
      p[0x2f6] = p[0x2f7] = 0;
    }
  } else if (p[0x2f5] == 3)
    memset(p + 0x2f4, 0, 4);
  f->special_phase = 7;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_damage(gh_om_frame_state *f, const gh_boot_work *work,
                                             gh_static_transform_policy policy, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  uint8_t *p = f->object->view.bytes;
  if (p[0x2f4] == 1)
    return r201_arm_break(f, work, pc);
  if (p[0x2f4] == 2)
    return remove_object(f, pc);
  if (p[0x2f4])
    return fail(f, 0x1aa510, pc, GH_OBJSTEP_UNSUPPORTED);
  if (!f->r201_damage.stage) {
    int hit = 0;
    if (gh_om_check_damage_001b7380(f->damage_calls, &f->object->view,
                                    arm->common.hitarea_created ? &arm->common.hitarea : NULL,
                                    f->runtime.init->heat + 0x10, policy, &hit, pc))
      return fail(f, *pc ? *pc : 0x1b7380, pc, GH_OBJSTEP_UNSUPPORTED);
    if (hit) {
      if ((int16_t)half(p + 0x54a) <= 0) {
        p[0x2f4] = 1;
        p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
        put(p + 0x5b0, word(p + 0x5b0) | 1u);
        f->special_phase = 7;
        return GH_OBJSTEP_OK;
      }
      put(p + 0x9e0, 8);
      f->r201_damage.stage = 20;
    } else
      f->r201_damage.stage = 21;
  }
  if (f->r201_damage.stage == 20) {
    const gh_object_step_status status = r201_arm_control_sound(f, 2, 0x8c, pc);
    if (status)
      return status;
    f->r201_damage.stage = 21;
  }
  if ((!p[0x2f5] || p[0x2f5] == 4) && word(p + 0x9d4))
    put(p + 0x9d4, word(p + 0x9d4) - 1);
  f->special_phase = 3;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_flash(gh_om_frame_state *f, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  uint8_t *p = f->object->view.bytes;
  const uint32_t timer = word(p + 0x9e0);
  if (f->r201_damage.flash_done)
    return GH_OBJSTEP_OK;
  if (!timer) {
    f->r201_damage.flash_done = 1;
    return GH_OBJSTEP_OK;
  }
  for (unsigned i = 0; i < arm->common.model.script.mesh_count; i++) {
    const gh_actor_node_packets *packet;
    if (gh_actor_model_packet_at(&arm->common.model, i, &packet))
      return fail(f, 0x1b71a0, pc, GH_OBJSTEP_CALLEE);
  }
  const uint32_t next = timer - 1, gb = (!next || (next & 1u)) ? 0x3f800000 : 0;
  for (unsigned i = 0; i < arm->common.model.script.mesh_count; i++) {
    const gh_actor_node_packets *packet;
    if (gh_actor_model_packet_at(&arm->common.model, i, &packet))
      return fail(f, 0x1b71a0, pc, GH_OBJSTEP_CALLEE);
    if (packet->node[0x40c] == 1) {
      put(packet->node + 0x3a0, 0x3f800000);
      put(packet->node + 0x3a4, gb);
      put(packet->node + 0x3a8, gb);
    }
  }
  put(p + 0x9e0, next);
  f->r201_damage.flash_done = 1;
  return GH_OBJSTEP_OK;
}
