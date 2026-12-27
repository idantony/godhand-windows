#ifndef GH_GAME_ACTOR_MOTION_R302_SIGNAL8F_H
#define GH_GAME_ACTOR_MOTION_R302_SIGNAL8F_H
#include "game_actor_motion_r302_square.h"
/* R302 AT0 changes this registered EM52's action to8F. Keep the
 * issued own DAT/MD0 identity independently of a later SEQ/AI phase. */
static inline int gh_r302_signal8f_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || m->work != b->work ||
      !gh_enemy252_is_r302_entry(&e->request, b->work->room) || m != &e->initialize.model.model ||
      m->native_identity != m || !m->ready || !m->parts_ready || m->part_count != 39 || !m->root.bytes ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x252 ||
      !e->resource.file_extent_known || e->resource.file_extent != 3859904u ||
      e->resource.size < e->resource.file_extent || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r302_square_word(p + 0x1644) == e->request.flags && gh_r302_square_word(p + 0x1648) == 0x252 &&
         !gh_r302_square_word(p + 0x164c) && gh_r302_square_word(p + 0x564) == 0x252 &&
         gh_r302_square_half(p + 0x2fe) == 0x252 && !gh_r302_square_half(p + 0x640) && !p[0x1650] &&
         !p[0x1651] && !p[0x17c3];
}
static inline unsigned gh_r302_signal8f_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_signal8f_resource(&m->b) || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {0x2504, 0x24ec}, frames[] = {86, 101};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_r302_square_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r302_square_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r302_signal8f_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r302_signal8f_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) != 0x8f00 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned row = p[0x2f6] < 2 ? 0x2504 : 0x24ec;
  return mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4);
}
/* Original393640 has a single literal frame-zero AA04 attachment. */
static inline const uint8_t *gh_r302_signal8f_effect_record(const gh_actor_motion *m)
{
  if (gh_r302_signal8f_row(m) != 0x2504)
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (gh_r302_square_word(p + 0x2f4) != 0x18f00u || seq > n || n - seq < 0x70)
    return NULL;
  const uint8_t *s = r + seq;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xaa, 4, 0xff, 7, 0};
  if (memcmp(s, "SEQ\0", 4) || s[0x1c] != 1 || gh_r302_square_half(s + 0x14) != 0x64 ||
      gh_r302_square_half(s + 0x16) != 1 || memcmp(s + 0x64, literal, 12) || m->sequence_stage ||
      !m->sequence_effect_gate || !(p[0x410] & 0x80) || gh_r302_square_half(p + 0x3ae) != 1 ||
      memcmp(p + 0x41c, &m->sequence_time, 4) ||
      !(m->sequence_time >= 0 && m->sequence_time < m->sequence_window))
    return NULL;
  return s + 0x64;
}
#endif
