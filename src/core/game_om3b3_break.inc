/* 1B4088 reads the real cylinder receipt. The original Move can emit
 * two effects on the same hit. Keep the charge, voice and mesh cursors
 * distinct from the subsequent state-3 fragment and item dispatch. */
static gh_object_step_status om3b3_issue_hit(gh_om_frame_state *s, unsigned stage, uint32_t *f)
{
  gh_om3b3_state *owner = (gh_om3b3_state *)s->object->initialization;
  if (!s->runtime.break_sound || owner->pending_frame)
    return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
  uint32_t handle = 0, pc = 0;
  owner->sound_stage = (uint8_t)stage;
  owner->pending_frame = s;
  gh_actor_motion_status sound = s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
  owner->pending_frame = NULL;
  owner->sound_stage = 0;
  if (sound)
    return fail(s, pc ? pc : 0x2cba48, f,
                sound == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
  return GH_OBJSTEP_OK;
}

static gh_object_step_status om3b3_contact_001b4088(gh_om_frame_state *s, const gh_boot_work *work,
                                                    uint32_t *f)
{
  gh_om_object *o = s->object;
  gh_om3b3_state *owner = (gh_om3b3_state *)o->initialization;
  gh_actor_model *model = &owner->common.model;
  uint8_t *p = o->view.bytes;
  if (!work || work->room != 0x300 || !s->runtime.init)
    return fail(s, 0x1b4088, f, GH_OBJSTEP_ARGUMENT);
  if (!s->hit_index) {
    int hit = 0;
    uint32_t pc = 0;
    const gh_hitarea_object *area = owner->created[0] == 1 ? &owner->hurt : NULL;
    gh_om_damage_status result =
        gh_om_check_damage_001b7380(&s->damage_calls[0], &o->view, area, s->runtime.init->heat + 0x10,
                                    GH_STATIC_BINARY32_REFERENCE, &hit, &pc);
    if (result)
      return fail(s, pc ? pc : 0x1b7380, f,
                  result == GH_OM_DAMAGE_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
    if (!hit) {
      s->hit_index = 4;
      return GH_OBJSTEP_OK;
    }
    s->break_sound = (gh_motion_sound_request){.model = model,
                                               .actor = &o->view,
                                               .bank = 2,
                                               .program = (int16_t)half(p + 0x54a) <= 0 ? 0x89 : 0x8e};
    s->hit_index = 1;
  }
  if (s->hit_index == 1) {
    gh_object_step_status status = om3b3_issue_hit(s, 1, f);
    if (status)
      return status;
    if ((int16_t)half(p + 0x54a) <= 0) {
      p[0x2f4] = 3;
      p[0x2f5] = 0;
      put(p + 0x5b0, word(p + 0x5b0) | 1u);
    }
    s->break_sound =
        (gh_motion_sound_request){.model = model, .actor = &o->view, .bank = 0, .program = 0xa};
    s->hit_index = 2;
  }
  if (s->hit_index == 2) {
    gh_object_step_status status = om3b3_issue_hit(s, 2, f);
    if (status)
      return status;
    s->hit_index = 3;
  }
  if (s->hit_index == 3) {
    for (unsigned i = 0; i < model->script.mesh_count; ++i) {
      const gh_actor_node_packets *packet = NULL;
      if (gh_actor_model_packet_at(model, i, &packet))
        return fail(s, 0x1b71a0, f, GH_OBJSTEP_CALLEE);
      if (!packet->node[0x40c]) {
        put(packet->node + 0x3a0, 0x3f800000u);
        put(packet->node + 0x3a4, 0);
        put(packet->node + 0x3a8, 0);
      }
    }
    sh(p + 0x644, 4);
    if (!p[0x2f4]) {
      const float next = add(number(p + 0x964), .04f);
      const float value = next >= .3f ? .3f : next;
      memcpy(p + 0x964, &value, 4);
    }
    put(p + 0x600, word(p + 0x600) | 0x10u);
    s->hit_index = 4;
  }
  return GH_OBJSTEP_OK;
}

/* State 3: seven fragments, thirty normal ticks, fifteen fade ticks.
 * The following state is 4 for this object, not the ordinary crate's 3. */
static gh_object_step_status om3b3_break_001b4a18(gh_om_frame_state *s, const gh_boot_work *work,
                                                  uint32_t *f)
{
  gh_om3b3_state *owner = (gh_om3b3_state *)s->object->initialization;
  uint8_t *p = s->object->view.bytes;
  uint32_t pc = 0;
  if (!p[0x2f5]) {
    if (!s->special_phase) {
      gh_hitarea_object *areas[] = {&owner->hurt, &owner->attack, &owner->contact};
      for (unsigned i = 0; i < 3; ++i)
        if (owner->created[i] == 1 && gh_hitarea_object_set_active_001fd668(areas[i], 0, &pc))
          return fail(s, pc ? pc : 0x1fd668, f, GH_OBJSTEP_CALLEE);
      s->special_phase = 1;
    }
    if (s->special_phase == 1) {
      gh_object_step_status status = om3b3_stop_loop_001b4ad0(s, f);
      if (status)
        return status;
      s->special_phase = 2;
    }
    if (s->special_phase == 2) {
      gh_object_step_status status = box_fragments_spawn(s, f);
      if (status)
        return status;
      s->special_phase = 9;
    }
    if (s->special_phase == 9) {
      /* Spawn already consumed its42 MT calls. Retry only the remaining release. */
      gh_scene_placement_status released = gh_om3b3_release_collision_001b55a0(owner);
      if (released)
        return fail(s, owner->common.frontier ? owner->common.frontier : 0x1b55a0, f, GH_OBJSTEP_CALLEE);
      s->special_phase = 3;
    }
    gh_object_step_status status = om_break_room_object_001b7908(s, work, f);
    if (status)
      return status;
    if (s->special_phase != 6)
      return fail(s, 0x1b7908, f, GH_OBJSTEP_CALLEE);
    sh(p + 0x960, 30);
    p[0x2f5] = 1;
    p[0x2f6] = p[0x2f7] = 0;
  }
  if (s->special_phase != 8) {
    if (p[0x2f5] == 3) {
      p[0x2f4] = 4;
      p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
    } else if (!advance_box_lifetime(p, p + 0x960))
      return fail(s, 0x1b4a18, f, GH_OBJSTEP_UNSUPPORTED);
    s->special_phase = 8;
  }
  return fragment_tick_records(s, work, &owner->common.model, p + 0x660, 1, 8, f);
}
