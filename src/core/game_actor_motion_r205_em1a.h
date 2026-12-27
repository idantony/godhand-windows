#ifndef GH_GAME_ACTOR_MOTION_R205_EM1A_H
#define GH_GAME_ACTOR_MOTION_R205_EM1A_H
#include "game_actor_motion_r200_em1a_group.h"
/* R205 EMS2/3/4/8/9: physicalEM01, native21A, MD occurrence3.
 * Original SetEm clears only the deferred80000000 before8/9 enter. */
static inline int gh_r205_em1a_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x205 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || m->pools != e->b.pools ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || !m->parts_ready ||
      m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205) || e->request.object_kind != 0x201 ||
      e->request.dependency_kind != 0x21a || e->request.dependency_flags ||
      e->initialize.model.occurrence != 3 || e->resource.kind != 0x201 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5101120u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned stamp = e->request.entry_number;
  return (stamp == 2 || stamp == 3 || stamp == 4 || stamp == 8 || stamp == 9) &&
         gh_r200_1a_word(p + 0x214) == 0x4479c8 && e->object.view.original_vtable214 == 0x4479c8 &&
         gh_r200_1a_half(p + 0x2fe) == 0x201 && gh_r200_1a_word(p + 0x564) == 0x21a &&
         gh_r200_1a_half(p + 0x640) == stamp && p[0x1651] == stamp && p[0x1650] == e->request.appearance &&
         gh_r200_1a_word(p + 0x1644) == e->request.flags && gh_r200_1a_word(p + 0x1648) == 0x21a &&
         !gh_r200_1a_word(p + 0x164c) && p[0x17c3] <= 1 && !gh_r200_1a_word(p + 0x6ec) &&
         !gh_r200_1a_word(p + 0x6f0);
}
static inline int gh_r205_em1a_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq, unsigned row)
{
  return mot == gh_r200_1a_word(b->resource + row) && seq == gh_r200_1a_word(b->resource + row + 4);
}
static inline int gh_r205_em1a_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r205_em1a_resource(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r200_1a_half(p + 0x2f4), phase = p[0x2f6], variant = p[0x2f7];
  unsigned lo = 0, hi = 0;
  if (!state && phase <= 3 && !variant && blend == 10)
    lo = hi = phase >= 2 ? 0x10b0 : 0x10a8;
  else if (state == 0x300 && phase <= 3 && !variant && blend == 10)
    lo = hi = 0x10a8;
  else if (phase <= 1) {
    if (state == 0x500 && !variant && blend == 10)
      lo = hi = 0x10b0;
    else if (state == 0x600 && !variant && blend == 10)
      lo = hi = 0x10c0;
    else if (state == 0x700 && variant <= 1 && blend == 10)
      lo = hi = 0x10b8;
    else if (state == 0x800 && variant <= 1 && blend == 5) {
      lo = 0x10cc;
      hi = 0x10d4;
    } else if (state == 0x900 && variant <= 2 && blend == 10) {
      const unsigned side = variant ^ p[0x17c3];
      lo = variant == 2 ? 0x10e4 : side ? 0x10ec : 0x10e4;
      hi = variant == 2 ? 0x10ec : lo;
    } else if ((state == 0x6b00 || state == 0x6c00) && !variant && blend == 10) {
      lo = 0x13e8;
      hi = 0x13f0;
    }
  }
  return lo && (gh_r205_em1a_pair(b, mot, seq, lo) || gh_r205_em1a_pair(b, mot, seq, hi));
}
/* Issued own C1, independent of the next selector and current HP. */
static inline unsigned gh_r205_em1a_motion_row(const gh_actor_motion *m)
{
  if (!m || !gh_r205_em1a_resource(&m->b) || m->b.model->motion_owner != m || !m->bound || !m->complete ||
      !m->sequence_valid || m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      m->start_frame_bits || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t rows[] = {0x10a8, 0x10b0, 0x10b8, 0x10c0, 0x10cc, 0x10d4,
                                  0x10e4, 0x10ec, 0x13e8, 0x13f0, 0x1418};
  static const uint8_t frames[] = {121, 61, 65, 36, 16, 16, 26, 26, 91, 78, 78};
  for (unsigned i = 0; i < 11; i++) {
    const unsigned row = rows[i];
    const int blend = row == 0x1418
                          ? (m->blend_frames == 0 && m->b.model->enemy_entry->request.entry_number == 4 &&
                             m->b.model->enemy_entry->request.appearance == 4)
                      : row == 0x10a8                    ? (m->blend_frames == 0 || m->blend_frames == 10)
                      : (row == 0x10cc || row == 0x10d4) ? m->blend_frames == 5
                                                         : m->blend_frames == 10;
    if (blend && m->motion.frames == frames[i] &&
        gh_r205_em1a_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return row;
  }
  return 0;
}
#endif
