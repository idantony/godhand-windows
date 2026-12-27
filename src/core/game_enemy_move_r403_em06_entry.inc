/* R403 EM1C appearance10h: original203F74 enters79, then241908
 * watches the real EM08/EM0B manager borrows before its delayed jump. */
static gh_actor_motion_status advance_r403_shield_wait_00241908(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 220, TIMER, TURN, SAMPLE, ROTATE, TRANSLATE, WAIT };
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!a || !m || !gh_r403_em06_resource(&m->b, 0x21c) || !registered_stage6_owner(s, p) ||
      half(p + 0x2f4) != 0x7900 || p[0x2f6] > 3 || p[0x2f7])
    return stop(s, 0x241908, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!a->b.canonical_rate || !a->entry.object.view.alias_f0)
    return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (p[0x2f6] == 2) {
      put(p + 0x600, 0x42700000u);
      p[0x2f6] = 3;
    }
    s->substate67_stage = !p[0x2f6] ? BIND : p[0x2f6] == 1 ? TURN : SAMPLE;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      const gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(m->b.resource + 0x10a8), word(m->b.resource + 0x10ac), 0, 10, 2u * p[0x17c3],
          1);
      if (z)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, z);
    }
    const gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(call);
    if (z)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, z);
    s->substate67_stage = TIMER;
  }
  if (s->substate67_stage == TIMER) {
    const unsigned heat = heat_category(s);
    if (!heat)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x600, heat == 1 ? 0x443b8000u : heat == 2 ? 0x44160000u : 0x43e10000u);
    p[0x2f6] = 1;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    /*2DA1F8(currentYaw,0,rate*pi/20), then original1F7D48. */
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x2da1f8, GH_ACTOR_MOTION_CALLEE);
    const float yaw = number(word(p + 0x104)), cap = mul(number(word(p + 0x5a8)), number(0x3dc90fdbu));
    float delta = sub(0, yaw);
    if (delta > number(0x40490fdbu))
      delta = sub(delta, number(0x40c90fdbu));
    if (delta < number(0xc0490fdbu))
      delta = add(delta, number(0x40c90fdbu));
    if (delta > cap)
      delta = cap;
    else if (delta < -cap)
      delta = -cap;
    float angle = add(yaw, delta);
    if (fesetenv(&env) || !isfinite(cap) || cap < 0 || !isfinite(angle) ||
        gh_id_angle_reference_001f7d48(angle, &angle))
      return stop(s, 0x2da1f8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x104, bits(angle));
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || !bound_recovery_row(s, 0x10a8))
      return stop(s, 0x241908, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x30000u);
    put(p + 0x54c, 0x40400000u);
    p[0x617] = 1;
    int ended;
    const gh_actor_motion_status z =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, a->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, a->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = WAIT;
  }
  if (s->substate67_stage == WAIT) {
    int wake = !!(word(p + 0x16d0) & 0x20000000u);
    if (p[0x2f6] == 1) {
      for (unsigned n = 0; n < 2; n++) {
        const unsigned index = 1 - n;
        const gh_game_title_player *peer = a->entry.b.init->enemy_r203_boss[index];
        if (!peer) {
          wake = 1;
          continue;
        }
        const gh_room_pools *pools = a->entry.b.pools;
        const gh_enemy_entry *entry = NULL;
        for (size_t i = 0; i < pools->object_slots; i++) {
          const gh_room_object_binding *b = pools->objects + i;
          if (b->kind == GH_ROOM_OBJECT_ENEMY && b->object == peer && b->owner) {
            entry = b->owner;
            break;
          }
        }
        if (!entry || &entry->object != peer || entry->b.work != a->entry.b.work ||
            entry->b.init != a->entry.b.init || !entry->initialize.model.model.motion_owner ||
            !gh_r403_em06_resource(&entry->initialize.model.model.motion_owner->b, index ? 0x20b : 0x208))
          return stop(s, 0x290868, GH_ACTOR_MOTION_UNSUPPORTED);
        if ((int16_t)half(peer->view.bytes + 0x54a) <= 0)
          wake = 1;
      }
    }
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x241b00, GH_ACTOR_MOTION_CALLEE);
    const float timer = sub(number(word(p + 0x600)), number(word(p + 0x5a8)));
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x241b00, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x600, bits(timer));
    if (p[0x2f6] == 1) {
      if (wake || timer <= 0)
        p[0x2f6] = 2;
    } else if (timer <= 0) {
      put(p + 0x1748, 0x43960000u);
      put(p + 0x6d0, 0x3ffa1cacu);
      put(p + 0x6d4, 0x40800000u);
      put(p + 0x6d8, 0xc16df3b6u);
      put(p + 0x6e0, 0);
      enemy_decision(p, 0, 0x75, 0);
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
