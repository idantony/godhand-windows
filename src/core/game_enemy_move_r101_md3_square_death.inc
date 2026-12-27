/* Original25EABC row choice,26A938 hand release and25EC28 direct voice. */
static int r101_md3_square_death_owner(const gh_enemy202_move *s, const uint8_t *a)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != a ||
      !gh_r101_md3_square_death_resource(&s->runtime.motion->b) || half(a + 0x2f4) != 2 || a[0x2f7] ||
      a[0x2f6] > 1)
    return 0;
  if (a[0x2f5] == 2)
    return gh_r101_md3_square_death_row(s->runtime.motion) != 0;
  if (a[0x2f5])
    return 0;
  return gh_r101_md3_square_death_row(s->runtime.motion) ||
         (!a[0x2f6] && gh_r101_md3_square_death_predecessor(s->runtime.motion));
}
int gh_enemy_r101_md3_square_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!m || !q || !s || !r101_md3_square_death_owner(s, m->root.bytes) ||
      !gh_r101_md3_square_death_row(m->motion_owner) || s->pending_ai_pc != 0x25e790 ||
      s->death_phase != 4 || m->root.bytes[0x2f6] || q != &s->reaction_sound || q->model != m ||
      q->actor != &e->object.view || q->bank != 1 ||
      q->program != (int16_t)(half(m->root.bytes + 0x424) + 8u) || q->part || q->other_actor ||
      q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  return 1;
}
