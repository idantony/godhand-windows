#ifndef GH_R600_MD0_ATTACK_EFFECT_H
#define GH_R600_MD0_ATTACK_EFFECT_H
#include "game_actor_motion_r701_walk.h"
/* Original21A654 default rows: exact R600 EM0D EMS/MD0/source epoch.
 * Retained particles use the pure registered/marked resource, not current C1. */
static inline int gh_r600_md0_attack_effect_resource(const gh_actor_motion_bindings *b, int marked)
{
  /*marked means permit the authored released tail in addition to live birth.
  *The underlying state1 certificate itself accepts only the actual dead tail.*/
  if (!gh_r600_reinforcement_resource_state(b, 0) &&
      (!marked || !gh_r600_reinforcement_resource_state(b, 1)))
    return 0;
  return gh_r600_md0_dependency(gh_r701_word(b->model->root.bytes + 0x564));
}
static inline unsigned gh_r600_md0_attack_effect_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid ||
      !gh_r600_md0_attack_effect_resource(&m->b, 0) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags || m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
    if (m->motion.bytes == m->b.resource && m->motion.size == m->b.resource_bytes &&
        m->motion.offset == gh_r701_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r701_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r701_word(m->b.resource + rows[i] + 8)))
      return rows[i];
  return 0;
}
#endif
