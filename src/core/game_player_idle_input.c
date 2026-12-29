#include "game_action_button_set.h"
#include "game_player_idle_input.h"
#include "game_player_pickup.h"
#include "game_scene_at_geometry.h"
#include "game_player_idle_target.h"
#include "game_player_square_input.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static float num(const void*p){float n;memcpy(&n,p,4);return n;}
static gh_player_frame_status fail(gh_player_idle_input*s,uint32_t pc,gh_player_frame_status e){s->frontier=pc;return e;}
static gh_player_frame_status done(gh_player_idle_input*s,int*out,int value){s->phase=100;s->frontier=0;*out=value;return GH_PLAYER_FRAME_OK;}
static gh_player_frame_status transition(gh_player_idle_input*s,int*out,unsigned sub,unsigned select){uint8_t*p=s->b.frame.player->view.bytes;p[0x2f4]=0;p[0x2f5]=(uint8_t)sub;p[0x2f6]=0;p[0x2f7]=(uint8_t)select;return done(s,out,1);}

int gh_game_player_buffered_evade_00124110(uint8_t *player)
{
 if(!player[0x627])return 0;
 put(player+0x15f4,w(player+0x15f4)|0x400u);
 player[0x2f4]=0;
 player[0x2f5]=6;
 player[0x2f6]=0;
 player[0x2f7]=0;
 return 1;
}

