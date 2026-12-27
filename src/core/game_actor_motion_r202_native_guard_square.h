#ifndef GH_GAME_ACTOR_MOTION_R202_NATIVE_GUARD_SQUARE_H
#define GH_GAME_ACTOR_MOTION_R202_NATIVE_GUARD_SQUARE_H
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_sequence.h"
/* R202 REL attendants1/2 retain the original EM03 MD2 call across Take.
 * 1560 idle,1568 walk/15 pre-bind,17F8 native6B/6C. Count is read from
 * the original bound SEQ; the waiting interval1 is not a fabricated zero. */
static inline unsigned gh_r202_native_guard_square_sample(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !m->b.model->enemy_entry)
    return 0;
  const gh_enemy_entry *e = m->b.model->enemy_entry;
  const uint8_t *p = e->object.view.bytes;
  if (!m->b.work || m->b.work->room != 0x202 || !gh_r202_escort_model(m->b.model, &e->object.view) ||
      (e->request.entry_number != 1 && e->request.entry_number != 2) || m->b.resource_bytes != 3368832u ||
      m->b.model->part_count != 30 || m->b.model->motion_owner != m || !m->bound || !m->complete ||
      !m->sequence_valid || m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags || p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) || m->sequence_window < 0)
    return 0;
  unsigned row = 0;
  const unsigned rows[] = {0x1560, 0x1568, 0x17f8};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == gh_r202_entry_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r202_entry_word(m->b.resource + rows[i] + 4))
      row = rows[i];
  if (!row)
    return 0;
  uint16_t count, observed;
  const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return records && gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window) ==
                        observed
             ? row
             : 0;
}
#endif
