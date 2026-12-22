/* Native279 heavy recoil: only the actual lethal skill37/Take19 ledger.
 * Opening uses the damage producer proof; resumed calls retain its resource
 * witness while the original attack is replaced by9F8/A10 recoil clips. */
static int registered_r804_lethal19_recoil(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->player || !s->runtime.motion || !s->runtime.entry ||
      s->runtime.entry != &s->enemy->entry ||
      (!gh_r804_entry_binding(&s->runtime.motion->b) && !gh_em1f_recoil_binding(&s->runtime.motion->b)) ||
      !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model) ||
      half(p + 0x2f4) != 0x301 || p[0x2f6] > 3 || p[0x2f7] || half(p + 0x54a) || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704) || word(p + 0x17ac) == 0 ||
      word(p + 0x17ac) > half(p + 0x548) || (word(p + 0x17b4) != 10 && word(p + 0x17b4) != 20) ||
      word(p + 0x17ac) > word(p + 0x17b4) || word(p + 0x17a4) < word(p + 0x17b4) ||
      word(p + 0x17a8) < word(p + 0x17b4) || half(p + 0x17ca) > 9)
    return 0;
  if (!s->wait_resource.owner && !p[0x2f6])
    return !s->state1_phase && gh_enemy_late_boss_19_post(s->enemy, s->player);
  /* The per-frame Move controller is rebuilt after its tail. On the next
  * frame the issued native C1 is the retained resource witness, rather
  * than the producer's old attack or this frame's empty wait_resource. */
  if (!s->wait_resource.owner) {
    const int em1f = word(p + 0x564) == 0x21f;
    const int flight = (p[0x2f6] == 1 || p[0x2f6] == 2) &&
                       completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
                       (em1f ? (bound_recovery_row(s, 0x16b0) || bound_recovery_row(s, 0x16b8))
                             : (bound_recovery_row(s, 0x9f8) || bound_recovery_row(s, 0xa00) ||
                                bound_recovery_row(s, 0xa08)));
    const int landing = p[0x2f6] == 3 && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
                        (em1f ? (bound_recovery_row(s, 0x16c0) || bound_recovery_row(s, 0x16c8))
                              : (bound_recovery_row(s, 0xa10) || bound_recovery_row(s, 0xa18) ||
                                 bound_recovery_row(s, 0xa20)));
    if (!flight && !landing)
      return 0;
  }
  return (!s->wait_resource.owner || same_wait_resource(s, s->runtime.entry)) && s->state1_phase <= 24 &&
         (!s->pending_ai_pc || s->pending_ai_pc == 0x24f638) &&
         gh_enemy_late_boss_19_retained(s->enemy, s->player);
}
