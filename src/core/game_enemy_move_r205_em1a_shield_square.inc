int gh_enemy_r205_em1a_shield_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_actor_motion *motion = m ? m->motion_owner : NULL;
  if (!s || !q || !motion || !s->enemy || s->runtime.entry != e || e != &s->enemy->entry ||
      s->runtime.motion != motion || s->runtime.timers != &s->enemy->timers ||
      (!gh_r205_em1a_shield_square_resource(&motion->b) && !gh_r205_em1a_melee_resource(&motion->b)) ||
      !gh_r200_em1a_square_death_bound(motion) || s->pending_ai_pc != 0x25e790 || s->death_phase != 4 ||
      m->root.bytes[0x2f6] || q != &s->reaction_sound || q->model != m || q->actor != &e->object.view ||
      q->bank != 1 || q->program != 8 || half(m->root.bytes + 0x424) || q->part || q->other_actor ||
      q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  return 1;
}
