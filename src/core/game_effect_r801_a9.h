#ifndef GH_GAME_EFFECT_R801_A9_H
#define GH_GAME_EFFECT_R801_A9_H
#include "game_actor_motion_r801_a29.h"
#include "game_actor_motion_r801_a6.h"
#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_effect_create.h"
/* Original3D3C/3D40 frame0 C2:A; keep the native queue and own C1 proof. */
static inline const uint8_t *gh_r801_a9_record(const gh_actor_model *model)
{
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 const unsigned row = gh_r801_a29_row(m), a6 = gh_r801_a6_row(m), a8 = gh_r801_a8_row(m),
                a3 = gh_r801_a3_sequence_row(m), ab = gh_r801_aaab_row(m) == 0x3db0;
 if (!m || (row != 0x3d3c && row != 0x3d44 && !a6 && !a8 && !a3 && !ab))
   return NULL;
 const unsigned effect =
     ab              ? (m->sequence_offset == gh_r801_wait_word(m->b.resource + 0x3db8) ? 0x20u : 0xfu)
     : a3            ? (a3 == 0x3d6c ? 0x1eu : 0x1du)
     : a6            ? 7u
     : a8            ? 9u
     : row == 0x3d3c ? 0xau
                     : 0xbu;
 const uint8_t *p=model->root.bytes,*r=m->b.resource;const size_t at=m->sequence_offset,n=m->b.resource_bytes;
 if (gh_r801_wait_word(p + 0x2f4) != (ab              ? 0x1ab00u
                                      : a3            ? 0x1a300u
                                      : a6            ? 0x1a600u
                                      : a8            ? 0x1a800u
                                      : row == 0x3d3c ? 0x1a900u
                                                      : 0x3a900u) ||
     (int16_t)(p[0x54a] | (unsigned)p[0x54b] << 8) <= 0 || (p[0x3ae] | (unsigned)p[0x3af] << 8) != 1 ||
     !(p[0x410] & 0x80) || at > n || n - at < 32 || memcmp(r + at, "SEQ", 4) || r[at + 0x1c] != 1)
   return NULL;
 const size_t off=r[at+0x14]|(size_t)r[at+0x15]<<8;const unsigned count=r[at+0x16]|(unsigned)r[at+0x17]<<8;
 if(count!=1||off<32||off>n-at||n-at-off<12)return NULL;
 const uint8_t *a=r+at+off,*q=p+0x3b0;
 return !gh_r801_wait_word(a)&&!a[4]&&!a[5]&&!a[6]&&a[7]==0xc2&&a[8]==effect&&a[9]==255&&a[10]==7&&!a[11]&&
  q[0]==0xc2&&q[1]==effect&&!q[2]&&!q[3]&&!gh_r801_wait_word(q+4)&&q[8]==255&&q[9]==7&&!q[10]&&!q[11]?a:NULL;
}
int gh_enemy_r801_a9_source(const gh_actor_model *,const gh_effect_create_call *,const gh_effect_create_request *);
int gh_enemy_r801_a45_effect_source(const gh_actor_model *,const gh_effect_create_call *,const gh_effect_create_request *);
gh_effect_status gh_effect_create_r801_a9_0014fb48(gh_effect_create_call *,const gh_effect_create_request *,const gh_actor_model *);
#endif
