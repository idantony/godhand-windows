#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD48_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD48_H
#include "game_actor_motion_r203_shield15.h"
#include "game_actor_motion_r302_shield48.h"
static inline unsigned gh_r203_shield48_pair(const gh_actor_motion *m)
{
  const unsigned r302=gh_r302_shield48_row(m);if(r302)return r302;
  if (!m || !m->bound || !m->complete || !m->sequence_valid || (!gh_actor_motion_r203_em1c_binding(&m->b)&&!gh_r803_shield_binding(&m->b)) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x1188, 0x11a8, 0x1194};
  for (unsigned i = 0; i < 3; i++) {
    const uint8_t *r = m->b.resource + rows[i];
    uint32_t a, b, c;
    memcpy(&a, r, 4);
    memcpy(&b, r + 4, 4);
    memcpy(&c, r + 8, 4);
    if (m->motion.offset == a && (m->sequence_offset == b || m->sequence_offset == c))
      return rows[i];
  }
  return 0;
}
static inline int gh_r203_shield48_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if(gh_r302_shield48_parameters(b,motion,seq,start,blend,flags))return 1;
  if (!b || (!gh_actor_motion_r203_em1c_binding(b)&&!gh_r803_shield_binding(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f5] != 0x48 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x1188, 0x11a8, 0x1194};
  for (unsigned i = 0; i < 3; i++) {
    const uint8_t *r = b->resource + rows[i];
    uint32_t a, c, d;
    memcpy(&a, r, 4);
    memcpy(&c, r + 4, 4);
    memcpy(&d, r + 8, 4);
    if (motion == a && (seq == c || seq == d))
      return 1;
  }
  return 0;
}
static inline const uint8_t *gh_r203_shield48_effect_record(const gh_actor_model *m,
                                                            const gh_title_player_view *a)
{
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !a || a->bytes != m->root.bytes || a->size != m->root.size ||
      (gh_r203_shield48_pair(t) != 0x1194 && gh_r203_shield15_pair(t) != 0x114c))
    return NULL;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const size_t n = t->b.resource_bytes, seq = t->sequence_offset;
  if ((p[0x2f5] != 0x48 && p[0x2f5] != 0x15) || p[0x2f6] != 1 || p[0x2f7] || seq > n || n - seq < 0x20 ||
      memcmp(r + seq, "SEQ", 4) || r[seq + 0x1c] != 1 ||
      (unsigned)(r[seq + 0x16] | (unsigned)r[seq + 0x17] << 8) != 1)
    return NULL;
  const unsigned off = r[seq + 0x14] | (unsigned)r[seq + 0x15] << 8;
  if (off < 0x20 || off > n - seq || n - seq - off < 12)
    return NULL;
  const uint8_t *v = r + seq + off;
  const unsigned member = p[0x2f5] == 0x15 ? 0x66
                          : t->sequence_offset == ((uint32_t)r[0x119c] | (uint32_t)r[0x119d] << 8 |
                                                   (uint32_t)r[0x119e] << 16 | (uint32_t)r[0x119f] << 24)
                              ? 0x92
                              : 0x91;
  static const uint8_t zero[7] = {0};
  if (memcmp(v, zero, 7) || v[7] != 0x58 || v[8] != member || v[9] != 0xff || v[10] != 7 || v[11] ||
      t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) || p[0x3ae] != 1 || p[0x3af] ||
      p[0x3b0] != 0x58 || p[0x3b1] != member || p[0x3b2] || p[0x3b3] || memcmp(p + 0x3b4, zero, 4) ||
      p[0x3b8] != 0xff || p[0x3b9] != 7 || memcmp(p + 0x41c, &t->sequence_time, 4) ||
      !(t->sequence_window > 0) || t->sequence_time < 0 || t->sequence_time >= t->sequence_window)
    return NULL;
  return v;
}
#endif
