#ifndef GH_R301_EM0C_JUMP_H
#define GH_R301_EM0C_JUMP_H
#include "game_actor_motion_r702_native.h"
/* REL11C8's two actual appearance6 EM70/MD2 entrants.  This is a
 * resource identity, independent of HP and the later sound lifetime. */
static inline int gh_r301_em0c_jump_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x301 || !b->model->enemy_entry ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_request *r = &e->request;
  const uint8_t *p = b->model->root.bytes;
  if (!p || b->model->root.size < 0x1978 || !b->resource || b->model != &e->initialize.model.model ||
      e->b.work != b->work || b->model->work != b->work || !e->published || r->object_kind != 0x270 ||
      r->dependency_kind != 0x20c || r->appearance != 6 || r->flags != 0x50100000u || r->dependency_flags ||
      (r->entry_number != 5 && r->entry_number != 6) || e->initialize.model.occurrence != 2 ||
      b->model->part_count != 33 || e->resource.kind != 0x270 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5085312u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  return b->model->root.bytes == e->object.view.bytes && gh_r702_word(p + 0x564) == 0x20c &&
         gh_r702_word(p + 0x1648) == 0x20c && !gh_r702_word(p + 0x164c) &&
         (gh_r702_word(p + 0x2fc) >> 16) == 0x270 &&
         (gh_r702_word(p + 0x640) & 65535u) == r->entry_number && p[0x1650] == 6 &&
         (gh_r702_word(p + 0x1644) == r->flags ||
          gh_r702_word(p + 0x1644) == gh_enemy_cleared_placement_flags(r->flags));
}
/* 43C240/43C420[20C-202] select D60/D68, each raw t1=0. */
static inline unsigned gh_r301_em0c_jump_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      m->b.model->root.bytes[0x17c3] > 1)
    return 0;
  for (unsigned row = 0xd60; row <= 0xd68; row += 8)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) &&
        m->motion.frames == (row == 0xd60 ? 40u : 19u))
      return row;
  return 0;
}
static inline int gh_r301_em0c_jump_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x7500 && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && gh_r702_pair(b, mot, seq, p[0x2f6] >= 2 ? 0xd68 : 0xd60);
}
/*4352E0[20C-202] ->213218; 435940/435B40[20C-200]
 * ->2143D8/214584. These are separate authored creep/turn calls. */
static inline unsigned gh_r301_em0c_creep_turn_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || m->b.model->root.bytes[0x17c3] > 1)
    return 0;
  if (m->blend_frames == 10 && m->motion.frames == 49 &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1eb4))
    return 0x1eb4;
  for (unsigned row = 0x85c; row <= 0x864; row += 8)
    if (m->blend_frames == 5 && m->motion.frames == 31 &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return row;
  return 0;
}
static inline int gh_r301_em0c_creep_turn_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
  if (p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  if (mode == 0x500)
    return !p[0x2f7] && blend == 10 && gh_r702_pair(b, mot, seq, 0x1eb4);
  return mode == 0x800 && blend == 5 &&
         (gh_r702_pair(b, mot, seq, 0x864) || gh_r702_pair(b, mot, seq, 0x85c));
}
/*435500[20C-202]->213830: the registered EM70 MD2 approach. */
static inline unsigned gh_r301_em0c_walk_row(const gh_actor_motion *m)
{
  return m && gh_r301_em0c_jump_resource(&m->b) &&
                 gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
                 m->blend_frames == 10 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
                 m->b.model->root.bytes[0x17c3] <= 1 && m->motion.frames == 28 &&
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ec4)
             ? 0x1ec4
             : 0;
}
static inline int gh_r301_em0c_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x600 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && gh_r702_pair(b, mot, seq, 0x1ec4);
}
/*435D60[20C-202]->21496C: variant0=1ED0, variant1=1ED8,
 *each35frames; variant2 alone draws parity, then mirror swaps side.*/
static inline unsigned gh_r301_em0c_step_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.frames != 35 || m->blend_frames != 10 ||
      m->start_frame_bits || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ed0)   ? 0x1ed0
         : gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ed8) ? 0x1ed8
                                                                             : 0;
}
static inline int gh_r301_em0c_step_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] &&
         (gh_r702_pair(b, mot, seq, 0x1ed0) || gh_r702_pair(b, mot, seq, 0x1ed8));
}
/* 43AC50/43AEE0[20C-202] ->23BDD8/23CC38: one MT low bit
 * selects the same 1F98/1FA0 pairs for both native wait states. */
static inline unsigned gh_r301_em0c_wait_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 10 ||
      m->b.model->root.bytes[0x17c3] > 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return m->motion.frames == 71 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1f98)
             ? 0x1f98
         : m->motion.frames == 79 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1fa0)
             ? 0x1fa0
             : 0;
}
static inline int gh_r301_em0c_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
  return (mode == 0x6b00 || mode == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] &&
         (gh_r702_pair(b, mot, seq, 0x1f98) || gh_r702_pair(b, mot, seq, 0x1fa0));
}
#endif
