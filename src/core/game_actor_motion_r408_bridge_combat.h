#ifndef GH_GAME_ACTOR_MOTION_R408_BRIDGE_COMBAT_H
#define GH_GAME_ACTOR_MOTION_R408_BRIDGE_COMBAT_H
#include "game_actor_motion_r408_bridge_home.h"
/*437150[240-202]=21A654; TXE240 lies above437350's23A maximum,
 *so21A860's optional followup leaves the six original short pairs intact.
 *It does not select200's21C or201/228's22C family. */
static inline int gh_r408_bridge_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r408_bridge_home_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r408_home_word(p + 0x2f4) & 0xff00ffffu) != 0x1500u || p[0x2f6] > 1 ||
      gh_r408_home_word(p + 0x16c4))
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac};
  for (unsigned i = 0; i < 6; i++)
    if (mot == gh_r408_home_word(b->resource + rows[i]) &&
        (seq == gh_r408_home_word(b->resource + rows[i] + 4) ||
         seq == gh_r408_home_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
