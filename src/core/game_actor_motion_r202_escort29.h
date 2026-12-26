#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT29_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT29_H
#include "game_actor_motion_r202_escort.h"
/* 228340/228348 select MD2's fixed15F0/15F4 pair. */
static inline int gh_r202_escort29_clip(const gh_actor_model*m,const gh_title_player_view*a)
{
 const int native24 = m && m->motion_owner && a && m->enemy_entry && a == &m->enemy_entry->object.view && gh_r700_em24_0c_owner(&m->motion_owner->b);
 if(!native24&&!gh_r202_escort_model(m,a))return 0;
 const gh_enemy_entry*e=m->enemy_entry;const gh_actor_motion*t=m->motion_owner;const uint8_t*p=a->bytes;
 return (native24 ? (p[0x17c3]<=1 && t->flags==2u*p[0x17c3]) : !p[0x17c3])&&!gh_r202_entry_word(p+0x6ec)&&!gh_r202_entry_word(p+0x6f0)&&
  gh_actor_motion_matches_enemy_call(e,t,native24?2u:0u,1,0)&&t->blend_frames==10&&t->b.resource_bytes>=0x15f8&&
  t->motion.offset==gh_r202_entry_word(e->resource.bytes+0x15f0)&&t->sequence_offset==gh_r202_entry_word(e->resource.bytes+0x15f4);
}
/*228308 preserves276468 through the fixed15F0/15F4 call. */
static inline int gh_r700_em24_29_parameters(const gh_actor_motion_bindings *b, uint32_t motion,
                                             uint32_t sequence, uint32_t start, unsigned blend,
                                             unsigned flags)
{
  if (!gh_r700_em24_0c_owner(b) || b->resource_bytes < 0x15f8)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0x2900 && p[0x2f6] <= 1 && !p[0x2f7] && !start &&
         blend == 10 && flags == 2u * p[0x17c3] && motion == gh_r202_entry_word(b->resource + 0x15f0) &&
         sequence == gh_r202_entry_word(b->resource + 0x15f4);
}
#endif
