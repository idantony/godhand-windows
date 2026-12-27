#ifndef GH_GAME_ACTOR_MOTION_R602_EM64_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R602_EM64_ATTACK_H
#include "game_actor_motion_late_take.h"
static inline int gh_r602_em64_attack_resource(const gh_actor_motion_bindings *b)
{
  const gh_late_boss *p = b ? gh_late_take_profile(b->model) : NULL;
  const gh_enemy_entry *e = p ? b->model->enemy_entry : NULL;
  return p && p->dependency == 0x264 && b->model->work->room == 0x602 && e &&
         e->resource.file_extent == 1579712 && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known;
}
static inline unsigned gh_r602_em64_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned rows[] = {0x328c, 0x32b8};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_late_take_word(r + rows[i]) &&
        (m->sequence_offset == gh_late_take_word(r + rows[i] + 4) ||
         m->sequence_offset == gh_late_take_word(r + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline int gh_r602_em64_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r602_em64_attack_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if (p[0x2f4] || p[0x2f5] != 0x15 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned rows[] = {0x328c, 0x32b8};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_late_take_word(r + rows[i]) &&
        (seq == gh_late_take_word(r + rows[i] + 4) || seq == gh_late_take_word(r + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
