#include "game_effect_r406_attack.h"
#include "game_effect_r602_bc21.h"
#include "game_effect_em6a.h"
#include "game_esp_create.h"
#include "game_effect_r704_attack.h"
#include "game_effect_r702.h"
#include "game_effect_em6a.h"
#include "game_effect_event_ev14.h"
#include "game_effect_event_curve.h"
#include "game_esp14.h"
#include "game_effect_r704_radial.h"
#include "game_enemy_3031.h"
#include "game_effects_frame.h"
#include "game_effect_exp.h"
#include "game_effect_node.h"
#include "game_ray_query.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static void half(void*p,uint16_t n){memcpy(p,&n,2);}
static gh_effect_status fail(gh_esp_create_call*c,uint32_t f,gh_effect_status e){c->frontier=f;return e;}
static int same(const gh_esp_create_bindings*a,const gh_esp_create_bindings*b){return a->storage.effects==b->storage.effects&&a->storage.esp==b->storage.esp&&a->storage.emitters==b->storage.emitters&&a->storage.esp_bytes==b->storage.esp_bytes&&a->storage.emitter_bytes==b->storage.emitter_bytes&&a->random==b->random&&a->work==b->work&&a->policy==b->policy&&a->globals==b->globals&&a->model_effect==b->model_effect&&a->camera==b->camera&&a->active_camera==b->active_camera&&(a->actors==b->actors||(!a->actors&&b->actors))&&(a->atan_coeff==b->atan_coeff||(!a->atan_coeff&&b->atan_coeff));}
gh_effect_status gh_esp_create_begin_00300e30(gh_esp_create_call*c,unsigned emitter,uint32_t serial){if(!c||emitter>=256||!serial||(c->active&&!c->complete))return GH_EFFECT_ARGUMENT;*c=(gh_esp_create_call){.identity=c,.emitter_slot=emitter,.emitter_serial=serial,.active=1};return GH_EFFECT_OK;}
/* Actual3060B0 uses signed bank and unsigned byte item; <count, not<=.
 * Pointer fields remain removed guesttokens, while metadata borrows the exact
 * immutable bounded table entry. The font specialbank48 is still strict. */
