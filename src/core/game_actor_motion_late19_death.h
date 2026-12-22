#ifndef GH_GAME_ACTOR_MOTION_LATE19_DEATH_H
#define GH_GAME_ACTOR_MOTION_LATE19_DEATH_H
#include "game_actor_motion_late19_recoil.h"
static inline int gh_late19_death_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->root.bytes || m->root.size <= 0x17c3 || (!gh_r804_entry_binding(b) && !gh_em1f_recoil_effect_resource(m)) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned power = gh_em1f_recoil_word(p + 0x17b4), before = gh_em1f_recoil_word(p + 0x17ac);
  const unsigned mode = p[0x2f4] + 256u * p[0x2f5];
  return (mode == 0x102 || mode == 0x202) && !p[0x2f7] && (mode != 0x102 || p[0x2f6] <= 1) && !p[0x54a] &&
         !p[0x54b] && p[0x17c3] <= 1 && (power == 10 || power == 20) && before > 0 && before <= power &&
         gh_em1f_recoil_word(p + 0x17a4) >= power && gh_em1f_recoil_word(p + 0x17a8) >= power &&
         !gh_em1f_recoil_word(p + 0x6ec) && !gh_em1f_recoil_word(p + 0x6f0);
}
static inline int gh_late19_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_late19_death_binding(b) || start || blend != 5)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (flags != 2u * p[0x17c3])
    return 0;
  /*443CA0 selects25EFCC/25EE6C: oldSEQ200 chooses these pairs, no MT. */
  const unsigned base = gh_em1f_recoil_word(p + 0x564) == 0x21f ? 0x17b0 : 0xb3c;
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_em1f_recoil_word(b->resource + base + 8 * i) &&
        seq == gh_em1f_recoil_word(b->resource + base + 8 * i + 4))
      return 1;
  return 0;
}
static inline int gh_late19_bound_death(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes ||
      !gh_late19_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                  m->blend_frames, m->flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return c->complete && c->release_previous && c->model == m->b.model && c->work == m->b.work &&
         c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && c->blend_frames == 5 && c->flags == m->flags;
}
/* 251A40 handles the completed wall rebound. 251B0C handles its earlier
 * ground marker. In both cases 252030
 * changes the selector and clears the variant but leaves this C1 active
 * until the frame's terrain, sound and particle work is complete. */
static inline int gh_late19_bound_wall_tail(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !gh_late19_death_binding(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x2f6] || (!(p[0x3ac] & 0x10u) && !p[0x436]) || m->blend_frames != 3 ||
      m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const int em1f = gh_em1f_recoil_word(p + 0x564) == 0x21f;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = em1f ? (i ? 0x1700 : 0x16e0) : (i ? 0xa58 : 0x20bc);
    if (row + 8 <= m->b.resource_bytes && m->motion.offset == gh_em1f_recoil_word(m->b.resource + row) &&
        m->sequence_offset == gh_em1f_recoil_word(m->b.resource + row + 4))
      return 1;
  }
  return 0;
}
/*250700 may publish0102 before2097E0 finishes the sampled landing's
 * terrain/particle tail. Validate the old C1 rather than the new selector. */
static inline int gh_late19_bound_landing_tail(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !gh_late19_death_binding(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x2f4] != 2 || p[0x2f5] != 1 || p[0x2f6] || p[0x2f7] || !(p[0x3ac] & 0x10u) ||
      m->blend_frames != 5 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const int em1f = gh_em1f_recoil_word(p + 0x564) == 0x21f;
  const unsigned base = em1f ? 0x16c0 : 0xa10, count = em1f ? 2 : 3;
  for (unsigned i = 0; i < count; i++)
    if (m->motion.offset == gh_em1f_recoil_word(m->b.resource + base + 8 * i) &&
        m->sequence_offset == gh_em1f_recoil_word(m->b.resource + base + 8 * i + 4))
      return 1;
  return 0;
}
#endif
