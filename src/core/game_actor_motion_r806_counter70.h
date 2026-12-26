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
static inline int gh_em56_counter70_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em56_counter70_resource(b) || blend != 2 || flags || b->resource_bytes < 0x2ad0)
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
      m->blend_frames != 2 || m->flags)
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned rows[] = {0x27d8, 0x27e0, 0x27e8, 0x2ac8};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_late_take_word(r + rows[i]) &&
        m->sequence_offset == gh_late_take_word(r + rows[i] + 4) &&
        gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, i == 3 ? 0 : 0x40000000u))
      return rows[i];
  return 0;
}
#endif
