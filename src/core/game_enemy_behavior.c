#include "game_enemy_behavior.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_r704.h"
#include <string.h>
static uint32_t word(const uint8_t *p,size_t offset){uint32_t value;memcpy(&value,p+offset,4);return value;}
gh_actor_motion_status gh_enemy_behavior_initialize_002064fc(gh_enemy_behavior*s,gh_enemy_timers*timers){
 if(!s||!timers||timers->stage!=2||!timers->nodes||!timers->nodes->solids)return GH_ACTOR_MOTION_ARGUMENT;if(s->stage&&s->timers!=timers)return GH_ACTOR_MOTION_BUSY;
 gh_enemy_entry*e=timers->nodes->solids->shadow->pose->motion->hp->tail->entry;uint8_t*p=e->object.view.bytes;
 const int r104_boss=gh_enemy203_is_boss_entry(&e->request,e->b.work->room);
 const int r103_boss=gh_enemy204_is_r103_entry(&e->request,e->b.work->room)&&e->request.entry_number<2;
 const int em1f_clone=gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model);
 const int r200=em1f_clone||gh_enemy_is_cem00_placement(&e->request,e->b.work->room)||
    (gh_enemy203_is_r202_entry(&e->request,e->b.work->room)&&e->request.entry_number);
 const uint32_t dependency=e->request.dependency_kind;
 const int devil=gh_enemy_entry_has_registered_transform_resource(e);
 if((e->request.object_kind==0x220||dependency==0x220)&&!devil)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->stage){s->timers=timers;
  /* Actual42E8C0[20A-202]→20654C: SBzero17B9. Ghidra'scase3iswrong. */
  const uint32_t runtime_dependency=word(p,0x564);
  const int exchange=runtime_dependency>=0x227&&runtime_dependency<=0x229;
  uint8_t ordinary=e->request.dependency_kind!=0x20a&&!devil;
  p[0x17b9]=exchange?2:devil?3:e->request.dependency_kind==0x200;
  p[0x17b8]=p[0x17bd]=exchange?2:1;p[0x17ba]=p[0x17bc]=exchange?2:ordinary;p[0x17bb]=1;
  if(e->request.dependency_kind==0x20f){
   /* Original 2065A4/206608/20666C/2066C8 clear approach options
    * and leave retreat mode 2 on this dependency. */
   p[0x17b8]=p[0x17ba]=p[0x17bb]=p[0x17bc]=0;
   p[0x17bd]=2;
  }
  if(r104_boss){p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;}
  if(r103_boss){p[0x17b9]=1;p[0x17ba]=2;p[0x17bc]=0;}
  if(r200&&!exchange){
   /* 2064FC uses six independent tables for these behavior selectors. */
   p[0x17b9]=(dependency==0x202||dependency==0x20a)?0:dependency==0x20c?2:1;
   if(dependency==0x21a||dependency==0x20c)p[0x17ba]=p[0x17bc]=0;
   if(dependency==0x20c)p[0x17b8]=p[0x17bd]=2;
   if(dependency==0x208||dependency==0x20b||dependency==0x21c){
    p[0x17b8]=p[0x17bd]=2;p[0x17b9]=3;p[0x17ba]=p[0x17bc]=0;
   }
   if(dependency==0x205||dependency==0x206){
    p[0x17b8]=p[0x17b9]=2;
    p[0x17ba]=p[0x17bc]=0;
    p[0x17bd]=dependency==0x206?2:1;
   }
  }
  if (r200 && dependency == 0x218 && e->b.work->room == 1) {
    /*20670C..206740: only room1 zeros these five selectors.
    * The independent206648 default leaves17BD=1. No extra MT. */
    p[0x17b8] = p[0x17b9] = p[0x17ba] = p[0x17bb] = p[0x17bc] = 0;
  }
  if(gh_enemy_stage3_is_cem00_entry(&e->request,e->b.work->room)||
     gh_enemy278_is_r303_entry(&e->request,e->b.work->room)){
   /* Six independent original selectors use the runtime texture variant. */
   switch(runtime_dependency){
   case 0x200:p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=1;break;
   case 0x205:p[0x17b8]=p[0x17b9]=2;p[0x17ba]=p[0x17bc]=0;p[0x17bd]=1;break;
   case 0x21e:p[0x17b8]=p[0x17b9]=p[0x17bd]=1;p[0x17ba]=p[0x17bc]=0;break;
   case 0x245:p[0x17b8]=p[0x17bd]=1;p[0x17b9]=p[0x17ba]=p[0x17bc]=0;break;
   case 0x22b:p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;break;
   case 0x22f:p[0x17b8]=p[0x17b9]=p[0x17bd]=2;p[0x17ba]=p[0x17bc]=0;break;
   case 0x278:p[0x17b8]=2;p[0x17b9]=3;p[0x17ba]=p[0x17bc]=0;p[0x17bd]=1;break;
   }
  }
  if(gh_enemy_stage5_is_cem00_entry(&e->request,e->b.work->room)){
   /* Six original selector tables, indexed by the runtime dependency. */
   static const struct {
     uint16_t dep;
     uint8_t choice[6];
   } rows[] = {
       {0x201, {1, 1, 1, 1, 1, 1}}, {0x202, {1, 0, 1, 1, 1, 1}}, {0x203, {1, 0, 1, 1, 1, 1}},
       {0x205, {2, 2, 0, 1, 0, 1}}, {0x216, {1, 1, 1, 1, 1, 1}}, {0x21b, {1, 1, 0, 1, 0, 1}},
       {0x242, {1, 2, 2, 1, 1, 1}}, {0x245, {1, 0, 0, 1, 0, 1}}, {0x246, {1, 2, 0, 1, 0, 1}},
       {0x248, {1, 1, 0, 1, 0, 1}}, {0x24c, {1, 1, 0, 1, 0, 1}}, {0x228, {2, 2, 2, 1, 2, 2}},
       {0x229, {2, 2, 2, 1, 2, 2}}, {0x22a, {2, 2, 2, 1, 2, 2}}, {0x24b, {2, 2, 2, 1, 2, 2}},
       {0x22d, {2, 2, 0, 1, 0, 2}},
   };
   for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
     if (runtime_dependency == rows[i].dep)
       memcpy(p + 0x17b8, rows[i].choice, 6);
  }
  if(gh_enemy252_is_r302_entry(&e->request,e->b.work->room)){
   p[0x17b8]=p[0x17bd]=2;p[0x17b9]=3;p[0x17ba]=p[0x17bc]=0;
  }
  if (gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room)) {
    /* 42E8C0/EAC0/ECB0/EEB0/F0A0/F240 use the live dependency.
    * Keep the six separate original selector results, including225/226. */
    static const struct {
      uint16_t dependency;
      uint8_t selectors[6];
    } rows[] = {{0x201, {1, 1, 1, 1, 1, 1}}, {0x216, {1, 1, 1, 1, 1, 1}}, {0x209, {2, 2, 0, 1, 0, 2}},
                {0x20d, {2, 2, 0, 1, 0, 2}}, {0x20f, {0, 0, 0, 0, 0, 2}}, {0x224, {2, 2, 0, 1, 0, 1}},
                {0x225, {1, 2, 0, 1, 2, 2}}, {0x24d, {1, 2, 0, 1, 2, 2}}, {0x226, {2, 2, 0, 0, 0, 1}},
                {0x228, {2, 2, 2, 1, 2, 2}}, {0x22a, {2, 2, 2, 1, 2, 2}}};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (runtime_dependency == rows[i].dependency)
        memcpy(p + 0x17b8, rows[i].selectors, 6);
  }
  if (gh_enemy_r704_model(&e->initialize.model.model)) {
    /* Six tables have distinct lower bounds:202,204,200,204,20F,200. */
    const uint8_t selectors[6] = {0, 0, 0, 0, 0, 2};
    memcpy(p + 0x17b8, selectors, 6);
  }
  /* 2064FC indexes six dependency switches, independent of MD occurrence. */
  const gh_late_boss *late=gh_late_boss_placement(&e->request,e->b.work->room);
  if(late)memcpy(p+0x17b8,late->selectors,sizeof(late->selectors));
  if(gh_enemy278_is_r303_partner(&e->request,e->b.work->room))p[0x17b9]=0; /* Original20654C. */
  if(gh_enemy_stage4_is_cem00_entry(&e->request,e->b.work->room)){
   if(e->request.object_kind==0x210){
    /* Six independent original tables:248/24C ordinary,22C/22E elite. */
    const uint8_t choice=(runtime_dependency==0x22c||runtime_dependency==0x22e)?2:1;
    p[0x17b8]=p[0x17b9]=p[0x17bd]=choice;p[0x17ba]=p[0x17bc]=0;
   }

   if(runtime_dependency==0x24a){p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;}
   else if(runtime_dependency==0x249||runtime_dependency==0x24e){p[0x17ba]=p[0x17bc]=0;}
  }
  if (gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room)) {
    static const struct {
      uint16_t dependency;
      uint8_t choices[6];
    } rows[] = {{0x23a, {2, 2, 2, 1, 2, 2}}, {0x204, {2, 3, 3, 1, 2, 2}}, {0x22b, {2, 2, 2, 1, 2, 2}},
                {0x242, {1, 2, 2, 1, 1, 1}}, {0x243, {1, 2, 2, 1, 0, 1}}, {0x225, {1, 2, 0, 1, 2, 2}},
                {0x24d, {1, 2, 0, 1, 2, 2}},
                /*42E8C0/42EAC0/42ECB0/42EEB0/42F0A0/42F240. */
                {0x20c, {2, 2, 0, 1, 0, 2}}, {0x24f, {2, 3, 0, 1, 0, 2}}};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
      if (runtime_dependency == rows[i].dependency)
        memcpy(p + 0x17b8, rows[i].choices, 6);
  }
  if (gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) {
    static const struct {
      uint16_t dep;
      uint8_t choices[6];
    } rows[] = {
        {0x20d, {2, 2, 0, 1, 0, 2}}, {0x21d, {1, 1, 0, 1, 0, 1}}, {0x22e, {2, 2, 0, 1, 0, 2}},
        {0x207, {2, 2, 0, 1, 0, 1}}, {0x217, {2, 2, 2, 1, 2, 2}}, {0x20e, {2, 1, 0, 1, 0, 2}},
        {0x213, {2, 3, 2, 1, 2, 2}}, {0x211, {2, 2, 0, 0, 0, 2}}, {0x244, {1, 3, 2, 1, 0, 1}},
        {0x21a, {1, 1, 0, 1, 0, 1}}, {0x22c, {2, 2, 0, 1, 0, 2}}, {0x21c, {2, 3, 0, 1, 0, 2}},
        {0x270, {0, 0, 0, 0, 0, 1}}, {0x271, {0, 0, 0, 0, 0, 1}}, {0x272, {0, 0, 0, 0, 0, 1}},
        {0x273, {0, 0, 0, 0, 0, 1}}, {0x274, {0, 0, 0, 0, 0, 1}},
    };
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
      if (runtime_dependency == rows[i].dep)
        memcpy(p + 0x17b8, rows[i].choices, 6);
  }
  if (r200 && runtime_dependency == 0x21f) {
    /* Six original tables select the action-bit conditional arms. */
    const int action = (word(p, 0x16d4) & 0x100000u) != 0;
    p[0x17b8] = p[0x17b9] = p[0x17ba] = p[0x17bd] = action ? 0 : 2;
    p[0x17bb] = action ? 0 : 1;
    p[0x17bc] = 0;
  }
  s->stage=1;
 }
 if (s->stage == 1) {
   unsigned room = (uint16_t)e->b.work->room;
   const gh_enemy_entry *parent = e->transform_owner ? e->transform_owner->parent : NULL;
   const int r804_child = room == 0x804 && devil && dependency >= 0x220 && dependency <= 0x222 &&
                          gh_enemy_entry_is_registered_transform(e) && parent &&
                          parent->request.object_kind == 0x279 &&
                          gh_late_boss_placement(&parent->request, room);
   /* R805's 24F and 20C both reach 206794 before speed selection.
    * 20C also calls 274140 earlier. Both calls set the same bit. */
   const int arrival = room == 0x805 && gh_enemy_stage8_is_cem00_entry(&e->request, room);
   if (r804_child || arrival) {
     /*42F3D0[220/221/222-200]->206778;206794 calls274140
      * only in rooms803..805, before the original speed selection. */
     uint32_t pc = 0;
     const gh_actor_model_status status = gh_enemy_set_no_lost_00274140(&e->initialize.model.model, &pc);
     if (status) {
       s->frontier = pc ? pc : 0x274140;
       return GH_ACTOR_MOTION_UNSUPPORTED;
     }
   }
   if (room >= 0x803 && room <= 0x805 && !r804_child && !arrival && !gh_enemy_mixed_is_cem00_entry(&e->request, room) &&
       !(room == 0x804 && dependency == 0x279 && gh_late_boss_placement(&e->request, room))) {
     s->frontier = 0x274140;
     return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   static const uint32_t factors[] = {0x3f800000, 0x3f99999a, 0x3fb33333, 0x3fcccccd,
                                      0x3ff33333, 0x40066666, 0x40133333, 0x40200000};
   unsigned level = p[0x186b];
   uint32_t speed = level >= 2 && level <= 8 ? factors[level - 1] : factors[0];
   if (r103_boss || r104_boss) {
     uint32_t flags = word(p, 0x16d4) | 0x1000u; /* 274140 */
     memcpy(p + 0x16d4, &flags, 4);
     if (e->request.dependency_kind == 0x214) {
       /* R103 cold setup uses the first rank. Other rank products remain explicit. */
       if (level != 1) {
         s->frontier = 0x2068a8;
         return GH_ACTOR_MOTION_UNSUPPORTED;
       }
       speed = 0x3fc00000;
     }
   }
   if (r200 && (dependency == 0x208 || dependency == 0x20b || dependency == 0x21c || dependency == 0x278)) {
     /* 42F3D0 selects274140; 42F5B0 selects2.0 before the rank product. */
     uint32_t flags = word(p, 0x16d4) | 0x1000u;
     memcpy(p + 0x16d4, &flags, 4);
     speed += 0x00800000u; /* Exact positive finite binary32 multiplication by2. */
   }
   if (gh_enemy252_is_r302_entry(&e->request, e->b.work->room)) {
     uint32_t flags = word(p, 0x16d4) | 0x1000u;
     memcpy(p + 0x16d4, &flags, 4);
     const uint64_t product = (uint64_t)((speed & 0x7fffff) | 0x800000) * UINT64_C(0xa00000);
     const unsigned normalized = (unsigned)(product >> 47);
     speed = ((((speed >> 23) & 0xffu) + 1u + normalized) << 23) |
             ((uint32_t)(product >> (23 + normalized)) & 0x7fffff);
   }
   const uint32_t runtime_dependency = word(p, 0x564);
   if (((gh_enemy_stage5_is_cem00_entry(&e->request, e->b.work->room) ||
         gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room)) &&
        (runtime_dependency == 0x22a || runtime_dependency == 0x24b)) ||
       (gh_enemy_stage4_is_cem00_entry(&e->request, e->b.work->room) &&
        (runtime_dependency == 0x24a || runtime_dependency == 0x22c || runtime_dependency == 0x22e)) ||
       (gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) && runtime_dependency == 0x24d) ||
       (runtime_dependency >= 0x227 && runtime_dependency <= 0x229) || (r200 && dependency == 0x20c) ||
       (gh_enemy_stage3_is_cem00_entry(&e->request, e->b.work->room) &&
        (runtime_dependency == 0x22b || runtime_dependency == 0x22f))) {
     /* Original 227/228/229 branches206828/2068B8/206838 each select1.5
    * before the same rank MUL.S. Preserve the existing explicit integer
    * binary32 reference, including its significand truncation. */
     uint64_t product = (uint64_t)((speed & 0x7fffff) | 0x800000) * UINT64_C(0xc00000);
     unsigned normalized = (unsigned)(product >> 47);
     speed = ((((speed >> 23) & 0xffu) + normalized) << 23) |
             ((uint32_t)(product >> (23 + normalized)) & 0x7fffff);
   }
   if (gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room)) {
     if (runtime_dependency == 0x209)
       speed = 0x3fc00000u;                  /*206BDC skips the rank product.*/
     else if (runtime_dependency == 0x225) { /*206A78:1.65 times the original rank factor.*/
       const uint64_t product = (uint64_t)((speed & 0x7fffffu) | 0x800000u) * UINT64_C(0xd33333);
       const unsigned normalized = (unsigned)(product >> 47);
       speed = ((((speed >> 23) & 0xffu) + normalized) << 23) |
               ((uint32_t)(product >> (23 + normalized)) & 0x7fffffu);
     }
   }
   if (gh_enemy_stage5_is_cem00_entry(&e->request, e->b.work->room) &&
       (runtime_dependency == 0x22d || runtime_dependency == 0x246)) {
     /* Original206A38/206A18:1.5 before the same rank MUL.S. */
     const uint64_t product = (uint64_t)((speed & 0x7fffffu) | 0x800000u) * UINT64_C(0xc00000);
     const unsigned normalized = (unsigned)(product >> 47);
     speed = ((((speed >> 23) & 0xffu) + normalized) << 23) |
             ((uint32_t)(product >> (23 + normalized)) & 0x7fffffu);
   }
   if (gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room)) {
     /* 42F5B0:204 is2.0;23A/22B/243/24D 1.5;225 1.65;242 1.0 times rank. */
     /* 206AFC selects 4.0 for 24F, while 2068A8 selects 1.5 for 20C. */
     if (runtime_dependency == 0x24f)
       speed += 0x1000000u;
     else if (runtime_dependency == 0x204)
       speed += 0x800000u;
     else if (runtime_dependency != 0x242) {
       const uint64_t factor = runtime_dependency == 0x225 ? UINT64_C(0xd33333) : UINT64_C(0xc00000);
       const uint64_t product = (uint64_t)((speed & 0x7fffffu) | 0x800000u) * factor;
       const unsigned normalized = (unsigned)(product >> 47);
       speed = ((((speed >> 23) & 0xffu) + normalized) << 23) |
               ((uint32_t)(product >> (23 + normalized)) & 0x7fffffu);
     }
   }
   if (gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) {
     if (room == 0x803 || runtime_dependency == 0x213 || runtime_dependency == 0x217 ||
         runtime_dependency == 0x20e || runtime_dependency == 0x211 ||
         (runtime_dependency >= 0x270 && runtime_dependency <= 0x274)) {
       uint32_t flags = word(p, 0x16d4) | 0x1000u;
       memcpy(p + 0x16d4, &flags, 4); /*274140 is exactly OR1000.*/
     }
     if (runtime_dependency == 0x211)
       speed = 0x3f800000u; /*206BCC leaves a1=0.*/
     else if (runtime_dependency == 0x244)
       speed += 0x1000000u;
     else if (runtime_dependency == 0x20e || runtime_dependency == 0x217)
       speed += 0x800000u;
     else if (runtime_dependency == 0x213 || runtime_dependency == 0x22e || runtime_dependency == 0x22c) {
       const uint64_t product = (uint64_t)((speed & 0x7fffffu) | 0x800000u) * UINT64_C(0xc00000);
       const unsigned normalized = (unsigned)(product >> 47);
       speed = ((((speed >> 23) & 0xffu) + normalized + (runtime_dependency == 0x213 ? 1u : 0u)) << 23) |
               ((uint32_t)(product >> (23 + normalized)) & 0x7fffffu);
     }
   }
   const gh_late_boss *late = gh_late_boss_placement(&e->request, e->b.work->room);
   if (late) {
     /* 206770 retains bosses except EM6A outside R803..805. These
    * 42F5B0 arms skip the rank product. EM56 rank eight overrides it. */
     if (dependency != 0x26a && dependency != 0x276) {
       uint32_t flags = word(p, 0x16d4) | 0x1000u;
       memcpy(p + 0x16d4, &flags, 4);
     }
     speed = dependency == 0x276 ? 0x3fe66666 /*206C84, no rank product*/
             : dependency == 0x279 ? 0x40800000  /* 206C98, no rank product */
             : dependency == 0x275   ? 0x3f99999a
             : dependency == 0x256 ? (level == 8 ? 0x3fc00000 : 0x3f4ccccd)
                                   : 0x3f800000;
   }
   /*42F5B0[1F] ->206CC0 leaves a1=0:2.0 without rank multiplication.*/
   if(r200 && runtime_dependency==0x21f)speed=0x40000000u;
   if (room == 0x801 || r104_boss)
     speed = 0x3f800000;
   if (r104_boss && dependency == 0x251 && !((const uint8_t *)e->b.work)[0x5b1])
     speed = 0x40133333;
   if (gh_enemy_r704_model(&e->initialize.model.model)) {
     uint32_t flags = word(p, 0x16d4) | 0x1000u;
     memcpy(p + 0x16d4, &flags, 4);
     speed = 0x3f800000u; /*42F5B0[265-200]->206C50, no rank product.*/
   }
   if (devil && e->b.work->room == 0x804 && (dependency == 0x221 || dependency == 0x222)) {
     /*42F5B0:206B4C/206B5C select1.25/1.5, then206CC8
      * multiplies the existing rank factor with EE ChopZero. */
     const uint64_t factor = dependency == 0x221 ? UINT64_C(0xa00000) : UINT64_C(0xc00000);
     const uint64_t product = (uint64_t)((speed & 0x7fffffu) | 0x800000u) * factor;
     const unsigned normalized = (unsigned)(product >> 47);
     speed = ((((speed >> 23) & 0xffu) + normalized) << 23) |
             ((uint32_t)(product >> (23 + normalized)) & 0x7fffffu);
   }
   memcpy(p + 0x76c, &speed, 4);
   s->stage = 2;
 }
 /* 20A skips theoriginalspecialboss Cockpitregistration switch. */
 s->frontier=0x1fe218;e->frontier=s->frontier;return GH_ACTOR_MOTION_UNSUPPORTED;
}
