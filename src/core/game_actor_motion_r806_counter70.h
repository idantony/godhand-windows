#ifndef GH_GAME_ACTOR_MOTION_R806_COUNTER70_H
#define GH_GAME_ACTOR_MOTION_R806_COUNTER70_H
#include "game_actor_motion_late_take.h"
static inline int gh_em56_counter70_resource(const gh_actor_motion_bindings *b)
{
  const gh_late_boss *o = b ? gh_late_take_profile(b->model) : NULL;
  return o && o->dependency == 0x256 && b->work == b->model->work &&
         b->resource == b->model->enemy_entry->resource.bytes &&
         b->resource_bytes == b->model->enemy_entry->resource.file_extent;
}
/* 43A790 and 43A984 select these two EM56 pairs in 23AFD8.
 * The opening guard loops with blend 3. Its release blends for 10. */
static inline int gh_em56_guard_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em56_counter70_resource(b) || start || flags != 2u*b->model->root.bytes[0x17c3] || b->resource_bytes < 0x2bc0)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  const unsigned phase = p[0x2f6], row = phase ? 0x2bb8u : 0x2ba8u;
  return gh_late_take_half(p + 0x2f4) == 0x6900 && p[0x2f7] <= 1 && (phase == 0 || phase == 2) &&
         blend == (phase ? 10u : 3u) && mot == gh_late_take_word(r + row) &&
         seq == gh_late_take_word(r + row + 4);
}
static inline int gh_em56_counter70_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em56_counter70_resource(b) || blend != 2 || flags != 2u*b->model->root.bytes[0x17c3] || b->resource_bytes < 0x2ad0)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((gh_late_take_word(p + 0x2f4) & 0xffffu) != 0x7000 || p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  const unsigned rows[] = {0x27d8, 0x27e0, 0x27e8, 0x2ac8};
  for (unsigned i = 0; i < 4; i++)
    if (start == (i == 3 ? 0 : 0x40000000u) && mot == gh_late_take_word(r + rows[i]) &&
        seq == gh_late_take_word(r + rows[i] + 4))
      return 1;
  return 0;
}
static inline unsigned gh_em56_counter70_clip(const gh_actor_motion *m)
{
  if (!m || !gh_em56_counter70_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 2 || m->flags != 2u*m->b.model->root.bytes[0x17c3])
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned rows[] = {0x27d8, 0x27e0, 0x27e8, 0x2ac8};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_late_take_word(r + rows[i]) &&
        m->sequence_offset == gh_late_take_word(r + rows[i] + 4) &&
        gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, i == 3 ? 0 : 0x40000000u))
      return rows[i];
  return 0;
}
/*43B140[256-205] selects23D890's own2BB0, then23DA14
 * uses start0/blend1/276468 mirror/rawt1=0. */
static inline int gh_em56_deflect_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em56_counter70_resource(b) || b->work->room != 0x806 || start || blend != 1 ||
      b->resource_bytes < 0x2bb8)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_late_take_half(p + 0x2f4) == 0x6f00 && p[0x2f6] <= 1 && !p[0x2f7] && flags == 2u * p[0x17c3] &&
         mot == gh_late_take_word(b->resource + 0x2bb0) && seq == gh_late_take_word(b->resource + 0x2bb4);
}
/* Retain this own C1 after23DC1C/23DC58 has selected a successor.
 * Its original eight-to-twenty-five SEQ10 interval remains authoritative. */
static inline int gh_em56_deflect_clip(const gh_actor_motion *m)
{
  if (!m || !gh_em56_counter70_resource(&m->b) || m->b.work->room != 0x806 || !m->bound || !m->complete ||
      !m->sequence_valid || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->blend_frames != 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->motion.offset != gh_late_take_word(m->b.resource + 0x2bb0) ||
      m->sequence_offset != gh_late_take_word(m->b.resource + 0x2bb4))
    return 0;
  const uint8_t *r = m->b.resource;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  if (se > n || n - se < 32 || memcmp(r + se, "SEQ\0", 4) || r[se + 28] != 1)
    return 0;
  const unsigned off = gh_late_take_half(r + se + 16);
  static const uint8_t interval[8] = {8, 0, 25, 0, 0x10, 0, 0, 0};
  return gh_late_take_half(r + se + 18) == 1 && off >= 32 && off <= n - se && n - se - off >= 8 &&
         !memcmp(r + se + off, interval, 8);
}
#endif
