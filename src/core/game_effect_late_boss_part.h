#ifndef GH_GAME_EFFECT_LATE_BOSS_PART_H
#define GH_GAME_EFFECT_LATE_BOSS_PART_H
#include "game_enemy_actor.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_r704.h"
#include "game_enemy_late_death.h"
#include "game_actor_motion.h"
#include "game_effect_create.h"
#include <string.h>
static inline uint32_t gh_late_part_word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static inline uint16_t gh_late_part_half(const uint8_t*p){uint16_t n;memcpy(&n,p,2);return n;}
/* Only the actual own-resource walking C1 which supplies these literal records. */
static inline unsigned gh_late_boss_part_motion(const gh_actor_model*m)
{
 if(!m||m->native_identity!=m||!m->enemy_entry||!m->work||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 const gh_enemy_entry *e = m->enemy_entry;
 if (gh_enemy_r704_model(m)) {
   const gh_actor_motion *c = m->motion_owner;
   const uint8_t *r = e->resource.bytes;
   /* The two ground turns use the same BD:28 foot emitters as the
    * approach. The alternate airborne pair has no part events. */
   const uint8_t *p = m->root.bytes;
   /*23CF00:3768's single contact;372C/3770 have no effect records.*/
   if (c && gh_late_part_word(p + 0x2f4) == 0x00016c00u && !p[0x17c3] &&
       !(gh_late_part_word(p + 0x16d4) & 0x20000000u) && c->b.model == m && c->b.work == m->work &&
       c->b.resource == r && c->b.resource_bytes == e->resource.file_extent && c->bound && c->complete &&
       c->sequence_valid && c->motion.bytes == r && c->motion.size == c->b.resource_bytes &&
       c->motion.frames == 66 && !c->start_frame_bits && c->blend_frames == 10 && !c->flags &&
       gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0) &&
       c->motion.offset == gh_late_part_word(r + 0x3768) &&
       c->sequence_offset == gh_late_part_word(r + 0x376c) && c->sequence_effect_gate &&
       (p[0x410] & 0x80u) && !memcmp(p + 0x41c, &c->sequence_time, 4))
     return 9;
   if (c && gh_late_part_half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1 && !p[0x17c3] &&
       !(gh_late_part_word(p + 0x16d4) & 0x20000000u) && c->blend_frames == 5 &&
       gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0)) {
     for (unsigned row = 0x3748; row <= 0x3750; row += 8)
       if (c->motion.offset == gh_late_part_word(r + row) &&
           c->sequence_offset == gh_late_part_word(r + row + 4))
         return 6;
   }
   if (c && gh_late_part_word(m->root.bytes + 0x2f4) == 0x93000 && !m->root.bytes[0x17c3] && c->bound &&
       c->complete && c->sequence_valid && c->b.model == m && c->b.work == m->work && c->b.resource == r &&
       c->b.resource_bytes == e->resource.file_extent && !c->flags && c->blend_frames == 3 &&
       gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0) &&
       c->motion.offset == gh_late_part_word(r + 0x37c8) &&
       c->sequence_offset == gh_late_part_word(r + 0x37cc))
     return 6;
   /*2130C8 creep and2133A8 walk share original3734/3738/373C.
    * Their four BD28 part records are authenticated below, including
    * frame, part, mode-1 and pending-C2 receipt; consumers retain the
    * issued source/part identity after this action changes. */
   return c &&
                  (gh_late_part_word(m->root.bytes + 0x2f4) == 0x10500u ||
                   gh_late_part_word(m->root.bytes + 0x2f4) == 0x10600u ||
                   /*213C74/213E14 may already publish the next action.
                    *The unchanged released3734 call still owns its
                    *sampled BD28 queue until this same Move consumes it.*/
                   (!c->sequence_stage && c->sequence_effect_gate && (p[0x410] & 0x80u) &&
                    gh_late_part_half(p + 0x3ae) == 1 && gh_late_part_word(p + 0x3b0) == 0x28bdu &&
                    gh_late_part_word(p + 0x3b4) == UINT32_MAX &&
                    !memcmp(p + 0x41c, &c->sequence_time, 4))) &&
                  !m->root.bytes[0x17c3] && c->bound && c->complete && c->sequence_valid &&
                  c->b.model == m && c->b.work == m->work && c->b.resource == r &&
                  c->b.resource_bytes == e->resource.file_extent && !c->flags && c->blend_frames == 10 &&
                  gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0) &&
                  c->motion.offset == gh_late_part_word(r + 0x3734) &&
                  (c->sequence_offset == gh_late_part_word(r + 0x3738) ||
                   c->sequence_offset == gh_late_part_word(r + 0x373c))
              ? 6u
              : 0u;
 }
 const gh_late_boss *b = gh_late_boss_placement(&e->request, m->work->room);
 if(!b||(b->dependency!=0x260&&b->dependency!=0x264)||m!=&e->initialize.model.model||e->initialize.model.occurrence||
    m->root.bytes!=e->object.view.bytes||gh_late_part_word(m->root.bytes+0x564)!=b->dependency)return 0;
 const gh_actor_motion*c=m->motion_owner;const gh_object_view*r=&e->resource;
 if(gh_late_bound_death(c))return b->dependency==0x264?3:4;
 if(!c||c->b.model!=m||c->b.work!=m->work||c->b.resource!=r->bytes||c->b.resource_bytes!=r->file_extent||
    c->motion.bytes!=r->bytes||c->motion.size!=r->file_extent||!c->bound||!c->complete||!c->sequence_valid||
    !gh_actor_motion_matches_enemy_call(e,c,10,1,0))return 0;
 /*23BFB0 and23CE38 select31C4+8*(draw&3). Only31DC has
  * a frame-zero B8:14 cue; the other three records are empty. */
 const uint8_t *p = m->root.bytes;
 if (b->dependency == 0x260 &&
     (gh_late_part_half(p + 0x2f4) == 0x6b00 || gh_late_part_half(p + 0x2f4) == 0x6c00) && p[0x2f6] == 1 &&
     !p[0x2f7] && !p[0x17c3] && gh_late_part_half(p + 0x54a) && gh_late_part_half(p + 0x54a) < 0x8000 &&
     gh_late_part_word(p + 0x1644) == b->flags && gh_late_part_word(p + 0x1648) == b->dependency &&
     !gh_late_part_word(p + 0x164c) && r->file_extent >= 0x31e4 &&
     c->motion.offset == gh_late_part_word(r->bytes + 0x31dc) &&
     c->sequence_offset == gh_late_part_word(r->bytes + 0x31e0))
   return 5;
 /* 2146C0 turns use two B8:1D foot contacts instead of the walk's four. */
 if (b->dependency == 0x260 && m->work->room == 0x504 && gh_late_part_half(p + 0x2f4) == 0x800 &&
     p[0x2f6] == 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 && c->flags == 2u * p[0x17c3] &&
     c->blend_frames == 5 && r->file_extent >= 0x3078) {
   for (unsigned side = 0; side < 2; side++) {
     const unsigned slot = 0x3068 + 8 * side;
     if (c->motion.offset == gh_late_part_word(r->bytes + slot) &&
         c->sequence_offset == gh_late_part_word(r->bytes + slot + 4))
       return 7 + side;
   }
 }
 const unsigned row=b->dependency==0x260?0x3050:0x3274;
 if(row+8>r->file_extent||c->motion.offset!=gh_late_part_word(r->bytes+row)||
    c->sequence_offset!=gh_late_part_word(r->bytes+row+4))return 0;
 return b->dependency==0x264?1:2;
}
static inline const uint8_t*gh_late_boss_part_record(const gh_actor_model*m)
{
 const unsigned profile=gh_late_boss_part_motion(m);if(!profile)return NULL;
 const gh_actor_motion*c=m->motion_owner;const uint8_t*p=m->root.bytes,*r=c->b.resource;
 const size_t seq=c->sequence_offset,n=c->b.resource_bytes;
 if(seq>n||n-seq<32||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1c]!=1||gh_late_part_half(p+0x3ae)!=1)return NULL;
 const unsigned off=gh_late_part_half(r+seq+0x14),count=gh_late_part_half(r+seq+0x16);
 static const uint8_t death64[36]={255,255,255,255,16,0,0,188,1,25,1,0,255,255,255,255,29,0,0,188,1,35,1,0,0,0,0,0,0,0,0,188,38,255,7,0};
 static const uint8_t death60[12]={0,0,0,0,0,0,0,184,27,255,7,0};
 static const uint8_t wait60[12]={0,0,0,0,0,0,0,184,20,255,7,0};
 static const uint8_t death64alt[24]={255,255,255,255,20,0,0,188,1,25,1,0,255,255,255,255,35,0,0,188,1,35,1,0};
 static const uint8_t em64[24]={255,255,255,255,4,0,0,188,1,35,1,0,255,255,255,255,32,0,0,188,1,25,1,0};
 static const uint8_t em60[48]={255,255,255,255,10,0,0,184,29,25,1,0,255,255,255,255,20,0,0,184,29,21,1,0,255,255,255,255,30,0,0,184,29,25,1,0,255,255,255,255,40,0,0,184,29,21,1,0};
 static const uint8_t em65[48] = {
     255, 255, 255, 255, 14, 0, 0, 189, 40, 24, 1, 0, 255, 255, 255, 255, 38, 0, 0, 189, 40, 18, 1, 0,
     255, 255, 255, 255, 59, 0, 0, 189, 40, 28, 1, 0, 255, 255, 255, 255, 79, 0, 0, 189, 40, 14, 1, 0};
 const uint8_t em65_tail[36]={255,255,255,255,8,0,0,189,40,14,1,0,255,255,255,255,26,0,0,189,40,28,1,0,255,255,255,255,34,0,0,189,40,24,1,0};
 const uint8_t turn60[24] = {255, 255, 255, 255, (uint8_t)(profile == 7 ? 22 : 20),
                             0,   0,   184, 29,  25,
                             1,   0,   255, 255, 255,
                             255, 30,  0,   0,   184,
                             29,  21,  1,   0};
 static const uint8_t wait65[12]={255,255,255,255,6,0,0,189,40,14,1,0};
 const int turning60 = profile == 7 || profile == 8;
 if (turning60 && off != 0x4c)
   return NULL;
 const int tail65=profile==6&&gh_late_part_word(p+0x2f4)==0x93000u;
 const uint8_t *expected = profile==9 ? wait65 : turning60 ? turn60 : profile == 6                                          ? (tail65?em65_tail:em65)
                           : profile == 1                                        ? em64
                           : profile == 2                                        ? em60
                           : profile == 4                                        ? death60
                           : profile == 5                                        ? wait60
                           : c->sequence_offset == gh_late_part_word(r + 0x33ac) ? death64alt
                                                                                 : death64;
 const size_t bytes = profile == 9             ? sizeof(wait65)
                      : turning60              ? sizeof(turn60)
                      : profile == 6           ? (tail65 ? sizeof(em65_tail) : sizeof(em65))
                      : profile == 1           ? sizeof(em64)
                      : profile == 2           ? sizeof(em60)
                      : profile == 4           ? sizeof(death60)
                      : profile == 5           ? sizeof(wait60)
                      : expected == death64alt ? sizeof(death64alt)
                                               : sizeof(death64);
 if (count != bytes / 12 || off < 32 || off > n - seq || bytes > n - seq - off)
   return NULL;
 if (profile == 6 && gh_late_part_half(p + 0x2f4) == 0x800) {
   static const uint8_t frame[2][4] = {{11, 14, 21, 24}, {11, 14, 21, 22}};
   static const uint8_t part[2][4] = {{24, 18, 14, 28}, {28, 14, 18, 24}};
   const unsigned side = seq == gh_late_part_word(r + 0x3754);
   for (unsigned i = 0; i < 4; i++) {
     const uint8_t *a = r + seq + off + 12 * i;
     if (gh_late_part_word(a) != UINT32_MAX || gh_late_part_half(a + 4) != frame[side][i] || a[6] ||
         a[7] != 0xbd || a[8] != 0x28 || a[9] != part[side][i] || gh_late_part_half(a + 10) != 1)
       return NULL;
   }
 } else if (memcmp(r + seq + off, expected, bytes))
   return NULL;
 const uint8_t*q=p+0x3b0;
 for(unsigned i=0;i<count;i++){
  const uint8_t*literal=r+seq+off+12*i;
  const unsigned first=gh_late_part_half(literal+4);
  if(profile>=3&&(!isfinite(c->sequence_time)||!isfinite(c->sequence_window)||c->sequence_window<=0||
    c->sequence_time<first||c->sequence_time>=first+c->sequence_window))continue;
  if(q[0]==literal[7]&&q[1]==literal[8]&&!q[2]&&!q[3]&&
     gh_late_part_word(q+4)==gh_late_part_word(literal)&&q[8]==literal[9]&&q[9]==literal[10]&&!q[10]&&!q[11])return literal;
 }
 return NULL;
}
int gh_enemy_late_boss_part_source(const gh_actor_model *,const gh_effect_create_call *,const gh_effect_create_request *,unsigned part);
gh_effect_status gh_effect_create_late_boss_part_00306900(gh_effect_create_call *,const gh_effect_create_request *,const gh_actor_model *,unsigned part);
#endif
