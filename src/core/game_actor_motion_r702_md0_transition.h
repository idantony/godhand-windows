#ifndef GH_GAME_ACTOR_MOTION_R702_MD0_TRANSITION_H
#define GH_GAME_ACTOR_MOTION_R702_MD0_TRANSITION_H
#include "game_actor_motion_r702_native.h"
#include <math.h>
/* Own EM1E MD0 for original201 and its texture-only228. CC names
 * the resource row; it is not an OM361 equipment ownership witness. */
static inline int gh_r702_md0_evade_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r702_plain_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->b.model->root.bytes[0x17c3] > 1 || m->blend_frames != 3 ||
      (m->start_frame_bits && m->start_frame_bits != 0x40a00000u) ||
      m->flags != (0x40u | 2u * m->b.model->root.bytes[0x17c3]) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0x42u, 1, m->start_frame_bits))
    return 0;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xec);
}
static inline unsigned gh_r702_md0_issued_row(const gh_actor_motion *m)
{
  if (!m || !gh_r702_plain_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->b.model->root.bytes[0x17c3] > 1)
    return 0;
  if (gh_r702_md0_evade_pair(m))
    return 0xec;
  if (!gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->start_frame_bits ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3])
    return 0;
  if (m->blend_frames == 5) {
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xdc))
      return 0xdc;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe4))
      return 0xe4;
    return 0;
  }
  if (m->blend_frames != 10)
    return 0;
  static const uint16_t walk[] = {0x98, 0xb0, 0xb8, 0xc0, 0xcc, 0xd4};
  for (unsigned i = 0; i < sizeof(walk) / sizeof(*walk); i++)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, walk[i]))
      return walk[i];
  static const uint16_t attack[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(attack) / sizeof(*attack); i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + attack[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + attack[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + attack[i] + 8)))
      return attack[i];
  return 0;
}
static inline int gh_r702_md0_sampled(const gh_actor_motion *m)
{
  return m->motion.frames && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
         isfinite(m->sequence_time) && m->sequence_time >= 0 && m->sequence_time <= m->motion.frames &&
         isfinite(m->sequence_window) && m->sequence_window >= 0 &&
         !memcmp(m->b.model->root.bytes + 0x41c, &m->sequence_time, 4);
}
/*262AA8/2705D8 publish an action before its phase0 C1 bind. The
 * actually issued old call remains the receiver/release owner. */
static inline int gh_r702_md0_queued_pair(const gh_actor_motion *m, const uint8_t *p)
{
  if (!gh_r702_md0_issued_row(m))
    return 0;
  if (!p)
    return 1; /* post-debit: validate issued C1, not the new0301 */
  if (p != m->b.model->root.bytes || p[0x2f6] || !gh_r702_md0_sampled(m))
    return 0;
  const unsigned state = gh_r702_word(p + 0x2f4) & 65535u;
  switch (state) {
  case 0:
  case 0x500:
  case 0x600:
  case 0x1500:
  case 0x4b00:
    return !p[0x2f7];
  case 0x700:
  case 0x800:
  case 0xa00:
    return p[0x2f7] <= 1;
  case 0x900:
    return p[0x2f7] <= 2;
  default:
    return 0;
  }
}
static inline int gh_r702_md0_evade_incoming(const gh_actor_motion *m, const uint8_t *p)
{
  if (!gh_r702_md0_evade_pair(m))
    return 0;
  if (!p)
    return 1;
  return gh_r702_md0_queued_pair(m, p) ||
         (p == m->b.model->root.bytes && (gh_r702_word(p + 0x2f4) & 65535u) == 0xa00 && p[0x2f6] == 1 &&
          p[0x2f7] <= 1 && m->start_frame_bits == (p[0x2f7] ? 0u : 0x40a00000u) && gh_r702_md0_sampled(m));
}
#endif
