#ifndef GH_R803_SURVIVING19_FRONT_H
#define GH_R803_SURVIVING19_FRONT_H
#include "game_actor_motion_r803_em2c_take19.h"
/*43E0B0[22C-200]=24DD10: one draw,1248/1250, C1 start0/blend2. */
static inline int gh_r803_surviving19_front_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                       size_t seq, uint32_t start, unsigned blend,
                                                       uint16_t flags)
{
  if (!gh_r803_em2c_take19_binding(b) || start || blend != 2)
    return 0;
  const uint8_t *a = b->model->root.bytes;
  if ((gh_r702_word(a + 0x2f4) & 0xffffu) != 0x101u || a[0x2f6] > 1 || a[0x2f7] || a[0x17c3] != 1 ||
      flags != 2 || (!a[0x54a] && !a[0x54b]) || (gh_r702_word(a + 0x17b4) != 10 && gh_r702_word(a + 0x17b4) != 20))
    return 0;
  return gh_r702_pair(b, motion, seq, 0x1248) || gh_r702_pair(b, motion, seq, 0x1250);
}
#endif