static gh_effect_status texture(gh_esp_create_call*c,int16_t bank,unsigned index,gh_effect_view*out){
 *out=(gh_effect_view){0};if(bank==0x48)return fail(c,0x3060b0,GH_EFFECT_UNSUPPORTED);gh_game_effects*e=c->b.storage.effects;gh_effect_resource*r=NULL;for(unsigned i=0;i<64;i++)if(e->resources[i].kind==bank){r=&e->resources[i];break;}if(!r||!r->tbl0.bytes)return GH_EFFECT_OK;gh_effect_view table=r->tbl0;if(table.size<4)return fail(c,0x3060b0,GH_EFFECT_BOUNDS);uint32_t count=w(table.bytes);if(count>(table.size-4)/4)return fail(c,0x3060b0,GH_EFFECT_BOUNDS);if(index>=count)return GH_EFFECT_OK;uint32_t offset=w(table.bytes+4+(size_t)index*4);if(!offset)return GH_EFFECT_OK;if(offset>=table.size)return fail(c,0x3060b0,GH_EFFECT_BOUNDS);size_t end=table.size;for(unsigned i=0;i<count;i++){uint32_t next=w(table.bytes+4+(size_t)i*4);if(next>offset&&next<end)end=next;}*out=(gh_effect_view){table.bytes+offset,end-offset};return GH_EFFECT_OK;
}
static void flag(uint32_t*value,uint32_t mask,int set){*value=set?*value|mask:*value&~mask;}
static uint32_t random_next(uint8_t*p){uint32_t next=w(p+0x220)*UINT32_C(0x19660d)+UINT32_C(0x3c6ef35f);put(p+0x220,next);return next;}
static float random_signed(uint8_t*p){uint32_t bits=(random_next(p)&0x7fffffu)|0x3f800000u;float value;memcpy(&value,&bits,4);volatile float twice=value+value,zero=twice-2.0f,result=zero-1.0f;return result;}
static float mul(float a,float b){volatile float value=a*b;return value;}
static float add(float a,float b){volatile float value=a+b;return value;}
static float floating(const uint8_t*p){float n;memcpy(&n,p,4);return n;}
static void store_float(uint8_t*p,float n){memcpy(p,&n,4);}
static gh_effect_status source_flags(gh_esp_create_call*c,uint8_t*p,const uint8_t*r,const uint8_t*source){
 /* One atomic native continuation stage; source mutation repair cannot repeat
  * random draws after a later validated-domain rejection. */
 unsigned frames=(unsigned)r[0x12c]*r[0x12d];uint32_t first=w(r),second=w(r+4);if((first&0x1000)&&!frames)return fail(c,0x30142c,GH_EFFECT_UNSUPPORTED);
 uint8_t next[0x400];memcpy(next,p,sizeof(next));half(next+0x23a,(uint16_t)h(source+0x18c));next[0x246]=r[0x12d];next[0x245]=r[0x12c];put(next+0x214,w(r+0x10));put(next+0x218,w(r+0x14));uint32_t bits=w(next+0x11c);
 if((first&0x200)||(int8_t)r[0xbe]==-4){bits&=0xfe7fffffu;put(next+0x114,0);}else {put(next+0x210,w(r+8));flag(&bits,0x80000000u,first&0x80000);flag(&bits,0x40000000u,first&0x40000);flag(&bits,0x20000000u,first&0x20000);bits|=0x1000000u;}
 flag(&bits,0x100000u,first&0x100);flag(&bits,0x80000u,first&8);flag(&bits,0x1000u,first&1);flag(&bits,0x800u,second&0x4000000u);flag(&bits,0x400u,second&0x2000000u);flag(&bits,0x200u,second&0x1000000u);if(!(second&0x2000u))flag(&bits,0x100u,w(source+0x114)&0x1000000u);if(w(source+0x1e8)&0x40u)bits&=~0x100u;flag(&bits,0x80u,second&0x80000u);
 flag(&bits,0x10000000u,(first&0x800000u)?(random_next(next)&1):(first&0x4000));flag(&bits,0x8000000u,(first&0x400000u)?(random_next(next)&1):(first&0x2000));next[0x103]=r[0xbf];flag(&bits,0x4000000u,first&0x200000);flag(&bits,0x2000000u,first&0x100000);put(next+0x11c,bits);next[0x23f]=next[0x23e]=r[0x130];store_float(next+0x240,(float)r[0x130]);
 if(first&0x1000)next[0x244]=(uint8_t)(random_next(next)%frames);else {int index=(int8_t)r[0x12f];next[0x244]=(uint8_t)(index<0||index>=(int)frames?0:index);}next[0x2a0]=(int8_t)r[0x2c9]>0?r[0x2c9]:(uint8_t)frames;uint16_t mode=w(source+0x1e4)?(uint16_t)h(source+0x1e4):(uint16_t)h(r+0xc);half(next+0x238,mode?mode:0xffffu);next[0x140]=r[0x290];memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
/* ESP10's group1 children retain its explicit world scale. They have
 * no actor scale provider: authenticate the original final-event group. */
static int final_world_nested_scale(const gh_esp_create_call*c,const gh_effect_emitter_view*v)
{
 if(!v||!v->payload||v->payload_size!=0x260||v->actor||v->selector||v->model||v->part||
    w(v->payload+0x18c)!=0xe0006u||w(v->payload+0x110)!=UINT32_MAX||
    !v->record.bytes||v->record.size!=0x2f0||w(v->record.bytes+0x134)!=0x10000u||
    w(v->record.bytes+0x2a0)||v->record.bytes[0xbe]!=0xff)return 0;
 gh_effect_view est;if(gh_effect_est_at_00306030(c->b.storage.effects,6,14,&est)||!est.bytes)return 0;
 const unsigned count=w(est.bytes+4);
 if((count!=47&&count!=29)||est.size!=16+count*0x2f0)return 0;
 const unsigned first=count==47?9:4,last=count==47?30:8;
 for(unsigned i=first;i<=last;i++)if(v->record.bytes==est.bytes+16+i*0x2f0)return 1;
 return 0;
}
static int authored_actor_scale(const gh_esp_create_call *c,float scale)
{
 if(scale==1.0f)return 1;
 gh_effect_emitter_view emitter;
 if(!isfinite(scale)||scale<=0||
    gh_effect_create_emitter_at(c->b.storage.effects,c->emitter_slot,&emitter)||
    emitter.serial!=c->emitter_serial)return 0;
 /* 2A86A0 carries the original actor scale for each mirrored knockdown row. */
 const int mirrored_knockdown=(w(emitter.payload+0x1e8)&0x80u)&&
    gh_effect_knockdown_emitter_is_bound(&emitter);
 return gh_effect_r501_cannon_emitter_is_bound(c->b.storage.effects,&emitter) ||
        gh_effect_r501_ship_root_emitter_is_bound(c->b.storage.effects,&emitter) ||
        gh_effect_r702_wave_emitter_is_bound(c->b.storage.effects, &emitter) ||
        final_world_nested_scale(c, &emitter) ||
        gh_effect_ev6b_world10_child_scale_bound(c->b.storage.effects,&emitter) || mirrored_knockdown ||
        gh_effect_em00_attack_emitter_is_bound(&emitter) ||
        gh_effect_stamp19_attack_part_is_bound(&emitter) ||
        gh_effect_r200_attack_emitter_is_bound(c->b.storage.effects, &emitter) ||
        gh_effect_r101_weapon_emitter_is_bound(&emitter) ||
        gh_effect_player_attachment_emitter_is_bound(&emitter) ||
        gh_effect_enemy_light_emitter_is_bound(c->b.storage.effects, &emitter) ||
        gh_effect_devil_emitter_is_bound(c->b.storage.effects, &emitter) ||
        (gh_effect_registered_object_root_emitter_is_bound(c->b.storage.effects, &emitter) ||
         (gh_effect_em03_emitter_is_bound(c->b.storage.effects, &emitter) ||
          (gh_effect_r500_drinking_emitter_is_bound(c->b.storage.effects, &emitter) ||
           gh_effect_em6a_entry_emitter_is_bound(&emitter))) ||
         gh_effect_registered_object_emitter_is_bound(c->b.storage.effects, &emitter));
}
/* The child was certified at allocation against the original R400 ROOM1 /
 * EV40 / EV5C EST and canonical model part. Reuse that issuance in ESP14 Init;
 * current event clocks and actor actions are not its source identity. */
static int ev40_ev5c_initial_scale(gh_esp_create_call *c, uint8_t *p, const gh_effect_emitter_view *emitter)
{
  gh_effect_esp_view child;
  if (gh_effect_create_esp_at(c->b.storage.effects, c->slot, &child) || child.serial != c->serial ||
      child.payload != p || child.emitter_slot != c->emitter_slot ||
      child.emitter_serial != c->emitter_serial || child.record.bytes != emitter->record.bytes ||
      child.record.size != emitter->record.size || child.actor != emitter->actor ||
      child.selector != emitter->selector)
    return 0;
  return gh_effect_ev40_ev5c_esp14_scale_is_bound(c->b.storage.effects, &child);
}
static gh_effect_status initial_scale(gh_esp_create_call*c,uint8_t*p,const gh_effect_emitter_view *emitter){
 const uint8_t *r=emitter->record.bytes,*source=emitter->payload;
 const int world_warp=r[0x133]==0x12&&!emitter->actor&&!emitter->selector&&!emitter->model&&!emitter->part&&
    gh_effect_event_curve_bound(c->b.storage.effects,w(source+0x18c),w(source+0x110),emitter->record);
 const int event_scale=world_warp||(h(source+0x18c)==6&&r[0x133]==0&&
    (gh_effect_event_part_is_bound(emitter->record,emitter->actor,emitter->selector)||
     (!emitter->actor&&!emitter->selector&&!emitter->model&&!emitter->part&&
      gh_effect_event_curve_bound(c->b.storage.effects,w(source+0x18c),w(source+0x110),emitter->record))));
 const int roulette_scale=((w(source+0x18c)==0x00390000u&&r[0x133]==0&&r[0xbe]==0)||
    (w(source+0x18c)==0x00240000u&&r[0x133]==0x15&&r[0xbe]==10&&w(r)==0x1ebe4010u))&&
    gh_effect_player_attachment_emitter_is_bound(emitter);
 if(r[0x290]==1&&(gh_effect_r003_esp08_row(emitter->record)||event_scale||roulette_scale||ev40_ev5c_initial_scale(c,p,emitter))){
  /* 301648–301878 scale mode1 seeds the local transform from the first
   * authored scale key and the curve magnitude from two RNG draws. */
  for(unsigned offset=0x18;offset<=0x44;offset+=4)
   if(!isfinite(floating(r+offset)))return fail(c,0x301648,GH_EFFECT_UNSUPPORTED);
  const float scale=floating(source+0x1e0);
  if(scale!=1.0f||w(p+8)||w(p+0x10))return fail(c,0x301648,GH_EFFECT_UNSUPPORTED);
  uint8_t next[0x400];
  memcpy(next,p,sizeof(next));
  float local[2]={mul(floating(r+0x18),floating(r+0x2c)),mul(floating(r+0x1c),floating(r+0x2c))};
  float x=add(floating(r+0x18),mul(floating(r+0x20),random_signed(next)));
  float y=add(floating(r+0x1c),mul(floating(r+0x24),random_signed(next)));
  if(r[1]&0x80u){local[1]=local[0];y=x;}
  if(!isfinite(local[0])||!isfinite(local[1])||!isfinite(x)||!isfinite(y))
   return fail(c,0x301648,GH_EFFECT_UNSUPPORTED);
  if(local[0]==0.0f&&local[1]==0.0f){uint32_t tiny=0x3727c5ac;memcpy(local,&tiny,4);local[1]=local[0];}
  next[0x16]=0;put(next+0x90,w(next+0x90)&~1u);
  memcpy(next+0x20,local,sizeof(local));put(next+0x28,0x3f800000u);
  put(next+0x11c,w(next+0x11c)|0x400000u);memcpy(next+0x14c,r+0x28,0x20);
  store_float(next+0x144,x);store_float(next+0x148,y);
  memcpy(p,next,sizeof(next));
  return GH_EFFECT_OK;
 }
 if(r[0x290]!=2)return fail(c,0x301648,GH_EFFECT_UNSUPPORTED);
 const float scale=floating(source+0x1e0);
 if(!authored_actor_scale(c,scale))return fail(c,0x301554,GH_EFFECT_UNSUPPORTED);
 for(unsigned offset=0x18;offset<=0x34;offset+=4)
  if(!isfinite(floating(r+offset)))return fail(c,0x3014b4,GH_EFFECT_UNSUPPORTED);
 uint8_t next[0x400];memcpy(next,p,sizeof(next));
 float x=add(floating(r+0x18),mul(floating(r+0x20),random_signed(next)));
 float y=add(floating(r+0x1c),mul(floating(r+0x24),random_signed(next)));
 memcpy(next+0x14c,r+0x28,16);memcpy(next+0x15c,r+0x38,8);
 if(scale!=1.0f){
  x=mul(x,scale);y=mul(y,scale);
  for(unsigned offset=0x14c;offset<=0x150;offset+=4){
   const float value=mul(floating(next+offset),scale);
   if(!isfinite(value))return fail(c,0x301554,GH_EFFECT_UNSUPPORTED);
   store_float(next+offset,value);
  }
  for(unsigned offset=0x15c;offset<=0x15e;offset+=2){
   const float value=mul((float)(int16_t)h(next+offset),scale);
   if(!isfinite(value)||value< -2147483648.0f||value>=2147483648.0f)
       return fail(c,0x301554,GH_EFFECT_UNSUPPORTED);
   half(next+offset,(uint16_t)(int32_t)value);
  }
 }
 if(!isfinite(x)||!isfinite(y))return fail(c,0x3014b4,GH_EFFECT_UNSUPPORTED);
 if(r[1]&0x80u)y=x;
 store_float(next+0x144,x);store_float(next+0x148,y);
 half(next+0x164,0);half(next+0x166,0);
 if(x==0&&y==0){uint32_t tiny=0x3727c5ac;memcpy(&x,&tiny,4);y=x;}
 /* 2B61D8 invalidates actual local/world cache before XYZ copy; W unchanged. */
 if(w(next+8)||w(next+0x10))return fail(c,0x2b6370,GH_EFFECT_UNSUPPORTED);next[0x16]=0;put(next+0x90,w(next+0x90)&~1u);store_float(next+0x20,x);store_float(next+0x24,y);put(next+0x28,0x3f800000u);memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
static float random_range(uint8_t*p,float minimum,float maximum){float half=mul(add(maximum,-minimum),0.5f),midpoint=add(minimum,half);float product=mul(half,random_signed(p));return add(product,midpoint);}
static gh_effect_status initial_transform(gh_esp_create_call*c,uint8_t*p,const gh_effect_emitter_view*emitter){
 const uint8_t *r=emitter->record.bytes,*source=emitter->payload;
 if(r[0x291]>1||r[0x292]>1)return fail(c,0x30187c,GH_EFFECT_UNSUPPORTED);int part=(int8_t)r[0xbe],override=(int8_t)source[0x1ec];if(override>=-3&&override!=-1)part=override;/* With source bit 23 set, screen-space rows keep their authored origin. */if(part==-4&&!(w(r+4)&0x800000u))return fail(c,0x301bf8,GH_EFFECT_UNSUPPORTED);
 /* 301964 and 301B40 read only the active variation operands. The
  * authored EL10 trail uses a non-float sentinel in velocity W at +60. */
 for(unsigned offset=0x48;offset<=0x90;offset+=4){
  if(offset==0x60||(offset>=0x6c&&offset<=0x78&&!r[0x292])||
     (offset==0x90&&!r[0x291]))continue;
  if(!isfinite(floating(r+offset)))return fail(c,0x30187c,GH_EFFECT_UNSUPPORTED);
 }
 const float scale = floating(source + 0x1e0);
 if (!authored_actor_scale(c, scale) ||
     (scale != 1.0f && part < 0 && !final_world_nested_scale(c, emitter) &&
      !gh_effect_ev6b_world10_child_scale_bound(c->b.storage.effects,emitter) &&
      /* R501 5418 supplies a world-space impact at twice the authored size. */
      !(part == -1 && scale == 2.0f && gh_effect_r501_cannon_emitter_is_bound(c->b.storage.effects, emitter)) &&
      !gh_effect_r702_wave_emitter_is_bound(c->b.storage.effects, emitter) &&
      !gh_effect_r704_esp10_nested_emitter_bound(c->b.storage.effects, emitter) &&
      !gh_effect_r704_actor_root_emitter_bound(c->b.storage.effects, emitter) &&
      /*301D00..301D34 applies the original configuration scale to the
       *actor-root FE row too.58:9A keeps its captured EST hashes and
       *registered EM26 resource epoch through the common root owner. */
      !(part == -2 && w(source + 0x18c) == 0x9a0058u &&
        gh_effect_registered_object_root_emitter_is_bound(c->b.storage.effects, emitter))))
   return fail(c, 0x301cf4, GH_EFFECT_UNSUPPORTED);
 if (w(p + 8) || w(p + 0x10))
   return fail(c, 0x2b6370, GH_EFFECT_UNSUPPORTED);
 uint8_t next[0x400];memcpy(next,p,sizeof(next));float angles[3],velocity[3],position[3];memcpy(angles,r+0x48,12);memcpy(velocity,r+0x54,12);memcpy(position,r+0x7c,12);uint32_t first=w(r);int mirrored=(source[0x1e8]&0x80u)!=0;
 if(!r[0x292]){float variation=random_range(next,floating(r+0x64),floating(r+0x68));for(unsigned axis=0;axis<3;axis++)if(first&(0x40u>>axis))angles[axis]=add(angles[axis],variation);}else {for(unsigned axis=0;axis<3;axis++)angles[axis]=add(angles[axis],mul(random_signed(next),floating(r+0x64+axis*4)));for(unsigned axis=0;axis<3;axis++)velocity[axis]=add(velocity[axis],mul(random_signed(next),floating(r+0x70+axis*4)));}
 if(mirrored){velocity[1]=-velocity[1];velocity[2]=-velocity[2];angles[1]=-angles[1];angles[2]=-angles[2];}
 if(!r[0x291]){for(unsigned axis=0;axis<3;axis++)if(first&(UINT32_C(0x80000000)>>axis))position[axis]=add(position[axis],random_range(next,floating(r+0x88),floating(r+0x8c)));}else for(unsigned axis=0;axis<3;axis++)position[axis]=add(position[axis],mul(random_signed(next),floating(r+0x88+axis*4)));
 if(w(r+4)&0x200000u){
  const int collateral=part==-1&&scale==1.0f&&!emitter->actor&&!emitter->selector&&
     !emitter->model&&!emitter->part&&
     (gh_effect_core_radial_record_bound(c->b.storage.effects,emitter->record)||
      gh_effect_event_radial_record_bound(c->b.storage.effects,emitter->record)||
      gh_effect_ambient_position_bound(c->b.storage.effects,w(source+0x18c),emitter->record));
  const int ev21_trail=r[0x133]==0x1f&&w(source+0x18c)==0xa0006u&&w(r+0x2a0)==0x6100000u&&w(r+0x18c)==0x01020600u;
  const int ev29_trail=r[0x133]==0x1f&&w(source+0x18c)==0xd0006u&&w(r+0x2a0)==0x6200000u&&w(r+0x18c)==0x600u;
  const int event_spark=(!r[0x133]||ev21_trail||ev29_trail)&&h(source+0x18c)==6&&emitter->actor&&!emitter->selector&&
     (ev21_trail||ev29_trail||gh_effect_event_ev14_el5a_row(emitter->record))&&
     (gh_effect_event_part_is_bound(emitter->record,emitter->actor,NULL)||
      gh_effect_event_without_part_is_bound(emitter->record,emitter->actor,NULL));
  const int roulette_release=w(emitter->payload+0x18c)==0x002e0000u&&
      gh_effect_roulette_release_radial_row(emitter->record)&&
      gh_effect_player_attachment_emitter_is_bound(emitter);
  uint32_t f=0;
  const int ev22_radial=w(source+0x18c)==0x000a0006u&&part>=0&&!r[0x133]&&
     w(r+0x2a0)==0x06100000u&&emitter->actor&&!emitter->selector&&
     gh_effect_event_part_is_bound(emitter->record,emitter->actor,NULL);
  /* EM30 room2 uses the same original bit21 position wave on part20. */
  const int transform =
      gh_effect_ev28_world_radial(c->b.storage.effects,w(source+0x18c),emitter->record) ||
      gh_effect_em60_impact_emitter_is_bound(c->b.storage.effects,emitter) ||
      gh_effect_r704_radial_emitter_bound(c->b.storage.effects,emitter) ||
      /*AA04 rows12..15: real attached part0 radial sprites. The
       * source predicate includes the issued R302 slot/part/epoch and
       * complete16-row EST hashes; this does not admit arbitrary type0.*/
      (w(source + 0x18c) == 0x000400aau && part == 0 && !r[0x133] && w(r + 4) == 0x00e00000u &&
       gh_effect_em03_emitter_is_bound(c->b.storage.effects, emitter)) ||
      (w(source + 0x18c) == 0x1500a8u && part == 0 && (w(r + 4) & 0x200000u) &&
       gh_effect_registered_object_emitter_is_bound(c->b.storage.effects, emitter)) ||
      gh_effect_r501_ship_root_emitter_is_bound(c->b.storage.effects, emitter) ||
      gh_enemy3031_em30_emitter_bound(c->b.storage.effects, emitter) ||
      gh_effect_r702_wave_emitter_is_bound(c->b.storage.effects, emitter) || ev22_radial ||
      (w(source+0x18c)==0x10001u && part==-1 && !r[0x133] && emitter->actor &&
       gh_effect_event_actor_root_is_bound(emitter->record,emitter->actor,emitter->selector)) ||
      (!r[0x133] && h(source + 0x18c) == 0xcd &&
       gh_effect_em03_emitter_is_bound(c->b.storage.effects, emitter)) ||
      gh_effect_final_radial_bound(c->b.storage.effects, w(source + 0x18c), emitter->record, emitter->actor,
                                   emitter->selector) ||
      (w(source + 0x18c) == 0x00010058u && part == 0) || (w(source + 0x18c) == 0x003d0058u && part >= 0) ||
      ((w(source + 0x18c) == 0x000600c2u || w(source + 0x18c) == 0x000a00c2u ||
        w(source + 0x18c) == 0x000b00c2u || w(source + 0x18c) == 0x001d00c2u ||
        w(source + 0x18c) == 0x001e00c2u || w(source + 0x18c) == 0x000f00c2u ||
        w(source + 0x18c) == 0x002000c2u) &&
       part == 0 && r[0x133] == 4 && gh_effect_em6a_entry_emitter_is_bound(emitter));
  gh_effect_status status=transform?
     gh_effect_transform_position_00301c20(next,c->b.storage.effects,emitter,mirrored,scale,position,&f):
     (r[0x133]==9||r[0x133]==8||gh_effect_player_stun_row(emitter->record)||collateral||roulette_release||event_spark||
      (r[0x133]==0x20&&w(source+0x18c)==0x10001u&&
       (gh_effect_event_without_part_is_bound(emitter->record,emitter->actor,emitter->selector)||
        (!emitter->actor&&!emitter->selector&&gh_effect_r806_row_is_bound(c->b.storage.effects,emitter->record,4)))))?
     gh_effect_position_init_scaled_00301c20(next,emitter->record,mirrored,scale,position,&f):
     gh_esp14_position_init_00301c20(next,emitter->record,mirrored,position,&f);
  if(status)return fail(c,f?f:0x301c20,status);
 }
 else if(mirrored){position[0]=-position[0];store_float(next+0x26c,-floating(next+0x26c));}if(scale!=1.0f){
  for(unsigned axis=0;axis<3;axis++)position[axis]=mul(position[axis],scale);
  const float radial=mul(floating(next+0x26c),scale);
  if(!isfinite(radial))return fail(c,0x301cf4,GH_EFFECT_UNSUPPORTED);
  store_float(next+0x26c,radial);
 }for(unsigned axis=0;axis<3;axis++)if(!isfinite(angles[axis])||!isfinite(velocity[axis])||!isfinite(position[axis]))return fail(c,0x301d80,GH_EFFECT_UNSUPPORTED);
 memcpy(next+0x178,velocity,12);next[0x16]=0;put(next+0x90,w(next+0x90)&~1u);memcpy(next+0x30,angles,12);memcpy(next+0x40,position,12);memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
static gh_effect_status initial_direction(gh_esp_create_call*c,uint8_t*p,const uint8_t*r,const uint8_t*source){
 unsigned mode=r[0x28f]<2?r[0x28f]:0;
 const float scale=floating(source+0x1e0);
 if(mode){for(unsigned offset=0x94;offset<=0xb8;offset+=4)if(!isfinite(floating(r+offset)))return fail(c,0x302060,GH_EFFECT_UNSUPPORTED);if(!authored_actor_scale(c,scale))return fail(c,0x302060,GH_EFFECT_UNSUPPORTED);uint8_t next[0x400];memcpy(next,p,sizeof(next));next[0x141]=1;const unsigned variation[]={0xa0,0xa8,0xac};for(unsigned axis=0;axis<3;axis++){float v=mul(add(floating(r+0x94+axis*4),mul(floating(r+variation[axis]),random_signed(next))),scale);if(!isfinite(v))return fail(c,0x302060,GH_EFFECT_UNSUPPORTED);if(!axis&&(source[0x1e8]&0x80u))v=-v;store_float(next+0x124+axis*4,v);}put(next+0x130,w(r+0xa4));float x=mul(floating(r+0xb0),scale);if(source[0x1e8]&0x80u)x=-x;store_float(next+0x134,x);for(unsigned j=0;j<2;j++){float value=mul(floating(r+0xb4+4*j),scale);if(!isfinite(value))return fail(c,0x302060,GH_EFFECT_UNSUPPORTED);store_float(next+0x138+4*j,value);}memcpy(p,next,sizeof(next));return GH_EFFECT_OK;}

 /* Actual R100 first ambient: zero input direction AND zero perturbation.
  * Both original101E28 lengths are genuinely0; the <=0 branches retain
  * initializedVF0.xyz. Random calls still occur, even multiplying zero. */
 for(unsigned axis=0;axis<3;axis++)if(floating(r+0x94+axis*4)!=0)return fail(c,0x101e28,GH_EFFECT_UNSUPPORTED);if(floating(r+0xac)!=0)return fail(c,0x101e28,GH_EFFECT_UNSUPPORTED);
 for(unsigned offset=0xa0;offset<=0xb0;offset+=4)if(!isfinite(floating(r+offset)))return fail(c,0x300ef8,GH_EFFECT_UNSUPPORTED);
 if(!authored_actor_scale(c,scale))return fail(c,0x300ef8,GH_EFFECT_UNSUPPORTED);
 uint8_t next[0x400];memcpy(next,p,sizeof(next));next[0x141]=(uint8_t)mode;uint32_t first=w(r);for(unsigned axis=0;axis<3;axis++)if(first&(UINT32_C(0x10000000)>>axis))(void)random_signed(next);float speed=add(floating(r+0xa0),mul(floating(r+0xb0),random_signed(next)));if(!isfinite(speed))return fail(c,0x300ef8,GH_EFFECT_UNSUPPORTED);for(unsigned axis=0;axis<3;axis++)store_float(next+0x124+axis*4,mul(0.0f,speed));if(source[0x1e8]&0x80u)store_float(next+0x124,-floating(next+0x124));put(next+0x130,w(r+0xa4));store_float(next+0x138,mul(floating(r+0xa8),scale));memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
static float random_unit(uint8_t*p){uint32_t bits=(random_next(p)&0x7fffffu)|0x3f800000u;float n;memcpy(&n,&bits,4);return add(n,-1.0f);}
static gh_effect_status initial_colour(gh_esp_create_call*c,uint8_t*p,const uint8_t*r,const uint8_t*source){
 unsigned mode=r[0x293];
 if(mode>1)return fail(c,0x302150,GH_EFFECT_UNSUPPORTED);
 const uint32_t tag=w(source+0x18c);
 const int ev07_child=mode==1&&(tag==0x00010001u||tag==0x00020001u||tag==0x000d0006u||tag==0x00070006u)&&
    w(source+0x110)==UINT32_MAX&&source[0x214]==1&&w(r)==0x1ece0010u&&
    w(r+4)==0x00800000u&&w(r+0x134)==0x00010000u&&r[0xbe]==0xff;
 uint8_t tint[4];
 int tinted=0;
 for(unsigned j=0;j<4;j++){
  const float channel=floating(source+0x1d0+j*4);
  if(channel!=1.0f){
   if(!ev07_child||!isfinite(channel)||channel<0.0f||channel>1.0f)
    return fail(c,0x30221c,GH_EFFECT_UNSUPPORTED);
   tinted=1;
  }
  tint[j]=(uint8_t)nearbyintf(mul(channel,255.0f));
 }
 if(w(r+4)&0x4000u)return fail(c,0x3022a4,GH_EFFECT_UNSUPPORTED);
 float base[4];for(unsigned j=0;j<3;j++)base[j]=floating(r+(mode?0xc4:0xe8)+j*4);base[3]=floating(r+(mode?0xd0:0xc8));float variation=floating(r+0x124);for(unsigned j=0;j<4;j++)if(!isfinite(base[j]))return fail(c,0x302150,GH_EFFECT_UNSUPPORTED);if(!isfinite(variation))return fail(c,0x3022d8,GH_EFFECT_UNSUPPORTED);
 uint8_t next[0x400];memcpy(next,p,sizeof(next));if(tinted){next[0x186]|=1;memcpy(next+0x20c,tint,4);}
 next[0x187]=(uint8_t)mode;float result[4];memcpy(result,base,sizeof(result));if(!mode){float random[4];for(unsigned j=0;j<3;j++)random[j]=random_unit(next);random[3]=1.0f;float inverse=add(1.0f,-variation);for(unsigned j=0;j<4;j++){result[j]=add(mul(random[j],variation),mul(base[j],inverse));if(!isfinite(result[j]))return fail(c,0x3022d8,GH_EFFECT_UNSUPPORTED);}store_float(next+0x208,variation);memcpy(next+0x1f8,result,16);}else put(next+0x208,0);memcpy(next+0x188,result,16);
 if(!mode){memcpy(next+0x198,r+0xc4,0x60);memcpy(next+0x1bc,result,12);}else memcpy(next+0x198,r+0xc4,0x30);memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
static gh_effect_status finish_source(gh_esp_create_call*c,uint8_t*p,const uint8_t*r){
 if(w(p+0x114))return fail(c,0x30273c,GH_EFFECT_UNSUPPORTED);if(!isfinite(floating(r+0x138)))return fail(c,0x302684,GH_EFFECT_UNSUPPORTED);uint8_t next[0x400];memcpy(next,p,sizeof(next));next[0x247]=r[0x129];next[0x24a]=r[0x134];next[0x24b]=r[0x135];half(next+0x276,(uint16_t)h(r+0x2ca));put(next+0x254,w(r+0x138)^0x80000000u);if(w(r)&0x1000000u){if(random_signed(next)>0)for(unsigned j=0;j<3;j++)store_float(next+0x178+j*4,-floating(next+0x178+j*4));}memcpy(p,next,sizeof(next));return GH_EFFECT_OK;
}
static float divide(float a,float b){volatile float n=a/b;return n;}
static gh_effect_status initialize_type6(gh_esp_create_call*c,uint8_t*p){
 gh_effects_frame_globals*g=c->b.globals;if(!g||!g->initialized)return fail(c,0x2e8038,GH_EFFECT_ARGUMENT);gh_effect_status status=gh_effect_create_bind_frame_globals(c->b.storage.effects,g);if(status)return fail(c,0x2e8038,status);
 unsigned count=w(p+0x2bc);if(!count||count>32)return fail(c,0x2e8038,GH_EFFECT_ARGUMENT);float radius=floating(p+0x2b4),variance=radius==0?25.0f:mul(radius,radius);if(!(variance>0)||!isfinite(variance))return fail(c,0x2e8038,GH_EFFECT_UNSUPPORTED);
 float spacing=floating(p+0x2b8);if(spacing==0)spacing=1.0f;if(!isfinite(spacing))return fail(c,0x2e8168,GH_EFFECT_UNSUPPORTED);
 /* Original pure synchronous numerical calls have no yield. Compute bounded
  * complete output before publishing to shared arrays; invalid domains never
  * expose a half-normalized kernel. Preserve all original unused tailwords. */
 uint32_t weights[32],offsets[32];float sum=0,distance=0;offsets[0]=0;
 for(unsigned i=0;i<count;i++){float exponent=divide(mul((float)(i*i),-.5f),variance),weight;uint32_t frontier=0;status=gh_effect_exp_reference_003a1c78(exponent,&weight,c->b.policy,&frontier);if(status)return fail(c,frontier?frontier:0x3a1c78,status);memcpy(weights+i,&weight,4);sum=add(sum,i?add(weight,weight):weight);}
 if(!(sum>0)||!isfinite(sum))return fail(c,0x2e8038,GH_EFFECT_UNSUPPORTED);for(unsigned i=0;i<count;i++){float weight;memcpy(&weight,weights+i,4);weight=divide(weight,sum);if(!isfinite(weight))return fail(c,0x2e8038,GH_EFFECT_UNSUPPORTED);memcpy(weights+i,&weight,4);}
 for(unsigned i=1;i<count;i++){float signed_distance=(i&1)?distance:-distance;if(!isfinite(signed_distance)||signed_distance < -2147483648.0f||signed_distance>=2147483648.0f)return fail(c,0x2e8168,GH_EFFECT_UNSUPPORTED);int32_t integer=(int32_t)signed_distance;memcpy(offsets+i,&integer,4);if(i&1)distance=add(distance,spacing);}
 memcpy(g->gaussian_weights_61b5c0,weights,count*4);memcpy(g->gaussian_offsets_61b540,offsets,count*4);return GH_EFFECT_OK;
}
/* 2F00E0 initializes the framebuffer-sampling offset and oscillation data. */
static gh_effect_status initialize_12(gh_esp_create_call*c,uint8_t*p,const uint8_t*r){
 if(w(p+0xf0)!=0x44eb70u)return fail(c,0x2f00e0,GH_EFFECT_UNSUPPORTED);
 if(r[0x18c]>2)return fail(c,0x2d9f68,GH_EFFECT_UNSUPPORTED);
 if(w(p+0x114))return fail(c,0x2f00e0,GH_EFFECT_UNSUPPORTED);
 if((int8_t)r[0xbe]!=-4||!(w(r+4)&0x800000u)){
    gh_effect_esp_view child;
    if(gh_effect_create_esp_at(c->b.storage.effects,c->slot,&child)||child.serial!=c->serial||
       (!gh_effect_attack_esp_is_bound(c->b.storage.effects,&child)&&
        !gh_effect_player_attachment_esp_is_bound(c->b.storage.effects,&child)&&
        !gh_effect_devil_esp_is_bound(c->b.storage.effects,&child)&&
        !gh_effect_event_attached_child_is_bound(c->b.storage.effects,&child)&&
        !gh_effect_r703_ambient_esp12_is_bound(c->b.storage.effects,&child)&&
        !gh_effect_event_ev14_warp_bound(c->b.storage.effects,&child)))
       return fail(c,0x2f00e0,GH_EFFECT_UNSUPPORTED);
 }

 const unsigned offsets[]={0x2b0,0x2b4,0x2d0,0x2c8,0x2cc,0x2dc};
 float values[6];
 for(unsigned i=0;i<6;i++){
    values[i]=mul(floating(r+0x13c+i*4),i<3?0.01f:0.1f);
    if(!isfinite(values[i]))return fail(c,0x2f00e0,GH_EFFECT_UNSUPPORTED);
 }
 gh_effect_status status=gh_effect_create_esp_commit_12(c->b.storage.effects,c->slot,c->serial);
 if(status)return fail(c,0x2f00e0,status);
 for(unsigned i=0;i<6;i++)store_float(p+offsets[i],values[i]);
 memcpy(p+0x2e0,r+0x18c,3);
 store_float(p+0x2b8,values[0]);
 store_float(p+0x2d4,values[2]);
 store_float(p+0x2bc,values[1]);
 c->stage=12;
 c->complete=1;
 return GH_EFFECT_OK;
}
static gh_effect_status initialize_8(gh_esp_create_call *c,uint8_t *p,gh_effect_view record)
{
 gh_effect_esp_view view={0};
 const int world=!gh_effect_create_esp_at(c->b.storage.effects,c->slot,&view)&&view.serial==c->serial&&
    gh_effect_event_esp08_is_bound(c->b.storage.effects,&view);
 if(w(p+0xf0)!=0x44e820u||w(p+0x114)||(!gh_effect_esp08_screen_row(record)&&!world))
  return fail(c,0x2ea908,GH_EFFECT_UNSUPPORTED);
 const uint8_t *r=record.bytes;
 float u_rate=mul(floating(r+0x13c),.1f),v_rate=mul(floating(r+0x140),.1f);
 if(!isfinite(u_rate)||!isfinite(v_rate))return fail(c,0x2ea908,GH_EFFECT_UNSUPPORTED);
 gh_effect_status status=gh_effect_create_esp_commit_8(c->b.storage.effects,c->slot,c->serial);
 if(status)return fail(c,0x2ea908,status);
 store_float(p+0x2b0,add(mul((float)(int8_t)r[0x18d],.1f),1));
 store_float(p+0x2b4,add(mul((float)(int8_t)r[0x18e],.1f),1));
 put(p+0x2b8,0);put(p+0x2bc,0);
 store_float(p+0x2c0,u_rate);store_float(p+0x2c4,v_rate);
 put(p+0x2c8,2+(int8_t)r[0x18c]);put(p+0x2cc,r[0x18f]);
 c->complete=1;c->stage=12;
 return GH_EFFECT_OK;
}

static gh_effect_status initialize_13(gh_esp_create_call*c,uint8_t*p,const uint8_t*r){
 if(w(p+0xf0)!=0x44ec68u||r[0x16c]!=0||r[0x170]!=12||w(p+0x114))
    return fail(c,0x2f11f0,GH_EFFECT_UNSUPPORTED);
 gh_effects_frame_globals*g=c->b.globals;
 put(p+0x2b0,r[0x16c]);
 put(p+0x2b4,r[0x170]);
 g->flare_setup_61b674=w(r+0x174);
 gh_effect_view est;
 gh_effect_status status=gh_effect_est_at_00306030(c->b.storage.effects,r[0x16c],r[0x170]+1u,&est);
 if(status||!est.bytes)return fail(c,0x306030,status?status:GH_EFFECT_UNSUPPORTED);
 if(w(est.bytes)!=0x545345u)return fail(c,0x2f1258,GH_EFFECT_UNSUPPORTED);
 status=gh_effect_create_esp_commit_13(c->b.storage.effects,c->slot,c->serial);
 if(status)return fail(c,0x2f11f0,status);
 g->flare_hold_3c3bb0=0;
 g->flare_intensity_3c3bb4=0;
 g->flare_active_61b670=0;
 g->flare_setup_61b674=0;
 c->complete=1;
 c->stage=12;
 return GH_EFFECT_OK;
}
/* 2F3E68 compares the particle world position to the selected camera eye. */
gh_effect_status gh_esp18_shake_range_002f3e68(gh_game_effects *effects,unsigned slot,uint32_t serial,
 const gh_game_pl_camera *camera,float radius,gh_static_transform_policy policy,int *near,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f3e68;
 if(!camera||!camera->constructed||!near||!isfinite(radius)||radius<0)
    return GH_EFFECT_ARGUMENT;
 float position[4];
 gh_effect_status status=gh_effect_node_world_position_native(effects,0,slot,serial,
     position,policy,frontier);
 if(status){if(!*frontier)*frontier=0x2b6160;return status;}
 *near=1;
 if(radius==0.0f)return GH_EFFECT_OK;
 float delta[3];
 for(unsigned i=0;i<3;i++)
    delta[i]=mul(add(position[i],-floating(camera->fields+0x210+i*4)),1000.0f);
 float squared=add(add(mul(delta[0],delta[0]),mul(delta[1],delta[1])),mul(delta[2],delta[2]));
 float distance=sqrtf(squared);
 if(!isfinite(distance)){*frontier=0x1f7df8;return GH_EFFECT_UNSUPPORTED;}
 *near=distance<=radius;
 return GH_EFFECT_OK;
}

static gh_effect_status initialize_18(gh_esp_create_call*c,uint8_t*p,const uint8_t*r){
 gh_game_pl_camera *camera=c->b.camera;
 if(!camera||!camera->constructed||camera->identity!=c->b.active_camera||
    camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)
    return fail(c,0x2f3f30,GH_EFFECT_ARGUMENT);
 int horizontal=(int8_t)r[0x18c],vertical=(int8_t)r[0x18d];
 if(w(p+0xf0)!=0x44f078u||horizontal<-1||vertical<-1||w(p+0x114))
    return fail(c,0x2f3f30,GH_EFFECT_UNSUPPORTED);
 if(horizontal<0||vertical<0){
    gh_effect_view impact;
    int bound=0;
    const gh_game_effects *effects=c->b.storage.effects;
    gh_effect_esp_view event_shake;
    if (!gh_effect_create_esp_at(effects, c->slot, &event_shake) && event_shake.serial == c->serial &&
        (gh_effect_event_shake18_is_bound(effects, &event_shake) ||
         (event_shake.type == 0x18 && event_shake.record.bytes == r && horizontal == -1 && vertical == 0 &&
          (((w(p + 0x23a) == 0x40001u || w(p + 0x23a) == 0x50001u || w(p + 0x23a) == 0x60001u) &&
            r[0xbe] == 5) ||
           (w(p + 0x23a) == 0xa0001u && r[0xbe] == 4)) &&
          gh_effect_registered_object_esp_is_bound(effects, &event_shake))))
      bound = 1;
    if(horizontal==-1&&vertical==0){
       /* The caller authenticates the exact R102 charge EST row; keep the
        * original -1/0 camera/range path and all later numeric checks. */
       if(gh_effect_r102_charge_shake_row(effects,r))bound=1;
       if(!gh_effect_est_at_00306030(effects,0,3,&impact)&&impact.bytes&&
          impact.size>=16+2*0x2f0&&r==impact.bytes+16+0x2f0)
          bound=1;
       if(!bound&&!gh_effect_est_at_00306030(effects,0,0xf,&impact)&&impact.bytes&&
          impact.size>=16+2*0x2f0&&w(impact.bytes+4)==2&&r==impact.bytes+16+0x2f0&&
          w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&w(r+0x130)==0x18000001u)
          bound=1;
       if(!bound&&!gh_effect_est_at_00306030(effects,0,0x14,&impact)&&impact.bytes&&
          impact.size>=16+9*0x2f0&&w(impact.bytes+4)==9&&r==impact.bytes+16+0x2f0&&
          w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&w(r+0x130)==0x18000001u&&
          w(r+0x13c)==0x3f000000u&&w(r+0x140)==0x3f4ccccdu&&w(r+0x144)==0x3f4ccccdu)
          bound=1;
       if(!bound&&!gh_effect_est_at_00306030(effects,0x58,0x12,&impact)&&impact.bytes&&
          impact.size>=16+4*0x2f0&&r==impact.bytes+16+0x2f0)
          bound=1;
    }
    if(!bound)return fail(c,0x2f3f30,GH_EFFECT_UNSUPPORTED);
 }
 float radius=mul(floating(r+0x15c),1000.0f);
 if(!isfinite(radius)||radius<0.0f)return fail(c,0x2f3e68,GH_EFFECT_UNSUPPORTED);
 for(unsigned i=0;i<8;i++)
    if(!isfinite(floating(r+0x13c+i*4)))return fail(c,0x2f3f30,GH_EFFECT_UNSUPPORTED);
 int near=0;
 uint32_t frontier=0;
 gh_effect_status status=gh_esp18_shake_range_002f3e68(c->b.storage.effects,c->slot,c->serial,
    camera,radius,c->b.policy,&near,&frontier);
 if(status)return fail(c,frontier,status);
 status=gh_effect_create_esp_commit_18(c->b.storage.effects,c->slot,c->serial);
 if(status)return fail(c,0x2f3f30,status);
 memcpy(camera->fields+0x268,r+0x13c,16);
 memcpy(camera->fields+0x254,r+0x14c,16);
 store_float(p+0x2b8,radius);
 half(p+0x2b0,(uint16_t)horizontal);
 half(p+0x2b2,(uint16_t)vertical);
 if(near){
    camera->fields[0x278]=horizontal<0?0:(uint8_t)horizontal;
    camera->fields[0x264]=vertical<0?0:(uint8_t)vertical;
 }
 c->stage=12;
 c->complete=1;
 return GH_EFFECT_OK;
}
static gh_effect_status initialize_1a(gh_esp_create_call*c,uint8_t*p,const uint8_t*r){
 uint32_t frontier=0;gh_effect_status status;
 if(c->stage==10){if(w(p+0xf0)!=0x44f270u)return fail(c,0x2f4be0,GH_EFFECT_UNSUPPORTED);status=gh_effect_node_detach_update_002fcb88(&c->detach,c->b.storage.effects,c->slot,c->serial,c->b.atan_coeff,c->b.policy,&frontier);if(status)return fail(c,frontier?frontier:0x2fcb88,status);if(!c->detach.complete)return fail(c,0x2fcb88,GH_EFFECT_ARGUMENT);c->stage=13;}
 if(c->stage==13){float distance=floating(r+0x144);if(distance==0)distance=10.0f;if(!isfinite(distance)||!isfinite(floating(r+0x140)))return fail(c,0x2f4be0,GH_EFFECT_UNSUPPORTED);status=gh_effect_node_world_position_native(c->b.storage.effects,0,c->slot,c->serial,c->ground_position,c->b.policy,&frontier);if(status)return fail(c,frontier,status);memcpy(c->ground_from,c->ground_position,16);memcpy(c->ground_to,c->ground_position,16);c->ground_from[1]=add(c->ground_from[1],1.0f);c->ground_to[1]=add(c->ground_to[1],-add(distance,1.0f));if(!isfinite(c->ground_from[1])||!isfinite(c->ground_to[1]))return fail(c,0x2f4c88,GH_EFFECT_UNSUPPORTED);memset(c->ground_hit,0,12);c->ground_hit[3]=1;c->stage=14;}
 if(c->stage==14){if(!c->b.actors)return fail(c,0x131e10,GH_EFFECT_UNSUPPORTED);gh_scene_ray_request request={.mask=2,.flags=0,.hit_position=c->ground_hit,.report_limit=0,.segmented=1};memcpy(request.from,c->ground_from,16);memcpy(request.to,c->ground_to,16);int hit=0;gh_scene_ray_status ray=gh_scene_ray_query_00131e10(c->b.actors,&request,&hit,&frontier);if(ray)return fail(c,frontier?frontier:0x131e10,ray==GH_RAY_BOUNDS?GH_EFFECT_BOUNDS:ray==GH_RAY_ARGUMENT?GH_EFFECT_ARGUMENT:GH_EFFECT_UNSUPPORTED);c->ground_ray_hit=hit;c->stage=15;}
 if(c->stage==15){float position[3];memcpy(position,c->ground_ray_hit==1?c->ground_hit:c->ground_position,12);if(c->ground_ray_hit==1)position[1]=add(position[1],floating(r+0x140));status=gh_effect_node_set_position_native(c->b.storage.effects,0,c->slot,c->serial,position,&frontier);if(status)return fail(c,frontier,status);c->stage=16;}
 if(c->stage==16){status=gh_effect_create_esp_commit_1a(c->b.storage.effects,c->slot,c->serial);if(status)return fail(c,0x2f4be0,status);c->complete=1;c->stage=17;return GH_EFFECT_OK;}
 return fail(c,0x2f4be0,GH_EFFECT_ARGUMENT);
}
static gh_effect_status create_body(gh_esp_create_call*c,const gh_esp_create_bindings*b){
 if(!c||!b||!c->active||c->identity!=c||!b->work)return GH_EFFECT_ARGUMENT;if(b->policy!=GH_STATIC_BINARY32_REFERENCE)return fail(c,0x300ef8,GH_EFFECT_UNSUPPORTED);if(c->stage&&!same(&c->b,b))return fail(c,0x300e30,GH_EFFECT_ARGUMENT);if(c->stage&&!c->b.actors&&b->actors)c->b.actors=b->actors;if(c->stage&&!c->b.atan_coeff&&b->atan_coeff)c->b.atan_coeff=b->atan_coeff;c->frontier=0;if(c->complete)return GH_EFFECT_OK;if(!c->stage)c->b=*b;
 gh_effect_emitter_view emitter;gh_effect_status status=gh_effect_create_emitter_at(b->storage.effects,c->emitter_slot,&emitter);if(status||emitter.serial!=c->emitter_serial||!emitter.initialized||emitter.payload!=b->storage.emitters+(size_t)c->emitter_slot*0x260)return fail(c,0x300e30,GH_EFFECT_ARGUMENT);uint8_t*source=emitter.payload;const uint8_t*r=emitter.record.bytes;
 status=gh_effect_create_bind_frame_globals(b->storage.effects,b->globals);if(status)return fail(c,0x2e8038,status);if((r[0x133]==2||r[0x133]==4||r[0x133]==0x1a)&&b->actors){status=gh_effect_create_bind_frame_actors(b->storage.effects,b->actors);if(status)return fail(c,0x131e10,status);}
 if(!c->stage){int allocated=0;uint32_t f=0;status=gh_effect_create_esp_allocate_002faa88(&b->storage,c->emitter_slot,c->emitter_serial,&c->slot,&c->serial,&allocated,&f);if(status)return fail(c,f?f:0x2faa88,status);c->allocated=(uint8_t)allocated;if(!allocated){c->complete=1;return GH_EFFECT_OK;}c->stage=1;}
 gh_effect_esp_view view;status=gh_effect_create_esp_at(b->storage.effects,c->slot,&view);if(status||view.serial!=c->serial||view.emitter_slot!=c->emitter_slot||view.emitter_serial!=c->emitter_serial||view.payload!=b->storage.esp+(size_t)c->slot*0x400)return fail(c,0x300ef8,GH_EFFECT_ARGUMENT);uint8_t*p=view.payload;
 if(c->stage==1){uint32_t seed;if(!r[0x28e]){if(!b->random)return fail(c,0x31cfe0,GH_EFFECT_ARGUMENT);if(gh_game_mt_next_0030f348(b->random,&seed))return fail(c,0x31cfe0,GH_EFFECT_ARGUMENT);}else seed=w(source+0x220)*UINT32_C(0x19660d)+UINT32_C(0x3c6ef35f);put(source+0x220,seed);c->stage=2;}
 if(c->stage==2){unsigned remaining=0,duration=h(source+0x224);if(duration){float elapsed;memcpy(&elapsed,source+0x228,4);if(!isfinite(elapsed)||elapsed < -2147483648.0f||elapsed>=2147483648.0f||(float)(int32_t)elapsed!=elapsed)return fail(c,0x300e84,GH_EFFECT_UNSUPPORTED);remaining=(duration-(uint32_t)(int32_t)elapsed)&0xffffu;if(!remaining)remaining=1;}
  /* Original300EF8 arguments9..13 are explicit caller stackstores, not
   * uninitialized locals: cfg118,bank18C,flags114,seed220,remainingduration. */
  put(p+0x220,w(source+0x220));half(p+0x23c,(uint16_t)h(source+0x18e));put(p+0x108,0);put(p+0x114,0);put(p+0x10c,w(source+0x110));put(p+0x120,w(source+0x218));int part=(int8_t)r[0xbe],override=(int8_t)source[0x1ec];if(override>=-3&&override!=-1)part=override;if(part!=-4){status=gh_effect_create_esp_attach_emitter_002b5d58(b->storage.effects,c->slot,c->serial,c->emitter_slot,c->emitter_serial);if(status)return fail(c,0x2b5d58,status);}half(p+0x22c,(uint16_t)remaining);put(p+0x104,w(source+0x118));put(p+0x110,0);p[0x101]=r[0x12a];c->stage=3;
 }
 if(c->stage==3){gh_effect_view first,secondary;status=texture(c,(int16_t)h(r+0x28c),r[0x12e],&first);if(status)return status;if(!first.bytes){status=texture(c,0,0xff,&first);if(status)return status;}secondary=first;if(w(r+4)&0x08000000u){status=texture(c,(int16_t)h(r+0x28c),r[0x297],&secondary);if(status)return status;}status=gh_effect_create_esp_bind_textures(b->storage.effects,c->slot,c->serial,first,secondary);if(status)return fail(c,0x3060b0,status);c->stage=4;}
 if(c->stage==4){status=source_flags(c,p,r,source);if(status)return status;c->stage=5;}
 if(c->stage==5){status=initial_scale(c,p,&emitter);if(status)return status;c->stage=6;}
 if (c->stage == 6) {
   /* 2B5D58 above can have changed first_esp_child. Reacquire the live
   * view for the ship's radial rows, including on a resumed transform. */
   if (w(source + 0x18c) == 0x10001u && source[0x1ec] == 254 && r[0x133] == 0) {
     if (gh_effect_create_emitter_at(b->storage.effects, c->emitter_slot, &emitter) ||
         emitter.serial != c->emitter_serial || !emitter.initialized || emitter.payload != source ||
         emitter.record.bytes != r)
       return fail(c, 0x301c20, GH_EFFECT_UNSUPPORTED);
   }
   status = initial_transform(c, p, &emitter);
   if (status)
     return status;
   c->stage = 7;
 }
 if(c->stage==7){status=initial_direction(c,p,r,source);if(status)return status;c->stage=8;}
 if(c->stage==8){status=initial_colour(c,p,r,source);if(status)return status;c->stage=9;}
 if(c->stage==9){status=finish_source(c,p,r);if(status)return status;c->stage=10;}
 /* The common 300EF8 prefix attached this child and bound both textures.
  * Refresh the typed snapshot before virtual Init: the PS2 call reads the
  * current object, whereas the entry snapshot predates those mutations.
  * Retain the same allocated slot and generation across suspended calls. */
 if (c->stage == 10) {
   gh_effect_esp_view current;
   status = gh_effect_create_esp_at(b->storage.effects, c->slot, &current);
   if (status || current.serial != c->serial || current.payload != p ||
       current.record.bytes != view.record.bytes || current.type != view.type ||
       current.emitter_slot != c->emitter_slot || current.emitter_serial != c->emitter_serial)
     return fail(c, 0x300ef8, status ? status : GH_EFFECT_ARGUMENT);
   view = current;
 }
 if(view.type==2&&c->stage==10){
  status=gh_effect_create_esp02_initialize_002e25b0(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2e25b0,status);c->complete=1;c->stage=12;return GH_EFFECT_OK;
 }
 if (view.type == 0x25 && c->stage == 10) {
   if (!b->work || b->work->room != 0x700)
     return fail(c, 0x2f7e30, GH_EFFECT_UNSUPPORTED);
   status = gh_effect_esp25_initialize_002f7e30(b->storage.effects, c->slot, c->serial,
                                                w((const uint8_t *)b->work + 0x594));
   if (status)
     return fail(c, 0x2f7e30, status);
   c->complete = 1;
   c->stage = 12;
   return GH_EFFECT_OK;
 }
 if(view.type==0x26&&c->stage==10){
  status=gh_effect_create_esp26_initialize_002f9d30(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2f9d30,status);
  c->complete=1;c->stage=12;return GH_EFFECT_OK;
 }
 if(view.type==0&&c->stage==10){
  /* Original 2FBEC8 has no body beyond returning 1. */
  if(w(p+0xf0)!=0x44fad0u)
      return fail(c,0x2fbec8,GH_EFFECT_UNSUPPORTED);
  status=gh_effect_create_esp_commit_base(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2fbec8,status);
  c->complete=1;
  c->stage=12;
  return GH_EFFECT_OK;
 }
 if(view.type==1&&c->stage==10){
  if(w(p+0x23a)==0x00060058u){
   status=gh_effect_create_esp_init_type1_002e16d8(b->storage.effects,c->slot,c->serial);
  }else{
   memcpy(p+0x2b0,r+0x13c,16);
   put(p+0x2c0,w(r+0x16c));
   status=gh_effect_create_esp_commit_base(b->storage.effects,c->slot,c->serial);
  }
  if(status)return fail(c,0x2e16d8,status);
  c->stage=12;
  c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==3&&c->stage==10){
  uint32_t pc=0;
  status=gh_effect_create_esp_heat_aura_init_002e35c0(b->storage.effects,c->slot,c->serial,
     w((const uint8_t *)b->work+0x594),&pc);
  if(status)return fail(c,pc?pc:0x2e35c0,status);
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 /* 206:1 is the original non-orbit, owner-following2E7750 branch.
  * Its captured complete EST and registered Pod authorize these operands. */
 if(view.type==5&&c->stage==10&&w(p+0x23a)==0x00010206u){
  if(!b->globals||!b->globals->world_light||!view.light_part||!view.actor||
     !gh_effect_enemy_light_esp_is_bound(b->storage.effects,&view)||w(p+0xf0)!=0x44e640u||
     h(r+0x16c)!=1||h(r+0x170)!=200||w(r+0x174)||w(r+0x178)!=1||
     w(r+0x140)||w(r+0x144)||w(r+0x154)||w(r+0x158)||w(r+0x18c)!=0x101||
     w(r+0x190)!=0x01000000u||w(r+0x194))return fail(c,0x2e7750,GH_EFFECT_UNSUPPORTED);
  uint8_t light[0x70]={0};float position[4];uint32_t pc=0;
  status=gh_effect_node_world_position_native(b->storage.effects,0,c->slot,c->serial,position,b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2b6310,status);
  half(light,1);half(light+2,200);memcpy(light+0x10,position,16);
  memcpy(light+0x20,r+0x148,12);put(light+0x2c,0x3f800000u);
  memcpy(light+0x30,p+0x188,12);put(light+0x3c,0x3f800000u);
  put(light+0x40,w(r+0x13c));put(light+0x50,1);put(light+0x58,0xc0000000u);
  if(gh_game_world_light_remove_owned_002d9158(b->globals->world_light,200,view.actor->bytes)||
     gh_game_world_light_insert_owned_002d90b0(b->globals->world_light,light,view.actor->bytes))
   return fail(c,0x2d90b0,GH_EFFECT_UNSUPPORTED);
  half(p+0x2b0,1);half(p+0x2b2,200);put(p+0x2b8,w(r+0x13c));
  put(p+0x2e4,1);p[0x2c4]=1;p[0x2c5]=1;p[0x2cd]=1;p[0x2cf]=0xff;
  memcpy(p+0x360,light,0x64);
  status=gh_effect_create_esp_commit_type5(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2e7750,status);
  c->stage=12;c->complete=1;return GH_EFFECT_OK;
 }
 if(view.type==5&&c->stage==10){
  if(!b->globals||!b->globals->world_light||!view.light_part||
     !gh_effect_enemy_light_esp_is_bound(b->storage.effects,&view)||
     w(p+0xf0)!=0x44e640u||w(r+0x174)||w(r+0x178)!=1||
     w(r+0x7c)||w(r+0x80)||w(r+0x84)!=0x3f000000u||w(r+0x18c))
   return fail(c,0x2e7750,GH_EFFECT_UNSUPPORTED);
  /* The authored 2E7750 branch is a priority point light attached to part0. */
  if(!view.light_part->alias_f0)return fail(c,0x2e7a34,GH_EFFECT_UNSUPPORTED);
  uint8_t light[0x70]={0};
  half(light,1);half(light+2,(uint16_t)h(r+0x170));
  memcpy(light+0x10,view.light_part->alias_f0,12);
  put(light+0x1c,0x3f800000u);
  memcpy(light+0x20,r+0x148,12);
  put(light+0x2c,0x3f800000u);
  memcpy(light+0x30,p+0x188,12);
  put(light+0x3c,0x3f800000u);
  memcpy(light+0x40,r+0x13c,12);
  put(light+0x50,w(r+0x178));put(light+0x58,0x08040000u);
  if(gh_game_world_light_remove_owned_002d9158(b->globals->world_light,100,view.actor->bytes)||
     gh_game_world_light_insert_owned_002d90b0(b->globals->world_light,light,view.actor->bytes))
   return fail(c,0x2d90b0,GH_EFFECT_UNSUPPORTED);
  half(p+0x2b0,1);half(p+0x2b2,100);
  p[0x2c8]=1;p[0x2ca]=1;p[0x2cc]=30;p[0x2cf]=0xff;
  memcpy(p+0x2f0,r+0x7c,12);
  memcpy(p+0x360,light,sizeof(light) - 0xc);
  status=gh_effect_create_esp_commit_type5(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2e7750,status);
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==7&&c->stage==10){
  /* Stage2 attached the child after the entry view was read. */
  if(gh_effect_create_esp_at(b->storage.effects,c->slot,&view)||view.serial!=c->serial||
     w(p+0xf0)!=0x44e770u||!b->globals||
     !gh_effect_esp_type7_record_bound(b->storage.effects,&view))
     return fail(c,0x2e9ba0,GH_EFFECT_UNSUPPORTED);
  const float radius=mul(floating(r+0x144),0.01f);
  const float extent=mul(floating(r+0x150),0.1f);
  const float falloff=mul(floating(r+0x13c),1000.0f);
  if(!isfinite(radius)||!isfinite(extent)||!isfinite(falloff))
     return fail(c,0x2e9ba0,GH_EFFECT_UNSUPPORTED);
  put(p+0x11c,w(p+0x11c)&~0x01000000u);
  store_float(p+0x2b0,radius);
  store_float(p+0x2b4,radius);
  store_float(p+0x2bc,extent);
  store_float(p+0x2c8,falloff);
  put(p+0x2d0,w(r+0x140));
  p[0x2cc]=r[0x16c];
  p[0x2ce]=(uint8_t)(r[0x170]+1);
  b->globals->distortion_ready_61b644=0;
  status=gh_effect_create_esp_commit_type7(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2e9ba0,status);
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==0x16&&c->stage==10){
  /* Original2F3020, ctor2FFE10/VT44EFA0: no additional random draw. */
  const float size=add(floating(r+0x13c),.5f),gain=add(.7f,-floating(r+0x140));
  if(w(p+0xf0)!=0x44efa0u||!isfinite(size)||!isfinite(gain)||view.actor||view.selector||
     !gh_effect_type16_row_is_bound(b->storage.effects,w(p+0x23a),w(p+0x10c),view.record))
   return fail(c,0x2f3020,GH_EFFECT_UNSUPPORTED);
  put(p+0x2b0,(uint32_t)r[0x18c]+1);put(p+0x2b4,w(p+0x220));
  store_float(p+0x2b8,size);store_float(p+0x2bc,gain);
  status=gh_effect_create_esp_commit_base(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2f3020,status);
  c->stage=12;c->complete=1;return GH_EFFECT_OK;
 }
 if(view.type==0x15&&c->stage==10){
  /* With authored detach delay zero, 2F2898 records the world position. */
  /* Stage 2 can attach the new sprite to a parent on this same tick.
   * A type 15 child checks both serials, so refresh the view before validating it. */
  if (gh_effect_create_esp_at(b->storage.effects, c->slot, &view) || view.serial != c->serial ||
      view.emitter_slot != c->emitter_slot || view.emitter_serial != c->emitter_serial ||
      view.payload != p || view.type != 0x15)
    return fail(c, 0x2f2898, GH_EFFECT_ARGUMENT);
  const unsigned count=gh_effect_esp_type15_copies(b->storage.effects,&view);
  const int dart_linear=count==30&&gh_effect_r704_37e_copies15_is_bound(b->storage.effects,&view);
  const int r301_em70_linear=count==20&&
      gh_effect_r301_em70_projectile_copies15_is_bound(b->storage.effects,&view);
  const int linear=r301_em70_linear||dart_linear||(count&&!w(p+0x10c)&&
      w(r+0x16c)==1&&!w(r+0x170)&&w(r+0x18c)==count&&
      gh_effect_r704_native_esp_is_bound(b->storage.effects,&view));
  if (!count || w(p + 0xf0) != 0x44ef08u ||
      /* Child+103 is EST+BF, not its parent's part selector EST+BE.
       * EV5B has BE=-2 (real OM500), BF=-1 (original local detach). */
      (p[0x103] &&
       !(p[0x103] == 255 && (gh_effect_r406_attack_esp_is_bound(b->storage.effects, &view) ||
                             gh_effect_r501_cannon_esp_is_bound(b->storage.effects, &view) || linear ||
                             gh_esp14_nested_sprite_is_bound(view.record, view.actor, view.selector)))) ||
      (!linear&&w(r + 0x16c)) || w(r + 0x170) || w(r + 0x18c) != count - (linear?0u:1u) ||
      (w(p + 0x23a) != 0x00240000u && w(r + 0x13c) != 0x3e4ccccdu &&
       !((w(p + 0x23a) == 0x002900bdu || w(p + 0x23a) == 0x002a00bdu) &&
         count == 13 && !w(r + 0x13c) && !w(p + 0x10c) &&
         gh_effect_player_attachment_esp_is_bound(b->storage.effects, &view)) &&
       !gh_effect_em6a_entry_esp_is_bound(b->storage.effects, &view) &&
       !gh_effect_r406_attack_esp_is_bound(b->storage.effects, &view) &&
       !gh_effect_event_ev25_copies15_bound(b->storage.effects, &view) &&
       !gh_effect_r602_bc21_esp_bound(b->storage.effects,&view) &&
       !gh_effect_r501_cannon_esp_is_bound(b->storage.effects, &view) &&
       !gh_effect_r704_native_esp_is_bound(b->storage.effects,&view) && !dart_linear && !r301_em70_linear &&
       !(((count == 13 && (w(p + 0x23a) == 0x001100bdu || w(p + 0x23a) == 0x001200bdu)) ||
          (count == 17 && w(p + 0x23a) == 0x001400bdu) ||
          ((count == 61 || linear) && w(p + 0x23a) == 0x001c00bdu)) &&
         !w(p + 0x10c) && gh_effect_registered_object_esp_is_bound(b->storage.effects, &view))))
    return fail(c, 0x2f2898, GH_EFFECT_UNSUPPORTED);
  uint32_t pc=0;
  float origin[4];
  /* Original2F2934 chooses local2B6310 for signed part=-1. */
  if(p[0x103]==255){memcpy(origin,p+0x40,16);status=GH_EFFECT_OK;}
  else status=gh_effect_node_world_position_native(b->storage.effects,0,c->slot,c->serial,
     origin,b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2b6160,status);
  put(p+0x2b0,w(r+0x16c));put(p+0x2b4,w(r+0x170));put(p+0x2b8,count);
  memcpy(p+0x2c0,origin,12);
  p[0x2d0]=0;
  put(p+0x2d8,w(r+0x13c));
  memcpy(p+0x2e0,r+0x148,12);
  put(p+0x2ec,0x3f800000u);
  status=gh_effect_create_esp_commit_15(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2f2898,status);
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 if((view.type==4||view.type==0x14)&&c->stage==10){
  const uint32_t init_pc=view.type==4?0x2e64b0:0x2f1d58;
  const gh_esp14_provider *provider=b->model_effect;
  if(!provider||!provider->initialize)return fail(c,init_pc,GH_EFFECT_UNSUPPORTED);
  int original_return=0;
  uint32_t frontier=0;
  status=provider->initialize(provider->context,&view,c->slot,w(source+0x1e0),&original_return,&frontier);
  if(status)return fail(c,frontier?frontier:init_pc,status);
  if(!original_return)return fail(c,0x2fbe50,GH_EFFECT_UNSUPPORTED);
  status=gh_effect_create_esp_commit_14(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,init_pc,status);
  c->stage=12;
  c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==0x18&&c->stage==10)return initialize_18(c,p,r);
 if(view.type==0x13&&c->stage==10)return initialize_13(c,p,r);
 if(view.type==8&&c->stage==10)return initialize_8(c,p,view.record);
 if(view.type==0x1f&&c->stage==10){
  uint32_t pc=0;
  status=gh_effect_create_esp_devil_trail_init_002f5788(b->storage.effects,c->slot,c->serial,
      w((const uint8_t*)b->work+0x594),b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2f5788,status);
  c->complete=1;c->stage=12;
  return GH_EFFECT_OK;
 }
 if(view.type==0x24&&c->stage==10){
  uint32_t pc=0;
  status=gh_effect_create_esp24_initialize_002f7240(b->storage.effects,c->slot,c->serial,
      w((const uint8_t*)b->work+0x594),b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2f7240,status);
  c->complete=1;c->stage=12;return GH_EFFECT_OK;
 }
 if(view.type==0x20&&c->stage==10){
  uint32_t pc=0;
  status=gh_effect_create_esp_trail_edges_002f62f8(b->storage.effects,c->slot,c->serial,
      w((const uint8_t*)b->work+0x594),b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2f62f8,status);
  c->complete=1;c->stage=12;
  return GH_EFFECT_OK;
 }
 if(view.type==9&&c->stage==10){
  uint32_t pc=0;
  float position[4];
  status=gh_effect_node_world_position_native(b->storage.effects,0,c->slot,c->serial,
      position,b->policy,&pc);
  if(status)return fail(c,pc?pc:0x2b6160,status);
  status=gh_effect_create_esp_trail_init_002ebf98(b->storage.effects,c->slot,c->serial,
      w((const uint8_t*)b->work+0x594),position,&pc);
  if(status)return fail(c,pc?pc:0x2ebf98,status);
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==0x18&&c->stage==10)return initialize_18(c,p,r);
 if(view.type==0x13&&c->stage==10)return initialize_13(c,p,r);
 if(view.type==0x10&&c->stage==10){
  /* Original virtual Init at 2EFCA8 consumes the emitter's EFF_PARAM+40. */
  if((int8_t)r[0x18c]<0||r[0x18c]>1||r[0x18f]>1||r[0x190]>1)
   return fail(c,0x2efca8,GH_EFFECT_UNSUPPORTED);
  status=gh_effect_create_esp_commit_10(b->storage.effects,c->slot,c->serial);
  if(status)return fail(c,0x2efca8,status);
  put(p+0x2c4,w(source+0x1e0));
  put(p+0x2b0,w(r+0x16c));
  put(p+0x2b4,r[0x170]);
  put(p+0x2b8,r[0x18c]);
  half(p+0x2bc,r[0x18d]);
  p[0x2be]=r[0x18e];p[0x2bf]=r[0x18f];p[0x2c0]=r[0x190];
  c->stage=12;c->complete=1;
  return GH_EFFECT_OK;
 }
 if(view.type==0x12&&c->stage==10)return initialize_12(c,p,r);
 if(view.type==0x1a&&c->stage>=10)return initialize_1a(c,p,r);
 if(c->stage==10){
  if(w(p+0xf0)!=0x44e6d8u)return fail(c,0x2e8210,GH_EFFECT_UNSUPPORTED);put(p+0x2b0,w(r+0x16c));uint32_t count=w(r+0x170);int32_t signed_count;memcpy(&signed_count,&count,4);if(signed_count<1)count=25;if(count>32)count=32;put(p+0x2bc,count);put(p+0x2b4,w(r+0x13c));put(p+0x2b8,w(r+0x140));c->stage=11;
 }
 if(c->stage==11){status=initialize_type6(c,p);if(status)return status;status=gh_effect_create_esp_commit_type6(b->storage.effects,c->slot,c->serial);if(status)return fail(c,0x2e8210,status);c->stage=12;c->complete=1;return GH_EFFECT_OK;}
 return fail(c,0x2e8210,GH_EFFECT_UNSUPPORTED);
}

gh_effect_status gh_game_esp_create_00300e30(gh_esp_create_call*c,const gh_esp_create_bindings*b){fenv_t env;if(feholdexcept(&env))return GH_EFFECT_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_EFFECT_UNSUPPORTED;}gh_effect_status status=create_body(c,b);if(fesetenv(&env))return GH_EFFECT_UNSUPPORTED;return status;}
