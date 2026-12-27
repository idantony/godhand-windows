#include "game_actor_motion_r303_em78_square_death.h"
#include "game_enemy_r303_em78_death.h"
static int r303_em78_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !gh_r303_em78_square_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r303_em78_square_death_bound(m))
    return 1;
  if (p[0x2f5] || p[0x2f6] || s->death_phase > 2)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->death_phase == 2 && c->active && !c->complete &&
      (s->reaction_resource_offset == 0xacc || s->reaction_resource_offset == 0xad4))
    return gh_actor_motion_matches_pending_enemy_call(
        s->runtime.entry, c, m, (unsigned)s->reaction_resource_offset,
        (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1);
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  /* Retain the completed real attack or ordinary home/wait C1 at lethal entry. */
  if (gh_r303_em78_attack_pair(m))
    return 1;
  const unsigned rows[] = {0x1fb0, 0x1fb8, 0x2084, 0x208c, 0x2094, 0x209c};
  for (unsigned n = 0; n < sizeof(rows) / sizeof(*rows); n++)
    if (bound_recovery_row(s, rows[n]))
      return 1;
  return 0;
}
static int r303_em78_authored_key(const gh_enemy202_move *s, const uint8_t *p, unsigned kind)
{
  return kind == 0x3d9 && s && s->stage == 8 && s->dispatch_pc == 0x25e600 &&
         s->pending_ai_pc == 0x25f1f0 && s->death_phase == 1 && r303_em78_square_death_owner(s, p) &&
         word(p + 0x2f4) == 0x00050202u && (word(p + 0x16d4) & 0x1000u) && word(p + 0x560) == kind &&
         p[0x436] && s->runtime.motion->sequence_time >= s->runtime.motion->motion.frames - 1 &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending;
}
int gh_enemy_r303_em78_key_drop(const gh_enemy202_move *s, const gh_enemy_actor *enemy, uint16_t kind)
{
  /* DEATH_DROP_AUTHORED=16: the real273D30 transaction, not an ad-hoc spawn. */
  return s && enemy && s->enemy == enemy && s->death_fade_phase == 16 && s->death_item == kind &&
         (word(enemy->entry.object.view.bytes + 0x16d4) & 2u) &&
         r303_em78_authored_key(s, enemy->entry.object.view.bytes, kind);
}
int gh_enemy_r303_em78_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && r303_em78_square_death_owner(s, m->root.bytes) && s->stage == 8 &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4 &&
         gh_r303_em78_square_death_bound(m->motion_owner) && q == &s->reaction_sound && q->model == m &&
         q->actor == &e->object.view && q->bank == 1 &&
         q->program == (int16_t)(half(m->root.bytes + 0x424) + 8u) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
