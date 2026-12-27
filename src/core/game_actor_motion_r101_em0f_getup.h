#ifndef GH_ACTOR_MOTION_R101_EM0F_GETUP_H
#define GH_ACTOR_MOTION_R101_EM0F_GETUP_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r101_getup_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* Pure authored R101 D68 MD3 owner. Later particle retirement keeps the
 * registered resource/handle certificate without consulting new HP or AI. */
static inline int gh_r101_em0f_getup_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x101 || !b->resource ||
      b->resource_bytes != 4681920u || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_snapshot_known || !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e && p && b->model->root.size >= 0x1944 && b->model->native_identity == b->model &&
         b->model->work == b->work && e->b.work == b->work && e->object.view.bytes == p &&
         e->initialize.model.occurrence == 3 && e->resource.file_extent_known &&
         e->resource.file_extent == b->resource_bytes && e->resource.bytes == b->resource &&
         e->request.object_kind == 0x202 && e->request.dependency_kind == 0x20f &&
         e->request.appearance == 6 && gh_enemy202_is_room_supported_profile(&e->request, 0x101) &&
         gh_enemy202_is_r101_em0f_stamp(e->request.entry_number) && p[0x1651] == e->request.entry_number &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == 6 &&
         gh_r101_getup_word(p + 0x564) == 0x20f && gh_r101_getup_word(p + 0x214) == 0x4479c8;
}
static inline int gh_r101_em0f_getup_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r101_em0f_getup_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  uint16_t state, hp;
  memcpy(&state, p + 0x2f4, 2);
  memcpy(&hp, p + 0x54a, 2);
  if (state != 0x0d01 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3] || !hp ||
      hp >= 0x8000)
    return 0;
  /*442430[20F-202] ->257C8C. Bit200 selects F34; otherwise F3C.*/
  const unsigned row = (p[0x2f6] || ((gh_r101_getup_word(p + 0x3ac) & 0x200u) != 0)) ? 0xf34 : 0xf3c;
  if (mot == gh_r101_getup_word(b->resource + row) && seq == gh_r101_getup_word(b->resource + row + 4))
    return 1;
  return p[0x2f6] && mot == gh_r101_getup_word(b->resource + 0xf3c) &&
         seq == gh_r101_getup_word(b->resource + 0xf40);
}
/* Issued C1, independent of a later selector/interval bit200 change. */
static inline unsigned gh_r101_em0f_getup_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r101_em0f_getup_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 10 || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned row = 0xf34; row <= 0xf3c; row += 8)
    if (m->motion.offset == gh_r101_getup_word(m->b.resource + row) &&
        m->sequence_offset == gh_r101_getup_word(m->b.resource + row + 4) &&
        m->motion.frames == (row == 0xf34 ? 46u : 33u))
      return row;
  return 0;
}
#endif
