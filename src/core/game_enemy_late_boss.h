#ifndef GH_GAME_ENEMY_LATE_BOSS_H
#define GH_GAME_ENEMY_LATE_BOSS_H
#include "game_enemy_row2.h"

/* Distinguish the live request from its bundle selector. In R504 the
 * scripted EM50 shares EM60's bundle but has its own stats and no bar. */
typedef struct {
 uint16_t room,kind,dependency;
 uint8_t stamp,appearance;
 uint32_t flags,scale;
 uint16_t first,base_hp,alternate_hp;
 uint8_t state,bonus_divisor;
 uint8_t selectors[6];
} gh_late_boss;

static inline const gh_late_boss *gh_late_boss_pair(uint16_t room,uint32_t kind,uint32_t dependency)
{
 /* Scale: 42CD00. Base HP: 42CEF0. First pose: 42D4C0, 204954 and
  * 2049FC. Bonus divisors: 203580/2035A0. Zero selects 203578. */
 static const gh_late_boss profiles[]={
  /* R700 delayed SetEm0: original EMS bit31 has been consumed.
   * 203894 supplies2274/2278; 2033B4 has no203578 HP bonus. */
  {0x700,0x276,0x276,0,0,0,0x3fa66666,0x2274,2500,2500,1,0,{2,2,0,0,0,2}},
  {0x401,0x275,0x275,2,1,0x54000000,0x3fa66666,0x23f8,2100,2100,0x96,2,{2,2,0,0,0,2}},
  {0x406,0x256,0x256,0,0,0,0x3f8ccccd,0x25ac,4000,5500,1,1,{2,3,3,1,0,2}},
  {0x806,0x256,0x256,0,0,0x440a0000,0x3f8ccccd,0x25ac,4000,5500,1,1,{2,3,3,1,0,2}},
  {0x504,0x260,0x260,0,0,0x40080000,0x3f800000,0x3038,2500,3500,1,1,{0,2,0,0,2,2}},
  {0x504,0x260,0x250,1,0,0x50100000,0x3f99999a,0x18f0,1000,3000,1,1,{2,2,2,1,2,2}},
  {0x602,0x264,0x264,0,0,0x440a0000,0x3fc00000,0x326c,3400,4500,1,1,{0,0,0,0,0,2}},
  /* R804: appearance 32 -> 20429C, HP 203448, bonus 2035A0. */
  {0x804,0x279,0x279,0,32,0x40080000,0x3f99999a,0x2148,2500,2500,0x98,2,{2,3,2,1,0,1}},
  {0x801,0x26a,0x26a,0,0,0,0x41a00000,0x3d34,12000,12000,0x6b,0,{0,0,0,0,0,2}}
 };
 for(unsigned i=0;i<sizeof(profiles)/sizeof(profiles[0]);i++)
  if(profiles[i].room==room&&profiles[i].kind==kind&&profiles[i].dependency==dependency)return profiles+i;
 return NULL;
}

static inline const gh_late_boss *gh_late_boss_placement(const gh_enemy_request *r,uint16_t room)
{
 if(!r||r->dependency_flags)return NULL;
 /* R401 REL releases appearance-one stamp2 before SetEm0. Original
  * EMS C4080000 has consumed bit31 at295498, leaving44080000. This
  * appearance-zero275 is204A48's native2274/state0, not96/23F8. */
 if (room == 0x401 && r->object_kind == 0x275 && r->dependency_kind == 0x275 && !r->entry_number &&
     !r->appearance && r->flags == 0x44080000u) {
   static const gh_late_boss native275 = {0x401,  0x275, 0x275, 0, 0, 0x44080000,        0x3fa66666,
                                          0x2274, 2100,  2100,  0, 2, {2, 2, 0, 0, 0, 2}};
   return &native275;
 }
 const gh_late_boss *b=gh_late_boss_pair(room,r->object_kind,r->dependency_kind);
 return b&&b->stamp==r->entry_number&&b->appearance==r->appearance&&b->flags==r->flags?b:NULL;
}
#endif
