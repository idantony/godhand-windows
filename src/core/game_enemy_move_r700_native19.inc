/* R700 native276: original20DCF0 lethal1:19 ->25B158 ->273D30 ->0202v1. */
static int r700_native19_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !s->runtime.entry->b.work ||
      (s->runtime.entry->b.work->room != 0x700 && s->runtime.entry->b.work->room != 0x401) || half(p + 0x54a))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_late_boss *profile = gh_late_take_profile(m->b.model);
  const unsigned before = word(p + 0x17ac), power = word(p + 0x17b4);
  /* R401 SetEm0 uses the ordinary no-item value. R700's authored
   * drop and the 276-only route bit at 25B278 remain separate. */
  const int em75 = profile && profile->dependency == 0x275 && !profile->stamp && profile->room == 0x401;
  if (!profile || (!em75 && profile->dependency != 0x276) ||
      e->resource.file_extent != (em75 ? 2764480u : 5777856u) || !before || before > half(p + 0x548) ||
      before > power || !gh_r700_native_square_base(power) ||
      word(p + 0x560) != (em75 ? 0xffffu : 0x9c2u) || e->initialize.model.occurrence ||
      s->runtime.timers->held || s->runtime.timers->loose || word(p + 0x6e4) || word(p + 0x6e8) ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x70c) || word(p + 0x730))
    return 0;
  const unsigned mode = half(p + 0x2f4);
  if (mode == 0x202) {
    /* The Move cursor is per tick. The actor keeps the original 273D30
   * drop bit, terminal 2374 sample, and then 25F488 release flags. */
    if (p[0x2f7] != 1 || (em75 ? (p[0x2f6]!=0 && p[0x2f6]!=5 && p[0x2f6]!=6) : p[0x2f6] > 4) ||
        !(word(p + 0x16d4) & 2u) ||
        m->b.model != &e->initialize.model.model || m->b.resource != e->resource.bytes ||
        m->b.resource_bytes != e->resource.file_extent)
      return 0;
    /* 25F260 sends the retained EM75 straight to 25F900, even for
     * 0202 variant one. The issued 2374 remains live across EV37. */
    if (em75)
      return (word(p + 0x16d4) & 0x1000u) && (!p[0x2f6] || !word(p + 0x608)) &&
             (p[0x2f6] != 6 || p[0x531] == 0xff) && bound_recovery_row(s, 0x2374) &&
             completed_registered_motion_call(s, 0, 0, 0) && card_attack_ended(m, p, 32, 0);
    if (p[0x2f6])
      return p[0x531] == 0xff && (half(p + 0x62c) & 4u) &&
             word(p + 0x608) == 0; /* Move resets 16D0 collision inhibits each tick. */
    return bound_recovery_row(s, 0x2374) && completed_registered_motion_call(s, 0, 0, 0) &&
           card_attack_ended(m, p, 32, 0);
  }
  if (mode != 0x1901 || p[0x2f7] || p[0x2f6] > 1)
    return 0;
  if (!p[0x2f6] && s->state1_phase == 200 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, 0x2374, 0x2378, 0, 0, 0,
                                                      1);
  if (p[0x2f6])
    return completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x2374);
  const gh_hitarea_object *hit = &s->enemy->hitareas.units[0];
  const gh_title_player_view *from = NULL;
  const unsigned base = gh_r700_native_square_base(power);
  return hit->bytes && hit->size >= 0x64 && !gh_hitarea_object_last_hit_actor(hit, &from) &&
         from == s->player && half(hit->bytes + 0x44) == (base == 3 ? 100 : 10) &&
         half(hit->bytes + 0x46) == (base == 3 ? 7 : 0x19) && word(hit->bytes + 0x4c) == base &&
         gh_late_square_post(m);
}
/* 271410 rejects dependency 276 before the spring table lookup.
 * 290770 has already marked the actor here, but the Move tail still runs. */
