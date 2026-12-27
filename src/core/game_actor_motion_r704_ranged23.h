#ifndef GH_GAME_ACTOR_MOTION_R704_RANGED23_H
#define GH_GAME_ACTOR_MOTION_R704_RANGED23_H
#include "game_enemy_r704.h"
static inline uint32_t gh_r704_ranged_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline int gh_r704_ranged_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !gh_enemy_r704_model(b->model) || b->work != b->model->work || b->model->part_count != 42 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent;
}
static inline int gh_r704_ranged_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r704_ranged_binding(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r704_ranged_word(p + 0x2f4) & 65535u) != 0x2300 || p[0x2f6] > 1 || p[0x2f7] != 10 || p[0x17c3])
    return 0;
  const unsigned row = (gh_r704_ranged_word(p + 0x16d4) & 0x20000000u) ? 0x38e8 : 0x37e8;
  return mot == gh_r704_ranged_word(b->resource + row) &&
         (seq == gh_r704_ranged_word(b->resource + row + 4) ||
          (row == 0x37e8 && seq == gh_r704_ranged_word(b->resource + row + 8)));
}
static inline int gh_r704_ranged_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && m->b.model->motion_owner == m &&
         m->motion.bytes == m->b.resource && m->motion.size == m->b.resource_bytes &&
         gh_r704_ranged_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0);
}
/* The issued C1 survives the same-frame262AA8 state update. Birth
 * still uses the strict live2300 selector above; this certificate is
 * only the original two complete native call pairs, not a new Bind. */
static inline unsigned gh_r704_ranged_issued_row(const gh_actor_motion *m)
{
  if (!m || !gh_r704_ranged_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  for (unsigned row = 0x37e8; row <= 0x38e8; row += 0x100)
    if (m->motion.frames == 65u && m->motion.offset == gh_r704_ranged_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r704_ranged_word(m->b.resource + row + 4) ||
         (row == 0x37e8 && m->sequence_offset == gh_r704_ranged_word(m->b.resource + row + 8))))
      return row;
  return 0;
}
#endif
