/*2349F8: EM79's OM362 conjure/strike, not the player-grab dispatcher. */
static gh_actor_motion_status advance_r804_side4a_002349f8(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 210, PARAMS, TURN, SAMPLE, ROTATE, TRANSLATE, CHOOSE, WEAPON, CREATE, GIVE, FOLLOW };
  gh_enemy_actor *e = s->enemy;
  const gh_enemy_weapon_init*broken=e?gh_enemy_timers_loose_weapon_runtime(&e->timers):NULL;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || m != &e->motion.motion || s->runtime.timers != &e->timers ||
      e->entry.object.view.bytes != p || !gh_r804_entry_binding(&m->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      half(p + 0x2f4) != 0x4a00 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 || word(p + 0x6f0) ||
      (e->timers.loose&&(!broken||!gh_r804_broken362_model(&broken->model))) || e->timers.room_weapon_handle)
    return stop(s, 0x2349f8, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage) {
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    for (unsigned i = 1; i < 5; i++) {
      const gh_hitarea_object *g = &e->hitareas.units[i];
      const gh_title_player_view *hit = NULL;
      if (!e->hitareas.created[i] || (!g->fallback && gh_hitarea_object_last_hit_actor(g, &hit)))
        return stop(s, 0x262a10, GH_ACTOR_MOTION_UNSUPPORTED);
      if (hit && hit->bytes && hit->size >= 0x300 && half(hit->bytes + 0x2fe) == 0x100) {
        p[0x1864] = 1;
        break;
      }
    }
    s->substate67_stage = p[0x2f6] ? TURN : BIND;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      p[0x1864] = 0;
      s->substate67_phase = (uint8_t)(heat == 5 ? 8 : 4);
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + 0x2030), word(m->b.resource + 0x2030 + s->substate67_phase), 0,
          10, 2u * p[0x17c3], 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    s->substate67_stage = PARAMS;
  }
  if (s->substate67_stage == PARAMS) {
    const unsigned heat = heat_category(s);
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    stamp19_attack_parameters(p, 40, 0x12, 0x3a);
    for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
      put(p + off + 12, 0);
      put_half(p + off + 16, 0x112);
    }
    static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x234b60, GH_ACTOR_MOTION_CALLEE);
    const uint32_t ticks = (uint32_t)mul(30.0f, factors[heat]);
    if (fesetenv(&env))
      return stop(s, 0x234b60, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x5f0, ticks);
    put(p + 0x5f4, 1);
    put(p + 0x5fc, 0);
    p[0x2f6]++;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    if (word(p + 0x5f0)) {
      float from[3], to[3], turn, next;
      const float yaw = number(word(p + 0x104)), rate = number(word(p + 0x5a8));
      put(p + 0x5f0, word(p + 0x5f0) - 1);
      if (!isfinite(rate) || !position(a, from) || !position(s->player, to) ||
          gh_player_target_angle_002da038(s->elf, s->elf_bytes, from, to, yaw,
                                          mul(rate, number(0x3e490fdb)), &turn, &pc))
        return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_id_angle_reference_001f7d48(add(yaw, turn), &next))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x104, bits(next));
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    /*As in the shared armed path, the sound callback consumes the typed
   *+6EC view during157C18. Never expose a guest token or a partial Init. */
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&e->timers);
    if (held && (!held->weapon || held->weapon->kind != 0x362 ||
                 !gh_registered_equipment_owner(&e->entry, held, 0x362)))
      return stop(s, 0x1cf160, GH_ACTOR_MOTION_UNSUPPORTED);
    if (m->sequence_held_weapon)
      return stop(s, 0x2c85cc, GH_ACTOR_MOTION_BUSY);
    m->sequence_held_weapon = held ? &held->weapon->object.view : NULL;
    gh_actor_motion_status z =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    m->sequence_held_weapon = NULL;
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->state71_exit = (uint8_t)ended;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->state71_exit ? CHOOSE : WEAPON;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status z = choose_after_substate_002705d8(s, p);
    if (z)
      return z;
    s->substate67_stage = 5;
  }
  if (s->substate67_stage == WEAPON) {
    if (half(p + 0x3ac) & 2u) {
      if (word(p + 0x5f4)) {
        /*26B208 deliberately calls1D0818 for279, not generic1CF4A8.
     * Do not erase/break a typed weapon using the ordinary drop service. */
        const int breaking = word(p + 0x6ec) || gh_enemy_timers_held_weapon(&e->timers);
        put(p + 0x5f4, 0);
        s->substate67_phase = (uint8_t)((s->substate67_phase & 0x7fu) | (breaking ? 0x80u : 0u));
        s->substate67_stage = CREATE;
        /* CREATE resumes the original1D0818 or26AA30 transaction below. */
      }
    } else
      put(p + 0x5f4, 1);
    if (s->substate67_stage != CREATE) {
      put_half(p + 0x3ac, half(p + 0x3ac) & ~2u);
      s->substate67_stage = GIVE;
    }
  }
  if (s->substate67_stage == CREATE) {
    gh_actor_motion_status z;
    if (s->substate67_phase & 0x80u)
      z = gh_enemy_timers_break_r804_362_001d0818(&e->timers, &e->entry, m->b.sound, m->b.sound_context,
                                                  &pc);
    else
      z = gh_enemy_timers_r804_362_0026aa30(&e->timers, &e->entry, e->b.actors, e->b.weapon_scroll,
                                            &e->b.shapes);
    if (z)
      return stop(s, e->timers.frontier ? e->timers.frontier : 0x26aa30, z);
    put_half(p + 0x3ac, half(p + 0x3ac) & ~2u);
    s->substate67_stage = GIVE;
  }
  if (s->substate67_stage == GIVE) {
    gh_actor_motion_status z = gh_enemy_attack_area_00260b30(s);
    if (z)
      return z;
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    gh_actor_motion_status z = finish_attack_followup(s, p, 1);
    if (z)
      return z;
  }
  return advance_state0_tail(s, p);
}
