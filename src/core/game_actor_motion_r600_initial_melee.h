#ifndef GH_R600_INITIAL_MELEE_H
#define GH_R600_INITIAL_MELEE_H
#include "game_actor_motion_r600_initial.h"
/* Same21A628 underflow and21A654 as REL13C8; identity remains the
 * exact initial EMS rather than pretending to be a reinforcement. */
static inline int gh_r600_initial_melee_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r600_initial_resource_state(b, 0) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r701_word(p + 0x564) != 0x201 || p[0x17c3] || (gh_r701_word(p + 0x2f4) & 65535u) != 0x1500 ||
      p[0x2f6] > 1 || p[0x2f7])
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (mot == gh_r701_word(b->resource + rows[i]) &&
        (seq == gh_r701_word(b->resource + rows[i] + 4) || seq == gh_r701_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
