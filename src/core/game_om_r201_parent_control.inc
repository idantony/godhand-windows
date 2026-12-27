/* Original cOm5C1AE0F8..1AE594. Same parent, children and native C1 owners. */
int gh_om35c_sound_request(const gh_actor_model *model, const struct gh_motion_sound_request *q)
{
  const gh_om_object *o = gh_om35c_registered_owner(model, NULL);
  if (!o || !q)
    return 0;
  const gh_om35c_state *state = (const gh_om35c_state *)o->initialization;
  const gh_om_frame_state *f = state->pending_frame;
  return f && f->object == o && f->factory && f->handle == o->handle && f->entry == 0x1adc38 &&
         f->phase == 1 && f->runtime_bound && f->runtime.init == state->common.bindings->init &&
         o->view.bytes[0x2f4] == 0 && o->view.bytes[0x2f5] == 0 && o->view.bytes[0x2f6] == 2 &&
         !word(o->view.bytes + 0x620) && q == &f->break_sound && q->model == model &&
         q->actor == &o->view && !q->other_actor && !q->part && q->bank == 2 && q->program == 0x7d &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface;
}
static int r201_arm_ready(const gh_om_object *arm)
{
  return arm && !(word(arm->view.bytes + 0x2f4) & 0xffffu) && !word(arm->view.bytes + 0x9d4);
}
static void r201_arm_mode(gh_om_object *arm, unsigned sub, unsigned phase, unsigned variant)
{
  uint8_t *p = arm->view.bytes;
  p[0x2f4] = 0;
  p[0x2f5] = (uint8_t)sub;
  p[0x2f6] = (uint8_t)phase;
  p[0x2f7] = (uint8_t)variant;
}
static unsigned r201_parent_range(const uint8_t *p)
{
  const float distance = number(p + 0x614);
  return distance > 320 ? 2u : distance > 200 ? 1u : 0u;
}
static gh_object_step_status r201_parent_angle(gh_om_frame_state *f, const gh_om_object *arm,
                                               const gh_title_player_view *player, float limit,
                                               float *delta, uint32_t *pc)
{
  const gh_om_initializer_bindings *b = f->object->initialization->bindings;
  float from[3], to[3];
  memcpy(from, f->object->view.alias_f0, 12);
  memcpy(to, player->alias_f0, 12);
  if (gh_player_target_angle_002da038(b->elf, b->elf_bytes, from, to, number(arm->view.bytes + 0x104),
                                      limit, delta, pc))
    return fail(f, *pc ? *pc : 0x2da038, pc, GH_OBJSTEP_UNSUPPORTED);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_parent_control_001ae0f8(gh_om_frame_state *f, gh_om_object *arms[2],
                                                          const gh_title_player_view *player, uint32_t *pc)
{
  uint8_t *p = f->object->view.bytes;
  const unsigned phase = p[0x2f6];
  if (!phase) {
    if (number(p + 0x614) < 500) {
      put(p + 0x610, 0);
      p[0x2f6] = 1;
    }
    return GH_OBJSTEP_OK;
  }
  if (phase > 4)
    return GH_OBJSTEP_OK; /* Original jump table has no default work. */
  const unsigned index = word(p + 0x610);
  if (index > 1 || !arms[index])
    return fail(f, 0x1ae630, pc, GH_OBJSTEP_ARGUMENT);
  gh_om_object *arm = arms[index];
  float delta = 0;
  const float threshold = number((const uint8_t[]){0xc2, 0xb8, 0xb2, 0x3d});
  if (phase == 1) {
    gh_object_step_status status = r201_parent_angle(f, arm, player, 3.1415927f, &delta, pc);
    if (status)
      return status;
    if (fabsf(delta) > threshold || !r201_arm_ready(arm)) {
      p[0x2f6] = 2;
      return GH_OBJSTEP_OK;
    }
    r201_arm_mode(arm, 1, 0, r201_parent_range(p));
    p[0x2f6] = 2;
    return GH_OBJSTEP_OK;
  }
  if (phase == 2) {
    if (!word(p + 0x620)) {
      if (!f->runtime.break_sound)
        return fail(f, 0x2cba48, pc, GH_OBJSTEP_UNSUPPORTED);
      f->break_sound = (gh_motion_sound_request){.model = &f->object->initialization->model,
                                                 .actor = &f->object->view,
                                                 .bank = 2,
                                                 .program = 0x7d};
      gh_om35c_state *state = (gh_om35c_state *)f->object->initialization;
      uint32_t handle = 0, child = 0;
      state->pending_frame = f;
      const gh_actor_motion_status status =
          f->runtime.break_sound(f->runtime.context, &f->break_sound, &handle, &child);
      state->pending_frame = NULL;
      if (status)
        return fail(f, child ? child : 0x2cba48, pc, GH_OBJSTEP_CALLEE);
      put(p + 0x620, handle);
    }
    const gh_om_initializer_bindings *b = f->object->initialization->bindings;
    unsigned rank = 0;
    if (gh_core_save_game_level_001fa010(b->save, b->elf, b->elf_bytes, &rank))
      return fail(f, 0x1fa010, pc, GH_OBJSTEP_UNSUPPORTED);
    static const uint32_t speed[] = {0, 0x3c0efa35, 0x3c0efa35, 0x3c567750, 0x3c567750, 0x3c8efa35};
    const float limit = mul(number((const uint8_t *)(speed + (rank < 6 ? rank : 5))), number(p + 0x5a8));
    gh_object_step_status status = r201_parent_angle(f, arm, player, limit, &delta, pc);
    if (status)
      return status;
    float yaw;
    if (gh_id_angle_reference_001f7d48(add(number(p + 0x104), delta), &yaw))
      return fail(f, 0x1f7d48, pc, GH_OBJSTEP_UNSUPPORTED);
    memcpy(p + 0x104, &yaw, 4);
    status = r201_parent_angle(f, arm, player, 3.1415927f, &delta, pc);
    if (status)
      return status;
    if (fabsf(delta) < threshold && r201_arm_ready(arm))
      r201_arm_mode(arm, 1, 0, r201_parent_range(p));
    return GH_OBJSTEP_OK;
  }
  if (phase == 3) {
    put(p + 0x600, word(p + 0x600) | 0x40000000u);
    gh_om_object *other = arms[index ^ 1u];
    if (other && (int32_t)word(other->view.bytes + 0x9d0) >= 0) {
      uint8_t *a = arm->view.bytes;
      if (!a[0x2f4] && a[0x2f5])
        r201_arm_mode(arm, 2, 0, a[0x2f7]);
      r201_arm_mode(other, 3, 0, 0);
      p[0x2f7] = 0;
      put(p + 0x610, index ^ 1u);
      p[0x2f6] = 4;
    } else if (r201_arm_ready(arm)) {
      r201_arm_mode(arm, 3, 0, 0);
      p[0x2f7] = 0;
      p[0x2f6] = 4;
    } else if (!arm->view.bytes[0x2f4] && arm->view.bytes[0x2f5])
      r201_arm_mode(arm, 2, 0, arm->view.bytes[0x2f7]);
    return GH_OBJSTEP_OK;
  }
  float yaw;
  if (gh_id_angle_reference_001f7d48(
          add(number(p + 0x104), number((const uint8_t[]){0x50, 0x77, 0xd6, 0x3d})), &yaw))
    return fail(f, 0x1f7d48, pc, GH_OBJSTEP_UNSUPPORTED);
  memcpy(p + 0x104, &yaw, 4);
  p[0x2f7]++;
  if (p[0x2f7] >= 0x3d) {
    put(p + 0x600, word(p + 0x600) & ~0x40000000u);
    if ((word(arm->view.bytes + 0x2f4) & 0xffffu) == 0x300u)
      r201_arm_mode(arm, 3, 3, 0);
    p[0x2f6] = 1;
  }
  return GH_OBJSTEP_OK;
}
