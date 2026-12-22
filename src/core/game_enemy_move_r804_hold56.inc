/*3BF1C8[56] ->237AB0. Own EM79 two-phase hold; no invented Take. */
static int r804_hold56_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->pending_ai_pc == 0x237ab0 && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
         gh_r804_entry_binding(&s->runtime.motion->b) && !invalid_registered_motion_witness(s) &&
         !p[0x17c3] && !p[0x2f7] && !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle;
}
int gh_enemy_r804_hold56_prompt_002376c0(const gh_actor_model *m, const void *argument)
{
  if (!m || !m->motion_owner || !m->enemy_entry || argument != m->root.bytes ||
      !gh_r804_entry_binding(&m->motion_owner->b))
    return 0;
  const gh_actor_motion *c = m->motion_owner;
  const gh_enemy_entry *e = m->enemy_entry;
  uint8_t *p = m->root.bytes;
  if (word(p + 0x2f4) != 0x15600u || p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0) ||
      c->start_frame_bits || c->blend_frames || c->flags ||
      c->motion.offset != word(e->resource.bytes + 0x2118) ||
      c->sequence_offset != word(e->resource.bytes + 0x211c))
    return 0;
  put_half(p + 0x568, 1);
  return 1;
}
static gh_actor_motion_status advance_r804_hold56_00237ab0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 220, STEP, ROTATE, TRANSLATE, PROMPT, DAMAGE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r804_hold56_owner(s, p) || !s->player || !s->player->bytes || s->player->size < 0x698)
    return stop(s, 0x237ab0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *a = &e->entry.object.view;
  uint8_t *pl = s->player->bytes;
  if (!s->substate67_stage) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x21000u);
    put(p + 0x54c, 0x40400000u);
    if (half(p + 0x2f4) != 0x5600 || p[0x2f6] > 3)
      return stop(s, 0x237ab0, GH_ACTOR_MOTION_UNSUPPORTED);
    if ((p[0x2f6] == 1 || p[0x2f6] == 3) && (!completed_registered_motion_call(s, 0, 0, 0) ||
                                             !bound_recovery_row(s, p[0x2f6] == 1 ? 0x2118 : 0x2120)))
      return stop(s, 0x237ab0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = (p[0x2f6] & 1u) ? STEP : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned phase = p[0x2f6], row = phase ? 0x2120 : 0x2118;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      p[0x1864] = 0;
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(e->entry.resource.bytes + row), word(e->entry.resource.bytes + row + 4), 0, 0,
          0, 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    const gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    put_half(p + 0x56e, 60);
    if (!phase) {
      const unsigned heat = heat_category(s);
      static const uint16_t wait[] = {0, 57, 62, 67, 67, 72};
      uint32_t draw = 0;
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x568, 0);
      put_half(p + 0x56a, wait[heat]);
      if (gh_game_mt_next_0030f348(&e->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x56c, (uint16_t)(draw & 3u));
    }
    ++p[0x2f6];
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    int ended = 0;
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (ended && p[0x2f6] == 1) {
      st = choose_after_knockdown_00274fe8(s, p);
      if (st)
        return st;
      s->substate67_stage = 5;
    } else {
      if (ended)
        enemy_decision(p, 0, 0x6c, 0);
      s->substate67_stage = ROTATE;
    }
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = p[0x2f6] == 1 ? PROMPT : 5;
  }
  if (s->substate67_stage == PROMPT) {
    const unsigned timer = half(p + 0x56a), choice = half(p + 0x56c);
    if ((int16_t)timer)
      put_half(p + 0x56a, (uint16_t)(timer - 1));
    else if ((int16_t)half(pl + 0x54a) > 0 && !(int16_t)half(p + 0x568)) {
      if (choice > 3 || !s->grab_buttons)
        return stop(s, 0x237c5c, GH_ACTOR_MOTION_UNSUPPORTED);
      static const unsigned mask[] = {0xd0, 0xe0, 0xb0, 0x70};
      if (word((const uint8_t *)e->entry.b.work + 8) & mask[choice])
        put_half(p + 0x56a, 0);
      const gh_action_set_request q = {.priority = 11,
                                       .life = 37,
                                       .unknown20 = (int32_t)choice,
                                       .callback_id = 0x2376c0,
                                       .argument = p,
                                       .kind = 0};
      int emitted;
      unsigned index;
      if (gh_action_button_set_001f7858(s->grab_buttons, &q, &emitted, &index, &pc))
        return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if (half(p + 0x3ac) & 0x10u) {
      put_half(p + 0x56a, 999);
      if (!(int16_t)half(p + 0x568) || (int16_t)half(pl + 0x54a) <= 0) {
        /* The live loan is keyed by player_grab_attacker. PL00+694
     * holds a previous damage source, which 237D90 does not read. */
        if (word(pl + 0x2f4) != 0x11301u || word(p + 0x2f4) != 0x15600u ||
            e->entry.b.init->enemies[0x53c] != 2 || !bound_recovery_row(s, 0x2118))
          return stop(s, 0x237d90, GH_ACTOR_MOTION_UNSUPPORTED);
        ++pl[0x2f6];
        ++p[0x2f6];
      }
    }
    s->substate67_stage = DAMAGE;
  }
  if (s->substate67_stage == DAMAGE) {
    /*237DB0: raw28FB88(power50, sourceNULL, multiplier0, ignoreHeat0).
   * No source/Heat scaling runs, then237DE4 floors the attacker at1 HP. */
    if (half(p + 0x3ac) & 1u) {
      const unsigned hp = half(p + 0x54a);
      put_half(p + 0x54a, (uint16_t)(hp > 50 ? hp - 50 : 1));
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
