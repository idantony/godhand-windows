#include "game_enemy_em60_charge1a.h"
#include "game_enemy_em60_sequence_fx.h"
static const uint8_t *em60_charge1a_effect_record(const gh_actor_model *model)
{
  const unsigned row = model ? gh_em60_charge1a_row(model->motion_owner) : 0;
  if (!row)
    return NULL;
  const uint8_t *p = model->root.bytes;
  const unsigned phase = row == 0x3104 ? 1 : row == 0x310c ? 3 : 5;
  if (word(p + 0x2f4) != (phase << 16 | 0x1a00u) || !positive_hp(p))
    return NULL;
  return gh_em60_charge_attachment(model, &model->enemy_entry->object.view);
}
int gh_enemy_em60_charge1a_effect_request(const gh_actor_model *m, const gh_effect_create_call *c,
                                          const gh_effect_create_request *q)
{
  const uint8_t *r = em60_charge1a_effect_record(m);
  const gh_enemy202_move *s = m && m->enemy_entry ? m->enemy_entry->reaction_move : NULL;
  return r && s && s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.entry == m->enemy_entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.motion == m->motion_owner &&
         s->pending_ai_pc == 0x224090 && c == &s->death_effect_create && !s->death_effect_cursor && q &&
         q->actor == &m->enemy_entry->object.view && q->bank == 0xb8 && q->index == r[8] && q->mode == 0 &&
         q->selector == -1;
}
static gh_actor_motion_status advance_em60_charge1a_effect(gh_enemy202_move *s)
{
  const gh_actor_model *m = s->runtime.motion->b.model;
  const uint8_t *r = em60_charge1a_effect_record(m);
  if (!r || s->death_effect_cursor > 1)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->death_effect_cursor)
    return GH_ACTOR_MOTION_OK;
  gh_enemy_entry *e = s->runtime.entry;
  if (e->reaction_move && e->reaction_move != s)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_BUSY);
  gh_effect_create_call *c = &s->death_effect_create;
  gh_effect_create_bindings b = s->impact_bindings;
  b.model = m;
  const gh_effect_create_request request = {0xb8, r[8], &e->object.view, 0, -1};
  const gh_enemy202_move *saved = e->reaction_move;
  e->reaction_move = s;
  gh_effect_status x = GH_EFFECT_OK;
  if (!c->active || c->complete)
    x = gh_effect_create_actor_sequence_model_0014fb48(c, &request, word(m->root.bytes + 0x114), m);
  if (!x)
    x = gh_game_effect_create_00306528(c, &b);
  e->reaction_move = saved;
  if (x || !c->complete)
    return stop(s, c->frontier ? c->frontier : 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
  s->death_effect_cursor = 1;
  return GH_ACTOR_MOTION_OK;
}
