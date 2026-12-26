/*435D60[265-202]->214AD4: both sides use3724/3728.
 * 214BD8 supplies raw t1=0. The incoming20FBB8 turn still has
 * release1, as does the new sidestep C1 (raw t1 is inverted). */
static int r704_turn_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x214298 ||
      /*2147AC performs the same rank-conditioned262AA8 after the
       * issued turn sample/root motion, without releasing that C1. */
      (s->substate67_stage != 56 && s->substate67_stage != 60 && s->substate67_stage != 59 &&
       s->substate67_stage != 61) ||
      /*214700 invokes2705D8 before2147AC rechecks262AA8. The
       *completed own turn C1 remains bound when that choice clears
       *0800 to idle. Require its actual terminal sample on this tail. */
      !((half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
        ((s->substate67_stage == 59 || s->substate67_stage == 61) && !word(p + 0x2f4) &&
         s->runtime.motion->motion.frames &&
         card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0))) ||
      p[0x17c3] || word(p + 0x744) || word(p + 0x6ec) || !positive_hp(p) ||
      !gh_enemy_r704_model(s->runtime.motion->b.model) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) || !registered_motion_invocation(s, 0, 5, 0, 1, 1))
    return 0;
  const unsigned row = (word(p + 0x16d4) & 0x20000000u) ? 0x38d0 : 0x3748;
  return bound_recovery_row(s, row) || bound_recovery_row(s, row + 8);
}

static int r704_bound_approach(const gh_enemy202_move *s)
{
  const gh_actor_motion *m = s->runtime.motion;
  const uint8_t *r = s->runtime.entry->resource.bytes;
  return m->motion.offset == word(r + 0x3734) &&
         (m->sequence_offset == word(r + 0x3738) || m->sequence_offset == word(r + 0x373c));
}

static int r704_sidestep_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.entry || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !gh_enemy_r704_model(s->runtime.motion->b.model) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] || word(p + 0x744) || word(p + 0x6ec) || gh_enemy_timers_weapon_kind(&s->enemy->timers) ||
      (word(p + 0x16d4) & ~0x20000001u) != 0x08001000u)
    return 0;
  /* 2138A0 may leave either sequence bound when 2147D0 starts.
   * The brace bit does not affect 214AD4. Both directions replace
   * the approach with 3724 at 214BD8, before phase one. */
  if (!bound_recovery_row(s, 0x3724) &&
      (p[0x2f6] || !r704_bound_approach(s) || s->runtime.motion->step_stage ||
       s->runtime.motion->sequence_stage || s->runtime.motion->sequence_pending))
    return 0;
  if (half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2)
    return 0;
  return registered_motion_invocation(s, 0, 10, 0, 1, 1);
}
static int r704_sidestep_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x2147d0 || (s->substate67_stage != 106 && s->substate67_stage != 109))
    return 0;
  if (r704_sidestep_owner(s, p) && p[0x2f6] == 1)
    return 1;
  /*2705D8 commits idle/turn before the enclosing2147D0 root tail.*/
  return (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800) &&
         gh_enemy_r704_model(s->runtime.motion->b.model) && !invalid_registered_motion_witness(s) &&
         registered_own_motion_resource(s) && registered_motion_invocation(s, 0, 10, 0, 1, 1) &&
         bound_recovery_row(s, 0x3724) && !p[0x17c3] && !word(p + 0x744) && positive_hp(p);
}

static int r704_float_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && p && s->runtime.motion && s->runtime.entry && s->pending_ai_pc == 0x248058 &&
         s->substate67_stage == 239 && half(p + 0x2f4) == 0x9c00 && p[0x2f6] <= 5 && p[0x2f7] <= 1 &&
         !p[0x17c3] && !word(p + 0x744) && gh_enemy_r704_model(s->runtime.motion->b.model) &&
         registered_own_motion_resource(s) && registered_motion_invocation(s, 0, 10, 0, 1, 1) &&
         bound_recovery_row(s, 0x38b8) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}

/*4353DC[265-202] ->213288. Authenticate the retained own C1 before
 * replacing it and retain that invocation through the chooser/root tail. */
static int r704_walk05_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      s->pending_ai_pc != 0x2130c8 || !gh_enemy_r704_model(s->runtime.motion->b.model) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] || p[0x2f7] || word(p + 0x744) || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage)
    return 0;
  const int in_state = half(p + 0x2f4) == 0x500 && p[0x2f6] <= 1;
  const int tail = s->substate67_stage >= 5 && s->substate67_stage <= 32;
  const int choosing = s->substate67_stage >= 187 && s->substate67_stage <= 191;
  if (!in_state && !tail && !choosing)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (in_state && !p[0x2f6] && c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x3734,
                                                      0x3738, 0, 10, 0, 1) ||
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x3734,
                                                      0x373c, 0, 10, 0, 1);
  if (!registered_motion_invocation(s, 0, 10, 0, 1, 1))
    return 0;
  return r704_bound_approach(s) || (in_state && !p[0x2f6] && bound_recovery_row(s, 0x3724));
}

/* The issued2138A0 approach pair remains the caller of262AA8/2705D8. */
static int r704_approach_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s && s->pending_ai_pc==0x2130c8 && s->substate67_stage>=187 &&
      s->substate67_stage<=191 && r704_walk05_owner(s,p) && r704_bound_approach(s)) return 1;
  if (!s || !p || !s->runtime.motion || !s->runtime.entry || s->pending_ai_pc != 0x213710 ||
      (s->substate67_stage != 78 && s->substate67_stage != 79) ||
      (half(p + 0x2f4) != 0x600 &&
       !(s->substate67_stage == 79 && (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800))) ||
      (half(p + 0x2f4) == 0x600 ? p[0x2f6] != 1 : p[0x2f6] != 0) || p[0x2f7] || p[0x17c3] ||
      word(p + 0x744) || word(p + 0x6ec) || !gh_enemy_r704_model(s->runtime.motion->b.model) ||
      !registered_own_motion_resource(s) || !registered_motion_invocation(s, 0, 10, 0, 1, 1))
    return 0;
  return r704_bound_approach(s);
}
/* Original273F98, not the EM50 timer/eye-mesh variant26A558. */
static gh_actor_motion_status r704_texture_00273f98(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  if (!gh_enemy_r704_model(&e->initialize.model.model) || e->object.view.bytes != p)
    return stop(s, 0x273f98, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_bundle_entry exchange = {0};
  if (gh_enemy_resource_directory_entry(&e->resource, 0x8c, "TXE", &exchange))
    return stop(s, 0x149ad8, GH_ACTOR_MOTION_BOUNDS);
  uint8_t mapped[16];
  int applied = 0;
  const gh_actor_model_status result = gh_actor_texture_exchange_00149ad8(
      &e->initialize.model.texture, &exchange, word(p + 0x284), mapped, &applied);
  if (result)
    return stop(s, 0x149ad8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (p[0x186a]) {
    p[0x186a]--;
    put(p + 0x254, word(p + 0x254) & ~0x10000000u);
  } else
    put(p + 0x254, word(p + 0x254) | 0x10000000u);
  if (applied)
    memcpy(p + 0x2d4, mapped, 16);
  return GH_ACTOR_MOTION_OK;
}
