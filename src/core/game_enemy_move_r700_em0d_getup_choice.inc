/* Original257E64 calls262AA8 from the paid MD1 get-up SEQ10 window.
 * 444330[20D-20A] ->26368C;444770[20D-200] ->264B9C;
 * 444BD0[20D-205] ->266D0C. This is not EM0B's265380 leaf. */
static int r700_em0d_getup_attack_call(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->pending_ai_pc == 0x257948 && s->substate67_stage == 236 &&
         r700_em0d_wall_getup_owner(s, p) &&
         ((half(p + 0x2f4) == 0xd01 && p[0x2f6] == 1 && !p[0x2f7]) || !word(p + 0x2f4)) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xb04) || bound_recovery_row(s, 0xb0c) || bound_recovery_row(s, 0xb14)) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending && completed_interval_sample(s->runtime.motion, p, 0x10);
}
static gh_actor_motion_status r700_em0d_original_attack_choice(gh_enemy202_move *s, uint8_t *p,
                                                               float distance, float angle, unsigned heat,
                                                               int *chosen)
{
  gh_game_mt random = s->enemy->b.entry.init->random;
  uint32_t draw;
  if (distance < (heat < 2 ? 4.0f : 6.25f)) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!(draw & 7u)) {
      float actor[3], player[3];
      if (!position(&s->enemy->entry.object.view, actor) || !position(s->player, player))
        return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
      if (fabsf(sub(actor[1], player[1])) <= number(0x3dcccccdu))
        return commit_attack_0026ee40(s, p, random, heat, 0x4b, 100, 30, chosen);
    }
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (draw & 7u)
      return commit_attack_0026ee40(s, p, random, heat, 0x15, 100, 30, chosen);
    s->enemy->b.entry.init->random = random;
    enemy_decision(p, 0, 0x25, 0);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  if (word(p + 0x16e0) || angle >= number(0x3f060a92u) || distance <= 36.0f || distance >= 225.0f)
    return GH_ACTOR_MOTION_OK;
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  s->enemy->b.entry.init->random = random;
  if (draw % 3u && !(word(p + 0x16d4) & 0x800u)) {
    put(p + 0x16e0, 30);
    return GH_ACTOR_MOTION_OK;
  }
  put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
  put(p + 0x16e0, 300);
  enemy_decision(p, 0, 0x25, 0);
  *chosen = 1;
  return GH_ACTOR_MOTION_OK;
}
