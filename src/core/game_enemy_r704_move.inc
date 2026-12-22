static int r704_float_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && p && s->runtime.motion && s->runtime.entry && s->pending_ai_pc == 0x248058 &&
         s->substate67_stage == 239 && half(p + 0x2f4) == 0x9c00 && p[0x2f6] <= 5 && p[0x2f7] <= 1 &&
         !p[0x17c3] && !word(p + 0x744) && gh_enemy_r704_model(s->runtime.motion->b.model) &&
         registered_own_motion_resource(s) && registered_motion_invocation(s, 0, 10, 0, 1, 0) &&
         bound_recovery_row(s, 0x38b8) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}

/* The issued2138A0 approach pair remains the caller of262AA8/2705D8. */
static int r704_approach_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !p || !s->runtime.motion || !s->runtime.entry || s->pending_ai_pc != 0x213710 ||
      (s->substate67_stage != 78 && s->substate67_stage != 79) ||
      (half(p + 0x2f4) != 0x600 &&
       !(s->substate67_stage == 79 && (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800))) ||
      (half(p + 0x2f4) == 0x600 ? p[0x2f6] != 1 : p[0x2f6] != 0) || p[0x2f7] || p[0x17c3] ||
      word(p + 0x744) || word(p + 0x6ec) || !gh_enemy_r704_model(s->runtime.motion->b.model) ||
      !registered_own_motion_resource(s) || !registered_motion_invocation(s, 0, 10, 0, 1, 1))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const uint8_t *r = s->runtime.entry->resource.bytes;
  return m->motion.offset == word(r + 0x3734) &&
         (m->sequence_offset == word(r + 0x3738) || m->sequence_offset == word(r + 0x373c));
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
