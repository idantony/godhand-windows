#ifndef GH_GAME_ACTOR_MOTION_R103_MD0_STUN_H
#define GH_GAME_ACTOR_MOTION_R103_MD0_STUN_H
#include "game_actor_motion.h"
/* Native EM04 MD0 short/long reactions retain the actual 3/4/6 debit.
 * C1/phase remain caller-specific: this certificate proves only the same
 * registered own source and a positive, unsaturated paid ledger. */
static inline int gh_r103_md0_stun_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_actor_motion_registered_arena_md0_counter(b) || b->resource_bytes != 5274560u)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  uint32_t power = (uint32_t)p[0x17b4] | ((uint32_t)p[0x17b5] << 8) | ((uint32_t)p[0x17b6] << 16) |
                   ((uint32_t)p[0x17b7] << 24);
  uint32_t prior = (uint32_t)p[0x17ac] | ((uint32_t)p[0x17ad] << 8) | ((uint32_t)p[0x17ae] << 16) |
                   ((uint32_t)p[0x17af] << 24);
  unsigned hp = p[0x54a] | ((unsigned)p[0x54b] << 8);
  unsigned max = p[0x548] | ((unsigned)p[0x549] << 8);
  return (int16_t)hp > 0 && (power == 3 || power == 4 || power == 6) && prior == hp + power &&
         prior <= max && !p[0x2f7] && p[0x17c3] <= 1 && !p[0x708] && !p[0x709] && !p[0x70a] && !p[0x70b];
}
#endif
