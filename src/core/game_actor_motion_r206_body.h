#ifndef GH_GAME_ACTOR_MOTION_R206_BODY_H
#define GH_GAME_ACTOR_MOTION_R206_BODY_H
#include "game_actor_motion_call.h"
#include "game_actor_motion_r702_native.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r803_em2c_take19.h"
#include "game_actor_motion_r701_walk.h"
#include <string.h>
static inline uint32_t gh_r206_body_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* 442A60 dispatches on the exchanged dependency. Each of these
 * choices is a pair of adjacent MOT/SEQ records. */
static inline unsigned gh_jump_body_row(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  /*442A60[24D-205] ->25904C is the same1350/1358 choice as21A.
   *R701's MD1 exchange must keep its canonical EM1D/native source. */
  if (gh_r600_reinforcement_binding(b)) {
    const unsigned dep = gh_r702_word(b->model->root.bytes + 0x564);
    return dep == 0x201 ? 0x5f8u : dep == 0x22c ? 0x1350u : 0u;
  }
  if (b->work->room == 0x803)
    return gh_r803_native_take19_binding(b)&&gh_r702_word(b->model->root.bytes+0x564)==0x244?0x5f8:0;
  if (b->work->room == 0x701)
    return gh_r701_take19_owner(b) && e->request.dependency_kind == 0x225 &&
                   gh_r702_word(b->model->root.bytes + 0x564) == 0x24d
               ? 0x1350
               : 0;
  if (b->work->room == 0x206)
    return gh_enemy_is_cem00_placement(&e->request, 0x206) && e->request.object_kind == 0x20c &&
                   e->request.dependency_kind == 0x21a && e->initialize.model.occurrence == 3
               ? 0x1350
               : 0;
  if (b->work->room != 0x607 || !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) ||
      e->request.object_kind != 0x242 || b->model->root.size < 0x1944 || !b->model->root.bytes)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned exchange = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &exchange, &dep);
  if (gh_r206_body_word(p + 0x564) != dep ||
      (uint16_t)gh_r206_body_word(p + 0x640) != e->request.entry_number ||
      gh_r206_body_word(p + 0x164c) != e->request.dependency_flags || p[0x1650] != e->request.appearance)
    return 0;
  switch (dep) {
  case 0x206:
    return 0x1778;
  case 0x21a:
  case 0x22c:
  case 0x24d:
    return 0x1350;
  case 0x242:
  case 0x243:
  case 0x201:
  case 0x228:
    return 0x5f8;
  default:
    return 0;
  }
}
static inline int gh_r206_body_binding(const gh_actor_motion_bindings *b)
{
  const unsigned base=gh_jump_body_row(b);
  if (!base)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return b->model == &e->initialize.model.model && gh_enemy_entry_model_has_registered_resource(b->model) &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent && p &&
         b->model->root.size >= 0x1944 && e->object.view.bytes == p && b->work == e->b.work &&
         gh_r206_body_word(p + 0x214) == 0x4479c8 &&
         (gh_r206_body_word(p + 0x2fc) >> 16) == e->request.object_kind &&
         (b->work->room == 0x600 || b->work->room == 0x607 || b->work->room == 0x701 || b->work->room == 0x803 ||
          gh_r206_body_word(p + 0x564) == 0x21a) &&
         (uint16_t)gh_r206_body_word(p + 0x54a) > 0 &&
         gh_r206_body_word(p + 0x17b4) == ((b->work->room == 0x701 || b->work->room == 0x803) ? 10u : 1u) &&
         gh_r206_body_word(p + 0x17ac) ==
             (uint16_t)gh_r206_body_word(p + 0x54a) +
                 ((b->work->room == 0x701 || b->work->room == 0x803) ? 10u : 1u) &&
         e->resource.file_extent_known && e->resource.file_extent >= base + 16 &&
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
  const unsigned base=gh_jump_body_row(&m->b);
  for (unsigned row=base;row<=base+8;row+=8)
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
  const unsigned base=gh_jump_body_row(b);
  for (unsigned row=base;row<=base+8;row+=8)
    if (motion == gh_r206_body_word(b->resource + row) && seq == gh_r206_body_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
