#ifndef GH_GAME_ACTOR_MOTION_R506_ENTRY_H
#define GH_GAME_ACTOR_MOTION_R506_ENTRY_H
#include "game_actor_motion_r501_combat.h"
/* Original247588, only the authored second-wave EM13/stamp2 appearance31. */
static inline int gh_r506_entry_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                           uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r506_native_resource(b) || b->model->enemy_entry->request.entry_number != 2 || start || blend)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r701_word(p + 0x2f4) & 0xff00ffffu) == 0x9700u && p[0x2f6] <= 1 && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && motion == gh_r701_word(b->resource + 0x2fb4) &&
         seq == gh_r701_word(b->resource + 0x2fb8);
}
static inline int gh_r506_entry_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && m->b.model->motion_owner == m &&
         m->motion.bytes == m->b.resource && m->motion.size == m->b.resource_bytes &&
         gh_r506_entry_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                  m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
static inline const uint8_t *gh_r506_entry_fx_record(const gh_actor_motion *m)
{
  if (!gh_r506_entry_bound(m))
    return NULL;
  const size_t n = m->b.resource_bytes, off = m->sequence_offset;
  if (off > n || n - off < 0x40)
    return NULL;
  const uint8_t *s = m->b.resource + off;
  static const uint8_t fx[12] = {0, 0, 0, 0, 0, 0, 0, 0x6f, 0x12, 0xff, 7, 0};
  return !memcmp(s, "SEQ\0", 4) && s[0x1c] == 1 && s[0x14] == 0x34 && !s[0x15] && s[0x16] == 1 &&
                 !s[0x17] && !memcmp(s + 0x34, fx, 12)
             ? s + 0x34
             : NULL;
}
/* Cold EST row proof is shared by publication and later attached consumers. */
static inline int gh_r506_entry_est_row(const uint8_t *est, size_t n, const uint8_t *row, size_t bytes)
{
  static const uint64_t hashes[14] = {
      UINT64_C(0x0A252DA18895E3A5), UINT64_C(0xD97F70E8C38130AE), UINT64_C(0xE396103F2490CCD8),
      UINT64_C(0xE94482FE042783C3), UINT64_C(0xB8CA0ABAABFFBDF8), UINT64_C(0x7226BF9E0B54557E),
      UINT64_C(0x01DEA95A1F9073E9), UINT64_C(0x0C46EF89A74C7BEF), UINT64_C(0x4E7914AD893B6D6D),
      UINT64_C(0x7D4BD8D9A831E8B3), UINT64_C(0xDE57C09F231A05D1), UINT64_C(0xB6AD35C2CF0C68C6),
      UINT64_C(0x29EF69CB6C78076A), UINT64_C(0x94A15CA65523BFC3)};
  if (!est || !row || n < 16 + 14 * 0x2f0 || bytes != 0x2f0 || memcmp(est, "EST\0", 4) ||
      gh_r701_word(est + 4) != 14)
    return 0;
  for (unsigned i = 0; i < 14; i++)
    if (row == est + 16 + i * 0x2f0) {
      uint64_t hash = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row[j]) * UINT64_C(1099511628211);
      return hash == hashes[i];
    }
  return 0;
}
#endif