gh_player_frame_status gh_game_player_directional_dodge_00124154(
 const gh_title_player_view *actor,uint32_t *frontier)
{
 if(!frontier||!actor||!actor->bytes||actor->size<=0x1603)return GH_PLAYER_FRAME_ARGUMENT;
 uint8_t *p=actor->bytes;
 const float angle=num(p+0x614),signed_angle=num(p+0x610);
 *frontier=0;
 if(!isfinite(angle)||!isfinite(signed_angle)){
  *frontier=0x124154;
  return GH_PLAYER_FRAME_NUMERIC;
 }
 p[0x2f4]=p[0x2f6]=0;
 if(angle<0.7853982f){
  p[0x1603]=2;
  p[0x2f5]=7;
  p[0x2f7]=0;
 }else{
  put(p+0x54c,0x40a00000);
  p[0x2f5]=6;
  p[0x2f7]=(uint8_t)(angle>2.3561945f?1:signed_angle>0?2:3);
 }
 return GH_PLAYER_FRAME_OK;
}
gh_player_frame_status gh_game_player_input_cleanup_0012bfb8(const gh_player_frame_bindings *b,
 uint32_t *frontier)
{
 if(!b||!b->player||!b->player->view.bytes||!b->init||!frontier)return GH_PLAYER_FRAME_ARGUMENT;
 uint8_t *p=b->player->view.bytes;
 *frontier=0;
 if(!b->auxiliary_bindings_known){*frontier=0x12bfb8;return GH_PLAYER_FRAME_UNSUPPORTED;}
 if(b->aux_6a0||w(p+0x6a0))return GH_PLAYER_FRAME_OK;
 /* 2DC920 and 2DCAD8 use the same live-player and battle gates. */
 if(!b->current_player||b->current_player->bytes!=p){
  *frontier=0x2db6b0;return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 int16_t hp;
 const uint16_t bits=(uint16_t)h(p+0x54a);
 memcpy(&hp,&bits,2);
 if(hp>0&&!(w(p+0x15f4)&0x400000)&&(int32_t)w(b->init->enemies+0x514)<1&&!b->init->enemies[0x53c]){
  if(!b->door_probe){*frontier=0x2c2b58;return GH_PLAYER_FRAME_UNSUPPORTED;}
  const gh_player_frame_status status=b->door_probe(b->door_context,&b->player->view,frontier);
  if(status){if(!*frontier)*frontier=0x2c2b58;return status;}
 }
 put(p+0x15f4,w(p+0x15f4)|0x100);
 return GH_PLAYER_FRAME_OK;
}

/* The original interaction and pickup prompts share 2DB7E0 and its battle gate. */
static int prompt_disabled(const uint8_t *p,const gh_game_init_state *init)
{
 return (int16_t)h(p+0x54a)<=0||(w(p+0x15f4)&0x400000u)||
    (int32_t)w(init->enemies+0x514)>0||init->enemies[0x53c];
}

/* 2DBE08 and 2DC1D0 resolve PL00 again on acceptance. Neither receives
 * a saved object pointer. 124F60 exits the camera only for bit 1. */
gh_player_frame_status gh_game_player_prompt_begin(gh_title_player_view *player,
 const gh_game_init_state *init,uint32_t callback,int *camera_exit)
{
 if(!player||!player->bytes||player->size<0x15f8||!init||!camera_exit||
    (callback!=0x2dbe08&&callback!=0x2dc078&&callback!=0x2dc1d0))return GH_PLAYER_FRAME_ARGUMENT;
 *camera_exit=0;
 uint8_t *p=player->bytes;
 if(prompt_disabled(p,init))return GH_PLAYER_FRAME_OK;
 put(p+0x2f4,callback==0x2dbe08?0x2d00u:callback==0x2dc078?0x2f00u:0x3000u);
 const uint32_t flags=w(p+0x15f4);
 if(flags&2u){
  put(p+0x15f4,flags&~2u);
  *camera_exit=1;
 }
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status player_action_prompt(
 const gh_player_idle_input_bindings *bindings,const gh_player_target *target,
 uint32_t entry,uint32_t callback,unsigned life,uint32_t *frontier)
{
 if(!bindings||!target||!frontier)return GH_PLAYER_FRAME_ARGUMENT;
 *frontier=0;
 if(!target->handle)return GH_PLAYER_FRAME_OK;
 const gh_player_frame_bindings *b=&bindings->frame;
 /* 2DC108 and 2DBD40 test the player and battle state before
  * 2DB7E0 chooses priority 8 or 7. Neither reads a room number. */
 if(!b->work){
  *frontier=entry;return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 const gh_title_player_view *player=b->current_player;
 if(!player||!b->player||player->bytes!=b->player->view.bytes||
    !player->bytes||player->size<0x15f8||!b->init){
  *frontier=0x2db6b0;return GH_PLAYER_FRAME_ARGUMENT;
 }
 if(prompt_disabled(player->bytes,b->init))
  return GH_PLAYER_FRAME_OK;
 if(!player->alias_f0||!target->view.alias_f0||!bindings->action_buttons){
  *frontier=entry;return GH_PLAYER_FRAME_ARGUMENT;
 }
 float from[3],to[3];
 memcpy(from,player->alias_f0,12);memcpy(to,target->view.alias_f0,12);
 fenv_t env;
 if(feholdexcept(&env)){*frontier=0x1f7eb0;return GH_PLAYER_FRAME_NUMERIC;}
 if(fesetround(FE_TONEAREST)){
  (void)fesetenv(&env);*frontier=0x1f7eb0;return GH_PLAYER_FRAME_NUMERIC;
 }
 volatile float dx=to[0]-from[0],dz=to[2]-from[2];
 volatile float xx=dx*dx,zz=dz*dz;
 const float squared=xx+zz;
 if(fesetenv(&env)||!isfinite(squared)){
  *frontier=0x1f7eb0;return GH_PLAYER_FRAME_NUMERIC;
 }
 int near=squared<=2;
 if(near&&squared>=0.5f){
  float turn;
  const gh_player_target_status status=gh_player_target_angle_002da038(b->elf,b->elf_bytes,
     from,to,num(player->bytes+0x104),3.1415927f,&turn,frontier);
  if(status)return status==GH_PLAYER_TARGET_NUMERIC?GH_PLAYER_FRAME_NUMERIC:GH_PLAYER_FRAME_UNSUPPORTED;
  near=fabsf(turn)<0.2617994f;
 }
 const gh_action_set_request request={.priority=near?8:7,.life=(int)life,.callback_id=callback};
 int emitted;
 unsigned index;
 const gh_action_set_status status=gh_action_button_set_001f7858(
    bindings->action_buttons,&request,&emitted,&index,frontier);
 return status==GH_ACTION_SET_OK?GH_PLAYER_FRAME_OK:status==GH_ACTION_SET_UNSUPPORTED?
        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

gh_player_frame_status gh_game_player_interact_prompt_002dc108(
 const gh_player_idle_input_bindings *bindings,const gh_player_target *target,uint32_t *frontier)
{
 return player_action_prompt(bindings,target,0x2dc108,0x2dc1d0,7,frontier);
}

gh_player_frame_status gh_game_player_pickup_prompt_002dbd40(
 const gh_player_idle_input_bindings *bindings,const gh_player_target *target,uint32_t *frontier)
{
 if(!bindings||!target||!frontier)return GH_PLAYER_FRAME_ARGUMENT;
 *frontier=0;
 if(!target->handle)return GH_PLAYER_FRAME_OK;
 const gh_title_player_view *weapon=&target->view;
 if(!weapon->bytes||weapon->size<0x666)return GH_PLAYER_FRAME_ARGUMENT;
 const int raised=weapon->bytes[0x665]!=0;
 /* The idle, body and square callers pass the same 12A610 result.
  * Recheck the original branch and live availability before publishing. */
 const gh_pickup_branch branch =
     gh_player_pickup_kind_0012a610(&bindings->targets, h(weapon->bytes + 0x2fe));
 if (branch == GH_PICKUP_UNKNOWN) {
   *frontier = 0x12a6d4;
   return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 if (branch != GH_PICKUP_TEST || weapon->original_vtable214 != 0x42aa98 ||
     w(weapon->bytes + 0x214) != 0x42aa98 || !weapon->bytes[0x664]) {
   *frontier = raised ? 0x2dbfb0 : 0x2dbd40;
   return GH_PLAYER_FRAME_UNSUPPORTED;
 }
 /* 2DBFB0 uses the same 2DB7E0 proximity test, but action23 and 2DC078. */
 return player_action_prompt(bindings,target,raised?0x2dbfb0:0x2dbd40,
    raised?0x2dc078:0x2dbe08,raised?23:6,frontier);
}

static gh_player_frame_status cleanup(gh_player_idle_input *s)
{
 uint32_t frontier=0;
 const gh_player_frame_status status=gh_game_player_input_cleanup_0012bfb8(&s->b.frame,&frontier);
 return status?fail(s,frontier,status):GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status target_status(gh_player_idle_input*s,gh_player_target_status e,uint32_t pc){return fail(s,pc,e==GH_PLAYER_TARGET_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:e==GH_PLAYER_TARGET_NUMERIC?GH_PLAYER_FRAME_NUMERIC:GH_PLAYER_FRAME_CALLEE);}
/* Both input modes reach 123ACC. Only a fresh R2 edge while inactive
 * calls 2A9BC0, which also writes readiness for the cockpit. */
gh_player_frame_status gh_game_player_input_release_00123acc(
 const gh_player_frame_bindings *b,int *release,uint32_t *frontier)
{
 uint8_t *p=b->player->view.bytes,*heat=b->init->heat;
 *release=0;
 put(p+0x15f4,w(p+0x15f4)|0x400u);
 if(!(w((const uint8_t*)b->work+8)&2u)||heat[0x10])return GH_PLAYER_FRAME_OK;
 const float current=num(heat+4),threshold=num(heat+12);
 if(!isfinite(current)||!isfinite(threshold)){
  *frontier=0x2a9bc0;
  return GH_PLAYER_FRAME_NUMERIC;
 }
 *release=!(current<threshold);
 put(heat+0x14,(uint32_t)*release);
 return GH_PLAYER_FRAME_OK;
}
/* 12395C..123A08 is shared by mode 0 and mode 1. Mode 1
 * checks the authored cancel bits before ending Heat. */
gh_player_frame_status gh_game_player_input_heat_00123938(
 const gh_player_frame_bindings *b,int mode_one,int *expired,uint32_t *frontier)
{
 uint8_t *p=b->player->view.bytes,*heat=b->init->heat;
 const uint32_t flags=w(p+0x15f4);
 *expired=0;
 if(!(flags&0x10))return GH_PLAYER_FRAME_OK;

 float current=num(heat+4),minimum=num(heat+8),maximum=num(heat);
 if(!isfinite(current)||!isfinite(minimum)||!isfinite(maximum)){
  *frontier=0x2a9ad0;
  return GH_PLAYER_FRAME_NUMERIC;
 }
 if(current<minimum)current=minimum;
 float ratio=maximum!=0?current/maximum:0;
 if(!isfinite(ratio)){
  *frontier=0x2a9b50;
  return GH_PLAYER_FRAME_NUMERIC;
 }
 memcpy(heat+4,&current,4);
 put(heat+0x14,ratio<.5f?0:ratio<=.75f?1:2);
 const unsigned sequence=h(p+0x3ac);
 if(current>minimum||(flags&0x80200)||(p[0x2f4]==0&&p[0x2f5]==9)||
    (sequence&0xc)||(mode_one&&!(sequence&0x70)))return GH_PLAYER_FRAME_OK;

 const float threshold=num(heat+12);
 if(!isfinite(threshold)){
  *frontier=0x2a9cc8;
  return GH_PLAYER_FRAME_NUMERIC;
 }
 volatile float next_minimum=current-threshold;
 const float minimum_value=next_minimum<0?0:next_minimum;
 heat[0x10]=0;
 memcpy(heat+8,&minimum_value,4);
 put(p+0x54c,0x40400000);
 p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
 p[0x2f5]=9;
 *expired=1;
 return GH_PLAYER_FRAME_OK;
}
enum player_input_mode { IDLE_INPUT, REACTION_INPUT, DODGE_INPUT };
/* 1169D8 -> 2C2638. The first enabled kind 12 containing the player's
 * world position supplies both the center and the additional scalar.
 * The heat byte is tested only after this traversal succeeds. */
gh_player_frame_status gh_game_player_r700_area_input_001169d8(
 const gh_player_frame_bindings *b,int *found,uint32_t *pc)
{
  if (!b || !found || !pc || !b->work || !b->player)
    return GH_PLAYER_FRAME_ARGUMENT;
  *found = 0;
  *pc = 0;
  /*1169F8 returns0 outsideR700. Inside,2C2638 still traverses the
  * original type12 records before testing the live Heat byte. */
  if (b->work->room != 0x700)
    return GH_PLAYER_FRAME_OK;
  const gh_title_player_view *v = &b->player->view;
  gh_scene_at_manager *at = b->scene_at;
  if (!b->init || !v->bytes || v->size < 0x59c || !at || !at->ready || !v->alias_f0) {
    *pc = 0x2c2638;
    return GH_PLAYER_FRAME_UNSUPPORTED;
  }
  float point[3];
  memcpy(point, v->alias_f0, sizeof(point));
  gh_at_native_unit unit;
  if (gh_scene_at_first_unit_002c30c0(at, &unit)) {
    *pc = 0x2c30c0;
    return GH_PLAYER_FRAME_UNSUPPORTED;
  }
 size_t limit=gh_scene_at_native_unit_count(at);
 while(unit.bytes){
  const uint8_t *p=unit.bytes;
  if(!limit--||unit.size!=0x9c){*pc=0x2c30c8;return GH_PLAYER_FRAME_UNSUPPORTED;}
  if((p[0x34]&1u)&&p[0x35]==12){
   int inside=0;
   if(w(p+0x48)){*pc=0x2c1d68;return GH_PLAYER_FRAME_UNSUPPORTED;}
   if(gh_scene_at_region_contains_001f83e8(p+4,point,&inside)){*pc=0x1f83e8;return GH_PLAYER_FRAME_UNSUPPORTED;}
   if(inside){
    float center[3];
    if(gh_scene_at_center_002c0e78(unit,center)){*pc=0x2c0e78;return GH_PLAYER_FRAME_UNSUPPORTED;}
    if(!b->init->heat[0x10]){memcpy(v->bytes+0x580,center,12);memcpy(v->bytes+0x598,p+0x10,4);*found=1;}
    return GH_PLAYER_FRAME_OK;
   }
  }
  if(gh_scene_at_next_unit_002c30c8(at,unit,&unit)){*pc=0x2c30c8;return GH_PLAYER_FRAME_UNSUPPORTED;}
 }
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status r700_area(gh_player_idle_input *s, int *found)
{
  uint32_t pc = 0;
  gh_player_frame_status e = gh_game_player_r700_area_input_001169d8(&s->b.frame, found, &pc);
  return e ? fail(s, pc ? pc : 0x1169d8, e) : GH_PLAYER_FRAME_OK;
}

/* Original12C758 is shared by all three transcribed124370 input paths.
 * A false type13 query returns normally. The genuine hit calls2DBE98;
 * that active jump-prompt producer remains its exact next frontier. */
gh_player_frame_status gh_game_player_area13_input_0012c758(
 const gh_player_frame_bindings*b,uint32_t*pc)
{
 if(!b||!pc||!b->work||!b->player||!b->player->view.bytes||b->player->view.size<0x6a4)return GH_PLAYER_FRAME_ARGUMENT;
 *pc=0;const uint8_t*p=b->player->view.bytes;
 if(h((const uint8_t*)b->work+0x5b0)!=0x608||w(p+0x698)||w(p+0x6a0))return GH_PLAYER_FRAME_OK;
 if(!b->auxiliary_bindings_known||b->aux_698||b->aux_6a0){*pc=0x12c758;return GH_PLAYER_FRAME_UNSUPPORTED;}
 if(!b->scene_at||!b->player->view.alias_f0){*pc=0x2c2568;return GH_PLAYER_FRAME_UNSUPPORTED;}
 int hit=0;const gh_scene_at_status e=gh_scene_at_type13_region_002c2568(b->scene_at,(const float*)b->player->view.alias_f0,NULL,&hit,pc);
 if(e)return e==GH_AT_ARGUMENT?GH_PLAYER_FRAME_ARGUMENT:GH_PLAYER_FRAME_UNSUPPORTED;
 if(hit){*pc=0x2dbe98;return GH_PLAYER_FRAME_UNSUPPORTED;}
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status body(gh_player_idle_input*s,int*out,enum player_input_mode mode){gh_player_frame_bindings*b=&s->b.frame;uint8_t*p=b->player->view.bytes,*heat=b->init->heat;const uint8_t*work=(const uint8_t*)b->work;uint32_t pc=0,flags;
 if(!s->phase&&mode!=REACTION_INPUT){
  int expired;
  gh_player_frame_status status=gh_game_player_input_heat_00123938(b,mode==DODGE_INPUT,&expired,&pc);
  if(status)return fail(s,pc,status);
  if(expired)return done(s,out,1);
 }
 if(mode==DODGE_INPUT&&!s->phase){
  const unsigned seq=h(p+0x3ac);
  const unsigned pressed=w(work+8);
  const int face=p[0x621]||p[0x622]||p[0x623];
  if(seq&0x40u){
    if (b->work->room == 0x700) {
      int found;
      gh_player_frame_status e = r700_area(s, &found);
      if (e)
        return e;
      if (found)
        return transition(s, out, 0x37, 0);
    }
   if(w(work+0x5d8)&0x2000000u){
    if(!p[0x2f4]&&!p[0x2f5])return done(s,out,0);
    gh_player_frame_status e=cleanup(s);
    if(e)return e;
    return transition(s,out,0,0);
   }
  }
  /* 123AB8 gates both the fresh R2 check and buffered R1 by SEQ10.
   * 123B14 consults stock before any face button or close-action scan.
   * SEQ40 alone keeps these buffers intact and goes straight to 1240DC. */
  if((seq&0x10u)&&(p[0x624]||(pressed&7u)||face))s->phase=4;
  else s->phase=16;
 }
 if(mode==REACTION_INPUT&&!s->phase){
  if(!(h(p+0x3ac)&0x10u))return fail(s,0x123acc,GH_PLAYER_FRAME_ARGUMENT);
  /* 123AB8 admits recovery on SEQ10. 123AE0 then checks fresh R2
   * before the buffered R1 and face buttons, just as it does on dodge.
   * Phase 4 keeps the activation check and its 2A9BC0 latch together. */
  s->phase=4;
 }
 if(!s->phase)s->phase=1;
 if(s->phase==1){flags=w(p+0x15f4);if(!(flags&0x10)&&!heat[0x10]&&!(flags&0x20)){put(p+0x15f4,flags|0x20);s->effect=(gh_player_frame_effect_request){&b->player->view,0x2e,0,0,0xffffffffu,-1,0};s->phase=2;}else s->phase=3;}
 if(s->phase==2){if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);gh_player_frame_status e=b->effect_create(b->effect_context,&s->effect,&pc);if(e)return fail(s,pc?pc:0x306528,e);s->phase=3;}
 if(s->phase==3){
  if(h(work+0x5b0)==0x700){
   int found;gh_player_frame_status status=r700_area(s,&found);if(status)return status;
   if(found)return transition(s,out,0x37,0);
  }
  s->phase=4;
 }
 if(s->phase==4){
  if(w(work+0x5d8)&0x2000000){
   if(!p[0x2f4]&&!p[0x2f5])return done(s,out,0);
   gh_player_frame_status e=cleanup(s);if(e)return e;
   return transition(s,out,0,0);
  }
  int release;
  const gh_player_frame_status status=gh_game_player_input_release_00123acc(b,&release,&pc);
  if(status)return fail(s,pc,status);
  if(release)return transition(s,out,8,0);
  if(!b->auxiliary_bindings_known)return fail(s,0x123b14,GH_PLAYER_FRAME_UNSUPPORTED);
  if(p[0x624]&&!b->aux_6a0&&!w(p+0x6a0)){
   if(!b->save.bytes||b->save.size<=0xa8)return fail(s,0x1fac58,GH_PLAYER_FRAME_UNSUPPORTED);
   if(b->save.bytes[0xa8])return transition(s,out,0x2b,0);
  }
  if(b->aux_698||w(p+0x698)||w(p+0x6a0))return fail(s,0x123b14,GH_PLAYER_FRAME_UNSUPPORTED);
  if(b->aux_6a0&&(p[0x621]||p[0x622]||p[0x623]))return transition(s,out,0x16,0);
  s->phase=13;
 }
 if(s->phase==13){
  if(!h(p+0x5e0)){
   gh_player_idle_target_result result;
   const gh_player_target_status e=gh_player_scan_close_action_00123ba8(
       &s->b.targets,b->init,s->b.action_buttons,&result,&pc);
   if(e)return target_status(s,e,pc);
   if(result.transitioned){
    put(p+0x640,result.target_640.handle);
    return done(s,out,1);
   }
  }
  s->phase=14;
 }
 if(s->phase==14){
  if(p[0x622]){
   gh_player_target selected={.handle=w(p+0x640)};
   if(selected.handle&&(int8_t)p[0x648]>0){
    if(!s->b.targets.resolve)return fail(s,0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_target_status e=s->b.targets.resolve(s->b.targets.context,selected.handle,&selected.view,&pc);
    if(e)return target_status(s,e,pc?pc:0x124540);
   }
   gh_player_target_status e=gh_player_attack_target_00124540(&s->b.targets,b->init,&selected,&pc);
   if(e)return target_status(s,e,pc?pc:0x124540);
   if(selected.handle){
    int variant;
    e=gh_player_attack_height_00123d04(&s->b.targets,&selected,&variant,&pc);
    if(e)return target_status(s,e,pc);
    if(variant>=0)return transition(s,out,0x10,(unsigned)variant);
   }
  }
  s->phase=5;
 }
 if(s->phase==5){if(s->b.targets.player!=&b->player->view)return fail(s,0x129cc8,GH_PLAYER_FRAME_ARGUMENT);gh_player_target_status e=gh_player_small_object_gate_00129cc8(&s->b.targets,&pc);if(e)return target_status(s,e,pc);s->phase=6;}
 if(s->phase==6){/*2948C8's TWO original fields, notenemy_kept16. */if(w(b->init->enemies+0x5ac)||w(b->init->enemies+0x5b0))return fail(s,0x2948c8,GH_PLAYER_FRAME_UNSUPPORTED);s->phase=7;}
 if(s->phase==7&&p[0x623]){
  int selected;
  const gh_player_frame_status status=gh_player_circle_input_00123de4(
      &b->player->view,b->save,mode!=IDLE_INPUT,&selected,&pc);
  return status?fail(s,pc,status):done(s,out,selected);
 }
 if(s->phase==7&&!p[0x623]&&p[0x622]){
  int selected;
  gh_player_frame_status e=gh_player_triangle_input_00123f44(&b->player->view,b->save,
      mode!=IDLE_INPUT,&selected,&pc);
  if(e)return fail(s,pc,e);
  if(selected||mode!=IDLE_INPUT)return done(s,out,selected);
 }
 if(s->phase==7&&!p[0x623]&&!p[0x622]&&p[0x621]){
  int selected;
  gh_player_frame_status e=gh_player_square_input_00123fc8(&b->player->view,b->save,b->init,mode!=IDLE_INPUT,&selected,&pc);
  if(e)return fail(s,pc,e);
  if(selected||mode!=IDLE_INPUT)return done(s,out,selected);
 }
 /* A rejected R1 or unready R2 resumes at 124098. Mode one still
  * tests SEQ40, SEQ10 and SEQ20 separately before the movement tail. */
 if(s->phase==7&&mode!=IDLE_INPUT){
  if((w(work+8)&1u)&&!b->aux_6a0&&!w(p+0x6a0)){
   if(h(p+0x2f4)==0xa00)return done(s,out,0);
   return transition(s,out,10,0);
  }
  /* In a hurt animation the caller handles movement. A fresh turn
   * still has to go through 1240DC first, so SEQ40 can dodge before
   * 124254 tests bit 4 under SEQ10. */
  if(mode==REACTION_INPUT&&!(w(work+8)&4u))return done(s,out,0);
  s->phase=16;
 }
 if(s->phase==16){
  const unsigned seq=h(p+0x3ac);
  if(seq&0x40u){
   if(!b->auxiliary_bindings_known||b->aux_698||b->aux_6a0||w(p+0x698)||w(p+0x6a0))
    return fail(s,0x1240f8,GH_PLAYER_FRAME_UNSUPPORTED);
   if(gh_game_player_buffered_evade_00124110(p))return done(s,out,1);
   put(p+0x15f4,w(p+0x15f4)|0x400u);
   if(p[0x61e]){
    if(!b->camera||!b->camera->constructed||!b->camera->identity)
     return fail(s,0x138f88,GH_PLAYER_FRAME_UNSUPPORTED);
    if(((uint32_t)b->camera->identity->mode&1u)&&w(b->camera->fields+0x520))return done(s,out,0);
    const gh_player_frame_status status=gh_game_player_directional_dodge_00124154(&b->player->view,&pc);
    return status?fail(s,pc,status):done(s,out,1);
   }
  }
  if(seq&0x10u){
   put(p+0x15f4,w(p+0x15f4)|0x400u);
   if(w(work+8)&4u){
    if(h(p+0x2f4)==0x400)return done(s,out,0);
    return transition(s,out,4,0);
   }
  }
  if((seq&0x40u)&&!w(p+0x698)&&!w(p+0x6a0))put(p+0x15f4,w(p+0x15f4)|0x100u);
  if(!(seq&0x20u))return done(s,out,0);
  put(p+0x15f4,w(p+0x15f4)|0x400u);
  s->phase=8;
 }
 if(s->phase==7){if(p[0x621]){if(p[0x61f]&&num(p+0x608)>2.3561945f)return fail(s,0x12c000,GH_PLAYER_FRAME_UNSUPPORTED);if(w(p+0x15f4)&0x8000)return transition(s,out,12,0);return fail(s,0x12c000,GH_PLAYER_FRAME_UNSUPPORTED);}if(w(work+8)&1){if(!p[0x2f4]&&p[0x2f5]==10)return done(s,out,0);return transition(s,out,10,0);}if(gh_game_player_buffered_evade_00124110(p))return done(s,out,1);
  put(p+0x15f4,w(p+0x15f4)|0x400);if(p[0x61e]){if(!b->camera||!b->camera->constructed||!b->camera->identity)return fail(s,0x138f88,GH_PLAYER_FRAME_UNSUPPORTED);if(((uint32_t)b->camera->identity->mode&1u)&&w(b->camera->fields+0x520))return done(s,out,0);
  const gh_player_frame_status status=gh_game_player_directional_dodge_00124154(&b->player->view,&pc);
  return status?fail(s,pc,status):done(s,out,1);
 }if(w(work+8)&4){if(!p[0x2f4]&&p[0x2f5]==4)return done(s,out,0);return transition(s,out,4,0);}put(p+0x15f4,w(p+0x15f4)|0x500);s->phase=8;}
 if(s->phase==8){if(w(p+0x15f4)&0x20){gh_player_target_status e=gh_player_pickup_target_0012a610(&s->b.targets,&s->pickup,&pc);if(e)return target_status(s,e,pc);/* Typed companion is original69C; nohostpointer truncation. */put(p+0x69c,0);s->phase=9;}else s->phase=12;}
 if(s->phase==9){
  const gh_player_frame_status e=gh_game_player_pickup_prompt_002dbd40(&s->b,&s->pickup,&pc);
  if(e)return fail(s,pc?pc:0x2dbd40,e);
  s->phase=15;
 }
 if(s->phase==15){
  const gh_player_target_status e=gh_player_interact_target_0012b328(&s->b.targets,&s->interaction,&pc);
  if(e)return target_status(s,e,pc);
  put(p+0x6a4,0);s->phase=10;
 }
 if(s->phase==10){
  gh_player_frame_status e=gh_game_player_interact_prompt_002dc108(&s->b,&s->interaction,&pc);
  if(e)return fail(s,pc?pc:0x2dc108,e);
  s->phase=11;
 }
 if(s->phase==11){const gh_player_frame_status e=gh_game_player_area13_input_0012c758(b,&pc);if(e)return fail(s,pc?pc:0x12c758,e);s->phase=12;}
 if(s->phase==12){if(!p[0x61f]){if(mode==DODGE_INPUT)return done(s,out,0);if((int8_t)p[0x1601]>0||(int8_t)p[0x1602]>0)return done(s,out,0);if(!p[0x2f4]&&!p[0x2f5])return done(s,out,0);gh_player_frame_status e=cleanup(s);if(e)return e;return transition(s,out,0,0);}float angle=num(p+0x608),magnitude=num(p+0x60c);if(!isfinite(angle)||!isfinite(magnitude))return fail(s,0x1243a0,GH_PLAYER_FRAME_NUMERIC);unsigned next=angle<1.2217305f?(magnitude>=10000?2:1):angle>2.0943952f?3:0;if(!p[0x2f4]&&p[0x2f5]==next)return done(s,out,0);gh_player_frame_status e=cleanup(s);if(e)return e;return transition(s,out,next,next==2&&(w(p+0x15f4)&0x4000)?1:0);}
 return fail(s,0x123938,GH_PLAYER_FRAME_ARGUMENT);
}
static gh_player_frame_status player_input(gh_player_idle_input*s,const gh_player_idle_input_bindings*b,int*out,enum player_input_mode mode){if(!s||!b||!out||!b->frame.player||!b->frame.player->view.bytes||b->frame.player->view.size<GH_TITLE_PLAYER_BYTES||!b->frame.work||!b->frame.init)return GH_PLAYER_FRAME_ARGUMENT;const uint8_t binding=(uint8_t)(mode+1);if(s->bound&&(s->source_bindings!=b||s->bound!=binding))return GH_PLAYER_FRAME_BUSY;if(!s->bound){s->b=*b;s->source_bindings=b;s->bound=binding;}if(s->phase==100)return fail(s,0x123938,GH_PLAYER_FRAME_BUSY);fenv_t env;if(feholdexcept(&env))return GH_PLAYER_FRAME_NUMERIC;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_PLAYER_FRAME_NUMERIC;}gh_player_frame_status e=body(s,out,mode);if(fesetenv(&env))return GH_PLAYER_FRAME_NUMERIC;return e;}

gh_player_frame_status gh_game_player_idle_input_00123938(gh_player_idle_input *s,
 const gh_player_idle_input_bindings *b,int *out)
{
 return player_input(s,b,out,IDLE_INPUT);
}

gh_player_frame_status gh_game_player_reaction_input_active_00123acc(gh_player_idle_input *s,
 const gh_player_idle_input_bindings *b,int *out)
{
 return player_input(s,b,out,REACTION_INPUT);
}

gh_player_frame_status gh_player_idle_input_begin(gh_player_idle_input*s){if(!s)return GH_PLAYER_FRAME_ARGUMENT;if(s->bound&&s->phase!=100)return GH_PLAYER_FRAME_BUSY;s->phase=0;s->frontier=0;s->bound=0;s->source_bindings=NULL;return GH_PLAYER_FRAME_OK;}

gh_player_frame_status gh_game_player_idle_cleanup_0012bfb8(gh_player_idle_input*s){if(!s||!s->bound)return GH_PLAYER_FRAME_ARGUMENT;return cleanup(s);}

gh_player_frame_status gh_game_player_dodge_input_00123938(gh_player_idle_input *s,
 const gh_player_idle_input_bindings *b,int *out)
{
 return player_input(s,b,out,DODGE_INPUT);
}
