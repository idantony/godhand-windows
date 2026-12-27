#ifndef GH_GAME_ACTOR_MOTION_R200_EM1A_GROUP_H
#define GH_GAME_ACTOR_MOTION_R200_EM1A_GROUP_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r200_1a_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r200_1a_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* Original initial/REL0830 native21A placements, not an arbitrary room actor.
 * The registered request validates each authored stamp/flags tuple. */
static inline int gh_r200_em1a_group_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return p && b->model->root.size > 0x17c3 && b->model->native_identity == b->model &&
         b->model == &e->initialize.model.model && b->work == e->b.work &&
         e->request.object_kind == 0x201 && e->request.dependency_kind == 0x21a &&
         !e->request.dependency_flags && !e->request.appearance && gh_r200_1a_half(p + 0x2fe) == 0x201 &&
         gh_r200_1a_word(p + 0x564) == 0x21a && gh_r200_1a_half(p + 0x640) == e->request.entry_number &&
         p[0x1651] == e->request.entry_number && !p[0x1650] &&
         gh_r200_1a_word(p + 0x1644) == e->request.flags && e->resource.file_extent_known &&
         e->resource.file_extent <= e->resource.size && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && b->resource_bytes == 5101120u &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known && p[0x17c3] <= 1 &&
         !gh_r200_1a_word(p + 0x6ec) && !gh_r200_1a_word(p + 0x6f0);
}
static inline int gh_r200_em1a_group_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                size_t sequence, uint32_t start, uint32_t blend,
                                                uint16_t flags)
{
  if (!gh_r200_em1a_group_resource(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r200_1a_half(p + 0x2f4);
  if (p[0x2f6] > 1)
    return 0;
  size_t lo = 0, hi = 0;
  /*435D60[21A-202]->2148F4 uses10E4/10EC after variant XOR17C3.
   *Variant2 consumes its original MT choice before this exact C1 call. */
  if (state == 0x900 && p[0x2f7] <= 2 && blend == 10) {
    const unsigned side = p[0x2f7] ^ p[0x17c3];
    for (unsigned i = 0; i < 2; i++) {
      const unsigned row = 0x10e4 + 8 * i;
      if ((p[0x2f7] == 2 || i == side) && motion == gh_r200_1a_word(b->resource + row) &&
          sequence == gh_r200_1a_word(b->resource + row + 4))
        return 1;
    }
    return 0;
  }
  if (state == 0x600 && !p[0x2f7] && blend == 10)
    lo = hi = 0x10c0;
  else if (state == 0x700 && p[0x2f7] <= 1 && blend == 10)
    lo = hi = 0x10b8;
  else if (state == 0x800 && p[0x2f7] <= 1 && blend == 5) {
    lo = 0x10cc;
    hi = 0x10d4;
  } else if ((state == 0x6b00 || state == 0x6c00) && !p[0x2f7] && blend == 10) {
    lo = 0x13e8;
    hi = 0x13f0;
  }
  if (!lo)
    return 0;
  return (motion == gh_r200_1a_word(b->resource + lo) &&
          sequence == gh_r200_1a_word(b->resource + lo + 4)) ||
         (motion == gh_r200_1a_word(b->resource + hi) && sequence == gh_r200_1a_word(b->resource + hi + 4));
}
static inline unsigned gh_r200_em1a_group_wait_row(const gh_actor_motion *m)
{
  if (!m || !gh_r200_em1a_group_resource(&m->b) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned state = gh_r200_1a_half(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] || m->blend_frames != 10 ||
      m->flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x13e8; row <= 0x13f0; row += 8)
    if (m->motion.offset == gh_r200_1a_word(m->b.resource + row) &&
        m->sequence_offset == gh_r200_1a_word(m->b.resource + row + 4))
      return row;
  return 0;
}
#endif
