#ifndef GH_R804_WEAK_SQUARE_DEATH_H
#define GH_R804_WEAK_SQUARE_DEATH_H
#include "game_actor_motion_r804_entry.h"
#include "game_enemy_actor.h"
/* 443AC0[279-205] is25E8D4. EM79 uses its own ACC/AD4,
 * not the similarly named MD2 from another enemy's DAT. */
static inline uint32_t gh_r804_weak_death_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r804_weak_death_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
static inline int gh_r804_weak_square_death_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r804_entry_binding(b) || b->resource_bytes != 2034944)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned before = gh_r804_weak_death_word(p + 0x17ac);
  return !gh_r804_weak_death_half(p + 0x54a) && before && before <= 3 &&
         before <= gh_r804_weak_death_half(p + 0x548) && gh_r804_weak_death_word(p + 0x17b4) == 3 &&
         gh_r804_weak_death_word(p + 0x17a4) >= 3 && gh_r804_weak_death_word(p + 0x17a8) >= 3 &&
         p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7] && p[0x17c3] <= 1;
}
static inline unsigned gh_r804_weak_square_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r804_weak_square_death_resource(&m->b))
    return 0;
  const unsigned rows[2] = {0xacc, 0xad4}, frames[2] = {56, 61};
  for (unsigned n = 0; n < 2; n++)
    if (m->motion.offset == gh_r804_weak_death_word(m->b.resource + rows[n]) &&
        m->sequence_offset == gh_r804_weak_death_word(m->b.resource + rows[n] + 4) &&
        m->motion.frames == frames[n])
      return rows[n];
  return 0;
}
static inline int gh_r804_weak_square_death_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                       size_t seq, uint32_t start, unsigned blend,
                                                       uint16_t flags)
{
  if (!gh_r804_weak_square_death_resource(b) || start || blend != 5 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  return (mot == gh_r804_weak_death_word(b->resource + 0xacc) &&
          seq == gh_r804_weak_death_word(b->resource + 0xad0)) ||
         (mot == gh_r804_weak_death_word(b->resource + 0xad4) &&
          seq == gh_r804_weak_death_word(b->resource + 0xad8));
}
static inline int gh_r804_weak_square_death_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && gh_r804_weak_square_death_row(m) &&
         gh_r804_weak_square_death_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
/* Own original turn C1, independent of the selector changed by Take. */
static inline unsigned gh_r804_weak_turn_row(const gh_actor_motion *m)
{
  if (!m || !gh_r804_entry_binding(&m->b) || m->b.resource_bytes != 2034944 || m->motion.frames != 29 ||
      m->flags || m->start_frame_bits || m->blend_frames != 5 || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  for (unsigned row = 0x1fe4; row <= 0x1fec; row += 8)
    if (m->motion.offset == gh_r804_entry_word(m->b.resource + row) &&
        m->sequence_offset == gh_r804_entry_word(m->b.resource + row + 4))
      return row;
  return 0;
}
#endif
