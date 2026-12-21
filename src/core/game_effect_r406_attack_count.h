#ifndef GH_EFFECT_R406_ATTACK_COUNT_H
#define GH_EFFECT_R406_ATTACK_COUNT_H
#include <stddef.h>
/* Original EM56 EFF TBL1 groups; shared by batch and row admission. */
static inline unsigned gh_r406_attack_est_count(unsigned member)
{
  switch (member) {
  case 2:
    return 18;
  case 4:
    return 17;
  case 5:
    return 13;
  case 9:
    return 10;
  case 10:
  case 15:
    return 21;
  default:
    return 0;
  }
}
static inline int gh_r406_attack_est_extent(unsigned member, unsigned count, size_t size)
{
  const unsigned expected = gh_r406_attack_est_count(member);
  return expected && count == expected && size >= 16u + expected * 0x2f0u;
}
#endif
