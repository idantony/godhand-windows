#ifndef GH_GAME_ENEMY_LATE_DEATH_H
#define GH_GAME_ENEMY_LATE_DEATH_H
#include "game_actor_motion_late_take.h"
/* Original25E908/25EB7C direct requests, published only during their callback. */
int gh_enemy_late_death_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
/* Original25E868 captures276468 mirror before the death row draw.
 * EM56 keeps that mirror through its own start0/blend5/release1 C1. */
static inline int gh_em56_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           uint32_t start, unsigned blend, uint16_t flags)
{
  const gh_late_boss *profile = b && b->model ? gh_late_take_profile(b->model) : NULL;
  if (!profile || profile->dependency != 0x256 || !b->resource || b->resource_bytes < 0x348 ||
      b->resource != b->model->enemy_entry->resource.bytes ||
      b->resource_bytes != b->model->enemy_entry->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known || start || blend != 5)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_late_take_half(p + 0x2f4) != 2 || p[0x2f6] || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3] || !gh_em56_lethal_debit(p))
    return 0;
  for (unsigned row = 0x338; row <= 0x340; row += 8)
    if (mot == gh_late_take_word(b->resource + row) && seq == gh_late_take_word(b->resource + row + 4))
      return 1;
  return 0;
}
static inline int gh_late_bound_death(const gh_actor_motion*m)
{
 if(!m)return 0;const gh_late_boss*b=gh_late_take_profile(m->b.model);if(!b)return 0;
 const uint8_t*p=m->b.model->root.bytes,*r=m->b.resource;const unsigned mode=gh_late_take_half(p+0x2f4);
 if ((mode != 2 && mode != 0x202) || gh_late_take_half(p + 0x54a) || p[0x2f7] ||
     !(b->dependency == 0x256 ? gh_em56_lethal_debit(p)
                              : (gh_late_take_word(p + 0x17ac) > 0 && gh_late_take_word(p + 0x17ac) <= 3 &&
                                 gh_late_take_word(p + 0x17b4) == 3)) ||
     m->blend_frames != 5 || m->flags != (b->dependency == 0x256 ? 2u * p[0x17c3] : 0u) ||
     !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, b->dependency == 0x256 ? 2u : 0u, 1,
                                         0))
   return 0;
 if(b->dependency==0x256){
  if(m->b.resource_bytes<0x348)return 0;
  for(unsigned i=0x338;i<=0x340;i+=8)
   if(m->motion.offset==gh_late_take_word(r+i)&&m->sequence_offset==gh_late_take_word(r+i+4))
    return m->motion.frames==(i==0x338?41u:39u)&&!m->motion.flags;
  return 0;
 }
 const unsigned row=b->dependency==0x260?0x31a4:b->dependency==0x264?
  ((gh_late_take_word(p+0x16d4)&0x10000000u)?0x33a8:0x33b0):0;
 if(row)return row+8<=m->b.resource_bytes&&m->motion.offset==gh_late_take_word(r+row)&&m->sequence_offset==gh_late_take_word(r+row+4);
 return m->b.resource_bytes>=0xadc&&((m->motion.offset==gh_late_take_word(r+0xacc)&&m->sequence_offset==gh_late_take_word(r+0xad0))||
  (m->motion.offset==gh_late_take_word(r+0xad4)&&m->sequence_offset==gh_late_take_word(r+0xad8)));
}
#endif
