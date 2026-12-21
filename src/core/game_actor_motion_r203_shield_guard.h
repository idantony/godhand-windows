#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_GUARD_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_GUARD_H
#include "game_actor_motion_arena_boss.h"
#include <string.h>
static inline int gh_r203_shield_guard_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,unsigned blend,uint16_t flags)
{
 if(!b||!gh_actor_motion_r203_em1c_binding(b))return 0;
 const uint8_t*p=b->model->root.bytes;uint32_t action;memcpy(&action,p+0x2f4,4);
 if((action&0xffffu)!=0x4300u||p[0x2f7]||p[0x17c3]>1||start||flags!=2u*p[0x17c3])return 0;
 size_t row=p[0x2f6]==0?0x1218:p[0x2f6]==2?0x1220:p[0x2f6]==10?0x1228:0;
 if(!row||blend!=(p[0x2f6]==10?3u:10u)||b->resource_bytes<row+8)return 0;
 uint32_t m,s;memcpy(&m,b->resource+row,4);memcpy(&s,b->resource+row+4,4);
 return motion==m&&sequence==s;
}
#endif
