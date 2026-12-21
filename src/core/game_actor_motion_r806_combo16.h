#ifndef GH_R806_COMBO16_H
#define GH_R806_COMBO16_H
#include "game_actor_motion_r406_ranged.h"
static inline int gh_r806_combo16_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r406_ranged_binding(b)||b->work->room!=0x806||start||blend!=3||b->resource_bytes<0x2c6c)return 0;
 const uint8_t*p=b->model->root.bytes;
 if((gh_r406_word(p+0x2f4)&0xffffu)!=0x1600||p[0x2f7]||p[0x17c3]>1||flags!=2u*p[0x17c3])return 0;
 const unsigned phase=p[0x2f6],alt=(gh_r406_word(p+0x16d4)&0x04000000u)?8:4;
 if(phase<=1)return motion==gh_r406_word(b->resource+0x2c60)&&seq==gh_r406_word(b->resource+0x2c68);
 const size_t rows[]={0x2a50,0x2b0c,0x2a5c,0x2b18,0x2a8c,0x2b34};
 if(phase<8||phase>13)return 0;
 for(unsigned i=0;i<6;++i)if(motion==gh_r406_word(b->resource+rows[i])&&seq==gh_r406_word(b->resource+rows[i]+alt))return 1;
 return 0;
}
#endif
