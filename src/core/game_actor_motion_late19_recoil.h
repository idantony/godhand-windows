#ifndef GH_GAME_ACTOR_MOTION_LATE19_RECOIL_H
#define GH_GAME_ACTOR_MOTION_LATE19_RECOIL_H
#include "game_actor_motion_r703_recoil.h"
#include "game_actor_motion_r804_recoil.h"
/*25002C explicitly sets434 bit8 on the nonloop native recoil. This
 * flag is independent of the mirror bit and remains set for landing. */
static inline int gh_late19_bound_recoil(const gh_actor_motion *s)
{
  if (!s || !s->b.model || s->b.model->motion_owner != s || !s->bound || !s->complete ||
      !s->sequence_valid || s->motion.bytes != s->b.resource || s->motion.size != s->b.resource_bytes ||
      (!gh_em1f_recoil_binding(&s->b) && !gh_r804_lethal_recoil_binding(&s->b)))
    return 0;
  const uint8_t *p = s->b.model->root.bytes;
  const gh_actor_motion_invocation *c = &s->original_call;
  if (!c->complete || !c->release_previous || c->model != s->b.model || c->work != s->b.work ||
      c->resource != s->b.resource || c->resource_bytes != s->b.resource_bytes ||
      c->motion_offset != s->motion.offset || c->candidate_offset != s->sequence_offset ||
      c->start_frame_bits || s->start_frame_bits || c->blend_frames != s->blend_frames ||
      c->flags != s->flags || s->flags != 2u * p[0x17c3] || s->motion.flags)
    return 0;
  const int em1f = gh_em1f_recoil_word(p + 0x564) == 0x21f;
  unsigned base = 0, count = 0;
  if ((p[0x2f6] == 1 || p[0x2f6] == 2) && s->blend_frames == 2) {
    base = em1f ? 0x16b0 : 0x9f8;
    count = em1f ? 2 : 3;
  }
  if (p[0x2f6] == 3 && s->blend_frames == 5) {
    base = em1f ? 0x16c0 : 0xa10;
    count = em1f ? 2 : 3;
  }
  for (unsigned i = 0; i < count; i++)
    if (s->motion.offset == gh_em1f_recoil_word(s->b.resource + base + 8 * i) &&
        s->sequence_offset == gh_em1f_recoil_word(s->b.resource + base + 8 * i + 4))
      return 1;
  return 0;
}
/* 2508D8 phases 2..5, tables 43F110/310/510/710 indexed from 202.
 * 279 selects its zero-HP recovery row at 25177C. */
static inline unsigned gh_late19_wall_row(const gh_actor_motion_bindings *b, int recovery)
{
  if (!b || !b->model || (!gh_r804_entry_binding(b) && !gh_em1f_recoil_effect_resource(b->model)))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!e || e->resource.bytes != b->resource || b->resource_bytes != e->resource.file_extent || !p ||
      p[0x2f4] != 1 || p[0x2f5] != 4 || p[0x2f6] < 2 || p[0x2f6] > 5 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      p[0x54a] || p[0x54b] || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_handle || b->borrowed_resource_pools || b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned power = gh_em1f_recoil_word(p + 0x17b4), before = gh_em1f_recoil_word(p + 0x17ac);
  if ((power != 10 && power != 20) || !before || before > power ||
      gh_em1f_recoil_word(p + 0x17a4) < power || gh_em1f_recoil_word(p + 0x17a8) < power)
    return 0;
  if (gh_em1f_recoil_word(p + 0x564) == 0x21f)
    return (p[0x2f7] ? 0x16f8 : 0x16d8) + (recovery ? 8 : 0);
  return p[0x2f7] ? (recovery ? 0xa58 : 0xa50) : (recovery ? 0x20bc : 0x20ac);
}
static inline int gh_late19_bound_wall(const gh_actor_motion *m)
{
  if (!m || !m->b.model)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned row = gh_late19_wall_row(&m->b, p && p[0x2f6] == 5);
  return row && p[0x2f6] >= 3 && m->blend_frames == 3 && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         m->motion.offset == gh_em1f_recoil_word(m->b.resource + row) &&
         m->sequence_offset == gh_em1f_recoil_word(m->b.resource + row + 4);
}
#endif
