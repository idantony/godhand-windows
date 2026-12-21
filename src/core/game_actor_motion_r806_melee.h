#ifndef GH_GAME_ACTOR_MOTION_R806_MELEE_H
#define GH_GAME_ACTOR_MOTION_R806_MELEE_H
#include "game_actor_motion_r406_ranged.h"
/* The six rows in 4374C0 supply both the attack and its interrupted motion. */
static const uint16_t gh_em56_melee_rows[]={0x2a8c,0x2a98,0x2aa4,0x2ab0,0x2abc,0x2ae4};
enum { GH_EM56_MELEE_COUNT=sizeof(gh_em56_melee_rows)/sizeof(*gh_em56_melee_rows) };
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
