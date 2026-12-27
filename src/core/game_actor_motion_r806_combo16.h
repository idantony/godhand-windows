#ifndef GH_R806_COMBO16_H
#define GH_R806_COMBO16_H
#include "game_actor_motion_r406_ranged.h"
/* Phase 1 can finish before the follow-up. The selector changes
 * before 23C620 inspects the completed clip, so identify the pair
 * independently of the current action number. */
static inline unsigned gh_r806_combo16_row(const gh_actor_motion_bindings *b, size_t motion, size_t seq)
{
  /* The authored combo directory is shared by real R406/R806 EM56. */
  if (!gh_r406_ranged_binding(b) || b->resource_bytes < 0x2c6c)
    return 0;
  if (motion == gh_r406_word(b->resource + 0x2c60) && seq == gh_r406_word(b->resource + 0x2c68))
    return 0x2c60;
  static const uint16_t rows[] = {0x2a50, 0x2b0c, 0x2a5c, 0x2b18, 0x2a8c, 0x2b34};
  const unsigned alt = (gh_r406_word(b->model->root.bytes + 0x16d4) & 0x04000000u) ? 8 : 4;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i)
    if (motion == gh_r406_word(b->resource + rows[i]) && seq == gh_r406_word(b->resource + rows[i] + alt))
      return rows[i];
  return 0;
}
static inline int gh_r806_combo16_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(start||blend!=3)return 0;
 const unsigned row=gh_r806_combo16_row(b,motion,seq);
 if(!row)return 0;
 const uint8_t*p=b->model->root.bytes;
 if((gh_r406_word(p+0x2f4)&0xffffu)!=0x1600||p[0x2f7]||p[0x17c3]>1||flags!=2u*p[0x17c3])return 0;
 return row==0x2c60?p[0x2f6]<=1:(p[0x2f6]>=8&&p[0x2f6]<=13);
}
#endif
