enum { EM26_SAMPLE = 225, EM26_CHOOSE, EM26_ROTATE, EM26_TRANSLATE };
/* Original244CF8 app17, shared by every certified R701 EM26. */
static int r701_em26_appearance_end(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->pending_ai_pc == 0x244cf8 && s->substate67_stage == EM26_CHOOSE &&
         s->runtime.entry->request.appearance == 17 && gh_r701_em26_resource(&s->runtime.motion->b) &&
         registered_stage6_owner(s, p) && word(p + 0x2f4) == 0x38700u && p[0x436] &&
         completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd78);
}
static gh_actor_motion_status advance_r701_em26_17(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  gh_title_player_view *v = &a->entry.object.view;
  uint32_t pc = 0;
  if (a->entry.request.appearance != 17 || !gh_r701_em26_resource(&m->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      s->runtime.timers->held || s->runtime.timers->loose || word(p + 0x6ec) || word(p + 0x6f0) ||
      word(p + 0x708) ||
      (s->substate67_stage < EM26_ROTATE && (half(p + 0x2f4) != 0x8700 || p[0x2f6] > 3 || p[0x2f7])))
    return stop(s, 0x244cf8, GH_ACTOR_MOTION_UNSUPPORTED);
  /* Original1351D8 disables the registered solid on every entry. */
  if (!a->b.solids || gh_collision_solid_set_enabled_001351d8(a->b.solids, v, 0, &pc))
    return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage < EM26_SAMPLE) {
    const unsigned phase = p[0x2f6];
    if (phase == 0 || phase == 2) {
      gh_actor_motion_call *call = &s->substate67_motion;
      if (!call->active) {
        if (!phase)
          put(p + 0x4a8, word(p + 0x4a8) | 0x80000000u);
        gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
            call, m, &m->b, word(a->entry.resource.bytes + 0xd78),
            phase ? word(a->entry.resource.bytes + 0xd7c) : SIZE_MAX, 0, 0, 2u * p[0x17c3], 1);
        if (st)
          return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
      }
      gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(call);
      if (st)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
      *call = (gh_actor_motion_call){0};
      if (!phase) {
        int ended;
        if (!a->b.canonical_rate)
          return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
        st = gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended,
                                           &pc);
        if (st)
          return stop(s, pc ? pc : 0x157c18, st);
        p[0x2f6] = 1;
      } else {
        put(p + 0x4a8, word(p + 0x4a8) & 0x7fffffffu);
        put(p + 0x1744, 0x43960000u);
        p[0x531] = 3;
        put(p + 0x54c, 0x40a00000u);
        p[0x2f6] = 3;
      }
    }
    if (p[0x2f6] == 1) {
      put(p + 0x54c, 0x40000000u);
      p[0x617] = 1;
      p[0x531] = 0xff;
      if (!(word(p + 0x1644) & 0x10008000u)) {
        const float distance = number(word(p + 0x618));
        if (!isfinite(distance))
          return stop(s, 0x244df4, GH_ACTOR_MOTION_UNSUPPORTED);
        if (word(p + 0x16d0) & 0x200000u) {
          if (distance < 64.0f &&
              ((word((const uint8_t *)a->b.entry.work + 0x210) & 7u) == (word(p + 0x17d0) & 7u))) {
            float origin[3], target[3];
            if (!position(v, origin) || !position(s->player, target))
              return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
            put(p + 0x16d4, word(p + 0x16d4) & ~0x08000000u);
            gh_actor_motion_status st = gh_enemy_route_clear_002a74e0(
                &s->route, p, origin, target, s->navigation, s->runtime.bindings->actors, a->entry.b.init,
                a->entry.b.work->room);
            if (st)
              return stop(s, s->route.frontier ? s->route.frontier : 0x2a74e0, st);
            if (gh_enemy_route_waypoint_002a7ca0(p, p + 0x16a0))
              put(p + 0x16d4, word(p + 0x16d4) | 0x08000000u);
            if (number(word(p + 0x510)) < 8.0f)
              p[0x2f6] = 2;
          }
          if (distance < 9.0f)
            p[0x2f6] = 2;
        }
        if (word(p + 0x16ec))
          p[0x2f6] = 2;
      }
      if ((word(p + 0x16d0) & 0x20000000u) || number(word(p + 0x16c0)) > 0)
        p[0x2f6] = 2;
      s->substate67_stage = 5;
      return advance_state0_tail(s, p);
    }
    if (p[0x2f6] != 3)
      return stop(s, 0x244cf8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = EM26_SAMPLE;
  }
  if (s->substate67_stage == EM26_SAMPLE) {
    int ended;
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->substate67_stage = ended ? EM26_CHOOSE : EM26_ROTATE;
  }
  if (s->substate67_stage == EM26_CHOOSE) {
    gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = EM26_ROTATE;
  }
  if (s->substate67_stage == EM26_ROTATE) {
    if (gh_player_root_rotation_0014f9f0(v, a->b.entry.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = EM26_TRANSLATE;
  }
  if (s->substate67_stage == EM26_TRANSLATE) {
    if (gh_player_root_translation_0014f928(v, a->b.entry.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
