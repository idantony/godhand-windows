#ifndef GH_GAME_ACTOR_MOTION_R206_BODY_H
#define GH_GAME_ACTOR_MOTION_R206_BODY_H
#include "game_actor_motion_call.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r206_body_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r206_body_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work || b->work->room != 0x206)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return gh_enemy_is_cem00_placement(&e->request, 0x206) && e->request.object_kind == 0x20c &&
         e->request.dependency_kind == 0x21a && e->initialize.model.occurrence == 3 &&
         b->model == &e->initialize.model.model && gh_enemy_entry_model_has_registered_resource(b->model) &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent && p &&
         b->model->root.size >= 0x1944 && e->object.view.bytes == p && b->work == e->b.work &&
         gh_r206_body_word(p + 0x214) == 0x4479c8 && (gh_r206_body_word(p + 0x2fc) >> 16) == 0x20c &&
         gh_r206_body_word(p + 0x564) == 0x21a && (uint16_t)gh_r206_body_word(p + 0x54a) > 0 &&
         gh_r206_body_word(p + 0x17b4) == 1 &&
         gh_r206_body_word(p + 0x17ac) == (uint16_t)gh_r206_body_word(p + 0x54a) + 1u &&
         e->resource.file_extent_known && e->resource.file_extent >= 0x1360 &&
         e->resource.file_extent <= e->resource.size;
}
static inline unsigned gh_r206_body_pair(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r206_body_binding(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 3)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x1350; row <= 0x1358; row += 8)
    if (m->motion.offset == gh_r206_body_word(m->b.resource + row) &&
        m->sequence_offset == gh_r206_body_word(m->b.resource + row + 4))
      return row;
  return 0;
}
static inline int gh_r206_body_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r206_body_binding(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((uint16_t)gh_r206_body_word(p + 0x2f4) != 0x1101 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x1350; row <= 0x1358; row += 8)
    if (motion == gh_r206_body_word(b->resource + row) && seq == gh_r206_body_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
