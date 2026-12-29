#ifndef GH_GAME_ACTOR_MOTION_R600_MOUNT_H
#define GH_GAME_ACTOR_MOTION_R600_MOUNT_H
#include "game_enemy_recovery_rows.h"
#include "game_actor_motion_r701_walk.h"
/* Original REL1578/OM353 passengers retain EM0D MD0/MD4 and app6
 * after the EMS source row is reset to app0. Keep original TXE identity. */
static inline int gh_r600_mount_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r600_reinforcement_resource(b))
    return 0;
  const gh_enemy_entry *entry = b->model->enemy_entry;
  const unsigned runtime = gh_r701_word(b->model->root.bytes + 0x564);
  /* Keep the mount second-wave-only and exclude runtime22C. Common resource
   * validation retains the ownership, authored model and raw-field witnesses. */
  return entry->request.appearance == 6 && entry->object.view.original_vtable214 == 0x4479c8 &&
         (gh_r600_md0_dependency(runtime) || runtime == 0x21a);
}
static inline int gh_r600_mount_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                           size_t sequence, uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r600_mount_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u;
  const unsigned dep = gh_r701_word(p + 0x564), phase = p[0x2f6];
  if (p[0x2f7] || flags != 2u * p[0x17c3] || gh_r701_word(p + 0x6ec) || gh_r701_word(p + 0x6f0))
    return 0;
  /*437150:21A ->21BA1C;228 ->21A654, matching201's underflow.
   * Native attack C1s keep the same MD4/MD0 resource and raw release. */
  if (state == 0x1500 && phase <= 1 && blend == 10) {
    if (dep != 0x21a)
      return gh_md0_attack_row(b->resource, b->resource_bytes, motion, sequence, GH_MD0_MELEE) != 0;
    static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
    const unsigned count = sizeof(rows) / sizeof(*rows);
    for (unsigned i = 0; i < count; i++)
      if (motion == gh_r701_word(b->resource + rows[i]) &&
          (sequence == gh_r701_word(b->resource + rows[i] + 4) ||
           sequence == gh_r701_word(b->resource + rows[i] + 8)))
        return 1;
    return 0;
  }
  /*434470:228/201 ->210F88;21A ->210FC8. */
  if (state == 0x200 && phase <= 1 && !blend)
    return gh_r701_walk_pair(b, motion, sequence, dep == 0x21a ? 0x10a8 : 0x98);
  /*43C240/43C420:228/201 ->104/10C;21A ->110C/1114. */
  if (state == 0x7500 && phase <= 3 && blend == 3)
    return gh_r701_walk_pair(b, motion, sequence, (dep == 0x21a ? 0x110c : 0x104) + (phase >= 2 ? 8 : 0));
  return 0;
}
#endif
