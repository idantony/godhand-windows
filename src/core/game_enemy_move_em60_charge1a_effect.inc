#include "game_enemy_em60_charge1a.h"
static const uint8_t *em60_charge1a_effect_record(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const unsigned row = gh_em60_charge1a_row(m);
  if (!row || !m->bound || !m->complete || !m->sequence_valid)
    return NULL;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  const unsigned phase = row == 0x3104 ? 1 : row == 0x310c ? 3 : 5;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (word(p + 0x2f4) != (phase << 16 | 0x1a00u) || !positive_hp(p) || half(p + 0x3ae) != 1 ||
      !(p[0x410] & 0x80) || at > n || n - at < 32 || memcmp(r + at, "SEQ", 4))
    return NULL;
  const unsigned off = half(r + at + 0x14), expected = row == 0x3104 ? 0x44 : row == 0x310c ? 0x34 : 0x38;
  const uint8_t literal[12] = {0,
                               0,
                               0,
                               0,
                               0,
                               0,
                               0,
                               0xb8,
                               (uint8_t)(row == 0x3104   ? 0x11
                                         : row == 0x310c ? 0x12
                                                         : 0x13),
                               255,
                               (uint8_t)(row == 0x310c ? 3 : 7),
                               0};
  if (off != expected || half(r + at + 0x16) != 1 || r[at + 0x1c] != 1 || off > n - at ||
      n - at - off < 12 || memcmp(r + at + off, literal, 12))
    return NULL;
  const uint8_t *a = r + at + off, *b = p + 0x3b0;
  return b[0] == a[7] && b[1] == a[8] && !b[2] && !b[3] && word(b + 4) == word(a) && b[8] == a[9] &&
                 b[9] == a[10] && !b[10] && !b[11]
             ? a
             : NULL;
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
