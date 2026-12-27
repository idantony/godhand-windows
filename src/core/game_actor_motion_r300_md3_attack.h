#ifndef GH_GAME_ACTOR_MOTION_R300_MD3_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R300_MD3_ATTACK_H
#include "game_actor_motion_r300_street_walk.h"
/* Both logical21E and TXE22F select437150 ->21BA1C. */
static inline int gh_r300_md3_attack_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r300_street_walk_resource(b))
    return 0;
  const unsigned dep = gh_r202_entry_word(b->model->root.bytes + 0x564);
  return (dep == 0x21e || dep == 0x22f) && b->model->part_count == 30;
}
static inline int gh_r300_md3_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r300_md3_attack_resource(b))
    return 0;
  static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  for (unsigned i = 0; i < 4; i++)
    if (mot == gh_r202_entry_word(b->resource + rows[i]) &&
        (seq == gh_r202_entry_word(b->resource + rows[i] + 4) ||
         seq == gh_r202_entry_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r300_md3_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r300_md3_attack_pair(b, mot, seq) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7];
}
static inline int gh_r300_md3_attack_bound(const gh_actor_motion *m)
{
  return m && gh_r300_md3_attack_pair(&m->b, m->motion.offset, m->sequence_offset) &&
         !m->start_frame_bits && m->blend_frames == 10 && !m->flags &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
static inline __attribute__((unused)) const uint8_t *
gh_r300_md3_attack_effect_record(const gh_actor_motion *m)
{
  if (!gh_r300_md3_attack_bound(m) || gh_r202_entry_word(m->b.model->root.bytes + 0x2f4) != 0x11500u ||
      m->motion.offset != gh_r202_entry_word(m->b.resource + 0x114c))
    return NULL;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (seq > n || n - seq < 32)
    return NULL;
  const uint8_t *s = m->b.resource + seq;
  const unsigned off = (unsigned)s[20] | (unsigned)s[21] << 8;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x66, 0xff, 7, 0};
  return !memcmp(s, "SEQ\0", 4) && s[28] == 1 && s[22] == 1 && !s[23] && off >= 32 && off <= n - seq &&
                 n - seq - off >= 12 && !memcmp(s + off, literal, 12)
             ? s + off
             : NULL;
}
/*437980[21E/22F-200] ->2206D8, then the unarmed437B80 leaf220A88. */
static inline __attribute__((unused)) int gh_r300_md3_combo_pair(const gh_actor_motion_bindings *b,
                                                                 size_t mot, size_t seq)
{
  return gh_r300_md3_attack_resource(b) && mot == gh_r202_entry_word(b->resource + 0x11d0) &&
         (seq == gh_r202_entry_word(b->resource + 0x11d4) ||
          seq == gh_r202_entry_word(b->resource + 0x11d8));
}
static inline __attribute__((unused)) int gh_r300_md3_combo_parameters(const gh_actor_motion_bindings *b,
                                                                       size_t mot, size_t seq,
                                                                       uint32_t start, unsigned blend,
                                                                       uint16_t flags)
{
  if (!gh_r300_md3_combo_pair(b, mot, seq) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1600 && p[0x2f6] <= 1 && !p[0x2f7];
}
static inline __attribute__((unused)) int gh_r300_md3_combo_bound(const gh_actor_motion *m)
{
  return m && gh_r300_md3_combo_pair(&m->b, m->motion.offset, m->sequence_offset) &&
         m->motion.frames == 89 && !m->start_frame_bits && m->blend_frames == 10 && !m->flags &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