static int r700_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 ||
      s->death_phase != 1 || s->death_fade_phase != DEATH_FADE_TAIL || s->substate67_stage != 17 ||
      word(p + 0x2f4) != 0x01040202u || !(word(p + 0x250) & 0x80000000u) || word(p + 0x564) != 0x276 ||
      s->enemy->tail.springs_ready || s->enemy->tail.spring_records.pointer)
    return 0;
  const gh_enemy_entry *e = &s->enemy->entry;
  const gh_actor_motion *m = &s->enemy->motion.motion;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_late_boss *b = e->b.work ? gh_late_boss_placement(&e->request, e->b.work->room) : NULL;
  return b && e->b.work->room == 0x700 && b->dependency == 0x276 && s->runtime.entry == e &&
         s->runtime.motion == m && m->b.model == model && e->object.view.bytes == p &&
         gh_enemy_entry_model_has_r700_death_tail_resource(model) && !half(p + 0x54a) && p[0x531] == 0xff &&
         (half(p + 0x62c) & 4u) && (word(p + 0x16d4) & 2u) && word(p + 0x560) == 0x9c2 &&
         word(p + 0x17ac) > 0 && word(p + 0x17ac) <= word(p + 0x17b4) &&
         gh_r700_native_square_base(word(p + 0x17b4)) && m->b.resource == e->resource.bytes &&
         m->b.resource_bytes == 5777856 && m->b.resource_bytes == e->resource.file_extent && m->bound &&
         m->complete && m->sequence_valid && m->motion.offset == word(e->resource.bytes + 0x2374) &&
         m->sequence_offset == word(e->resource.bytes + 0x2378);
}
int gh_enemy_r700_native19_selected_drop(const gh_enemy202_move *s, const gh_enemy_actor *a, uint16_t kind)
{
  /* Both 25B30C calls occur before publishing 0202v1. EMS0 in R401
   * rolls for currency, while R700 gives its explicit 9C2 reward. */
  if (!s || !a || !a->entry.b.work)
    return 0;
  const int currency =
      a->entry.b.work->room == 0x401 && kind == 0x3c4 && s->death_fade_phase == DEATH_DROP_CURRENCY;
  const int authored =
      a->entry.b.work->room == 0x700 && kind == 0x3dc && s->death_fade_phase == DEATH_DROP_AUTHORED;
  const int fallback = a->entry.b.work->room == 0x401 &&
      gh_enemy202_move_has_selected_fallback_drop(s,a,kind);
  return s->enemy == a && (currency || authored || fallback) && s->death_item == kind &&
         (!s->death_drop.selected_kind || s->death_drop.selected_kind == kind) &&
         s->pending_ai_pc == 0x25b158 && s->state1_phase == 202 &&
         r700_native19_owner(s, a->entry.object.view.bytes) &&
         (word(a->entry.object.view.bytes + 0x16d4) & 2u) &&
         card_attack_ended(s->runtime.motion, a->entry.object.view.bytes, 32, 0);
}
static gh_actor_motion_status advance_r700_native19_0025b158(gh_enemy202_move *s, uint8_t *p)
{
  if (!r700_native19_owner(s, p))
    return stop(s, 0x25b158, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  s->pending_ai_pc = 0x25b158;
  put(p + 0x250, word(p + 0x250) | 0x10000u);
  p[0x1864] = 0;
  if (!s->state1_phase) {
    /* Original24C0F0 prefix: both real hand slots and aux objects above are NULL. */
    if (!p[0x2f6])
      put(p + 0x16d0, (word(p + 0x16d0) & ~0x8000u) | 2u);
    s->state1_phase = p[0x2f6] ? 201 : 200;
  }
  if (s->state1_phase == 200) {
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(a->entry.resource.bytes + 0x2374), word(a->entry.resource.bytes + 0x2378), 0,
          0, 0, 1);
      if (st)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(call);
    if (st)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, st);
    *call = (gh_actor_motion_call){0};
    put(p + 0x17cc, 0);
    put(p + 0x17a8, 0);
    put(p + 0x5b4, 0);
    const int health = (int16_t)half(p + 0x54a) - 100;
    put_half(p + 0x54a, health > 0 ? (uint16_t)health : 0);
    p[0x17be] = (uint8_t)((uint8_t)(p[0x17be] + 1u) % 3u);
    uint32_t flags = word(p + 0x16d4) & 0xfffefc7fu;
    if (p[0x17be] == 1)
      flags |= word(p+0x564)==0x276 ? 0x280u : 0x80u;
    else if (p[0x17be] == 2)
      flags |= word(p+0x564)==0x276 ? 0x300u : 0x100u;
    put(p + 0x16d4, flags);
    p[0x1869] = 4;
    uint32_t raw;
    if (gh_game_mt_next_0030f348(&a->entry.b.init->random, &raw))
      return stop(s, 0x31d020, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x25b2b0, GH_ACTOR_MOTION_CALLEE);
    const float timer = add(mul(number(gh_frame_jitter_bits_0031d020_word(raw)), 45.0f), 45.0f);
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x25b2b0, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x600, bits(timer));
    p[0x2f6] = 1;
    s->state1_phase = 201;
  }
  if (s->state1_phase == 201) {
    put_half(p + 0x434, half(p + 0x434) | 8u);
    p[0x617] = 1;
    put(p + 0x54c, 0x40400000u);
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->state1_phase = ended ? 202 : 203;
  }
  if (s->state1_phase == 202) {
    if (!s->death_fade_phase)
      s->death_fade_phase = DEATH_DROP_BEGIN;
    gh_actor_motion_status st = death_drop_002923e8(s, p);
    if (st)
      return st;
    if (s->death_fade_phase != DEATH_DROP_COMPLETE)
      return stop(s, 0x273d30, GH_ACTOR_MOTION_UNSUPPORTED);
    s->death_fade_phase = 0;
    put(p + 0x2f4, 0x01000202u);
    s->substate67_stage = 7;
    return advance_state0_tail(s, p);
  }
  if (s->state1_phase == 203) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, a->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->state1_phase = 204;
  }
  if (s->state1_phase == 204) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, a->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x25b350, GH_ACTOR_MOTION_CALLEE);
    const float timer = sub(number(word(p + 0x600)), number(word(p + 0x5a8)));
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x25b350, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x600, bits(timer));
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
