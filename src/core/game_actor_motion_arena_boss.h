#ifndef GH_GAME_ACTOR_MOTION_ARENA_BOSS_H
#define GH_GAME_ACTOR_MOTION_ARENA_BOSS_H
#include "game_actor_motion.h"
#include <string.h>

/* Includes the direct cues before 2557F8 publishes phase one. */
int gh_actor_motion_bound_boss_air(const gh_actor_motion *motion);

/* A Take reads the previous completed SEQ sample (+41C), not the next
 * cursor (+430). At the shared 5E0 boundary the next mask is ORed in.
 * Callers separately authenticate EMS ownership and the issued C1. */
static inline int gh_actor_motion_twin_contact_sample(const gh_actor_motion *m,
 const uint8_t *p,size_t row,int landed)
{
 if(!m||!p||(row!=0x5e0&&row!=0x5e8&&row!=0x358)||!m->b.model||m->b.model->root.bytes!=p||
    m->b.model->root.size<=0x436||!m->bound||!m->complete||!m->sequence_valid||
    m->step_stage||m->sequence_stage||m->sequence_pending||
    memcmp(p+0x41c,&m->sequence_time,4))return 0;
 const uint8_t *r=m->b.resource;
 const size_t n=m->b.resource_bytes,o=m->sequence_offset;
 if(!r||n<row+8||m->motion.bytes!=r||m->motion.size!=n||m->motion.offset>=n||
    o>n||n-o<0x20||memcmp(r+o,"SEQ\0",4)||r[o+0x1b]!=1)return 0;
 uint32_t pair[2];uint16_t table[2],flags;
 memcpy(pair,r+row,sizeof(pair));memcpy(table,r+o+0x10,sizeof(table));memcpy(&flags,p+0x3ac,2);
 if(pair[0]!=m->motion.offset||pair[1]!=o||table[1]!=(row==0x358?2:3)||
    table[0]<0x20||table[0]>n-o||table[1]>(n-o-table[0])/8)return 0;
 uint16_t records[12];memcpy(records,r+o+table[0],table[1]*8u);
 if(!landed)return flags==(row==0x358?0x208:4)&&records[2]==flags&&
    m->sequence_time>=records[0]&&m->sequence_time<=records[1]&&m->sequence_time<records[4];
 /* Both 48-frame falls overlap 208 and 10 from sample 34. Step
  * clamps the final cursor to 47 and increments 436 before 274FE8. */
 return row!=0x358&&m->motion.frames==48&&flags==0x218&&
    records[4]==13&&records[5]==48&&records[6]==0x208&&
    records[8]==34&&records[9]==48&&records[10]==0x10&&
    m->sequence_time>=records[8]&&m->sequence_time<=47&&p[0x436]==(m->sequence_time==47);
}

static inline int gh_actor_motion_twin_retake_sample(const gh_actor_motion *m,
 const uint8_t *p,size_t row)
{
 return gh_actor_motion_twin_contact_sample(m,p,row,0);
}
#endif
