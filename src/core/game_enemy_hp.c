#include "game_enemy_hp.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_r704.h"
#include <string.h>
#include <math.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
gh_actor_model_status gh_enemy_hp_initialize_00202b88(gh_enemy_hp*s,gh_enemy_entry_tail*t,gh_em_numeric_policy policy){
 if(!s||!t||t->stage!=3||!t->entry||!t->entry->published)return GH_ACTOR_MODEL_ARGUMENT;
 if(policy!=GH_EM_NUMERIC_EXACT&&policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)return GH_ACTOR_MODEL_ARGUMENT;
 if(s->stage&&s->tail!=t)return GH_ACTOR_MODEL_BUSY;
 gh_enemy_entry*e=t->entry;uint8_t*p=e->object.view.bytes;gh_core_save_view save=e->b.save;
 if(s->stage&&s->transform_entry){
  if(s->transform_entry!=e||!save.bytes||save.size<GH_CORE_SAVE_BYTES||
     !gh_enemy_entry_has_registered_transform_resource(e)||
     e->resource.bytes!=s->transform_resource||
     e->resource.file_extent!=s->transform_resource_bytes||
     gh_game_objects_validate_source(s->transform_source.owner,&s->transform_source,
        s->transform_resource,s->transform_resource_bytes))return GH_ACTOR_MODEL_ARGUMENT;
  s->frontier=0x2036b0;e->frontier=s->frontier;
  return GH_ACTOR_MODEL_UNSUPPORTED;
 }
 const int r704=gh_enemy_r704_model(&e->initialize.model.model);
 const int devil=gh_enemy_entry_is_registered_transform(e);
 const int r103=gh_enemy204_is_r103_entry(&e->request,e->b.work->room);
 const int r103_boss=r103&&e->request.entry_number<2;
 const int r104_boss=gh_enemy203_is_boss_entry(&e->request,e->b.work->room);
 const int r202_boss=r104_boss&&e->request.dependency_kind==0x251;
 const int r303_boss=gh_enemy278_is_r303_entry(&e->request,e->b.work->room);
 const int r302_boss=gh_enemy252_is_r302_entry(&e->request,e->b.work->room);
 const int em1f_clone=gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model);
 const int r200=em1f_clone||gh_enemy_is_cem00_placement(&e->request,e->b.work->room)||
    (gh_enemy203_is_r202_entry(&e->request,e->b.work->room)&&e->request.entry_number);
 const int r200_heavy=r200&&e->request.dependency_kind==0x20c;
 const int r604=gh_enemy225_is_r604_entry(&e->request,e->b.work->room);
 if(!save.bytes||save.size<GH_CORE_SAVE_BYTES||(!devil&&!r103&&!r104_boss&&!r200&&(e->request.object_kind!=0x202||
    (e->request.dependency_kind!=0x20a&&!gh_enemy202_is_room_supported_profile(&e->request,e->b.work->room)))))
  return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->stage){p[0x622]=0;unsigned level=p[0x186b];static const uint16_t hp20a[]={148,192,236,296,340,399,444,488};
  static const uint16_t hp200[]={74,96,118,148,170,192,222,244};
  /* Actual42CEF0[220] ->203174, then42D230. 220 takes the zero
   * bonus branch203578; flags1644 belong to the following motion selector. */
  static const uint16_t hp220[]={330,370,420,460,500,540,580,620};
  /*42CEF0[221/222-200]->2031D4/20324C,42D250/270.
   * Their zero-bonus203578 branch rejoins the same difficulty product. */
  static const uint16_t hp221[] = {380, 420, 480, 510, 550, 590, 630, 670};
  static const uint16_t hp222[] = {430, 470, 520, 560, 600, 640, 680, 720};
  /* Original 42CEF0 sends runtime227/228/229 to202C04, then the same
   * 42D110 rank table and elite17C1 flag. Bonus table42D2F0 defaults to0. */
  const uint32_t runtime_dependency=word(p,0x564);
  const int exchange=(gh_enemy_stage5_is_cem00_entry(&e->request,e->b.work->room)&&
    (runtime_dependency==0x22a||runtime_dependency==0x24b))||(gh_enemy_stage4_is_cem00_entry(&e->request,e->b.work->room)&&(runtime_dependency==0x24a||runtime_dependency==0x22c||runtime_dependency==0x22e))||
(runtime_dependency>=0x227&&runtime_dependency<=0x229)||
    (gh_enemy_stage3_is_cem00_entry(&e->request,e->b.work->room)&&
     (runtime_dependency==0x22b||runtime_dependency==0x22f));
  static const uint16_t hp227[]={322,388,455,544,610,677,766,832};
  /* 42CEF0[0x0F] -> 202D9C -> the 42D190 level table. */
  static const uint16_t hp20f[]={37,51,66,81,96,111,125,140};
  /* 202EE8 / 202F58 select 42D1F0 / 42D210. Only the latter goes
   * through 20345C and sets both the elite and status bytes. */
  static const uint16_t hp205[]={111,148,185,222,259,296,333,370};
  static const uint16_t hp206[]={373,500,622,747,871,996,1120,1245};
  const int em06=r200&&runtime_dependency==0x206;
  const int em06_boss=r200&&(runtime_dependency==0x208||runtime_dependency==0x20b||runtime_dependency==0x21c);
  const uint16_t *hp=hp200;
  if(devil)hp=e->b.work->room==0x804&&runtime_dependency==0x221?hp221:
               e->b.work->room==0x804&&runtime_dependency==0x222?hp222:hp220;
  else if(exchange)hp=hp227;
  else if(em06)hp=hp206;
  else if(r200&&runtime_dependency==0x205)hp=hp205;
  else if(e->request.dependency_kind==0x20a||r200_heavy||(r200&&runtime_dependency==0x245))hp=hp20a;
  else if(e->request.dependency_kind==0x20f)hp=hp20f;
  uint32_t value=r604?1500u:r302_boss?(((const uint8_t *)e->b.work)[0x5b1]?1900u:3500u):r303_boss?1250u:r202_boss?(((const uint8_t *)e->b.work)[0x5b1]?1400u:3300u):r104_boss?1000u:r103_boss?580u:level>=2&&level<=8?hp[level-1]:hp[0];
  const int em1f = r200 && runtime_dependency == 0x21f;
  /*42CEF0[1F] ->20339C ->20345C: fixed4000, elite/status;203578 no bonus.*/
  if(em1f){value=4000;p[0x17c1]=1;}
  if (gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room)) {
    /* Original42CEF0,42D110/130/150, zero203578 bonus. */
    static const uint16_t hp225[] = {522, 588, 655, 744, 810, 877, 966, 1032};
    const unsigned rank = level >= 1 && level <= 8 ? level - 1 : 0;
    if (runtime_dependency == 0x225)
      value = hp225[rank];
    else if (runtime_dependency == 0x204)
      value = 1500;
    else if (runtime_dependency != 0x242)
      value = hp227[rank];
    if (runtime_dependency != 0x242)
      p[0x17c1] = 1;
  }
  const int mixed = gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room);
  const int mixed_status = mixed && (runtime_dependency == 0x218 || runtime_dependency == 0x213 || runtime_dependency == 0x217 ||
                                     runtime_dependency == 0x20e || runtime_dependency == 0x211 ||
                                     (runtime_dependency >= 0x270 && runtime_dependency <= 0x274));
  const int mixed_244 = mixed && runtime_dependency == 0x244;
  if (mixed) {
    const unsigned rank = level >= 1 && level <= 8 ? level - 1 : 0;
    if (runtime_dependency == 0x218) {
      /*42CEF0[218-200] ->202ED0: fixed2000, elite/status before difficulty.*/
      value = 2000;
      p[0x17c1] = 1;
    } else if (runtime_dependency == 0x20d)
      value = hp20a[rank];
    else if (runtime_dependency == 0x207)
      value = hp205[rank];
    else if (runtime_dependency == 0x22e || runtime_dependency == 0x22c) {
      value = hp227[rank];
      p[0x17c1] = 1;
    } else if (runtime_dependency == 0x213 || runtime_dependency == 0x217 || runtime_dependency == 0x20e) {
      value = 1250;
      p[0x17c1] = 1;
    } else if (runtime_dependency == 0x211) {
      value = 1660;
      p[0x17c1] = 1;
    } else if (runtime_dependency >= 0x270 && runtime_dependency <= 0x274) {
      static const uint16_t low[] = {530, 600, 420, 350, 660}, high[] = {750, 850, 600, 480, 900};
      value = (level >= 5 ? high : low)[runtime_dependency - 0x270];
    } else if (runtime_dependency == 0x244) {
      value = 1500;
      p[0x17c1] = 1;
    }
  }
  const gh_late_boss *late=gh_late_boss_placement(&e->request,e->b.work->room);
  if(late){
   if(runtime_dependency!=late->dependency)return GH_ACTOR_MODEL_ARGUMENT;
   /* 203054 picks the rank-eight value before the chapter-zero override. */
   value=!((const uint8_t *)e->b.work)[0x5b1]?late->alternate_hp:
      runtime_dependency==0x256&&level==8?5000u:late->base_hp;
  }
  if(r704)value=((const uint8_t *)e->b.work)[0x5b1]?4000u:4600u; /*42CEF0[65]->2030CC.*/
  /* Original203108/20312C/203150 set fixed base HP before the2035CC bonus. */
  if(em06_boss)value=level==4?(runtime_dependency==0x208?1050u:runtime_dependency==0x20b?1220u:1000u):
      runtime_dependency==0x21c&&level==8?1000u:800u;
  /* Actual1FABB0 visits atmostsix equippedA8 bytes whenroomhigh!=0.
   * The 20A and 200 bonus-switch default is 0; no globalplayerHP read occurs. */
  uint8_t equipped=0;if(((uint16_t)e->b.work->room>>8)!=0){unsigned n=save.bytes[0x156];if(n>6)n=6;for(unsigned i=0;i<n;i++)if(save.bytes[0xa8+i])equipped++;}
  if((r704||(late&&late->bonus_divisor)||r103_boss||r104_boss||em06_boss||r303_boss||r302_boss||mixed_244)&&((const uint8_t *)e->b.work)[0x5b1]){
   /* 203604 applies the full equipped-slot and Heat bonus to 250. */
   static const unsigned per_move[]={35,45,50,60,67,75,87,100};
   static const uint32_t heat_factors[]={0x3f4ccccd,0x3f800000,0x3f99999a,0x3fb33333,
       0x3fcccccd,0x3fe66666,0x40000000,0x400ccccd};
   const unsigned rank=level>=1&&level<=8?level-1:0;
   float heat,factor;
   memcpy(&heat,e->b.init->heat+4,4);memcpy(&factor,&heat_factors[rank],4);
   if(policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE||!isfinite(heat)||heat<0||heat>1024){
    s->frontier=0x203604;return GH_ACTOR_MODEL_UNSUPPORTED;
   }
   /* The product of two binary32 significands is exact in binary64.
    * Truncating here gives the same integer as EE ChopZero in this range. */
   const unsigned heat_bonus=(unsigned)((double)heat*(double)factor);
   const unsigned bonus=per_move[rank]*(equipped>1?equipped:0)+heat_bonus;
   value+=r704?bonus:late?bonus/late->bonus_divisor:(r303_boss||mixed_244)?bonus/2:em06_boss?bonus/3:(r104_boss||r302_boss)?bonus:bonus/4;
  }
  if(!(word(save.bytes,0x14)&0x4000000)){unsigned difficulty=save.bytes[0x1f];if(difficulty==0){if(policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE){s->frontier=0x20367c;return GH_ACTOR_MODEL_UNSUPPORTED;}
    /* These supported HP values exactly convert tobinary32; factor3F4CCCCD is
     * 13421773/2^24. ChopZero product andCVT preserve integerfloor:
     * floor(exactproduct) is itself exactly representable. No hostFEnv. */
    value=(uint32_t)(((uint64_t)value*UINT64_C(13421773))>>24);
   }else if(difficulty==2)value+=20;
  }
  if(r704||late||devil||exchange||r103_boss||r104_boss||r200_heavy||em06||em06_boss||r303_boss||r302_boss||r604)p[0x17c1]=1;
  if(r104_boss){uint32_t timer=0x40a00000;memcpy(p+0x54c,&timer,4);}
  p[0x622] = (uint8_t)(r704 || late || devil || r103_boss || r104_boss || em06 || em06_boss || r303_boss ||
                       r302_boss || mixed_status || em1f);
  uint16_t small = (uint16_t)value;
  memcpy(p + 0x548, &small, 2);
  memcpy(p + 0x54a, &small, 2);
  s->tail=t;s->hp=value;s->equipped_count=equipped;s->stage=1;
  if(devil){
   s->transform_entry=e;s->transform_resource=e->resource.bytes;
   s->transform_resource_bytes=e->resource.file_extent;s->transform_source=e->resource.source;
  }
 }
 /* Next original2036B0 begins per-dependency data selection. */
 s->frontier=0x2036b0;e->frontier=s->frontier;return GH_ACTOR_MODEL_UNSUPPORTED;
}
