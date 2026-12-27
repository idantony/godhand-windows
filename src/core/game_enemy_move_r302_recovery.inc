/* The actual REL688 reinforcements share native waiting, never the
 *MD0 boss's24F4 track. Keep pending/live/terminal C1 receipts distinct. */
static int r302_recovery_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r302_reinforcement_resource(&s->runtime.motion->b) ||
      !r302_reinforcement_jump_equipment(s, p) || !positive_hp(p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int six_c = s->pending_ai_pc == 0x23c620;
  const unsigned phase = six_c ? 0x6c : 0x6b, stage = s->substate67_stage, row = gh_r302_recovery_row(m);
  const int issued = row && gh_r302_recovery_row_allowed(&m->b, row, six_c);
  if (s->substate67_phase == phase && ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 38)))
    return issued;
  if (half(p + 0x2f4) != (phase << 8) || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6])
    return issued;
  if (stage == 102 && s->substate67_motion.active) {
    const unsigned next = s->reaction_resource_offset;
    return gh_r302_recovery_row_allowed(&m->b, next, six_c) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, next,
                                                      next + 4, 0, 10, 2u * p[0x17c3], 1);
  }
  if (issued)
    return 1;
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) &&
           bound_recovery_row(s, s->runtime.entry->request.entry_number == 2 ? 0x10a8 : 0x98);
  if (gh_r302_reinforcement_attack_row(m) || gh_r302_shield48_row(m))
    return m->motion.frames && card_attack_ended(m, p, m->motion.frames, 0x10);
  return bound_recovery_row(s, s->runtime.entry->request.entry_number == 2 ? 0x10a8 : 0x98) ||
         gh_r302_reinforcement_creep_row(m) || gh_r302_reinforcement_approach_row(m) ||
         gh_r302_reinforcement_step_row(m);
}
static int r302_recovery_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r302_recovery_owner(s, p) || s->substate67_stage != 105 || p[0x2f6] != 1)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (!gh_r302_recovery_row(m) || !m->motion.frames || m->step_stage || m->sequence_stage ||
      m->sequence_pending)
    return 0;
  return card_attack_ended(m, p, m->motion.frames, 0) &&
         completed_interval_sample(m, p, half(m->b.resource + m->sequence_offset + 0x12));
}
int gh_enemy_r302_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!e || !s || !q || s->runtime.entry != e || s->runtime.motion != m->motion_owner ||
      !r302_recovery_owner(s, e->object.view.bytes) || !gh_r302_recovery_row(m->motion_owner) ||
      s->substate67_stage != 109 || q != &s->reaction_sound || q->model != m ||
      q->actor != &e->object.view || q->bank != 1 ||
      (q->program != (int16_t)(word(e->object.view.bytes + 0x424) + 10u) &&
       q->program != (int16_t)(word(e->object.view.bytes + 0x424) + 11u)) ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface || memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  return (half(e->object.view.bytes + 0x3ac) & 3u) && !word(e->object.view.bytes + 0x5f0);
}
