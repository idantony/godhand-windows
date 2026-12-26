#ifndef GH_GAME_ACTOR_MOTION_R806_MELEE_H
#define GH_GAME_ACTOR_MOTION_R806_MELEE_H
#include "game_actor_motion_r406_ranged.h"
#include "game_enemy_home_rows.h"
/* The six rows in 4374C0 supply both the attack and its interrupted motion. */
static const uint16_t gh_em56_melee_rows[]={0x2a8c,0x2a98,0x2aa4,0x2ab0,0x2abc,0x2ae4};
enum { GH_EM56_MELEE_COUNT=sizeof(gh_em56_melee_rows)/sizeof(*gh_em56_melee_rows) };
/* The EM56 leaves at 24C5A0 and 24DC70 share the front C1 call.
 * Keep the original row order. The weak hit uses unsigned remainder,
 * the heavy hit consumes the low two bits of the same single draw. */
static inline unsigned gh_em56_front_row(int heavy, uint32_t draw)
{
  static const uint16_t weak_rows[3] = {0x26d8, 0x29f0, 0x29e8};
  static const uint16_t heavy_rows[4] = {0x26e0, 0x26e8, 0x2bc8, 0x2bd0};
  return heavy ? heavy_rows[draw & 3u] : weak_rows[draw % 3u];
}

static inline int gh_em56_front_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 2 ||
      b->resource_bytes < 0x2bd8)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r406_word(p + 0x2f4), heavy = (state & 65535u) == 0x101u;
  if ((state & 0xfffeffffu) != (heavy ? 0x101u : 1u) || flags != 2u * p[0x17c3] ||
      gh_r406_word(p + 0x17b4) != 3)
    return 0;
  for (unsigned i = 0; i < (heavy ? 4u : 3u); i++) {
    const uint8_t *row = b->resource + gh_em56_front_row(heavy, i);
    if (mot == gh_r406_word(row) && seq == gh_r406_word(row + 4))
      return 1;
  }
  return 0;
}
static inline int gh_r806_sidestep_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 10 ||
      b->resource_bytes < 0x67c)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 0xffffu) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned side = 0; side < 2; side++) {
    if (p[0x2f7] != 2 && p[0x2f7] != side)
      continue;
    const uint8_t *row = b->resource + gh_enemy_sidestep_row(0x256, side ^ p[0x17c3], 0);
    if (mot == gh_r406_word(row) && seq == gh_r406_word(row + 4))
      return 1;
  }
  return 0;
}
static inline int gh_r806_melee_parameters(const gh_actor_motion_bindings*b,size_t mot,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r406_ranged_binding(b)||start||blend!=10||b->resource_bytes<0x2af0)return 0;
 const uint8_t*p=b->model->root.bytes;
 if((gh_r406_word(p+0x2f4)&0xffffu)!=0x1500||p[0x2f6]>1||p[0x2f7]||flags!=2u*p[0x17c3])return 0;
 const unsigned delta=(gh_r406_word(p+0x16d4)&0x04000000u)?8:4;
 for(unsigned i=0;i<GH_EM56_MELEE_COUNT;i++)if(mot==gh_r406_word(b->resource+gh_em56_melee_rows[i])&&seq==gh_r406_word(b->resource+gh_em56_melee_rows[i]+delta))return 1;
 return 0;
}
/* Original2146C4 uses start0/blend5/current mirror and releases C1. */
static inline int gh_r806_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || b->work->room != 0x806 || start || blend != 5 || flags ||
      b->resource_bytes < 0x25ac)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 0xffffu) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3])
    return 0;
  return (mot == gh_r406_word(b->resource + 0x259c) && seq == gh_r406_word(b->resource + 0x25a0)) ||
         (mot == gh_r406_word(b->resource + 0x25a4) && seq == gh_r406_word(b->resource + 0x25a8));
}
#endif
