#ifndef GH_R301_EM70_HOME_H
#define GH_R301_EM70_HOME_H
#include "game_actor_motion_r603_attack.h"
/* 436690[0/2/6] ->218D04,4366E0[270..274-202]->218FA4.
 * 434670/434870/434A70 select CF8/D18/D20 after the native home tail. */
static inline int gh_r301_em70_home_resource(const gh_actor_motion_bindings *b)
{
  return b && b->work && b->work->room == 0x301 && gh_r603_attack_owner(b);
}
static inline int gh_r301_em70_home_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em70_home_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (flags != 2u * p[0x17c3] || p[0x2f7])
    return 0;
  const unsigned state = gh_r607_light_word(p + 0x2f4) & 65535u;
  const unsigned mode = gh_r607_light_word(p + 0x16c4);
  unsigned rows[2], count = 0;
  if (state == 0x1300 && p[0x2f6] <= 1 && (mode == 0 || mode == 2 || mode == 6))
    rows[count++] = 0x2154;
  if (state == 0x300 && p[0x2f6] <= 3 && mode == 6) {
    if (p[0x2f6] < 2)
      rows[count++] = 0xcf8;
    else {
      rows[count++] = 0xd18;
      rows[count++] = 0xd20;
    }
  }
  for (unsigned i = 0; i < count; i++)
    if (b->resource_bytes >= rows[i] + 8 && mot == gh_r607_light_word(b->resource + rows[i]) &&
        seq == gh_r607_light_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
#endif
