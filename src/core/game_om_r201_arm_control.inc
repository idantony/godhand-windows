/* Original cOm59 table:00 idle,01 three-range attack,02 cancel,03 sweep.
 * The per-frame cursor preserves the exact C1/Rnd/HitArea order on retry. */
static gh_object_step_status r201_arm_done(gh_om_frame_state *f, int root)
{
  f->r201_arm.stage = 100;
  f->r201_arm.root = (uint8_t)root;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_bind(gh_om_frame_state *f, unsigned token, unsigned mo, unsigned seq,
                                           unsigned blend, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  const gh_om_init_state *c = &arm->common;
  const gh_actor_motion_bindings b = {.model = &arm->common.model,
                                      .work = c->bindings->work,
                                      .resource = f->object->resource.bytes,
                                      .resource_bytes = f->object->resource.file_extent,
                                      .save = c->bindings->save,
                                      .save_binding_known = 1,
                                      .effect = f->runtime.release_effect,
                                      .context = f->runtime.context,
                                      .ik_globals = f->runtime.ik_globals,
                                      .sound = f->runtime.break_sound,
                                      .sound_context = f->runtime.context,
                                      .sequence_random = f->runtime.frame_random};
  if (f->r201_arm.bind_token != token) {
    if (arm->transition.active && !arm->transition.complete)
      return fail(f, 0x2a8578, pc, GH_OBJSTEP_ARGUMENT);
    arm->transition = (gh_actor_motion_call){0};
    gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
        &arm->transition, &arm->motion, &b, word(b.resource + mo), seq ? word(b.resource + seq) : SIZE_MAX,
        0, blend, 0, 1);
    if (status)
      return fail(f, arm->transition.frontier ? arm->transition.frontier : 0x2a8578, pc,
                  GH_OBJSTEP_UNSUPPORTED);
    f->r201_arm.bind_token = (uint8_t)token;
  }
  if (gh_actor_motion_call_step_002a8578(&arm->transition))
    return fail(f, arm->transition.frontier ? arm->transition.frontier : 0x2a8578, pc,
                GH_OBJSTEP_UNSUPPORTED);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_step(gh_om_frame_state *f, gh_static_transform_policy policy,
                                           uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  if (gh_actor_motion_step_00157c18(&arm->motion, *f->runtime.canonical_rate, policy, &f->r201_arm.ended,
                                    pc))
    return fail(f, *pc ? *pc : 0x157c18, pc, GH_OBJSTEP_UNSUPPORTED);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_box(gh_om_frame_state *f, int enabled, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  const unsigned variant = f->object->view.bytes[0x2f7];
  gh_scene_dynamic_box_view box;
  if (variant > 2 || !arm->boxes[variant] ||
      gh_scene_dynamic_box_view_at(arm->common.bindings->dynamic, arm->boxes[variant], &box) ||
      box.actor != &f->object->view)
    return fail(f, 0x1ab51c, pc, GH_OBJSTEP_ARGUMENT);
  put(box.bytes + 8, enabled ? word(box.bytes + 8) | 1u : word(box.bytes + 8) & ~1u);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_receiver(gh_om_frame_state *f, int enabled, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  if (arm->common.hitarea_created &&
      gh_hitarea_object_set_active_001fd668(&arm->common.hitarea, enabled, pc))
    return fail(f, *pc ? *pc : 0x1fd668, pc, GH_OBJSTEP_CALLEE);
  return r201_arm_box(f, enabled, pc);
}
static gh_object_step_status r201_arm_rnd(gh_om_frame_state *f, unsigned divisor, int *yes, uint32_t *pc)
{
  uint8_t value;
  if (!divisor || !f->runtime.frame_random ||
      gh_frame_random_byte_0031cef8(f->runtime.frame_random, &value))
    return fail(f, 0x31cef8, pc, GH_OBJSTEP_UNSUPPORTED);
  *yes = value % divisor == 0;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_arm_control(gh_om_frame_state *f, gh_static_transform_policy policy,
                                              uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  uint8_t *p = f->object->view.bytes;
  if (f->r201_arm.stage == 100)
    return GH_OBJSTEP_OK;
  if (!f->r201_arm.stage) {
    f->r201_arm.mode = p[0x2f5];
    f->r201_arm.phase = p[0x2f6];
    f->r201_arm.root = 0;
    if (f->r201_arm.mode == 1 || f->r201_arm.mode == 3) {
      const gh_om_initializer_bindings *b = arm->common.bindings;
      if (gh_core_save_game_level_001fa010(b->save, b->elf, b->elf_bytes, &f->r201_arm.rank))
        return fail(f, 0x1fa010, pc, GH_OBJSTEP_UNSUPPORTED);
      if (f->r201_arm.rank > 5)
        f->r201_arm.rank = 5;
    }
    f->r201_arm.stage = 1;
  }
  const unsigned mode = f->r201_arm.mode, phase = f->r201_arm.phase, rank = f->r201_arm.rank;
  unsigned variant = p[0x2f7];
  gh_object_step_status status;
  if (mode == 0) {
    if (phase > 1)
      return fail(f, 0x1ab0c4, pc, GH_OBJSTEP_UNSUPPORTED);
    if (f->r201_arm.stage == 1) {
      if (!phase) {
        put(p + 0x9d0, word(p + 0x9d0) & ~0x40000000u);
        status = r201_arm_bind(f, 1, 0xc, 0x6c, 10, pc);
        if (status)
          return status;
        p[0x2f6] = 1;
      }
      f->r201_arm.stage = 2;
    }
    status = r201_arm_step(f, policy, pc);
    if (status)
      return status;
    if (f->r201_arm.ended && (int32_t)word(p + 0x9d0) < 0) {
      p[0x2f6] = 2;
      p[0x2f7] = 0;
      put(p + 0x9e4, 0);
    }
    return r201_arm_done(f, 1);
  }
  if (mode == 1) {
    if (variant > 2)
      return fail(f, 0x1ab39c, pc, GH_OBJSTEP_ARGUMENT);
    static const uint32_t hold[] = {0, 70, 70, 40, 40, 10}, windup[] = {0, 0, 3, 7, 7, 15},
                          chance[] = {0, 0, 0, 6, 6, 3};
    if (phase <= 1) {
      if (f->r201_arm.stage == 1) {
        if (!phase) {
          put(p + 0x9d0, word(p + 0x9d0) & ~0x20000000u);
          put(p + 0x9dc, windup[rank]);
          status = r201_arm_bind(f, 1, 0x10 + 12 * variant, 0x44 + 4 * variant, 10, pc);
          if (status)
            return status;
          p[0x2f6] = 1;
        }
        f->r201_arm.stage = 2;
      }
      if (f->r201_arm.stage == 2) {
        const int32_t left = (int32_t)word(p + 0x9dc) - 1;
        put(p + 0x9dc, left < 0 ? 0u : (uint32_t)left);
        if (left < 0)
          put(p + 0x9d0, word(p + 0x9d0) | 0x40000000u);
        if ((half(p + 0x3ac) & 1u) && arm->attack_created) {
          put(arm->attack.bytes + 0x4c, 40);
          if (gh_hitarea_object_set_node_active_timed_001fd6b8(&arm->attack, (int16_t)word(p + 0x61c), 1, 1,
                                                               pc))
            return fail(f, *pc ? *pc : 0x1fd6b8, pc, GH_OBJSTEP_CALLEE);
        }
        f->r201_arm.stage = 3;
      }
      if (f->r201_arm.stage == 3) {
        status = r201_arm_step(f, policy, pc);
        if (status)
          return status;
        if (!f->r201_arm.ended)
          return r201_arm_done(f, 1);
        int pause = rank < 3;
        if (rank >= 3) {
          status = r201_arm_rnd(f, chance[rank], &pause, pc);
          if (status)
            return status;
        }
        f->r201_arm.choice = 0;
        if (pause)
          f->r201_arm.choice = 1;
        else if (!(word(p + 0x9d0) & 0x20000000u) && rank != 1) {
          int repeat = 0;
          status = r201_arm_rnd(f, chance[rank], &repeat, pc);
          if (status)
            return status;
          if (repeat)
            f->r201_arm.choice = 2;
        }
        f->r201_arm.stage = 4;
      }
      if (f->r201_arm.stage == 4) {
        if (f->r201_arm.choice == 1) {
          p[0x2f6] = 2;
          put(p + 0x9d8, hold[rank]);
          return r201_arm_done(f, 1);
        }
        if (f->r201_arm.choice == 2) {
          if (arm->parent) {
            const gh_om_factory *owner = NULL;
            if (gh_om35c_registered_owner(&arm->parent->initialization->model, &owner) != arm->parent ||
                owner != arm->parent_factory)
              return fail(f, 0x1ae700, pc, GH_OBJSTEP_ARGUMENT);
            const float distance = number(arm->parent->view.bytes + 0x614);
            p[0x2f7] = (uint8_t)(distance > 320 ? 2 : distance > 200 ? 1 : 0);
          }
          put(p + 0x9d0, (word(p + 0x9d0) | 0x20000000u) & ~0x40000000u);
          put(p + 0x9dc, windup[rank]);
        } else {
          status = r201_arm_receiver(f, 1, pc);
          if (status)
            return status;
        }
        f->r201_arm.stage = 5;
      }
      variant = p[0x2f7];
      status = r201_arm_bind(f, 2, (f->r201_arm.choice == 2 ? 0x10 : 0x18) + 12 * variant,
                             (f->r201_arm.choice == 2 ? 0x44 : 0x50) + 4 * variant, 10, pc);
      if (status)
        return status;
      if (f->r201_arm.choice != 2)
        p[0x2f6] = 4;
      return r201_arm_done(f, 1);
    }
    if (phase == 2 || phase == 3) {
      if (f->r201_arm.stage == 1) {
        if (phase == 2) {
          status = r201_arm_receiver(f, 1, pc);
          if (status)
            return status;
          status = r201_arm_bind(f, 1, 0x14 + 12 * variant, 0x5c + 4 * variant, 10, pc);
          if (status)
            return status;
          p[0x2f6] = 3;
        }
        f->r201_arm.stage = 2;
      }
      if (f->r201_arm.stage == 2) {
        status = r201_arm_step(f, policy, pc);
        if (status)
          return status;
        const int32_t left = (int32_t)word(p + 0x9d8) - 1;
        put(p + 0x9d8, left < 0 ? 0u : (uint32_t)left);
        if (left >= 0)
          return r201_arm_done(f, 1);
        f->r201_arm.stage = 3;
      }
      status = r201_arm_bind(f, 2, 0x18 + 12 * variant, 0x50 + 4 * variant, 10, pc);
      if (status)
        return status;
      p[0x2f6] = 4;
      return r201_arm_done(f, 1);
    }
    if (phase == 4) {
      if (f->r201_arm.stage == 1) {
        const uint32_t before = word(p + 0x9e8);
        put(p + 0x9e8, before + 1);
        if (before >= 61) {
          status = r201_arm_receiver(f, 0, pc);
          if (status)
            return status;
        }
        f->r201_arm.stage = 2;
      }
      status = r201_arm_step(f, policy, pc);
      if (status)
        return status;
      if (f->r201_arm.ended) {
        status = r201_arm_receiver(f, 0, pc);
        if (status)
          return status;
        put(p + 0x9e8, 0);
        put(p + 0x9d4, 60);
        memset(p + 0x2f4, 0, 4);
      }
      return r201_arm_done(f, 0);
    }
    return r201_arm_done(f, 0);
  }
  if (mode == 2) {
    if (variant > 2)
      return fail(f, 0x1ab998, pc, GH_OBJSTEP_ARGUMENT);
    if (phase > 1)
      return r201_arm_done(f, 0);
    if (f->r201_arm.stage == 1) {
      if (!phase) {
        if (!(word(p + 0x9d0) & 0x40000000u)) {
          put(p + 0x9d4, 60);
          memset(p + 0x2f4, 0, 4);
          return r201_arm_done(f, 0);
        }
        status = r201_arm_bind(f, 1, 0x18 + 12 * variant, 0, 10, pc);
        if (status)
          return status;
        p[0x2f6] = 1;
      }
      f->r201_arm.stage = 2;
    }
    status = r201_arm_step(f, policy, pc);
    if (status)
      return status;
    if (f->r201_arm.ended)
      memset(p + 0x2f4, 0, 4);
    return r201_arm_done(f, 1);
  }
  if (mode == 3) {
    if (phase > 3)
      return r201_arm_done(f, 0);
    if (f->r201_arm.stage == 1) {
      if (!phase) {
        put(p + 0x9d0, word(p + 0x9d0) | 0x40000000u);
        if (gh_collision_solid_set_enabled_001351d8(f->runtime.solids, &f->object->view, 0, pc))
          return fail(f, *pc ? *pc : 0x1351d8, pc, GH_OBJSTEP_CALLEE);
        status = r201_arm_bind(f, 1, 0x34, 0, 10, pc);
        if (status)
          return status;
        p[0x2f6] = 1;
      }
      f->r201_arm.stage = 2;
    }
    if (f->r201_arm.stage == 2) {
      status = r201_arm_step(f, policy, pc);
      if (status)
        return status;
      if (phase <= 1 && f->r201_arm.ended) {
        put(p + 0x9d0, word(p + 0x9d0) & ~0x40000000u);
        if (arm->attack_created) {
          put(arm->attack.bytes + 0x4c, 60);
          if (gh_hitarea_object_set_node_active_timed_001fd6b8(&arm->attack, (int16_t)word(p + 0x620), 1,
                                                               60, pc))
            return fail(f, *pc ? *pc : 0x1fd6b8, pc, GH_OBJSTEP_CALLEE);
        }
        f->r201_arm.stage = 3;
      } else {
        if (phase == 3 && f->r201_arm.ended) {
          put(p + 0x9d4, 30);
          if (gh_collision_solid_set_enabled_001351d8(f->runtime.solids, &f->object->view, 1, pc))
            return fail(f, *pc ? *pc : 0x1351d8, pc, GH_OBJSTEP_CALLEE);
          memset(p + 0x2f4, 0, 4);
        }
        return r201_arm_done(f, phase != 3);
      }
    }
    status = r201_arm_bind(f, 2, 0x38, 0, 10, pc);
    if (status)
      return status;
    p[0x2f6] = 2;
    return r201_arm_done(f, 1);
  }
  return fail(f, 0x1aa5bc, pc, GH_OBJSTEP_UNSUPPORTED);
}
static gh_object_step_status r201_arm_sequence_effect(gh_om_frame_state *f, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)f->object->initialization;
  const unsigned count = half(f->object->view.bytes + 0x3ae);
  if (count > 8)
    return fail(f, 0x14fb48, pc, GH_OBJSTEP_ARGUMENT);
  for (; f->r201_arm.fx_index < count; f->r201_arm.fx_index++) {
    arm->pending_frame = f;
    const uint8_t *record = gh_om359_effect_record(&arm->common.model, &f->object->view);
    if (!record) {
      arm->pending_frame = NULL;
      return fail(f, 0x14fb48, pc, GH_OBJSTEP_UNSUPPORTED);
    }
    if ((record[10] & 4) && f->object->view.bytes[0x436]) {
      arm->pending_frame = NULL;
      continue;
    }
    if (!f->activation_effect.active || f->activation_effect.complete) {
      const gh_effect_create_request request = {.bank = 1,
                                                .index = record[8],
                                                .actor = &f->object->view,
                                                .mode = (int32_t)word(record),
                                                .selector = -1};
      gh_effect_status status = gh_effect_create_begin(&f->activation_effect, &request);
      if (status) {
        arm->pending_frame = NULL;
        return fail(f, 0x306528, pc, GH_OBJSTEP_ARGUMENT);
      }
      f->activation_effect.configuration_model = &arm->common.model;
      f->activation_effect.configuration_nested_scale = word(f->object->view.bytes + 0x114);
    }
    if (!f->runtime.create_effect) {
      arm->pending_frame = NULL;
      return fail(f, 0x306528, pc, GH_OBJSTEP_UNSUPPORTED);
    }
    gh_object_step_status status =
        f->runtime.create_effect(f->runtime.context, &f->activation_effect, &arm->common.model, pc);
    arm->pending_frame = NULL;
    if (status || !f->activation_effect.complete)
      return fail(f, *pc ? *pc : 0x306528, pc, status ? status : GH_OBJSTEP_CALLEE);
  }
  return GH_OBJSTEP_OK;
}
