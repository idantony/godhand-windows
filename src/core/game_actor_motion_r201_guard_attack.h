#ifndef GH_GAME_ACTOR_MOTION_R201_GUARD_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R201_GUARD_ATTACK_H
#include "game_enemy_recovery_rows.h"
#include "game_actor_motion_r201_wave456.h"
#include "game_actor_motion_call.h"
/* REL0A88's EM08 guards retain their own MD1/MD0, although the AI
 * dispatch keys are202/200. Do not authorize the hidden MD4 operator. */
static inline int gh_r201_guard_attack_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_wave456_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return e->request.entry_number == 4 || e->request.entry_number == 5;
}
/* Both pending and completed calls use the same published model.
 * Validate the frame count only after the motion has been opened. */
static inline unsigned gh_r201_guard_track(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           const gh_motion_view *opened)
{
  if (!gh_r201_guard_attack_resource(b))
    return 0;
  if (b->model->enemy_entry->request.entry_number == 4) {
    const gh_md1_attack_row *track = gh_md1_attack_pair(b->resource, b->resource_bytes, mot, seq);
    return track && (!opened || track->frames == opened->frames) ? track->row : 0;
  }
  const gh_em27_short_attack *track = gh_em27_short_pair(b->resource, b->resource_bytes, mot, seq, NULL);
  return track && (!opened || track->frames == opened->frames) ? track->row : 0;
}
static inline unsigned gh_r201_guard_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  return gh_r201_guard_track(b, mot, seq, NULL);
}
static inline int gh_r201_guard_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_guard_attack_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 &&
         p[0x2f6] <= 1 && !p[0x2f7] && gh_r201_guard_attack_pair(b, mot, seq);
}
/* Pure issued C1 for late samples: rank/AI state may already have changed. */
static inline unsigned gh_r201_guard_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r201_guard_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r201_guard_track(&m->b, m->motion.offset, m->sequence_offset, &m->motion);
}
#endif
