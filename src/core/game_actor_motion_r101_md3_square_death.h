#ifndef GH_R101_MD3_SQUARE_DEATH_H
#define GH_R101_MD3_SQUARE_DEATH_H
#include "game_enemy_actor.h"
#include "game_enemy_row2.h"
#include "game_enemy_request.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_arena_boss.h"
#include <string.h>
#include <math.h>
static inline uint32_t gh_r101_md3_dead_w(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r101_md3_dead_h(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* Persistent original paid fields replace the already-consumed Take packet. */
static inline int gh_r101_md3_square_death_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work || b->work->room != 0x101 ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || b->resource_bytes != 4681920u ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_actor_model *m = b->model;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *a = m->root.bytes;
  return a && m->root.size >= 0x1978 && m == &e->initialize.model.model && e->object.view.bytes == a &&
         e->b.work == b->work && m->work == b->work && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && e->request.object_kind == 0x202 &&
         e->request.dependency_kind == 0x20f && !e->request.dependency_flags && !e->request.flags &&
         e->request.appearance == 6 && gh_enemy202_is_room_supported_profile(&e->request, 0x101) &&
         e->initialize.model.occurrence == 3 && gh_r101_md3_dead_h(a + 0x2fe) == 0x202 &&
         gh_r101_md3_dead_w(a + 0x564) == 0x20f && a[0x1650] == 6 &&
         gh_r101_md3_dead_h(a + 0x640) == e->request.entry_number && a[0x17c3] <= 1 &&
         !gh_r101_md3_dead_h(a + 0x54a) && gh_r101_md3_dead_w(a + 0x17b4) == 3 &&
         gh_r101_md3_dead_w(a + 0x17ac) > 0 && gh_r101_md3_dead_w(a + 0x17ac) <= 3 &&
         gh_r101_md3_dead_w(a + 0x17ac) <= gh_r101_md3_dead_h(a + 0x548) &&
         !gh_r101_md3_dead_w(a + 0x6ec) &&
         /*2685D0's common tail marks ambient ownership with100 after
   * the first standing-death frame.25FE30 has already cleared200.
   * Keep that native flag only on the paid dead body, not live actions. */
         (!(gh_r101_md3_dead_w(a + 0x16d0) & 0x100u) ||
          (a[0x2f4] == 2 && (a[0x2f5] == 0 || a[0x2f5] == 2) && !a[0x2f7])) &&
         ((gh_r101_md3_dead_w(a + 0x16d0) & ~0x700u) == 0x24200002u ||
          (a[0x2f4] == 2 && (gh_r101_md3_dead_w(a + 0x16d0) & ~0x700u) == 0x24000002u)) &&
         (gh_r101_md3_dead_w(a + 0x16d4) & ~0x01000403u) == 0x08000000u;
}
/* 443AC0 sends EM70..74 to 25EABC. Like EM0F the original
 * reads F0C or F14, with the sequence stored in the following word. */
static inline int gh_em70_paid_death(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || e->b.work != b->work || (b->work->room != 0x301 && b->work->room != 0x603) ||
      e->request.entry_number > 4 || e->request.object_kind != 0x270 || e->request.flags ||
      e->request.appearance || !gh_enemy_entry_model_has_registered_resource(m) ||
      m != &e->initialize.model.model || !e->resource.file_extent_known ||
      e->resource.file_extent != 5085312u || e->resource.kind != 0x270 ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_handle ||
      b->borrowed_resource_pools || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 37)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned dep = gh_r101_md3_dead_w(p + 0x564), hp = gh_r101_md3_dead_w(p + 0x17ac);
  const unsigned power = gh_r101_md3_dead_w(p + 0x17b4);
  return gh_enemy_mixed_matches_runtime(&e->request, b->work->room, dep) && dep >= 0x270 && dep <= 0x274 &&
         e->initialize.model.occurrence == (dep == 0x274) &&
         gh_r101_md3_dead_h(p + 0x640) == e->request.entry_number &&
         gh_r101_md3_dead_w(p + 0x1648) == e->request.dependency_kind &&
         gh_r101_md3_dead_w(p + 0x164c) == e->request.dependency_flags && !gh_r101_md3_dead_w(p + 0x1644) &&
         gh_r101_md3_dead_h(p + 0x2fe) == 0x270 && p[0x2f4] == 2 && p[0x2f5] <= 2 && !p[0x2f7] &&
         p[0x17c3] <= 1 && !gh_r101_md3_dead_h(p + 0x54a) && hp && hp <= power &&
         hp <= gh_r101_md3_dead_h(p + 0x548) &&
         (power == 3 || power == 4 || power == 6 || power == 8 || power == 12);
}
static inline unsigned gh_r101_md3_square_death_row(const gh_actor_motion *m)
{
  if (!m || (!gh_r101_md3_square_death_resource(&m->b)&&!gh_em70_paid_death(&m->b)) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 5 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  /* Native EM70 0102 follows443CA0->25EFFC, not standing25EABC.
   * Keep the own knockdown C1 through the subsequent0202 fade. */
  if (m->b.work && m->b.work->room == 0x301 && gh_em70_paid_death(&m->b) &&
      (m->b.model->root.bytes[0x2f5] == 1 || m->b.model->root.bytes[0x2f5] == 2))
    for (unsigned row = 0xf64; row <= 0xf6c; row += 8)
      if (m->motion.offset == gh_r101_md3_dead_w(m->b.resource + row) &&
          m->sequence_offset == gh_r101_md3_dead_w(m->b.resource + row + 4) &&
          m->motion.frames == (row == 0xf64 ? 47u : 48u))
        return row;
  for (unsigned row = 0xf0c; row <= 0xf14; row += 8)
    if (m->motion.offset == gh_r101_md3_dead_w(m->b.resource + row) &&
        m->sequence_offset == gh_r101_md3_dead_w(m->b.resource + row + 4) &&
        m->motion.frames == (row == 0xf0c ? 47u : 41u))
      return row;
  return 0;
}
static inline int gh_r101_md3_square_death_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                      size_t sequence, uint32_t start, unsigned blend,
                                                      uint16_t flags)
{
  if (start || blend != 5 || (!gh_r101_md3_square_death_resource(b)&&!gh_em70_paid_death(b)) ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  if (b->work && b->work->room == 0x301 && gh_em70_paid_death(b) &&
      (b->model->root.bytes[0x2f5] == 1 || b->model->root.bytes[0x2f5] == 2))
    for (unsigned row = 0xf64; row <= 0xf6c; row += 8)
      if (motion == gh_r101_md3_dead_w(b->resource + row) &&
          sequence == gh_r101_md3_dead_w(b->resource + row + 4))
        return 1;
  for (unsigned row = 0xf0c; row <= 0xf14; row += 8)
    if (motion == gh_r101_md3_dead_w(b->resource + row) &&
        sequence == gh_r101_md3_dead_w(b->resource + row + 4))
      return 1;
  return 0;
}
static inline int gh_r101_md3_square_death_predecessor(const gh_actor_motion *m)
{
  if (!m || !gh_r101_md3_square_death_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  const uint8_t *a = m->b.model->root.bytes;
  uint16_t count, flags;
  const uint8_t *track = gh_twin_sample_intervals(m, a, 1, &count, &flags);
  if (!track || (flags & 0x12cu) || !isfinite(m->sequence_window) || m->sequence_window < 0 ||
      gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) != flags)
    return 0;
  static const unsigned rows[][4] = {
      {0xf94, 93, 0, 10}, {0xd10, 53, 0, 10}, {0xd18, 29, 0, 10}, {0xd20, 27, 0, 10}, {0xdb0, 85, 6, 10},
      {0xdc4, 76, 2, 3},  {0xdd0, 34, 2, 3},  {0xde4, 25, 0, 3},  {0xdec, 33, 0, 3},  {0xd28, 43, 0, 5},
      {0xd30, 45, 0, 5},  {0xd40, 15, 0, 5},  {0xd48, 15, 0, 5},  {0x1034, 27, 0, 5}, {0x103c, 28, 1, 3},
      {0x1044, 22, 0, 3}, {0x104c, 36, 1, 3}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (m->motion.offset == gh_r101_md3_dead_w(m->b.resource + rows[i][0]) &&
        m->sequence_offset == gh_r101_md3_dead_w(m->b.resource + rows[i][0] + 4) &&
        m->motion.frames == rows[i][1] && count == rows[i][2] && m->blend_frames == rows[i][3])
      return 1;
  return 0;
}
#endif
