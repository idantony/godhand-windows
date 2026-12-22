#ifndef GH_GAME_ACTOR_MOTION_R804_RECOIL_H
#define GH_GAME_ACTOR_MOTION_R804_RECOIL_H
#include "game_actor_motion_r804_entry.h"
/*43E860[279-205] ->24FA18;43EA40[279-205] ->2502A8. */
static inline int gh_r804_lethal_recoil_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r804_entry_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const uint32_t power = gh_r804_entry_word(p + 0x17b4), before = gh_r804_entry_word(p + 0x17ac);
  return p[0x2f4] == 1 && p[0x2f5] == 3 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x54a] && !p[0x54b] &&
         p[0x17c3] <= 1 && (power == 10 || power == 20) && before > 0 && before <= power &&
         gh_r804_entry_word(p + 0x17a4) >= power && gh_r804_entry_word(p + 0x17a8) >= power &&
         !gh_r804_entry_word(p + 0x6ec) && !gh_r804_entry_word(p + 0x6f0) &&
         !gh_r804_entry_word(p + 0x700) && !gh_r804_entry_word(p + 0x704);
}
static inline int gh_r804_lethal_recoil_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                   size_t seq, uint32_t start, uint32_t blend,
                                                   uint16_t flags)
{
  if (!gh_r804_lethal_recoil_binding(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned landing = p[0x2f6] >= 2;
  if (blend != (landing ? 5u : 2u) || flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = landing ? 0xa10 : 0x9f8, rowend = row + 16; row <= rowend; row += 8)
    if (motion == gh_r804_entry_word(b->resource + row) && seq == gh_r804_entry_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
