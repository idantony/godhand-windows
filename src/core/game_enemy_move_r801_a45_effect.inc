#include "game_actor_motion_r801_a45.h"
/* Original queue normalizes each12-byte SEQ record, preserving its mode. */
static const uint8_t *r801_a45_effect_record(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (gh_r801_a45_row(m) != 0x3d70)
    return NULL;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (gh_r801_wait_word(p + 0x2f4) != 0x1a400u || (int16_t)(p[0x54a] | (unsigned)p[0x54b] << 8) <= 0 ||
      (p[0x3ae] | (unsigned)p[0x3af] << 8) != 1 || !(p[0x410] & 0x80) || at > n || n - at < 32 ||
      memcmp(r + at, "SEQ", 4))
    return NULL;
  const size_t off = r[at + 0x14] | (size_t)r[at + 0x15] << 8;
  const unsigned count = r[at + 0x16] | (unsigned)r[at + 0x17] << 8;
  static const uint8_t literal[24] = {0,   0,   0,   0,   0,  0, 0, 0xc2, 5, 255, 7, 0,
                                      255, 255, 255, 255, 42, 0, 0, 0xc2, 6, 255, 5, 0};
  if (count != 2 || off < 32 || off > n - at || n - at - off < 24 || memcmp(r + at + off, literal, 24))
    return NULL;
  const uint8_t *q = p + 0x3b0;
  for (unsigned i = 0; i < 2; i++) {
    const uint8_t *a = r + at + off + 12 * i;
    if (q[0] == a[7] && q[1] == a[8] && !q[2] && !q[3] &&
        gh_r801_wait_word(q + 4) == gh_r801_wait_word(a) && q[8] == a[9] && q[9] == a[10] && !q[10] &&
        !q[11])
      return a;
  }
  return NULL;
}
int gh_enemy_r801_a45_effect_source(const gh_actor_model *m, const gh_effect_create_call *c,
                                    const gh_effect_create_request *q)
{
  const uint8_t *r = r801_a45_effect_record(m);
  const gh_enemy202_move *s = m && m->enemy_entry ? m->enemy_entry->reaction_move : NULL;
  return r && s && s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.entry == m->enemy_entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.motion == m->motion_owner &&
         s->pending_ai_pc == 0x24a0b0 && c == &s->death_effect_create && !s->death_effect_cursor && q &&
         q->actor == &m->enemy_entry->object.view && q->bank == r[7] && q->index == r[8] &&
         q->mode == (int32_t)gh_r801_wait_word(r) && q->selector == -1;
}
static gh_actor_motion_status advance_r801_a45_effect(gh_enemy202_move *s)
{
  const gh_actor_model *m = s->runtime.motion->b.model;
  const uint8_t *r = r801_a45_effect_record(m);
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
  const gh_effect_create_request request = {r[7], r[8], &e->object.view, (int32_t)gh_r801_wait_word(r), -1};
  if (!b.work || !b.storage.effects || !b.storage.esp || !b.storage.emitters || !b.random)
    return stop(s, 0x306528, GH_ACTOR_MOTION_UNSUPPORTED);
  e->reaction_move = s;
  gh_effect_status x = GH_EFFECT_OK;
  if (!c->active || c->complete)
    x = gh_effect_create_r801_a9_0014fb48(c, &request, m);
  if (!x)
    x = gh_game_effect_create_00306528(c, &b);
  e->reaction_move = NULL;
  if (x || !c->complete)
    return stop(s, c->frontier ? c->frontier : 0x14fb48,
                x == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
  s->death_effect_cursor = 1;
  return GH_ACTOR_MOTION_OK;
}
