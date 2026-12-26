#include "game_effect_r704_attack.h"
int gh_enemy_r704_effect_source(const gh_actor_model *m, const gh_effect_create_call *c,
                                const gh_effect_create_request *q)
{
  const gh_enemy202_move *s = m && m->enemy_entry ? m->enemy_entry->reaction_move : NULL;
  if (gh_enemy_r704_model(m) && s && s->runtime.motion == m->motion_owner &&
      s->runtime.entry == m->enemy_entry && s->pending_ai_pc == 0x247b18 && s->substate67_stage == 246 &&
      s->runtime.motion && word(m->root.bytes + 0x2f4) == 0x19a00 && !m->root.bytes[0x2f7] &&
      !m->root.bytes[0x17c3] && m->motion_owner->bound && m->motion_owner->complete &&
      m->motion_owner->sequence_valid && !m->motion_owner->flags && !m->motion_owner->blend_frames &&
      m->motion_owner->motion.offset == word(m->enemy_entry->resource.bytes + 0x38b0) &&
      m->motion_owner->sequence_offset == word(m->enemy_entry->resource.bytes + 0x38b4) &&
      gh_actor_motion_matches_enemy_call(m->enemy_entry, m->motion_owner, 0, 1, 0) &&
      c == &s->death_effect_create && q && q->actor == &m->enemy_entry->object.view && q->bank == 0xbd &&
      q->index == 0x19 && q->mode == 1 && q->selector == -1)
    return 1;
  const uint8_t *r = gh_r704_effect_record(m);
  return r && s && s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.entry == m->enemy_entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.motion == m->motion_owner &&
         (s->pending_ai_pc == 0x22a258 || s->pending_ai_pc == 0x229d08 || s->pending_ai_pc == 0x247b18 || s->pending_ai_pc == 0x22fae0 ||
          (s->pending_ai_pc==0x21a538&&gh_r704_braced_melee_effect_record(m)) ||
          (s->pending_ai_pc==0x25e790&&gh_r704_hold_death_effect_record(m)) ||
          (s->pending_ai_pc==0x2269f0&&gh_r704_ranged23_effect_record(m))) && c == &s->death_effect_create &&
         !s->death_effect_cursor && q && q->actor == &s->runtime.entry->object.view && q->bank == 0xbd &&
         q->index == r[8] && !q->mode && q->selector == -1;
}
static gh_actor_motion_status advance_r704_attack_effect(gh_enemy202_move *s)
{
  const gh_actor_model *m = s->runtime.motion->b.model;
  const uint8_t *r = gh_r704_effect_record(m);
  if (!r || s->death_effect_cursor > 1)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->death_effect_cursor)
    return GH_ACTOR_MOTION_OK;
  gh_enemy_entry *e = s->runtime.entry;
  gh_effect_create_call *c = &s->death_effect_create;
  if (e->reaction_move && e->reaction_move != s)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_BUSY);
  gh_effect_create_bindings b = s->impact_bindings;
  b.model = m;
  const gh_effect_create_request request = {0xbd, r[8], &e->object.view, 0, -1};
  e->reaction_move = s;
  gh_effect_status status = GH_EFFECT_OK;
  if (!c->active || c->complete)
    status = gh_effect_create_r704_attack(c, &request, m);
  if (!status)
    status = gh_game_effect_create_00306528(c, &b);
  e->reaction_move = NULL;
  if (status || !c->complete)
    return stop(s, c->frontier ? c->frontier : 0x14fb48,
                status == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
  s->death_effect_cursor = 1;
  return GH_ACTOR_MOTION_OK;
}
