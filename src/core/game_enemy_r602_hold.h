#ifndef GH_GAME_ENEMY_R602_HOLD_H
#define GH_GAME_ENEMY_R602_HOLD_H
#include "game_actor_motion_r602_em64_grab.h"
static inline int gh_r602_em64_hold_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  return e && work && e->b.work == work && e->published && e->handle && m->motion_owner &&
         m->motion_owner->b.model == m && gh_r602_em64_attack_resource(&m->motion_owner->b) &&
         e->object.view.bytes == m->root.bytes && e->object.view.size >= 0x1944 &&
         e->resource.file_extent_known && e->resource.file_extent <= e->resource.size;
}
/* 23A300 slots2C/2D lend player rows33DC/33E4, not enemy33CC. */
static inline int gh_r602_em64_player1d_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!b || !b->model || !b->model->root.bytes || b->model->root.size < 0x1660 ||
      !b->borrowed_resource_owner || !b->borrowed_resource_entry || !b->borrowed_resource_pools ||
      !b->borrowed_resource_handle || start || blend || flags)
    return 0;
  const gh_enemy_entry *e = b->borrowed_resource_entry;
  const uint8_t *p = b->model->root.bytes;
  void *registered = NULL;
  const unsigned row = p[0x2f5] == 0x1e ? 0x33e4u : 0x33dcu;
  return p[0x2f4] == 1 && (p[0x2f5] == 0x1d || p[0x2f5] == 0x1e) &&
         p[0x2f6] <= 1 && !p[0x2f7] && !b->borrowed_resource_snapshot_known &&
         gh_r602_em64_hold_lender(e, b->work) && e->b.pools == b->borrowed_resource_pools &&
         e->handle == b->borrowed_resource_handle &&
         b->borrowed_resource_owner == &e->initialize.model.model &&
         !gh_room_object_lookup(e->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &registered) &&
         registered == &e->object && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.size && e->resource.file_extent >= row + 8 &&
         mot == gh_late_take_word(b->resource + row) &&
         seq == gh_late_take_word(b->resource + row + 4);
}
/*238C50 owns33CC144f/33D471f. The pure row also authenticates the
 *last sampled C1 after its selector has already changed to6C. */
static inline unsigned gh_r602_em64_hold_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[2] = {0x33cc, 0x33d4}, frames[2] = {144, 71};
  for (unsigned i = 0; i < 2; ++i)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_late_take_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_late_take_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r602_em64_hold_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r602_em64_attack_resource(b) || start || blend || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_late_take_half(p + 0x2f4) != 0x5d00 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned row = p[0x2f6] < 2 ? 0x33cc : 0x33d4;
  return mot == gh_late_take_word(b->resource + row) && seq == gh_late_take_word(b->resource + row + 4);
}
static inline unsigned gh_r602_em64_player1d_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !m->motion.frames ||
      (m->b.model && m->b.model->root.bytes && m->b.model->root.bytes[0x2f5] == 0x1d && m->motion.frames != 144) ||
      !gh_r602_em64_player1d_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                        m->blend_frames, m->flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return c->complete && c->release_previous && c->model == m->b.model && c->work == m->b.work &&
                 c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
                 c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
                 !c->start_frame_bits && !c->blend_frames && !c->flags
             ? (m->b.model->root.bytes[0x2f5] == 0x1e ? 0x33e4u : 0x33dcu)
             : 0;
}
/* Exact one-row authored FX and current parsed queue; no packed-state
 *phase surrogate, and no synthetic row or copied pending record. */
static inline const uint8_t *gh_r602_em64_hold_effect_record(const gh_actor_motion *m)
{
  unsigned row = gh_r602_em64_hold_row(m);
  if (!row)
    row = gh_r602_em64_player1d_row(m);
  if (row == 0x33e4)
    return NULL;
  if (!row)
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *data = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80u) ||
      gh_late_take_half(p + 0x3ae) != 1 || at > n || n - at < 32 || memcmp(data + at, "SEQ\0", 4) ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
      memcmp(p + 0x41c, &m->sequence_time, 4))
    return NULL;
  const uint8_t *seq = data + at;
  const unsigned off = gh_late_take_half(seq + 0x14);
  if (seq[0x1c] != 1 || gh_late_take_half(seq + 0x16) != 1 || off < 32 || off > n - at || n - at - off < 12)
    return NULL;
  uint8_t expected[12] = {0, 0, 0, 0, 10, 0, 0, 0xbc, 0x1b, 255, 7, 0};
  if (row == 0x33d4) {
    memset(expected, 255, 4);
    expected[4] = 17;
    expected[8] = 1;
    expected[9] = 25;
    expected[10] = 1;
  }
  if (row == 0x33dc) {
    expected[4] = 0;
    expected[8] = 0x65;
  }
  const uint8_t *r = seq + off;
  if (memcmp(r, expected, 12) || gh_late_take_half(p + 0x3b0) != gh_late_take_half(r + 7) ||
      gh_late_take_word(p + 0x3b4) != gh_late_take_word(r) ||
      gh_late_take_half(p + 0x3b8) != gh_late_take_half(r + 9) || m->sequence_time < expected[4] ||
      m->sequence_time >= expected[4] + m->sequence_window)
    return NULL;
  return r;
}
#endif
