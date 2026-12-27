#include "game_actor_motion_r804_weak_square_death.h"
static int r804_weak_square_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !gh_r804_weak_square_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r804_weak_square_death_bound(m))
    return 1;
  if (gh_r804_weak_square_death_row(m) && p[0x2f5] == 2 && p[0x436] && (half(p + 0x62c) & 4u) &&
      !m->original_call.complete && !(word(p + 0x16d4) & 0x1000u))
    return 1;
  if (p[0x2f5] || p[0x2f6] || s->death_phase > 2)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->death_phase == 2 && c->active && !c->complete &&
      (s->reaction_resource_offset == 0xacc || s->reaction_resource_offset == 0xad4))
    return gh_actor_motion_matches_pending_enemy_call(
        s->runtime.entry, c, m, (unsigned)s->reaction_resource_offset,
        (unsigned)s->reaction_resource_offset + 4, 0, 5, 2u * p[0x17c3], 1);
  return gh_r804_weak_turn_row(m) != 0;
}

int gh_enemy_r804_weak_death_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && r804_weak_square_death_owner(s, m->root.bytes) && s->stage == 8 &&
         s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4 &&
         gh_r804_weak_square_death_bound(m->motion_owner) && q == &s->reaction_sound && q->model == m &&
         q->actor == &e->object.view && q->bank == 1 &&
         q->program == (int16_t)(half(m->root.bytes + 0x424) + 8u) && !q->other_actor && !q->part &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
