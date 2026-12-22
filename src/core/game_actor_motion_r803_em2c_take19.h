#ifndef GH_R803_EM2C_TAKE19_H
#define GH_R803_EM2C_TAKE19_H
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_mixed_app35.h"
/* Original EM44 directory model[2] is authored21A, exchanged to22C.
 * +1648/+164C preserve the request21A/1; only +564 publishes22C.
 * Keep the registered resource and the issued native C1 authoritative. */
static inline int gh_r803_em2c_take19_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x803 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 || e->initialize.model.occurrence != 2 || e->resource.kind != 0x244 ||
      !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x22c) ||
      !gh_enemy_entry_model_has_registered_resource(m) || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *a = m->root.bytes;
  return (gh_r702_word(a + 0x2fc) >> 16) == 0x244 && gh_r702_word(a + 0x564) == 0x22c &&
         gh_r702_word(a + 0x1644) == e->request.flags &&
         gh_r702_word(a + 0x1648) == e->request.dependency_kind &&
         gh_r702_word(a + 0x164c) == e->request.dependency_flags && a[0x1650] == 35 && a[0x1651] == e->request.entry_number &&
         a[0x640] == e->request.entry_number && !a[0x641];
}
/* EM44 MD0 and its exchanged MD2 share the actual native source owner;
 * their reaction/death row families remain selected by runtime dependency. */
static inline int gh_r803_native_take19_binding(const gh_actor_motion_bindings *b)
{
  if (gh_r803_em2c_take19_binding(b))
    return 1;
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x803 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 39 || e->initialize.model.occurrence || e->resource.kind != 0x244 ||
      !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x244) ||
      !gh_enemy_entry_model_has_registered_resource(m) || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *a = m->root.bytes;
  return (gh_r702_word(a + 0x2fc) >> 16) == 0x244 && gh_r702_word(a + 0x564) == 0x244 &&
         gh_r702_word(a + 0x1644) == e->request.flags &&
         gh_r702_word(a + 0x1648) == e->request.dependency_kind &&
         gh_r702_word(a + 0x164c) == e->request.dependency_flags && a[0x1650] == 35 &&
         a[0x1651] == e->request.entry_number && a[0x640] == e->request.entry_number && !a[0x641];
}
static inline int gh_r803_em2c_take19_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r803_native_take19_binding(&m->b) || m->start_frame_bits)
    return 0;
  /*24E020 replaced the interrupted attack with the authenticated front
   *1248/1250 C1. A later native Take19 sees that real source, including
   *the original20A2F8 cooldown return before a fresh damage debit. */
  if (gh_r803_em2c_take19_binding(&m->b) && m->blend_frames == 2 && m->flags == 2 &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1248) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1250)))
    return !incoming || (incoming == m->b.model->root.bytes && gh_r702_word(incoming + 0x2f4) == 0x10101u &&
                         incoming[0x17c3] == 1);
  /* A chase can return through 2705D8 after this frame's C1.
   * 20A178 still sees the same 213EA8 pair in the idle handoff. */
  if (incoming && incoming == m->b.model->root.bytes && !gh_r702_word(incoming + 0x2f4) &&
      gh_r702_word(incoming + 0x564) == 0x22c && m->blend_frames == 10 && m->flags == 2 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset,
                   (unsigned)gh_enemy_chase_motion_row_00213ea8(0x22c)))
    return 1;
  /* The partner can still be on its mirrored idle when 211C08
   * publishes the next locomotion state. 213EA8 has not bound 10B8. */
  if (incoming && incoming == m->b.model->root.bytes && gh_r803_em2c_take19_binding(&m->b) &&
      gh_r702_word(incoming + 0x2f4) == 0x700u && incoming[0x17c3] == 1 && m->blend_frames == 10 &&
      m->flags == 2 && gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10a8))
    return 1;
  /* EM44's arrival can be interrupted before locomotion binds.
   * Keep the non-releasing entry C1 after the damage state is published. */
  if (m->blend_frames == 3 && !m->flags && gh_r702_word(m->b.model->root.bytes + 0x564) == 0x244 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x36f8) &&
      gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 0, 0))
    return !incoming || (incoming == m->b.model->root.bytes &&
                         gh_mixed_app35_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 3, 0));
  if (incoming)
    return incoming == m->b.model->root.bytes &&
           gh_mixed_803_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, m->blend_frames,
                                   m->flags);
  if (gh_r702_word(m->b.model->root.bytes + 0x564) == 0x244) {
    static const unsigned md0[] = {0x35cc, 0x35d4, 0x35e4, 0xdc, 0xe4, 0x3684, 0x366c, 0x365c};
    for (unsigned i = 0; i < sizeof(md0) / sizeof(*md0); ++i) {
      unsigned r = md0[i];
      if (m->blend_frames != (r == 0xdc || r == 0xe4 ? 5u : 10u))
        continue;
      if (m->motion.offset == gh_r702_word(m->b.resource + r) &&
          (m->sequence_offset == gh_r702_word(m->b.resource + r + 4) ||
           ((r == 0x3684 || r == 0x366c || r == 0x365c) &&
            m->sequence_offset == gh_r702_word(m->b.resource + r + 8))))
        return 1;
    }
    return 0;
  }
  static const unsigned rows[] = {0x10a8, 0x10b0, 0x10b8, 0x10c0, 0x10cc, 0x10d4, 0x10e4, 0x10ec,
                                  0x1134, 0x114c, 0x1158, 0x1164, 0x13e8, 0x13f0, 0x1460, 0x1494};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i) {
    unsigned row = rows[i];
    if (m->blend_frames != (row == 0x10cc || row == 0x10d4 ? 5u : 10u))
      continue;
    if (m->motion.offset == gh_r702_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + row + 4) ||
         ((row == 0x1134 || row == 0x114c || row == 0x1158 || row == 0x1164 || row == 0x1460 ||
           row == 0x1494) &&
          m->sequence_offset == gh_r702_word(m->b.resource + row + 8))))
      return 1;
  }
  return 0;
}
#endif
