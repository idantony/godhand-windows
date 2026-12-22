/* Original209FA0 common Move tail for EM65's high-form bit20000000. */
int gh_enemy_r704_periodic_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return gh_enemy_r704_model(m) && s && q && s->runtime.entry == e &&
         s->runtime.motion == m->motion_owner && s->substate67_stage == 32 && s->r704_periodic_stage == 1 &&
         q == &s->r704_periodic_sound && (word(m->root.bytes + 0x16d4) & 0x20000000u) &&
         (int16_t)half(m->root.bytes + 0x54a) > 0 && (int8_t)m->root.bytes[0x186c] <= 0 && q->model == m &&
         q->actor == &e->object.view && !q->other_actor && !q->part && q->bank == 1 &&
         (q->program == 0x1e || q->program == 0x1f) && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && s->r704_periodic_delay == (q->program == 0x1e ? 40 : 20);
}
static gh_actor_motion_status advance_r704_periodic_00209fa0(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_model *m = s->runtime.motion ? s->runtime.motion->b.model : NULL;
  if (!e || !m || !gh_enemy_r704_model(m) || s->substate67_stage != 32 ||
      !(word(p + 0x16d4) & 0x20000000u) || (int16_t)half(p + 0x54a) <= 0)
    return stop(s, 0x209fa0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->r704_periodic_stage) {
    if ((int8_t)p[0x186c] > 0) {
      p[0x186c]--;
      s->r704_periodic_stage = 2;
    } else {
      if (e->reaction_move && e->reaction_move != s)
        return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&e->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      s->r704_periodic_delay = (draw & 1u) ? 40 : 20;
      s->r704_periodic_sound = (gh_motion_sound_request){
          .model = m, .actor = &e->object.view, .bank = 1, .program = (draw & 1u) ? 0x1e : 0x1f};
      s->r704_periodic_stage = 1;
    }
  }
  if (s->r704_periodic_stage == 1) {
    if (!s->runtime.motion->b.sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    if (e->reaction_move && e->reaction_move != s)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
    uint32_t handle = 0, pc = 0;
    e->reaction_move = s;
    gh_actor_motion_status status = s->runtime.motion->b.sound(s->runtime.motion->b.sound_context,
                                                               &s->r704_periodic_sound, &handle, &pc);
    e->reaction_move = NULL;
    if (status)
      return stop(s, pc ? pc : 0x2cba48, status);
    p[0x186c] = s->r704_periodic_delay;
    s->r704_periodic_stage = 2;
  }
  return GH_ACTOR_MOTION_OK;
}
