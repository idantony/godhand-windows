/* Original22DFF0: the assisting actor of293B68's real pair. */
static gh_actor_motion_status r603_pair3e_peer(gh_enemy202_move *s, const gh_enemy_entry **out)
{
  *out = NULL;
  const gh_enemy_actor *a = s->enemy;
  const gh_enemy_entry *self = &a->entry;
  const gh_enemy_entry *expected = a->em70_team_partner.entry;
  const uint32_t handle = a->em70_team_partner.handle;
  if (!expected || !handle || word(self->object.view.bytes + 0x6b4) != handle)
    return stop(s, 0x22e00c, GH_ACTOR_MOTION_UNSUPPORTED);
  void *raw = NULL;
  if (gh_room_object_lookup(self->b.pools, handle, GH_ROOM_OBJECT_ENEMY, expected, &raw) || !raw)
    return stop(s, 0x22e00c, GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_enemy_entry *peer =
      (const gh_enemy_entry *)((const uint8_t *)raw - offsetof(gh_enemy_entry, object));
  const gh_object_source_witness *r = &a->em70_team_partner.resource;
  if (peer != expected || peer == self || peer->b.work != self->b.work || peer->b.pools != self->b.pools ||
      peer->handle != handle || !peer->initialize.model.model.motion_owner ||
      !gh_r603_attack_owner_mode(&peer->initialize.model.model.motion_owner->b, 1) || !r->owner ||
      r->owner != peer->resource.source.owner ||
      r->owner_identity != peer->resource.source.owner_identity ||
      r->generation != peer->resource.source.generation || r->bytes != peer->resource.source.bytes ||
      r->size != peer->resource.source.size || r->kind != peer->resource.source.kind ||
      gh_game_objects_validate_source(r->owner, r, peer->resource.bytes, peer->resource.file_extent))
    return stop(s, 0x22e00c, GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_enemy_actor *other = (const gh_enemy_actor *)(const void *)peer;
  if (other->em70_team_partner.entry != self || other->em70_team_partner.handle != self->handle ||
      word(peer->object.view.bytes + 0x6b4) != self->handle)
    return stop(s, 0x22e00c, GH_ACTOR_MOTION_UNSUPPORTED);
  *out = peer;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r603_pair3e_turn(gh_enemy202_move *s, const uint8_t *p, const float target[3])
{
  float from[3], turn, yaw;
  uint32_t pc = 0;
  fenv_t env;
  if (!position(&s->enemy->entry.object.view, from) || !set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
  const float cap = mul(mul(number(word(p + 0x5a8)), number(0x3f060a92)),
                        number(word((const uint8_t *)s->enemy->entry.b.work + 0x55c)));
  gh_player_target_status z = gh_player_target_angle_002da038(s->elf, s->elf_bytes, from, target,
                                                              number(word(p + 0x104)), cap, &turn, &pc);
  yaw = z ? 0 : add(number(word(p + 0x104)), turn);
  if (fesetenv(&env) || z || gh_id_angle_reference_001f7d48(yaw, &yaw))
    return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
  put(s->enemy->entry.object.view.bytes + 0x104, bits(yaw));
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r603_pair3e_0022dff0(gh_enemy202_move *s, uint8_t *p)
{
  enum {
    PAIR_BIND = 200,
    PAIR_SETUP,
    PAIR_POSITION,
    PAIR_STEP,
    PAIR_AFTER,
    PAIR_CHOOSE,
    PAIR_ROOT_ROT,
    PAIR_ROOT_TRANS,
    PAIR_TIMER
  };
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!a || s->runtime.entry != &a->entry || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      a->entry.object.view.bytes != p || !gh_r603_pair3e_resource(&m->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      word(p + 0x6ec) || word(p + 0x6f0) || a->timers.held || a->timers.loose ||
      gh_enemy_timers_room_weapon(&a->timers) ||
      (s->substate67_stage < PAIR_ROOT_ROT && (half(p + 0x2f4) != 0x3e00 || p[0x2f6] > 9 || p[0x2f7])))
    return stop(s, 0x22dff0, GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_enemy_entry *peer = NULL;
  gh_actor_motion_status status = r603_pair3e_peer(s, &peer);
  if (status)
    return status;
  gh_title_player_view *root = &a->entry.object.view;
  const gh_title_player_view *target = &peer->object.view;
  if (!root->alias_f0 || !target->alias_f0)
    return stop(s, 0x22e00c, GH_ACTOR_MOTION_UNSUPPORTED);
  const float rate = number(word(p + 0x5a8));
  if (!isfinite(rate) || rate < 0)
    return stop(s, 0x22dff0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    put(p + 0x16d4, word(p + 0x16d4) | 4u);
    if (gh_collision_solid_set_enabled_001351d8(a->b.solids, root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x1720, 0x43960000u);
    s->substate67_stage = (p[0x2f6] & 1u) ? PAIR_POSITION : PAIR_BIND;
  }
  if (s->substate67_stage == PAIR_BIND) {
    const unsigned phase = p[0x2f6], row = phase == 0   ? 0x215c
                                           : phase == 2 ? 0x216c
                                           : phase == 4 ? 0x2194
                                           : phase == 6 ? 0x217c
                                                        : 0x2184;
    if (!s->substate67_motion.active) {
      if (phase == 0)
        p[0x1864] = 0;
      if (phase == 8) {
        float yaw;
        if (gh_id_angle_reference_001f7d48(add(number(word(p + 0x104)), number(0xbf060a92)), &yaw))
          return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
        put(p + 0x104, bits(yaw));
      }
      status = gh_actor_motion_call_open_parameters_002a8578(
          &s->substate67_motion, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + 4), 0,
          phase < 4 ? 3 : 0, 0, 1);
      if (status)
        return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, status);
    }
    status = gh_actor_motion_call_step_002a8578(&s->substate67_motion);
    if (status)
      return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, status);
    s->substate67_stage = PAIR_SETUP;
  }
  if (s->substate67_stage == PAIR_SETUP) {
    const unsigned phase = p[0x2f6];
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x22e098, GH_ACTOR_MOTION_CALLEE);
    if (phase == 0) {
      for (unsigned i = 0; i < 3; i++)
        put(p + 0x590 + 4 * i,
            bits(mul(sub(number(word(p + 0x580 + 4 * i)), number(word(root->alias_f0 + 4 * i))),
                     number(0x3d23d70a))));
      put(p + 0x5f0, 0);
    } else if (phase == 2) {
      float sine, cosine;
      if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p + 0x104)), &sine, &cosine,
                                                    GH_STATIC_BINARY32_REFERENCE, &pc)) {
        (void)fesetenv(&env);
        return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      const float lx = number(0xbe8816f0), lz = number(0x406e17c2);
      const float goal[3] = {add(number(word(root->alias_f0)), add(mul(lx, cosine), mul(lz, sine))),
                             number(word(root->alias_f0 + 4)),
                             add(number(word(root->alias_f0 + 8)), sub(mul(lz, cosine), mul(lx, sine)))};
      for (unsigned i = 0; i < 3; i++)
        put(p + 0x590 + 4 * i, bits(sub(number(word(target->alias_f0 + 4 * i)), goal[i])));
    } else if (phase == 6) {
      const unsigned heat = heat_category(s);
      if (!heat) {
        (void)fesetenv(&env);
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put(p + 0x600, heat == 5 ? 0x42340000 : 0x42700000);
    }
    if (fesetenv(&env))
      return stop(s, 0x22e098, GH_ACTOR_MOTION_CALLEE);
    ++p[0x2f6];
    s->substate67_stage = PAIR_POSITION;
  }
  if (s->substate67_stage == PAIR_POSITION) {
    const unsigned phase = p[0x2f6], row = phase == 1   ? 0x215c
                                           : phase == 3 ? 0x216c
                                           : phase == 5 ? 0x2194
                                           : phase == 7 ? 0x217c
                                                        : 0x2184;
    if (gh_r603_pair3e_row(m) != row)
      return stop(s, 0x22dff0, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned flags = half(p + 0x3ac);
    if (phase == 1) {
      put(p + 0x54c, 0x40000000);
      float goal[3];
      memcpy(goal, ((flags & 4u) || !word(p + 0x5f0)) ? p + 0x580 : target->alias_f0, 12);
      status = r603_pair3e_turn(s, p, goal);
      if (status)
        return status;
      if (flags & 4u) {
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x22e14c, GH_ACTOR_MOTION_CALLEE);
        for (unsigned i = 0; i < 3; i++)
          put(root->alias_f0 + 4 * i,
              bits(add(number(word(root->alias_f0 + 4 * i)), mul(number(word(p + 0x590 + 4 * i)), rate))));
        if (fesetenv(&env))
          return stop(s, 0x22e14c, GH_ACTOR_MOTION_CALLEE);
        put(p + 0x5f0, 1);
      }
    } else if (phase == 3) {
      put(p + 0x54c, 0x40000000);
      if (flags & 4u) {
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x22e314, GH_ACTOR_MOTION_CALLEE);
        for (unsigned i = 0; i < 3; i++) {
          const float delta = mul(mul(number(word(p + 0x590 + 4 * i)), number(0x3dcccccd)), rate);
          put(root->alias_f0 + 4 * i, bits(add(number(word(root->alias_f0 + 4 * i)), delta)));
          put(p + 0x580 + 4 * i, bits(sub(number(word(p + 0x580 + 4 * i)), delta)));
        }
        if (fesetenv(&env))
          return stop(s, 0x22e314, GH_ACTOR_MOTION_CALLEE);
      }
    } else if (phase == 5 || phase == 7) {
      memcpy(root->alias_f0, target->alias_f0, 12);
      memcpy(p + 0x104, target->bytes + 0x104, 4);
    }
    s->substate67_stage = PAIR_STEP;
  }
  if (s->substate67_stage == PAIR_STEP) {
    int ended = 0;
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    status = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                           GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_phase = (uint8_t)ended;
    s->substate67_stage = PAIR_AFTER;
  }
  if (s->substate67_stage == PAIR_AFTER) {
    const unsigned phase = p[0x2f6];
    if (phase == 1 && s->substate67_phase)
      ++p[0x2f6];
    else if (phase == 3 && s->substate67_phase) {
      memcpy(root->alias_f0, target->alias_f0, 12);
      ++p[0x2f6];
    } else if (phase == 5) {
      if (s->substate67_phase)
        ++p[0x2f6];
      if (target->bytes[0x2f4])
        p[0x2f6] = 8;
    }
    s->substate67_stage = (phase == 9 && s->substate67_phase) ? PAIR_CHOOSE : PAIR_ROOT_ROT;
  }
  if (s->substate67_stage == PAIR_CHOOSE) {
    status = choose_after_knockdown_00274fe8(s, p);
    if (status)
      return status;
    s->substate67_stage = PAIR_ROOT_ROT;
  }
  if (s->substate67_stage == PAIR_ROOT_ROT) {
    status = (gh_actor_motion_status)gh_player_root_rotation_0014f9f0(root, a->b.entry.work,
                                                                      GH_STATIC_BINARY32_REFERENCE, &pc);
    if (status)
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = PAIR_ROOT_TRANS;
  }
  if (s->substate67_stage == PAIR_ROOT_TRANS) {
    if (gh_player_root_translation_0014f928(root, a->b.entry.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = PAIR_TIMER;
  }
  if (s->substate67_stage == PAIR_TIMER) {
    if (half(p + 0x2f4) == 0x3e00 && p[0x2f6] == 7) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x22e5a0, GH_ACTOR_MOTION_CALLEE);
      const float remaining = sub(number(word(p + 0x600)), rate);
      if (fesetenv(&env) || !isfinite(remaining))
        return stop(s, 0x22e5a0, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x600, bits(remaining));
      if (remaining <= 0 || target->bytes[0x2f4])
        p[0x2f6] = 8;
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
