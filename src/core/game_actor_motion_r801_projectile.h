#ifndef GH_GAME_ACTOR_MOTION_R801_PROJECTILE_H
#define GH_GAME_ACTOR_MOTION_R801_PROJECTILE_H
#include "game_actor_motion_r801_a29.h"
#include "game_actor_sequence.h"
#include <math.h>
/* Original24B1EC calls26DB00(actor,6,0) only on its own authored mask. */
static inline int gh_r801_projectile_source(const gh_enemy_entry*e)
{
 const gh_actor_model*model=e?&e->initialize.model.model:NULL;
 const gh_actor_motion*m=model?model->motion_owner:NULL;
 if(!m||gh_r801_a29_row(m)!=0x3d44||gh_r801_wait_word(model->root.bytes+0x2f4)!=0x3a900u||
    !(gh_r801_wait_word(model->root.bytes+0x3ac)&1u)||!isfinite(m->sequence_time)||
    !isfinite(m->sequence_window)||m->sequence_window<=0)return 0;
 const size_t at=m->sequence_offset,n=m->b.resource_bytes;
 if(at>n||n-at<32)return 0;const uint8_t*s=m->b.resource+at;
 const unsigned off=s[0x10]|(unsigned)s[0x11]<<8,count=s[0x12]|(unsigned)s[0x13]<<8;
 if(memcmp(s,"SEQ",4)||s[0x1b]!=1||off<32||off>n-at||count>(n-at-off)/8)return 0;
 const unsigned mask=gh_actor_sequence_interval_mask(s+off,count,m->sequence_time,m->sequence_window);
 return (mask&1u)&&(gh_r801_wait_word(model->root.bytes+0x3ac)&0xffffu)==mask;
}
#endif
