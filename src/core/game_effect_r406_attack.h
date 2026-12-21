#ifndef GH_GAME_EFFECT_R406_ATTACK_H
#define GH_GAME_EFFECT_R406_ATTACK_H
#include "game_actor_motion_r406_ranged.h"
#include "game_actor_motion_r806_phase8d.h"
#include "game_actor_motion_r806_combo16.h"
#include "game_effect_create.h"
static inline const uint8_t*gh_r406_attack_record(const gh_actor_model*m)
{
 const gh_actor_motion*c=m?m->motion_owner:NULL;
 const int combo=c&&c->b.resource&&c->b.resource_bytes>=0x2c6c&&c->bound&&c->complete&&c->sequence_valid&&c->original_call.complete&&c->original_call.release_previous&&
  c->original_call.model==m&&c->original_call.resource==c->b.resource&&c->original_call.motion_offset==c->motion.offset&&
  c->original_call.candidate_offset==c->sequence_offset&&c->motion.offset==gh_r406_word(c->b.resource+0x2c60)&&
  gh_r806_combo16_parameters(&c->b,c->motion.offset,c->sequence_offset,c->start_frame_bits,c->blend_frames,c->flags);
 const int paired =
     c && gh_r406_ranged_binding(&c->b) && c->bound && c->complete && c->sequence_valid &&
     c->original_call.complete && c->original_call.release_previous && c->original_call.model == m &&
     c->original_call.resource == c->b.resource && c->original_call.motion_offset == c->motion.offset &&
     c->original_call.candidate_offset == c->sequence_offset && !c->start_frame_bits &&
     c->blend_frames == 3 && c->flags == 2u * m->root.bytes[0x17c3] &&
     (gh_r406_word(m->root.bytes + 0x2f4) & 0xffffffu) == 0x11700u && c->b.resource_bytes >= 0x2678 &&
     c->motion.offset == gh_r406_word(c->b.resource + 0x2670) &&
     c->sequence_offset == gh_r406_word(c->b.resource + 0x2674);
 if (!c ||
     (!paired && !combo && !gh_actor_motion_bound_r406_ranged(c) && !gh_actor_motion_bound_r806_phase8d(c)))
   return NULL;
 const uint8_t*p=m->root.bytes,*r=c->b.resource;const size_t seq=c->sequence_offset,n=c->b.resource_bytes;
 if(p[0x2f6]!=1||(int16_t)gh_r406_word(p+0x54a)<=0||(gh_r406_word(p+0x3ae)&0xffffu)!=1||
    !(p[0x410]&0x80)||seq>n||n-seq<32||memcmp(r+seq,"SEQ",4)||r[seq+0x1c]!=1)return NULL;
 uint16_t off,count;memcpy(&off,r+seq+0x14,2);memcpy(&count,r+seq+0x16,2);
 if(count!=1||off<32||off>n-seq||n-seq-off<12)return NULL;
 const uint8_t*a=r+seq+off,*q=p+0x3b0;const unsigned member=paired?2:combo?9:gh_actor_motion_bound_r806_phase8d(c)?10:p[0x2f7]==6?4:p[0x2f7]==7?5:15;
 return !gh_r406_word(a)&&!a[4]&&!a[5]&&!a[6]&&a[7]==0xae&&a[8]==member&&a[9]==255&&a[10]==7&&!a[11]&&
  q[0]==0xae&&q[1]==member&&!q[2]&&!q[3]&&!gh_r406_word(q+4)&&q[8]==255&&q[9]==7&&!q[10]&&!q[11]?a:NULL;
}
int gh_effect_retired_boss_bank_is_bound(const gh_game_effects*,gh_effect_view,unsigned);
gh_effect_status gh_effect_release_retired_boss_bank(gh_game_effects*,gh_effect_view,unsigned);
int gh_effect_r406_attack_esp_is_bound(const gh_game_effects*,const gh_effect_esp_view*);
int gh_enemy_r406_attack_source(const gh_actor_model*,const gh_effect_create_call*,const gh_effect_create_request*);
gh_effect_status gh_effect_create_r406_attack_0014fb48(gh_effect_create_call*,const gh_effect_create_request*,const gh_actor_model*);
#endif
