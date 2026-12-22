/* 245C94 and 245D58 are shared by the original primary and its 260890 children. */
static int r703_split_recovery(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !s->enemy || e != &s->enemy->entry || s->pending_ai_pc != 0x245a18 ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !e->b.work || e->b.work->room != 0x703 || e->object.view.bytes != p ||
      e->request.object_kind != 0x21f || word(p + 0x564) != 0x21f || half(p + 0x2f4) != 0x8b00 ||
      (p[0x2f6] != 2 && p[0x2f6] != 3) || p[0x2f7] >= 5 || !positive_hp(p) ||
      e->resource.file_extent != 1312256u || e->initialize.model.occurrence || p[0x17c3] ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x704) || s->runtime.timers->held ||
      s->runtime.timers->loose)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int clone = (word(p + 0x16d4) & 0x100000u) != 0;
  if (clone) {
    if (!gh_enemy_entry_model_is_em1f_clone(m->b.model) || !gh_enemy_em1f_clone_parent(e) ||
        e->request.appearance != 18u + p[0x2f7])
      return 0;
  } else if (!gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) ||
             e->b.init->enemy_em1f_primary != &e->object || !registered_stage6_owner(s, p))
    return 0;
  if (p[0x2f6] == 3 && (bound_recovery_row(s, 0x3418) && completed_registered_motion_call(s, 0, 3, 0)))
    return 1;
  if (p[0x2f6] == 3 && s->substate67_stage == 243 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, 0x3418, 0x341c, 0, 3, 0,
                                                      1);
  return m->bound && m->sequence_valid && m->motion.bytes == e->resource.bytes &&
         m->motion.offset == word(e->resource.bytes + 0x3538) &&
         m->sequence_offset == word(e->resource.bytes + (clone ? 0x3540 : 0x353c)) &&
         (clone ? (m->start_frame_bits == 0x42200000u && !m->blend_frames && !m->flags)
                : completed_registered_motion_call(s, 0, 3, 0));
}
/* Original245A18 opening and first update, on the actual primary EM1F. */
static int r703_em1f_split_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !s->enemy || s->pending_ai_pc != 0x245a18 || !e->b.work || e->b.work->room != 0x703 ||
      e->request.object_kind != 0x21f || word(p + 0x564) != 0x21f ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) || !registered_stage6_owner(s, p) ||
      e->resource.file_extent != 1312256u || e->initialize.model.occurrence || !positive_hp(p) ||
      half(p + 0x2f4) != 0x8b00 || p[0x2f6] > 1 || (p[0x2f7] && s->substate67_stage != 238) || p[0x17c3] ||
      !p[0x615] || e->b.init->enemy_em1f_primary != &e->object || (word(p + 0x16d4) & 0x100000u) ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x704) || s->runtime.timers->held ||
      s->runtime.timers->loose)
    return 0;
  if (completed_registered_motion_call(s, 0, 3, 0) && bound_recovery_row(s, 0x3538))
    return 1;
  if (!p[0x2f6] && (!s->substate67_stage || s->substate67_stage == 230) &&
      completed_registered_motion_call(s, 0, 10, 0) &&
      (bound_recovery_row(s, 0x3418) || bound_recovery_row(s, 0x3430)))
    return 1;
  return s->substate67_stage == 230 && s->substate67_motion.active &&
         gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, s->runtime.motion, 0x3538,
                                                    0x353c, 0, 3, 0, 1);
}
static int r703_em1f_split_effect_request(const gh_actor_model *model, const gh_effect_create_call *c)
{
  if (!model || !c)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const uint8_t *p = e ? e->object.view.bytes : NULL;
  if (!s || !p)
    return 0;
  const int clone = s->substate67_stage == 240 && p[0x2f6] == 2 && (word(p + 0x16d4) & 0x100000u) &&
                    r703_split_recovery(s, p);
  return (clone || (s->substate67_stage == 231 && r703_em1f_split_owner(s, p) &&
                    completed_registered_motion_call(s, 0, 3, 0) && bound_recovery_row(s, 0x3538))) &&
         model == s->runtime.motion->b.model && &s->death_effect_create == c && c->active &&
         c->identity == c && c->request.bank == 0x77 && c->request.index == (clone ? 9 : 8) &&
         c->request.actor == &e->object.view && !c->request.mode && c->request.selector == -1 &&
         c->configuration_model == model &&
         c->configuration_nested_scale == ((half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u) &&
         c->configuration_nested_flags == ((half(p + 0x434) & 2u) ? 0x80u : 0) &&
         !c->configuration_nested_group && !c->attachment_selector && word(p + 0x574) == 2 &&
         !half(p + 0x570);
}
static gh_actor_motion_status advance_r703_split_00245a18(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 230, FX, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, BRANCH, CLONES, SPREAD, CHILD_FX, SCATTER_TURN, SCATTER_SAMPLE, IDLE, DECIDE };
  const gh_enemy_move_actor *r = &s->runtime;
  const gh_enemy_entry *e = r->entry;
  gh_title_player_view *actor = &s->enemy->entry.object.view;
  const gh_boot_work *work = e->b.work;
  uint32_t pc = 0;
  if (p[0x2f6] == 4 || p[0x2f6] == 5) {
    if (!s->substate67_stage) {
      if (!s->enemy->b.solids || gh_collision_solid_set_enabled_001351d8(s->enemy->b.solids, actor, 0, &pc))
        return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
      if (p[0x2f6] == 4)
        s->substate67_stage = BRANCH;
    }
    return advance_r703_phase4_00245e24(s, p);
  }
  if (!r703_em1f_split_owner(s, p) && !r703_split_recovery(s, p))
    return stop(s, 0x245a18, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (!s->enemy->b.solids)
      return stop(s, 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_collision_solid_set_enabled_001351d8(s->enemy->b.solids, actor, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = p[0x2f6] == 2 ? SPREAD : p[0x2f6] == 3 ? SCATTER_TURN : p[0x2f6] ? TURN : BIND;
  }
  if (s->substate67_stage == SPREAD) {
    static const float drift[5] = {0.0f, 0.2f, -0.2f, 0.4f, -0.4f};
    put(p + 0x600, bits(drift[p[0x2f7]]));
    if (word(p + 0x16d4) & 0x100000u) {
      s->substate67_stage = CHILD_FX;
    } else {
      put(p + 0x604, 0x41f00000u);
      p[0x2f6] = 3;
      s->substate67_stage = SCATTER_TURN;
    }
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      p[0x1864] = 0;
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          c, r->motion, &r->motion->b, word(e->resource.bytes + 0x3538), word(e->resource.bytes + 0x353c),
          0, 3, 0, 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    s->substate67_stage = FX;
  }
  if (s->substate67_stage == FX || s->substate67_stage==CHILD_FX) {
    const int child=s->substate67_stage==CHILD_FX;
    gh_effect_create_call *c = &s->death_effect_create;
    gh_effect_create_bindings b = s->impact_bindings;
    b.model = r->motion->b.model;
    if (!b.storage.effects || b.work != work || b.random != &e->b.init->random)
      return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!c->active) {
      const gh_effect_create_request req = {
          .bank = 0x77, .index = child?9:8, .actor = actor, .mode = 0, .selector = -1};
      if (gh_effect_create_begin(c, &req))
        return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x574, 2);
      put_half(p + 0x570, 0);
      c->configuration_model = b.model;
      c->configuration_nested_scale = (half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u;
      c->configuration_nested_flags = (half(p + 0x434) & 2u) ? 0x80u : 0;
    }
    s->enemy->entry.reaction_move = s;
    const gh_effect_status st = gh_game_effect_create_00306528(c, &b);
    s->enemy->entry.reaction_move = NULL;
    if (st || !c->complete)
      return stop(s, c->frontier ? c->frontier : 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
    if (child) {
      put(p + 0x604, 0x41f00000u);
      p[0x2f6] = 3;
      s->substate67_stage = SCATTER_TURN;
    } else {
      put(p + 0x600, 0x41700000u);
      p[0x2f6] = 1;
      s->substate67_stage = TURN;
    }
  }
  if (s->substate67_stage == TURN || s->substate67_stage == SCATTER_TURN) {
    const int scatter=s->substate67_stage==SCATTER_TURN;
    float from[3], to[3], turn;
    fenv_t env;
    if (!position(actor, from) || !position(s->player, to) || !set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    const float cap =
        mul(mul(number(word(p + 0x5a8)), number(scatter?0x3d490fdb:0x3e490fdb)), number(word((const uint8_t *)work + 0x55c)));
    const gh_player_target_status st = gh_player_target_angle_002da038(
        s->elf, s->elf_bytes, from, to, number(word(p + 0x104)), cap, &turn, &pc);
    const float next = st ? 0 : add(number(word(p + 0x104)), turn);
    float angle;
    if (fesetenv(&env) || st)
      return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_id_angle_reference_001f7d48(next, &angle))
      return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x104, bits(angle));
    put(p + 0x54c, 0x40400000u);
    s->substate67_stage = scatter?SCATTER_SAMPLE:SAMPLE;
  }
  if (s->substate67_stage == SAMPLE || s->substate67_stage==SCATTER_SAMPLE) {
    if (!s->enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    const gh_actor_motion_status st = gh_actor_motion_step_00157c18(
        r->motion, *s->enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (s->substate67_stage == SCATTER_SAMPLE && ended) {
      s->substate67_motion = (gh_actor_motion_call){0};
      s->substate67_stage = IDLE;
    } else
      s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    /*245B24 calls the shared selector when phase1's3538 clip ends,
     * then245B2C still performs root rotation/translation and the SEQ tail. */
    const gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == IDLE) {
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          call, r->motion, &r->motion->b, word(e->resource.bytes + 0x3418),
          word(e->resource.bytes + 0x341c), 0, 3, 0, 1);
      if (st)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(call);
    if (st)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (p[0x2f6] == 3) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x245dd8, GH_ACTOR_MOTION_CALLEE);
      const float delta = mul(number(word(p + 0x600)), number(word(p + 0x5a8)));
      if (fesetenv(&env) || !isfinite(delta))
        return stop(s, 0x245dd8, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x330, bits(delta));
    }
    if (gh_player_root_rotation_0014f9f0(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    if (p[0x2f6] == 3) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x245e00, GH_ACTOR_MOTION_CALLEE);
      const float remaining = add(number(word(p + 0x604)), -number(word(p + 0x5a8)));
      if (fesetenv(&env) || !isfinite(remaining))
        return stop(s, 0x245e00, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x604, bits(remaining));
      s->substate67_stage = remaining <= 0 ? DECIDE : 5;
    } else
      s->substate67_stage = BRANCH;
  }
  if (s->substate67_stage == DECIDE) {
    gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
  }
  if (s->substate67_stage == BRANCH && (half(p + 0x3ac) & 1u)) {
    uint32_t draw;
    if (number(word(p + 0x618)) < 16.0f) {
      if (gh_game_mt_next_0030f348(&e->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw & 1u) {
        p[0x2f6] = 4;
        /* 245B90 branches to 24602C. Phase four begins next update. */
        goto finish;
      }
    }
    const unsigned heat = heat_category(s);
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned count = heat == 5 ? 5u : (heat == 3 || heat == 4) ? 3u : 2u;
    if (gh_game_mt_next_0030f348(&e->b.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x2f7] = (uint8_t)(draw % count);
    s->split_count=(uint8_t)count;
    s->split_cursor=0;
    s->split_spawn=(gh_enemy_em1f_clone_call){0};
    s->substate67_stage = CLONES;
  }
  if (s->substate67_stage == CLONES) {
    /* 245C10 calls 260890 once for each unselected slot. On a retry the
     * partially initialized child still owns that index and its resources. */
    if (!s->enemies || (s->split_count != 2 && s->split_count != 3 && s->split_count != 5) ||
        p[0x2f7] >= s->split_count || s->split_cursor > s->split_count)
      return stop(s, 0x260890, GH_ACTOR_MOTION_UNSUPPORTED);
    while (s->split_cursor < s->split_count) {
      if (s->split_cursor != p[0x2f7]) {
        gh_game_title_player *original = NULL;
        gh_actor_motion_status st = gh_enemy_ems_spawn_em1f_clone_00260890(
            s->enemies, &s->split_spawn, s->enemy, s->split_cursor, &original, &pc);
        if (st)
          return stop(s, pc ? pc : 0x260890, st);
        s->split_spawn = (gh_enemy_em1f_clone_call){0};
      }
      ++s->split_cursor;
    }
    p[0x2f6] = 2;
    const unsigned heat = heat_category(s);
    put(p + 0x16e4, heat == 5 ? 0x44610000u : heat >= 2 && heat <= 4 ? 0x44a8c000u : 0x44e10000u);
  }
finish:
  if (half(p + 0x3ac) & 3u)
    put(p + 0x5fc, 1);
  if (word(p + 0x5fc))
    put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
  s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
