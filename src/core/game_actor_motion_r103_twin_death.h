#ifndef GH_ACTOR_MOTION_R103_TWIN_DEATH_H
#define GH_ACTOR_MOTION_R103_TWIN_DEATH_H
#include "game_enemy_actor.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r103_twin_dead_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r103_twin_dead_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static inline int gh_r103_twin_dead_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work || b->work->room != 0x103 ||
      b->model->work != b->work || b->model->root.size < 0x1944 || b->resource_bytes != 5274560u ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const unsigned stamp = e->request.entry_number, dep = e->request.dependency_kind;
  if (!p || stamp > 1 || dep != 0x214u + stamp || !gh_enemy204_is_r103_entry(&e->request, 0x103) ||
      ((const gh_enemy_actor *)(const void *)e)->stage != 13 || b->model != &e->initialize.model.model ||
      b->model->native_identity != b->model || b->model->root.bytes != e->object.view.bytes ||
      e->initialize.model.occurrence != 3u + stamp || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || gh_r103_twin_dead_half(p + 0x2fe) != 0x204 ||
      gh_r103_twin_dead_word(p + 0x564) != dep || gh_r103_twin_dead_half(p + 0x640) != stamp ||
      p[0x1650] != e->request.appearance || p[0x17c3] > 1 || gh_r103_twin_dead_half(p + 0x54a))
    return 0;
  const unsigned saved = gh_r103_twin_dead_word(p + 0x17ac), paid = gh_r103_twin_dead_word(p + 0x17b4);
  return saved && saved <= gh_r103_twin_dead_half(p + 0x548) && saved <= paid &&
         (paid == 3 || paid == 4 || paid == 6 || paid == 10 || paid == 12 || paid == 24 || paid == 80 ||
          paid == 90);
}
/*443AC0[214/215-205]->25E8A0: irand&1 selects338/340.
 *443CA0[214/215-205]->25EDF4 selects370/378 or380/388 by200.
 *25EB40/25F07C both retain276468 mirror, start0, mix5, release1. */
static inline unsigned gh_r103_twin_dead_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  static const unsigned rows[6] = {0x338, 0x340, 0x370, 0x378, 0x380, 0x388};
  for (unsigned i = 0; i < 6; ++i)
    if (mot == gh_r103_twin_dead_word(b->resource + rows[i]) &&
        seq == gh_r103_twin_dead_word(b->resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r103_twin_dead_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 5 || !gh_r103_twin_dead_binding(b) || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r103_twin_dead_half(p + 0x2f4), row = gh_r103_twin_dead_pair(b, mot, seq);
  if (p[0x2f7] || !row)
    return 0;
  return (state == 2 && p[0x2f6] <= 1 && (row == 0x338 || row == 0x340)) ||
         (state == 0x102 && p[0x2f6] <= 1 && row >= 0x370) || (state == 0x202 && p[0x2f6] <= 4);
}
static inline unsigned gh_r103_twin_dead_bound(const gh_actor_motion *m)
{
  if (!m ||
      !gh_r103_twin_dead_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r103_twin_dead_pair(&m->b, m->motion.offset, m->sequence_offset);
  static const unsigned rows[6] = {0x338, 0x340, 0x370, 0x378, 0x380, 0x388},
                        frames[6] = {41, 39, 46, 51, 51, 61};
  for (unsigned i = 0; i < 6; ++i)
    if (row == rows[i] && m->motion.frames == frames[i] &&
        gh_r103_twin_dead_half(m->b.resource + m->sequence_offset + 0x12) == 1)
      return row;
  return 0;
}
#endif
