#ifndef GH_GAME_ACTOR_MOTION_EM08_EM60_MELEE_H
#define GH_GAME_ACTOR_MOTION_EM08_EM60_MELEE_H
#include "game_actor_motion_late_take.h"
/* Original437150:208->21C9FC;260->21DFB4. */
static inline unsigned gh_em08_em60_melee_family(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  if (b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  if (gh_actor_motion_r203_em08_owner(b))
    return 0x208;
  const gh_late_boss *late = gh_late_take_profile(b->model);
  return late && late->dependency == 0x260 && (int16_t)gh_late_take_half(b->model->root.bytes + 0x54a) > 0
             ? 0x260
             : 0;
}
static inline unsigned gh_em08_em60_melee_row(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  const unsigned family = gh_em08_em60_melee_family(b);
  if (!family)
    return 0;
  const uint16_t rows[] = {0x3080, 0x30cc, 0x308c, 0x30a4, 0x30b0, 0x30d8};
  if (family == 0x208)
    return b->resource_bytes >= 0x15e4 && mot == gh_late_take_word(b->resource + 0x15dc) &&
                   seq == gh_late_take_word(b->resource + 0x15e0)
               ? 0x15dc
               : 0;
  for (unsigned i = 0; i < 6; i++)
    if (b->resource_bytes >= rows[i] + 12u && mot == gh_late_take_word(b->resource + rows[i]) &&
        (seq == gh_late_take_word(b->resource + rows[i] + 4) ||
         seq == gh_late_take_word(b->resource + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline int gh_em08_em60_melee_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_em08_em60_melee_row(b, mot, seq) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_late_take_half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3];
}
#endif
