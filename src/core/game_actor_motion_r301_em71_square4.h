#ifndef GH_R301_EM71_SQUARE4_H
#define GH_R301_EM71_SQUARE4_H
#include <math.h>
#include "game_actor_motion_r603_attack.h"
#include "game_actor_sequence.h"
/* Original20BE48 Give07/SEQ40: live variant4; no lethal-team shortcut. */
static inline int gh_r301_em71_square4_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !gh_r603_attack_owner(b) || b->work->room != 0x301)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] + 256u * p[0x54b];
  return e->request.entry_number == 2 && e->request.object_kind == 0x270 && !e->request.flags &&
         !e->request.appearance && gh_r607_light_word(p + 0x564) == 0x271 &&
         (p[0x640] + 256u * p[0x641]) == 2 && p[0x1651] == 2 &&
         (gh_r607_light_word(p + 0x2f4) & 0xff00ffffu) == 0x04000801u && p[0x2f6] <= 3 && p[0x17c3] <= 1 &&
         hp && hp < 0x8000 && hp <= (unsigned)(p[0x548] + 256u * p[0x549]) &&
         gh_r607_light_word(p + 0x17b4) == 3 && gh_r607_light_word(p + 0x17ac) == hp + 3u &&
         !gh_r607_light_word(p + 0x6ec) && !gh_r607_light_word(p + 0x6f0) &&
         !gh_r607_light_word(p + 0x700) && !gh_r607_light_word(p + 0x704);
}
static inline int gh_r301_em71_square4_predecessor(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em71_square4_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->root.bytes[0x2f6] || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->motion.offset != gh_r607_light_word(m->b.resource + 0xdb0) ||
      m->sequence_offset != gh_r607_light_word(m->b.resource + 0xdb4) || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window < 0 ||
      memcmp(m->b.model->root.bytes + 0x41c, &m->sequence_time, 4))
    return 0;
  if (m->sequence_offset > m->b.resource_bytes || m->b.resource_bytes - m->sequence_offset < 28)
    return 0;
  const size_t available = m->b.resource_bytes - m->sequence_offset;
  const uint8_t *s = m->b.resource + m->sequence_offset;
  const unsigned table = s[16] + 256u * s[17], count = s[18] + 256u * s[19];
  return count == 6 && table <= available && available - table >= count * 8u && !memcmp(s, "SEQ", 4) &&
         s[27] == 1 && (m->b.model->root.bytes[0x3ac] + 256u * m->b.model->root.bytes[0x3ad]) == 0xc0 &&
         gh_actor_sequence_interval_mask(s + table, count, m->sequence_time, m->sequence_window) == 0xc0;
}
static inline unsigned gh_r301_em71_square4_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em71_square4_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || !m->bound ||
      !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags != 2u * m->b.model->root.bytes[0x17c3])
    return 0;
  const unsigned rows[] = {0xeb4, 0xebc};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.frames == (i ? 19u : 31u) &&
        m->motion.offset == gh_r607_light_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r607_light_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r301_em71_square4_parameters(const gh_actor_motion_bindings *b, unsigned mot,
                                                  unsigned seq, unsigned start, unsigned blend,
                                                  unsigned flags)
{
  if (start || blend != 3 || !gh_r301_em71_square4_resource(b) ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const unsigned phase = b->model->root.bytes[0x2f6], row = phase >= 2 ? 0xebc : 0xeb4;
  return mot == gh_r607_light_word(b->resource + row) && seq == gh_r607_light_word(b->resource + row + 4);
}
#endif
