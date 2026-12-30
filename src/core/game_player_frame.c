#include "sdk_rotation_trig.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r700_em24_wide45.h"
#include "game_player_frame.h"
#include "game_roulette.h"
#include "game_actor_motion_r301_em0c_grab.h"
#include "game_actor_motion_r506_grab.h"
#include "game_actor_motion_r301_armed47.h"
#include "game_actor_motion_r301_armed16.h"
#include "game_actor_motion_r301_devil222_attack.h"
#include "game_actor_motion_r204_unarmed.h"
#include "game_actor_motion_r204_far_exchange.h"
#include "game_actor_motion_r205_carrier_combo.h"
#include "game_om364_runtime_owner.h"
#include "game_actor_motion_em26_32.h"
#include "game_om_r700_36a_flight.h"
#include "game_player_r700_sink_effect.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r805_attack.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r804_entry.h"
#include "game_enemy_r704.h"
#include "frame_state.h"
#include "game_actor_motion_r406_ranged.h"
#include "game_player_heat.h"
#include "game_actor_motion_arena_md2.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_escort29.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_om307.h"
#include "game_om359.h"
#include "game_om_frame.h"
#include "game_om_plank.h"
#include "game_om_r202_dagger.h"
#include "game_player_attack_hitarea.h"
#include "game_action_button_set.h"
#include "game_player_idle_input.h"
#include "game_player_carry.h"
#include "game_player_walk.h"
#include "game_player_run.h"
#include "id_layout_rotation.h"
#include "game_scene_at_geometry.h"
#include "game_actor_finish_model.h"
#include "game_hitarea_frame.h"
#include "game_player_root_delta.h"
#include "game_player_post_init.h"
#include "game_enemy_ems.h"
#include "game_enemy_damage.h"
#include "game_enemy_row2.h"
#include "native_player_take_summary.h"
#include <string.h>
#include <math.h>
#include "game_player_om3be_em56.inc"
#include <fenv.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static float number(uint32_t n){float f;memcpy(&f,&n,4);return f;}
static void sf(void*p,float f){memcpy(p,&f,4);}
static float sub(float a,float b){volatile float f=a-b;return f;}
static float add(float a,float b){volatile float f=a+b;return f;}
static gh_player_frame_status player_frame_failure(gh_game_player_frame *s,uint32_t pc,
    gh_player_frame_status status,unsigned line)
{
    s->frontier=pc;
    s->frontier_line=line;
    return status;
}
static gh_player_frame_status fail_at_source(gh_game_player_frame *s,uint32_t pc,
 gh_player_frame_status status,const char *caller,unsigned line)
{
 gh_player_take_frontier_emit(s,pc,(unsigned)status,caller,line);
 return player_frame_failure(s,pc,status,line);
}
#define fail(s,pc,e) fail_at_source((s),(pc),(e),__func__,__LINE__)
static gh_player_frame_status enemy_focus(gh_game_player_frame *s,float range,float cone,gh_player_target *out)
{
 const gh_player_frame_bindings *b=&s->b;
 if(!b->idle_input_bindings){
  if(b->init->enemy_top||w(b->init->enemies+0x500))return fail(s,0x291010,GH_PLAYER_FRAME_UNSUPPORTED);
  *out=(gh_player_target){0};
  return GH_PLAYER_FRAME_OK;
 }
 const gh_player_target_bindings *targets=&b->idle_input_bindings->targets;
 if(targets->player!=&b->player->view)return fail(s,0x291010,GH_PLAYER_FRAME_ARGUMENT);
 uint32_t pc=0;
 gh_player_target_status status=gh_player_enemy_target_00291010(targets,b->init,range,cone,out,&pc);
 if(!status)return GH_PLAYER_FRAME_OK;
 return fail(s,pc?pc:0x291010,status==GH_PLAYER_TARGET_NUMERIC?GH_PLAYER_FRAME_NUMERIC:
  status==GH_PLAYER_TARGET_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
}
static void decrement_byte(uint8_t*p){if(*p)*p=(uint8_t)(*p-1u);}
static void decrement_half(uint8_t*p){uint16_t n;memcpy(&n,p,2);if(n){n=(uint16_t)(n-1u);memcpy(p,&n,2);}}
static void history_clear(uint8_t*p){memset(p+0x1644,0,20);}
static void history_push(uint8_t*p,uint32_t value){for(unsigned i=0;i<5;i++)if(!w(p+0x1644+i*4)){put(p+0x1644+i*4,value);put(p+0x1658,15);return;}}
gh_player_frame_status gh_game_player_button_history_00126820(gh_title_player_view*v,const gh_boot_work*work){if(!v||!v->bytes||v->size<0x165c||!work)return GH_PLAYER_FRAME_ARGUMENT;uint8_t*p=v->bytes;uint32_t pressed=w((const uint8_t*)work+8);if(!(pressed&0x90)){uint32_t n=w(p+0x1658);if(!n)history_clear(p);else put(p+0x1658,n-1);}else if(pressed&0x10){history_clear(p);history_push(p,2);}else history_push(p,1);return GH_PLAYER_FRAME_OK;}
static int same(const gh_player_frame_bindings *a, const gh_player_frame_bindings *b)
{
  return a->player == b->player && a->work == b->work && a->init == b->init && a->camera == b->camera &&
         a->opacity_camera == b->opacity_camera && a->save.bytes == b->save.bytes &&
         a->save.size == b->save.size && a->scenario.bytes == b->scenario.bytes &&
         a->scenario.size == b->scenario.size && a->effects == b->effects &&
         a->current_player == b->current_player && a->elf == b->elf && a->elf_bytes == b->elf_bytes &&
         a->numeric_policy == b->numeric_policy && a->effect_create == b->effect_create &&
         a->effect_context == b->effect_context && a->scene_at == b->scene_at &&
         a->take_object == b->take_object && a->give_objects == b->give_objects && a->solids == b->solids &&
         a->collision_pairs == b->collision_pairs && a->enemies == b->enemies &&
         a->take_binding_known == b->take_binding_known && a->give_binding_known == b->give_binding_known &&
         a->give_present_mask == b->give_present_mask && a->model == b->model &&
         a->resource == b->resource && a->resource_bytes == b->resource_bytes && a->rate == b->rate &&
         a->initialize_motion == b->initialize_motion && a->advance_motion == b->advance_motion &&
         a->motion_context == b->motion_context && a->death_fade == b->death_fade &&
         a->grab_camera == b->grab_camera && a->grab_attacker == b->grab_attacker &&
         a->grab_attacker_retired == b->grab_attacker_retired &&
         a->grab_attacker_handle == b->grab_attacker_handle &&
         a->grab_resource.bytes == b->grab_resource.bytes &&
         a->grab_resource.size == b->grab_resource.size && a->aux_698 == b->aux_698 &&
         a->aux_6a0 == b->aux_6a0 && a->auxiliary_bindings_known == b->auxiliary_bindings_known &&
         a->idle_input == b->idle_input && a->idle_input_bindings == b->idle_input_bindings &&
         a->node_cache == b->node_cache && a->door_probe == b->door_probe &&
         a->door_context == b->door_context && a->actors == b->actors &&
         a->ground_globals == b->ground_globals && a->ik_globals == b->ik_globals &&
         a->atan_coeff == b->atan_coeff && a->opacity_globals == b->opacity_globals &&
         a->aux_68c == b->aux_68c && a->auxiliary_68c_binding_known == b->auxiliary_68c_binding_known &&
         a->target_644 == b->target_644 && a->cockpit_flags_1ca0 == b->cockpit_flags_1ca0 &&
         a->square_attack == b->square_attack && a->square_context == b->square_context &&
         a->damage_sound == b->damage_sound && a->damage_sound_context == b->damage_sound_context &&
         a->damage_effect == b->damage_effect && a->cannon_effect == b->cannon_effect &&
         a->damage_abort == b->damage_abort && a->damage_camera_exit == b->damage_camera_exit &&
         a->damage_context == b->damage_context && a->damage_vibration_rows == b->damage_vibration_rows &&
         a->paper_release == b->paper_release && a->paper_context == b->paper_context &&
         a->interact_prop == b->interact_prop && a->throw_prop == b->throw_prop &&
         a->drop_prop == b->drop_prop && a->roulette_target_owner == b->roulette_target_owner &&
         a->roulette_time_scale == b->roulette_time_scale &&
         a->roulette_projectile == b->roulette_projectile &&
         a->roulette_stop_sound == b->roulette_stop_sound;
}
static int elf_word(const gh_player_frame_bindings*b,uint32_t address,uint32_t*out){const uint8_t*p=b->elf;size_t n=b->elf_bytes;if(!p||n<52||memcmp(p,"\177ELF\1\1\1",7))return 0;uint32_t ph=w(p+28);uint16_t size,count;memcpy(&size,p+42,2);memcpy(&count,p+44,2);if(size!=32||count>128||ph>n||(size_t)count*32>n-ph)return 0;for(unsigned i=0;i<count;i++){const uint8_t*q=p+ph+i*32;uint32_t base=w(q+8),off=w(q+4),files=w(q+16);if(w(q)!=1||address<base||(uint64_t)address+4>(uint64_t)base+files)continue;uint64_t o=(uint64_t)off+address-base;if(o>n||4>n-o)return 0;*out=w(p+(size_t)o);return 1;}return 0;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void sh(uint8_t*p,uint16_t n){memcpy(p,&n,2);}
static gh_player_frame_status devil_grab_fail(gh_player_devil_grab_call *s,uint32_t *frontier,
 uint32_t pc,gh_player_frame_status status)
{
 s->frontier=*frontier=pc;
 return status;
}
static int same_devil_grab(const gh_player_devil_grab_bindings *a,const gh_player_devil_grab_bindings *b)
{
 return a->player==b->player&&a->init==b->init&&a->work==b->work&&a->enemies==b->enemies&&
  a->attacker==b->attacker&&a->abort_00126770==b->abort_00126770&&
  a->se_stop_002cbba0==b->se_stop_002cbba0&&a->context==b->context;
}
gh_player_frame_status gh_game_player_devil_grab_00129718(gh_player_devil_grab_call *s,
 const gh_player_devil_grab_bindings *b,unsigned argument,uint32_t *frontier)
{
 if(!frontier)return GH_PLAYER_FRAME_ARGUMENT;
 *frontier=0;
 if(!s||!b||!b->player||!b->player->view.bytes||b->player->view.size<0x1660||
    !b->init||!b->work||!b->enemies||!b->attacker)return GH_PLAYER_FRAME_ARGUMENT;
 if(s->stage>6||(!s->bound&&s->stage))
  return devil_grab_fail(s,frontier,0x129718,GH_PLAYER_FRAME_ARGUMENT);
 if(s->bound&&(!same_devil_grab(&s->b,b)||s->argument!=argument))
  return devil_grab_fail(s,frontier,0x129718,GH_PLAYER_FRAME_BUSY);
 if(s->bound&&s->stage==6){s->frontier=0;return GH_PLAYER_FRAME_OK;}
 const gh_enemy_entry *entry=b->attacker;
 const gh_title_player_view *actor=&entry->object.view;
 const uint8_t *enemy=actor->bytes;
 const gh_title_player_view *player=&b->player->view;
 gh_enemy_ems_live live;
 if(argument!=5||entry->b.work!=b->work||entry->b.init!=b->init||
    !entry->published||!entry->handle||!enemy||actor->size<0x1944||
    actor->original_vtable214!=0x4479c8||w(enemy+0x214)!=0x4479c8||
    half(enemy+0x2fe)!=0x220||w(enemy+0x564)!=entry->request.dependency_kind||half(enemy+0x640)!=0xff||
    enemy[0x1650]||w(enemy+0x16c4)||w(enemy+0x2f4)!=0x5000||
    !gh_enemy_entry_devil_hold_source(entry)||
    player->original_vtable214!=0x41d220||w(player->bytes+0x214)!=0x41d220||
    half(player->bytes+0x2fe)!=0x100||
    gh_enemy_ems_live_at(b->enemies,entry->handle,&live)||!live.devil||live.enemy202||
    live.devil_entry!=entry||live.actor!=&entry->object||live.init!=b->init)
  return devil_grab_fail(s,frontier,0x129718,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->bound){s->b=*b;s->argument=argument;s->attacker_handle=entry->handle;s->bound=1;}
 uint8_t *p=b->player->view.bytes;
 if(s->stage==0){
  /* Actual41CE24 ->129794 sets class1 selector0D before126770. */
  put(p+0x2f4,0x00000d01);
  s->stage=1;
 }
 if(s->stage==1){
  if(!b->abort_00126770)return devil_grab_fail(s,frontier,0x126770,GH_PLAYER_FRAME_UNSUPPORTED);
  uint32_t pc=0;
  gh_player_frame_status status=b->abort_00126770(b->context,b->player,&pc);
  if(status)return devil_grab_fail(s,frontier,pc?pc:0x126770,status);
  s->stage=2;
 }
 if(s->stage==2){
  s->pending_sound=w(p+0x1620);
  put(p+0x54c,0x40a00000);
  s->stage=3;
 }
 if(s->stage==3){
  /* Original2CBBA0 handle0 is a genuine early return. Preserve a positive
   * handle and the already committed cooldown across a suspended stop. */
  if(s->pending_sound){
   if(!b->se_stop_002cbba0)return devil_grab_fail(s,frontier,0x2cbba0,GH_PLAYER_FRAME_UNSUPPORTED);
   uint32_t pc=0;
   gh_player_frame_status status=b->se_stop_002cbba0(b->context,s->pending_sound,&pc);
   if(status)return devil_grab_fail(s,frontier,pc?pc:0x2cbba0,status);
  }
  put(p+0x1620,0);
  s->stage=4;
 }
 if(s->stage==4){
  /* Actual2930F0 and292030(manager,2), with signed minimum semantics. */
  int32_t count;memcpy(&count,b->init->enemies+0x514,4);
  b->init->enemies[0x53c]=2;
  if(count<2)put(b->init->enemies+0x514,2);
  s->stage=5;
 }
 if(s->stage==5){
  put(p+0x694,s->attacker_handle);
  s->stage=6;
 }
 s->frontier=0;
 return GH_PLAYER_FRAME_OK;
}
static int heat_rank(const uint8_t*h,float current,uint32_t*out){float maximum=number(w(h));if(!isfinite(current)||!isfinite(maximum))return 0;volatile float ratio=maximum!=0?current/maximum:0;if(!isfinite(ratio))return 0;*out=ratio<.5f?0:(ratio<=.75f?1:2);return 1;}
static gh_player_frame_status heat_frame(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes,*h=b->init->heat;uint32_t flags=w(p+0x15f4),pc=0;const uint8_t*work=(const uint8_t*)b->work;
 if(!s->heat_stage){
  if(w(p+0x6a8)&&!(flags&0x20)){
   if(!b->paper_release)return fail(s,0x1cf6e0,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->paper_release(b->paper_context,&b->player->view,b->save,&pc);
   if(status)return fail(s,pc?pc:0x1cf6e0,status);
   if(w(p+0x6a8))return fail(s,0x1234a8,GH_PLAYER_FRAME_CALLEE);
  }
  if(p[0x2f4]==5||p[0x2f4]==6){s->heat_stage=7;return GH_PLAYER_FRAME_OK;}s->heat_stage=1;
 }
 if(s->heat_stage==1){if(w(work+0x58c)&0x80000){if(!b->save.bytes||b->save.size<0x158)return fail(s,0x1fabb0,GH_PLAYER_FRAME_ARGUMENT);float maximum=number(w(h));uint32_t rank;if(!heat_rank(h,maximum,&rank))return fail(s,0x2a9b50,GH_PLAYER_FRAME_NUMERIC);sf(h+4,maximum);put(h+0x14,rank);unsigned count=0,slots=b->save.bytes[0x156];if(slots>6)slots=6;for(unsigned i=0;i<slots;i++)if(b->save.bytes[0xa8+i])count++;if(count<3)for(unsigned i=0;i<slots;i++)if(!b->save.bytes[0xa8+i]){b->save.bytes[0xa8+i]=1;break;}}s->heat_stage=2;}
 if(s->heat_stage==2){if(h[0x10]&&!(flags&0x200)){uint32_t constant;if(!elf_word(b,0x3bd4a0,&constant))return fail(s,0x123460,GH_PLAYER_FRAME_ARGUMENT);float rate=number(constant),factor=number(w(p+0x5a8)),current=number(w(h+4)),minimum=number(w(h+8));if(!isfinite(rate)||!isfinite(factor)||!isfinite(current)||!isfinite(minimum))return fail(s,0x2a9ad0,GH_PLAYER_FRAME_NUMERIC);if(flags&0x80000){volatile float quarter=rate*.25f;rate=quarter;}volatile float drain=rate*factor,result=current-drain;float next=result;if(next<minimum)next=minimum;uint32_t rank;if(!heat_rank(h,next,&rank))return fail(s,0x2a9b50,GH_PLAYER_FRAME_NUMERIC);sf(h+4,next);put(h+0x14,rank);}s->heat_stage=3;}
 if(s->heat_stage==3){if(!(flags&0x20)){if(half(p+0x5f2)==3){s->heat_stage=6;}else{sh(p+0x5f2,3);unsigned mode=b->save.bytes&&b->save.size>0xae?b->save.bytes[0xae]:0;int special=mode==1||mode==3||mode==5||mode==7;s->pending_effect=(gh_player_frame_effect_request){special?b->current_player:&b->player->view,special?0x72:0x21,0,0,3,-1,0};s->heat_stage=5;}}else{float current=number(w(h+4)),threshold=number(w(h+12));if(!isfinite(current)||!isfinite(threshold))return fail(s,0x2a9bc0,GH_PLAYER_FRAME_NUMERIC);s->heat_ready=(uint8_t)(!(current<threshold));put(h+0x14,s->heat_ready);unsigned phase=half(p+0x5f2);if((!s->heat_ready&&phase==0)||(s->heat_ready&&phase==1))s->heat_stage=6;else s->heat_stage=4;}}
 if(s->heat_stage==4){if(!b->effects)return fail(s,0x306200,GH_PLAYER_FRAME_UNSUPPORTED);unsigned slot;gh_effect_status e=gh_game_effect_release_00306200(b->effects,&b->player->view,3,2,&pc,&slot);if(e)return fail(s,pc?pc:0x306200,GH_PLAYER_FRAME_CALLEE);sh(p+0x5f2,s->heat_ready?1:0);if(!s->heat_ready)s->heat_stage=6;else{unsigned mode=b->save.bytes&&b->save.size>0xae?b->save.bytes[0xae]:0;int special=mode==1||mode==3||mode==5||mode==7;s->pending_effect=(gh_player_frame_effect_request){b->current_player,special?0x73:0x25,0,0,3,-1,0};s->heat_stage=5;}}
 if(s->heat_stage==5){if(!s->pending_effect.actor)return fail(s,0x2db6b0,GH_PLAYER_FRAME_UNSUPPORTED);if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);gh_player_frame_status e=b->effect_create(b->effect_context,&s->pending_effect,&pc);if(e)return fail(s,pc?pc:0x306528,e);s->heat_stage=6;}
 if(s->heat_stage==6){put(p+0x5dc,0x3f800000);put(p+0x5a8,0x3f800000);put(p+0x444,(half(p+0x434)&4)?0xbf800000:0x3f800000);s->heat_stage=7;}return GH_PLAYER_FRAME_OK;
}

static unsigned damage_rank_001fa010(int points,const int32_t thresholds[5])
{
 unsigned index=0;
 while(index<5&&points>=thresholds[index])++index;
 return index<3?index+1:5;
}

static int damage_rank_thresholds(const gh_player_frame_bindings *b,int32_t thresholds[5])
{
 for(unsigned i=0;i<5;++i){
  uint32_t raw;
  if(!elf_word(b,0x3bf160+4*i,&raw))return 0;
  memcpy(thresholds+i,&raw,4);
 }
 return 1;
}

gh_player_frame_status gh_core_save_game_level_001fa010(gh_core_save_view save,
    const void *elf,size_t elf_bytes,unsigned *level)
{
 if(!level)return GH_PLAYER_FRAME_ARGUMENT;
 *level=0;
 if(!save.bytes)return GH_PLAYER_FRAME_OK;
 const gh_player_frame_bindings asset={.elf=elf,.elf_bytes=elf_bytes};
 int32_t thresholds[5];
 if(save.size<0x1e||!damage_rank_thresholds(&asset,thresholds))return GH_PLAYER_FRAME_ARGUMENT;
 *level=damage_rank_001fa010((int16_t)half(save.bytes+0x1c),thresholds);
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status damage_hp_0012c0f8(gh_game_player_frame *s,int32_t power)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes,*heat=b->init->heat;
 const gh_core_save_view save=b->save;
 unsigned rank;
 if((save.bytes&&save.size<0x20)||gh_core_save_game_level_001fa010(save,b->elf,b->elf_bytes,&rank))
  return fail(s,0x1fa010,GH_PLAYER_FRAME_ARGUMENT);
 const unsigned difficulty=save.bytes?save.bytes[0x1f]:1;
 const int easy=save.bytes&&!difficulty&&!(w(save.bytes+0x14)&0x4000000u);
 const uint16_t continues=(uint16_t)b->init->continue_count;
 const int16_t old_hp=(int16_t)half(p+0x54a);
 fenv_t env;
 if(feholdexcept(&env))return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
 if(fesetround(FE_TOWARDZERO)){
  (void)fesetenv(&env);
  return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
 }
 const float factor=rank==5?1.2f:rank>=3?1.0f:rank==2?.8f:.6f;
 volatile float scale=factor*(easy?.5f:.75f);
 if(difficulty!=2&&continues>1)scale=scale*(continues==2?.9f:continues==3?.8f:.7f);
 volatile float input=(float)power;
 volatile float product=input*scale;
 volatile float rounded=product+.5f;
 if(!isfinite(rounded)||rounded<-2147483648.0f||rounded>=2147483648.0f){
  (void)fesetenv(&env);
  return fail(s,0x12c26c,GH_PLAYER_FRAME_NUMERIC);
 }
 int32_t damage=(int32_t)rounded;
 if(damage>32000)damage=32000;
 if(power>0&&damage<1)damage=1;
 uint16_t hp=(uint16_t)((uint32_t)(uint16_t)old_hp-(uint32_t)damage);
 if(!hp||hp>=0x8000)hp=old_hp>10?1:0;
 float next=0,next_peak=0;
 uint32_t heat_rank_next=0;
 const int add_heat=damage>0&&!heat[0x10];
 if(add_heat){
  const int16_t maximum_hp=(int16_t)half(p+0x548);
  const float maximum=number(w(heat)),current=number(w(heat+4)),peak=number(w(heat+8));
  if(!save.bytes||maximum_hp<=0||!isfinite(maximum)||maximum<=0||
     !isfinite(current)||!isfinite(peak)){
   (void)fesetenv(&env);
   return fail(s,0x2a9978,GH_PLAYER_FRAME_UNSUPPORTED);
  }
  volatile float inverse=1.0f/(float)maximum_hp;
  volatile float fraction=(float)damage*inverse;
  volatile float amount=fraction*10.0f;
  if(amount>10.0f)amount=10.0f;
  if(easy)amount=amount*1.25f;
  if(b->work->room==0x801)amount=amount*1.25f;
  volatile float sum=current+amount;
  next=maximum<sum?maximum:sum;
  volatile float added=next-current;
  volatile float peak_sum=peak+added;
  next_peak=maximum<peak_sum?maximum:peak_sum;
  if(!heat_rank(heat,next,&heat_rank_next)||!isfinite(next_peak)){
   (void)fesetenv(&env);
   return fail(s,0x2a9b50,GH_PLAYER_FRAME_NUMERIC);
  }
 }
 if(fesetenv(&env))return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
 sh(p+0x54a,hp);
 if(add_heat){
  sf(heat+4,next);
  sf(heat+8,next_peak);
  put(heat+0x14,heat_rank_next);
 }
#ifdef GH_NATIVE_STARTUP_QA
 if(b->work&&b->work->room==0x100){
  const gh_title_player_view *source=NULL;
  const gh_hitarea_object *body=b->take_object;
  const uint8_t *take=body&&body->bytes&&body->size>=0x64?body->bytes:NULL;
  const gh_hitarea_status source_status=take?gh_hitarea_object_last_hit_actor(body,&source):GH_HITAREA_ARGUMENT;
  const uint8_t *from=!source_status&&source&&source->bytes&&source->size>=0x300?source->bytes:NULL;
  fprintf(stderr,"QA_R100_PLAYER_HP {\"work_clock\":%u,\"entry\":%u,\"damage_stage\":%u,"
    "\"hp_before\":%d,\"hp_after\":%u,\"selected_power\":%d,\"damage\":%d,\"give\":%u,"
    "\"rank\":%u,\"state\":%u,\"take_give\":%u,\"take_power\":%u,\"take_flags\":%u,"
    "\"rng_index\":%u,\"rng_block\":%u,\"source_status\":%u,\"source_kind\":%u,"
    "\"source_dependency\":%u,\"source_stamp\":%u,\"source_state\":%u,\"source_sequence\":%u}\n",
    w((const uint8_t *)b->work+0x210),s->state_entry,s->damage_stage,old_hp,hp,power,damage,
    s->pending_damage_kind,rank,w(p+0x2f4),take?half(take+0x46):0,take?w(take+0x4c):0,
    take?w(take+0x60):0,b->init->random.index,b->init->random.words[0],source_status,
    from?half(from+0x2fe):0,from&&source->size>=0x568?w(from+0x564):0,
    from&&source->size>=0x642?half(from+0x640):0,
    from?w(from+0x2f4):0,from&&source->size>=0x3ae?half(from+0x3ac):0);
 }
#endif
 return GH_PLAYER_FRAME_OK;
}

/* 109A64 deducts 160 for kind 37 and 320 for kind 3E. Both calls occur in R100. */
static gh_player_frame_status damage_score_001fa280(gh_game_player_frame *s,int penalty)
{
 const gh_player_frame_bindings *b=&s->b;
 gh_core_save_view save=b->save;
 if(!save.bytes)return GH_PLAYER_FRAME_OK;
 if(save.size<0x20)return fail(s,0x1fa280,GH_PLAYER_FRAME_ARGUMENT);
 if((w((const uint8_t *)b->work+0x5e4)&0x400000u)||save.bytes[0x1f]==2)
  return GH_PLAYER_FRAME_OK;
 if(w(save.bytes+0x14)&0x4000000u)return fail(s,0x1fa2ec,GH_PLAYER_FRAME_UNSUPPORTED);
 int32_t thresholds[5];
 if(!damage_rank_thresholds(b,thresholds))return fail(s,0x1fa010,GH_PLAYER_FRAME_ARGUMENT);
 const int maximum=thresholds[save.bytes[0x1f]?4:1];
 if(maximum<1||maximum>INT16_MAX)return fail(s,0x1fa4bc,GH_PLAYER_FRAME_UNSUPPORTED);
 const int old=(int16_t)half(save.bytes+0x1c);
 const unsigned old_rank=damage_rank_001fa010(old,thresholds);
 int change=-penalty;
 if(change>0){
  static const float gain[]={1.5f,1.2f,1.0f,0.7f,0.5f};
  fenv_t env;
  if(feholdexcept(&env))return fail(s,0x1fa3fc,GH_PLAYER_FRAME_NUMERIC);
  if(fesetround(FE_TOWARDZERO)){
   (void)fesetenv(&env);
   return fail(s,0x1fa3fc,GH_PLAYER_FRAME_NUMERIC);
  }
  volatile float multiplier=gain[old_rank-1];
  if((uint16_t)b->init->continue_count>1)multiplier=multiplier*0.8f;
  volatile float scaled=multiplier*(float)change;
  if(fesetenv(&env))return fail(s,0x1fa3fc,GH_PLAYER_FRAME_NUMERIC);
  change=(int)scaled;
 }
 int points=(int16_t)(uint16_t)(old+change);
 if(points<0)points=0;
 if(points>=maximum)points=maximum-1;
 unsigned rank=damage_rank_001fa010(points,thresholds);
 if(rank+1<old_rank)rank=old_rank-1;
 if(rank==4)rank=3;
 if(rank>old_rank)save.bytes[0x1e]=1;
 if(rank<old_rank&&save.bytes[0x1e]){
  --save.bytes[0x1e];
  points=(int16_t)thresholds[rank-1];
 }
 sh(save.bytes+0x1c,(uint16_t)points);
 return GH_PLAYER_FRAME_OK;
}

#include "game_player_r700_projectile_sound.inc"
#include "game_player_r204_3b7_take.inc"
#include "game_player_r301_368_combo_sound.inc"
/* The Give owner supplies the raw motion rows. PL00 consumes 260B30's
 * committed attack power including both bonuses and work multipliers.
 * An identical cue alone cannot establish who hit the player. */
static int registered_weapon_take(const gh_game_player_frame *s, const gh_title_player_view *source,
                                  const uint8_t *take, uint32_t residual)
{
  const gh_player_frame_bindings *b = &s->b;
  const unsigned kind = s->pending_damage_kind, cue = half(take + 0x44);
  if ((kind != 0x3a && kind != 0x3b) || w(take + 0x40) || w(take + 0x60) != 3 ||
      half(take + 0x46) != kind || residual || s->pending_damage <= 0 ||
      w(take + 0x4c) != (uint32_t)s->pending_damage || source->size < 0x1896 ||
      half(source->bytes + 0x2fe) != 0x202)
    return 0;
  const gh_actor_model *model = gh_enemy_ems_weapon_take_model(b->enemies, source, kind, cue);
  gh_title_player_view *receiver = NULL;
  return model && model->work == b->work && model->enemy_entry->b.init == b->init &&
         b->take_object->state == b->init && !gh_hitarea_object_actor(b->take_object, &receiver) &&
         receiver == &b->player->view;
}

/* 109A80 is synchronous. Capture the committed hit while the source,
 * receiver and attached weapon are live. The voice need not keep the
 * attacker's animation alive for the duration of the sample. */
static const gh_game_player_frame *weapon_sound_frame(const gh_actor_model *model,
    const gh_motion_sound_request *q,unsigned stage)
{
  const gh_game_player_frame *s = r700_projectile_sound_frame;
  if (!s || !s->bound || !model || q != &s->damage_sound_request || s->damage_stage != stage)
    return NULL;
  const gh_player_frame_bindings *b = &s->b;
  if (!b->player || !b->init || !b->work || !b->enemies || model != b->model || model->work != b->work ||
      model->native_identity != model || !model->bound || !model->parts_ready || !model->root.bytes ||
      model->root.bytes != b->player->view.bytes || model->root.size < 0x1610 || !b->take_binding_known ||
      !b->take_object || b->take_object->fallback || b->take_object->state != b->init ||
      b->take_object->size < 0x64 || b->take_object->group != 2 || q->model != model ||
      q->actor != &b->player->view || q->bank || q->other_actor || q->part || q->argument7 ||
      q->argument8 || q->sequence_owner || q->sequence_surface || q->sequence_record_index)
    return NULL;
  return s;
}

/* 109B18 already queried the live blade before entering stage 15.
 * A suspended second sound must not re-run that query or spend power. */
int gh_player_blade_followup_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_game_player_frame *s = weapon_sound_frame(model, q, 15);
  return s && q->program == 0x137 && (s->pending_damage_kind == 0x3a || s->pending_damage_kind == 0x3b);
}

int gh_player_held_hit_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_game_player_frame *s = weapon_sound_frame(model, q, 6);
  if (!s)
    return 0;
  const gh_player_frame_bindings *b = &s->b;
  const uint8_t *t = b->take_object->bytes;
  const gh_title_player_view *source = NULL;
  return t && half(t + 0x44) == (uint16_t)q->program &&
         !gh_hitarea_object_last_hit_actor(b->take_object, &source) && source && source->bytes &&
         registered_weapon_take(s, source, t, w(model->root.bytes + 0x160c));
}

static gh_player_frame_status hurt_sound_with_bank(gh_game_player_frame *s,int16_t program,
 int16_t bank,const gh_title_player_view *bank_actor)
{
 const gh_player_frame_bindings *b=&s->b;
 if(!b->damage_sound||!b->model)return fail(s,0x2cba48,GH_PLAYER_FRAME_UNSUPPORTED);
 s->damage_sound_request=(gh_motion_sound_request){.model=b->model,.actor=&b->player->view,
    .bank=bank,.program=program,.other_actor=bank_actor};
 uint32_t handle=0,pc=0;
 const gh_game_player_frame *previous_projectile_sound=r700_projectile_sound_frame;
 r700_projectile_sound_frame=s;
 gh_actor_motion_status status=b->damage_sound(b->damage_sound_context,&s->damage_sound_request,&handle,&pc);
 r700_projectile_sound_frame=previous_projectile_sound;
 return !status?GH_PLAYER_FRAME_OK:fail(s,pc?pc:0x2cba48,
     status==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
}

static gh_player_frame_status hurt_sound(gh_game_player_frame *s,int16_t program)
{
 return hurt_sound_with_bank(s,program,0,NULL);
}

static gh_player_frame_status hurt_vibration_0012c348(gh_game_player_frame *s,unsigned duration_frames)
{
 const gh_player_frame_bindings *b=&s->b;
 const uint8_t *work=(const uint8_t *)b->work;
 if(w(work+0x58c)&0x08000000u)return GH_PLAYER_FRAME_OK;
 if(!b->damage_vibration_rows)return fail(s,0x31bb08,GH_PLAYER_FRAME_UNSUPPORTED);
 const uint32_t duration=(duration_frames<<16)<<(w(work+0x564)&31u);
 for(unsigned i=0;i<32;++i){
  uint8_t *row=b->damage_vibration_rows[i];
  if(row[0])continue;
  memcpy(row,(const uint8_t[4]){3,255,0,0},4);
  sh(row+4,(uint16_t)(duration+1));
  sh(row+6,(uint16_t)(duration>>16));
  memset(row+10,0,4);
  break;
 }
 return GH_PLAYER_FRAME_OK;
}

/* Neutral animation-gated caller. Original mode 1 returns zero at 1242EC
 * when there is no enabled input, preserving the current animation owner. */
/* Consume the live +6A0 borrow once, including a suspended damage
 * handler which later calls 12B928 again after the parent dispatch. */
static gh_player_frame_status drop_carried_prop_0012b928(gh_game_player_frame *s)
{
 gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 if(!b->auxiliary_bindings_known)return fail(s,0x12b928,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!b->aux_6a0)return w(p+0x6a0)?fail(s,0x12b928,GH_PLAYER_FRAME_UNSUPPORTED):GH_PLAYER_FRAME_OK;
 if(!b->drop_prop)return fail(s,0x12b928,GH_PLAYER_FRAME_UNSUPPORTED);
 uint32_t pc=0;
 gh_player_frame_status status=b->drop_prop(b->motion_context,b,&pc);
 if(status)return fail(s,pc?pc:0x12b928,status);
 b->aux_6a0=NULL;
 put(p+0x6a0,0);
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status hurt_input_00123938(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 const uint8_t *work=(const uint8_t *)b->work;
 const unsigned animation=half(p+0x3ac);
 const uint32_t flags=w(p+0x15f4);
 if(flags&0x10u){
  int expired;
  uint32_t frontier=0;
  const gh_player_frame_status status=gh_game_player_input_heat_00123938(b,1,&expired,&frontier);
  if(status)return fail(s,frontier,status);
  if(expired){
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
 }
 /* Original123A74 queries R700's real type12 area before the global
  * inhibit and action inputs. 116A54..70 selects003700 only on a
  * containing enabled area with Heat clear; its center/scalar are retained. */
 if ((animation & 0x40u) && b->work->room == 0x700) {
   int found = 0;
   uint32_t pc = 0;
   const gh_player_frame_status status = gh_game_player_r700_area_input_001169d8(b, &found, &pc);
   if (status)
     return fail(s, pc ? pc : 0x1169d8, status);
   if (found) {
     put(p + 0x2f4, 0x3700u);
     s->input_result = 1;
     return GH_PLAYER_FRAME_OK;
   }
 }
 /* Original123A9C/123AA8 branches directly to1244E4 while the
  * global door/input inhibit is set. It skips the active-input and
  * auxiliary/dodge reads; a non-idle state executes12BFB8 then clears. */
 if ((animation & 0x40u) && (w(work + 0x5d8) & 0x02000000u)) {
   if (w(p + 0x2f4)) {
     uint32_t pc = 0;
     const gh_player_frame_status status = gh_game_player_input_cleanup_0012bfb8(b, &pc);
     if (status)
       return fail(s, pc ? pc : 0x12bfb8, status);
     put(p + 0x2f4, 0);
     s->input_result = 1;
   } else
     s->input_result = 0;
   return GH_PLAYER_FRAME_OK;
 }
 if(animation&0x10u){
  if(!b->idle_input||!b->idle_input_bindings||
     (!(animation&0x40u)&&(w(work+0x5d8)&0x02000000u)))
   return fail(s,0x123acc,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_bindings *source=&b->idle_input_bindings->frame;
  if(source->player!=b->player||source->init!=b->init||source->work!=b->work||
     source->current_player!=b->current_player)return fail(s,0x123acc,GH_PLAYER_FRAME_ARGUMENT);
  if(!s->input_started){
   gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123acc,status);
   s->input_started=1;
  }
  if(s->input_started==1){
   gh_player_frame_status status=gh_game_player_reaction_input_active_00123acc(
    b->idle_input,b->idle_input_bindings,&s->input_result);
   if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123acc,status);
   s->input_started=2;
  }
  /* 1240CC and 124278 also return directly on a repeated action.
   * A zero from 124518 must not run the movement tail a second time. */
  if(s->input_result||(w(work+8)&5u))return GH_PLAYER_FRAME_OK;
 }
 if(animation&0x40u){
  if((w(work+0x5d8)&0x02000000u)||
     !b->auxiliary_bindings_known||b->aux_6a0||w(p+0x6a0))
   return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  /* 1240F8 tests 6A0 before the buffered evade; 698 is not read on this path. */
  if(gh_game_player_buffered_evade_00124110(p)){
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
  if(b->aux_698||w(p+0x698))
   return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(p[0x61e]){
   /* 1240DC admits the original directional dodge during SEQ bit 40. */
   put(p+0x15f4,w(p+0x15f4)|0x400u);
   if(!b->camera||!b->camera->constructed||!b->camera->identity)
    return fail(s,0x138f88,GH_PLAYER_FRAME_UNSUPPORTED);
   if(((uint32_t)b->camera->identity->mode&1u)&&w(b->camera->fields+0x520))
    return GH_PLAYER_FRAME_OK;
   uint32_t pc=0;
   const gh_player_frame_status status=gh_game_player_directional_dodge_00124154(&b->player->view,&pc);
   if(status)return fail(s,pc?pc:0x124154,status);
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
  put(p+0x15f4,flags|0x500u);
 }
 if(animation&0x20u){
  put(p+0x15f4,w(p+0x15f4)|0x400u);
  if(flags&0x20u){
   if(!b->auxiliary_bindings_known||b->aux_698||b->aux_6a0||w(p+0x698)||w(p+0x6a0))
    return fail(s,0x1242f8,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!b->idle_input_bindings||!b->idle_input_bindings->targets.player||
      b->idle_input_bindings->targets.player->bytes!=p)
    return fail(s,0x12a610,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_target_bindings *targets=&b->idle_input_bindings->targets;
   gh_player_target found={0};
   uint32_t pc=0;
   gh_player_target_status status=gh_player_pickup_target_0012a610(targets,&found,&pc);
   if(status)return fail(s,pc?pc:0x12a610,GH_PLAYER_FRAME_UNSUPPORTED);
   if(found.handle){
    const gh_player_frame_status pickup=gh_game_player_pickup_prompt_002dbd40(b->idle_input_bindings,&found,&pc);
    if(pickup)return fail(s,pc?pc:0x2dbd40,pickup);
   }
   put(p+0x69c,0);
   status=gh_player_interact_target_0012b328(targets,&found,&pc);
   if(status)return fail(s,pc?pc:0x12b328,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status prompt=gh_game_player_interact_prompt_002dc108(b->idle_input_bindings,&found,&pc);
   if(prompt)return fail(s,pc?pc:0x2dc108,prompt);
   put(p+0x6a4,0);
   {const gh_player_frame_status area=gh_game_player_area13_input_0012c758(b,&pc);if(area)return fail(s,pc?pc:0x12c758,area);}
  }
  if(p[0x61f]){
   /* Original 124378 dispatches movement directly after the hurt
    * animation interval opens. The held direction uses current stick bits. */
   const float angle=number(w(p+0x608)),magnitude=number(w(p+0x60c));
   if(!isfinite(angle)||!isfinite(magnitude))
    return fail(s,0x1243ac,GH_PLAYER_FRAME_NUMERIC);
   const unsigned next=angle<number(0x3f9c61aa)?(magnitude>=10000.0f?2u:1u):
       angle>2.0943952f?3u:0u;
   if(p[0x2f4]||p[0x2f5]!=next){
    uint32_t pc=0;
    const gh_player_frame_status status=gh_game_player_input_cleanup_0012bfb8(b,&pc);
    if(status)return fail(s,pc?pc:0x12bfb8,status);
    p[0x2f4]=0;
    p[0x2f5]=(uint8_t)next;
    p[0x2f6]=0;
    p[0x2f7]=(uint8_t)(next==2&&(w(p+0x15f4)&0x4000u));
   }
  }
 }
 return GH_PLAYER_FRAME_OK;
}


/* 11A8F8 selects one of three authored short reactions, then plays CORE CE. */
static gh_player_frame_status hurt_small_0011a8f8(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 enum { INIT=1, VOICE, VIBRATE, CAMERA, CAMERA_PENDING, RELEASE, STEP,
        ENDED_INPUT, ROTATE, TRANSLATE, INPUT };
 if(!s->hurt_phase){
  if(!p[0x2f6]){
   static const unsigned rows[]={0x140,0x4dc,0x4e4};
   if(!b->model||!b->resource||b->resource_bytes<0x4ec||!b->initialize_motion)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   uint32_t draw;
   if(gh_game_mt_next_0030f348(&b->init->random,&draw))
    return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
   const unsigned row=rows[draw%3u];
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .blend_frames=1,.release_previous_sequence=1,.rate=b->rate};
   s->hurt_phase=INIT;
  }else s->hurt_phase=p[0x2f6]==1?STEP:INPUT;
 }
 if(s->hurt_phase==INIT){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=VOICE;
 }
 if(s->hurt_phase==VOICE){
  gh_player_frame_status status=hurt_sound(s,0xce);
  if(status)return status;
  s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE){
  gh_player_frame_status status=hurt_vibration_0012c348(s,0);
  if(status)return status;
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(w(p+0x15f4)&2u){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x15f4,w(p+0x15f4)&~2u);
   s->hurt_phase=CAMERA_PENDING;
  }else s->hurt_phase=RELEASE;
 }
 if(s->hurt_phase==CAMERA_PENDING){
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  s->hurt_phase=RELEASE;
 }
 if(s->hurt_phase==RELEASE){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  ++p[0x2f6];
  s->hurt_phase=STEP;
 }
 if(s->hurt_phase==STEP){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  int ended;
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ended?ENDED_INPUT:ROTATE;
 }
 if(s->hurt_phase==ENDED_INPUT){
  gh_player_frame_status status=hurt_input_00123938(s);
  if(status||s->input_result)return status;
  memset(p+0x2f4,0,4);
  s->input_started=0;
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=INPUT;
 }
 if(number(w(p+0x54c))<=1)sh(p+0x3ac,half(p+0x3ac)|0x40u);
 return hurt_input_00123938(s);
}

/* Life 8 uses two PL00 clips. The end of takeoff selects phase 2.
 * The destination is applied on the next update before landing starts. */
static gh_player_frame_status step_up_001156d8(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *player=&b->player->view;
 uint8_t *p=player->bytes;
 uint32_t pc=0;
 enum { BEGIN, INIT, CAMERA, SOLID, ADVANCE, RELEASE, ROTATE, TRANSLATE, DONE };
 if(s->step_up_phase==BEGIN){
  if(player->size<0x1658||!player->alias_f0||p[0x2f6]>3||p[0x2f7]||
     !b->model||!b->resource||b->resource_bytes<0x4dc||!b->initialize_motion||!b->advance_motion||!b->rate)
   return fail(s,0x1156d8,GH_PLAYER_FRAME_UNSUPPORTED);
  put(p+0x54c,0x40a00000);
  if(!(p[0x2f6]&1)){
   const unsigned row=p[0x2f6]?0x4d4:0x4c4;
   if(!isfinite(number(w(p+0x670))))return fail(s,0x11574c,GH_PLAYER_FRAME_NUMERIC);
   if(!p[0x2f6]){
    put(p+0x5e0,0);
    memset(p+0x1644,0,20);
    p[0x648]=0;put(p+0x640,0);
   }else{
    for(unsigned i=0;i<3;++i)
     if(!isfinite(number(w(p+0x660+i*4))))return fail(s,0x1157f0,GH_PLAYER_FRAME_NUMERIC);
    memmove(player->alias_f0,p+0x660,12);
    memmove(p+0x490,player->alias_f0,12);
   }
   put(p+0x104,w(p+0x670));
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .release_previous_sequence=1,.rate=b->rate};
   s->step_up_phase=INIT;
  }else s->step_up_phase=CAMERA;
 }
 if(s->step_up_phase==INIT){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  ++p[0x2f6];s->step_up_phase=CAMERA;
 }
 if(s->step_up_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|(p[0x2f6]==1?0x82u:2u));
  s->step_up_phase=p[0x2f6]==1?SOLID:ADVANCE;
 }
 if(s->step_up_phase==SOLID){
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,player,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  s->step_up_phase=ADVANCE;
 }
 if(s->step_up_phase==ADVANCE){
  int ended=0;
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->step_up_phase=ROTATE;
  if(ended){
   if(p[0x2f6]==1)p[0x2f6]=2;
   else{put(p+0x15f4,w(p+0x15f4)&~2u);s->step_up_phase=RELEASE;}
  }
 }
 if(s->step_up_phase==RELEASE){
  if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  put(p+0x2f4,0);s->step_up_phase=ROTATE;
 }
 if(s->step_up_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(player,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->step_up_phase=TRANSLATE;
 }
 if(s->step_up_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(player,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->step_up_phase=DONE;
 }
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status hurt_reaction_0011aaa0(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 if(!s->hurt_phase){
  if(p[0x2f6]>1||p[0x2f7])return fail(s,0x11aaa0,GH_PLAYER_FRAME_UNSUPPORTED);
  if(p[0x2f6])s->hurt_phase=7;
  else{
   static const unsigned rows[]={0x148,0x150,0x4ec,0x4f4};
   if(!b->model||!b->resource||b->resource_bytes<0x4fc||!b->initialize_motion)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   uint32_t draw;
   if(gh_game_mt_next_0030f348(&b->init->random,&draw))
    return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
   const unsigned row=rows[draw&3u];
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .blend_frames=1,.release_previous_sequence=1,.rate=b->rate};
   s->hurt_phase=1;
  }
 }
 if(s->hurt_phase==1){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=2;
 }
 if(s->hurt_phase==2){
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&b->init->random,&draw))
   return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_sound_program=(draw&1u)?0xcf:0xd0;
  s->hurt_phase=3;
 }
 if(s->hurt_phase==3){
  gh_player_frame_status status=hurt_sound(s,s->hurt_sound_program);
  if(status)return status;
  s->hurt_phase=4;
 }
 if(s->hurt_phase==4){
  gh_player_frame_status status=hurt_vibration_0012c348(s,6);
  if(status)return status;
  s->hurt_phase=5;
 }
 if(s->hurt_phase==5){
  if(w(p+0x15f4)&2u)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  if(b->aux_698||w(p+0x698))return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  p[0x2f6]=1;
  s->hurt_phase=7;
 }
 if(s->hurt_phase==7){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  int ended;
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(ended)memset(p+0x2f4,0,4);
  s->hurt_phase=8;
 }
 if(s->hurt_phase==8){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=9;
 }
 if(s->hurt_phase==9){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(number(w(p+0x54c))<=1)sh(p+0x3ac,half(p+0x3ac)|0x40u);
  s->hurt_phase=10;
 }
 return hurt_input_00123938(s);
}

/* Original PL00 01/02 reaction after a zero-power deflection. Room-independent. */
static gh_player_frame_status hurt_deflect_0011ac80(gh_game_player_frame *s)
{
 enum { SOUND=1, MOTION, CAMERA, VIBRATE, RELEASE, SAMPLE, ROTATE, TRANSLATE, INPUT };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!s->hurt_phase){
  if(p[0x2f7]||p[0x2f6]>1)
   return fail(s,0x11ac80,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=p[0x2f6]?SAMPLE:SOUND;
 }
 if(s->hurt_phase==SOUND){
  gh_player_frame_status status=hurt_sound(s,0xcf);
  if(status)return status;
  put(p+0x54c,0x41200000u);
  s->hurt_phase=MOTION;
 }
 if(s->hurt_phase==MOTION){
  if(!b->initialize_motion||!b->model||!b->resource||b->resource_bytes<0x880||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+0x878),.sequence_candidate_offset=w(b->resource+0x87c),
   .blend_frames=1,.release_previous_sequence=1};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  put(p+0x15f4,w(p+0x15f4)&~2u);
  s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE){
  gh_player_frame_status status=hurt_vibration_0012c348(s,0);
  if(status)return status;
  s->hurt_phase=RELEASE;
 }
 if(s->hurt_phase==RELEASE){
  gh_game_mt random=b->init->random;
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&random,&draw))
   return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
  if(draw&1u){
   if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
    return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
   {
    const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
    if(drop)return drop;
   }
  }
  b->init->random=random;
  p[0x2f6]=1;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=INPUT;
 }
 return hurt_input_00123938(s);
}

/* 11ADD8 and 122E90 dispatch through separate tables. Both select
 * the same PL00 rows. Only zero and out-of-range variants draw. */
static gh_player_frame_status select_fall_row(gh_game_player_frame *s,int lethal,unsigned *row)
{
 const gh_player_frame_bindings *b=&s->b;
 static const uint16_t fixed[]={0x158,0x4fc,0x514,0x164,0x504,0x50c};
 static const uint16_t random_rows[]={0x158,0x4fc,0x164,0x504,0x50c};
 const unsigned variant=b->player->view.bytes[0x2f7];
 if(!b->model||!b->resource||!b->initialize_motion)
  return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
 if(variant>=1&&variant<=sizeof(fixed)/sizeof(fixed[0])){
  uint32_t target;
  const uint32_t expected=(lethal?0x122ff0u:0x11aeecu)+16u*(variant-1);
  if(!elf_word(b,(lethal?0x41c790u:0x41c5b0u)+4u*variant,&target)||target!=expected)
   return fail(s,expected,GH_PLAYER_FRAME_UNSUPPORTED);
  *row=fixed[variant-1];
  if(b->resource_bytes<*row+8u)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
 }else{
  uint32_t draw;
  if(b->resource_bytes<0x514)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  if(gh_game_mt_next_0030f348(&b->init->random,&draw))
   return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
  *row=random_rows[draw%5u];
 }
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status hurt_fall_0011add8(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 const uint8_t *work=(const uint8_t *)b->work;
 uint32_t pc=0;
 if(!s->hurt_phase){
  put(p+0x54c,0x41700000);
  if(p[0x2f6]>1)return fail(s,0x11add8,GH_PLAYER_FRAME_UNSUPPORTED);
  if(p[0x2f6])s->hurt_phase=8;
  else{
   unsigned row;
   gh_player_frame_status chosen=select_fall_row(s,0,&row);
   if(chosen)return chosen;
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .blend_frames=2,.release_previous_sequence=1,.rate=b->rate};
   s->hurt_phase=1;
  }
 }
 if(s->hurt_phase==1){
  gh_player_frame_status status=hurt_sound(s,0xd7);
  if(status)return status;
  s->hurt_phase=2;
 }
 if(s->hurt_phase==2){
  gh_player_frame_status status=hurt_sound(s,0x123);
  if(status)return status;
  s->hurt_phase=3;
 }
 if(s->hurt_phase==3){
  if(w(p+0x15f4)&2u){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x15f4,w(p+0x15f4)&~2u);
   s->hurt_phase=4;
  }else s->hurt_phase=5;
 }
 if(s->hurt_phase==4){
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  s->hurt_phase=5;
 }
 if(s->hurt_phase==5){
  gh_player_frame_status status=hurt_vibration_0012c348(s,10);
  if(status)return status;
  s->hurt_phase=6;
 }
 if(s->hurt_phase==6){
  if(!b->take_binding_known)return fail(s,0x11af9c,GH_PLAYER_FRAME_UNSUPPORTED);
  if(b->take_object){
   gh_title_player_view *actor=NULL;
   if(gh_hitarea_object_actor(b->take_object,&actor)||!actor||actor->bytes!=p||
      b->take_object->size<0x20)return fail(s,0x11af9c,GH_PLAYER_FRAME_ARGUMENT);
   const uint8_t *hit=b->take_object->bytes;
   float angle;
   if(gh_game_angle_001f8180(number(w(hit+0x10)),number(w(hit+0x18)),&angle,b->numeric_policy,&pc))
    return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);
   volatile float turn=angle+number(0x40490fdb);
   if(gh_id_angle_reference_001f7d48(turn,&angle))
    return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   sf(p+0x104,angle);
  }
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=7;
 }
 if(s->hurt_phase==7){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,0);put(p+0x15b4,0);p[0x2f6]=1;
  s->hurt_phase=8;
 }
 if(s->hurt_phase==8){
  uint32_t buffered=w(p+0x15b4);
  if(buffered)--buffered;
  if(w(work+8)&0xf0u)buffered=10;
  put(p+0x15b4,buffered);
  s->hurt_phase=9;
 }
 if(s->hurt_phase==9){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended){
   p[0x2f4]=1;p[0x2f5]=4;p[0x2f6]=0;p[0x2f7]=(uint8_t)((int32_t)w(p+0x15b4)>0);
   s->hurt_phase=13;
  }else s->hurt_phase=10;
 }
 if(s->hurt_phase==10){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=11;
 }
 if(s->hurt_phase==11){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=12;
 }
 if(s->hurt_phase==12){
  if(half(p+0x3ac)&0x20u){
   put(p+0x15b0,1);
   if(p[0x61e]||(w(work+8)&0xf0u)){
    put(p+0x54c,0x40a00000);
    p[0x2f4]=0;p[0x2f5]=6;p[0x2f6]=0;p[0x2f7]=1;
   }
  }else if(w(p+0x15b0)){
   const int32_t residual=(int32_t)w(p+0x160c);
   /* 0011ADD8 forwards the signed retained power at160C directly to12C0F8.
    * This is the player's latched fall settlement; the original source may
    * already be gone. Keep failed host calls retryable before clearing it. */
   gh_player_frame_status status=damage_hp_0012c0f8(s,residual);
   if(status)return status;
   if((int16_t)half(p+0x54a)<1)sh(p+0x54a,1);
   put(p+0x15b0,0);put(p+0x160c,0);
  }
  s->hurt_phase=13;
 }
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status hurt_stagger_0011b5f8(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 const uint32_t buttons=w((const uint8_t *)b->work+8);
 if(!s->hurt_phase){
  const unsigned phase=p[0x2f6];
  if(phase>3)return GH_PLAYER_FRAME_OK;
  if(phase==1||phase==3)s->hurt_phase=9;
  else{
   if(!b->initialize_motion||!b->model||!b->resource||!b->rate||
      b->resource_bytes<(phase==2?0x4a4u:0x158u))
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   unsigned row=0x49c;
   if(!phase){
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&b->init->random,&draw))
     return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
    row=(draw&1)?0x148:0x150;
    s->hurt_sound_program=(draw&1)?0xcf:0xd0;
   }
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .blend_frames=phase==2?10:1,.rate=b->rate};
   s->hurt_phase=phase==2?8:1;
  }
 }
 if(s->hurt_phase==1){
  gh_player_frame_status status=hurt_sound(s,(int16_t)s->hurt_sound_program);
  if(status)return status;
  s->hurt_phase=2;
 }
 if(s->hurt_phase==2){
  if(w(p+0x15f4)&2u){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x15f4,w(p+0x15f4)&~2u);
   s->hurt_phase=3;
  }else s->hurt_phase=4;
 }
 if(s->hurt_phase==3){
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  s->hurt_phase=4;
 }
 if(s->hurt_phase==4||s->hurt_phase==8){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  if(s->hurt_phase==8){
   p[0x2f6]=3;
   s->hurt_phase=9;
  }else s->hurt_phase=5;
 }
 if(s->hurt_phase==5){
  gh_player_frame_status status=hurt_sound(s,0x8c);
  if(status)return status;
  s->hurt_phase=6;
 }
 if(s->hurt_phase==6){
  gh_player_frame_status status=hurt_vibration_0012c348(s,4);
  if(status)return status;
  s->hurt_phase=7;
 }
 if(s->hurt_phase==7){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  sh(p+0x568,15);
  put(p+0x15b0,150);
  p[0x2f6]=1;
  s->hurt_phase=9;
 }
 if(s->hurt_phase==9){
  if(!b->idle_input_bindings||!b->idle_input_bindings->action_buttons)
   return fail(s,0x2db770,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_action_set_request prompt={.priority=11,.life=19,.unknown20=16};
  unsigned index;
  int emitted;
  if(gh_action_button_set_001f7858(b->idle_input_bindings->action_buttons,&prompt,&emitted,&index,&pc))
   return fail(s,pc?pc:0x1f7858,GH_PLAYER_FRAME_CALLEE);
  if(p[0x2f6]==1){
   if(buttons&0xf0u)put(p+0x15b0,w(p+0x15b0)-5);
   if(buttons&0xf00000u)put(p+0x15b0,w(p+0x15b0)-20);
  }
  s->hurt_phase=10;
 }
 if(s->hurt_phase==10){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(p[0x2f6]==1){
   const uint16_t timer=half(p+0x568);
   if(s->motion_ended||!timer)p[0x2f6]=2;
   if(timer)sh(p+0x568,(uint16_t)(timer-1));
  }else{
   const uint32_t countdown=w(p+0x15b0)-1-((buttons&0xf0u)?5u:0u)-((buttons&0xf00000u)?20u:0u);
   put(p+0x15b0,countdown);
   if((int32_t)countdown<1)put(p+0x2f4,0);
  }
  s->hurt_phase=11;
 }
 if(s->hurt_phase==11){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=12;
 }
 if(s->hurt_phase==12){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=13;
 }
 return GH_PLAYER_FRAME_OK;
}

/* The wake-up strike and Heat kicks configure both player attack sides
 * through the same original parameter setters before their sequence runs. */
static void configure_player_kick(uint8_t *p,uint32_t power,uint8_t mode)
{
 for(unsigned side=0;side<2;++side){
  put(p+0x1660+4*side,0x17);
  put(p+0x1668+4*side,power);
  put(p+0x1670+4*side,0x2a);
  put(p+0x1678+4*side,0);
  sh(p+0x1680+2*side,10);
 }
 p[0x1684]=mode;
}

static int wake_up_effect(const gh_game_player_frame *s,const uint8_t *entry)
{
 const gh_player_frame_bindings *b=&s->b;
 const gh_player_motion_request *motion=&s->pending_motion;
 if(s->state_entry!=0x11b280||entry[0]!=0||entry[1]!=0x4d||w(entry+4)!=0||
    entry[8]!=0xff||entry[9]!=7||!b->model||b->model->root.bytes!=b->player->view.bytes||
    motion->model!=b->model||motion->player!=b->player||motion->work!=b->work||
    motion->resource!=b->resource||motion->resource_bytes!=b->resource_bytes||
    !b->resource||b->resource_bytes<0x524||
    motion->motion_offset!=w(b->resource+0x51c)||motion->sequence_candidate_offset!=w(b->resource+0x520))
  return 0;
 const size_t pos=motion->sequence_candidate_offset;
 if(pos>b->resource_bytes||b->resource_bytes-pos<0x20)return 0;
 const uint8_t *seq=b->resource+pos;
 if(memcmp(seq,"SEQ",4)||seq[0x1c]!=1||half(seq+0x16)!=1)return 0;
 const unsigned row=half(seq+0x14);
 if(row<0x20||row>b->resource_bytes-pos||b->resource_bytes-pos-row<12)return 0;
 const uint8_t *record=seq+row;
 return !w(record)&&!half(record+4)&&record[7]==entry[0]&&record[8]==entry[1]&&
        record[9]==entry[8]&&record[10]==entry[9];
}

static gh_player_frame_status hurt_rise_0011b280(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 if(!s->hurt_phase){
  put(p+0x54c,0x41700000);
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  if(p[0x2f6])s->hurt_phase=2;
  else{
   const int strike=p[0x2f7]||(w((const uint8_t *)b->work)&0xf0u);
   const unsigned row=strike?0x51c:0x174;
   if(!b->model||!b->resource||b->resource_bytes<row+8u||!b->initialize_motion)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   if(strike)configure_player_kick(p,10,0);
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
    .blend_frames=10,.release_previous_sequence=1,.rate=b->rate};
   s->hurt_phase=1;
  }
 }
 if(s->hurt_phase==1){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  p[0x2f6]=1;
  s->hurt_phase=2;
 }
 if(s->hurt_phase==2){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)memset(p+0x2f4,0,4);
  s->hurt_phase=3;
 }
 if(s->hurt_phase==3){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=4;
 }
 if(s->hurt_phase==4){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=5;
 }
 if(s->hurt_phase==5){
  gh_player_frame_status status=hurt_input_00123938(s);
  if(status)return status;
  s->hurt_phase=6;
 }
 if(s->input_result)return GH_PLAYER_FRAME_OK;
 const gh_hitarea_status hit=gh_player_attack_hitarea_0010a438(&b->player->view,b->give_objects,&pc);
 return hit?fail(s,pc?pc:0x10a438,hit==GH_HITAREA_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE):GH_PLAYER_FRAME_OK;
}

/* The Take ledger already owns the scaled power. The boss manager and EMS
 * must still identify the same attacker used by the collision producer. */
/* Registry-first lookup for the actual R104 boss. The generic cEm00
 * Take lookup deliberately does not admit R104, so do not broaden it or
 * recover a container from a collision view pointer. */
static const gh_actor_model *registered_r104_attack20_source(const gh_player_frame_bindings *b,
                                                             const gh_title_player_view *source)
{
  if (!b || !b->init || !b->enemies || !b->work || b->work->room != 0x104 || !source || !source->bytes ||
      source->size < 0x1898)
    return NULL;
  for (unsigned i = 0; i < 64; i++) {
    const gh_game_title_player *actor = b->init->enemy_actors[i];
    if (!actor || &actor->view != source || b->init->enemies[i * 20 + 16] != 1)
      continue;
    uint32_t handle = 0;
    gh_enemy_ems_live live = {0};
    if (gh_enemy_ems_handle_for_actor(b->enemies, actor, &handle) || !handle ||
        gh_enemy_ems_live_at(b->enemies, handle, &live) || live.actor != actor || !live.enemy202 ||
        live.model != &live.enemy202->entry.initialize.model.model ||
        live.model->enemy_entry != &live.enemy202->entry || live.enemy202->entry.b.init != b->init ||
        live.enemy202->entry.b.work != b->work || source != &live.enemy202->entry.object.view ||
        !gh_r104_attack20_bound(live.model->motion_owner))
      return NULL;
    /*22624C authored both Give rows. Scaled Take power below is already
   * committed by260B30; never re-derive it from mutable anger/Heat. */
    const uint8_t *p = source->bytes;
    if (memcmp(p + 0x1870, p + 0x1884, 18) || w(p + 0x1870) != 10 || w(p + 0x1874) != 40 ||
        w(p + 0x1878) != 0x3e || w(p + 0x187c) || half(p + 0x1880) != 0xf5)
      return NULL;
    return live.model;
  }
  return NULL;
}

/* 21FD50 publishes each hit from the same group 1 box. 260B30
 * applies anger to the individual 30 and 40 point hits before Take.
 * The second hit can be consumed after its short SEQ902 window. */
static const gh_actor_model *registered_r104_scaled_combo_source(const gh_player_frame_bindings *b,
                                                                 const gh_title_player_view *source,
                                                                 unsigned kind, unsigned power)
{
  if (!((kind == 0x3d && power == 45) || (kind == 0x3e && power == 60)) || !b || !b->init || !b->enemies ||
      !b->work || b->work->room != 0x104 || !source || !source->bytes || source->size < 0x1898)
    return NULL;
  for (unsigned i = 0; i < 64; i++) {
    const gh_game_title_player *actor = b->init->enemy_actors[i];
    if (!actor || &actor->view != source || b->init->enemies[i * 20 + 16] != 1)
      continue;
    uint32_t handle = 0;
    gh_enemy_ems_live live = {0};
    if (gh_enemy_ems_handle_for_actor(b->enemies, actor, &handle) || !handle ||
        gh_enemy_ems_live_at(b->enemies, handle, &live) || live.actor != actor || !live.enemy202 ||
        live.model != &live.enemy202->entry.initialize.model.model ||
        live.model->enemy_entry != &live.enemy202->entry || live.enemy202->entry.b.init != b->init ||
        live.enemy202->entry.b.work != b->work || source != &live.enemy202->entry.object.view)
      return NULL;
    const gh_actor_motion *m = live.model->motion_owner;
    const uint8_t *p = source->bytes;
    const unsigned mask = half(p + 0x3ac);
    if (!m || m != &live.enemy202->motion.motion || !gh_actor_motion_r104_wall_call(m, 10) ||
        w(p + 0x2f4) != 0x11600u || !half(p + 0x54a) || m->motion.frames != 126 ||
        /* 268788 can tint the attacker (800) after publication. The
      * committed Give still carries the applied anger multiplier. */
        (w(p + 0x16d0) & ~0x800u) != 0x24300002u ||
        (kind == 0x3d ? mask != 0x901 : (mask != 2 && mask != 0x902)) || m->b.resource_bytes < 0x19c8 ||
        m->motion.offset != w(m->b.resource + 0x19bc) ||
        (m->sequence_offset != w(m->b.resource + 0x19c0) &&
         m->sequence_offset != w(m->b.resource + 0x19c4)) ||
        w(p + 0x1870) || w(p + 0x1874) != 30 || w(p + 0x1878) != 0x3d || w(p + 0x187c) != 1 ||
        half(p + 0x1880) != 0x28 || w(p + 0x1884) || w(p + 0x1888) != 40 || w(p + 0x188c) != 0x3e ||
        w(p + 0x1890) != 1 || half(p + 0x1894) != 0x28)
      return NULL;
    uint16_t count, flags;
    float next;
    const uint8_t *interval = gh_twin_sample_intervals(m, p, 1, &count, &flags);
    if (!interval || count != 8 || flags != mask || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
        m->sequence_time >= 126 || !isfinite(m->sequence_window) || m->sequence_window < 0 ||
        m->sequence_window > 126 ||
        gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) != mask ||
        !gh_twin_next_cursor(m, &next) || memcmp(p + 0x430, &next, 4))
      return NULL;
    /* Profile0 publishes the original688 box (units[4]). Its packet
   * must still agree with the committed Take, including the real source. */
    const gh_hitarea_object *give = &live.enemy202->hitareas.units[4];
    gh_title_player_view *owner = NULL;
    /* Original group 1 Give slots have a 0x60 stride. */
    if (!live.enemy202->hitareas.created[4] || give->fallback || !give->bytes || give->size != 0x60 ||
        give->state != b->init || give->group != 1 || gh_hitarea_object_actor(give, &owner) ||
        owner != source || w(give->bytes + 0x40) != 1 || half(give->bytes + 0x44) != 0x28 ||
        half(give->bytes + 0x46) != kind || w(give->bytes + 0x4c) != power)
      return NULL;
    return live.model;
  }
  return NULL;
}

static gh_enemy_actor *registered_arena_boss(const gh_player_frame_bindings *b,
    const gh_title_player_view *source, unsigned stamp,uint32_t *id)
{
    if (!b->init || !b->enemies || b->work->room != 0x103 || stamp >= 2) return NULL;
    const gh_game_title_player *boss = b->init->enemy_r103_boss[stamp];
    uint32_t handle;
    if (!boss || &boss->view != source ||
        gh_enemy_ems_handle_for_actor(b->enemies, boss, &handle) || !handle) return NULL;
    gh_enemy_ems_live live;
    if (gh_enemy_ems_live_at(b->enemies, handle, &live) || live.actor != boss ||
        !live.enemy202 || !gh_enemy_entry_model_is_registered(live.model) ||
        live.model->enemy_entry != &live.enemy202->entry) return NULL;
    const gh_enemy_entry *entry = live.model->enemy_entry;
    if (id) *id = handle;
    return entry->b.init == b->init && entry->b.work == b->work &&
        entry->request.entry_number == stamp &&
        gh_enemy204_is_r103_entry(&entry->request, b->work->room) ? live.enemy202 : NULL;
}

static int registered_arena_boss_source(const gh_player_frame_bindings *b,
    const gh_title_player_view *source, unsigned stamp)
{
    return registered_arena_boss(b,source,stamp,NULL)!=NULL;
}

#include "game_player_r700_native_melee_take.inc"
#include "game_player_r504_em60_charge_take.inc"

/* 1AB39C and the spin finish use the same Give52 packet. The timed
 * sphere can already be inactive when 109928 consumes the contact. */
static int r201_arm_take_source(const gh_player_frame_bindings *b, const gh_title_player_view *source,
                                unsigned power)
{
  if (!b->model || !b->model->pools || !source || source->size != 0xa00 || b->work->room != 0x201 ||
      source->original_vtable214 != 0x427cf0 || half(source->bytes + 0x2fe) != 0x359 ||
      (power != 40 && power != 60))
    return 0;
  const gh_room_pools *pools = b->model->pools;
  if (!pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *r = pools->objects + i;
    if (r->kind != GH_ROOM_OBJECT_OM || !r->owner || !r->object)
      continue;
    const gh_om_object *object = r->object;
    if (source != &object->view || !object->initialization)
      continue;
    const gh_om_factory *factory = NULL;
    const gh_om359_state *arm = (const gh_om359_state *)object->initialization;
    if (gh_om359_registered_owner(&arm->common.model, &factory) != object || factory != r->owner ||
        object->handle != r->handle || arm->common.model.work != b->work || arm->stage != 17 ||
        !arm->attack_created || arm->attack.fallback || arm->attack.state != b->init ||
        !arm->attack.bytes || arm->attack.group != 1 || arm->attack.size != 0x60)
      return 0;
    gh_title_player_view *owner = NULL;
    return !gh_hitarea_object_actor(&arm->attack, &owner) && owner == source &&
           half(arm->attack.bytes + 0x46) == 0x52 && w(arm->attack.bytes + 0x4c) == power;
  }
  return 0;
}


static gh_player_frame_status damage_frame(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes;uint32_t pc=0;
 if(!s->damage_stage){if(w((const uint8_t*)b->work+0x58c)&8){s->damage_stage=7;return GH_PLAYER_FRAME_OK;}float timer=number(w(p+0x15d0)),cooldown=number(w(p+0x54c));if(!isfinite(timer)||!isfinite(cooldown))return fail(s,0x12cae0,GH_PLAYER_FRAME_NUMERIC);s->damage_stage=(uint8_t)(timer<=0&&cooldown<=0?1:3);}
 if(s->damage_stage==1){if(!b->scene_at)return fail(s,0x2c2490,GH_PLAYER_FRAME_UNSUPPORTED);if(!b->player->view.alias_f0)return fail(s,0x2db6b0,GH_PLAYER_FRAME_ARGUMENT);float point[3];memcpy(point,b->player->view.alias_f0,12);uint32_t values[3];int hit;gh_scene_at_status e=gh_scene_at_damage_region_002c2490(b->scene_at,point,values,&hit,&pc);if(e)return fail(s,pc?pc:0x2c2490,e==GH_AT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);if(hit){memcpy(p+0x15e0,values,12);put(p+0x15d0,0x42b40000);s->damage_region_hit=1;s->pending_effect=(gh_player_frame_effect_request){&b->player->view,0x4b,0,0,UINT32_MAX,-1,0};s->damage_stage=2;}else s->damage_stage=3;}
 if(s->damage_stage==2){if(((const uint8_t*)b->work)[0x5b1]==5){if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);gh_player_frame_status e=b->effect_create(b->effect_context,&s->pending_effect,&pc);if(e)return fail(s,pc?pc:0x306528,e);}int16_t hp;uint16_t raw=(uint16_t)half(p+0x54a);memcpy(&hp,&raw,2);if(hp<11)sh(p+0x54a,0);else{raw=(uint16_t)(raw-25u);memcpy(&hp,&raw,2);sh(p+0x54a,hp<1?1:raw);}p[0x2f4]=1;p[0x2f5]=7;p[0x2f7]=p[0x2f6]=0;s->damage_stage=7;return GH_PLAYER_FRAME_OK;}
 if(s->damage_stage==3){if(!b->take_binding_known)return fail(s,0x109928,GH_PLAYER_FRAME_UNSUPPORTED);if(!b->take_object){s->damage_stage=7;return GH_PLAYER_FRAME_OK;}gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(b->take_object,&actor)||!actor||actor->bytes!=p||b->take_object->size<0x64)return fail(s,0x109928,GH_PLAYER_FRAME_ARGUMENT);const uint8_t*t=b->take_object->bytes;float cooldown=number(w(p+0x54c));if(!(w(t+0x60)&1)||cooldown>0){s->damage_stage=7;return GH_PLAYER_FRAME_OK;}uint32_t raw=w(t+0x4c);int32_t amount;memcpy(&amount,&raw,4);sh(p+0x1616,0);put(p+0x160c,0);unsigned kind=half(t+0x46);switch(kind){case 0x3e:case 0x3f:case 0x41:case 0x42:case 0x43:case 0x44:case 0x45:case 0x46:case 0x48:case 0x52:case 0x55:{int32_t part=amount/4;put(p+0x160c,(uint32_t)part);raw=(uint32_t)amount-(uint32_t)part;memcpy(&amount,&raw,4);break;}case 0x54:amount=100;break;default:break;}s->pending_damage=amount;s->pending_damage_kind=(uint16_t)kind;s->damage_stage=4;}
 if(s->damage_stage==4){
  const gh_title_player_view *source=NULL;
  if(gh_hitarea_object_last_hit_actor(b->take_object,&source)||!source||!source->bytes)
   return fail(s,0x12c0f8,GH_PLAYER_FRAME_UNSUPPORTED);
  const uint8_t *take=b->take_object->bytes;
  const int projectile=source->size==0x630&&
    source->original_vtable214==0x4290c8&&w(source->bytes+0x214)==0x4290c8&&
    half(source->bytes+0x2fe)==0x3be;
  const int falling_plank=b->work->room==0x100&&
    ((source->size==0xda0&&source->original_vtable214==0x426e78&&half(source->bytes+0x2fe)==0x346)||
     (source->size==0x9e0&&gh_om_plank_identity(half(source->bytes+0x2fe),source->original_vtable214,source->size)&&
      (w(source->bytes+0x9d0)&0x80000000u)&&!half(source->bytes+0x2f6)&&w(take+0x60)==3u))&&
    w(source->bytes+0x214)==source->original_vtable214&&source->bytes[0x2f4]==2&&
    source->bytes[0x2f5]>=1&&source->bytes[0x2f5]<=3;
  const int thrown_om307=b->work->room==0x100&&gh_om307_breakup_source(source);
  /* 1B88E4/1B88EC publish OM3BD's fixed Give52/raw20. 1B8E08
   * activates its impact sphere before returning to committed substate3.
   * The model has already returned home, so XYZ is not a Take identity. */
  const int catapult_impact=source->size==0x640&&source->original_vtable214==0x428c20&&
    w(source->bytes+0x214)==0x428c20&&half(source->bytes+0x2fe)==0x3bd&&
    w(source->bytes+0x2f4)==0x00000300u;
  const int grenade=(b->work->room==0x101||(b->model&&
      gh_r700_om364_actor(b->model->pools,source,b->work)))&&source->size==0x680&&
    source->original_vtable214==0x4282f0&&w(source->bytes+0x214)==0x4282f0&&
    half(source->bytes+0x2fe)==0x364&&source->bytes[0x2f4]==3;
  const gh_actor_model *em26_32_source=gh_enemy_ems_cem00_take_model(b->enemies,source);
  const unsigned shot_row = b->model ? gh_om_r700_projectile_row(b->model->pools, b->work, source) : 0;
  if (shot_row) {
    /*1CDEFC dispatches on the real launcher:275 publishes60,
     *276 publishes120.109928 already retained one quarter;12C0F8
     *must accept45/15 and90/30 without changing either ledger. The
     *registered native projectile/issued hitarea proof above is unchanged. */
    const unsigned shot_power = b->work->room == 0x401 ? 60u : b->work->room == 0x700 ? 120u : 0u;
    gh_title_player_view *receiver = NULL;
    if (!shot_power || s->pending_damage_kind != 0x3e ||
        s->pending_damage != (int32_t)(shot_power-shot_power/4u) || w(p + 0x160c) != shot_power/4u ||
        w(take + 0x4c) != shot_power || w(take + 0x40) || half(take + 0x44) != shot_row || w(take + 0x60) != 3 ||
        b->take_object->state != b->init || b->take_object->group != 2 ||
        gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (em26_32_source && em26_32_source->work == b->work && em26_32_source->enemy_entry &&
             em26_32_source->enemy_entry->b.init == b->init &&
             source == &em26_32_source->enemy_entry->object.view &&
             gh_em26_32_bound(em26_32_source->motion_owner)) {
    /*22A498's real two-lane profile23 Give3D/5 uses CORE F0.
    *260B30 already applied the native power rate/bonus. The published
    *3D Take is unsplit in109928, even when the attacker has entered0F. */
    gh_title_player_view *receiver = NULL;
    const uint32_t power = w(take + 0x4c);
    if (s->pending_damage_kind != 0x3d || !power || power > INT32_MAX ||
        s->pending_damage != (int32_t)power || w(p + 0x160c) || w(take + 0x40) ||
        half(take + 0x44) != 0xf0 || w(take + 0x60) != 3 || b->take_object->state != b->init ||
        b->take_object->group != 2 || gh_hitarea_object_actor(b->take_object, &receiver) ||
        receiver != &b->player->view)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
    for (unsigned at = 0x1870; at <= 0x1884; at += 0x14)
      if (w(source->bytes + at) != 0x23 || w(source->bytes + at + 4) != 5 ||
          w(source->bytes + at + 8) != 0x3d || w(source->bytes + at + 12) ||
          half(source->bytes + at + 16) != 0xf0)
        return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (grenade) {
    /* 1B1070 publishes Give48 50. 109928 applies 38 and queues the other 12. */
    if (s->pending_damage_kind != 0x48 || s->pending_damage != 38 || w(p + 0x160c) != 12 ||
        w(take + 0x4c) != 50 || w(take + 0x40) != UINT32_MAX || half(take + 0x44))
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (s->pending_damage_kind == 0x52 && r201_arm_take_source(b, source, w(take + 0x4c))) {
    const int power = (int)w(take + 0x4c);
    if (s->pending_damage != power - power / 4 || w(p + 0x160c) != (uint32_t)(power / 4) ||
        w(take + 0x40) != UINT32_MAX || half(take + 0x44) || w(take + 0x60) != 3u)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (catapult_impact) {
    /* Reuse109928's already committed quarter split and the common
    * 12C0F8 HP/score/sound path; no room or player-position predicate. */
    if (s->pending_damage_kind != 0x52 || s->pending_damage != 15 || w(p + 0x160c) != 5 ||
        w(take + 0x4c) != 20 || w(take + 0x40) != UINT32_MAX || half(take + 0x44) || w(take + 0x60) != 3u)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (falling_plank || thrown_om307) {
    /* 189818 enables the OM307 A Give before writing substate1; it stays
    * active through the original substate2/3 breakup. OM322, OM323 and OM346 share Give53/10.
    * Source authentication does not change 109928/12C0F8's common path. */
    if (s->pending_damage_kind != 0x53 || s->pending_damage != 10 || w(p + 0x160c) ||
        w(take + 0x4c) != 10 || w(take + 0x40) != UINT32_MAX || half(take + 0x44) ||
        (thrown_om307 && w(take + 0x60) != 3u))
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (source->size == 0x790 && source->original_vtable214 == 0x42aa98 &&
             (half(source->bytes + 0x2fe) == 0x365 || half(source->bytes + 0x2fe) == 0x37e)) {
    /* 1CA238 publishes a flat Give37, with the CORE FF contact cue. */
    if (!b->model || !gh_om_r202_dagger_give(b->model->pools, b->work, source) ||
        s->pending_damage_kind != 0x37 || s->pending_damage != 10 || w(p + 0x160c) ||
        w(take + 0x4c) != 10 || w(take + 0x40) || half(take + 0x44) != 0xff || w(take + 0x60) != 3u)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  } else if (projectile) {
    const uint32_t launch_type = w(source->bytes + 0x610);
    /* The subtype 3 Give belongs to the launched OM3BE. Its owner
    * can be a registered transformation outside the opening room. */
    const int r801 = (launch_type == 31 || launch_type == 33 || launch_type == 34 || launch_type == 35 ||
                      launch_type == 36 || launch_type == 37 || launch_type == 38 || launch_type == 39 ||
                      launch_type == 40) &&
                     b->model && w(take + 0x60) == 3u &&
                     gh_om3be_r801_give(b->model->pools, b->work, source);
    const int em56 = (launch_type==24||launch_type==25||launch_type==26) && b->model && w(take + 0x60) == 3u &&
                      player_em56_projectile_give(b->model->pools, b->work, source);
    const int32_t power = em56   ? (launch_type == 26 ? 120 : 60)
                          : r801 ? ((launch_type == 33 || launch_type == 34)   ? 200
                                    : (launch_type == 35 || launch_type == 36)  ? 120
                                    : (launch_type == 37 || launch_type == 38) ? 80
                                                                               : 100)
                          : launch_type == 0x13 && w(take + 0x60) == 3u && b->model &&
                                  gh_om3be_em0d25_give(b->model->pools, b->work, source)
                              ? 50
                          : launch_type == 2 && w(take + 0x60)==3u && b->model &&
                                  gh_om3be_em60_give(b->model->pools,b->work,source)
                              ? 100
                          : launch_type == 3 ? 30
                          : launch_type == 4 && w(take + 0x60) == 3u && b->model &&
                                  gh_om3be_em0b_give(b->model->pools, b->work, source)
                              ? 40
                          : launch_type == 0 && w(take + 0x60) == 3u && b->model &&
                                  b->work->room == 0x202 &&
                                  gh_om3be_r202_em50_give(b->model->pools, b->work, source)
                              ? 60
                          : b->work->room == 0x104 && launch_type == 0 ? 60
                                                                       : 0;
    const int r704 = launch_type == 17 && b->model && w(take + 0x60) == 3u &&
                     gh_om3be_r704_give(b->model->pools, b->work, source);
    if (r704) {
      if (s->pending_damage_kind != 0x4d || s->pending_damage || w(p + 0x160c) || w(take + 0x4c) ||
          w(take + 0x40) != UINT32_MAX || half(take + 0x44))
        return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
    } else {
      /* 109928 applies 37 immediately. 3E and 41 reserve a quarter. */
      const int32_t residual = launch_type == 31 ? 0 : power / 4;
      if (!power || s->pending_damage_kind != (r801 ? (launch_type == 31 ? 0x37 : 0x3e) : 0x41) ||
          s->pending_damage != power - residual || w(p + 0x160c) != (uint32_t)residual ||
          w(take + 0x4c) != (uint32_t)power || w(take + 0x40) != UINT32_MAX || half(take + 0x44))
        return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
    }
  } else {
    if (source->size < 0x642 || source->original_vtable214 != 0x4479c8 ||
        w(source->bytes + 0x214) != 0x4479c8)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
    const unsigned source_kind = half(source->bytes + 0x2fe);
    const uint32_t dependency = w(source->bytes + 0x564);
    const unsigned stamp = half(source->bytes + 0x640);
    const uint32_t override_bank = w(take + 0x40);
    /* Original R104 EM03 close strikes share the source bank and cue. */
    const uint32_t residual = w(p + 0x160c);
    /* The original EM0A 21A538 table shares these retained Take classes:
    * 93C/918: default 3E/37; 8D8/8CC/8E4: CORE F6 3C/37;
    * 8F0 (21D1C0): CORE F6 3E; wide232500: CORE F6 42;
    * reverse231AC0: default3E; charge224090: CORE F5 42.
    * Authored power/anger scaling has already
    * been committed by 260B30. Do not reread mutable source AI parameters or
    * replace it with a per-motion constant. 109928 alone selects the 1/4
    * residual for falls; 37/3C are unsplit. The same existing HP, score,
    * sound and ELF reaction services consume the admitted class below. */
    const gh_actor_model *unarmed =
        source_kind == 0x202 ? gh_enemy_ems_unarmed_take_model(b->enemies, source) : NULL;
    const uint32_t take_power = w(take + 0x4c);
    static const struct {
      uint16_t kind, cue;
      uint32_t bank;
      uint8_t split;
    } em0a_classes[] = {{0x41, 0xf5, 0, 1}, /* 2236E8 slide, published by the limb Give. */
                        {0x3d, 0, UINT32_MAX, 0}, {0x37, 0, UINT32_MAX, 0}, {0x37, 0xf6, 0, 0},
                        {0x3c, 0xf6, 0, 0},       {0x3e, 0, UINT32_MAX, 1}, {0x3e, 0xf6, 0, 1},
                        {0x42, 0xf6, 0, 1},       {0x42, 0xf5, 0, 1}};
    /* EM04 shares 232A3C/224194's 42/F6 and 42/F5. Its MD2
    * 21CE70/21D1C0 contacts also publish 3C/F6 and 3E/F6. Admit
    * those exact sound classes through the same registered owner;
    * the table below still checks the committed power and residual.
    * 21FB34's timed default-bank 3D/37 remains a separate class. */
    const int arena_timed_take = source_kind == 0x204 && override_bank == UINT32_MAX &&
                                 (s->pending_damage_kind == 0x3d || s->pending_damage_kind == 0x37);
    const int arena_f6_take = !override_bank && half(take + 0x44) == 0xf6 &&
                              (s->pending_damage_kind == 0x3c || s->pending_damage_kind == 0x3e);
    const gh_actor_model *em0a_source =
        source_kind == 0x204 && dependency == 0x20a &&
                (s->pending_damage_kind == 0x42 || s->pending_damage_kind == 0x3e || arena_timed_take ||
                 arena_f6_take)
            ? gh_enemy_ems_r103_em0a_take_model(b->enemies, source)
            : unarmed;
    int registered_em0a_take = 0;
    if (em0a_source && em0a_source->work == b->work && em0a_source->enemy_entry->b.init == b->init &&
        em0a_source->enemy_entry->request.dependency_kind == 0x20a && dependency == 0x20a &&
        (s->pending_damage_kind != 0x3d || arena_timed_take) && take_power > 0 && take_power <= INT32_MAX &&
        w(take + 0x60) == 3 && half(take + 0x46) == s->pending_damage_kind) {
      for (unsigned i = 0; i < sizeof(em0a_classes) / sizeof(em0a_classes[0]); i++) {
        const uint32_t retained = em0a_classes[i].split ? take_power / 4u : 0;
        if (s->pending_damage_kind == em0a_classes[i].kind && override_bank == em0a_classes[i].bank &&
            half(take + 0x44) == em0a_classes[i].cue && residual == retained &&
            s->pending_damage == (int32_t)(take_power - retained))
          registered_em0a_take = 1;
      }
    }
    const int r104_em03 = b->work->room == 0x104 && source_kind == 0x203 && dependency == 0x250 && !stamp &&
                          source->size > 0x1651 && w(source->bytes + 0x1644) == 0x80000u &&
                          !source->bytes[0x1650] && !source->bytes[0x1651] && !source->bytes[0x2f7];
    const int r104_close =
        r104_em03 && source->bytes[0x2f6] == 1 && override_bank == 1 && half(take + 0x44) == 0x28;
    /* EM50 is shared by dependencies 250 and 251. The 251 versions
    * publish the same 15/16 Give records against PL00. */
    const int r202_leader = dependency == 0x251 && !stamp;
    const gh_actor_model *r202_model =
        b->work->room == 0x202 && source_kind == 0x203 &&
                (r202_leader || (dependency == 0x205 && (stamp == 1 || stamp == 2)))
            ? gh_enemy_ems_cem00_take_model(b->enemies, source)
            : NULL;
    gh_title_player_view *r202_receiver = NULL;
    const int r202_take =
        r202_model && r202_model->work == b->work && r202_model->enemy_entry->b.init == b->init &&
        source == &r202_model->enemy_entry->object.view && b->take_object->state == b->init &&
        !gh_hitarea_object_actor(b->take_object, &r202_receiver) && r202_receiver == &b->player->view &&
        w(take + 0x60) == 3 && half(take + 0x46) == s->pending_damage_kind && !source->bytes[0x2f7];
    const int r202_contact = r202_take && r202_leader && source->bytes[0x2f6] == 1;
    /* Use the scaled power committed by the hit, including the original
    * difficulty adjustment. Neither 37 nor 3D retains fall damage. */
    const int escort_take = r202_take && !r202_leader && !residual && take_power > 0 &&
                            take_power <= INT32_MAX && s->pending_damage == (int32_t)take_power;
    /* 2282B8 delivers a scaled Give46. Use the same 109928
    * quarter split as other knockdowns, before either HP outcome. */
    const int escort_knockdown =
        r202_take && !r202_leader && w(source->bytes + 0x2f4) == 0x12900 &&
        s->pending_damage_kind == 0x46 && override_bank == UINT32_MAX && !half(take + 0x44) &&
        take_power > 0 && take_power <= INT32_MAX && residual == take_power / 4u &&
        s->pending_damage == (int32_t)(take_power - residual) && gh_r202_escort29_clip(r202_model, source);
    const int escort_combo = escort_take && source->bytes[0x2f5] == 0x2b &&
                             (source->bytes[0x2f6] == 1 || source->bytes[0x2f6] == 3) &&
                             s->pending_damage_kind == 0x37 && override_bank == UINT32_MAX &&
                             !half(take + 0x44) &&
                             gh_r202_escort_combo(r202_model, source, source->bytes[0x2f6] == 3);
    const int escort_strike =
        escort_take && !override_bank && gh_r202_escort_strike(r202_model, source) &&
        ((source->bytes[0x2f5] == 0x15 && s->pending_damage_kind == 0x37 && half(take + 0x44) == 0xff) ||
         (source->bytes[0x2f5] == 0x0d && s->pending_damage_kind == 0x3d && half(take + 0x44) == 0xf0));
    const int r202_close = r202_contact && override_bank == 1 && half(take + 0x44) == 0x28 &&
                           gh_actor_motion_bound_r202_melee(r202_model->motion_owner, source->bytes[0x2f5]);
    const unsigned source_move = half(source->bytes + 0x2f4);
    /* Actual23D7D0's EM0A table arm binds B64/B68, then joins the same
    * 23DB24 ->262980 Give49/zero-power publication as the default arm.
    * Authenticate its registered MD2 and still-live raw resource; no room,
    * placement or mutable AI power substitutes for the committed Take. */
    const int registered_deflect_md2 = unarmed && dependency == 0x20a &&
                                       unarmed->enemy_entry->request.dependency_kind == 0x20a &&
                                       !unarmed->enemy_entry->request.dependency_flags &&
                                       unarmed->enemy_entry->initialize.model.occurrence == 2 &&
                                       gh_enemy_entry_model_has_registered_resource(unarmed);
    const int deflect_packet = source_move == 0x6f00 && source->bytes[0x2f6] == 1 &&
                               !source->bytes[0x2f7] && s->pending_damage_kind == 0x49 &&
                               half(take + 0x46) == 0x49 && !w(take + 0x4c) && !s->pending_damage &&
                               !residual && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
                               !half(take + 0x44);
    /* R103's 23D860 own MD0/MD1 arm joins 23DB24 too. Keep the issuing
    * motion and the exact player Take owner bound across admission retries. */
    gh_title_player_view *deflect_owner = NULL;
    const int deflect_ledger =
        deflect_packet && b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &deflect_owner) && deflect_owner == &b->player->view;
    const int arena_deflect = deflect_ledger && source_kind == 0x204;
    const gh_actor_model *em56_deflect =
        deflect_ledger && source_kind == 0x256 && dependency == 0x256 && b->work->room == 0x806
            ? gh_enemy_ems_r806_deflect_model(b->enemies, source)
            : NULL;

    const gh_actor_model *deflect_source = em56_deflect ? em56_deflect : unarmed;
    if (!deflect_source && deflect_ledger && source_kind == 0x202 &&
        (dependency == 0x203 || dependency == 0x202 || dependency == 0x227))
      deflect_source = gh_enemy_ems_equipped_deflect_model(b->enemies, source);
    if (arena_deflect && (dependency == 0x200 || dependency == 0x203 || dependency == 0x227))
      /* The same original23DB24 Give49 belongs to entered MD0 as well.
       * EMS authenticates the actual source and complete own3BC C1. */
      deflect_source = gh_enemy_ems_r103_default_deflect_model(b->enemies, source);
    if (arena_deflect && dependency == 0x20a && source->size >= 0x70c && !w(source->bytes + 0x6f0) &&
        !w(source->bytes + 0x708)) {
      const gh_actor_model *model = gh_enemy_ems_r103_em0a_take_model(b->enemies, source);
      const gh_actor_motion *m = model ? model->motion_owner : NULL;
      if (m && m->b.model == model && gh_actor_motion_arena_md2_deflect(&m->b) &&
          gh_actor_motion_bound_deflect(m, 0xb64))
        deflect_source = model;
    }
    const int registered_deflect = deflect_packet && deflect_source && deflect_source->work == b->work &&
                                   deflect_source->enemy_entry->b.init == b->init &&
                                   ((deflect_source->enemy_entry->request.dependency_kind >= 0x200 &&
                                     deflect_source->enemy_entry->request.dependency_kind <= 0x204) ||
                                    registered_deflect_md2 || (arena_deflect && dependency == 0x20a) || em56_deflect);
    /* 21FD50 pairs the light hit with the later fall. 21A538 can emit the
    * stronger fall directly from the low-rank 19D0 sequence. */
    gh_title_player_view *r104_combo_receiver = NULL;
    /* 109928 splits the second hit into 45 immediately and 15 on landing. */
    const int r104_scaled_combo =
        r104_close && source_move == 0x1600 && s->pending_damage == 45 &&
        ((s->pending_damage_kind == 0x3d && take_power == 45 && !residual) ||
         (s->pending_damage_kind == 0x3e && take_power == 60 && residual == 15)) &&
        !b->take_object->fallback && w(take + 0x60) == 3 && half(take + 0x46) == s->pending_damage_kind &&
        b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r104_combo_receiver) &&
        r104_combo_receiver == &b->player->view &&
        registered_r104_scaled_combo_source(b, source, s->pending_damage_kind, take_power);
    const int em50_combo = r104_scaled_combo || ((r104_close || r202_close) && source_move == 0x1600 &&
                                                 ((s->pending_damage_kind == 0x3d && w(take + 0x4c) == 30 &&
                                                   s->pending_damage == 30 && !residual) ||
                                                  (s->pending_damage_kind == 0x3e && w(take + 0x4c) == 40 &&
                                                   s->pending_damage == 30 && residual == 10)));
    /* The published Give keeps its effective power after the anger timer changes. */
    const int r104_amplified_melee = source->size >= 0x1882 && !w(source->bytes + 0x1870) &&
                                     w(source->bytes + 0x1874) == 60 && w(source->bytes + 0x1878) == 0x3e &&
                                     w(source->bytes + 0x187c) == 1 &&
                                     half(source->bytes + 0x1880) == 0x28 && w(take + 0x4c) == 90 &&
                                     s->pending_damage == 68 && residual == 22;
    const int em50_melee = (r104_close || r202_close) && source_move == 0x1500 &&
                           s->pending_damage_kind == 0x3e &&
                           ((w(take + 0x4c) == 60 && s->pending_damage == 45 && residual == 15) ||
                            (r104_close && r104_amplified_melee));
    /* 224090 sets the charge shape and both Give rows at 2609A8. */
    const int r104_charge =
        r104_em03 && source_move == 0x1a00 && source->bytes[0x2f6] >= 3 && source->bytes[0x2f6] <= 5 &&
        source->size >= 0x1882 && w(source->bytes + 0x1870) == 10 && w(source->bytes + 0x1874) == 40 &&
        w(source->bytes + 0x1878) == 0x42 && !w(source->bytes + 0x187c) &&
        half(source->bytes + 0x1880) == 0xf5 && !override_bank && half(take + 0x44) == 0xf5 &&
        s->pending_damage_kind == 0x42 && w(take + 0x4c) == 40 && s->pending_damage == 30 && residual == 10;
    /* 21A538's 924 motion writes the original unsplit Give3C. */
    const int em50_punch = (r104_close || r202_close) && source_move == 0x1500 && source->size >= 0x1882 &&
                           !w(source->bytes + 0x1870) && w(source->bytes + 0x1874) == 60 &&
                           w(source->bytes + 0x1878) == 0x3c && w(source->bytes + 0x187c) == 1 &&
                           half(source->bytes + 0x1880) == 0x28 && s->pending_damage_kind == 0x3c &&
                           w(take + 0x4c) == 60 && s->pending_damage == 60 && !residual;
    /* 232500 publishes the R104 EM03 sweep's shape 1B, Take45 and default sound. */
    const int r104_sweep = r104_em03 && source_move == 0x4500 && source->bytes[0x2f6] == 1 &&
                           source->size >= 0x1882 && w(source->bytes + 0x1870) == 0x1b &&
                           w(source->bytes + 0x1874) == 50 && w(source->bytes + 0x1878) == 0x45 &&
                           w(source->bytes + 0x187c) == UINT32_MAX && !half(source->bytes + 0x1880) &&
                           override_bank == UINT32_MAX && !half(take + 0x44) &&
                           s->pending_damage_kind == 0x45 && s->pending_damage > 0;
    /* 226450 authors the zero-power brace contact with Take4B. */
    const int em50_brace =
        (r104_em03 || (r202_contact && gh_actor_motion_bound_r202_brace(r202_model->motion_owner))) &&
        source_move == 0x2100 && source->bytes[0x2f6] == 1 && source->size >= 0x1882 &&
        w(source->bytes + 0x1870) == 0x10 && !w(source->bytes + 0x1874) &&
        w(source->bytes + 0x1878) == 0x4b && w(source->bytes + 0x187c) == UINT32_MAX &&
        !half(source->bytes + 0x1880) && override_bank == UINT32_MAX && !half(take + 0x44) &&
        s->pending_damage_kind == 0x4b && !w(take + 0x4c) && !s->pending_damage && !residual;
    /* 2266F0 -> 2615D0 uses the forward box, including the two
    * independent +50% boosts already applied when publishing Give. */
    const int r202_heavy =
        r202_contact && source_move == 0x2200 && source->size >= 0x1882 &&
        gh_r202_em50_row(r202_model->motion_owner, 0x19ac) && w(source->bytes + 0x1870) == 0x1e &&
        w(source->bytes + 0x1874) == 80 && w(source->bytes + 0x1878) == 0x3e &&
        w(source->bytes + 0x187c) == UINT32_MAX && !half(source->bytes + 0x1880) &&
        s->pending_damage_kind == 0x3e && override_bank == UINT32_MAX && !half(take + 0x44) &&
        (take_power == 80 || take_power == 120 || take_power == 180) && residual == take_power / 4 &&
        (uint32_t)s->pending_damage == take_power - residual;
    /*2261C8 variant1 publishes CORE F5/Give3E from its own1990
     * C1. Keep this separate from the older variant-zero R104 cases. */
    const gh_actor_model *r104_20_model = source_kind == 0x203 && dependency == 0x250 && !stamp &&
                                                  s->pending_damage_kind == 0x3e && !override_bank &&
                                                  half(take + 0x44) == 0xf5
                                              ? registered_r104_attack20_source(b, source)
                                              : NULL;
    gh_title_player_view *r104_20_receiver = NULL;
    const int r104_20_take =
        r104_20_model && b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r104_20_receiver) &&
        r104_20_receiver == &b->player->view && w(take + 0x60) == 3 && half(take + 0x46) == 0x3e &&
        take_power > 0 && take_power <= INT32_MAX && residual == take_power / 4u &&
        s->pending_damage == (int32_t)(take_power - residual);
    const int em50_strike = escort_knockdown || escort_combo || escort_strike || em50_combo || em50_melee ||
                            r104_20_take || r104_charge || em50_punch || r104_sweep || em50_brace || r202_heavy;
    /* 260B30 adds power/2 before publication when +16EC is active.
    * 1099E0 retains power/4 for the fall. Check the issued split.
    * The attacker's timer may already have expired. */
    const int em20_heavy = s->pending_damage_kind == 0x3e && take_power <= 75u &&
                           residual == take_power / 4u &&
                           s->pending_damage == (int32_t)(take_power - residual);
    const int long_em20 =
        source_kind == 0x220 && dependency == 0x220 && stamp == 0xff && override_bank == UINT32_MAX &&
        !half(take + 0x44) && em20_heavy &&
        (take_power == 40 || take_power == 60 || (b->work->room == 0x400 && take_power == 64));
    /* 23D9C4 joins 23DB24 after using the own220 row. Resolve its
    * deflection in the same extra EMS slot as the long attack. */
    const int deflect_em20 = deflect_packet && source_kind == 0x220 && dependency == 0x220 && stamp == 0xff;
    /* 21E760 uses base 50 and CORE F0 on both contacts. */
    const int street_em20 =
        source_kind == 0x220 && dependency == 0x221 && stamp == 0xff && b->work->room == 0x101 &&
        source->size >= 0x1648 && w(source->bytes + 0x1644) == 0x01000000u && !override_bank &&
        half(take + 0x44) == 0xf0 && em20_heavy && (take_power == 50 || take_power == 75);
    const gh_actor_model *transform = (long_em20 || street_em20 || deflect_em20)
                                          ? gh_enemy_ems_transform_take_model(b->enemies, source)
                                          : NULL;
    /* 21E760 is also the real R301 transformed child. 260B30 has
     * already applied power_rate/Heat to its authored 50-point Give.
     * 1099E0 splits that committed Take, not the unscaled directory value. */
    /*21E760 is shared by the genuinely registered native221 in R804.
     *Keep the actual street C1/Give template and committed scaled Take
     *below;1099E0 splits that published power, not the base50. */
    const gh_actor_model *r301_street_model =
        (b->work->room == 0x301 || b->work->room == 0x804) && source_kind == 0x220 && dependency == 0x221 &&
                stamp == 0xff && source_move == 0x1500 && source->size >= 0x1978 &&
                source->bytes[0x2f6] == 1 && !source->bytes[0x2f7]
            ? gh_enemy_ems_transform_take_model(b->enemies, source)
            : NULL;
    gh_title_player_view *r301_street_receiver = NULL;
    unsigned r301_street_effect = 0;
    const int r301_street_take =
        r301_street_model && r301_street_model->work == b->work &&
        r301_street_model->enemy_entry->b.init == b->init &&
        source == &r301_street_model->enemy_entry->object.view &&
        gh_actor_motion_street_melee(r301_street_model->motion_owner, &r301_street_effect) &&
        w(source->bytes + 0x1870) == 0 && w(source->bytes + 0x1874) == 50 &&
        w(source->bytes + 0x1878) == 0x3e && !w(source->bytes + 0x187c) &&
        half(source->bytes + 0x1880) == 0xf0 &&
        !memcmp(source->bytes + 0x1870, source->bytes + 0x1884, 18) && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r301_street_receiver) &&
        r301_street_receiver == &b->player->view && !override_bank && half(take + 0x44) == 0xf0 &&
        half(take + 0x46) == 0x3e && s->pending_damage_kind == 0x3e && w(take + 0x60) == 3 &&
        take_power > 0 && take_power <= INT32_MAX && residual == take_power / 4u &&
        s->pending_damage == (int32_t)(take_power - residual);
    /* 21E904: the same registered transformed child slot owns MD2.
     * Near 1C70 publishes Give37; far 1C44/+8 publishes Give3E.
     * Keep the original Give template and the committed scaled Take separate. */
    const gh_actor_model *r301_devil222_model = b->work->room == 0x301 && source_kind == 0x220 &&
                                                        dependency == 0x222 && stamp == 0xff &&
                                                        source_move == 0x1500 && source->size >= 0x1978 &&
                                                        source->bytes[0x2f6] == 1 && !source->bytes[0x2f7]
                                                    ? gh_enemy_ems_transform_take_model(b->enemies, source)
                                                    : NULL;
    const unsigned r301_devil222_row =
        r301_devil222_model ? gh_r301_devil222_attack_row(r301_devil222_model->motion_owner) : 0;
    gh_title_player_view *r301_devil222_receiver = NULL;
    const int r301_devil222_near = r301_devil222_row == 0x1c70;
    const int r301_devil222_far = r301_devil222_row == 0x1c44;
    const int r301_devil222_take =
        (r301_devil222_near || r301_devil222_far) && r301_devil222_model->work == b->work &&
        r301_devil222_model->enemy_entry->b.init == b->init &&
        source == &r301_devil222_model->enemy_entry->object.view &&
        w(source->bytes + 0x1870) == (r301_devil222_near ? 0x22u : 0xdu) &&
        w(source->bytes + 0x1874) == (r301_devil222_near ? 30u : 60u) &&
        w(source->bytes + 0x1878) == (r301_devil222_near ? 0x37u : 0x3eu) &&
        w(source->bytes + 0x187c) == (r301_devil222_near ? 0u : UINT32_MAX) &&
        half(source->bytes + 0x1880) == (r301_devil222_near ? 0xf0u : 0u) &&
        !memcmp(source->bytes + 0x1870, source->bytes + 0x1884, 18) && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r301_devil222_receiver) &&
        r301_devil222_receiver == &b->player->view &&
        override_bank == (r301_devil222_near ? 0u : UINT32_MAX) &&
        half(take + 0x44) == (r301_devil222_near ? 0xf0u : 0u) &&
        half(take + 0x46) == (r301_devil222_near ? 0x37u : 0x3eu) &&
        s->pending_damage_kind == half(take + 0x46) && w(take + 0x60) == 3 && take_power > 0 &&
        take_power <= INT32_MAX && residual == (r301_devil222_far ? take_power / 4u : 0u) &&
        s->pending_damage == (int32_t)(take_power - residual);
    const int registered_em20_take = r301_street_take || r301_devil222_take ||
                                     (transform && transform->work == b->work &&
                                      transform->enemy_entry->request.dependency_kind == dependency &&
                                      transform->enemy_entry->b.init == b->init &&
                                      (deflect_em20 || (half(take + 0x46) == 0x3e && w(take + 0x60) == 3)));
    const int devil_melee = long_em20 && take_power == 40 && b->work->room == 0x100 &&
                            source->size > 0x1651 && w(source->bytes + 0x1644) == 0x400000u &&
                            source->bytes[0x1651] == 0xff && source_move == 0x1500 &&
                            source->bytes[0x2f6] == 1 && !source->bytes[0x2f7];
    /* 221BD4 sets bank 0, program F0 on the alternate EM20.
    * 221C4C leaves both contact sounds to the default handler. */
    const unsigned combo_phase = source->bytes[0x2f6];
    const int street_combo =
        dependency == 0x221 && b->work->room == 0x101 && !override_bank && half(take + 0x44) == 0xf0;
    /* 21FD50 advances 3 to 4 before 260B30 publishes the last
    * 1C7C contact. Its low SEQ bit still selects the light Give.
    * The ordinary 1C90 to 1CA4 transition has no such contact. */
    const int light_swing = combo_phase == 3 || combo_phase == 5 ||
                            (street_combo && combo_phase == 4 && source->size >= 0x5f8 &&
                             (half(source->bytes + 0x3ac) & 3u) == 1 && w(source->bytes + 0x5f4));
    const int combo_packet =
        source_kind == 0x220 && stamp == 0xff && source->size > 0x1651 &&
        half(source->bytes + 0x2f4) == 0x1600 &&
        (street_combo || (dependency == 0x220 && override_bank == UINT32_MAX && !half(take + 0x44))) &&
        ((light_swing && s->pending_damage_kind == 0x3d && w(take + 0x4c) == 5 && s->pending_damage == 5 &&
          !w(p + 0x160c)) ||
         (combo_phase == 7 && s->pending_damage_kind == 0x3e && w(take + 0x4c) == 10 &&
          s->pending_damage == 8 && w(p + 0x160c) == 2));
    /* The standing and airborne children publish the same combo Give.
    * Resolve the original source through the live extra EMS slot. */
    const gh_actor_model *combo_model = combo_packet && !source->bytes[0x2f7] && w(take + 0x60) == 3 &&
                                                half(take + 0x46) == s->pending_damage_kind
                                            ? gh_enemy_ems_transform_take_model(b->enemies, source)
                                            : NULL;
    const int devil_combo =
        combo_packet &&
        ((b->work->room == 0x100 && w(source->bytes + 0x1644) == 0x400000u &&
          source->bytes[0x1651] == 0xff) ||
         (combo_model && combo_model->work == b->work && combo_model->enemy_entry->b.init == b->init &&
          combo_model->enemy_entry->request.dependency_kind == dependency &&
          (street_combo || combo_model->enemy_entry->request.flags == 0x02000000u ||
           combo_model->enemy_entry->request.flags == 0x400000u ||
           gh_enemy_entry_standing_transform(combo_model->enemy_entry)) &&
          w(source->bytes + 0x1644) == combo_model->enemy_entry->request.flags));
    const int arena_actor = b->work->room == 0x103 && source_kind == 0x204 && source->size > 0x1650 &&
                            source->bytes[0x1650] == 24;
    const int arena_selector15 =
        arena_actor && half(source->bytes + 0x2f4) == 0x1500 && source->bytes[0x2f6] == 1;
    const int arena_attack = arena_selector15 && override_bank == UINT32_MAX && !half(take + 0x44);
    const int arena_short = s->pending_damage_kind == 0x37 && s->pending_damage == 20 && !w(p + 0x160c);
    /* Original EM03 selector15 uses power30 far and power60 close. */
    const int arena_fall = s->pending_damage_kind == 0x3e &&
                           ((w(take + 0x4c) == 30 && s->pending_damage == 23 && w(p + 0x160c) == 7) ||
                            (w(take + 0x4c) == 60 && s->pending_damage == 45 && w(p + 0x160c) == 15));
    const int arena_em00 = dependency == 0x200 && (stamp == 2 || stamp == 3) && arena_short;
    const int arena_em03 = dependency == 0x203 && (stamp == 6 || stamp == 7) && (arena_short || arena_fall);
    const int arena_slide =
        b->work->room == 0x103 && source_kind == 0x204 && dependency == 0x20a &&
        (stamp == 4 || stamp == 5) && source->size > 0x1650 && source->bytes[0x1650] == 24 &&
        half(source->bytes + 0x2f4) == 0x1900 && source->bytes[0x2f6] == 3 && !source->bytes[0x2f7] &&
        s->pending_damage_kind == 0x41 && w(take + 0x4c) == 40 && s->pending_damage == 30 &&
        w(p + 0x160c) == 10 && !override_bank && half(take + 0x44) == 0xf5;
    const int arena_em0a = dependency == 0x20a && (stamp == 4 || stamp == 5) && !source->bytes[0x2f7];
    /* 21D0A0 selects distinct close and long variants of this original short Take. */
    const int arena_em0a_short =
        arena_em0a && (arena_short || (s->pending_damage_kind == 0x37 && w(take + 0x4c) == 15 &&
                                       s->pending_damage == 15 && !w(p + 0x160c)));
    const int arena_em0a_fall = arena_em0a && s->pending_damage_kind == 0x3e && w(take + 0x4c) == 15 &&
                                s->pending_damage == 12 && w(p + 0x160c) == 3;
    const int arena_em0a_f6 =
        arena_selector15 && arena_em0a && arena_short && !override_bank && half(take + 0x44) == 0xf6;
    /* 231AC0's reverse sweep publishes the original fall with no HP damage. */
    const int arena_reverse = arena_actor && arena_em0a && half(source->bytes + 0x2f4) == 0x4400 &&
                              source->bytes[0x2f6] == 1 && s->pending_damage_kind == 0x3e &&
                              !w(take + 0x4c) && !s->pending_damage && !w(p + 0x160c) &&
                              override_bank == UINT32_MAX && !half(take + 0x44);
    /* Original EM14 selector 16 publishes a light strike and a short finisher. */
    const int boss_melee = b->work->room == 0x103 && source_kind == 0x204 && dependency == 0x214 &&
                           !stamp && source->size >= 0x1896 && source->bytes[0x1650] == 15 &&
                           half(source->bytes + 0x2f4) == 0x1600 && source->bytes[0x2f6] == 1 &&
                           !source->bytes[0x2f7] && !w(p + 0x160c) &&
                           ((s->pending_damage_kind == 0x3d && w(source->bytes + 0x1874) == 5 &&
                             override_bank == UINT32_MAX && !half(take + 0x44)) ||
                            (s->pending_damage_kind == 0x37 && w(source->bytes + 0x1888) == 10 &&
                             !override_bank && half(take + 0x44) == 0xf6));
    /* EM15's original 21A538 short Give becomes Take37 after the paired throw. */
    const int em15_short = b->work->room == 0x103 && source_kind == 0x204 && dependency == 0x215 &&
                           stamp == 1 && source->size > 0x1650 && source->bytes[0x1650] == 15 &&
                           half(source->bytes + 0x2f4) == 0x1500 && source->bytes[0x2f6] == 1 &&
                           !source->bytes[0x2f7] && arena_short && w(take + 0x4c) == 20 &&
                           override_bank == UINT32_MAX && !half(take + 0x44);
    /* EM14/15's 23D7D0 deflection passes a zero-power Give49 to Gene. */
    const int boss_deflect = b->work->room == 0x103 && source_kind == 0x204 && stamp < 2 &&
                             dependency == 0x214u + stamp && source->size > 0x1650 &&
                             source->bytes[0x1650] == 15 && half(source->bytes + 0x2f4) == 0x6f00 &&
                             source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] &&
                             s->pending_damage_kind == 0x49 && !w(take + 0x4c) && !s->pending_damage &&
                             !w(p + 0x160c) && override_bank == UINT32_MAX && !half(take + 0x44);
    /* EM14's default 21A654 row transmits the original boosted short Take37. */
    const int em14_short =
        b->work->room == 0x103 && source_kind == 0x204 && dependency == 0x214 && !stamp &&
        source->size >= 0x1896 && source->bytes[0x1650] == 15 && half(source->bytes + 0x2f4) == 0x1500 &&
        source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] && s->pending_damage_kind == 0x37 &&
        w(source->bytes + 0x1870) <= 1 && w(source->bytes + 0x1874) == 20 &&
        w(source->bytes + 0x1878) == 0x37 && w(take + 0x4c) == 30 && s->pending_damage == 30 &&
        !w(p + 0x160c) && override_bank == UINT32_MAX && !half(take + 0x44);
    /* 22FAE0's two original paired kick rows both deliver the shared fall Take. */
    const int boss_kick = b->work->room == 0x103 && source_kind == 0x204 && stamp < 2 &&
                          dependency == 0x214u + stamp && source->size >= 0x1896 &&
                          source->bytes[0x1650] == 15 && half(source->bytes + 0x2f4) == 0x1700 &&
                          source->bytes[0x2f6] == 1 &&
                          (source->bytes[0x2f7] == 1 ||
                           (!source->bytes[0x2f7] && registered_arena_boss_source(b, source, stamp))) &&
                          (w(source->bytes + 0x1870) == 2 || w(source->bytes + 0x1870) == 12) &&
                          w(source->bytes + 0x1874) == 20 && s->pending_damage_kind == 0x3e &&
                          override_bank == UINT32_MAX && !half(take + 0x44) &&
                          ((w(take + 0x4c) == 20 && s->pending_damage == 15 && w(p + 0x160c) == 5) ||
                           (w(take + 0x4c) == 30 && s->pending_damage == 23 && w(p + 0x160c) == 7));
    /* 22D2F0 emits Give3E power30, including the frame that enters phase10.
    * The later flank emits power40. 260C20 can amplify either by half. */
    const unsigned flank_phase = source->bytes[0x2f6];
    const uint32_t flank_take_power = w(take + 0x4c), flank_residual = w(p + 0x160c);
    const int boss_flank =
        b->work->room == 0x103 && source_kind == 0x204 && stamp < 2 && dependency == 0x214u + stamp &&
        source->size >= 0x187c && source->bytes[0x1650] == 15 && half(source->bytes + 0x2f4) == 0x3c00 &&
        !source->bytes[0x2f7] && s->pending_damage_kind == 0x3e && override_bank == UINT32_MAX &&
        !half(take + 0x44) &&
        (((flank_phase == 9 || flank_phase == 10) && !w(source->bytes + 0x1870) &&
          w(source->bytes + 0x1874) == 30 && w(source->bytes + 0x1878) == 0x3e &&
          ((flank_take_power == 30 && s->pending_damage == 23 && flank_residual == 7) ||
           (flank_take_power == 45 && s->pending_damage == 34 && flank_residual == 11))) ||
         (((flank_phase == 11 && !w(source->bytes + 0x1870) && w(source->bytes + 0x1874) == 40 &&
            w(source->bytes + 0x1878) == 0x3e) ||
           (flank_phase >= 13 && flank_phase <= 16)) &&
          ((flank_take_power == 40 && s->pending_damage == 30 && flank_residual == 10) ||
           (flank_take_power == 60 && s->pending_damage == 45 && flank_residual == 15 &&
            w(source->bytes + 0x1874) == 40 && w(source->bytes + 0x1878) == 0x3e))));
    /* 41B950 and 41B968 both dispatch to 109A04. Use the committed
    * Take37/3D power, already scaled at 260C4C, even after the AI advances. */
    const gh_actor_model *em00_take = source_kind == 0x204 && (dependency == 0x200 || dependency == 0x227)
                                          ? gh_enemy_ems_r103_em00_take_model(b->enemies, source)
                                          : NULL;
    const int arena_em00_owner =
        em00_take && em00_take->work == b->work && em00_take->enemy_entry->b.init == b->init;
    /* The EM04 MD1 that lends the 18 motion also issues 6C4's two
    * contacts. The published Take remains live after a selector change. */
    const gh_actor_model *em03_take = source_kind == 0x204 && dependency == 0x203
                                          ? gh_enemy_ems_default_long_grab_model(b->enemies, source)
                                          : NULL;
    const int arena_em03_owner =
        em03_take && em03_take->work == b->work && em03_take->enemy_entry->b.init == b->init;
    /* 109928's original 3E dispatch splits the committed Take power at
    * 1099E0 before calling 12C0F8. 230F20's Give has already been scaled;
    * the registered source may have advanced its AI before this consumer. */
    /* The balcony attack uses the adjacent 3F dispatch with the same
    * quarter retained. Authenticate the exchanged MD0 before accepting it. */
    const int arena_fall_take =
        source_kind == 0x204 &&
        (s->pending_damage_kind == 0x3e ||
         (s->pending_damage_kind == 0x3f && arena_em00_owner && dependency == 0x227)) &&
        half(take + 0x46) == s->pending_damage_kind && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
        !half(take + 0x44) && take_power > 0 && take_power <= INT32_MAX && residual == take_power / 4u &&
        s->pending_damage == (int32_t)(take_power - take_power / 4u) &&
        (arena_em00_owner || arena_em03_owner || registered_arena_boss_source(b, source, stamp));
    /* 37 and 3D both pass the published power intact to 12C0F8.
    * A grab or counter can change the current AI before that call. */
    const int arena_light_take =
        source_kind == 0x204 && (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3d) &&
        half(take + 0x46) == s->pending_damage_kind && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
        !half(take + 0x44) && !residual && s->pending_damage > 0 &&
        (uint32_t)s->pending_damage == take_power &&
        (arena_em00_owner || arena_em03_owner || registered_arena_boss_source(b, source, stamp));
    /* 22360C publishes a zero-power 4A. Both the arena lender and
    * the unarmed pursuit actors use profile 15 before the grab. */
    const int pursuit_capture =
        unarmed && source->size >= 0x1882 && unarmed->work == b->work &&
        unarmed->enemy_entry->b.init == b->init && (dependency == 0x202 || dependency == 0x203) &&
        unarmed->enemy_entry->request.dependency_kind == dependency &&
        (w(source->bytes + 0x16c4) == 2 || (dependency == 0x203 && w(source->bytes + 0x16c4) <= 1));
    const int capture_take = (arena_em03_owner || pursuit_capture) && s->pending_damage_kind == 0x4a &&
                             source->size >= 0x1882 && w(source->bytes + 0x2f4) == 0x00011800 &&
                             w(source->bytes + 0x1870) == 15 && !w(source->bytes + 0x1874) &&
                             w(source->bytes + 0x1878) == 0x4a && w(source->bytes + 0x187c) == UINT32_MAX &&
                             !half(source->bytes + 0x1880) && override_bank == UINT32_MAX &&
                             !half(take + 0x44) && w(take + 0x60) == 3 && half(take + 0x46) == 0x4a &&
                             !take_power && !s->pending_damage && !residual;
    const int arena_hit =
        (arena_em03_owner && capture_take) || (source_kind == 0x204 && registered_em0a_take) ||
        arena_light_take || arena_fall_take ||
        (arena_attack && (arena_em00 || arena_em03 || arena_em0a_short || arena_em0a_fall)) ||
        arena_slide || arena_em0a_f6 || arena_reverse || boss_melee || em15_short || em14_short ||
        boss_deflect || boss_kick || boss_flank;
    const int em14_sphere =
        b->work->room == 0x103 && source_kind == 0x204 && dependency == 0x214 && !stamp &&
        source->size >= 0x1896 && source->bytes[0x1650] == 15 && half(source->bytes + 0x2f4) == 0x1500 &&
        source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] && s->pending_damage_kind == 0x4e &&
        /* 260C20 scales the authored 20 before publishing Give4E.
      * 109928 passes all of it through, including the 16EC bonus. */
        w(source->bytes + 0x1870) == 0x11 && w(source->bytes + 0x1874) == 20 &&
        w(source->bytes + 0x1878) == 0x4e && w(source->bytes + 0x187c) == UINT32_MAX &&
        !half(source->bytes + 0x1880) && half(take + 0x46) == 0x4e && w(take + 0x60) == 3 &&
        s->pending_damage > 0 && (uint32_t)s->pending_damage == take_power && !residual &&
        override_bank == UINT32_MAX && !half(take + 0x44) && registered_arena_boss_source(b, source, stamp);
    /* The timed 21FB34 strike publishes Give3D/15 or Give37/20.
    * 260C20 applies the live scale before Take reads power. */
    const int r200_em1a = dependency == 0x21a && !stamp && w(source->bytes + 0x5f4) == 1;
    const int r200_wave = dependency == 0x201 && (stamp == 6 || stamp == 7) && !w(source->bytes + 0x5f4) &&
                          s->pending_damage_kind == 0x37;
    const int r200_short =
        b->work->room == 0x200 && source_kind == 0x201 && (r200_em1a || r200_wave) &&
        source->size >= 0x1884 && !source->bytes[0x1650] && w(source->bytes + 0x2f4) == 0x00011500u &&
        (!w(source->bytes + 0x1870) || (r200_wave && stamp == 7 && w(source->bytes + 0x1870) == 1)) &&
        w(source->bytes + 0x187c) == UINT32_MAX && !half(source->bytes + 0x1880) &&
        override_bank == UINT32_MAX && !half(take + 0x44) && !residual &&
        s->pending_damage == (int32_t)w(take + 0x4c) &&
        s->pending_damage_kind == w(source->bytes + 0x1878) &&
        ((s->pending_damage_kind == 0x3d && w(source->bytes + 0x1874) == 15 && s->pending_damage == 18) ||
         (s->pending_damage_kind == 0x37 && w(source->bytes + 0x1874) == 20 && s->pending_damage == 24));
    /* 109928 consumes the published Take, not the attacker's current AI
    * parameters. Original 3D is unsplit; 3E queues signed power/4. The
    * canonical room owner authenticates the source once before HP commits. */
    const gh_actor_model *legacy_take_model = gh_enemy_ems_r200_take_model(b->enemies, source);
    const gh_actor_model *take_model = legacy_take_model;
    /* Original109928/260C20 share this published Take class with other
    * recovered cEm00 factories. Preserve legacy MD0..4/arena admission. */
    if (!take_model && source_kind != 0x202 && source_kind != 0x204)
      take_model = gh_enemy_ems_cem00_take_model(b->enemies, source);
    const int registered_r200 =
        take_model && take_model->work == b->work && take_model->enemy_entry->b.init == b->init;
    /* Both are real276-backed owners; keep the distinct0D C1 and
     *published packet certificate separate from the boss15/17 catalogue. */
    const int em60_charge_take=r504_em60_charge_take(s,source);
    const int native276_take = registered_r200 && (r700_native_melee_take(s, take_model, source) ||
                                                   r700_wave_melee_take(s, take_model, source));
    /* Original260B30 16/1A boxes publish37 with CORE F0. The real
    * Take ledger outlives the attacker's mutable C1 and hand parameters. */
    gh_title_player_view *em1f_receiver = NULL;
    const int em1f_take =
        registered_r200 &&
        ((b->work->room == 0x703 && source_kind == 0x21f && dependency == 0x21f &&
          stamp == take_model->enemy_entry->request.entry_number &&
          gh_enemy_entry_is_em1f_combatant(take_model->enemy_entry)) ||
         /*21BC74 publishes the same CORE F0 class with a real EM1E/225 owner. */
         (b->work->room == 0x702 && source_kind == 0x21e && (dependency == 0x225 || dependency == 0x24d) &&
          take_model->enemy_entry->request.object_kind == 0x21e &&
          take_model->enemy_entry->request.dependency_kind == 0x225 &&
          gh_enemy_stage7_is_cem00_entry(&take_model->enemy_entry->request, 0x702)) ||
         /* R701 EM1D/225 shares the CORE F0 Give37 and Give3E receipts.
         *Keep the committed Take ledger authoritative after its C1 changes;
         *the registered own-resource/TXE proof still identifies the sender. */
         (b->work->room == 0x701 && source_kind == 0x21d && (dependency == 0x225 || dependency == 0x24d) &&
          take_model->motion_owner && gh_r701_em25_attack_binding(&take_model->motion_owner->b))) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &em1f_receiver) &&
        em1f_receiver == &b->player->view && w(take + 0x60) == 3 &&
        half(take + 0x46) == s->pending_damage_kind &&
        (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3e) && !override_bank &&
        half(take + 0x44) == 0xf0 && take_power > 0 && take_power <= INT32_MAX &&
        residual == (s->pending_damage_kind == 0x3e ? take_power / 4u : 0u) &&
        s->pending_damage == (int32_t)(take_power - residual);
    /* 21D75C/21D828 publish the EM79 short right-hand Give3E.
    * 109928 retains a quarter of the scaled, committed Take power. */
    gh_title_player_view *em79_receiver = NULL;
    const int em79_ordinary_take =
        registered_r200 && b->work->room == 0x804 && source_kind == 0x279 && dependency == 0x279 &&
        !stamp && take_model->enemy_entry->request.object_kind == 0x279 &&
        take_model->enemy_entry->request.dependency_kind == 0x279 &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &em79_receiver) &&
        em79_receiver == &b->player->view && w(take + 0x60) == 3 &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
        /* 21D75C/828 use F6, 22FEC0 uses F5. Profile 1B's third Give
        * publishes 45. 109928 retains no power for a 37 Take. */
        /*221684's37/3E gives use default bank and no impact override. */
        ((override_bank == UINT32_MAX && !half(take + 0x44) &&
          (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3e)) ||
         (!override_bank && ((half(take + 0x44) == 0xf6 &&
                              (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3e)) ||
                             (half(take + 0x44) == 0xf5 &&
                              (s->pending_damage_kind == 0x43 || s->pending_damage_kind == 0x45 ||
                               s->pending_damage_kind == 0x3e))))) &&
        residual == (s->pending_damage_kind == 0x37 ? 0u : take_power / 4u) &&
        s->pending_damage == (int32_t)(take_power - residual);
    /*234AC8's real2030 Give40/12/3A uses CORE112. 260B30 has
    *already committed the scaled power;3A is unsplit in109928. */
    const int em79_take =
        em79_ordinary_take ||
        (registered_r200 && take_model->motion_owner && gh_r804_side4a_pair(take_model->motion_owner) &&
         source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
         b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &em79_receiver) &&
         em79_receiver == &b->player->view && !override_bank && half(take + 0x44) == 0x112 &&
         w(take + 0x60) == 3 && half(take + 0x46) == 0x3a && s->pending_damage_kind == 0x3a &&
         take_power > 0 && take_power <= INT32_MAX && !residual &&
         s->pending_damage == (int32_t)take_power);
    gh_title_player_view *r704_receiver = NULL;
    const int r704_take =
        registered_r200 && gh_enemy_r704_model(take_model) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r704_receiver) &&
        r704_receiver == &b->player->view && w(take + 0x60) == 3 &&
        half(take + 0x46) == s->pending_damage_kind && !override_bank &&
        /*21E3A0's six original rows publish CORE F0 Give37 (40/80)
        *or Give3E (80);37DC's independent second hit is Give3E/120.
        *230B90 also publishes Give3E/80 (3908 CORE123,380C F0),
        *and229D08 publishes Give3E/40 F0.109928 leaves37 unsplit;
        *1099E0 retains3E power/4. Authenticate the committed Take,
        *whose producer can already have selected its next own C1. */
        ((s->pending_damage_kind == 0x37 && half(take + 0x44) == 0xf0 &&
          (take_power == 40 || take_power == 80) && !residual &&
          s->pending_damage == (int32_t)take_power) ||
         (s->pending_damage_kind == 0x3e &&
          ((half(take + 0x44) == 0xf0 && (take_power == 40 || take_power == 80 || take_power == 120)) ||
           (half(take + 0x44) == 0x123 && take_power == 80)) &&
          residual == take_power / 4u && s->pending_damage == (int32_t)(take_power - residual)));
    const int r200_em0c =
        registered_r200 && take_model->enemy_entry->request.dependency_kind == 0x20c && take_power > 0 &&
        take_power <= INT32_MAX && (w(take + 0x60) & 1u) && half(take + 0x46) == s->pending_damage_kind &&
        ((s->pending_damage_kind == 0x37 && !override_bank && half(take + 0x44) == 0xf0 && !residual &&
          take_power > 0 && take_power <= INT32_MAX && s->pending_damage == (int32_t)take_power) ||
         (s->pending_damage_kind == 0x3d && override_bank == UINT32_MAX && !half(take + 0x44) &&
          !residual && s->pending_damage == (int32_t)w(take + 0x4c)) ||
         (s->pending_damage_kind == 0x3e && !override_bank && half(take + 0x44) == 0xf0 &&
          (int32_t)residual == (int32_t)w(take + 0x4c) / 4 &&
          s->pending_damage == (int32_t)w(take + 0x4c) - (int32_t)residual));
    /* Original41B950/41B968 both pass37/3D intact through109A04.
    * Default, EM1A and exchanged TXE producers share this published class;
    * current AI/timer/parameters may already differ from the retained Give.
    * The EMS owner authenticates the actual runtime/resource allocation. */
    /* The R301 and R603 crew publish the scaled 2218 or DB0 Give.
    * Both hit kinds are delivered intact by 109928. */
    const int mixed_take =
        registered_r200 &&
        (b->work->room == 0x603 ||
         (b->work->room == 0x301 && source_kind == 0x270 && stamp < 5 && take_model->part_count == 37 &&
          take_model->enemy_entry->resource.file_extent_known &&
          take_model->enemy_entry->resource.file_extent == 5085312u)) &&
        dependency >= 0x270 && dependency <= 0x274 &&
        source_kind == take_model->enemy_entry->request.object_kind &&
        source == &take_model->enemy_entry->object.view &&
        gh_enemy_mixed_matches_runtime(&take_model->enemy_entry->request, b->work->room, dependency) &&
        w(take + 0x60) == 3 && half(take + 0x46) == s->pending_damage_kind && take_power > 0 &&
        take_power <= INT32_MAX && !residual && s->pending_damage == (int32_t)take_power &&
        ((s->pending_damage_kind == 0x38 && !override_bank && half(take + 0x44) == 0x112) ||
         (s->pending_damage_kind == 0x37 && override_bank == 1 && half(take + 0x44) == 0x20));
    int r200_default_take = 0;
    if (registered_r200 && override_bank == UINT32_MAX && !half(take + 0x44) && (w(take + 0x60) & 1u) &&
        half(take + 0x46) == s->pending_damage_kind) {
      const uint32_t producer = take_model->enemy_entry->request.dependency_kind;
      const uint32_t power = w(take + 0x4c);
      if (power > 0 && power <= INT32_MAX) {
        const int light = s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3d;
        const int heavy = producer == dependency && (producer == 0x202 || (!legacy_take_model)) &&
                          s->pending_damage_kind == 0x3e;
        const uint32_t retained = heavy ? power / 4u : 0u;
        r200_default_take =
            (light || heavy) && residual == retained && s->pending_damage == (int32_t)(power - retained);
      }
    }
    /* 21D8D0 and 21F9D8 publish CORE 111 from the R203 leader.
    * 260B30 has already scaled the power. 109928 retains a quarter
    * only for 3E. The producer can change clips before PL00 sees Take. */
    gh_title_player_view *r702_weapon_receiver = NULL;
    const int r204_3b7_take=registered_r200&&r204_3b7_player_take(s,take_model,source);
    const int r702_weapon_take = r204_3b7_take ||
        (registered_r200 && take_model->motion_owner &&
        gh_r702_armed_binding(&take_model->motion_owner->b) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r702_weapon_receiver) &&
        r702_weapon_receiver == &b->player->view && !override_bank &&
        (half(take + 0x44) == 0x111 || half(take + 0x44) == 0x140) && w(take + 0x60) == 3 &&
        (s->pending_damage_kind == 0x3a || s->pending_damage_kind == 0x3b) &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
        !residual && s->pending_damage == (int32_t)take_power);
    /* 21A538 commits the scaled Give from EM24, EM26 and EM4F. 109928 keeps no residual. */
    /* EM76 MD2 and EM1D MD2 deliver the same original EM26 F0 Give37.
    * The attack pair binds its model, resource, room, stamp and playback. */
    const int em26 = registered_r200 && (source_kind == 0x21d || source_kind == 0x276) &&
                     take_model->enemy_entry->request.object_kind == source_kind && dependency == 0x226 &&
                     gh_r701_em26_attack_pair(take_model->motion_owner);
    const gh_actor_motion *em4f =
        registered_r200 && source_kind == 0x24f && gh_r805_em4f_attack_pair(take_model->motion_owner)
            ? take_model->motion_owner
            : NULL;
    const int em11 = registered_r200 && source_kind == 0x211 && dependency == 0x211 &&
                     gh_r605_em11_attack_pair(take_model->motion_owner);
    const int em4f_combo = em4f && em4f->motion.offset == w(em4f->b.resource + 0x1f00);
    /*232790 commits raw20/Give37 with no override cue.260B30 has
     *already scaled Take;109928 retains the whole committed amount. */
    gh_title_player_view *r700_wide_receiver = NULL;
    const int r700_em24_wide_take =
        registered_r200 && take_model->motion_owner && source_kind == 0x276 && dependency == 0x224 &&
        source == &take_model->enemy_entry->object.view &&
        gh_r700_em24_wide45_clip(take_model->motion_owner) && !w(source->bytes + 0x1870) &&
        w(source->bytes + 0x1874) == 20 && w(source->bytes + 0x1878) == 0x37 &&
        w(source->bytes + 0x187c) == UINT32_MAX && !half(source->bytes + 0x1880) &&
        !memcmp(source->bytes + 0x1870, source->bytes + 0x1884, 18) && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r700_wide_receiver) &&
        r700_wide_receiver == &b->player->view && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
        !half(take + 0x44) && s->pending_damage_kind == 0x37 && half(take + 0x46) == 0x37 &&
        take_power > 0 && take_power <= INT32_MAX && !residual && s->pending_damage == (int32_t)take_power;
    gh_title_player_view *r204_md0_receiver = NULL;
    const int r204_md0_take =
        registered_r200 && take_model->motion_owner &&
        gh_stage2_md0_attack_bound(take_model->motion_owner) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r204_md0_receiver) &&
        r204_md0_receiver == &b->player->view && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
        !half(take + 0x44) && s->pending_damage_kind == 0x37 && half(take + 0x46) == 0x37 &&
        take_power > 0 && take_power <= INT32_MAX && !residual && s->pending_damage == (int32_t)take_power;
    gh_title_player_view *r204_far_receiver = NULL;
    const uint32_t r204_far_residual = s->pending_damage_kind == 0x3f ? take_power / 4u : 0;
    const int r204_far_take =
        registered_r200 && take_model->motion_owner &&
        gh_r204_far_exchange_attack_bound(take_model->motion_owner) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r204_far_receiver) &&
        r204_far_receiver == &b->player->view && w(take + 0x60) == 3 && override_bank == UINT32_MAX &&
        !half(take + 0x44) && half(take + 0x46) == s->pending_damage_kind &&
        (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3f) && take_power > 0 &&
        take_power <= INT32_MAX && residual == r204_far_residual &&
        s->pending_damage == (int32_t)(take_power - r204_far_residual);
    /* Original220414..220474: native229's6C4 owns two unsounded
     * Give rows,3D/5 then3E/10.260B30 already scales the published Take;
     *109928 retains exactly one quarter only for the3E fall. */
    gh_title_player_view *r301_receiver = NULL;
    const gh_actor_motion *r301_combo = registered_r200 ? take_model->motion_owner : NULL;
    const int r301_cannon_take =
        r301_combo && b->work->room == 0x301 && source_kind == 0x270 && dependency == 0x229 &&
        (stamp == 8 || stamp == 9) && gh_r301_cannon_attack_resource(&r301_combo->b) &&
        take_model->enemy_entry->b.work == b->work && take_model->enemy_entry->b.init == b->init &&
        source == &take_model->enemy_entry->object.view && source_move == 0x1600 &&
        source->size >= 0x1896 && source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] &&
        gh_r205_carrier_combo_row(r301_combo) == 0x6c4 && !w(source->bytes + 0x1870) &&
        w(source->bytes + 0x1874) == 5 && w(source->bytes + 0x1878) == 0x3d &&
        w(source->bytes + 0x187c) == UINT32_MAX && !half(source->bytes + 0x1880) &&
        !w(source->bytes + 0x1884) && w(source->bytes + 0x1888) == 10 &&
        w(source->bytes + 0x188c) == 0x3e && w(source->bytes + 0x1890) == UINT32_MAX &&
        !half(source->bytes + 0x1894) && b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r301_receiver) && r301_receiver == &b->player->view &&
        override_bank == UINT32_MAX && !half(take + 0x44) && w(take + 0x60) == 3 &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
        (s->pending_damage_kind == 0x3d || s->pending_damage_kind == 0x3e) &&
        residual == (s->pending_damage_kind == 0x3e ? take_power / 4u : 0u) &&
        s->pending_damage == (int32_t)(take_power - residual);
    const gh_enemy_actor *r301_sweeper =
        registered_r200 ? (const gh_enemy_actor *)(const void *)take_model->enemy_entry : NULL;
    gh_title_player_view *r301_sweep_receiver = NULL, *r301_give_owner = NULL;
    const gh_hitarea_object *r301_give = r301_sweeper ? &r301_sweeper->hitareas.units[4] : NULL;
    /*260B30 has already applied the original attack multiplier. Consume
     *the actual published Give3B/CORE111, preserving its whole committed
     *power and ordinary PL00 fall reaction, rather than substituting60. */
    const int r301_368_take =
        r301_sweeper && source == &take_model->enemy_entry->object.view &&
        gh_r301_armed47_bound(take_model->motion_owner) && w(source->bytes + 0x1870) == 0x13 &&
        w(source->bytes + 0x1874) == 60 && w(source->bytes + 0x1878) == 0x3b &&
        !w(source->bytes + 0x187c) && half(source->bytes + 0x1880) == 0x111 &&
        !memcmp(source->bytes + 0x1870, source->bytes + 0x1884, 18) && r301_sweeper->hitareas.created[4] &&
        !r301_give->fallback && r301_give->bytes && r301_give->size >= 0x50 &&
        !gh_hitarea_object_actor(r301_give, &r301_give_owner) && r301_give_owner == source &&
        half(r301_give->bytes + 0x46) == 0x3b && half(r301_give->bytes + 0x44) == 0x111 &&
        !w(r301_give->bytes + 0x40) && w(r301_give->bytes + 0x4c) == take_power &&
        b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r301_sweep_receiver) &&
        r301_sweep_receiver == &b->player->view && w(take + 0x60) == 3 && !override_bank &&
        half(take + 0x44) == 0x111 && s->pending_damage_kind == 0x3b && half(take + 0x46) == 0x3b &&
        take_power > 0 && take_power <= INT32_MAX && !residual && s->pending_damage == (int32_t)take_power;
    const int r301_368_combo_take =
        r301_sweeper && source == &take_model->enemy_entry->object.view &&
        gh_r301_armed16_row(take_model->motion_owner) && w(source->bytes + 0x1870) == 0x13 &&
        w(source->bytes + 0x1874) == 20 && w(source->bytes + 0x1878) == 0x3a &&
        !w(source->bytes + 0x187c) && half(source->bytes + 0x1880) == 0x111 &&
        w(source->bytes + 0x1884) == 0x12 && w(source->bytes + 0x1888) == 40 &&
        w(source->bytes + 0x188c) == 0x3b && !w(source->bytes + 0x1890) &&
        half(source->bytes + 0x1894) == 0x111 && r301_sweeper->hitareas.created[4] &&
        !r301_give->fallback && r301_give->bytes && r301_give->size >= 0x50 &&
        !gh_hitarea_object_actor(r301_give, &r301_give_owner) && r301_give_owner == source &&
        half(r301_give->bytes + 0x46) == s->pending_damage_kind && half(r301_give->bytes + 0x44) == 0x111 &&
        !w(r301_give->bytes + 0x40) && w(r301_give->bytes + 0x4c) == take_power &&
        b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r301_sweep_receiver) &&
        r301_sweep_receiver == &b->player->view && w(take + 0x60) == 3 && !override_bank &&
        half(take + 0x44) == 0x111 && (s->pending_damage_kind == 0x3a || s->pending_damage_kind == 0x3b) &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
        !residual && s->pending_damage == (int32_t)take_power;
    int stage78_melee_take = r301_368_combo_take || r301_368_take || r301_cannon_take ||
                             r700_em24_wide_take || r204_md0_take || r204_far_take;
    if (!r700_em24_wide_take && registered_r200 && take_model->motion_owner &&
        (em11 || em4f || em26 || gh_r702_em24_binding(&take_model->motion_owner->b) ||
         /*Original437150[224-202] ->21C2A4 is shared by R700's real
         *EM76/MD1 tower guards. The already committed260B30 Take keeps its
         *scaled power; use the same37/CORE FF or no-cue consumer below.*/
         (source_kind == 0x276 && dependency == 0x224 &&
          gh_r700_em24_recovery_binding(&take_model->motion_owner->b) &&
          !take_model->motion_owner->start_frame_bits && take_model->motion_owner->blend_frames == 10 &&
          source->bytes[0x17c3] <= 1 && take_model->motion_owner->flags == 2u * source->bytes[0x17c3] &&
          gh_actor_motion_matches_enemy_call(take_model->enemy_entry, take_model->motion_owner, 2, 1, 0)) ||
         /*R701's original EM1D/224 shares21C2A4,18C4/18D0 CORE FF
         *and1610 no-cue Give37 with the R702 EM24 receiver below. */
         (source_kind == 0x21d && dependency == 0x224 &&
          take_model->enemy_entry->request.dependency_kind == 0x224 &&
          gh_r701_em1d_binding(&take_model->motion_owner->b))) &&
        source == &take_model->enemy_entry->object.view && source_move == 0x1500 &&
        source->bytes[0x2f6] == 1 && b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r702_weapon_receiver) &&
        r702_weapon_receiver == &b->player->view && w(take + 0x60) == 3 &&
        (s->pending_damage_kind == 0x37 || (em4f_combo && s->pending_damage_kind == 0x3d)) &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
        !residual && s->pending_damage == (int32_t)take_power) {
      const gh_actor_motion *motion = take_model->motion_owner;
      const int hand = !override_bank && half(take + 0x44) == 0xff;
      const uint8_t *raw = motion->b.resource;
      const unsigned row = hand ? (source->bytes[0x2f7] ? 0x18d0u : 0x18c4u) : 0x1610u;
      stage78_melee_take = em11 || em26 || em4f
                               ? (!override_bank && half(take + 0x44) == 0xf0)
                               : (hand || (override_bank == UINT32_MAX && !half(take + 0x44))) &&
                                     motion->motion.offset == w(raw + row) &&
                                     (motion->sequence_offset == w(raw + row + 4) ||
                                      motion->sequence_offset == w(raw + row + 8));
    }
    int r702_md2_take = 0;
    gh_title_player_view *r702_md2_receiver = NULL;
    /*MD4's20D shares21CD78 with20A. 260B30 already committed scaled
    * power;109928 alone splits fall damage. The producer may leave15. */
    if (registered_r200 && take_model->motion_owner && gh_r702_md2_binding(&take_model->motion_owner->b) &&
        source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
        b->take_object->group == 2 && !gh_hitarea_object_actor(b->take_object, &r702_md2_receiver) &&
        r702_md2_receiver == &b->player->view && w(take + 0x60) == 3 &&
        half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX) {
      for (unsigned i = 0; i < sizeof(em0a_classes) / sizeof(em0a_classes[0]); i++) {
        const uint32_t kept = em0a_classes[i].split ? take_power / 4u : 0;
        if (s->pending_damage_kind == em0a_classes[i].kind && override_bank == em0a_classes[i].bank &&
            half(take + 0x44) == em0a_classes[i].cue && residual == kept &&
            s->pending_damage == (int32_t)(take_power - kept))
          r702_md2_take = 1;
      }
    }
    /*21B660/21B354 and21B31C emit unsounded Give3E on the original
    *registered R701216/22A lender.109928/1099E0 split the committed
    *scaled power into immediate3/4 and residual1/4; never rescale it. */
    gh_title_player_view *r701_em2a_receiver = NULL;
    const gh_actor_motion *r701_em2a_motion = registered_r200 ? take_model->motion_owner : NULL;
    const int r701_em2a_take =
        r701_em2a_motion && source_kind == 0x21d && gh_r701_em1d_binding(&r701_em2a_motion->b) &&
        (dependency == 0x216 || dependency == 0x22a) && source_move == 0x1500 &&
        source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] &&
        source == &take_model->enemy_entry->object.view &&
        gh_actor_motion_matches_enemy_call(take_model->enemy_entry, r701_em2a_motion, 2, 1, 0) &&
        r701_em2a_motion->blend_frames == 10 &&
        (gh_r702_pair(&r701_em2a_motion->b, r701_em2a_motion->motion.offset,
                      r701_em2a_motion->sequence_offset, 0x69c) ||
         (dependency == 0x216 && gh_r702_pair(&r701_em2a_motion->b, r701_em2a_motion->motion.offset,
                                              r701_em2a_motion->sequence_offset, 0x6b0))) &&
        b->take_object->state == b->init && b->take_object->group == 2 &&
        !gh_hitarea_object_actor(b->take_object, &r701_em2a_receiver) &&
        r701_em2a_receiver == &b->player->view && override_bank == UINT32_MAX && !half(take + 0x44) &&
        w(take + 0x60) == 3 && s->pending_damage_kind == 0x3e && half(take + 0x46) == 0x3e &&
        take_power > 0 && take_power <= INT32_MAX && residual == take_power / 4u &&
        s->pending_damage == (int32_t)(take_power - residual);
    const uint32_t em0b_residual =
        (s->pending_damage_kind == 0x3e || (dependency == 0x21c && s->pending_damage_kind == 0x45))
            ? take_power / 4u
            : 0;
    gh_title_player_view *em0b_receiver = NULL;
    /* 220788/2207A8 publish EM1C's Give3D/3E with CORE F5.
    * Share the already scaled, retained Take path with EM0B CORE111;
    * the producer may change C1 before this receiver consumes its hit. */
    /* 229268 issues a zero-power 4C guard break. Verify its actual
    * attacker and the player's retained contact before using the
    * ordinary 109A10 zero-power and 41BAF0 reaction paths. */
    const gh_actor_motion *guard_motion = registered_r200 ? take_model->motion_owner : NULL;
    const int em08_guard =
        b->work->room == 0x203 && source_kind == 0x206 && dependency == 0x208 && stamp == 1 &&
        source->size >= 0x1882 && w(source->bytes + 0x2f4) == 0x12d00 && guard_motion &&
        guard_motion->b.model == take_model && gh_actor_motion_r203_em08_binding(&guard_motion->b) &&
        source == &take_model->enemy_entry->object.view &&
        gh_actor_motion_matches_enemy_call(take_model->enemy_entry, guard_motion, 2, 1, 0) &&
        !guard_motion->start_frame_bits && !guard_motion->flags && guard_motion->blend_frames == 10 &&
        guard_motion->motion.offset == w(guard_motion->b.resource + 0x1e7c) &&
        guard_motion->sequence_offset == w(guard_motion->b.resource + 0x1e80) &&
        w(source->bytes + 0x1870) == 0x10 && !w(source->bytes + 0x1874) &&
        w(source->bytes + 0x1878) == 0x4c && w(source->bytes + 0x187c) == UINT32_MAX &&
        !half(source->bytes + 0x1880) && b->take_object->state == b->init &&
        !gh_hitarea_object_actor(b->take_object, &em0b_receiver) && em0b_receiver == &b->player->view &&
        override_bank == UINT32_MAX && !half(take + 0x44) && w(take + 0x60) == 3 &&
        s->pending_damage_kind == 0x4c && half(take + 0x46) == 0x4c && !take_power && !residual &&
        !s->pending_damage;
    const int r203_melee =
        em08_guard ||
        (registered_r200 && take_model->enemy_entry->request.dependency_kind == dependency &&
         take_model->enemy_entry->request.object_kind == source_kind &&
         ((b->work->room == 0x203 && source_kind == 0x206 &&
           gh_enemy_stage2_is_cem00_entry(&take_model->enemy_entry->request, b->work->room)) ||
          (b->work->room == 0x803 && source_kind == 0x244 && dependency == 0x21c && stamp == 2 &&
           gh_enemy_mixed_matches_runtime(&take_model->enemy_entry->request, 0x803, dependency))) &&
         source == &take_model->enemy_entry->object.view && b->take_object->state == b->init &&
         !gh_hitarea_object_actor(b->take_object, &em0b_receiver) && em0b_receiver == &b->player->view &&
         !override_bank && w(take + 0x60) == 3 &&
         ((!stamp && dependency == 0x20b && half(take + 0x44) == 0x111 &&
           (s->pending_damage_kind == 0x37 || s->pending_damage_kind == 0x3c ||
            s->pending_damage_kind == 0x3e)) ||
          (stamp == 2 && dependency == 0x21c && half(take + 0x44) == 0xf5 &&
           (s->pending_damage_kind == 0x3d || s->pending_damage_kind == 0x3e ||
            s->pending_damage_kind == 0x45))) &&
         half(take + 0x46) == s->pending_damage_kind && take_power > 0 && take_power <= INT32_MAX &&
         residual == em0b_residual && s->pending_damage == (int32_t)(take_power - em0b_residual));
    if (!em60_charge_take && !native276_take && !r701_em2a_take && !r203_melee && !r702_md2_take && !r702_weapon_take && !stage78_melee_take &&
        source_kind != 0x202 && !registered_deflect && !arena_hit && !em14_sphere &&
        !registered_em20_take && !devil_melee && !devil_combo && !em50_strike && !r200_short &&
        !r200_em0c && !r200_default_take && !mixed_take && !em1f_take && !em79_take && !r704_take) {
#ifdef GH_NATIVE_STARTUP_QA
    fprintf(stderr,"QA_PLAYER_TAKE_REJECT {\"pc\":\"0012C0F8\",\"room\":%u,\"stamp\":%u,"
        "\"source_kind\":%u,\"dependency\":%u,\"source_move\":%u,\"phase\":%u,"
        "\"registered_r200\":%u,\"take_flags\":%u,\"take_kind\":%u,\"take_power\":%u,"
        "\"take_bank\":%u,\"take_cue\":%u,\"residual\":%u}\n",
        (unsigned)b->work->room,stamp,source_kind,(unsigned)dependency,source_move,
        (unsigned)source->bytes[0x2f6],(unsigned)registered_r200,(unsigned)w(take+0x60),
        (unsigned)half(take+0x46),(unsigned)w(take+0x4c),(unsigned)override_bank,
        (unsigned)half(take+0x44),(unsigned)residual);
#endif
    return fail(s,0x12c0f8,GH_PLAYER_FRAME_UNSUPPORTED);
   }
   const int em0a_story=source->size>=0x16c8&&b->work->room==0x102&&stamp==2&&
     source->bytes[0x1650]==5&&!w(source->bytes+0x16c4)&&!source->bytes[0x2f7];
   const int em0a_opening=source->size>0x1650&&b->work->room==0x100&&!stamp&&source->bytes[0x1650]==3;
   const int em0a_override=dependency==0x20a&&(em0a_opening||em0a_story)&&source->bytes[0x2f4]==0&&
     source->bytes[0x2f5]==0x15&&source->bytes[0x2f6]==1&&
     (s->pending_damage_kind==0x37||(em0a_story&&s->pending_damage_kind==0x3c))&&
     s->pending_damage==20&&!override_bank&&half(take+0x44)==0xf6;
   const unsigned cue=half(take+0x44);
   /* Original 21D1C0 face-kick Give is shape0/power20/kind3E with CORE F6. */
   const int west_em0a_face_kick=em0a_opening&&dependency==0x20a&&source->size>=0x1884&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     !w(source->bytes+0x1870)&&w(source->bytes+0x1874)==20&&w(source->bytes+0x1878)==0x3e&&
     !override_bank&&cue==0xf6&&w(take+0x4c)==20&&s->pending_damage_kind==0x3e&&
     s->pending_damage==15&&residual==5;
   const int em0a_wide=em0a_story&&dependency==0x20a&&half(source->bytes+0x2f4)==0x4500&&
     source->bytes[0x2f6]==1&&!override_bank&&cue==0xf6&&s->pending_damage_kind==0x42&&
     w(take+0x4c)==20&&s->pending_damage==15&&residual==5;
   const int weapon_take=registered_weapon_take(s,source,take,residual);
   if (override_bank != UINT32_MAX && !em60_charge_take && !native276_take && !r702_md2_take &&
       !r702_weapon_take && !stage78_melee_take && !r203_melee && !devil_combo && !registered_em20_take &&
       !registered_em0a_take && !boss_melee && !em0a_override && !arena_slide && !arena_em0a_f6 &&
       !em0a_wide && !west_em0a_face_kick && !weapon_take && !em50_strike &&
       !r200_em0c && !mixed_take && !em1f_take && !em79_take && !r704_take)
     return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
   const int stamp8_attack=b->work->room==0x100&&dependency==0x200&&stamp==8&&
     source->size>0x1650&&source->bytes[0x1650]==5&&source->bytes[0x2f4]==0&&
     source->bytes[0x2f5]==0x15&&source->bytes[0x2f6]==1;
   /* The original AT2 EM00 and EM03 close strikes share this short Take. */
   const int formation_strike=b->work->room==0x100&&
     ((dependency==0x200&&stamp==3)||(dependency==0x203&&stamp==5))&&
     source->size>=0x16c8&&source->bytes[0x1650]==2&&w(source->bytes+0x16c4)==6&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     override_bank==UINT32_MAX&&!cue&&w(take+0x4c)==20&&!w(p+0x160c);
   /* The unarmed AT02 and AT03 actors use the original selector-15 Give table. */
   const uint32_t home_mode=source->size>=0x16c8?w(source->bytes+0x16c4):UINT32_MAX;
   const int at2_strike=home_mode==2&&
     ((dependency==0x202&&stamp==29)||(dependency==0x203&&stamp==30));
   const int at3_strike=!home_mode&&dependency==0x202&&stamp==32;
   const int wave_strike=b->work->room==0x100&&(at2_strike||at3_strike)&&
     !source->bytes[0x1650]&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     override_bank==UINT32_MAX&&!cue;
   /* West's EM03 patrol uses the same 21A538 Give rows as the AT02 actor. */
   const int patrol_strike=b->work->room==0x100&&dependency==0x203&&stamp==11&&
     source->size>=0x16c8&&source->bytes[0x1650]==5&&w(source->bytes+0x16c4)==6&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     override_bank==UINT32_MAX&&!cue;
   const int at3_em00_short=b->work->room==0x100&&dependency==0x200&&stamp==31&&
     !home_mode&&!source->bytes[0x1650]&&(source_move==0x7000||source_move==0x1500)&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     w(take+0x4c)==20&&!w(p+0x160c);
   const int close_enemy=(dependency==0x203&&stamp==19)||(dependency==0x200&&stamp==20)||
     formation_strike||at3_em00_short||
     ((wave_strike||patrol_strike)&&w(take+0x4c)==20&&!w(p+0x160c));
   const int r105=b->work->room==0x105&&source->size>0x1650&&!source->bytes[0x1650];
   /* R105's original EM00 and EM27 selector15 rows use the shared short hit. */
   const int original_em27_short_hit=dependency==0x227&&source->size>0x1650&&
     ((b->work->room==0x102&&stamp==4&&!source->bytes[0x1650])||
      (b->work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(stamp)&&source->bytes[0x1650]==6))&&
     half(source->bytes+0x2f4)==0x1500&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     s->pending_damage_kind==0x37&&s->pending_damage==30&&!residual;
   const int r105_short_hit=r105&&s->pending_damage_kind==0x37&&
     ((dependency==0x200&&stamp==0&&s->pending_damage==20)||
      (dependency==0x227&&stamp==2&&s->pending_damage==30));
   /* EM27 selector16 publishes two Give rows with different Take reactions. */
   const int em27_selector16=r105&&dependency==0x227&&stamp==2&&
     source->bytes[0x2f4]==0&&source->bytes[0x2f5]==0x16&&source->bytes[0x2f6]==1;
   const int r105_combo_hit=em27_selector16&&
     ((s->pending_damage_kind==0x3d&&s->pending_damage==7)||
      (s->pending_damage_kind==0x37&&s->pending_damage==15));
   const int original_em27_combo_hit=dependency==0x227&&source->size>0x1650&&
     ((b->work->room==0x102&&stamp==4&&!source->bytes[0x1650])||
      (b->work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(stamp)&&source->bytes[0x1650]==6))&&
     half(source->bytes+0x2f4)==0x1600&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     !residual&&((s->pending_damage_kind==0x3d&&s->pending_damage==7)||
                 (s->pending_damage_kind==0x37&&s->pending_damage==15));
   const int opening_em03_combo=dependency==0x203&&stamp==19&&source->size>0x1650;
   /* The original 21FD50 light Give row is shared by EM02 and EM03. */
   const int west_combo=b->work->room==0x100&&(at3_strike||opening_em03_combo)&&
     !source->bytes[0x1650]&&half(source->bytes+0x2f4)==0x1600&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     ((s->pending_damage_kind==0x3d&&w(take+0x4c)==5&&s->pending_damage==5&&!residual)||
      (at3_strike&&s->pending_damage_kind==0x3e&&w(take+0x4c)==10&&
       s->pending_damage==8&&residual==2));
   /* The original 230F20 Give splits power 30 into 23 and 7. */
   const int at2_formation_owner=stamp==3&&source->size>=0x16c8&&
     source->bytes[0x1650]==2&&w(source->bytes+0x16c4)==6;
   const int opening_formation_owner=stamp==20&&source_kind==0x202&&source->size>=0x1896&&
     !source->bytes[0x1650]&&!w(source->bytes+0x16c4)&&w(source->bytes+0x5f4)==1&&
     w(source->bytes+0x1870)==2&&w(source->bytes+0x1874)==30&&w(source->bytes+0x1878)==0x3e&&
     w(source->bytes+0x187c)==UINT32_MAX&&!half(source->bytes+0x1880)&&
     !memcmp(source->bytes+0x1870,source->bytes+0x1884,18)&&w(take+0x60)==3;
   const int west_formation_fall=b->work->room==0x100&&dependency==0x200&&
     (at2_formation_owner||opening_formation_owner)&&
     half(source->bytes+0x2f4)==0x4200&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     override_bank==UINT32_MAX&&!cue&&s->pending_damage_kind==0x3e&&
     w(take+0x4c)==30&&s->pending_damage==23&&residual==7;
   const int west_em02_capture=b->work->room==0x100&&source->size>=0x16c8&&
     ((dependency==0x202&&
       ((stamp==4&&source->bytes[0x1650]==2&&w(source->bytes+0x16c4)==6)||
        (!source->bytes[0x1650]&&((stamp==29&&w(source->bytes+0x16c4)==2)||at3_strike))))||
      (dependency==0x203&&stamp==19&&!source->bytes[0x1650]))&&
     half(source->bytes+0x2f4)==0x1800&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     override_bank==UINT32_MAX&&!cue&&s->pending_damage_kind==0x4a&&
     !w(take+0x4c)&&!s->pending_damage&&!residual;
   /* The two original EM03 kind3E rows split power30 and power60. */
   const int em03_fall=r105&&dependency==0x203&&stamp==1&&s->pending_damage_kind==0x3e&&
     ((s->pending_damage==23&&residual==7)||(s->pending_damage==45&&residual==15));
   const int at3_em00_timed=b->work->room==0x100&&dependency==0x200&&stamp==31&&
     !home_mode&&!source->bytes[0x1650]&&source_move==0x1500&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     w(take+0x4c)==15&&!residual;
   const int r100_em00_strike=b->work->room==0x100&&source_kind==0x202&&dependency==0x200&&
     source->size>=0x1884&&(source_move==0x1500||source_move==0x7000)&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     !w(source->bytes+0x1870)&&!residual;
   const int north_em00=r100_em00_strike&&stamp==10&&home_mode==6&&source->bytes[0x1650]==5;
   const int opening_em00=r100_em00_strike&&source_move==0x1500&&stamp==20&&!home_mode&&!source->bytes[0x1650]&&
     source->size>=0x1896&&w(source->bytes+0x187c)==UINT32_MAX&&!half(source->bytes+0x1880)&&
     !memcmp(source->bytes+0x1870,source->bytes+0x1884,18);
   const int r100_em00_timed=(north_em00||opening_em00)&&source_move==0x1500&&w(source->bytes+0x5f4)==1&&
     w(source->bytes+0x1874)==15&&w(source->bytes+0x1878)==0x3d&&
     s->pending_damage_kind==0x3d&&w(take+0x4c)==15&&s->pending_damage==15;
   /* The source timer can be one while both published Give rows
    * still describe the same short Take. */
   const int north_em00_matching_rows=north_em00&&source->size>=0x1896&&
     w(source->bytes+0x5f4)==1&&w(source->bytes+0x187c)==UINT32_MAX&&
     !half(source->bytes+0x1880)&&!w(source->bytes+0x1884)&&
     w(source->bytes+0x1888)==20&&w(source->bytes+0x188c)==0x37&&
     w(source->bytes+0x1890)==UINT32_MAX&&!half(source->bytes+0x1894);
   /* 23E6B0 authors the same short Give during selector70. Its retarget
    * countdown lives at5F0; the old selector15 timer at5F4 is not consumed. */
   const int north_em00_counter=north_em00&&source_move==0x7000&&
     w(source->bytes+0x187c)==UINT32_MAX&&!half(source->bytes+0x1880);
   const uint32_t north_power=w(take+0x4c);
   const int north_em00_short=north_em00&&
     (north_em00_counter||!w(source->bytes+0x5f4)||north_em00_matching_rows)&&
     w(source->bytes+0x1874)==20&&w(source->bytes+0x1878)==0x37&&
     (north_power==20||(north_power==30&&(int32_t)w(source->bytes+0x16ec)>0))&&
     s->pending_damage_kind==0x37&&s->pending_damage==(int32_t)north_power;
   /* The dependency0200 default at21FF50 authors Give3D/power5 and
    * Give37/power10 separately (2609E0/2609F8). Consume their published
    * Take power without changing 12C0F8's original lethal-HP rule. */
   const int north_em00_combo=b->work->room==0x100&&source_kind==0x202&&dependency==0x200&&
     source->size>=0x1896&&stamp==10&&home_mode==6&&source->bytes[0x1650]==5&&
     source_move==0x1600&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     !w(source->bytes+0x1870)&&w(source->bytes+0x1874)==5&&w(source->bytes+0x1878)==0x3d&&
     w(source->bytes+0x187c)==UINT32_MAX&&!half(source->bytes+0x1880)&&
     !w(source->bytes+0x1884)&&w(source->bytes+0x1888)==10&&w(source->bytes+0x188c)==0x37&&
     w(source->bytes+0x1890)==UINT32_MAX&&!half(source->bytes+0x1894)&&
     override_bank==UINT32_MAX&&!cue&&!residual&&
     ((s->pending_damage_kind==0x3d&&north_power==5&&s->pending_damage==5)||
      (s->pending_damage_kind==0x37&&north_power==10&&s->pending_damage==10));
   const int opening_em00_short=opening_em00&&!w(source->bytes+0x5f4)&&
     w(source->bytes+0x1874)==15&&w(source->bytes+0x1878)==0x37&&w(take+0x4c)==15;
   const int short_hit=s->pending_damage_kind==0x37&&
     ((s->pending_damage==15&&(dependency==0x20a||at3_em00_timed||opening_em00_short))||
      (s->pending_damage==20&&(close_enemy||stamp8_attack)));
   const int stamp19_fall=s->pending_damage_kind==0x3e&&(s->pending_damage==45||s->pending_damage==23)&&
     dependency==0x203&&stamp==19;
   /* Both AT0B attacks publish the same original unarmed short Take. */
   const int area11_short_hit_source=((dependency==0x200&&stamp==7)||(dependency==0x202&&stamp==0x17))&&
     source->size>=0x16c8&&!source->bytes[0x1650]&&w(source->bytes+0x16c4)==2&&
     override_bank==UINT32_MAX&&!cue&&residual==0;
   const int r102_short_hit=b->work->room==0x102&&((dependency==0x200&&stamp==11)||area11_short_hit_source)&&
     source->bytes[0x2f4]==0&&source->bytes[0x2f5]==0x15&&source->bytes[0x2f6]==1&&
     s->pending_damage_kind==0x37&&s->pending_damage==20;
   const int wave_fall=(wave_strike||patrol_strike)&&s->pending_damage_kind==0x3e&&
     ((w(take+0x4c)==30&&s->pending_damage==23&&residual==7)||
      (w(take+0x4c)==60&&s->pending_damage==45&&residual==15));
   const int area11_fall=b->work->room==0x102&&dependency==0x202&&stamp==0x17&&
     source->size>0x1650&&!source->bytes[0x1650]&&half(source->bytes+0x2f4)==0x1500&&
     source->bytes[0x2f6]==1&&s->pending_damage_kind==0x3e&&
     ((w(take+0x4c)==60&&s->pending_damage==45&&residual==15)||
      (source->size>=0x16c8&&w(source->bytes+0x16c4)==2&&override_bank==UINT32_MAX&&!cue&&
       w(take+0x4c)==30&&s->pending_damage==23&&residual==7));
   const uint32_t em0a_power=w(take+0x4c);
   /* 21FB34 publishes the rank-five timed West kick's weak Give. */
   const int west_em0a_timed=em0a_opening&&dependency==0x20a&&source->size>=0x1884&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     w(source->bytes+0x5f4)==1&&!w(source->bytes+0x1870)&&w(source->bytes+0x1874)==15&&
     w(source->bytes+0x1878)==0x3d&&override_bank==UINT32_MAX&&!cue&&
     em0a_power==15&&s->pending_damage_kind==0x3d&&s->pending_damage==15&&!residual;
   const int em0a_kick=em0a_story&&dependency==0x20a&&half(source->bytes+0x2f4)==0x1500&&
     source->bytes[0x2f6]==1&&override_bank==UINT32_MAX&&!cue&&
     ((s->pending_damage_kind==0x37&&!residual&&
       ((em0a_power==15&&s->pending_damage==15)||(em0a_power==20&&s->pending_damage==20)))||
      (em0a_power==15&&s->pending_damage_kind==0x3e&&s->pending_damage==12&&residual==3));
   /* EM0A's original reverse kick falls through to Take 3E with zero power. */
   const int em0a_reverse=em0a_story&&dependency==0x20a&&half(source->bytes+0x2f4)==0x4400&&
     source->bytes[0x2f6]==1&&override_bank==UINT32_MAX&&!cue&&
     s->pending_damage_kind==0x3e&&!em0a_power&&!s->pending_damage&&!residual;
   const int west_em0a_reverse=em0a_opening&&dependency==0x20a&&source->size>=0x1884&&
     half(source->bytes+0x2f4)==0x4400&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     !w(source->bytes+0x1870)&&w(source->bytes+0x1874)==20&&w(source->bytes+0x1878)==0x3e&&
     override_bank==UINT32_MAX&&!cue&&em0a_power==20&&s->pending_damage_kind==0x3e&&
     s->pending_damage==15&&residual==5;
   const int r101_west_em00=source->size>0x1650&&dependency==0x200&&stamp==12&&
     source->bytes[0x1650]==4;
   /* REL0D68's first EM03 uses 21A538 close shape 2 with Give37/power20. */
   const int r101_side_em03=source->size>=0x187c&&dependency==0x203&&stamp==0x20&&
     source->bytes[0x1650]==6&&w(source->bytes+0x1870)==2&&w(source->bytes+0x1874)==20&&
     w(source->bytes+0x1878)==0x37;
   const int r101_side_em00=source->size>=0x187c&&dependency==0x200&&stamp==0x18&&
     source->bytes[0x1650]==6&&w(source->bytes+0x1870)<=1&&w(source->bytes+0x1874)==20&&
     w(source->bytes+0x1878)==0x37;
   const int r101_side_em02=source->size>=0x187c&&dependency==0x202&&stamp==0x27&&
     source->bytes[0x1650]==6&&w(source->bytes+0x1870)==2&&w(source->bytes+0x1874)==20&&
     w(source->bytes+0x1878)==0x37;
   const int r101_short=b->work->room==0x101&&(r101_west_em00||r101_side_em03||r101_side_em00||r101_side_em02)&&
     half(source->bytes+0x2f4)==0x1500&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     s->pending_damage_kind==0x37&&s->pending_damage==20&&w(take+0x4c)==20&&!residual;
   const int r101_em0f_short=b->work->room==0x101&&source->size>=0x187c&&dependency==0x20f&&
     gh_enemy202_is_r101_em0f_stamp(stamp)&&source->bytes[0x1650]==6&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     w(source->bytes+0x1870)==2&&w(source->bytes+0x1874)==2&&w(source->bytes+0x1878)==0x37&&
     s->pending_damage_kind==0x37&&s->pending_damage==2&&w(take+0x4c)==2&&!residual&&
     override_bank==UINT32_MAX&&!cue;
   const int r101_wide_strike=b->work->room==0x101&&source->size>=0x187c&&
     dependency==0x200&&stamp==0x18&&source->bytes[0x1650]==6&&
     half(source->bytes+0x2f4)==0x1500&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&
     !w(source->bytes+0x1870)&&w(source->bytes+0x1874)==15&&w(source->bytes+0x1878)==0x3d&&
     s->pending_damage_kind==0x3d&&s->pending_damage==15&&w(take+0x4c)==15&&!residual&&
     override_bank==UINT32_MAX&&!cue;
   /* Arena wave 2 EM02 uses the original close 21A538 fall row. */
   const int r101_side_em02_fall=b->work->room==0x101&&dependency==0x202&&stamp==0x27&&
     source->size>=0x187c&&source->bytes[0x1650]==6&&half(source->bytes+0x2f4)==0x1500&&
     source->bytes[0x2f6]==1&&!source->bytes[0x2f7]&&override_bank==UINT32_MAX&&!cue&&
     w(source->bytes+0x1870)==2&&w(source->bytes+0x1874)==60&&w(source->bytes+0x1878)==0x3e&&
     s->pending_damage_kind==0x3e&&w(take+0x4c)==60&&s->pending_damage==45&&residual==15;
   /* 109928 transfers ordinary Give37/3D directly from the committed Take.
    * Source lifetime and absence of a weapon are typed EMS facts; neither
    * current AI rows nor room/stamp select the original HP routine. */
   const int direct_take_kind=s->pending_damage_kind==0x37||
     (s->pending_damage_kind==0x3d&&s->pending_damage>=0&&w(take+0x60)==3);
   const int ordinary_unarmed_take = unarmed&&unarmed->work==b->work&&
     unarmed->enemy_entry->b.init==b->init&&
     override_bank==UINT32_MAX&&!cue&&direct_take_kind&&
     half(take+0x46)==s->pending_damage_kind&&(w(take+0x60)&1)&&!residual&&
     s->pending_damage==(int32_t)w(take+0x4c);
   /* 231144 publishes EM00's profile-2 Give3E through the same 260B30
    * as EM02/EM03. At 1099E0 only the committed power selects the split.
    * The registered unarmed source may already have changed actions. */
   /* The R105 card carrier also publishes 231144's Give3E after
    * exchanging MD0 for EM27. The HP split uses the scaled Take power.
    * Preserve the separate Give3F reaction after the HP update. */
   const int ordinary_unarmed_fall=unarmed&&unarmed->work==b->work&&
     unarmed->enemy_entry->b.init==b->init&&
     ((s->pending_damage_kind==0x3e&&(dependency==0x200||dependency==0x202||dependency==0x203)&&
       unarmed->enemy_entry->request.dependency_kind==dependency)||
      (dependency==0x227&&
       ((s->pending_damage_kind==0x3f&&gh_effect_registered_r101_em27_short_owner(unarmed,source))||
        /* The fourth wave's registered 231144 sender publishes 30
         * scaled by 260B30 to 45. 1099E0 retains eleven for the fall. */
        (s->pending_damage_kind==0x3e&&take_power==45&&
         gh_enemy_entry_model_is_r101_wave4(unarmed)&&source==&unarmed->enemy_entry->object.view)||
        /* The gate pair publishes the same profile-2 Give3E and Give3F.
         * Keep the assigned exchange item and the actual EMS sender. */
        (((s->pending_damage_kind==0x3e&&take_power==45)||
          (s->pending_damage_kind==0x3f&&take_power==60))&&
         gh_enemy_entry_model_is_r101_gate_guard(unarmed)&&source==&unarmed->enemy_entry->object.view)||
        ((s->pending_damage_kind==0x3e||s->pending_damage_kind==0x3f)&&
         gh_enemy_entry_model_is_r105_em27(unarmed)&&source==&unarmed->enemy_entry->object.view&&
         gh_enemy_entry_has_exchange_item(unarmed->enemy_entry)))))&&
     override_bank==UINT32_MAX&&!cue&&w(take+0x60)==3&&
     take_power>0&&take_power<=INT32_MAX&&
     half(take+0x46)==s->pending_damage_kind&&residual==take_power/4u&&
     s->pending_damage==(int32_t)(take_power-take_power/4u);
   if (!em60_charge_take && !native276_take && !r701_em2a_take && !r203_melee && !r702_md2_take && !r702_weapon_take && !stage78_melee_take &&
       !registered_deflect && !registered_em0a_take && !ordinary_unarmed_take && !ordinary_unarmed_fall &&
       !r101_em0f_short && !r101_wide_strike && !r101_side_em02_fall && !r200_short && !r200_em0c &&
       !r200_default_take && !mixed_take && !em1f_take && !em79_take && !r704_take && !r101_short &&
       !weapon_take && !r102_short_hit && !original_em27_short_hit &&
       !registered_em20_take && !devil_combo && !area11_fall && !r105_short_hit && !r105_combo_hit &&
       !original_em27_combo_hit && !em50_strike && !em03_fall && !arena_hit && !capture_take &&
       !em14_sphere && !em0a_override && !em0a_kick && !em0a_reverse && !em0a_wide && !west_em0a_timed &&
       !west_em0a_reverse && !west_em0a_face_kick &&
       (b->work->room != 0x100 ||
        (!short_hit && !stamp19_fall && !wave_fall && !west_formation_fall && !west_em02_capture &&
         !west_combo && !devil_melee && !r100_em00_timed && !north_em00_short && !north_em00_combo)))
     return fail(s, 0x12c0f8, GH_PLAYER_FRAME_UNSUPPORTED);
  }
  gh_player_frame_status status=damage_hp_0012c0f8(s,s->pending_damage);
  if(status)return status;
  /* 109A10 bypasses the damage score when raw Take power is nonpositive. */
  s->damage_stage=s->pending_damage>0?5:6;
 }
 if(s->damage_stage==5){
  const unsigned kind=s->pending_damage_kind;
  gh_player_frame_status status=damage_score_001fa280(s,kind==0x37||kind==0x3d?160:320);
  if(status)return status;
  s->damage_stage=6;
 }
 if(s->damage_stage==6){
  /* 2CBA48 uses the ledger's source actor only for logical bank 1. */
  const uint8_t *take=b->take_object->bytes;
  const uint32_t override_bank=w(take+0x40);
  const uint16_t program=override_bank==UINT32_MAX?0x6e:half(take+0x44);
  const gh_title_player_view *bank_actor=NULL;
  if(override_bank==1&&(gh_hitarea_object_last_hit_actor(b->take_object,&bank_actor)||!bank_actor))
   return fail(s,0x2cba48,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=hurt_sound_with_bank(s,(int16_t)program,override_bank==1?1:0,bank_actor);
  if(status)return status;
  /* 109ADC..109B58 checks the source's current +6EC, including
   * after the first cue suspended. 361 and 362 do not emit CORE137. */
  const gh_title_player_view *source = NULL;
  const int sword = (s->pending_damage_kind == 0x3a || s->pending_damage_kind == 0x3b) &&
                    !gh_hitarea_object_last_hit_actor(b->take_object, &source) &&
                    gh_enemy_ems_take_uses_blade(b->enemies, source, b->work);
  s->damage_stage=sword?15:8;
 }
 if(s->damage_stage==15){
  /* The admitted cEm00 strikes with OM363 select a second original CORE cue. */
  gh_player_frame_status status=hurt_sound(s,0x137);
  if(status)return status;
  s->damage_stage=8;
 }
 if(s->damage_stage==8){
  if(w(p+0x1620))return fail(s,0x2cbba0,GH_PLAYER_FRAME_UNSUPPORTED);
  put(p+0x1620,0);
  if (s->pending_damage_kind == 0x4d) {
    uint32_t target;
    if (!elf_word(b, 0x41ba10 + 4 * (0x4d - 0x38), &target) || target != 0x109d10)
      return fail(s, 0x109bd4, GH_PLAYER_FRAME_UNSUPPORTED);
    s->pending_effect = (gh_player_frame_effect_request){
        .kind = 4, .parameter_bits = 0xbd, .mode = UINT32_MAX, .selector = -1};
    s->damage_stage = 16;
  } else if (p[0x2b4] >= 5) {
    const gh_actor_part *part;
    if (!b->model || gh_actor_model_part_at(b->model, 4, &part) || !part->alias_f0)
      return fail(s, 0x14bfe0, GH_PLAYER_FRAME_UNSUPPORTED);
    memcpy(s->damage_position, part->alias_f0, 12);
    s->damage_stage = 9;
  } else
    s->damage_stage = 10;
 }
 if (s->damage_stage == 16) {
   if (!b->effect_create)
     return fail(s, 0x306528, GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status = b->effect_create(b->effect_context, &s->pending_effect, &pc);
   if (status)
     return fail(s, pc ? pc : 0x306528, status);
   s->damage_stage = 17;
 }
 if (s->damage_stage == 17) {
   const gh_title_player_view *source = NULL;
   if (!b->model || gh_hitarea_object_last_hit_actor(b->take_object, &source) || !source ||
       !gh_om3be_r704_give(b->model->pools, b->work, source))
     return fail(s, 0x1595f0, GH_PLAYER_FRAME_UNSUPPORTED);
   const int16_t cue = (int16_t)((uint16_t)w(source->bytes + 0x424) + 0x25u);
   gh_player_frame_status status = hurt_sound_with_bank(s, cue, 1, source);
   if (status)
     return status;
   s->damage_stage = 10;
 }
 if(s->damage_stage==9){
  if(!b->damage_effect)return fail(s,0x306838,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_effect(b->damage_context,s->damage_position,&pc);
  if(status)return fail(s,pc?pc:0x306838,status);
  s->damage_stage=10;
 }
 if(s->damage_stage==10){
  put(p+0x54c,0x40400000);
  s->damage_stage=11;
 }
 if(s->damage_stage==11){
  if(!b->damage_abort)return fail(s,0x126770,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_abort(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x126770,status);
  s->damage_stage=12;
 }
 if(s->damage_stage==12){
  if(w(p+0x15f4)&2u){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x15f4,w(p+0x15f4)&~2u);
   s->damage_stage=14;
  }else s->damage_stage=13;
 }
 if(s->damage_stage==14){
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  s->damage_stage=13;
 }
 if(s->damage_stage==13){
  const unsigned kind=s->pending_damage_kind;
  if(kind==0x48||kind==0x52){
   /* The original tables share109E10/10A064 for grenade48 and
    * catapult52. Only48 takes109DCC's enemy-director notification. */
   if(kind==0x48)b->init->enemies[0x53b]=60;
   if((int16_t)half(p+0x54a)<=0){
    uint32_t target;
    if(!elf_word(b,0x41ba70+4*(kind-0x37),&target)||target!=0x109e10)
     return fail(s,0x109de8,GH_PLAYER_FRAME_UNSUPPORTED);
    p[0x2f4]=2;p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
   }else if(!(w(p+0x15f4)&0x800u)){
    uint32_t target;
    if(!elf_word(b,0x41baf0+4*(kind-0x37),&target)||target!=0x10a064)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    put(p+0x5f8,w(p+0x5f8)+150u);
    put(p+0x5f4,w(p+0x5f4)+100u);
    p[0x2f4]=1;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;
   }
  }else if(kind==0x3f){
   /* Both jump tables draw exactly once. 109EC8 selects death 2..4,
    * while 10A1C4 adds the standing stagger and selects fall 3..5. */
   const int dead=(int16_t)half(p+0x54a)<=0;
   if(dead||!(w(p+0x15f4)&0x800u)){
    uint32_t entry,draw;
    if(!elf_word(b,(dead?0x41ba70u:0x41baf0u)+4*(kind-0x37),&entry)||
       entry!=(dead?0x109ec8u:0x10a1c4u))
     return fail(s,dead?0x109de8:0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    if(gh_game_mt_next_0030f348(&b->init->random,&draw))
     return fail(s,0x31cfe0,GH_PLAYER_FRAME_UNSUPPORTED);
    if(!dead){put(p+0x5f8,w(p+0x5f8)+150u);put(p+0x5f4,w(p+0x5f4)+100u);}
    p[0x2f4]=dead?2:1;p[0x2f5]=dead?1:3;p[0x2f6]=0;
    p[0x2f7]=(uint8_t)((dead?2:3)+draw%3u);
   }
  }else if(kind>=0x41&&kind<=0x46){
   static const uint32_t lethal_entries[]={0,0x109e28,0x109e40,0x109e58,0x109e74,0x109e90,0x109eac};
   static const uint32_t living_entries[]={0,0x10a094,0x10a0c4,0x10a0f8,0x10a128,0x10a15c,0x10a190};
   const uint8_t variant=(uint8_t)(kind-0x40);
   const unsigned slot=4*(kind-0x37);
   uint32_t entry;
   if((int16_t)half(p+0x54a)<=0){
    if(!elf_word(b,0x41ba70+slot,&entry)||entry!=lethal_entries[variant])
     return fail(s,0x109de8,GH_PLAYER_FRAME_UNSUPPORTED);
    p[0x2f4]=2;p[0x2f5]=1;p[0x2f6]=0;p[0x2f7]=variant;
   }else if(!(w(p+0x15f4)&0x800u)){
    if(!elf_word(b,0x41baf0+slot,&entry)||entry!=living_entries[variant])
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    put(p+0x5f8,w(p+0x5f8)+150u);
    put(p+0x5f4,w(p+0x5f4)+100u);
    p[0x2f4]=1;p[0x2f5]=3;p[0x2f6]=0;p[0x2f7]=variant;
   }
  }else if((int16_t)half(p+0x54a)<=0){
   const int fall=kind==0x3e||kind==0x3b; /* 41BA70, independent of room. */
   const int short_hit=kind==0x37|| /* Original global109DE8 table. */
                       kind==0x3d|| /* Original 109DE8 table has no room predicate. */
                       kind==0x3a|| /* 41BA70[3A-37] is global109F04 after the real debit. */
                       kind==0x38||kind==0x39||kind==0x3c||kind==0x4d||
                       kind==0x49||kind==0x4e||kind==0x53; /* Same global109F04 slots. */
   uint32_t target;
   if((!fall&&!short_hit)||!elf_word(b,0x41ba70+4*(kind-0x37),&target)||
      target!=(fall?0x109e10u:0x109f04u))
    return fail(s,0x109de8,GH_PLAYER_FRAME_UNSUPPORTED);
   p[0x2f4]=2;p[0x2f5]=(uint8_t)fall;p[0x2f6]=p[0x2f7]=0;
  }else if(s->pending_damage_kind==0x49){
   if(!(w(p+0x15f4)&0x800u)){
    uint32_t target;
    if(!elf_word(b,0x41bb38,&target)||target!=0x10a04cu)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    p[0x2f4]=1;p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;
   }
  }else if(s->pending_damage_kind==0x4e){
   uint32_t target;
   if(!elf_word(b,0x41bb4c,&target)||target!=0x10a224u)
    return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x5f4,0);
   p[0x2f4]=1;p[0x2f5]=5;p[0x2f6]=p[0x2f7]=0;
  }else if(s->pending_damage_kind==0x53){
   if(!(w(p+0x15f4)&0x800u)){
    uint32_t target;
    if(!elf_word(b,0x41bb60,&target)||target!=0x10a240u)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    put(p+0x5f8,w(p+0x5f8)+150u);
    put(p+0x5f4,w(p+0x5f4)+100u);
    p[0x2f4]=1;p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
   }
  }else if(!(w(p+0x15f4)&0x800u)){
   if(kind==0x4a||kind==0x4b||kind==0x4c||kind==0x4d){
    uint32_t target;
    if(!elf_word(b,0x41baf0+4*(kind-0x37),&target)||target!=0x10a210u)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
    p[0x2f4]=1;p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
    s->damage_stage=7;
    return GH_PLAYER_FRAME_OK;
   }
   const int fall=s->pending_damage_kind==0x39||s->pending_damage_kind==0x3e||s->pending_damage_kind==0x3b;
   if(fall){
    uint32_t target;
    if(!elf_word(b,0x41baf0+4*(s->pending_damage_kind-0x37),&target)||target!=0x10a064u)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
   }
   if(s->pending_damage_kind==0x3a||
      s->pending_damage_kind==0x38||s->pending_damage_kind==0x3c){
    uint32_t target;
    if(!elf_word(b,0x41baf0+4*(s->pending_damage_kind-0x37),&target)||target!=0x109facu)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
   }
   const int small_hit=s->pending_damage_kind==0x3d;
   if(small_hit){
    uint32_t target;
    if(!elf_word(b,0x41bb08,&target)||target!=0x109ffcu)
     return fail(s,0x109f80,GH_PLAYER_FRAME_UNSUPPORTED);
   }
   const uint32_t stagger=w(p+0x5f4)+(fall?100u:small_hit?20u:40u);
   put(p+0x5f8,w(p+0x5f8)+150u);
   const int knockdown=!fall&&(int32_t)stagger>=130;
   put(p+0x5f4,knockdown?0:stagger);
   p[0x2f4]=1;p[0x2f5]=fall?3:knockdown?6:small_hit?0:1;p[0x2f6]=p[0x2f7]=0;
  }
  s->damage_stage=7;
 }
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status reset_give(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes;if(!b->give_binding_known)return fail(s,0x10a2c8,GH_PLAYER_FRAME_UNSUPPORTED);if((b->give_present_mask&31)!=31)return GH_PLAYER_FRAME_OK;if(!b->give_objects)return fail(s,0x10a2c8,GH_PLAYER_FRAME_ARGUMENT);while(s->give_index<5){gh_hitarea_object*o=&b->give_objects[s->give_index];gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(o,&actor)||!actor||actor->bytes!=p||o->size<0x50)return fail(s,0x10a2c8,GH_PLAYER_FRAME_ARGUMENT);uint32_t pc=0;if(!s->give_phase){sh(o->bytes+0x46,0);s->give_phase=1;}if(s->give_phase==1){gh_hitarea_status e=gh_hitarea_object_set_active_001fd668(o,0,&pc);if(e)return fail(s,pc?pc:0x1fd668,GH_PLAYER_FRAME_CALLEE);s->give_phase=2;}if(s->give_phase==2){gh_hitarea_status e=gh_hitarea_object_set_node_scalar_001fd7b0(o,(int16_t)half(p+0x5b4+s->give_index*8),0,&pc);if(e)return fail(s,pc?pc:0x1fd7b0,GH_PLAYER_FRAME_CALLEE);s->give_phase=3;}put(o->bytes+0x4c,0);s->give_index++;s->give_phase=0;}return GH_PLAYER_FRAME_OK;}static gh_player_frame_status idle_random(gh_game_player_frame*s,uint32_t*out){if(gh_game_mt_next_0030f348(&s->b.init->random,out))return fail(s,0x31cfe0,GH_PLAYER_FRAME_ARGUMENT);return GH_PLAYER_FRAME_OK;}
static gh_player_frame_status idle_select(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes;sh(p+0x5e0,0);sh(p+0x5e2,0);float current=number(w(b->init->heat+4)),threshold=number(w(b->init->heat+12));if(!isfinite(current)||!isfinite(threshold))return fail(s,0x2a9bc0,GH_PLAYER_FRAME_NUMERIC);unsigned mode=current<threshold?0:1;put(b->init->heat+0x14,mode);if(b->init->heat[0x10])mode=2;put(p+0x15b4,0);if(!b->resource||b->resource_bytes<0x2c0)return fail(s,0x10be18,GH_PLAYER_FRAME_ARGUMENT);unsigned selector=p[0x2f7];uint32_t random=0;int alternate=selector==2;gh_player_frame_status e;
 if(selector==0){e=idle_random(s,&random);if(e)return e;alternate=(random&1)!=0;}
 size_t motion=mode==0?0x28:mode==1?0x2a0:0x2a8,sequence=motion+4;
 if(alternate){if(mode==0){motion=0x2b8;sequence=0x2bc;}else if(mode==1){e=idle_random(s,&random);if(e)return e;unsigned n=random%3;if(n==1&&w(p+0x690)){motion=0x2b0;sequence=0x2b4;}else if(n==2){motion=0x30;sequence=0x34;}else{motion=0x2a8;sequence=0x2ac;}}else{e=idle_random(s,&random);if(e)return e;unsigned n=random&1;if(n==1&&!w(p+0x690))n=0;motion=n?0x2b0:0x30;sequence=motion+4;}put(p+0x15b4,2);p[0x2f7]=2;}
 s->idle_motion_word=motion;s->idle_sequence_word=sequence;s->idle_phase=1;return GH_PLAYER_FRAME_OK;}
#include "game_player_frame_r301_cannon.inc"
static gh_player_frame_status idle_frame(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes;uint32_t pc=0;
 if(!s->idle_phase){int16_t hp;uint16_t raw=(uint16_t)half(p+0x54a);memcpy(&hp,&raw,2);if(hp<1)sh(p+0x54a,1);if(p[0x2f6]==0){gh_player_frame_status e=idle_select(s);if(e)return e;}else s->idle_phase=p[0x2f6]==1?3:8;}
 if(s->idle_phase==1){if(!b->auxiliary_bindings_known)return fail(s,0x10c030,GH_PLAYER_FRAME_UNSUPPORTED);if(b->aux_6a0){
  if(!b->interact_prop)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->interact_prop(b->motion_context,0,b->aux_6a0,b,0x36c,0x388,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status);
  s->idle_motion_word=0x344;s->idle_sequence_word=0x348;p[0x2f7]=3;
 }if(w(p+0x6a0))return fail(s,0x10c030,GH_PLAYER_FRAME_UNSUPPORTED);if(b->aux_698||w(p+0x698))return fail(s,0x10c080,GH_PLAYER_FRAME_UNSUPPORTED);size_t mo=s->idle_motion_word,seq=s->idle_sequence_word;if(mo>b->resource_bytes||4>b->resource_bytes-mo||seq>b->resource_bytes||4>b->resource_bytes-seq)return fail(s,0x10be18,GH_PLAYER_FRAME_ARGUMENT);size_t motion=w(b->resource+mo),candidate=w(b->resource+seq);if(motion>=b->resource_bytes||candidate>=b->resource_bytes)return fail(s,0x2a8578,GH_PLAYER_FRAME_ARGUMENT);s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=motion,.sequence_candidate_offset=candidate,.start_frame_bits=0,.blend_frames=10,.flags=0,.release_previous_sequence=!b->aux_6a0,.rate=b->rate};s->idle_phase=2;}
 if(s->idle_phase==2){if(!b->model||b->model->root.bytes!=p||!b->initialize_motion)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);gh_player_init_status e=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);if(e)return fail(s,pc?pc:0x2a8578,e==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);put(p+0x15b0,90);p[0x2f6]=(uint8_t)(p[0x2f6]+1u);s->idle_phase=3;}
 if(s->idle_phase==3){if(!(w((const uint8_t*)b->work+0x5d8)&0x2000000)&&w(p+0x5d8)!=4&&p[0x61f]){uint32_t speed;if(!b->ground_globals||!b->ground_globals->tuning_loaded)return fail(s,0x10c120,GH_PLAYER_FRAME_UNSUPPORTED);memcpy(&speed,&b->ground_globals->idle_turn_speed,4);float absolute=number(w(p+0x608)),heading=number(w(p+0x104)),maximum=b->ground_globals->idle_turn_cap;if(!isfinite(absolute)||!isfinite(heading)||!isfinite(maximum))return fail(s,0x10c120,GH_PLAYER_FRAME_NUMERIC);float delta=sub(absolute,number(0x3f060a92));if(delta<0)delta=0;volatile float product=delta*.2f;float turn=product;if(maximum<turn)turn=maximum;if(number(w(p+0x604))<0)turn=-turn;volatile float sum=heading+turn;float wrapped;if(gh_id_angle_reference_001f7d48(sum,&wrapped))return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);put(p+0x15f0,speed);if((int8_t)p[0x648]>10)p[0x648]=10;sf(p+0x104,wrapped);}s->idle_phase=4;}
 if(s->idle_phase==4){if(!s->motion_step_complete){if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);if(!s->pending_motion.player)s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};gh_player_frame_status e=b->advance_motion(b->motion_context,&s->pending_motion,&s->motion_ended,&pc);if(e)return fail(s,pc?pc:0x157c18,e);s->motion_step_complete=1;}if(s->motion_ended&&!s->idle_end_prefix_done){uint32_t n=w(p+0x15b4);if(n)put(p+0x15b4,n-1);if(p[0x2f7]==2){p[0x2f6]=0;p[0x2f7]=1;}else if(p[0x2f7]<3)s->idle_end_needs_random=1;s->idle_end_prefix_done=1;}if(s->idle_end_needs_random){uint32_t random;gh_player_frame_status e=idle_random(s,&random);if(e)return e;int32_t remaining;uint32_t bits=w(p+0x15b4);memcpy(&remaining,&bits,4);if(!(random&3)&&remaining<1){p[0x2f7]=2;p[0x2f6]=0;}s->idle_end_needs_random=0;}s->idle_phase=5;} if(s->idle_phase==5){if(!(w((const uint8_t*)b->work+0x5e4)&0x20000000)){float in[4],out[4];memcpy(in,p+0x100,16);for(unsigned i=0;i<3;i++){float delta=number(w(p+0x360+i*4));if(!isfinite(in[i])||!isfinite(delta))return fail(s,0x14f9f0,GH_PLAYER_FRAME_NUMERIC);volatile float sum=in[i]+delta;in[i]=sum;}if(gh_actor_euler_adjust_001f7da0(in,out,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x1f7da0,GH_PLAYER_FRAME_UNSUPPORTED);memcpy(p+0x100,out,12);}s->idle_phase=6;}
 if(s->idle_phase==6){if(!(w((const uint8_t*)b->work+0x5e4)&0x20000000)){if(!b->player->view.alias_f0)return fail(s,0x14f928,GH_PLAYER_FRAME_ARGUMENT);float local[3],angles[3],matrix[16],world[4],next[3];for(unsigned i=0;i<3;i++){float delta=number(w(p+0x330+i*4)),scale=number(w(p+0x110+i*4));if(!isfinite(delta)||!isfinite(scale))return fail(s,0x14f928,GH_PLAYER_FRAME_NUMERIC);volatile float product=delta*scale;local[i]=product;}memcpy(angles,p+0x100,12);if(gh_actor_matrix_rotation_00147728(angles,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x147728,GH_PLAYER_FRAME_UNSUPPORTED);if(gh_scene_at_apply_world_001508d8(matrix,local,world))return fail(s,0x150830,GH_PLAYER_FRAME_NUMERIC);for(unsigned i=0;i<3;i++){volatile float sum=number(w(b->player->view.alias_f0+i*4))+world[i];next[i]=sum;if(!isfinite(next[i]))return fail(s,0x14f928,GH_PLAYER_FRAME_NUMERIC);}memcpy(b->player->view.alias_f0,next,12);}s->idle_phase=7;}
 if(s->idle_phase==7){
  gh_player_target target;
  gh_player_frame_status e=enemy_focus(s,3,number(0x40490fdb),&target);
  if(e)return e;
  uint32_t timer=w(p+0x15b0);
  put(p+0x15b0,target.handle?(timer?timer-1:0):90);
  s->idle_phase=8;
 }
 if(s->idle_phase==8){if(!p[0x61f])p[0x1600]=2;s->idle_phase=9;}
 if(s->idle_phase==9){if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);const gh_player_frame_bindings*q=&b->idle_input_bindings->frame;if(q->player!=b->player||q->init!=b->init||q->work!=b->work||q->current_player!=b->current_player)return fail(s,0x123938,GH_PLAYER_FRAME_ARGUMENT);if(!s->input_started){gh_player_frame_status e=gh_player_idle_input_begin(b->idle_input);if(e)return fail(s,0x123938,e);s->input_started=1;}gh_player_frame_status e=gh_game_player_idle_input_00123938(b->idle_input,b->idle_input_bindings,&s->input_result);if(e)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,e);s->idle_phase=10;}
 if(s->idle_phase==10){if(!s->input_result){gh_player_frame_status e=gh_game_player_idle_cleanup_0012bfb8(b->idle_input);if(e)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x12bfb8,e);}s->idle_phase=11;}
 return GH_PLAYER_FRAME_OK;
}/* 1299F0 angle0/mode0 for the original grab approach. Both actors retain
 * their canonical position stores; the grab changes player X/Z only. */
static gh_player_frame_status place_grab_angle_001299f0(gh_game_player_frame *s,
    const gh_title_player_view *target,uint32_t local_x,uint32_t local_z,uint32_t extra_yaw)
{
 const gh_player_frame_bindings*b=&s->b;
 const gh_title_player_view *player=&b->player->view;
 uint8_t *p=player->bytes,*e=target->bytes;
 const uintptr_t pb=(uintptr_t)p,pp=(uintptr_t)player->alias_f0;
 const uintptr_t eb=(uintptr_t)e,ep=(uintptr_t)target->alias_f0;
 if(pp<pb||pp-pb>player->size||12>player->size-(pp-pb)||
    ep<eb||ep-eb>target->size||12>target->size-(ep-eb))
  return fail(s,0x1299f0,GH_PLAYER_FRAME_ARGUMENT);
 float from[3],to[3],turn,player_yaw,enemy_yaw,sn,cs;
 memcpy(from,player->alias_f0,12);
 memcpy(to,target->alias_f0,12);
 const float yaw=number(w(p+0x104));
 uint32_t pc=0;
 if(gh_player_target_angle_002da038(b->elf,b->elf_bytes,from,to,yaw,number(0x40490fdb),&turn,&pc))
  return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
 volatile float aimed=yaw+turn;
 if(gh_id_angle_reference_001f7d48(aimed,&player_yaw))
  return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
 volatile float opposite=player_yaw+number(0x40490fdb);
 volatile float turned=player_yaw;
 if(extra_yaw)turned=player_yaw+number(extra_yaw);
 if(gh_id_angle_reference_001f7d48(opposite,&enemy_yaw)||
    gh_id_angle_reference_001f7d48(turned,&player_yaw))
  return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
 if(gh_sdk_rotation_sincos_reference_0030a5d0(enemy_yaw,&sn,&cs,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x147988,GH_PLAYER_FRAME_UNSUPPORTED);
 const float basis[16]={cs,0,-sn,0, 0,1,0,0, sn,0,cs,0, 0,0,0,1};
 volatile float x=number(local_x)*number(w(e+0x110));
 volatile float z=number(local_z)*number(w(e+0x118));
 const float local[3]={x,0,z};
 float offset[4];
 if(gh_scene_at_apply_world_001508d8(basis,local,offset))
  return fail(s,0x30a2b0,GH_PLAYER_FRAME_UNSUPPORTED);
 volatile float new_x=to[0]+offset[0],new_z=to[2]+offset[2];
 if(!isfinite(new_x)||!isfinite(new_z))
  return fail(s,0x1299f0,GH_PLAYER_FRAME_NUMERIC);
 sf(p+0x104,player_yaw);
 sf(e+0x104,enemy_yaw);
 sf(player->alias_f0,new_x);
 sf(player->alias_f0+8,new_z);
 memset(p+0x550,0,12);
 memset(e+0x550,0,12);
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status place_grab_001299f0(gh_game_player_frame *s,
    const gh_title_player_view *target,uint32_t local_x,uint32_t local_z)
{
 return place_grab_angle_001299f0(s,target,local_x,local_z,0);
}

/* Actual class1/selector0D ->11CEE8. The successful Devil keeps the real
 * player owner and lends its EM20 row1DA0; +694 is a canonical EMS token. */
#include "game_player_r701_em26_hold.inc"
static gh_player_frame_status hurt_devil_grab_0011cee8(gh_game_player_frame *s)
{
 enum { PLACE=1, BIND, SCORE, FOLLOW, CAMERA, SAMPLE, EXIT_CAMERA, ROTATE,
  TRANSLATE, DAMAGE, SOUND, DEATH, DEATH_SCORE, VIBRATE, DONE };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 const gh_title_player_view *attacker=b->grab_attacker;
 uint8_t *p=actor->bytes;
 gh_enemy_ems_live live={0};uint32_t pc=0;
 const gh_actor_motion *held=b->model?b->model->motion_owner:NULL;
 const int continuing=held&&held->b.model==b->model&&b->model->root.bytes==p&&
    gh_actor_motion_bound_devil_hold(held)&&attacker&&
    held->b.borrowed_resource_entry&&attacker==&held->b.borrowed_resource_entry->object.view&&
    held->b.resource==b->grab_resource.bytes&&held->b.resource_bytes==b->grab_resource.size&&
    b->grab_resource.file_extent_known&&
    b->grab_resource.file_extent==held->b.borrowed_resource_entry->resource.file_extent&&
    b->grab_resource.source.owner==held->b.borrowed_resource_entry->resource.source.owner&&
    b->grab_resource.source.owner_identity==held->b.borrowed_resource_entry->resource.source.owner_identity&&
    b->grab_resource.source.generation==held->b.borrowed_resource_entry->resource.source.generation&&
    b->grab_resource.source.kind==held->b.borrowed_resource_entry->resource.source.kind&&
    b->grab_resource.source.bytes==held->b.borrowed_resource_entry->resource.source.bytes&&
    b->grab_resource.source.size==held->b.borrowed_resource_entry->resource.source.size;
 if(!actor->alias_f0||!attacker||!attacker->bytes||
    attacker->size<0x1944||!b->enemies||!w(p+0x694)||
    gh_enemy_ems_live_at(b->enemies,w(p+0x694),&live)||!live.devil||live.enemy202||
    live.physical_row!=64||!live.devil_entry||live.actor!=&live.devil_entry->object||
    attacker!=&live.actor->view||live.init!=b->init||!live.devil_entry->published||
    live.devil_entry->b.work!=b->work||live.devil_entry->b.init!=b->init||
    !gh_enemy_entry_devil_hold_source(live.devil_entry)||
    attacker->original_vtable214!=0x4479c8||w(attacker->bytes+0x214)!=0x4479c8||
    half(attacker->bytes+0x2fe)!=0x220||w(attacker->bytes+0x564)!=live.devil_entry->request.dependency_kind||
    half(attacker->bytes+0x640)!=0xff||attacker->bytes[0x1650]||w(attacker->bytes+0x16c4)||
    (!continuing&&(attacker->bytes[0x2f4]||(attacker->bytes[0x2f5]!=0x50&&attacker->bytes[0x2f5]!=0x6c)||
      attacker->bytes[0x2f6]>1||attacker->bytes[0x2f7]))||p[0x2f6]>1||p[0x2f7]||
    b->grab_resource.bytes!=live.devil_entry->resource.bytes||
    b->grab_resource.size!=live.devil_entry->resource.size)
  return fail(s,0x11cee8,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  put(p+0x54c,0x40a00000);put(p+0x250,w(p+0x250)|0x10000u);
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,actor,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  b->init->enemies[0x53c]=2;
  s->hurt_phase=p[0x2f6]?FOLLOW:PLACE;
 }
 if(s->hurt_phase==PLACE){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  gh_player_frame_status status=place_grab_angle_001299f0(s,attacker,0x3d3e0ded,0x3f20068e,0x40490fdb);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  const gh_object_view *r=&b->grab_resource;
  uint32_t target;
  if(!elf_word(b,0x43a4dc,&target)||target!=0x23a45cu||!b->initialize_motion||
     !r->bytes||!r->file_extent_known||r->file_extent<0x1da8||r->file_extent>r->size)
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=r->bytes,.resource_bytes=r->size,.motion_offset=w(r->bytes+0x1da0),
   .sequence_candidate_offset=w(r->bytes+0x1da4),.release_previous_sequence=1,.rate=b->rate};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,1);sh(p+0x56e,15);s->hurt_phase=SCORE;
 }
 if(s->hurt_phase==SCORE){
  gh_player_frame_status status=damage_score_001fa280(s,320);
  if(status)return status;
  p[0x2f6]=1;s->hurt_phase=FOLLOW;
 }
 if(s->hurt_phase==FOLLOW){
  const uint16_t frames=half(p+0x56e);
  if(frames){
   float xyz[3],delta[3];memcpy(xyz,actor->alias_f0,12);memcpy(delta,attacker->bytes+0x550,12);
   for(unsigned i=0;i<3;i++){
    volatile float next=xyz[i]+delta[i];
    if(!isfinite(next))return fail(s,0x11d024,GH_PLAYER_FRAME_NUMERIC);
    xyz[i]=next;
   }
   sh(p+0x56e,(uint16_t)(frames-1));memcpy(actor->alias_f0,xyz,12);
  }
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ROTATE;
  if(s->motion_ended){
   if((int16_t)half(p+0x54a)>0)s->hurt_phase=EXIT_CAMERA;
   else b->work->flags|=8u;
  }
 }
 if(s->hurt_phase==EXIT_CAMERA){
  if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  put(p+0x2f4,0x00000401);s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!(half(p+0x3ac)&1u)||!w(p+0x15b0))return GH_PLAYER_FRAME_OK;
  put(p+0x15b0,0);s->hurt_phase=DAMAGE;
 }
 if(s->hurt_phase==DAMAGE){
  volatile float power=number(w(attacker->bytes+0x76c))*50.0f;
  if(!isfinite(power)||power<0||power>=2147483648.0f)
   return fail(s,0x11d0dc,GH_PLAYER_FRAME_NUMERIC);
  gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)power);
  if(status)return status;
  s->hurt_phase=SOUND;
 }
 if(s->hurt_phase==SOUND){
  const int dead=(int16_t)half(p+0x54a)<=0;
  if(dead)sh(p+0x54a,0);
  gh_player_frame_status status=hurt_sound(s,dead?0xd6:0xd7);
  if(status)return status;
  s->hurt_phase=dead?DEATH:VIBRATE;
 }
 if(s->hurt_phase==DEATH){
  if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
  if(status)return fail(s,pc?pc:0x2ca718,status);
  s->hurt_phase=DEATH_SCORE;
 }
 if(s->hurt_phase==DEATH_SCORE){
  gh_player_frame_status status=damage_score_001fa280(s,1000);
  if(status)return status;
  sh(p+0x434,half(p+0x434)|8u);s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE){
  gh_player_frame_status status=hurt_vibration_0012c348(s,2);
  if(status)return status;
  s->hurt_phase=DONE;
 }
 return GH_PLAYER_FRAME_OK;
}

/* Original129718 arg1 retains this same live MD1 resource for11BF20. */
static int registered_r202_paired_attacker(const gh_player_frame_bindings *b)
{
 gh_enemy_ems_live live={0};
 if(!b->enemies||!b->grab_attacker_handle||b->grab_attacker_retired||
    gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)||!live.enemy202||
    live.actor!=&live.enemy202->entry.object||b->grab_attacker!=&live.actor->view||
    live.model!=&live.enemy202->entry.initialize.model.model||live.model->work!=b->work||
    live.enemy202->entry.b.init!=b->init||!gh_actor_motion_r202_paired_lender(live.model))return 0;
 const gh_object_view *r=&live.enemy202->entry.resource,*borrow=&b->grab_resource;
 return borrow->bytes==r->bytes&&borrow->file_extent_known&&borrow->file_extent==r->file_extent&&
    borrow->size==r->size&&borrow->kind==r->kind&&borrow->source.owner==r->source.owner&&
    borrow->source.owner_identity==r->source.owner_identity&&borrow->source.generation==r->source.generation;
}
/* SAME published EMS owner and acquired resource used by 129718 arg3. */
static int registered_default_long_grab_attacker(const gh_player_frame_bindings *b)
{
 if(!b->grab_attacker)return 0;
 const gh_actor_model *model=gh_enemy_ems_default_long_grab_model(b->enemies,b->grab_attacker);
 if(!model||!gh_enemy_entry_model_is_long_grab_lender(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 gh_enemy_ems_live live={0};
 const int canonical=b->grab_attacker_handle&&
    !gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)&&
    live.enemy202&&live.model==model&&live.actor==&live.enemy202->entry.object&&
    &live.actor->view==b->grab_attacker&&entry==&live.enemy202->entry;
 return entry->b.work==b->work&&entry->b.init==b->init&&
    canonical&&(!entry->request.dependency_flags||gh_r702_plain_binding(&model->motion_owner->b))&&
    !w(model->root.bytes+0x6e4)&&!w(model->root.bytes+0x6e8)&&
    w(model->root.bytes+0x214)==model->root.original_vtable214&&
    entry->resource.bytes==b->grab_resource.bytes&&b->grab_resource.file_extent_known&&
    b->grab_resource.file_extent==entry->resource.file_extent&&
    b->grab_resource.file_extent>=0x818&&b->grab_resource.size==entry->resource.size;
}

static int r103_grab_attacker(const gh_boot_work *work,const gh_title_player_view *attacker,unsigned dependency)
{
 if(work->room!=0x103||!attacker||!attacker->bytes||attacker->size<=0x1650)return 0;
 const uint8_t *p=attacker->bytes;
 const unsigned stamp=half(p+0x640);
 const int em00=dependency==0x200&&(stamp==2||stamp==3);
 const int em03=dependency==0x203&&(stamp==6||stamp==7);
 const int em0a=dependency==0x20a&&(stamp==4||stamp==5);
 const int em14=dependency==0x214&&stamp==0;
 return (em00||em03||em0a||em14)&&w(p+0x564)==dependency&&p[0x1650]==(em14?15:24)&&
    attacker->original_vtable214==0x4479c8&&half(p+0x2fe)==0x204;
}

static int registered_md2_grab_attacker(const gh_player_frame_bindings *b)
{
 gh_enemy_ems_live live={0};
 if(!b->enemies||!b->grab_attacker_handle||b->grab_attacker_retired||
    gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)||!live.enemy202||
    live.actor!=&live.enemy202->entry.object||b->grab_attacker!=&live.actor->view||
    live.model!=&live.enemy202->entry.initialize.model.model||live.model->work!=b->work||
    live.enemy202->entry.b.init!=b->init||
    (!gh_enemy_entry_model_is_md2_grab_lender(live.model)&&
     !(live.model->motion_owner&&gh_r805_em4f_attack_binding(&live.model->motion_owner->b))))return 0;
 const gh_object_view *r=&live.enemy202->entry.resource;
 return b->grab_resource.bytes==r->bytes&&b->grab_resource.file_extent_known&&
    b->grab_resource.file_extent==r->file_extent&&b->grab_resource.size==r->size;
}

static int em0a_grab_impact_source(const gh_player_frame_bindings *b)
{
 if(r103_grab_attacker(b->work,b->grab_attacker,0x20a))return 1;
 const int registered = registered_md2_grab_attacker(b);
 if ((b->work->room != 0x102 && !registered) || !b->grab_attacker || !b->grab_attacker->bytes ||
     b->grab_attacker->size < 0x568)
   return 0;
 /* The original EM4F hold lends the same C88/C8C paired PL00
  * impact motion. Keep the manager/resource authentication and exact
  * borrowed motion/SEQ checks below for the player's effect35. */
 const unsigned dependency = w(b->grab_attacker->bytes + 0x564);
 gh_enemy_ems_live r702_live = {0};
 const int r702_md2 = registered && b->work->room == 0x702 && dependency == 0x20d &&
                      !gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &r702_live) &&
                      r702_live.model && r702_live.model->motion_owner &&
                      gh_r702_md2_binding(&r702_live.model->motion_owner->b) &&
                      b->grab_resource.kind == 0x21e;
 if (dependency != 0x20a && !r702_md2) {
   gh_enemy_ems_live live = {0};
   if (!registered || (b->work->room != 0x805 && b->work->room != 0x301 && b->work->room != 0x506) ||
       gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || !live.model ||
       !live.model->motion_owner ||
       (!gh_r805_em4f_attack_binding(&live.model->motion_owner->b) &&
        !gh_r301_em0c_grab_resource(&live.model->motion_owner->b) &&
        !gh_r506_md2_grab_resource(&live.model->motion_owner->b)) ||
       dependency != live.enemy202->entry.request.dependency_kind ||
       b->grab_resource.kind != live.enemy202->entry.resource.kind)
     return 0;
 }
 /* The grab bound EM02's paired motion at C88 to the player model. The
  * player consumes its SEQ and owns the emitted effect attachments. */
 const gh_object_view *resource=&b->grab_resource;
 const gh_actor_motion *motion=b->model?b->model->motion_owner:NULL;
 /* EM4F holds the same pair in its own registered archive. */
 return resource->kind==(r702_md2?0x21e:dependency==0x20a?0x202:b->work->room==0x301?0x270:0x24f)&&
    resource->bytes&&resource->file_extent_known&&resource->file_extent>=0xc90&&
    resource->file_extent<=resource->size&&motion&&motion->b.model==b->model&&
    motion->b.work==b->work&&motion->bound&&motion->complete&&motion->sequence_valid&&
    motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->size&&
    motion->motion.bytes==resource->bytes&&motion->motion.size==resource->size&&
    motion->motion.offset==w(resource->bytes+0xc88)&&motion->sequence_offset==w(resource->bytes+0xc8c);
}

static int registered_em27_grab_attacker(const gh_player_frame_bindings *b,
 const gh_title_player_view *attacker)
{
 gh_enemy_ems_live live={0};
 return b->enemies&&b->grab_attacker_handle&&
    !gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)&&live.actor&&live.enemy202&&
    attacker==&live.actor->view&&live.model&&live.model->work==b->work&&
    live.enemy202->entry.b.init==b->init&&
    (gh_effect_registered_r101_em27_short_owner(live.model,attacker)||
     ((gh_enemy_entry_model_is_r103_balcony(live.model)||
       gh_enemy_entry_model_is_r101_gate_guard(live.model)||
       (b->work->room==0x101&&gh_enemy_entry_model_is_placed_em27(live.model)))&&
      live.model->enemy_entry==&live.enemy202->entry&&
      b->grab_resource.bytes==live.enemy202->entry.resource.bytes&&
      b->grab_resource.file_extent_known&&b->grab_resource.file_extent>=0x540&&
      b->grab_resource.file_extent==live.enemy202->entry.resource.file_extent&&
      b->grab_resource.size==live.enemy202->entry.resource.size&&
      b->grab_resource.kind==live.enemy202->entry.resource.kind&&
      b->grab_resource.source.owner==live.enemy202->entry.resource.source.owner&&
      b->grab_resource.source.owner_identity==live.enemy202->entry.resource.source.owner_identity&&
      b->grab_resource.source.generation==live.enemy202->entry.resource.source.generation));
}
/* Gene's short grab response to original 129718 selector 2. */
static gh_player_frame_status hurt_grab_0011c348(gh_game_player_frame *s)
{
 enum { PLACE=1, BIND, AUX, FOLLOW, CAMERA, ADVANCE, END, ROTATE, TRANSLATE, DAMAGE, RANK, VOICE, VIBRATE, DEATH_SE, DEATH_RANK, DONE };
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *attacker=b->grab_attacker;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 if(!b->player->view.alias_f0||!attacker||!attacker->bytes||attacker->size<0x770)
  return fail(s,0x11c348,GH_PLAYER_FRAME_UNSUPPORTED);
 const uint32_t dependency=w(attacker->bytes+0x564);
 const unsigned stamp=half(attacker->bytes+0x640);
 const int em27=dependency==0x227&&attacker->original_vtable214==0x4479c8&&
    ((b->work->room==0x105&&stamp==2)||(b->work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
      attacker->size>0x1650&&attacker->bytes[0x1650]==6));
 const int registered_card=registered_em27_grab_attacker(b,attacker);
 const int r102_em00=b->work->room==0x102&&dependency==0x200&&
    attacker->size>0x1650&&attacker->original_vtable214==0x4479c8&&
    ((stamp==11&&attacker->bytes[0x1650]==5)||(stamp==3&&attacker->bytes[0x1650]==1)||
     (stamp==7&&attacker->size>=0x16c8&&!attacker->bytes[0x1650]&&w(attacker->bytes+0x16c4)==2));
 const int arena=r103_grab_attacker(b->work,attacker,0x200);
 const int west31=b->work->room==0x100&&dependency==0x200&&stamp==31&&
    attacker->size>=0x16c8&&attacker->original_vtable214==0x4479c8&&
    w(attacker->bytes+0x214)==0x4479c8&&half(attacker->bytes+0x2fe)==0x202&&
    !attacker->bytes[0x1650]&&!w(attacker->bytes+0x16c4);
 if(!em27&&!registered_card&&!r102_em00&&!arena&&!west31&&(b->work->room!=0x100||stamp!=20||dependency!=0x200)){
   const gh_actor_model *owner = gh_enemy_ems_short_grab_lender(b->enemies, attacker);
   if (!owner || owner->work != b->work || owner->enemy_entry->b.init != b->init ||
       (b->grab_attacker_handle && owner->enemy_entry->handle != b->grab_attacker_handle) ||
       owner->enemy_entry->resource.bytes != b->grab_resource.bytes ||
       !owner->enemy_entry->resource.file_extent_known || !b->grab_resource.file_extent_known ||
       b->grab_resource.file_extent < 0x528 || b->grab_resource.file_extent > b->grab_resource.size ||
       b->grab_resource.file_extent != owner->enemy_entry->resource.file_extent ||
       b->grab_resource.size != owner->enemy_entry->resource.size)
     return fail(s, 0x11c348, GH_PLAYER_FRAME_UNSUPPORTED);
 }
 if(!s->hurt_phase){
  put(p+0x54c,0x40a00000);
  put(p+0x250,w(p+0x250)|0x10000u);
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,&b->player->view,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  b->init->enemies[0x53c]=2;
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  s->hurt_phase=p[0x2f6]?FOLLOW:PLACE;
 }
 if(s->hurt_phase==PLACE){
  gh_player_frame_status status=place_grab_001299f0(s,attacker,0xbf01bda5u,0x3e0ed917u);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  const gh_object_view *resource=&b->grab_resource;
  if(!b->initialize_motion||!resource->bytes||resource->size<0x528)
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
    .resource=resource->bytes,.resource_bytes=resource->size,.motion_offset=w(resource->bytes+0x520),
    .sequence_candidate_offset=w(resource->bytes+0x524),.release_previous_sequence=!em27&&!registered_card&&!r102_em00&&!arena,.rate=b->rate};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,1);
  s->hurt_phase=AUX;
 }
 if(s->hurt_phase==AUX){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  if(west31){
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  sh(p+0x56e,15);
  p[0x2f6]=1;
  s->hurt_phase=FOLLOW;
 }
 if(s->hurt_phase==FOLLOW){
  const uint16_t remaining=half(p+0x56e);
  if(remaining){
   float position[3],offset[3];
   memcpy(position,b->player->view.alias_f0,12);
   memcpy(offset,attacker->bytes+0x550,12);
   for(unsigned i=0;i<3;i++){
    volatile float next=position[i]+offset[i];
    if(!isfinite(next))return fail(s,0x11c478,GH_PLAYER_FRAME_NUMERIC);
    position[i]=next;
   }
   sh(p+0x56e,(uint16_t)(remaining-1));
   memcpy(b->player->view.alias_f0,position,12);
  }
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->hurt_phase=ADVANCE;
 }
 if(s->hurt_phase==ADVANCE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
    .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=s->motion_ended?END:ROTATE;
 }
 if(s->hurt_phase==END){
  if((int16_t)half(p+0x54a)<=0){
   /* Original11C4C8 dead motion completion publishes Work747A24 bit8;
    * it does not run the live release-camera/state transition. */
   b->work->flags|=8u;s->hurt_phase=ROTATE;
  }else{
  if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  put(p+0x15f4,w(p+0x15f4)&~2u);
  p[0x2f4]=1;p[0x2f5]=4;p[0x2f6]=p[0x2f7]=0;
  s->hurt_phase=ROTATE;
  }
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!(half(p+0x3ac)&1)||!w(p+0x15b0))return GH_PLAYER_FRAME_OK;
  put(p+0x15b0,0);
  s->hurt_phase=DAMAGE;
 }
 if(s->hurt_phase==DAMAGE){
  volatile float power=number(w(attacker->bytes+0x76c))*50.0f;
  if(!isfinite(power)||power<-2147483648.0f||power>=2147483648.0f)
   return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
  gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)power);
  if(status)return status;
  s->hurt_phase=RANK;
 }
 if(s->hurt_phase==RANK){
  gh_player_frame_status status=damage_score_001fa280(s,320);
  if(status)return status;
  s->hurt_phase=VOICE;
 }
 if(s->hurt_phase==VOICE){
  const int dead=(int16_t)half(p+0x54a)<=0;
  if(dead)sh(p+0x54a,0);
  gh_player_frame_status status=hurt_sound(s,dead?0xd6:0xd7);
  if(status)return status;
  s->hurt_phase=dead?DEATH_SE:VIBRATE;
 }
 if(s->hurt_phase==DEATH_SE){
  if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
  if(status)return fail(s,pc?pc:0x2ca718,status);
  s->hurt_phase=DEATH_RANK;
 }
 if(s->hurt_phase==DEATH_RANK){
  const gh_player_frame_status status=damage_score_001fa280(s,1000);
  if(status)return status;
  sh(p+0x434,half(p+0x434)|8u);s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE){
  const gh_player_frame_status status=hurt_vibration_0012c348(s,2);
  if(status)return status;
  s->hurt_phase=DONE;
 }
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status em0a_grab_camera_exit(gh_game_player_frame *s,int escape)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
 gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
 if(status)return fail(s,pc?pc:0x124f60,status);
 put(p+0x15f4,w(p+0x15f4)&~2u);
 p[0x2f4]=escape?0:1;
 p[0x2f5]=escape?0:4;
 p[0x2f6]=p[0x2f7]=0;
 return GH_PLAYER_FRAME_OK;
}

/* Original 11BAF8 paired catch, damage and escape animation phases. */
static gh_player_frame_status hurt_r103_em14_sphere_0011b3e8(gh_game_player_frame *s)
{
 enum { VOICE=1,CUE_FIRST,CUE_SECOND,VIBRATION,BIND,FACE,CAMERA,SAMPLE,EXIT,ROTATE,TRANSLATE };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(b->work->room!=0x103||p[0x2f7]||p[0x2f6]>1)
  return fail(s,0x11b3e8,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase)s->hurt_phase=p[0x2f6]?CAMERA:VOICE;
 while(s->hurt_phase>=VOICE&&s->hurt_phase<=CUE_SECOND){
  static const uint16_t programs[]={0xcf,0x2d,0x32};
  const gh_player_frame_status status=hurt_sound(s,(int16_t)programs[s->hurt_phase-VOICE]);
  if(status)return status;
  s->hurt_phase++;
 }
 if(s->hurt_phase==VIBRATION){
  put(p+0x54c,0x40a00000u);
  const gh_player_frame_status status=hurt_vibration_0012c348(s,2);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  if(!b->initialize_motion||!b->resource||b->resource_bytes<0x278||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+0x270),.sequence_candidate_offset=w(b->resource+0x274),
   .start_frame_bits=0x41700000u,.blend_frames=2,.release_previous_sequence=1};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=FACE;
 }
 if(s->hurt_phase==FACE){
  if(b->take_object){
   const gh_title_player_view *source=NULL;
   if(gh_hitarea_object_last_hit_actor(b->take_object,&source))
    return fail(s,0x11b4f8,GH_PLAYER_FRAME_UNSUPPORTED);
   if(source){
    if(!source->alias_f0||!actor->alias_f0)return fail(s,0x11b510,GH_PLAYER_FRAME_UNSUPPORTED);
    const float x=sub(number(w(source->alias_f0)),number(w(actor->alias_f0)));
    const float z=sub(number(w(source->alias_f0+8)),number(w(actor->alias_f0+8)));
    float yaw;
    if(gh_game_angle_001f8180(x,z,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
     return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);
    sf(p+0x104,yaw);
   }
  }
  put(p+0x15b0,30);
  p[0x2f6]=1;
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=s->motion_ended?EXIT:ROTATE;
 }
 if(s->hurt_phase==EXIT){
  const gh_player_frame_status status=em0a_grab_camera_exit(s,1);
  if(status)return status;
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
 return GH_PLAYER_FRAME_OK;
}

/* Original paired receivers at 11BAF8 and 11BF20. */
static gh_player_frame_status hurt_paired_grab(gh_game_player_frame *s)
{
 enum { CUE=1, PLACE, BIND, AUX, FOLLOW, ESCAPE_SCORE, CAMERA, SAMPLE,
   EXIT_CAMERA, ROTATE, TRANSLATE, TIMER, DAMAGE_SCORE, DAMAGE, DAMAGE_VOICE,
   DEATH_SE, DEATH_SCORE, VIBRATE, ESCAPE_INPUT, ESCAPE_CAMERA };
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *actor=&b->player->view,*attacker=b->grab_attacker;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 const int r104=s->state_entry==0x11bf20;
 const int r202=r104&&registered_r202_paired_attacker(b);
 /* R702's own registered EM1E MD2 lends the original C80/C88/C90.
  * Runtime20D is authenticated through the live lender, never PL00's MD. */
 gh_enemy_ems_live r702_live = {0};
 const int r702_md2 = !r104 && b->work->room == 0x702 && registered_md2_grab_attacker(b) &&
                      !gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &r702_live) &&
                      r702_live.model && r702_live.model->motion_owner &&
                      gh_r702_md2_binding(&r702_live.model->motion_owner->b);
 gh_enemy_ems_live em4f_live = {0};
 const int em4f =
     !r104 && (b->work->room == 0x805 || b->work->room == 0x301) && b->enemies && b->grab_attacker_handle &&
     !b->grab_attacker_retired && !gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &em4f_live) &&
     em4f_live.enemy202 && em4f_live.model && em4f_live.model->motion_owner &&
     &em4f_live.enemy202->entry.object.view == attacker &&
     (gh_r805_em4f_attack_binding(&em4f_live.model->motion_owner->b) ||
      gh_r301_em0c_grab_resource(&em4f_live.model->motion_owner->b) ||
      gh_r506_md2_grab_resource(&em4f_live.model->motion_owner->b)) && registered_md2_grab_attacker(b);
 if (!actor->alias_f0 || !attacker || !attacker->bytes || attacker->size <= 0x1650 ||
     attacker->original_vtable214 != 0x4479c8 ||
     w(attacker->bytes + 0x564) != (r104   ? (r202 ? 0x251u : 0x250u)
                                    : r702_md2 ? 0x20du
                                    : em4f ? em4f_live.enemy202->entry.request.dependency_kind
                                           : 0x20au))
   return fail(s, s->state_entry, GH_PLAYER_FRAME_UNSUPPORTED);
 const uint8_t *source=attacker->bytes;
 const int md2=(b->work->room==0x100&&!half(source+0x640)&&source[0x1650]==3)||
    registered_md2_grab_attacker(b);
 const int r102=b->work->room==0x102&&half(source+0x640)==2&&source[0x1650]==5&&
    attacker->size>=0x16c8&&!w(source+0x16c4);
 const int em03=r202||(b->work->room==0x104&&attacker->size>0x1651&&
    half(source+0x2fe)==0x203&&!half(source+0x640)&&w(source+0x1644)==0x80000u&&
    !source[0x1650]&&!source[0x1651]);
 if(r104?!em03:(!md2&&!r102&&!r103_grab_attacker(b->work,attacker,0x20a)))
  return fail(s,s->state_entry,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  put(p+0x54c,0x40a00000u);
  put(p+0x250,w(p+0x250)|0x10000u);
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,&b->player->view,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  b->init->enemies[0x53c]=2;
  s->hurt_sample_phase=p[0x2f6];
  switch(s->hurt_sample_phase){
   case 0:s->hurt_phase=CUE;break;
   case 1:s->hurt_phase=FOLLOW;break;
   case 2:s->hurt_phase=BIND;break;
   case 4:s->hurt_phase=ESCAPE_SCORE;break;
   case 3:case 5:s->hurt_phase=CAMERA;break;
   default:return GH_PLAYER_FRAME_OK;
  }
 }
 if(s->hurt_phase==CUE){
  gh_player_frame_status status=hurt_sound(s,0xcf);
  if(status)return status;
  s->hurt_phase=PLACE;
 }
 if(s->hurt_phase==PLACE){
  const uint32_t x_offset=r104?0xbd32fec5u:0xbe2b020cu;
  const uint32_t z_offset=r104?0x3f9d0e56u:0x3f8240b8u;
  gh_player_frame_status status=place_grab_001299f0(s,attacker,x_offset,z_offset);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==ESCAPE_SCORE){
  gh_player_frame_status status=damage_score_001fa280(s,-100);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  const size_t row=(r104?0x1a7cu:0xc80u)+4u*s->hurt_sample_phase;
  const gh_object_view *resource=&b->grab_resource;
  if(!b->initialize_motion||!resource->bytes||!resource->file_extent_known||
     resource->file_extent<row+8||resource->file_extent>resource->size)
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=resource->bytes,.resource_bytes=resource->size,.motion_offset=w(resource->bytes+row),
   .sequence_candidate_offset=w(resource->bytes+row+4),.release_previous_sequence=1,.rate=b->rate,
   .blend_frames=s->hurt_sample_phase?3:0};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  if(s->hurt_sample_phase){
   if(s->hurt_sample_phase==2)put(p+0x15b0,r104?5:25);
   ++p[0x2f6];
   s->hurt_phase=CAMERA;
  }else s->hurt_phase=AUX;
 }
 if(s->hurt_phase==AUX){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  put(p+0x15b0,30);
  sh(p+0x56e,15);
  p[0x2f6]=1;
  s->hurt_phase=FOLLOW;
 }
 if(s->hurt_phase==FOLLOW){
  const uint16_t frames=half(p+0x56e);
  if(frames){
   float xyz[3],delta[3];
   memcpy(xyz,actor->alias_f0,12);
   memcpy(delta,attacker->bytes+0x550,12);
   for(unsigned i=0;i<3;i++){
    volatile float next=xyz[i]+delta[i];
    if(!isfinite(next))return fail(s,0x11bca0,GH_PLAYER_FRAME_NUMERIC);
    xyz[i]=next;
   }
   sh(p+0x56e,(uint16_t)(frames-1));
   memcpy(actor->alias_f0,xyz,12);
  }
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ROTATE;
  if(s->motion_ended){
   if(p[0x2f6]==1)p[0x2f6]=2;
   else if(p[0x2f6]==3&&(int16_t)half(p+0x54a)<1)b->work->flags|=8;
   else s->hurt_phase=EXIT_CAMERA;
  }
 }
 if(s->hurt_phase==EXIT_CAMERA){
  gh_player_frame_status status=em0a_grab_camera_exit(s,s->hurt_sample_phase>=4);
  if(status)return status;
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(s->hurt_sample_phase<2)return GH_PLAYER_FRAME_OK;
  s->hurt_phase=s->hurt_sample_phase<4?TIMER:ESCAPE_INPUT;
 }
 if(s->hurt_phase==ESCAPE_INPUT){
  gh_player_frame_status status=hurt_input_00123938(s);
  if(status)return status;
  if(!(s->input_result||(half(p+0x3ac)&0x20))||(!r104&&!(w(p+0x15f4)&2u)))
   return GH_PLAYER_FRAME_OK;
  s->hurt_phase=ESCAPE_CAMERA;
 }
 if(s->hurt_phase==ESCAPE_CAMERA)return em0a_grab_camera_exit(s,1);
 if(s->hurt_phase==TIMER){
  const uint32_t remaining=w(p+0x15b0);
  if(remaining)put(p+0x15b0,remaining-1);
  if(remaining!=1)return GH_PLAYER_FRAME_OK;
  s->hurt_phase=DAMAGE_SCORE;
 }
 if(s->hurt_phase==DAMAGE_SCORE){
  gh_player_frame_status status=damage_score_001fa280(s,320);
  if(status)return status;
  s->hurt_phase=DAMAGE;
 }
 if(s->hurt_phase==DAMAGE){
  volatile float power=number(w(attacker->bytes+0x76c))*(r104?50.0f:30.0f);
  if(!isfinite(power)||power<-2147483648.0f||power>=2147483648.0f)
   return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
  gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)power);
  if(status)return status;
  s->hurt_phase=DAMAGE_VOICE;
 }
 if(s->hurt_phase==DAMAGE_VOICE){
  const int dead=(int16_t)half(p+0x54a)<1;
  gh_player_frame_status status=hurt_sound(s,dead?0xd6:0xd7);
  if(status)return status;
  s->hurt_phase=dead?DEATH_SE:VIBRATE;
 }
 if(s->hurt_phase==DEATH_SE){
  /* Original11BDD8..11BDEC also calls D6, DieDemoStart and the rank
   * penalty in this order; this tail is shared with11BF20. */
  if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
  if(status)return fail(s,pc?pc:0x2ca718,status);
  s->hurt_phase=DEATH_SCORE;
 }
 if(s->hurt_phase==DEATH_SCORE){
  gh_player_frame_status status=damage_score_001fa280(s,1000);
  if(status)return status;
  sh(p+0x434,half(p+0x434)|8u);
  s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE)return hurt_vibration_0012c348(s,2);
 return fail(s,s->state_entry,GH_PLAYER_FRAME_UNSUPPORTED);
}

/* Original R103 placement for Gene, the EM15 owner and its live EM14 partner. */
static gh_player_frame_status place_r103_boss_throw(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *actor=&b->player->view,*attacker=b->grab_attacker;
 gh_game_title_player *em14=b->init->enemy_r103_boss[0];
 gh_title_player_view *partner=em14?&em14->view:NULL;
 uint8_t *p=actor->bytes;
 if(!actor->alias_f0||!attacker->alias_f0||
    (partner&&(!partner->bytes||partner->size<0x642||!partner->alias_f0||
     half(partner->bytes+0x2fe)!=0x204||w(partner->bytes+0x564)!=0x214||
     half(partner->bytes+0x640)||partner->original_vtable214!=0x4479c8)))
  return fail(s,0x11d4b0,GH_PLAYER_FRAME_UNSUPPORTED);
 if(partner&&(int16_t)half(partner->bytes+0x54a)<1)partner=NULL;
 const float yaw=number(w(p+0x104));
 float sn,cs,player_xyz[4],attacker_xyz[4],partner_xyz[4],opposite;
 uint32_t pc=0;
 if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sn,&cs,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x147988,GH_PLAYER_FRAME_UNSUPPORTED);
 volatile float reversed=yaw+number(0x40490fdb);
 if(gh_id_angle_reference_001f7d48(reversed,&opposite))
  return fail(s,0x1f7d48,GH_PLAYER_FRAME_NUMERIC);
 const float stage_basis[16]={cs,0,-sn,0,0,1,0,0,sn,0,cs,0,5.5f,0,-94.5f,1};
 const float stage_offset[3]={0,0,4};
 if(gh_scene_at_apply_world_001508d8(stage_basis,stage_offset,player_xyz))
  return fail(s,0x30a2b0,GH_PLAYER_FRAME_NUMERIC);
 const float pair_basis[16]={cs,0,-sn,0,0,1,0,0,sn,0,cs,0,
    player_xyz[0],player_xyz[1],player_xyz[2],1};
 const float attacker_offset[3]={number(0xbf1ae148),0,number(0xbd95b574)};
 const float partner_offset[3]={number(0xc009b08a),0,number(0xc0833eab)};
 if(gh_scene_at_apply_world_001508d8(pair_basis,attacker_offset,attacker_xyz)||
    (partner&&gh_scene_at_apply_world_001508d8(pair_basis,partner_offset,partner_xyz)))
  return fail(s,0x30a2b0,GH_PLAYER_FRAME_NUMERIC);
 memcpy(actor->alias_f0,player_xyz,12);
 memcpy(attacker->alias_f0,attacker_xyz,12);
 sf(attacker->bytes+0x104,opposite);
 if(partner){
  volatile float partner_yaw=yaw+number(0x3fc90fdb);
  memcpy(partner->alias_f0,partner_xyz,12);
  sf(partner->bytes+0x104,partner_yaw);
  memcpy(partner->bytes+0x2f4,(const uint8_t[4]){0,0x52,2,0},4);
 }
 p[0x2f7]=partner!=NULL;
 return GH_PLAYER_FRAME_OK;
}

/* 120BC0 takes the PL00 view from 129718, then borrows row 22 via
 * 23A300. Only the attacker owns the row. Verify the captured handle
 * again on each sample, even when the attacker has changed action. */
static int r203_grab_lender(const gh_player_frame_bindings*b)
{
 gh_enemy_ems_live live={0};
 if(!b->enemies||!b->grab_attacker_handle||b->grab_attacker_retired||!b->grab_attacker||
    gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)||!live.enemy202||
    live.devil||live.enemy202->entry.b.init!=b->init||live.actor!=&live.enemy202->entry.object||
    &live.actor->view!=b->grab_attacker||live.model!=&live.enemy202->entry.initialize.model.model||
    live.enemy202->entry.b.work!=b->work||live.enemy202->entry.handle!=b->grab_attacker_handle||
    !gh_actor_motion_r203_charge_owner(&live.enemy202->motion.motion.b))return 0;
 const gh_object_view*r=&live.enemy202->entry.resource;
 return r->bytes&&r->file_extent_known&&r->file_extent>=0x1e64&&r->file_extent<=r->size&&
   r->bytes==b->grab_resource.bytes&&r->size==b->grab_resource.size&&
   b->grab_resource.file_extent_known&&b->grab_resource.file_extent==r->file_extent&&
   r->source.owner==b->grab_resource.source.owner&&r->source.generation==b->grab_resource.source.generation;
}

#include "game_actor_motion_r203_shield_hold.h"
#include "game_player_frame_r203_shield_hold.inc"
#include "game_player_frame_em56_hold.inc"
#include "game_actor_motion_em42_hold.h"
#include "game_player_frame_em65_hold.inc"
#include "game_enemy_r602_hold.h"
#include "game_player_frame_em64_hold.inc"
#include "game_player_frame_em42_hold.inc"
#include "game_player_frame_r702_far_hold.inc"
#include "game_player_frame_r200_em1a_near_hold.inc"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_late_take.h"
#include "game_player_frame_em79_hold.inc"
#include "game_player_frame_em79_hold17.inc"
#include "game_player_frame_r700_native10.inc"
#include "game_player_frame_r700_em0f64.inc"
static gh_player_frame_status hurt_boss_throw(gh_game_player_frame *s)
{
 enum { PREPARE=1, PLACE, BIND, SCORE, CAMERA, SAMPLE, EXIT_CAMERA, ROTATE,
    TRANSLATE, IMPACT, DAMAGE, SOUND, DEATH, DEATH_SCORE, VIBRATE,
    CHARGE_DAMAGE, CHARGE_SCORE, CHARGE_PLACE, CHARGE_SOUND, CHARGE_VIBRATION };
 const int charge=s->state_entry==0x120bc0;
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 const gh_title_player_view *attacker=b->grab_attacker;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(charge){
  if(half(p+0x2f4)!=0x1b01||p[0x2f6]>1||p[0x2f7]||!r203_grab_lender(b)||
     (!p[0x2f6]&&w(attacker->bytes+0x2f4)!=0x61b00u))
   return fail(s,0x120bc0,GH_PLAYER_FRAME_UNSUPPORTED);
 }else if(b->work->room!=0x103||!attacker||!attacker->bytes||attacker->size<0x16c8||
    attacker->original_vtable214!=0x4479c8||half(attacker->bytes+0x2fe)!=0x204||
    w(attacker->bytes+0x564)!=0x215||half(attacker->bytes+0x640)!=1||attacker->bytes[0x1650]!=15||
    p[0x2f6]>1||p[0x2f7]>1)
  return fail(s,0x11d4b0,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase)s->hurt_phase=PREPARE;
 if(s->hurt_phase==PREPARE){
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,actor,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!charge)put(p+0x15f4,w(p+0x15f4)|0x2000u);
  put(p+0x250,w(p+0x250)|0x10000u);
  put(p+0x54c,0x40a00000u);
  b->init->enemies[0x53c]=2;
  s->hurt_phase=p[0x2f6]?CAMERA:PLACE;
 }
 if(s->hurt_phase==PLACE){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  if(charge)s->hurt_phase=CHARGE_DAMAGE;
  else{
   const gh_player_frame_status status=place_r103_boss_throw(s);
   if(status)return status;
   s->hurt_phase=BIND;
  }
 }
 if(s->hurt_phase==CHARGE_DAMAGE){
  volatile float power=number(w(attacker->bytes+0x76c))*30.0f;
  if(!isfinite(power)||power<0||power>=2147483648.0f)
   return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
  const gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)power);
  if(status)return status;
  s->hurt_phase=CHARGE_SCORE;
 }
 if(s->hurt_phase==CHARGE_SCORE){
  const gh_player_frame_status status=damage_score_001fa280(s,320);
  if(status)return status;
  s->hurt_phase=CHARGE_PLACE;
 }
 if(s->hurt_phase==CHARGE_PLACE){
  const gh_player_frame_status status=place_grab_001299f0(s,attacker,0x3cdfa440,0x3faf3b64);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  uint32_t target;
  if(charge&&(!elf_word(b,0x43a528,&target)||target!=0x23a5a0))
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const size_t row=charge?0x1e5c:p[0x2f7]?0x1bb0:0x1bb8;
  const gh_object_view *resource=&b->grab_resource;
  if(!b->initialize_motion||!resource->bytes||!resource->file_extent_known||
     resource->file_extent<row+8||resource->file_extent>resource->size)
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=resource->bytes,.resource_bytes=resource->size,.rate=b->rate,
   .motion_offset=w(resource->bytes+row),.sequence_candidate_offset=w(resource->bytes+row+4),
   .release_previous_sequence=charge};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=charge?CHARGE_SOUND:SCORE;
 }
 if(s->hurt_phase==CHARGE_SOUND){
  const gh_player_frame_status status=hurt_sound(s,(int16_t)half(p+0x54a)<1?0xd6:0xd7);
  if(status)return status;
  s->hurt_phase=CHARGE_VIBRATION;
 }
 if(s->hurt_phase==CHARGE_VIBRATION){
  const gh_player_frame_status status=hurt_vibration_0012c348(s,2);
  if(status)return status;
  put(p+0x15b0,1);sh(p+0x56e,15);p[0x2f6]=1;s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==SCORE){
  const gh_player_frame_status status=damage_score_001fa280(s,320);
  if(status)return status;
  put(p+0x15b0,1);
  p[0x2f6]=1;
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ROTATE;
  if(s->motion_ended){
   if((int16_t)half(p+0x54a)<1)b->work->flags|=8;
   else s->hurt_phase=EXIT_CAMERA;
  }
 }
 if(s->hurt_phase==EXIT_CAMERA){
  const gh_player_frame_status status=em0a_grab_camera_exit(s,0);
  if(status)return status;
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(charge||!(half(p+0x3ac)&1u)||!w(p+0x15b0))return GH_PLAYER_FRAME_OK;
  put(p+0x15b0,0);
  s->hurt_phase=DAMAGE;
 }
 if(s->hurt_phase==DAMAGE){
  volatile float power=number(w(attacker->bytes+0x76c))*(p[0x2f7]?40.0f:25.0f);
  if(!isfinite(power)||power<0||power>=2147483648.0f)
   return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
  const gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)power);
  if(status)return status;
  s->hurt_phase=SOUND;
 }
 if(s->hurt_phase==SOUND){
  const int dead=(int16_t)half(p+0x54a)<1;
  const gh_player_frame_status status=hurt_sound(s,dead?0xd6:0xd7);
  if(status)return status;
  s->hurt_phase=dead?DEATH:VIBRATE;
 }
 if(s->hurt_phase==DEATH){
  if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
  if(status)return fail(s,pc?pc:0x2ca718,status);
  s->hurt_phase=DEATH_SCORE;
 }
 if(s->hurt_phase==DEATH_SCORE){
  const gh_player_frame_status status=damage_score_001fa280(s,1000);
  if(status)return status;
  sh(p+0x434,half(p+0x434)|8u);
  s->hurt_phase=VIBRATE;
 }
 if(s->hurt_phase==VIBRATE)return hurt_vibration_0012c348(s,2);
 return fail(s,0x11d4b0,GH_PLAYER_FRAME_UNSUPPORTED);
}

static gh_player_frame_status player_turn_0010c930(gh_game_player_frame *s)
{
 enum { BIND=1, TURN, SAMPLE, ROTATE, TRANSLATE, INPUT, DOOR, CARRIED };
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!s->hurt_phase){
  if((int16_t)half(p+0x54a)<1)sh(p+0x54a,1);
  put(p+0x5a8,0x3fc00000u);
  put(p+0x444,(half(p+0x434)&4u)?0xbfc00000u:0x3fc00000u);
  if(p[0x2f6]==0){
   sh(p+0x5e0,0);
   sh(p+0x5e2,0);
   if((int8_t)p[0x648]>10)p[0x648]=10;
   s->hurt_phase=BIND;
  }else s->hurt_phase=p[0x2f6]==1?TURN:INPUT;
 }
 if(s->hurt_phase==BIND||s->hurt_phase==CARRIED){
  if(!b->auxiliary_bindings_known||!b->initialize_motion||!b->resource||b->resource_bytes<0x68)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  if(s->hurt_phase==BIND&&(b->aux_6a0||w(p+0x6a0))){
   const gh_player_frame_status status=gh_player_carry_begin(b,GH_CARRY_BACK,&pc);
   if(status)return fail(s,pc?pc:0x2a8578,status);
   s->hurt_phase=CARRIED;
  }
  const unsigned row=s->hurt_phase==CARRIED?gh_player_carry_rows[GH_CARRY_BACK].player_motion:0x60;
  if(b->resource_bytes<row+8)return fail(s,0x2a8578,GH_PLAYER_FRAME_ARGUMENT);
  gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+row),
   .sequence_candidate_offset=w(b->resource+row+4),.blend_frames=10,.release_previous_sequence=1,.rate=b->rate};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  ++p[0x2f6];
  s->hurt_phase=TURN;
 }
 if(s->hurt_phase==TURN){
  if(p[0x61f]){
   const float stick=number(w(p+0x608)),direction=number(w(p+0x604)),yaw=number(w(p+0x104));
   uint32_t maximum_bits;
   if(!elf_word(b,0x3bd478,&maximum_bits)||!isfinite(stick)||!isfinite(direction)||!isfinite(yaw))
    return fail(s,0x10ca40,GH_PLAYER_FRAME_NUMERIC);
   const float maximum=number(maximum_bits);
   if(!isfinite(maximum)||maximum<0)return fail(s,0x10ca40,GH_PLAYER_FRAME_NUMERIC);
   const float remaining=sub(sub(number(0x40490fdb),stick),number(0x3f060a92));
   volatile float candidate=(remaining>0?remaining:0)*0.4f;
   const float turn=maximum<candidate?maximum:candidate;
   float result;
   volatile float sum=yaw+(direction<0?-turn:turn);
   if(gh_id_angle_reference_001f7d48(sum,&result))
    return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   sf(p+0x104,result);
  }
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_bindings *source=&b->idle_input_bindings->frame;
  if(source->player!=b->player||source->init!=b->init||source->work!=b->work||
     source->current_player!=b->current_player)return fail(s,0x123938,GH_PLAYER_FRAME_ARGUMENT);
  if(!s->input_started){
   gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);
   s->input_started=1;
  }
  gh_player_frame_status status=gh_game_player_idle_input_00123938(b->idle_input,
    b->idle_input_bindings,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  s->hurt_phase=DOOR;
 }
 if(s->input_result)return GH_PLAYER_FRAME_OK;
 gh_player_frame_status status=gh_game_player_idle_cleanup_0012bfb8(b->idle_input);
 return status?fail(s,b->idle_input->frontier?b->idle_input->frontier:0x12bfb8,status):GH_PLAYER_FRAME_OK;
}

/* Original PL00 00/04 quick turn at 10CB10. */
static gh_player_frame_status quick_turn_0010cb10(gh_game_player_frame *s)
{
 enum { BIND=1, SAMPLE, EXIT, ROTATE, TRANSLATE, INPUT };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!s->hurt_phase){
  uint32_t rate;
  /* 10CB10 dispatches by phase. The unarmed motion at 7C/80 belongs
   * to PL00, independent of the room and the current Heat level. */
  if(p[0x2f7]||!elf_word(b,0x3bd488,&rate))
   return fail(s,0x10cb10,GH_PLAYER_FRAME_UNSUPPORTED);
  if((int16_t)half(p+0x54a)<1)sh(p+0x54a,1);
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  put(p+0x15f0,rate);
  s->hurt_phase=p[0x2f6]?SAMPLE:BIND;
 }
 if(s->hurt_phase==BIND){
  if(!b->auxiliary_bindings_known||b->aux_6a0||w(p+0x6a0)||!b->initialize_motion||
     !b->model||!b->resource||b->resource_bytes<0x84||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  sh(p+0x5e0,0);
  sh(p+0x5e2,0);
  p[0x648]=0;
  put(p+0x640,0);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+0x7c),.sequence_candidate_offset=w(b->resource+0x80),
   .blend_frames=5,.release_previous_sequence=1};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  p[0x2f6]=1;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=s->motion_ended?EXIT:ROTATE;
 }
 if(s->hurt_phase==EXIT){
  if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=INPUT;
 }
 return hurt_input_00123938(s);
}

static gh_player_frame_status lateral_dodge_focus(gh_game_player_frame *s,int turn)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 const uint32_t handle=w(p+0x640);
 const gh_player_idle_input_bindings *input=b->idle_input_bindings;
 if(!input||input->targets.player!=&b->player->view)
  return fail(s,0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
 uint32_t pc=0;
 gh_player_target target={.handle=handle};
 gh_player_target_status status;
 if(handle){
  if(!input->targets.resolve)return fail(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  status=input->targets.resolve(input->targets.context,handle,&target.view,&pc);
  if(status)return fail(s,pc?pc:0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
 }
 if(!turn||!handle){
  status=gh_player_dodge_target_00124540(&input->targets,b->init,&target,&pc);
  if(status)return fail(s,pc?pc:0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
 }
 if(turn&&target.handle){
  if(!target.view.bytes||target.view.original_vtable214!=0x4479c8||
     b->player->view.alias_f0!=p+0xb0)
   return fail(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  float origin[3],position[3],delta;
  memcpy(origin,b->player->view.alias_f0,sizeof origin);
  status=gh_enemy_target_position_bound(&input->targets,&target.view,position);
  if(status)return fail(s,0x275978,GH_PLAYER_FRAME_UNSUPPORTED);
  const float yaw=number(w(p+0x104));
  volatile float cap=number(0x3e490fdb)*number(w((const uint8_t*)b->work+0x55c));
  status=gh_player_target_angle_002da038(b->elf,b->elf_bytes,origin,position,yaw,cap,&delta,&pc);
  if(status)return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
  volatile float sum=yaw+delta;
  float wrapped;
  if(gh_id_angle_reference_001f7d48(sum,&wrapped))
   return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
  sf(p+0x104,wrapped);
 }
 return GH_PLAYER_FRAME_OK;
}

/* Original Roulette accepts unlocked save slots plus the unconditional row 0B.
 * The stored icon is the original zero-based TIM2 entry in the language bundle. */
static int roulette_unlocked(gh_core_save_view save,unsigned id)
{
 return id == 0xb || gh_reel_equipped(save, id);
}

/* 1259F8..125ED4. The menu availability tables and the later cast
 * dispatch are different. A disabled row remains visible in the wheel. */
static gh_player_frame_status roulette_disabled(gh_game_player_frame *s, unsigned id,
                                                const gh_player_target *target, float distance_sq,
                                                unsigned stock, uint8_t *disabled)
{
  const gh_player_frame_bindings *b = &s->b;
  const uint8_t *p = b->player->view.bytes;
  const uint8_t *enemy = target->handle ? target->view.bytes : NULL;
  const unsigned kind = enemy ? w(enemy + 0x564) : 0;
  const int alive = enemy && (int16_t)half(enemy + 0x54a) > 0;
  uint32_t range, cost;
  if (id >= GH_REEL_EMPTY || !elf_word(b, 0x41c910 + 4 * id, &range) ||
      !elf_word(b, 0x41c990 + 4 * id, &cost))
    return fail(s, 0x1259f8, GH_PLAYER_FRAME_UNSUPPORTED);
  int deny = 0;
  switch (range) {
  case 0x125b0c:
    break;
  case 0x125a1c:
    deny = !alive || distance_sq > gh_reel_range_squared(kind, 0);
    break;
  case 0x125ad8:
    deny = !alive;
    break;
  default:
    return fail(s, 0x125a14, GH_PLAYER_FRAME_UNSUPPORTED);
  }
  switch (cost) {
  case 0x125b84:
    break;
  case 0x125b40:
    deny |= stock < 2;
    break;
  case 0x125b54:
    deny |= stock < 3;
    break;
  default:
    return fail(s, 0x125b38, GH_PLAYER_FRAME_UNSUPPORTED);
  }
  if (id == 25 && enemy) {
    int blocked = 0;
    uint32_t pc = 0;
    const gh_player_target_bindings *targets = &b->idle_input_bindings->targets;
    if (gh_player_roulette_obstructed_00125b84(targets, target, &blocked, &pc))
      return fail(s, pc ? pc : 0x131e10, GH_PLAYER_FRAME_UNSUPPORTED);
    deny |= blocked;
  }
  if (id == 8 || id == 9)
    deny |= (int16_t)half(p + 0x54a) >= (int16_t)half(p + 0x548);
  if (id == 0 || id == 30)
    deny |= number(w(b->init->heat + 4)) >= number(w(b->init->heat));
  if (enemy) {
    if (kind == 0x260 || kind == 0x264 || kind == 0x265 || kind == 0x26a)
      deny |= id == 2 || id == 7 || id == 27 || (kind == 0x26a && id == 25);
    const unsigned type = half(enemy + 0x2fe);
    if ((type < 0x200 || type >= 0x300) && id >= 2 && id <= 27) {
      uint32_t branch;
      if (!elf_word(b, 0x41ca10 + 4 * (id - 2), &branch) || (branch != 0x125eb8 && branch != 0x125ed4))
        return fail(s, 0x125eb0, GH_PLAYER_FRAME_UNSUPPORTED);
      deny |= branch == 0x125eb8;
    }
  }
  *disabled = (uint8_t)deny;
  return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status roulette_open_00125048(gh_game_player_frame *s)
{
 static const uint32_t source_address[]={0x3bd4a8,0x3bd4f8,0x3bd518};
 static const unsigned source_count[]={19,8,2};
 static const uint8_t icon[]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,17,16,18,20,21,22,
     23,24,25,26,30,27,19,28,29,1};
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 const gh_player_target_bindings *targets=&b->idle_input_bindings->targets;
 gh_game_action_buttons *manager=b->idle_input_bindings->action_buttons;
 if(!b->save.bytes||b->save.size<GH_CORE_SAVE_BYTES||!manager)
  return fail(s,0x125048,GH_PLAYER_FRAME_ARGUMENT);
 const uint8_t *work=(const uint8_t *)b->work;
 unsigned rank;
 if(gh_core_save_game_level_001fa010(b->save,b->elf,b->elf_bytes,&rank))
  return fail(s,0x1fa010,GH_PLAYER_FRAME_UNSUPPORTED);
 const unsigned costume=b->save.bytes[0xae];
 const int debug_rows=(w(work+0x58c)&0x80000u)!=0;
 const int unlock_rows=(w(work+0x594)&2u)!=0;
 if(debug_rows)
  return fail(s,0x125048,GH_PLAYER_FRAME_UNSUPPORTED);
 /* 125120 checks difficulty, rank and Work+5B1 in every room. */
 const int bonus_check=(int8_t)b->save.bytes[0x1f]!=2&&rank>=2;
 const int bonus_room=bonus_check&&work[0x5b1];
 if(bonus_check&&!bonus_room&&(w(b->save.bytes+0x14)&0x04000000u))
  return fail(s,0x125174,GH_PLAYER_FRAME_UNSUPPORTED);
 gh_player_target target={.handle=w(p+0x640)};
 uint32_t pc=0;
 float squared=999800.06f;
 if(target.handle){
  if(!targets->resolve||targets->resolve(targets->context,target.handle,&target.view,&pc)||
     !target.view.bytes||target.view.size<0x568)
   return fail(s,pc?pc:0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  float destination[3],origin[3];
  if(gh_player_throw_target_position(targets,&target,destination,&pc))
   return fail(s,pc?pc:0x275978,GH_PLAYER_FRAME_UNSUPPORTED);
  memcpy(origin,b->player->view.alias_f0,sizeof origin);
  const float x=sub(destination[0],origin[0]),z=sub(destination[2],origin[2]);
  const volatile float xx=x*x,zz=z*z;
  squared=add(xx,zz);
  if(!isfinite(squared))return fail(s,0x1f7eb0,GH_PLAYER_FRAME_NUMERIC);
 }
 unsigned stock=0;
 const unsigned slots=b->save.bytes[0x156]<6?b->save.bytes[0x156]:6;
 for(unsigned i=0;i<slots;i++)stock+=b->save.bytes[0xa8+i]!=0;
 gh_roulette_option rows[GH_ACTION_ROULETTE_LIMIT];
 unsigned used=0;
 gh_game_mt random=b->init->random;
 for(unsigned group=0;group<3;group++){
  uint8_t commands[20];
  unsigned count=0;
  const int alternate_costume=costume<8&&(costume&1u);
  for(unsigned i=0;i<source_count[group];i++){
   uint32_t id;
   if(!elf_word(b,source_address[group]+i*4,&id)||id>=sizeof(icon))
    return fail(s,0x125048,GH_PLAYER_FRAME_ARGUMENT);
   if(group==2&&id==6&&alternate_costume)continue;
   if(roulette_unlocked(b->save,id)||unlock_rows)commands[count++]=(uint8_t)id;
  }
  if(group==0&&bonus_room)commands[count++]=15;
  if(group==2){
   if(rank>=3)commands[count++]=11;
   if(alternate_costume)commands[count++]=24;
  }
  /* 1253CC / 125434 / 12549C reset the outer counter before each
   * group. Even the first group consumes exactly ten passes. */
  for(unsigned pass=0;pass<10;++pass){
   for(unsigned i=0;i<count;i++){
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&random,&draw))
     return fail(s,0x31cfe0,GH_PLAYER_FRAME_ARGUMENT);
    const unsigned j=draw%count;
    const uint8_t saved=commands[i];
    commands[i]=commands[j];commands[j]=saved;
   }
  }
  for(unsigned i=0;i<count;i++){
   const unsigned id=commands[i];
   if(used>=GH_ACTION_ROULETTE_LIMIT)return fail(s,0x125048,GH_PLAYER_FRAME_ARGUMENT);
   uint8_t disabled;
   gh_player_frame_status status = roulette_disabled(s, id, &target, squared, stock, &disabled);
   if (status)
     return status;
   rows[used++] = (gh_roulette_option){icon[id], (uint16_t)id, disabled};
  }
 }
 uint32_t handle;
 const gh_action_set_status status=gh_action_roulette_open_001f7900(manager,rows,used,
    (const float *)(const void *)(p+0x80),&handle,&pc);
 if(status)return fail(s,pc?pc:0x1f7900,GH_PLAYER_FRAME_UNSUPPORTED);
 b->init->random=random;
 put(p+0x165c,handle);
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status roulette_restore_camera(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 if(!s->idle_end_prefix_done&&(w(p+0x15f4)&2u)){
  put(p+0x15f4,w(p+0x15f4)&~2u);
  s->idle_end_prefix_done=1;
 }
 if(!s->idle_end_prefix_done)return GH_PLAYER_FRAME_OK;
 if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
 uint32_t pc=0;
 const gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
 return status?fail(s,pc?pc:0x124f60,status):GH_PLAYER_FRAME_OK;
}

/* PL00 00/2B calls 114608 while the original Roulette animation is active. */
static gh_player_frame_status roulette_00114608(gh_game_player_frame *s)
{
 enum { CAMERA=1, BIND, TRACK, MARK, LIGHT, CHECK_WHEEL, WHEEL_SOUND, WHEEL_RATE, WHEEL_SPARK, SAMPLE, ROTATE, TRANSLATE, INPUT, END_CAMERA, END_ABORT, INPUT_ABORT, INPUT_CAMERA };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 const gh_player_idle_input_bindings *input=b->idle_input_bindings;
 uint32_t pc=0;
 if(!gh_reel_scene_bound(b->work->room)||p[0x2f7]||p[0x2f6]>1)
  return fail(s,0x114608,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!input||input->targets.player!=actor||!actor->alias_f0)
  return fail(s,0x124540,GH_PLAYER_FRAME_ARGUMENT);
 const gh_player_target_bindings *targets=&input->targets;
 if(!s->hurt_phase){
  if(!p[0x2f6]){
   sh(p+0x5e0,0);sh(p+0x5e2,0);
   put(p+0x640,0);p[0x648]=0;
   gh_player_target target={0};
   const gh_player_target_status status=gh_player_roulette_target_00124540(targets,b->init,&target,&pc);
   if(status)return fail(s,pc?pc:0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
   s->hurt_phase=CAMERA;
  }else s->hurt_phase=TRACK;
 }
 gh_player_target target={.handle=w(p+0x640)};
 float origin[3],destination[3];
 if(target.handle&&s->hurt_phase<=MARK){
  if(!targets->resolve)return fail(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_target_status status=targets->resolve(targets->context,target.handle,&target.view,&pc);
  if(status)return fail(s,pc?pc:0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  if(gh_player_throw_target_position(targets,&target,destination,&pc))
   return fail(s,pc?pc:0x275978,GH_PLAYER_FRAME_UNSUPPORTED);
  memcpy(origin,actor->alias_f0,sizeof origin);
 }
 if(s->hurt_phase==CAMERA){
  if(target.handle){
   if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
   if(status)return fail(s,pc?pc:0x124ec0,status);
   put(p+0x15f4,w(p+0x15f4)|2u);
  }
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  size_t row=0x220;
  if(target.handle){
   const float x=sub(destination[0],origin[0]),z=sub(destination[2],origin[2]);
   volatile float xx=x*x,zz=z*z;
   const float squared=add(xx,zz);
   if(!isfinite(squared))return fail(s,0x1f7eb0,GH_PLAYER_FRAME_NUMERIC);
   if(squared>64.0f)row=0x228;
  }
  if(!b->initialize_motion||!b->resource||b->resource_bytes<row+8||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
   .blend_frames=3,.release_previous_sequence=1};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,102);put(p+0x15bc,1);sh(p+0x568,5);++p[0x2f6];
  put(p+0x15b4,1);put(p+0x15b8,0);put(p+0x165c,0);put(p+0x161c,0);
  s->hurt_phase=TRACK;
 }
 if(s->hurt_phase==TRACK){
  if(target.handle){
   const float yaw=number(w(p+0x104));
   volatile float cap=number(0x3e490fdb)*number(w((const uint8_t *)b->work+0x55c));
   float turn;
   if(gh_player_target_angle_002da038(b->elf,b->elf_bytes,origin,destination,yaw,cap,&turn,&pc))
    return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
   float next;
   if(gh_id_angle_reference_001f7d48(add(yaw,turn),&next))
    return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   sf(p+0x104,next);
   p[0x648]=20;
   put(p+0x15f4,w(p+0x15f4)|0x800000u);
  }
  s->hurt_phase=MARK;
 }
 if(s->hurt_phase==MARK){
  if(target.handle&&!w(p+0x644)){
   gh_player_tail_target_slot *slot=b->target_644;
   if(!slot||!slot->known||slot->view||slot->expected_guest_token)
    return fail(s,0x12cc70,GH_PLAYER_FRAME_ARGUMENT);
   const gh_title_player_view *owner=NULL;
   if(b->roulette_target_owner)
    owner=b->roulette_target_owner(b->effect_context,target.handle);
   else if(b->work->room==0x103)for(unsigned i=0;i<2;i++){
    const gh_game_title_player *boss=b->init->enemy_r103_boss[i];
    if(boss&&boss->view.bytes==target.view.bytes)owner=&boss->view;
   }
   if(!owner||owner->bytes!=target.view.bytes)return fail(s,0x12cc70,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x644,target.handle);
   slot->view=owner;
   slot->expected_guest_token=target.handle;
   s->pending_effect=(gh_player_frame_effect_request){.actor=owner,.kind=0x61,.mode=6,.selector=-1};
   s->hurt_phase=LIGHT;
  }else s->hurt_phase=CHECK_WHEEL;
 }
 if(s->hurt_phase==LIGHT){
  if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->effect_create(b->effect_context,&s->pending_effect,&pc);
  if(status)return fail(s,pc?pc:0x306528,status);
  s->hurt_phase=CHECK_WHEEL;
 }
 if(s->hurt_phase==CHECK_WHEEL){
  if(half(p+0x3ac)&0x100u){
   if(w(p+0x15b4)&&!w(p+0x165c)){
    const gh_player_frame_status status=roulette_open_00125048(s);
    if(status)return status;
   }
   const uint32_t timer=w(p+0x15b0);
   if(timer){
    put(p+0x15b0,timer-1);
    s->hurt_phase=WHEEL_SOUND;
   }
   else s->hurt_phase=SAMPLE;
  }else s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==WHEEL_SOUND){
  if(!w(p+0x161c)){
   if(!b->damage_sound||!b->model)return fail(s,0x2cba48,GH_PLAYER_FRAME_UNSUPPORTED);
   s->damage_sound_request=(gh_motion_sound_request){.model=b->model,.actor=actor,.bank=0,.program=4};
   uint32_t voice=0;
   const gh_actor_motion_status status=b->damage_sound(b->damage_sound_context,
       &s->damage_sound_request,&voice,&pc);
   if(status)return fail(s,pc?pc:0x2cba48,status==GH_ACTOR_MOTION_UNSUPPORTED?
       GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
   put(p+0x161c,voice);
  }
  s->hurt_phase=WHEEL_RATE;
 }
 if(s->hurt_phase==WHEEL_RATE){
  if(!b->roulette_time_scale)return fail(s,0x292f38,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->roulette_time_scale(b->effect_context,0x3cf5c28fu,&pc);
  if(status)return fail(s,pc?pc:0x292f38,status);
  put(p+0x5a8,0x3cf5c28fu);
  put(p+0x444,(half(p+0x434)&4u)?0xbcf5c28fu:0x3cf5c28fu);
  if(w(p+0x15bc)){
   put(p+0x15bc,0);
   if(w(p+0x15f4)&0x20u)s->hurt_phase=WHEEL_SPARK;
   else s->hurt_phase=SAMPLE;
  }else s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==WHEEL_SPARK){
  if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_effect_request request={.actor=actor,.kind=14,.mode=UINT32_MAX,.selector=-1};
  const gh_player_frame_status status=b->effect_create(b->effect_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x306528,status);
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  int ended;
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ended?END_CAMERA:ROTATE;
 }
 if(s->hurt_phase==END_CAMERA){
  const gh_player_frame_status status=roulette_restore_camera(s);
  if(status)return status;
  s->hurt_phase=END_ABORT;
 }
 if(s->hurt_phase==END_ABORT){
  if(!b->damage_abort)return fail(s,0x126770,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->damage_abort(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x126770,status);
  memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  if(half(p+0x3ac)&0x10u)put(p+0x15f4,w(p+0x15f4)|0x400000u);
  s->hurt_phase=INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->input_started){
   gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);
   s->input_started=1;
  }
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(b->idle_input,input,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  if(s->input_result)s->hurt_phase=INPUT_ABORT;
 }
 if(s->hurt_phase==INPUT_ABORT){
  if(!b->damage_abort)return fail(s,0x126770,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->damage_abort(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x126770,status);
  s->hurt_phase=INPUT_CAMERA;
 }
 if(s->hurt_phase==INPUT_CAMERA)return roulette_restore_camera(s);
 return GH_PLAYER_FRAME_OK;
}

#include "game_player_roulette_command7.inc"

/* Original 112A48, ordinary command14 variant. */
static gh_player_frame_status roulette_shot_00112a48(gh_game_player_frame *s)
{
 enum { START_EFFECT=1, STOCK, BIND, SAMPLE, CAMERA_EXIT, ROTATE, TRANSLATE,
        PROJECTILE, RATE, INPUT, END_EFFECT, END_CAMERA };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!gh_reel_scene_bound(b->work->room)||
    actor->size<0x1685)
  return fail(s,0x112a48,GH_PLAYER_FRAME_UNSUPPORTED);
 /* 112C50 may replace all four action bytes. On the 112C60 exit
  * and its retries, +2F7 belongs to the next action. */
 const int cancelled=s->input_started&&s->input_result&&
     (s->hurt_phase==END_EFFECT||s->hurt_phase==END_CAMERA);
 if(!cancelled&&p[0x2f7])return fail(s,0x112a48,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  put(p+0x54c,0x41f00000);
  uint8_t *enemies=b->init->enemies;
  if((int32_t)w(enemies+0x514)<2)put(enemies+0x514,2);
  enemies[0x53c]=2;
  if((int8_t)enemies[0x538]<2)enemies[0x538]=2;
  put(p+0x15f4,w(p+0x15f4)|0x200u);
  if(!p[0x2f6]){
   p[0x648]=0;put(p+0x640,0);
   sh(p+0x5e0,0);sh(p+0x5e2,0);
   p[0x1684]=1;
   s->hurt_phase=START_EFFECT;
  }else s->hurt_phase=p[0x2f6]==1?SAMPLE:PROJECTILE;
 }
 if(s->hurt_phase==START_EFFECT){
  if(w(p+0x15f4)&0x20u){
   if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_effect_request request={.actor=actor,.kind=0x19,.mode=UINT32_MAX,.selector=-1};
   const gh_player_frame_status status=b->effect_create(b->effect_context,&request,&pc);
   if(status)return fail(s,pc?pc:0x306528,status);
   put(p+0x15f4,w(p+0x15f4)&~0x20u);
  }
  p[0x649]=0;s->hurt_phase=STOCK;
 }
 if(s->hurt_phase==STOCK){
  if(!b->save.bytes||b->save.size<0xae)return fail(s,0x1fac00,GH_PLAYER_FRAME_ARGUMENT);
  if(!(w((const uint8_t *)b->work+0x58c)&0x80000u)){
   memmove(b->save.bytes+0xa8,b->save.bytes+0xa9,5);
   b->save.bytes[0xad]=0;
  }
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  if(!b->initialize_motion||!b->resource||b->resource_bytes<0x458||!b->rate||
     !b->roulette_time_scale)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request motion={.player=b->player,.model=b->model,.work=b->work,
      .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
      .motion_offset=w(b->resource+0x450),.sequence_candidate_offset=w(b->resource+0x454),
      .blend_frames=3,.release_previous_sequence=1};
  const gh_player_init_status result=b->initialize_motion(b->motion_context,&motion,&pc);
  if(result)return fail(s,pc?pc:0x2a8578,result==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  const gh_player_frame_status status=b->roulette_time_scale(b->effect_context,0x3dcccccdu,&pc);
  if(status)return fail(s,pc?pc:0x292f38,status);
  put(p+0x15b0,1);p[0x2f6]=1;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(w(p+0x640))return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request motion={.player=b->player,.work=b->work,.model=b->model,
      .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  int ended;
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&motion,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=ended?END_EFFECT:ROTATE;
 }
finish_shot:
 if(s->hurt_phase==END_EFFECT){
  if(!(w(p+0x15f4)&0x10u)){
   if(!b->effect_create)return fail(s,0x129630,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_effect_request request={.actor=actor,.kind=0x2e,.mode=UINT32_MAX,.selector=-1};
   const gh_player_frame_status status=b->effect_create(b->effect_context,&request,&pc);
   if(status)return fail(s,pc?pc:0x306528,status);
   put(p+0x15f4,w(p+0x15f4)|0x20u);
  }
  s->hurt_phase=END_CAMERA;
 }
 if(s->hurt_phase==END_CAMERA){
  const gh_player_frame_status status=roulette_restore_camera(s);
  if(status)return status;
  if(!s->input_result){memset(p+0x2f4,0,4);s->hurt_phase=ROTATE;}
  else return GH_PLAYER_FRAME_OK;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=PROJECTILE;
 }
 if(s->hurt_phase==PROJECTILE){
  if((half(p+0x3ac)&1u)&&w(p+0x15b0)){
   if(!b->roulette_projectile)return fail(s,0x12bc00,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->roulette_projectile(b->effect_context,actor,&pc);
   if(status)return fail(s,pc?pc:0x12bc00,status);
   put(p+0x15b0,0);
  }
  s->hurt_phase=RATE;
 }
 if(s->hurt_phase==RATE){
  if(half(p+0x3ac)&0x100u){
   if(!b->roulette_time_scale)return fail(s,0x292f38,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->roulette_time_scale(b->effect_context,0x3dcccccdu,&pc);
   if(status)return fail(s,pc?pc:0x292f38,status);
  }
  s->hurt_phase=INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->input_started){
   const gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);
   s->input_started=1;
  }
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(b->idle_input,b->idle_input_bindings,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  if(s->input_result){
   s->hurt_phase=END_EFFECT;
   goto finish_shot;
  }
  put(p+0x674,0x3d4ccccdu);
  sh(p+0x3ac,half(p+0x3ac)|0x800u);
 }
 return GH_PLAYER_FRAME_OK;
}

/* Original 10CD38 dodge. The lateral entries use a retained target. */
static gh_player_frame_status dodge_0010cd38(gh_game_player_frame *s)
{
 enum { PREPARE=1, EFFECT, SOUND, BIND, UPDATE, SAMPLE, APPLY, ROTATE, TRANSLATE, INPUT, FOCUS };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 const unsigned variant=p[0x2f7];
 uint32_t pc=0;
 if(variant>3)return fail(s,0x10cd38,GH_PLAYER_FRAME_UNSUPPORTED);
 const int lateral=variant>=2;
 if(!s->hurt_phase)s->hurt_phase=p[0x2f6]==0?PREPARE:p[0x2f6]==1?UPDATE:INPUT;
 if(s->hurt_phase==PREPARE){
  const uint32_t target=w(p+0x640);
  if(w(p+0x1620))return fail(s,0x2cbba0,GH_PLAYER_FRAME_UNSUPPORTED);
  if(variant&&target){
   const gh_player_idle_input_bindings *input=b->idle_input_bindings;
   gh_title_player_view selected={0};
   if(!input||!input->targets.resolve||
      input->targets.resolve(input->targets.context,target,&selected,&pc)||
      !selected.bytes||selected.size<0x300)
    return fail(s,pc?pc:0x10cd38,GH_PLAYER_FRAME_UNSUPPORTED);
   const unsigned kind=half(selected.bytes+0x2fe);
   if(kind>=0x200&&kind<0x300){
    const gh_player_frame_status status=damage_score_001fa280(s,-8);
    if(status)return status;
   }
  }
  sh(p+0x5e0,0);
  sh(p+0x5e2,0);
  memset(p+0x1644,0,20);
  put(p+0x15c0,0x3f800000);
  put(p+0x1620,0);
  sh(p+0x568,0);
  if(lateral){
   put(p+0x54c,0x40a00000);
   s->hurt_phase=FOCUS;
  }else{
   if(variant)put(p+0x54c,0x41400000);
   put(p+0x640,0);
   p[0x648]=0;
   s->hurt_phase=EFFECT;
  }
 }
 if(s->hurt_phase==FOCUS){
  const gh_player_frame_status status=lateral_dodge_focus(s,0);
  if(status)return status;
  s->hurt_phase=EFFECT;
 }
 if(s->hurt_phase==EFFECT){
  static const unsigned effects[]={0x17,0x18,0x16,0x15};
  s->pending_effect=(gh_player_frame_effect_request){actor,effects[variant],0,0,UINT32_MAX,-1,0};
  if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->effect_create(b->effect_context,&s->pending_effect,&pc);
  if(status)return fail(s,pc?pc:0x306528,status);
  s->hurt_phase=variant==1?BIND:SOUND;
 }
 if(s->hurt_phase==SOUND){
  gh_player_frame_status status=hurt_sound(s,0x2a);
  if(status)return status;
  if(lateral)put(p+0x15c0,0x3f99999a);
  else sh(p+0x568,12);
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  static const unsigned rows[]={0x48,0x50,0x40,0x38};
  const unsigned row=rows[variant];
  if(!b->initialize_motion||!b->resource||b->resource_bytes<row+8)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+row),
   .sequence_candidate_offset=w(b->resource+row+4),.blend_frames=3,
   .release_previous_sequence=1,.rate=b->rate};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  p[0x2f6]=1;
  if(w(p+0x640))p[0x648]=20;
  s->hurt_phase=UPDATE;
 }
 if(s->hurt_phase==UPDATE){
  if(lateral){
   const gh_player_frame_status status=lateral_dodge_focus(s,1);
   if(status)return status;
  }else if(w(p+0x640))return fail(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!variant)put(p+0x15f4,w(p+0x15f4)|0x4000u);
  const int16_t timer=(int16_t)half(p+0x568);
  if(timer>0){
   sh(p+0x568,(uint16_t)(timer-1));
   if(p[0x61f])put(p+0x15f4,w(p+0x15f4)|0x8000u);
  }
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)put(p+0x2f4,0);
  s->hurt_phase=APPLY;
 }
 if(s->hurt_phase==APPLY){
  const float factor=number(w(p+0x15c0));
  volatile float x=number(w(p+0x330))*factor,z=number(w(p+0x338))*factor;
  if(!isfinite(x)||!isfinite(z))return fail(s,0x10d084,GH_PLAYER_FRAME_NUMERIC);
  sf(p+0x330,x);
  sf(p+0x338,z);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=INPUT;
 }
 if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->input_started){
  gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
  if(status)return fail(s,0x123938,status);
  s->input_started=1;
 }
 const gh_player_frame_status status=gh_game_player_dodge_input_00123938(
  b->idle_input,b->idle_input_bindings,&s->input_result);
 return status?fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status):GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status evade_strike_distance(gh_game_player_frame *s,
 const gh_player_target *target,float *squared)
{
 const gh_player_frame_bindings *b=&s->b;
 uint32_t pc=0;
 float to[3],from[3];
 if(!b->player->view.alias_f0||
    gh_player_throw_target_position(&b->idle_input_bindings->targets,target,to,&pc))
  return fail(s,pc?pc:0x275978,GH_PLAYER_FRAME_UNSUPPORTED);
 memcpy(from,b->player->view.alias_f0,sizeof from);
 const float dx=sub(from[0],to[0]),dz=sub(from[2],to[2]);
 const volatile float xx=dx*dx,zz=dz*dz;
 *squared=add(xx,zz);
 return isfinite(*squared)?GH_PLAYER_FRAME_OK:fail(s,0x1f7eb0,GH_PLAYER_FRAME_NUMERIC);
}

/* 10E230, Triangle during the forward evade window. Read the old target
 * before 124540 can switch it. 10E43C clears the initial approach on bind. */
static gh_player_frame_status evade_strike_0010e230(gh_game_player_frame *s)
{
 enum { PRIOR=1, SCORE, TARGET, GIVE, BIND, TRACK, SAMPLE, END, DELTA,
        ROTATE, TRANSLATE, HIT, INPUT, CAMERA };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 const gh_player_idle_input_bindings *input=b->idle_input_bindings;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!input||input->targets.player!=actor)return fail(s,0x124540,GH_PLAYER_FRAME_ARGUMENT);
 if(!s->hurt_phase){
  put(p+0x15f4,w(p+0x15f4)|0x40000u);
  if((int16_t)half(p+0x54a)<=0)sh(p+0x54a,1);
  s->hurt_phase=!p[0x2f6]?PRIOR:p[0x2f6]==1?TRACK:HIT;
 }
 if(s->hurt_phase==PRIOR||s->hurt_phase==SCORE||s->hurt_phase==TARGET){
  gh_player_target target={.handle=w(p+0x640)};
  if(target.handle&&(!input->targets.resolve||
     input->targets.resolve(input->targets.context,target.handle,&target.view,&pc)||
     !target.view.bytes||target.view.size<0x300))
   return fail(s,pc?pc:0x10e2a0,GH_PLAYER_FRAME_UNSUPPORTED);
  if(s->hurt_phase==PRIOR){
   float approach=0;
   if(target.handle){
    float squared;
    const gh_player_frame_status status=evade_strike_distance(s,&target,&squared);
    if(status)return status;
    const float gap=sub(sqrtf(squared),1.2f);
    const float cap=!half(p+0x5e0)&&p[0x61f]?1.0f:.5f;
    if(gap>0)approach=(gap<cap?gap:cap)*.2f;
   }
   sf(p+0x1588,approach);
   s->hurt_phase=SCORE;
  }
  if(s->hurt_phase==SCORE){
   if(target.handle&&(half(target.view.bytes+0x2fe)&0xff00)==0x200){
    const gh_player_frame_status status=damage_score_001fa280(s,-20);
    if(status)return status;
   }
   s->hurt_phase=TARGET;
  }
  if(gh_player_attack_target_00124540(&input->targets,b->init,&target,&pc))
   return fail(s,pc?pc:0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
  put(p+0x5e0,0);
  if((int8_t)p[0x648]>0)p[0x648]=45;
  s->hurt_phase=GIVE;
 }
 if(s->hurt_phase==GIVE){
  if(!b->initialize_motion||!b->resource||b->resource_bytes<0x1b8)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const float power=number(w(p+0x600))*8;
  if(!isfinite(power)||power>=2147483648.0f||power< -2147483648.0f)
   return fail(s,0x10e3b4,GH_PLAYER_FRAME_NUMERIC);
  for(unsigned i=0;i<2;i++){
   put(p+0x1660+4*i,2);put(p+0x1668+4*i,(uint32_t)(int32_t)power);
   put(p+0x1670+4*i,0x18);put(p+0x1678+4*i,0);sh(p+0x1680+2*i,10);
  }
  s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+0x1ac),
   .sequence_candidate_offset=w(b->resource+0x1b4),.blend_frames=3,.release_previous_sequence=1,.rate=b->rate};
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
     GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  sf(p+0x15c0,1);put(p+0x15b8,1);put(p+0x1588,0);sh(p+0x568,50);p[0x1603]=2;
  ++p[0x2f6];put(p+0x15c4,0);put(p+0x15b0,1);put(p+0x15b4,0);
  s->hurt_phase=TRACK;
 }
 if(s->hurt_phase==TRACK){
  if(half(p+0x568)){
   if(w(p+0x640)){
    const gh_player_frame_status status=lateral_dodge_focus(s,1);
    if(status)return status;
   }
   sh(p+0x568,(uint16_t)(half(p+0x568)-1));
  }
  if(!(half(p+0x3ac)&0x10u))p[0x1603]=2;
  if(w(p+0x640))p[0x648]=20;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=s->motion_ended?END:DELTA;
 }
 if(s->hurt_phase==END){
  const gh_player_frame_status status=roulette_restore_camera(s);
  if(status)return status;
  s->idle_end_prefix_done=0;
  put(p+0x2f4,0);
  s->hurt_phase=DELTA;
 }
 if(s->hurt_phase==DELTA){
  gh_player_target target={.handle=w(p+0x640)};
  if(target.handle){
   float squared;
   if(!input->targets.resolve||
      input->targets.resolve(input->targets.context,target.handle,&target.view,&pc))
    return fail(s,pc?pc:0x10e4f0,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=evade_strike_distance(s,&target,&squared);
   if(status)return status;
   if(squared<1.21f){put(p+0x330,0);put(p+0x338,0);}
  }
  sf(p+0x338,add(number(w(p+0x338)),number(w(p+0x1588))));
  sf(p+0x1588,number(w(p+0x1588))*.9f);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=HIT;
 }
 if(s->hurt_phase==HIT){
  const gh_hitarea_status hit=gh_player_attack_hitarea_0010a438(actor,b->give_objects,&pc);
  if(hit)return fail(s,pc?pc:0x10a438,hit==GH_HITAREA_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->input_started){
   const gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);
   s->input_started=1;
  }
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(b->idle_input,input,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  if(s->input_result)s->hurt_phase=CAMERA;
 }
 return s->hurt_phase==CAMERA?roulette_restore_camera(s):GH_PLAYER_FRAME_OK;
}

/* Original 10D0E0 forward evade. Select the clip before drawing its successor. */
static gh_player_frame_status forward_evade_0010d0e0(gh_game_player_frame *s)
{
 enum { RESET=1, TARGET, CHOOSE, SOUND, BIND, TRACK, SAMPLE, ROTATE, TRANSLATE,
        WINDOW, CHECK_PAIR, AWARD_BEGIN, AWARD_STREAK_VOICE, AWARD_STREAK_RANK,
        AWARD_HEAT, AWARD_VOICE, AWARD_RANK, INPUT, DONE };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!s->hurt_phase)s->hurt_phase=!p[0x2f6]?RESET:p[0x2f6]==1?TRACK:INPUT;
 if(s->hurt_phase==RESET){
  sh(p+0x5e0,0);
  sh(p+0x5e2,0);
  memset(p+0x1644,0,20);
  s->hurt_phase=TARGET;
 }
 if(s->hurt_phase==TARGET){
  gh_player_frame_status status=lateral_dodge_focus(s,0);
  if(status)return status;
  if(w(p+0x1620))return fail(s,0x2cbba0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=CHOOSE;
 }
 if(s->hurt_phase==CHOOSE){
  static const unsigned rows[]={0x284,0x27c,0x28c};
  static const uint8_t next[3][2]={{2,1},{2,0},{1,0}};
  unsigned clip=p[0x1614];
  if(clip>2)clip=0;
  const unsigned row=rows[clip];
  if(!b->initialize_motion||!b->resource||b->resource_bytes<row+8)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+row),
   .sequence_candidate_offset=w(b->resource+row+4),.start_frame_bits=0x40000000,
   .blend_frames=3,.release_previous_sequence=1,.rate=b->rate};
  uint32_t random;
  gh_player_frame_status status=idle_random(s,&random);
  if(status)return status;
  p[0x1614]=next[clip][random&1u];
  s->hurt_phase=SOUND;
 }
 if(s->hurt_phase==SOUND){
  gh_player_frame_status status=hurt_sound(s,0x41);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
                        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b4,8);
  put(p+0x15b0,0);
  p[0x2f6]=1;
  s->hurt_phase=TRACK;
 }
 if(s->hurt_phase==TRACK){
  if(w(p+0x640)){
   p[0x648]=20;
   gh_player_frame_status status=lateral_dodge_focus(s,1);
   if(status)return status;
  }
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)put(p+0x2f4,0);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  sh(p+0x5e2,0);
  s->hurt_phase=WINDOW;
 }
 if(s->hurt_phase==WINDOW){
  const uint32_t remaining=w(p+0x15b4);
  s->hurt_phase=INPUT;
  if(remaining){
   put(p+0x15b4,remaining-1);
   put(p+0x15f4,w(p+0x15f4)|0x10000u);
   p[0x1603]=2;
   s->hurt_phase=CHECK_PAIR;
  }
 }
 if(s->hurt_phase==CHECK_PAIR){
  if(!w(p+0x15b0)){
   if(!actor->alias_f0)return fail(s,0x2b8e10,GH_PLAYER_FRAME_ARGUMENT);
   float origin[3];
   memcpy(origin,actor->alias_f0,sizeof origin);
   origin[1]=add(origin[1],1.0f);
   int near;
   if(gh_collision_pair_near_002b8e10(b->collision_pairs,2,origin,1.5f,&near,&pc))
    return fail(s,pc?pc:0x2b8e10,GH_PLAYER_FRAME_UNSUPPORTED);
   if(near)put(p+0x15b0,1);
  }
  s->hurt_phase=!w(p+0x15b4)&&w(p+0x15b0)==1?AWARD_BEGIN:INPUT;
 }
 /* 129430 can run before input when the window closes, or after an input
  * cancels the move. Resume the original call without repeating a reward. */
 while(s->hurt_phase!=DONE){
  if(s->hurt_phase==AWARD_BEGIN){
   put(p+0x15b0,2);
   if(!half(p+0x1616))p[0x1615]=0;
   ++p[0x1615];
   sh(p+0x1616,45);
   s->hurt_phase=p[0x1615]==5?AWARD_STREAK_VOICE:AWARD_HEAT;
  }
  if(s->hurt_phase==AWARD_STREAK_VOICE){
   const gh_player_frame_status status=hurt_sound(s,0x36);
   if(status)return status;
   s->hurt_phase=AWARD_STREAK_RANK;
  }
  if(s->hurt_phase==AWARD_STREAK_RANK){
   const gh_player_frame_status status=damage_score_001fa280(s,-100);
   if(status)return status;
   s->hurt_phase=AWARD_HEAT;
  }
  if(s->hurt_phase==AWARD_HEAT){
   unsigned rank;
   if(gh_core_save_game_level_001fa010(b->save,b->elf,b->elf_bytes,&rank))
    return fail(s,0x1fa010,GH_PLAYER_FRAME_ARGUMENT);
   const int count=p[0x1615]<128?p[0x1615]:p[0x1615]-256;
   float amount=count<2?1.5f:0.5f;
   if(rank==5)amount*=0.5f;
   if(gh_game_heat_gain_002a9978(b->init,b->work,b->save,amount,&pc))
    return fail(s,pc,GH_PLAYER_FRAME_NUMERIC);
   s->hurt_phase=count%3==1?AWARD_VOICE:AWARD_RANK;
  }
  if(s->hurt_phase==AWARD_VOICE){
   const gh_player_frame_status status=hurt_sound(s,0xee);
   if(status)return status;
   s->hurt_phase=AWARD_RANK;
  }
  if(s->hurt_phase==AWARD_RANK){
   const gh_player_frame_status status=damage_score_001fa280(s,-50);
   if(status)return status;
   s->hurt_phase=s->input_started?DONE:INPUT;
  }
  if(s->hurt_phase==INPUT){
   if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!s->input_started){
    gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
    if(status)return fail(s,0x123938,status);
    s->input_started=1;
   }
   const gh_player_frame_status status=gh_game_player_dodge_input_00123938(
    b->idle_input,b->idle_input_bindings,&s->input_result);
   if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
   s->hurt_phase=s->input_result&&w(p+0x15b0)==1?AWARD_BEGIN:DONE;
  }
 }
 return GH_PLAYER_FRAME_OK;
}

/* 129718 argument1D maps to state00/39, the original EM00 escape. */
static gh_player_frame_status escape_grab_00117600(gh_game_player_frame *s)
{
 enum { PLACE=1, BIND, RANK, CAMERA, FOLLOW, SAMPLE, END, RESTORE, ROTATE, TRANSLATE };
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *actor=&b->player->view;
 const gh_object_view *escape_resource=NULL;
 const int clip_status=b->enemies&&b->grab_attacker_handle?
    gh_enemy_ems_em27_escape_motion(b->enemies,b->grab_attacker_handle,actor,&escape_resource):0;
 if(clip_status<0)return fail(s,0x117600,GH_PLAYER_FRAME_UNSUPPORTED);
 const int clip=clip_status>0;
 if(clip&&b->model){
  const gh_actor_motion *motion=b->model->motion_owner;
  if(!motion||!motion->bound||motion->b.model!=b->model||
     b->model->root.bytes!=actor->bytes||motion->b.resource!=escape_resource->bytes||
     motion->b.resource_bytes!=escape_resource->size||
     motion->motion.bytes!=escape_resource->bytes||
     motion->motion.offset!=w(escape_resource->bytes+0x538)||
     !motion->sequence_valid||motion->sequence_offset!=w(escape_resource->bytes+0x53c))
   return fail(s,0x117600,GH_PLAYER_FRAME_UNSUPPORTED);
 }
 /* Timer-zero phase one never dereferences the former +694 actor. */
 const gh_title_player_view *attacker=clip?NULL:b->grab_attacker;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 /* Original phase one skips the follow add when +694 has been cleared. */
 const int retired=b->grab_attacker_retired&&!attacker&&p[0x2f6]==1;
 const int borrowed=attacker&&attacker->bytes&&attacker->size>=0x642&&w(attacker->bytes+0x564)==0x200;
 const int opening=b->work->room==0x100&&borrowed&&half(attacker->bytes+0x640)==20;
 const int west31=b->work->room==0x100&&borrowed&&half(attacker->bytes+0x640)==31&&
    attacker->size>=0x16c8&&attacker->original_vtable214==0x4479c8&&
    w(attacker->bytes+0x214)==0x4479c8&&half(attacker->bytes+0x2fe)==0x202&&
    !attacker->bytes[0x1650]&&!w(attacker->bytes+0x16c4);
 const int story=b->work->room==0x102&&borrowed&&attacker->size>0x1650&&
    ((half(attacker->bytes+0x640)==11&&attacker->bytes[0x1650]==5)||
     (half(attacker->bytes+0x640)==3&&attacker->bytes[0x1650]==1)||
     (half(attacker->bytes+0x640)==7&&attacker->size>=0x16c8&&!attacker->bytes[0x1650]&&
      w(attacker->bytes+0x16c4)==2));
 const int em27=b->work->room==0x101&&attacker&&attacker->bytes&&attacker->size>0x1650&&
    attacker->original_vtable214==0x4479c8&&w(attacker->bytes+0x564)==0x227&&
    gh_enemy202_is_r101_wave4_stamp(half(attacker->bytes+0x640))&&
    attacker->bytes[0x1650]==6;
 const int retired_pair=retired&&(b->work->room==0x100||b->work->room==0x102||b->work->room==0x103||
    gh_enemy_ems_retired_em27_escape(b->enemies,b->grab_attacker_handle,actor));
 const gh_actor_model *short_model=!clip&&attacker?
    gh_enemy_ems_default_short_grab_model(b->enemies,attacker):NULL;
 const gh_enemy_entry *short_entry=short_model?short_model->enemy_entry:NULL;
 gh_enemy_ems_live short_live={0};
 const int canonical=short_entry&&b->grab_attacker_handle&&
    !gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&short_live)&&
    short_live.model==short_model&&short_live.actor==&short_entry->object&&
    short_entry->b.work==b->work&&short_entry->b.init==b->init&&
    b->grab_resource.bytes==short_entry->resource.bytes&&b->grab_resource.file_extent_known&&
    b->grab_resource.file_extent==short_entry->resource.file_extent&&
    b->grab_resource.size==short_entry->resource.size&&b->grab_resource.kind==short_entry->resource.kind&&
    b->grab_resource.source.owner==short_entry->resource.source.owner&&
    b->grab_resource.source.owner_identity==short_entry->resource.source.owner_identity&&
    b->grab_resource.source.generation==short_entry->resource.source.generation;
 const int card=registered_em27_grab_attacker(b,attacker);
 const int exchanged=!clip&&b->work->room==0x105&&gh_enemy_ems_r105_escape(b->enemies,
    b->grab_attacker_handle,actor,attacker,&b->grab_resource);
 const int unlinked=!clip&&b->enemies&&b->grab_attacker_handle&&
    gh_enemy_ems_unlinked_em27_escape(b->enemies,b->grab_attacker_handle,actor,attacker,&b->grab_resource);
 if(!clip&&!unlinked&&b->enemies&&b->grab_attacker_handle&&borrowed&&
    (opening||west31)&&!canonical)return fail(s,0x117600,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!actor->alias_f0||(!canonical&&!retired_pair&&!opening&&!west31&&!story&&!em27&&!card&&!exchanged&&!clip&&!unlinked&&!r103_grab_attacker(b->work,attacker,0x200))){
#ifdef GH_NATIVE_STARTUP_QA
  gh_enemy_ems_live live={0};
  const unsigned lookup=b->enemies&&b->grab_attacker_handle?
      (unsigned)gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live):UINT32_MAX;
  fprintf(stderr,"QA_EM27_ESCAPE_CONTEXT {\"clock\":%u,\"handle\":%u,\"player_state\":%u,"
      "\"hurt_phase\":%u,\"follow_frames\":%u,\"attacker_present\":%u,\"retired_binding\":%u,"
      "\"retired\":%u,\"retired_pair\":%u,\"card\":%u,\"lookup\":%u,\"live_actor\":%u,"
      "\"same_actor\":%u,\"published\":%u,\"model_ready\":%u,\"model_registered\":%u,"
      "\"attacker_state\":%u,\"attacker_dependency\":%u,\"attacker_stamp\":%u,"
      "\"motion_resource_bytes\":%zu,\"capture_resource_bytes\":%zu}\n",
      w((const uint8_t *)b->work+0x210),b->grab_attacker_handle,w(p+0x2f4),s->hurt_phase,
      half(p+0x56e),attacker!=NULL,(unsigned)b->grab_attacker_retired,retired,retired_pair,card,
      lookup,live.actor!=NULL,live.actor&&attacker==&live.actor->view,
      live.enemy202?live.enemy202->entry.published:0,live.model?live.model->ready:0,
      live.model?gh_enemy_entry_model_is_registered(live.model):0,
      attacker&&attacker->bytes&&attacker->size>=0x2f8?w(attacker->bytes+0x2f4):UINT32_MAX,
      attacker&&attacker->bytes&&attacker->size>=0x568?w(attacker->bytes+0x564):UINT32_MAX,
      attacker&&attacker->bytes&&attacker->size>=0x642?half(attacker->bytes+0x640):UINT32_MAX,
      b->resource_bytes,b->grab_resource.file_extent);
#endif
  return fail(s,0x117600,GH_PLAYER_FRAME_UNSUPPORTED);
 }
 if(!s->hurt_phase){
  put(p+0x54c,0x40a00000);
  put(p+0x250,w(p+0x250)|0x10000u);
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,&b->player->view,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  uint8_t *manager=b->init->enemies;
  manager[0x53c]=2;
  if((int32_t)w(manager+0x514)<2)put(manager+0x514,2);
  put(p+0x15f4,w(p+0x15f4)|0x80000u);
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  s->hurt_phase=p[0x2f6]?CAMERA:PLACE;
 }
 if(s->hurt_phase==PLACE){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  const float scale_x=number(w(attacker->bytes+0x110)),scale_z=number(w(attacker->bytes+0x118));
  if(!isfinite(scale_x)||!isfinite(scale_z)||scale_x==0||scale_z==0)
   return fail(s,0x1176d4,GH_PLAYER_FRAME_NUMERIC);
  fenv_t env;
  if(feholdexcept(&env))return fail(s,0x1176d4,GH_PLAYER_FRAME_NUMERIC);
  if(fesetround(FE_TOWARDZERO)){
   (void)fesetenv(&env);
   return fail(s,0x1176d4,GH_PLAYER_FRAME_NUMERIC);
  }
  volatile float inverse_x=1.0f/scale_x,inverse_z=1.0f/scale_z;
  const float x=inverse_x*number(0xbf158e22u),z=inverse_z*number(0x3e0ce704u);
  if(fesetenv(&env)||!isfinite(x)||!isfinite(z))
   return fail(s,0x1176d4,GH_PLAYER_FRAME_NUMERIC);
  uint32_t xb,zb;
  memcpy(&xb,&x,4);memcpy(&zb,&z,4);
  gh_player_frame_status status=place_grab_001299f0(s,attacker,xb,zb);
  if(status)return status;
  s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  const gh_object_view *resource=&b->grab_resource;
  if(!b->initialize_motion||!resource->bytes||!resource->file_extent_known||
     resource->file_extent<0x540||resource->file_extent>resource->size)
   return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,
   .work=b->work,.resource=resource->bytes,.resource_bytes=resource->size,
   .motion_offset=w(resource->bytes+0x538),.sequence_candidate_offset=w(resource->bytes+0x53c),
   .release_previous_sequence=1,.rate=b->rate};
  gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=RANK;
 }
 if(s->hurt_phase==RANK){
  gh_player_frame_status status=damage_score_001fa280(s,-100);
  if(status)return status;
  if((int16_t)half(p+0x54a)<1)sh(p+0x54a,1);
  sh(p+0x56e,30);
  p[0x2f6]=1;
  s->hurt_phase=CAMERA;
 }
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->hurt_phase=FOLLOW;
 }
 if(s->hurt_phase==FOLLOW){
  const unsigned frames=half(p+0x56e);
  if(frames&&attacker){
   float position[3],offset[3];
   memcpy(position,actor->alias_f0,12);
   memcpy(offset,attacker->bytes+0x550,12);
   for(unsigned i=0;i<3;i++){
    volatile float next=position[i]+offset[i];
    if(!isfinite(next))return fail(s,0x117810,GH_PLAYER_FRAME_NUMERIC);
    position[i]=next;
   }
   sh(p+0x56e,(uint16_t)(frames-1));
   memcpy(actor->alias_f0,position,12);
  }
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->hurt_phase=s->motion_ended?END:ROTATE;
 }
 if(s->hurt_phase==END){
  if(w(p+0x15f4)&2u){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   put(p+0x15f4,w(p+0x15f4)&~2u);
   s->hurt_phase=RESTORE;
  }else s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==RESTORE){
  gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
  if(status)return fail(s,pc?pc:0x124f60,status);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(p[0x2f6]&&s->motion_ended)p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
 return GH_PLAYER_FRAME_OK;
}

/* Original PL00 selector36 ->1161E0. REL24C0 publishes this action
 *before its independent90-frame wait/fade/room jump; the animation's end
 *does not select idle or advance that room coroutine. */
/*1162C0 is R700 type12 sink/escape, not the Area13 room door.
 * The original1169D8 publisher retains the actual AT center/radius. */
static gh_player_frame_status r700_sink_bind(gh_game_player_frame *s, unsigned row)
{
  const gh_player_frame_bindings *b = &s->b;
  uint32_t pc = 0;
  if (!b->resource || b->resource_bytes < row + 8 || !b->initialize_motion || !b->rate)
    return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->pending_motion.player || s->pending_motion.motion_offset != w(b->resource + row))
    s->pending_motion = (gh_player_motion_request){.player = b->player,
                                                   .model = b->model,
                                                   .work = b->work,
                                                   .resource = b->resource,
                                                   .resource_bytes = b->resource_bytes,
                                                   .motion_offset = w(b->resource + row),
                                                   .sequence_candidate_offset = w(b->resource + row + 4),
                                                   .release_previous_sequence = 1,
                                                   .rate = b->rate};
  gh_player_init_status status = b->initialize_motion(b->motion_context, &s->pending_motion, &pc);
  return status ? fail(s, pc ? pc : 0x2a8578,
                       status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                            : GH_PLAYER_FRAME_CALLEE)
                : GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status r700_sink_step(gh_game_player_frame *s, int *ended)
{
  const gh_player_frame_bindings *b = &s->b;
  uint32_t pc = 0;
  if (!b->advance_motion || !b->rate)
    return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request r = {.player = b->player,
                                      .model = b->model,
                                      .work = b->work,
                                      .resource = b->resource,
                                      .resource_bytes = b->resource_bytes,
                                      .rate = b->rate};
  gh_player_frame_status status = b->advance_motion(b->motion_context, &r, ended, &pc);
  return status ? fail(s, pc ? pc : 0x157c18, status) : GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status r700_sink_turn(gh_game_player_frame *s)
{
  const gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  if (!b->player->view.alias_f0)
    return fail(s, 0x2da038, GH_PLAYER_FRAME_ARGUMENT);
  float from[3], target[3], angle;
  memcpy(from, p + 0x580, 12);
  memcpy(target, b->player->view.alias_f0, 12);
  volatile float cap = number(w(p + 0x5a8)) * .3926991f;
  if (gh_player_target_angle_002da038(b->elf, b->elf_bytes, from, target, number(w(p + 0x104)), cap, &angle,
                                      &pc))
    return fail(s, pc ? pc : 0x2da038, GH_PLAYER_FRAME_UNSUPPORTED);
  volatile float sum = number(w(p + 0x104)) + angle;
  float yaw;
  if (gh_id_angle_reference_001f7d48(sum, &yaw))
    return fail(s, 0x1f7d48, GH_PLAYER_FRAME_UNSUPPORTED);
  memcpy(p + 0x104, &yaw, 4);
  return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status r700_sink_camera(gh_game_player_frame *s)
{
  const gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  if (w(p + 0x15f4) & 2u)
    return GH_PLAYER_FRAME_OK;
  if (!b->grab_camera)
    return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status status = b->grab_camera(b->motion_context, b->model, &pc);
  if (status)
    return fail(s, pc ? pc : 0x124ec0, status);
  put(p + 0x15f4, w(p + 0x15f4) | 2u);
  return GH_PLAYER_FRAME_OK;
}
static float r700_sink_distance(const gh_player_frame_bindings *b)
{
  const uint8_t *p = b->player->view.bytes;
  volatile float x = number(w(b->player->view.alias_f0)) - number(w(p + 0x580));
  volatile float z = number(w(b->player->view.alias_f0 + 8)) - number(w(p + 0x588));
  volatile float xx = x * x, zz = z * z;
  volatile float d = xx + zz;
  return d;
}
static gh_player_frame_status r700_sink_001162c0(gh_game_player_frame *s)
{
  gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  if (!b->model || b->model->root.bytes != p || b->model->enemy_entry || !b->model->ready ||
      b->work->room != 0x700 ||
      (half(p + 0x2f4) != 0x3700 && !(s->script_wait_phase >= 153 && !w(p + 0x2f4))) ||
      half(p + 0x2fe) != 0x100 || b->player->view.original_vtable214 != 0x41d220 || !b->solids || !b->init)
    return fail(s, 0x1162c0, GH_PLAYER_FRAME_ARGUMENT);
  put(p + 0x54c, 0x41f00000u);
  if ((int32_t)w(b->init->enemies + 0x514) < 2)
    put(b->init->enemies + 0x514, 2);
  b->init->enemies[0x53c] = 2;
  put(p + 0x15f4, w(p + 0x15f4) | 0x200u);
  if (gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
    return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->script_wait_phase) {
    if (p[0x2f6] >= 8)
      return GH_PLAYER_FRAME_OK;
    s->script_wait_phase = (uint8_t)(10 + 20 * p[0x2f6]);
  }
#define SINK_CALL(call, next)                                                                              \
  do {                                                                                                     \
    gh_player_frame_status status = (call);                                                                \
    if (status)                                                                                            \
      return status;                                                                                       \
    s->script_wait_phase = (next);                                                                         \
  } while (0)
  if (s->script_wait_phase == 10) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    SINK_CALL(drop_carried_prop_0012b928(s), 11);
  }
  if (s->script_wait_phase == 11)
    SINK_CALL(r700_sink_bind(s, 0x8e0), 12);
  if (s->script_wait_phase == 12) {
    int end = 0;
    SINK_CALL(r700_sink_step(s, &end), 13);
  }
  if (s->script_wait_phase == 13) {
    SINK_CALL(hurt_sound_with_bank(s, 0xf5, 2, NULL), 14);
  }
  if (s->script_wait_phase == 14) {
    p[0x2f6]++;
    s->script_wait_phase = 30;
  }
  if (s->script_wait_phase == 30)
    SINK_CALL(r700_sink_turn(s), 31);
  if (s->script_wait_phase == 31)
    SINK_CALL(r700_sink_camera(s), 32);
  if (s->script_wait_phase == 32) {
    int end = 0;
    gh_player_frame_status status = r700_sink_step(s, &end);
    if (status)
      return status;
    if (end)
      p[0x2f6]++;
    s->script_wait_phase = 33;
  }
  if (s->script_wait_phase == 33) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 34;
  }
  if (s->script_wait_phase == 34) {
    put(p + 0x338, 0xbdcccccdu);
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 180;
  }
  if (s->script_wait_phase == 50) {
    SINK_CALL(r700_sink_bind(s, 0x8e8), 51);
  }
  if (s->script_wait_phase == 51) {
    p[0x2f6]++;
    sh(p + 0x568, 10);
    put(p + 0x15c0, 0x41f00000u);
    put(p + 0x15b0, 0);
    put(p + 0x15b4, 0);
    put(p + 0x15b8, 0);
    s->script_wait_phase = 70;
  }
  if (s->script_wait_phase == 70) {
    if (!b->idle_input_bindings || !b->idle_input_bindings->action_buttons)
      return fail(s, 0x2db7a8, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_action_set_request offer = {.priority = 11, .life = 20, .unknown20 = 17};
    int emitted;
    unsigned index;
    if (gh_action_button_set_001f7858(b->idle_input_bindings->action_buttons, &offer, &emitted, &index,
                                      &pc))
      return fail(s, pc ? pc : 0x1f7858, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 71;
  }
  if (s->script_wait_phase == 71) {
    uint32_t buffer = w(p + 0x15b8);
    if (buffer)
      buffer--;
    put(p + 0x15b8, buffer);
    uint32_t elapsed = w(p + 0x15b0) + 1u;
    put(p + 0x15b0, elapsed);
    int32_t level = (int32_t)w(p + 0x15b4);
    if (w((const uint8_t *)b->work + 8) & 0xf0u) {
      unsigned threshold = (unsigned)level < 8u ? 9u - (unsigned)level : 9u;
      if ((int32_t)elapsed < (int32_t)threshold)
        level++;
      if ((int32_t)elapsed > (int32_t)threshold)
        level--;
      if (level < 0)
        level = 0;
      if (level > 7)
        level = 7;
      put(p + 0x15b0, 0);
      put(p + 0x15b8, 10);
    } else if (!buffer) {
      if (level > 0)
        level--;
      else
        level = 0;
      put(p + 0x15b8, 5);
    }
    put(p + 0x15b4, (uint32_t)level);
    static const uint32_t rates[8] = {0x3f800000, 0x3f99999a, 0x3fb33333, 0x3fcccccd,
                                      0x3fe66666, 0x40000000, 0x400ccccd, 0x40200000};
    put(p + 0x5a8, rates[(unsigned)level < 8u ? (unsigned)level : 0]);
    float speed = number(w(p + 0x5a8));
    float signed_speed = (half(p + 0x434) & 4u) ? -speed : speed;
    memcpy(p + 0x444, &signed_speed, 4);
    volatile float difference = speed - 1.5f;
    volatile float pull = difference * .1f;
    float distance = r700_sink_distance(b);
    if (distance < number(0x3db851ecu) && pull < 0)
      pull = 0;
    if (!isfinite(distance) || !isfinite(pull))
      return fail(s, 0x1166d8, GH_PLAYER_FRAME_NUMERIC);
    s->r700_sink_pull = pull;
    s->script_wait_phase = 72;
  }
  if (s->script_wait_phase == 72)
    SINK_CALL(r700_sink_turn(s), 73);
  if (s->script_wait_phase == 73)
    SINK_CALL(r700_sink_camera(s), 74);
  if (s->script_wait_phase == 74) {
    int end = 0;
    SINK_CALL(r700_sink_step(s, &end), 75);
  }
  if (s->script_wait_phase == 75) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 76;
  }
  if (s->script_wait_phase == 76) {
    memcpy(p + 0x338, &s->r700_sink_pull, 4);
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 77;
  }
  if (s->script_wait_phase == 77) {
    float timer = number(w(p + 0x15c0));
    if (timer > 0) {
      volatile float next = timer - number(w(p + 0x5a8));
      memcpy(p + 0x15c0, (const void *)&next, 4);
      timer = next;
    }
    float distance = r700_sink_distance(b), radius = number(w(p + 0x598));
    if (!isfinite(timer) || !isfinite(distance) || !isfinite(radius))
      return fail(s, 0x1167b0, GH_PLAYER_FRAME_NUMERIC);
    if (distance < .25f && timer <= 0) {
      p[0x2f6] = 4;
      s->script_wait_phase = 180;
    } else if (radius * radius < distance) {
      p[0x2f6] = 6;
      s->script_wait_phase = 180;
    } else {
      int16_t delay = (int16_t)(half(p + 0x568) - 1u);
      sh(p + 0x568, (uint16_t)delay);
      if (delay <= 0) {
        sh(p + 0x568, 10);
        s->script_wait_phase = 78;
      } else
        s->script_wait_phase = 180;
    }
  }
  if (s->script_wait_phase == 78)
    SINK_CALL(hurt_sound_with_bank(s, 0xf6, 2, NULL), 180);
  if (s->script_wait_phase == 90)
    SINK_CALL(r700_sink_bind(s, 0x8f8), 91);
  if (s->script_wait_phase == 91) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    SINK_CALL(b->death_fade(b->motion_context, &pc), 92);
  }
  if (s->script_wait_phase == 92)
    SINK_CALL(hurt_vibration_0012c348(s, 2), 93);
  if (s->script_wait_phase == 93)
    SINK_CALL(hurt_sound_with_bank(s, 0xf7, 2, NULL), 94);
  if (s->script_wait_phase == 94) {
    p[0x2f6]++;
    s->script_wait_phase = 110;
  }
  if (s->script_wait_phase == 110) {
    sh(p + 0x434, half(p + 0x434) | 8u);
    int end = 0;
    gh_player_frame_status status = r700_sink_step(s, &end);
    if (status)
      return status;
    if (end) {
      sh(p + 0x54a, 0);
      put((uint8_t *)b->work + 0x584, w((uint8_t *)b->work + 0x584) | 8u);
    }
    s->script_wait_phase = 111;
  }
  if (s->script_wait_phase == 111) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 112;
  }
  if (s->script_wait_phase == 112) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 180;
  }
  if (s->script_wait_phase == 130)
    SINK_CALL(r700_sink_bind(s, 0x8f0), 131);
  if (s->script_wait_phase == 131) {
    p[0x2f6]++;
    s->script_wait_phase = 150;
  }
  if (s->script_wait_phase == 150) {
    int end = 0;
    gh_player_frame_status status = r700_sink_step(s, &end);
    if (status)
      return status;
    s->motion_ended = end;
    s->script_wait_phase = end ? 151 : 153;
  }
  if (s->script_wait_phase == 151) {
    if (w(p + 0x15f4) & 2u) {
      if (!b->damage_camera_exit)
        return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
      gh_player_frame_status status = b->damage_camera_exit(b->damage_context, b, &pc);
      if (status)
        return fail(s, pc ? pc : 0x124f60, status);
      put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    }
    put(p + 0x2f4, 0);
    s->script_wait_phase = 153;
  }
  if (s->script_wait_phase == 153) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 154;
  }
  if (s->script_wait_phase == 154) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 180;
  }
#undef SINK_CALL
  return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status pyramid_in_001161e0(gh_game_player_frame *s)
{
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *player = &b->player->view;
  uint8_t *p = player->bytes;
  uint32_t pc = 0;
  if (!b->model || b->model->root.bytes != p || b->model->root.size != player->size ||
      b->model->enemy_entry || !b->model->ready || half(p + 0x2fe) != 0x100 ||
      player->original_vtable214 != 0x41d220 || w(p + 0x214) != 0x41d220 || half(p + 0x2f4) != 0x3600)
    return fail(s, 0x1161e0, GH_PLAYER_FRAME_ARGUMENT);
  put(p + 0x54c, 0x40a00000u);
  put(p + 0x15f4, w(p + 0x15f4) | 0x2080u);
  if (!s->script_wait_phase) {
    if (p[0x2f6] > 1)
      return GH_PLAYER_FRAME_OK; /* Original116220 returns. */
    if (!p[0x2f6]) {
      if (!b->resource || b->resource_bytes < 0x8e0 || !b->initialize_motion || !b->rate)
        return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
      sh(p + 0x5e0, 0);
      sh(p + 0x5e2, 0);
      memset(p + 0x1644, 0, 20); /*1268F0: all five actual combo slots.*/
      p[0x648] = 0;
      put(p + 0x640, 0); /*124E58: target reset.*/
      s->pending_motion = (gh_player_motion_request){.player = b->player,
                                                     .model = b->model,
                                                     .work = b->work,
                                                     .resource = b->resource,
                                                     .resource_bytes = b->resource_bytes,
                                                     .motion_offset = w(b->resource + 0x8d8),
                                                     .sequence_candidate_offset = w(b->resource + 0x8dc),
                                                     .release_previous_sequence = 1,
                                                     .rate = b->rate};
      s->script_wait_phase = 1;
    } else
      s->script_wait_phase = 2;
  }
  if (s->script_wait_phase == 1) {
    gh_player_init_status status = b->initialize_motion(b->motion_context, &s->pending_motion, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    ++p[0x2f6];
    s->script_wait_phase = 2;
  }
  if (s->script_wait_phase == 2) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status status = b->grab_camera(b->motion_context, b->model, &pc);
    if (status)
      return fail(s, pc ? pc : 0x124ec0, status);
    put(p + 0x15f4, w(p + 0x15f4) | 2u); /*124F44 after real27/28 camera bind.*/
    s->script_wait_phase = 3;
  }
  if (s->script_wait_phase == 3) {
    if (!b->advance_motion || !b->rate)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    int ended = 0;
    const gh_player_motion_request request = {.player = b->player,
                                              .model = b->model,
                                              .work = b->work,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate};
    gh_player_frame_status status = b->advance_motion(b->motion_context, &request, &ended, &pc);
    if (status)
      return fail(s, pc ? pc : 0x157c18, status);
    s->script_wait_phase = 4; /*116288 deliberately ignores the returned end.*/
  }
  if (s->script_wait_phase == 4) {
    if (gh_player_root_rotation_0014f9f0(player, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 5;
  }
  if (s->script_wait_phase == 5) {
    if (gh_player_root_translation_0014f928(player, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->script_wait_phase = 6;
  }
  return GH_PLAYER_FRAME_OK;
}

/* Original 11A530 EventWait, unarmed/nonthrow context after R105 JMP1. */
static gh_player_frame_status event_wait_0011a530(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 uint8_t *p=b->player->view.bytes;
 uint32_t pc=0;
 put(p+0x15f4,w(p+0x15f4)|0x80u);
 if(!s->script_wait_phase){
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  if(!p[0x2f6]){
   sh(p+0x5e0,0);
   sh(p+0x5e2,0);
   if(!b->auxiliary_bindings_known||b->aux_6a0||b->aux_698||w(p+0x6a0)||w(p+0x698))
    return fail(s,0x11a530,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!b->resource||b->resource_bytes<0x30||!b->model||!b->initialize_motion)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
    .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
    .motion_offset=w(b->resource+0x28),.sequence_candidate_offset=w(b->resource+0x2c),
    .blend_frames=3,.rate=b->rate};
   s->script_wait_phase=1;
  }else s->script_wait_phase=2;
 }
 if(s->script_wait_phase==1){
  gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
    GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  p[0x2f6]=1;
  s->script_wait_phase=2;
 }
 if(s->script_wait_phase==2){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  int ended;
  const gh_player_motion_request request={.player=b->player,.model=b->model,
   .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->script_wait_phase=3;
 }
 if(s->script_wait_phase==3){
  if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->script_wait_phase=4;
 }
 if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
 return GH_PLAYER_FRAME_OK;
}

/* Original action30 initialization and unbound-prop motion. The positive
 * prop path continues through 1C8AB0 before either motion is opened. */
static gh_player_frame_status throw_box_00110e98(gh_game_player_frame *s)
{
 enum { TARGET=1, BOX_CLIP, PLAYER_CLIP, TURN, SAMPLE, ROTATE, TRANSLATE, RELEASE, INPUT };
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(!b->auxiliary_bindings_known||w(p+0x6a0)||!b->idle_input_bindings)
  return fail(s,0x110e98,GH_PLAYER_FRAME_UNSUPPORTED);
 const gh_player_target_bindings *targets=&b->idle_input_bindings->targets;
 if(targets->player!=actor)return fail(s,0x124540,GH_PLAYER_FRAME_ARGUMENT);
 if(!s->idle_phase){
  put(p+0x15f4,w(p+0x15f4)|0x100000);
  if(!p[0x2f6]){
   sh(p+0x5e0,0);
   sh(p+0x5e2,0);
   s->idle_phase=TARGET;
  }else s->idle_phase=p[0x2f6]==1?TURN:RELEASE;
 }
continue_phase:
 if(s->idle_phase==TARGET||s->idle_phase==TURN){
  gh_player_target target={0};
  if(s->idle_phase==TURN||(int8_t)p[0x648]>0)target.handle=w(p+0x640);
  if(target.handle){
   if(!targets->resolve)return fail(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
   if(targets->resolve(targets->context,target.handle,&target.view,&pc))
    return fail(s,pc?pc:0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  }
  if(s->idle_phase==TARGET){
   if(gh_player_throw_target_00124540(targets,b->init,&target,&pc))
    return fail(s,pc?pc:0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
   s->idle_phase=BOX_CLIP;
  }else{
   if(target.handle){
    p[0x648]=20;
    float origin[3],position[3],delta,yaw;
    if(!actor->alias_f0)return fail(s,0x124e68,GH_PLAYER_FRAME_ARGUMENT);
    memcpy(origin,actor->alias_f0,12);
    if(gh_player_throw_target_position(targets,&target,position,&pc))
     return fail(s,pc?pc:0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
    const float previous=number(w(p+0x104));
    volatile float cap=number(0x3e490fdb)*number(w((const uint8_t*)b->work+0x55c));
    if(gh_player_target_angle_002da038(b->elf,b->elf_bytes,origin,position,previous,cap,&delta,&pc))
     return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
    if(gh_id_angle_reference_001f7d48(add(previous,delta),&yaw))
     return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
    sf(p+0x104,yaw);
   }
   s->idle_phase=SAMPLE;
  }
 }
 if(s->idle_phase==BOX_CLIP){
  if(b->aux_6a0){
   if(!b->interact_prop)return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status=b->interact_prop(b->motion_context,0,b->aux_6a0,b,0x37c,0x398,&pc);
   if(status)return fail(s,pc?pc:0x2a8578,status);
  }
  s->idle_phase=PLAYER_CLIP;
 }
 if(s->idle_phase==PLAYER_CLIP){
  if(!b->initialize_motion||!b->resource||b->resource_bytes<0x36c||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+0x364),.sequence_candidate_offset=w(b->resource+0x368),
   .blend_frames=3};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,1);
  ++p[0x2f6];
  s->idle_phase=TURN;
  goto continue_phase;
 }
 if(s->idle_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended){
   put(p+0x640,0);
   p[0x648]=0;
   put(p+0x2f4,0);
  }
  s->idle_phase=ROTATE;
 }
 if(s->idle_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->idle_phase=TRANSLATE;
 }
 if(s->idle_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->idle_phase=RELEASE;
 }
 if(s->idle_phase==RELEASE){
  if((half(p+0x3ac)&1)&&b->aux_6a0){
   if(!b->throw_prop)return fail(s,0x12b618,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->throw_prop(b->motion_context,b,w(p+0x640),&pc);
   if(status)return fail(s,pc?pc:0x12b618,status);
  }
  s->idle_phase=INPUT;
 }
 if(!b->idle_input)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->input_started){
  gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
  if(status)return fail(s,0x123938,status);
  s->input_started=1;
 }
 gh_player_frame_status status=gh_game_player_dodge_input_00123938(
  b->idle_input,b->idle_input_bindings,&s->input_result);
 if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
 if(s->input_result){put(p+0x640,0);p[0x648]=0;}
 return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status interact_00115310(gh_game_player_frame *s)
{
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes,*manager=b->init->enemies;
 uint32_t pc=0;
 /* 115310 enters from the player's action byte. The prop service
  * resolves the selected object against the current room's registry. */
 if(!b->work||!b->auxiliary_bindings_known||!b->idle_input_bindings||
    !actor->alias_f0)return fail(s,0x115310,GH_PLAYER_FRAME_UNSUPPORTED);
 const gh_player_target_bindings *targets=&b->idle_input_bindings->targets;
 if(!s->idle_phase){
  put(p+0x54c,0x40a00000);
  if((int32_t)w(manager+0x514)<2)put(manager+0x514,2);
  manager[0x53c]=2;
  put(p+0x5dc,0x3fa00000);put(p+0x5a8,0x3fa00000);
  put(p+0x444,(half(p+0x434)&4u)?0xbfa00000u:0x3fa00000u);
  if(p[0x2f6]>1)return GH_PLAYER_FRAME_OK;
  s->idle_phase=p[0x2f6]?4:1;
 }
 if(s->idle_phase==1){
  sh(p+0x5e0,0);sh(p+0x5e2,0);memset(p+0x1644,0,20);
  p[0x648]=0;put(p+0x640,0);
  float world[16],destination[4];
  const float forward[3]={0,0,1};
  memcpy(world,p+0x80,sizeof(world));
  if(gh_scene_at_apply_world_001508d8(world,forward,destination))
   return fail(s,0x30a2b0,GH_PLAYER_FRAME_NUMERIC);
  memcpy(p+0x580,destination,12);
  s->idle_phase=2;
 }
 if(s->idle_phase==2){
  gh_player_target target;
  const gh_player_target_status status=gh_player_enemy_target_00291010(
    targets,b->init,40.0f,3.1415927f,&target,&pc);
  if(status)return fail(s,pc?pc:0x291010,status==GH_PLAYER_TARGET_NUMERIC?
     GH_PLAYER_FRAME_NUMERIC:GH_PLAYER_FRAME_UNSUPPORTED);
  size_t row=0x6e0;
  const float yaw=number(w(p+0x104));
  if(target.handle){
   float from[3],to[3],angle;
   memcpy(from,actor->alias_f0,12);
   if(gh_enemy_target_position_bound(targets,&target.view,to))
    return fail(s,0x275978,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_target_status angle_status=gh_player_target_angle_002da038(
     b->elf,b->elf_bytes,from,to,yaw,3.1415927f,&angle,&pc);
   if(angle_status)return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
   memcpy(p+0x580,to,12);
   if(fabsf(angle)>2.3561945f)row=0x35c;
  }
  put(p+0x640,target.handle);
  put(p+0x15c0,w(p+0x104));
  s->idle_motion_word=row;
  s->idle_phase=3;
 }
 if(s->idle_phase==3){
  gh_player_target prop={0};
  if(b->idle_input)prop=b->idle_input->interaction;
  if(!prop.handle&&!b->aux_6a0&&!w(p+0x6a0)&&!w(p+0x6a4)){
   const gh_player_target_status status=gh_player_interact_target_0012b328(targets,&prop,&pc);
   if(status)return fail(s,pc?pc:0x12b328,GH_PLAYER_FRAME_UNSUPPORTED);
  }
  if(prop.handle||b->aux_6a0||w(p+0x6a0)||w(p+0x6a4)){
   if(!b->interact_prop||!prop.handle||w(p+0x6a0)||w(p+0x6a4))
    return fail(s,0x1c8ab0,GH_PLAYER_FRAME_UNSUPPORTED);
   const int reverse=s->idle_motion_word==0x35c;
   const gh_player_frame_status status=b->interact_prop(b->motion_context,prop.handle,
       &prop.view,b,reverse?0x378:0x6e8,reverse?0x394:0x6ec,&pc);
#ifdef GH_NATIVE_STARTUP_QA
   if(status)fprintf(stderr,"QA_PLAYER_PROP_STOP {\"pc\":\"%08X\",\"handle\":%u,\"kind\":%u,"
       "\"vtable\":\"%08X\",\"size\":%zu,\"reverse\":%u}\n",pc?pc:0x1c8ab0,prop.handle,
       prop.view.bytes&&prop.view.size>=0x300?half(prop.view.bytes+0x2fe):0,
       prop.view.original_vtable214,prop.view.size,(unsigned)reverse);
#endif
   if(status)return fail(s,pc?pc:0x1c8ab0,status);
  }
  s->idle_phase=10;
 }
 if(s->idle_phase==10){
  const size_t row=s->idle_motion_word;
  if(!b->initialize_motion||!b->resource||b->resource_bytes<row+8||!b->rate)
   return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate,
   .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4)};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  if(row==0x35c){
   float next;
   if(gh_id_angle_reference_001f7d48(add(number(w(p+0x104)),3.1415927f),&next))
    return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   sf(p+0x15c0,next);
  }
  put(p+0x640,0);p[0x648]=0;++p[0x2f6];
  s->idle_phase=4;
 }
 if(s->idle_phase==4){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
  if(status)return fail(s,pc?pc:0x124ec0,status);
  put(p+0x15f4,w(p+0x15f4)|2u);
  s->idle_phase=5;
 }
 if(s->idle_phase==5){
  if(half(p+0x3ac)&0x10u){
   float from[3],to[3],delta,target_yaw,actor_yaw;
   memcpy(from,actor->alias_f0,12);memcpy(to,p+0x580,12);
   const gh_player_target_status status=gh_player_target_angle_002da038(b->elf,b->elf_bytes,
      from,to,number(w(p+0x15c0)),number(0x3e65c8fa),&delta,&pc);
   if(status)return fail(s,pc?pc:0x2da038,GH_PLAYER_FRAME_UNSUPPORTED);
   if(gh_id_angle_reference_001f7d48(add(number(w(p+0x15c0)),delta),&target_yaw)||
      gh_id_angle_reference_001f7d48(add(number(w(p+0x104)),delta),&actor_yaw))
    return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   sf(p+0x15c0,target_yaw);sf(p+0x104,actor_yaw);
  }
  s->idle_phase=6;
 }
 if(s->idle_phase==6){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
     .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  s->idle_phase=7;
 }
 if(s->idle_phase==7){
  if(s->motion_ended){
   if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
   if(status)return fail(s,pc?pc:0x124f60,status);
   put(p+0x15f4,w(p+0x15f4)&~2u);memset(p+0x2f4,0,4);
  }
  s->idle_phase=8;
 }
 if(s->idle_phase==8){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->idle_phase=9;
 }
 if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
 return GH_PLAYER_FRAME_OK;
}

/* PL00 uses separate authored Heat transition clips. Activation enables Heat
 * on SEQ bit0. Exhaustion publishes Give2A once during initialization and
 * restores ordinary flags from the finish clip's own SEQ bit0. */

/* 291B90 only sees the single authored stamp-zero enemy in R104.
 * 447A8C dispatches 26F200 before the caller awards Heat and rank input. */
static gh_player_frame_status taunt_visible_0026f200(gh_game_player_frame *s,
    const gh_game_title_player *enemy,int *accepted)
{
    const gh_player_frame_bindings *b=&s->b;
    *accepted=0;
    const gh_title_player_view *view = &enemy->view;
    uint8_t *p = view->bytes;
    const gh_title_player_view *player = &b->player->view;
    if (!p || view->size < 0x16f0 || !view->alias_f0 || !player->alias_f0 ||
        view->original_vtable214 != 0x4479c8)
        return fail(s, 0x291cd8, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((int16_t)half(p + 0x54a) <= 0) return GH_PLAYER_FRAME_OK;

    float origin[3], target[3];
    memcpy(origin, player->alias_f0, sizeof(origin));
    memcpy(target, view->alias_f0, sizeof(target));
    fenv_t env;
    if (feholdexcept(&env)) return fail(s, 0x1f7eb0, GH_PLAYER_FRAME_NUMERIC);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&env);
        return fail(s, 0x1f7eb0, GH_PLAYER_FRAME_NUMERIC);
    }
    const float dx = sub(target[0], origin[0]), dz = sub(target[2], origin[2]);
    const float dy = sub(target[1], origin[1]);
    volatile float xx = dx * dx, zz = dz * dz;
    const float distance_squared = add(xx, zz);
    gh_scene_ray_request ray = {.mask = 1, .flags = 0x10, .segmented = 1};
    memcpy(ray.from, target, sizeof(target));
    memcpy(ray.to, origin, sizeof(origin));
    ray.from[1] = add(target[1], 1.0f);
    ray.to[1] = add(origin[1], 1.0f);
    ray.from[3] = ray.to[3] = 1.0f;
    if (fesetenv(&env) || !isfinite(distance_squared) || !isfinite(dy) ||
        !isfinite(ray.from[1]) || !isfinite(ray.to[1]))
        return fail(s, 0x1f7eb0, GH_PLAYER_FRAME_NUMERIC);
    if (fabsf(dy) > 2.0f || distance_squared > 225.0f) return GH_PLAYER_FRAME_OK;

    uint32_t pc = 0;
    float angle;
    if (gh_player_target_angle_002da038(b->elf, b->elf_bytes, origin, target,
        number(w(player->bytes + 0x104)), number(0x40490fdb), &angle, &pc))
        return fail(s, pc ? pc : 0x2da038, GH_PLAYER_FRAME_NUMERIC);
    if (fabsf(angle) > number(0x3f060a92) || number(w(p + 0x16c0)) > 0.0f)
        return GH_PLAYER_FRAME_OK;

    /* 26F328 checks enemy-to-player visibility and writes the visibility bit. */
    int hit = 0;
    if (!b->actors || gh_scene_ray_query_00131e10(b->actors, &ray, &hit, &pc))
        return fail(s, pc ? pc : 0x131e10, GH_PLAYER_FRAME_UNSUPPORTED);
    const uint32_t flags = w(p + 0x16d0);
    put(p + 0x16d0, hit == 1 ? flags & ~0x200000u : flags | 0x200000u);
    if (hit == 1 || (flags & 0x40000u)) return GH_PLAYER_FRAME_OK;

    *accepted=1;
    return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status r104_taunt_nearby_00291b90(gh_game_player_frame *s, int *accepted)
{
    const gh_player_frame_bindings *b = &s->b;
    gh_game_title_player *enemy = NULL;
    *accepted = 0;
    if (gh_enemy_manager_get_00290868(b->init, 0, &enemy))
        return fail(s, 0x291bd8, GH_PLAYER_FRAME_ARGUMENT);
    if (!enemy) return GH_PLAYER_FRAME_OK;

    uint8_t *p=enemy->view.bytes;
    if(!p||enemy->view.size<0x16f0||half(p+0x2fe)!=0x203||w(p+0x564)!=0x250)
        return fail(s,0x291cd8,GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status status=taunt_visible_0026f200(s,enemy,accepted);
    if(status||!*accepted)return status;
    unsigned rank;
    if (gh_core_save_game_level_001fa010(b->save, b->elf, b->elf_bytes, &rank))
        return fail(s, 0x1fa010, GH_PLAYER_FRAME_ARGUMENT);
    /* 445B50 selects threshold150. The forced callback clears the pressure
     * and sets the rank-selected timer. Dep0250 skips both pressure sounds. */
    put(p + 0x16ec, rank >= 3 ? 300 : 150);
    put(p + 0x16e8, 0);
    put(p + 0x16dc, 0);
    *accepted = (int)rank;
    return GH_PLAYER_FRAME_OK;
}

/* 291BEC iterates the manager chain. 291CD8 dispatches the callback
 * before 291CE8 compares distances, so each visible enemy receives the
 * forced pressure cues. Only the final non-null result rewards PL00. */
static gh_player_frame_status twin_taunt_00291b90(gh_game_player_frame *s,int *accepted)
{
    const gh_player_frame_bindings *b=&s->b;
    gh_player_taunt_scan *scan=&s->taunt;
    gh_game_init_state *init=b->init;
    *accepted=0;
    if(!scan->visited&&!scan->phase){
        if(!init->enemy_top)return GH_PLAYER_FRAME_OK;
        unsigned first=0;
        while(first<64&&init->enemy_top!=init->enemies+first*20)++first;
        if(first==64)return fail(s,0x291bd8,GH_PLAYER_FRAME_ARGUMENT);
        scan->cursor=(uint8_t)first;
    }
    while(scan->cursor!=UINT8_MAX){
        unsigned i=scan->cursor;
        if(i>=64||(scan->visited&(UINT64_C(1)<<i))||init->enemies[20*i+16]!=1)
            return fail(s,0x291bec,GH_PLAYER_FRAME_ARGUMENT);
        const gh_game_title_player *actor=init->enemy_actors[i];
        if(!actor||!actor->view.bytes||actor->view.size<0x54c)
            return fail(s,0x291bf8,GH_PLAYER_FRAME_ARGUMENT);
        const uint8_t *a=actor->view.bytes;
        if(scan->phase||(half(a+0x2fe)>=0x200&&half(a+0x2fe)<0x280&&(int16_t)half(a+0x54a)>0)){
            uint32_t handle=0,pc=0;
            if(actor->view.size<0x16f0||w(a+0x214)!=0x4479c8)
                return fail(s,0x291cd8,GH_PLAYER_FRAME_UNSUPPORTED);
            gh_enemy_actor *enemy=registered_arena_boss(b,&actor->view,half(a+0x640),&handle);
            if(!enemy||(scan->phase&&handle!=scan->handle)||
               enemy->motion.motion.b.model!=&enemy->entry.initialize.model.model)
                return fail(s,0x291cd8,GH_PLAYER_FRAME_UNSUPPORTED);
            int visible=1;
            if(!scan->phase){
                gh_player_frame_status status=taunt_visible_0026f200(s,actor,&visible);
                if(status)return status;
            }
            if(visible){
                if(!scan->phase){
                    unsigned rank;
                    if(gh_core_save_game_level_001fa010(b->save,b->elf,b->elf_bytes,&rank))
                        return fail(s,0x1fa010,GH_PLAYER_FRAME_ARGUMENT);
                    scan->rank=(uint8_t)rank;
                    scan->handle=handle;
                }
                if(gh_enemy_pressure_cues_0026ed68(enemy,scan->rank,&scan->request,&scan->phase,&pc))
                    return fail(s,pc?pc:0x26ed68,GH_PLAYER_FRAME_CALLEE);
                scan->accepted=scan->rank;
            }
        }
        scan->visited|=UINT64_C(1)<<i;
        scan->cursor=init->enemy_next[i];
    }
    *accepted=scan->accepted;
    return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status taunt_00114460(gh_game_player_frame *s)
{
 enum {BIND=1,SAMPLE,ROTATE,TRANSLATE,MARKER,HEAT,RANK,INPUT,SCAN};
 const gh_player_frame_bindings *b=&s->b;
 gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 if(b->work->room!=0x104&&b->work->room!=0x103)return fail(s,0x114460,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  if(p[0x2f6]){
   s->hurt_phase=p[0x2f6]==1?SAMPLE:INPUT;
  }else{
   if(!b->model||!b->resource||b->resource_bytes<0x8a8||!b->initialize_motion||!b->rate)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   sh(p+0x5e0,0);
   sh(p+0x5e2,0);
   uint32_t random;
   gh_player_frame_status status=idle_random(s,&random);
   if(status)return status;
   const size_t row=(random&1u)?0x230:0x8a0;
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,.work=b->work,
      .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+row),
      .sequence_candidate_offset=w(b->resource+row+4),.blend_frames=3,
      .release_previous_sequence=1,.rate=b->rate};
   s->hurt_phase=BIND;
  }
 }
 if(s->hurt_phase==BIND){
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  sh(p+0x568,1);
  p[0x2f6]=1;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=MARKER;
 }
 if(s->hurt_phase==MARKER){
  s->hurt_phase=INPUT;
  if((half(p+0x3ac)&1u)&&half(p+0x568)){
   sh(p+0x568,0);
   s->taunt=(gh_player_taunt_scan){0};
   s->hurt_phase=SCAN;
  }
 }
 if(s->hurt_phase==SCAN){
  int rank;
  const gh_player_frame_status status=b->work->room==0x103?
      twin_taunt_00291b90(s,&rank):r104_taunt_nearby_00291b90(s,&rank);
  if(status)return status;
  s->pending_damage=rank;
  s->hurt_phase=rank?HEAT:INPUT;
 }
 if(s->hurt_phase==HEAT){
  if(gh_game_heat_gain_002a9978(b->init,b->work,b->save,s->pending_damage==5?6.0f:12.0f,&pc))
   return fail(s,pc,GH_PLAYER_FRAME_NUMERIC);
  s->hurt_phase=s->pending_damage==5?INPUT:RANK;
 }
 if(s->hurt_phase==RANK){
  const gh_player_frame_status status=damage_score_001fa280(s,-250);
  if(status)return status;
  s->hurt_phase=INPUT;
 }
 if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->input_started){
  const gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
  if(status)return fail(s,0x123938,status);
  s->input_started=1;
 }
 const gh_player_frame_status status=gh_game_player_dodge_input_00123938(
     b->idle_input,b->idle_input_bindings,&s->input_result);
 return status?fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status):GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status heat_transition_00114120_001142e0(gh_game_player_frame *s,int finishing)
{
 enum { BIND=1, FINISH_GIVE, SAMPLE, ROTATE, TRANSLATE, ACTIVATE, RELEASE, STRIKE, INPUT, DONE };
 const gh_player_frame_bindings *b=&s->b;
 const gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;
 uint32_t pc=0;
 const unsigned motion_row=finishing?0x18:0x10;
 if(!gh_player_heat_actor(actor) || !b->current_player || b->current_player->bytes != p ||
    (b->model && (!gh_player_heat_model(b->model) || b->model->root.bytes != p ||
                  b->model->work != b->work)) || p[0x2f7])
  return fail(s,finishing?0x1142e0:0x114120,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  put(p+0x54c,0x41700000u);
  if(p[0x2f6])s->hurt_phase=p[0x2f6]==1?SAMPLE:finishing?INPUT:ACTIVATE;
  else{
   if(!finishing&&(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698)))
    return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!finishing){
    const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
    if(drop)return drop;
   }
   if(!b->model||!b->resource||b->resource_bytes<motion_row+8||!b->initialize_motion)
    return fail(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
   sh(p+0x5e0,0);sh(p+0x5e2,0);
   p[0x648]=0;
   put(p+0x640,0);
   if(!finishing)configure_player_kick(p,5,1);
   s->hurt_phase=BIND;
  }
 }
 if(s->hurt_phase==BIND){
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.motion_offset=w(b->resource+motion_row),
   .sequence_candidate_offset=w(b->resource+motion_row+4),.blend_frames=3,.release_previous_sequence=1,.rate=b->rate};
  const gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
  if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=finishing?FINISH_GIVE:SAMPLE;
  if(!finishing)p[0x2f6]=1;
 }
 if(s->hurt_phase==FINISH_GIVE){
  configure_player_kick(p,5,1);
  sh(p+0x3ac,(uint16_t)(half(p+0x3ac)|1u));
  const gh_hitarea_status status=gh_player_attack_hitarea_0010a438(actor,b->give_objects,&pc);
  if(status)return fail(s,pc?pc:0x10a438,status==GH_HITAREA_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  p[0x2f6]=1;
  s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion||!b->rate)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.model=b->model,.work=b->work,
   .resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(status)return fail(s,pc?pc:0x157c18,status);
  if(s->motion_ended)memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=finishing?INPUT:ACTIVATE;
 }
 if(s->hurt_phase==ACTIVATE){
  if((half(p+0x3ac)&1u)&&!b->init->heat[0x10]){
   if(!b->effects||!b->current_player||b->current_player->bytes!=actor->bytes)
    return fail(s,0x306200,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
    return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
   {
    const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
    if(drop)return drop;
   }
   const gh_player_init_status status=gh_game_heat_set_mode_002a9cc8(b->init,GH_STATIC_BINARY32_REFERENCE,1,&pc);
   if(status)return fail(s,pc?pc:0x2a9cc8,GH_PLAYER_FRAME_CALLEE);
   s->hurt_phase=RELEASE;
  }else s->hurt_phase=STRIKE;
 }
 if(s->hurt_phase==RELEASE){
  unsigned slot;
  const gh_effect_status status=gh_game_effect_release_00306200(b->effects,b->current_player,3,2,&pc,&slot);
  if(status)return fail(s,pc?pc:0x306200,GH_PLAYER_FRAME_CALLEE);
  put(p+0x15f4,(w(p+0x15f4)|0x10u)&~0x20u);
  s->hurt_phase=STRIKE;
 }
 if(s->hurt_phase==STRIKE){
  const gh_hitarea_status status=gh_player_attack_hitarea_0010a438(actor,b->give_objects,&pc);
  if(status)return fail(s,pc?pc:0x10a438,status==GH_HITAREA_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->hurt_phase=INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->input_started){
   const gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);
   s->input_started=1;
  }
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(
      b->idle_input,b->idle_input_bindings,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  if(!s->input_result){
   if(finishing&&(half(p+0x3ac)&1u))
    put(p+0x15f4,(w(p+0x15f4)&~0x10u)|0x20u);
   sf(p+0x674,0.05f);
   sh(p+0x3ac,(uint16_t)(half(p+0x3ac)|0x800u));
  }
  s->hurt_phase=DONE;
 }
 return GH_PLAYER_FRAME_OK;
}

/* These PL00 callbacks bind once, track the camera during sampling, then
 * release it on the last frame before moving the root. Only the rear strike
 * scores, publishes Give shapes and consumes input. Dispatch by original
 * callback so the same script works with any scene that requested it. */
typedef struct {
  uint32_t entry;
  uint16_t row, alternate;
  enum { REAR_STRIKE, PLACE_XZ } kind;
} camera_action;

static const camera_action *camera_action_for(uint32_t entry)
{
  static const camera_action actions[] = {
      {0x111010, 0x494, 0x4bc, REAR_STRIKE},
      {0x115f60, 0x8b8, 0, PLACE_XZ},
      {0x1160a0, 0x954, 0, PLACE_XZ},
  };
  for (size_t i = 0; i < sizeof(actions) / sizeof(actions[0]); ++i)
    if (actions[i].entry == entry)
      return &actions[i];
  return NULL;
}

static gh_player_frame_status camera_action_step(gh_game_player_frame *s, const camera_action *action)
{
  const int strike = action->kind == REAR_STRIKE;
  enum {
    BIND = 1,
    SCORE,
    CAMERA,
    SAMPLE,
    END_CAMERA,
    ROTATE,
    TRANSLATE,
    GIVE,
    SLOW,
    INPUT,
    INPUT_CAMERA,
    DONE
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  uint32_t pc = 0;
  if (!b->model || b->model->root.bytes != p || b->model->root.size != actor->size ||
      b->model->enemy_entry || !b->model->ready || half(p + 0x2fe) != 0x100 ||
      actor->original_vtable214 != 0x41d220 || w(p + 0x214) != 0x41d220)
    return fail(s, action->entry, GH_PLAYER_FRAME_ARGUMENT);
  if (!s->hurt_phase) {
    /* Each callback writes its cooldown even when the phase is above 1. */
    put(p + 0x54c, strike ? 0x40400000u : 0x40a00000u);
    if (p[0x2f6] > 1)
      s->hurt_phase = strike ? GIVE : DONE;
    else if (p[0x2f6])
      s->hurt_phase = CAMERA;
    else {
      const unsigned alternate = action->alternate && p[0x2f7];
      const unsigned row = alternate ? action->alternate : action->row;
      if (!strike && !actor->alias_f0)
        return fail(s, action->entry, GH_PLAYER_FRAME_ARGUMENT);
      if (!b->resource || b->resource_bytes < row + 8 || !b->initialize_motion || !b->rate)
        return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
      sh(p + 0x5e0, 0);
      sh(p + 0x5e2, 0);
      if (!strike)
        history_clear(p);
      p[0x648] = 0;
      put(p + 0x640, 0); /*124E58*/
      if (strike) {
        for (unsigned side = 0; side < 2; side++) {
          put(p + 0x1668 + 4 * side, 50);
          put(p + 0x1660 + 4 * side, alternate ? 38 : 37);
          put(p + 0x1670 + 4 * side, 29);
          put(p + 0x1678 + 4 * side, 0);
          sh(p + 0x1680 + 2 * side, 291);
        }
        p[0x1684] = 0;
      } else {
        /* 115FB4 / 1160F4: keep the current height, including in +490. */
        put(actor->alias_f0, w(p + 0x660));
        put(actor->alias_f0 + 8, w(p + 0x668));
        memmove(p + 0x490, actor->alias_f0, 12);
        put(p + 0x104, w(p + 0x670));
      }
      s->pending_motion = (gh_player_motion_request){.player = b->player,
                                                     .model = b->model,
                                                     .work = b->work,
                                                     .resource = b->resource,
                                                     .resource_bytes = b->resource_bytes,
                                                     .motion_offset = w(b->resource + row),
                                                     .sequence_candidate_offset = w(b->resource + row + 4),
                                                     .release_previous_sequence = 1,
                                                     .rate = b->rate};
      s->hurt_phase = BIND;
    }
  }
  if (s->hurt_phase == BIND) {
    const gh_player_init_status status = b->initialize_motion(b->motion_context, &s->pending_motion, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    if (strike)
      s->hurt_phase = SCORE;
    else {
      ++p[0x2f6];
      s->hurt_phase = CAMERA;
    }
  }
  if (s->hurt_phase == SCORE) {
    const gh_player_frame_status status = damage_score_001fa280(s, -100);
    if (status)
      return status;
    ++p[0x2f6];
    put(p + 0x54c, 0x41700000u);
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->grab_camera(b->motion_context, b->model, &pc);
    if (status)
      return fail(s, pc ? pc : 0x124ec0, status);
    put(p + 0x15f4, w(p + 0x15f4) | 2u);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion || !b->rate)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request request = {.player = b->player,
                                              .model = b->model,
                                              .work = b->work,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate};
    const gh_player_frame_status status =
        b->advance_motion(b->motion_context, &request, &s->motion_ended, &pc);
    if (status)
      return fail(s, pc ? pc : 0x157c18, status);
    s->hurt_phase = s->motion_ended ? END_CAMERA : ROTATE;
  }
  if (s->hurt_phase == END_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->damage_camera_exit(b->damage_context, b, &pc);
    if (status)
      return fail(s, pc ? pc : 0x124f60, status);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    memset(p + 0x2f4, 0, 4);
    s->hurt_phase = ROTATE;
  }
  if (gh_player_root_step(actor, b->work, &s->hurt_phase, ROTATE, TRANSLATE,
                          strike ? GIVE : DONE, &pc))
    return fail(s, pc, GH_PLAYER_FRAME_UNSUPPORTED);
  if (s->hurt_phase == GIVE) {
    const gh_hitarea_status status = gh_player_attack_hitarea_0010a438(actor, b->give_objects, &pc);
    if (status)
      return fail(s, pc ? pc : 0x10a438,
                  status == GH_HITAREA_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE);
    s->hurt_phase = SLOW;
  }
  if (s->hurt_phase == SLOW) {
    if (half(p + 0x3ac) & 0x100u) {
      if (!b->roulette_time_scale)
        return fail(s, 0x292f38, GH_PLAYER_FRAME_UNSUPPORTED);
      const gh_player_frame_status status = b->roulette_time_scale(b->effect_context, 0x3d4ccccdu, &pc);
      if (status)
        return fail(s, pc ? pc : 0x292f38, status);
    }
    s->hurt_phase = INPUT;
  }
  if (s->hurt_phase == INPUT) {
    const gh_player_frame_status status = hurt_input_00123938(s);
    if (status)
      return status;
    s->hurt_phase = s->input_result ? INPUT_CAMERA : DONE;
  }
  if (s->hurt_phase == INPUT_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->damage_camera_exit(b->damage_context, b, &pc);
    if (status)
      return fail(s, pc ? pc : 0x124f60, status);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    s->hurt_phase = DONE;
  }
  return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status body(gh_game_player_frame*s){const gh_player_frame_bindings*b=&s->b;uint8_t*p=b->player->view.bytes;const uint8_t*work=(const uint8_t*)b->work;uint32_t pc=0;float angle;
 if(s->stage==0){if(w(work+0x5d8)&0x80000000u||w(b->init->object_pool+0xacd0)){s->bound=0;s->frontier=0;return GH_PLAYER_FRAME_OK;}s->previous_left=number(w(p+0x60c));if(!isfinite(s->previous_left))return fail(s,0x108b0c,GH_PLAYER_FRAME_NUMERIC);int x=(int)(int8_t)work[0x1f0],y=(int)(int8_t)work[0x1f1];s->left_x=(int16_t)x;s->left_y=(int16_t)y;sf(p+0x60c,(float)(x*x+y*y));s->stage=1;}
 if(s->stage==1){int x=s->left_x,y=s->left_y;if(gh_game_angle_001f8180((float)-x,(float)y,&angle,b->numeric_policy,&pc))return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);sf(p+0x604,angle);sf(p+0x608,angle<0?-angle:angle);float current=number(w(p+0x60c));p[0x61c]=(uint8_t)(s->previous_left<=100&&current>100);p[0x61d]=(uint8_t)(s->previous_left<=10000&&current>10000);p[0x61f]=(uint8_t)(current>100);s->previous_right=number(w(p+0x618));if(!isfinite(s->previous_right))return fail(s,0x108c40,GH_PLAYER_FRAME_NUMERIC);int x2=(int)(int8_t)work[0x1f2],y2=(int)(int8_t)work[0x1f3];s->right_x=(int16_t)x2;s->right_y=(int16_t)y2;sf(p+0x618,(float)(x2*x2+y2*y2));s->stage=2;}
 if(s->stage==2){float timer=number(w(p+0x15d0));if(!isfinite(timer))return fail(s,0x108dc0,GH_PLAYER_FRAME_NUMERIC);int x=s->right_x,y=s->right_y;if(gh_game_angle_001f8180((float)-x,(float)y,&angle,b->numeric_policy,&pc))return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);sf(p+0x610,angle);sf(p+0x614,angle<0?-angle:angle);float current=number(w(p+0x618));p[0x61e]=(uint8_t)(s->previous_right<=100&&current>100);p[0x620]=(uint8_t)(current>100);uint32_t n=w(p+0x5f8);if(!n)put(p+0x5f4,0);else put(p+0x5f8,n-1);static const unsigned offsets[]={0x626,0x621,0x622,0x623,0x624,0x625,0x627,0x628};for(unsigned i=0;i<8;i++)decrement_byte(p+offsets[i]);if(timer!=0)sf(p+0x15d0,sub(timer,1));put(p+0x674,0);n=w(p+0x5fc);if(n){uint32_t next=n-1;put(p+0x5fc,next);int32_t signed_next;memcpy(&signed_next,&next,4);s->effect_pending=(uint8_t)(signed_next<1);}s->stage=3;}
 if(s->stage==3){if(s->effect_pending){if(!b->current_player||!b->effects)return fail(s,0x306200,GH_PLAYER_FRAME_UNSUPPORTED);unsigned slot;gh_effect_status e=gh_game_effect_release_00306200(b->effects,b->current_player,5,2,&pc,&slot);if(e)return fail(s,pc?pc:0x306200,GH_PLAYER_FRAME_CALLEE);s->effect_pending=0;}if(!b->save.bytes||b->save.size<GH_CORE_SAVE_BYTES||!b->scenario.bytes||b->scenario.size<0x15)return fail(s,0x108db8,GH_PLAYER_FRAME_ARGUMENT);unsigned stage=work[0x5b1];if((w(b->save.bytes+0x14)&0x4000000)||b->scenario.bytes[0x14])stage=b->init->enemies[0x5b4];static const uint32_t multiplier[]={0x3f800000,0x3f800000,0x3f99999a,0x3fb33333,0x3fcccccd,0x3fe66666,0x40000000,0x400ccccd,0x4019999a};put(p+0x600,stage<=8?multiplier[stage]:0x3f800000);uint32_t pressed=w(work+8);if(pressed&0x80)p[0x621]=3;if(pressed&0x10)p[0x622]=3;if(pressed&0x20)p[0x625]=3;if(pressed&0x40)p[0x623]=3;if(pressed&8)p[0x624]=3;if(pressed&(w(work+0x56c)?0x10:0x40))p[0x626]=3;if(p[0x61d]&&number(w(p+0x608))<number(0x3f860a92)){if(!p[0x628])p[0x628]=10;else {p[0x628]=0;p[0x627]=2;}}gh_player_frame_status e=gh_game_player_button_history_00126820(&b->player->view,b->work);if(e)return e;s->stage=4;}
 if(s->stage==4){if(!b->camera||!b->camera->constructed||b->init->active_camera!=b->camera->identity)return fail(s,0x108f04,GH_PLAYER_FRAME_UNSUPPORTED);float x=sub(number(w(b->camera->fields+0x200)),number(w(b->camera->fields+0x210))),z=sub(number(w(b->camera->fields+0x208)),number(w(b->camera->fields+0x218)));if(gh_game_angle_001f8180(x,z,&angle,b->numeric_policy,&pc))return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);sf(p+0x15f8,angle);s->stage=5;}
 if(s->stage==5){if(p[0x61f]){volatile float sum=number(w(p+0x15f8))+number(w(p+0x604));float wrapped;if(gh_id_angle_reference_001f7d48(sum,&wrapped))return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);sf(p+0x15fc,wrapped);}/*2E0D60→2E0B78→2E0AD8 returns1 unconditionally: both diagnosticprints truly skipped. */decrement_byte(p+0x648);decrement_byte(p+0x1600);decrement_byte(p+0x1601);decrement_byte(p+0x1602);decrement_half(p+0x1616);decrement_half(p+0x1618);decrement_byte(p+0x1603);s->stage=6;}
 if(s->stage==6){
  gh_player_target_bindings local={.player=&b->player->view};
  const gh_player_target_bindings *targets=&local;
  if((int8_t)p[0x648]>0&&w(p+0x640)&&b->idle_input_bindings)
   targets=&b->idle_input_bindings->targets;
  if(targets->player!=&b->player->view)return fail(s,0x124c30,GH_PLAYER_FRAME_ARGUMENT);
  gh_player_target_status status=gh_player_check_attack_target_00124c30(targets,b->init,&pc);
  if(status)return fail(s,pc?pc:0x124c30,status==GH_PLAYER_TARGET_UNSUPPORTED?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  s->stage=7;
 }
 if(s->stage==7){
  gh_player_target target;
  if(!s->enemy_focus_fallback){
   s->enemy_focus_previous=(uint8_t)(w(p+0x690)!=0);
   gh_player_frame_status e=enemy_focus(s,s->enemy_focus_previous?26:24,
    number(s->enemy_focus_previous?0x3f1c61aa:0x3f060a92),&target);
   if(e)return e;
   /* Canonical handle stands in for the original actor pointer word. */
   put(p+0x690,target.handle);
   s->enemy_focus_fallback=(uint8_t)(!target.handle);
  }
  if(s->enemy_focus_fallback){
   gh_player_frame_status e=enemy_focus(s,s->enemy_focus_previous?10:8,number(0x40490fdb),&target);
   if(e)return e;
   put(p+0x690,target.handle);
   s->enemy_focus_fallback=0;
  }
  s->stage=8;
 }
 if(s->stage==8){uint32_t scalar;if(!elf_word(b,w(p+0x5d8)==4?0x3bd46c:0x3bd468,&scalar))return fail(s,0x109280,GH_PLAYER_FRAME_ARGUMENT);put(p+0x15f0,scalar);s->stage=9;}
 if(s->stage==9){gh_player_frame_status e=heat_frame(s);if(e)return e;s->stage=10;}
 if(s->stage==10){gh_player_frame_status e=damage_frame(s);if(e)return e;put(p+0x15f4,w(p+0x15f4)&0xfe000076u);s->stage=11;}
 if(s->stage==11){if(!b->solids)return fail(s,0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);gh_solid_unit_status e=gh_collision_solid_set_enabled_001351d8(b->solids,&b->player->view,1,&pc);if(e)return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_CALLEE);put(p+0x250,w(p+0x250)&~0x10000u);s->stage=12;}
 if(s->stage==12){gh_player_frame_status e=reset_give(s);if(e)return e;put(p+0x1610,0x3f800000);s->stage=13;}
 if(s->stage==13){uint32_t selector,delta;if(!elf_word(b,0x3bd0b8+(uint32_t)p[0x2f4]*8,&delta)||!elf_word(b,0x3bd0bc+(uint32_t)p[0x2f4]*8,&selector))return fail(s,0x10931c,GH_PLAYER_FRAME_ARGUMENT);if((int16_t)(delta>>16)>=0)return fail(s,0x10931c,GH_PLAYER_FRAME_UNSUPPORTED);if((int16_t)delta!=0)return fail(s,0x10931c,GH_PLAYER_FRAME_UNSUPPORTED);s->state_entry=selector;s->stage=14;}
 if(s->stage==14&&s->state_entry==0x10b9c0){const gh_player_frame_status e=cannon_0010b9c0(s);if(e)return e;s->stage=16;}
 if(s->stage==14&&s->state_entry==0x10b6b0){if(p[0x2f5]>0x46)p[0x2f5]=0;uint32_t method,descriptor;if(!elf_word(b,0x3bd0f0+(uint32_t)p[0x2f5]*8,&descriptor)||!elf_word(b,0x3bd0f4+(uint32_t)p[0x2f5]*8,&method))return fail(s,0x10b6b0,GH_PLAYER_FRAME_ARGUMENT);if((int16_t)(descriptor>>16)>=0||(int16_t)descriptor)return fail(s,0x10b6b0,GH_PLAYER_FRAME_UNSUPPORTED);s->state_entry=method;s->stage=15;}
 if(s->stage==14&&s->state_entry==0x122c48){
  const unsigned selector=p[0x2f5];
  if(selector>1||(int16_t)half(p+0x54a)>0)
   return fail(s,0x122c48,GH_PLAYER_FRAME_UNSUPPORTED);
  p[0x648]=0;put(p+0x640,0);
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))
   return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  {
   const gh_player_frame_status drop=drop_carried_prop_0012b928(s);
   if(drop)return drop;
  }
  uint32_t descriptor,method;
  const uint32_t slot=0x3bd458+8*selector;
  if(!elf_word(b,slot,&descriptor)||!elf_word(b,slot+4,&method)||
     descriptor!=0xffff0000u||method!=(selector?0x122e90u:0x122d18u))
   return fail(s,0x122c48,GH_PLAYER_FRAME_UNSUPPORTED);
  s->state_entry=method;s->stage=15;
 }
 if(s->stage==14&&s->state_entry==0x11a820){
  uint32_t method,descriptor;
  const unsigned selector=p[0x2f5];
  const int em26_hold=selector==0xc&&r701_em26_player_lender(b)!=NULL;
  const int em0f64=selector==0x1a&&r700_em0f64_player_lender(b)!=NULL;
  const int em79_hold=selector==0x13&&em79_hold_owner(b);
  const int em79_hold17=selector==0x11&&em79_hold_owner(b);
  const int native10=selector==0x10&&r700_player10_owner(b);
  const int em65_hold=selector==0x1f&&em65_hold_owner(b);
  const int em64_hold=(selector==0x1d||selector==0x1e)&&em64_hold_owner(b);
  const int em42_hold=selector==0x19&&em42_hold_owner(b);
  const int em25_far=selector==0x16&&r702_far_hold_owner(b);
  const int r200_near=selector==0x15&&r200_em1a_player15_owner(b);
  const int em56_hold=selector==0x18&&b->grab_attacker&&b->grab_attacker->bytes&&w(b->grab_attacker->bytes+0x564)==0x256u;
  const int charge=selector==0x1b&&r203_grab_lender(b);
  const int shield=selector==0x14&&r203_shield_lender(b);
  const int r104_grab=selector==9&&(b->work->room==0x104||registered_r202_paired_attacker(b));
  const int devil_grab=selector==0xd&&(b->work->room==0x100||
   (b->grab_attacker&&b->enemies&&w(p+0x694)&&
    gh_enemy_ems_transform_take_model(b->enemies,b->grab_attacker)));
  if (!em0f64 && !em26_hold && selector != 0 && selector != 1 && selector != 2 && selector != 3 &&
      selector != 4 && selector != 5 && selector != 6 && selector != 8 && !em64_hold && !em65_hold && !em42_hold &&
      !em79_hold && !em25_far && !r200_near && !em79_hold17 && !native10 && !em56_hold && !r104_grab &&
      selector != 0xa && selector != 0xb && !devil_grab && !charge && !shield && selector != 0xf)
    return fail(s, 0x11a820, GH_PLAYER_FRAME_UNSUPPORTED);
  p[0x648]=0;put(p+0x640,0);
  sh(p+0x5e0,0);sh(p+0x5e2,0);p[0x1603]=0;sh(p+0x1618,0);
  const gh_player_frame_status drop_status=drop_carried_prop_0012b928(s);
  if(drop_status)return drop_status;
  const uint32_t slot=0x3bd328+8*selector;
  const uint32_t expected = selector == 0     ? 0x11a8f8
                            : selector == 1   ? 0x11aaa0
                            : selector == 2   ? 0x11ac80
                            : selector == 3   ? 0x11add8
                            : selector == 4   ? 0x11b280
                            : selector == 5   ? 0x11b3e8
                            : selector == 6   ? 0x11b5f8
                            : selector == 8   ? 0x11baf8
                            : em0f64         ? 0x1209a0
                            : em26_hold      ? 0x11c988
                            : r104_grab       ? 0x11bf20
                            : native10        ? 0x11da30
                            : em79_hold17     ? 0x11de30
                            : em79_hold       ? 0x11e748
                            : r200_near      ? 0x11f0d0
                            : em25_far       ? 0x11f438
                            : em64_hold       ? (selector==0x1e?0x1215c8:0x1212d0)
                            : em65_hold       ? 0x121798
                            : em42_hold       ? 0x1205d8
                            : em56_hold       ? 0x11fd10
                            : selector == 0xa ? 0x11c348
                            : selector == 0xb ? 0x11c608
                            : devil_grab      ? 0x11cee8
                            : charge          ? 0x120bc0
                            : shield          ? 0x11ecb0
                                              : 0x11d4b0;
  if(!elf_word(b,slot,&descriptor)||!elf_word(b,slot+4,&method)||
     descriptor!=0xffff0000u||method!=expected)
   return fail(s,0x11a820,GH_PLAYER_FRAME_UNSUPPORTED);
  s->state_entry=method;s->stage=15;
 }
 if(s->stage==15&&s->state_entry==0x117600){
  gh_player_frame_status status=escape_grab_00117600(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11b3e8){
  const gh_player_frame_status status=hurt_r103_em14_sphere_0011b3e8(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11ecb0){const gh_player_frame_status z=hurt_r203_shield_0011ecb0(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11de30){const gh_player_frame_status z=hurt_em79_0011de30(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11da30){const gh_player_frame_status z=hurt_r700_native10_0011da30(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x1209a0){const gh_player_frame_status z=hurt_r700_em0f64_001209a0(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11e748){const gh_player_frame_status z=hurt_em79_0011e748(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11f0d0){const gh_player_frame_status z=hurt_r200_near_0011f0d0(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11f438){const gh_player_frame_status z=hurt_r702_far_0011f438(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&(s->state_entry==0x1212d0||s->state_entry==0x1215c8)){const gh_player_frame_status z=hurt_em64_001212d0(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x121798){const gh_player_frame_status z=hurt_em65_00121798(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x1205d8){const gh_player_frame_status z=hurt_em42_001205d8(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11fd10){const gh_player_frame_status z=hurt_em56_hold_0011fd10(s);if(z)return z;s->stage=16;}
 if(s->stage==15&&(s->state_entry==0x11d4b0||s->state_entry==0x120bc0)){
  const gh_player_frame_status status=hurt_boss_throw(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11c988){
  const gh_player_frame_status st=hurt_r701_em26_0011c988(s);if(st)return st;s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11cee8){
  const gh_player_frame_status status=hurt_devil_grab_0011cee8(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&(s->state_entry==0x11baf8||s->state_entry==0x11bf20)){
  gh_player_frame_status status=hurt_paired_grab(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11c348){
  gh_player_frame_status status=hurt_grab_0011c348(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&(s->state_entry==0x122d18||s->state_entry==0x122e90)){
  const int fall_pose=s->state_entry==0x122e90;
  put(p+0x54c,0x41f00000);
  if(p[0x2f6]>=2)s->stage=16;
  else if(s->hurt_phase==0&&p[0x2f6]==1)s->hurt_phase=8;
  if(s->stage==15&&s->hurt_phase==0){
   gh_player_frame_status status=hurt_sound(s,0xd6);
   if(status)return status;
   s->hurt_phase=fall_pose?1:3;
  }
  if(s->hurt_phase==1){
   gh_player_frame_status status=hurt_sound(s,0x123);
   if(status)return status;
   s->hurt_phase=2;
  }
  if(s->hurt_phase==2){
   gh_player_frame_status status=hurt_vibration_0012c348(s,3);
   if(status)return status;
   s->hurt_phase=3;
  }
  if(s->hurt_phase==3){
   if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
   if(status)return fail(s,pc?pc:0x2ca718,status);
   s->hurt_phase=4;
  }
  if(s->hurt_phase==4){
   gh_player_frame_status status=damage_score_001fa280(s,1000);
   if(status)return status;
   s->hurt_phase=fall_pose?5:12;
  }
  if(s->hurt_phase==12){
   gh_player_frame_status status=hurt_vibration_0012c348(s,3);
   if(status)return status;
   s->hurt_phase=5;
  }
  if(s->hurt_phase==5){
   unsigned row=0x16c;
   if(fall_pose){
    gh_player_frame_status chosen=select_fall_row(s,1,&row);
    if(chosen)return chosen;
   }else if(!b->model||!b->resource||b->resource_bytes<0x174||!b->initialize_motion||p[0x2f7])
    return fail(s,0x122d64,GH_PLAYER_FRAME_UNSUPPORTED);
   s->pending_motion=(gh_player_motion_request){.player=b->player,.model=b->model,
      .work=b->work,.resource=b->resource,.resource_bytes=b->resource_bytes,
      .motion_offset=w(b->resource+row),.sequence_candidate_offset=w(b->resource+row+4),
      .blend_frames=2,.release_previous_sequence=fall_pose,.rate=b->rate};
   s->hurt_phase=fall_pose?6:7;
  }
  if(s->hurt_phase==6){
   if(!b->take_binding_known)return fail(s,0x123070,GH_PLAYER_FRAME_UNSUPPORTED);
   if(b->take_object){
    if(!b->take_object->bytes||b->take_object->size<0x1c)
     return fail(s,0x123070,GH_PLAYER_FRAME_ARGUMENT);
    const uint8_t *hit=b->take_object->bytes;
    if(gh_game_angle_001f8180(number(w(hit+0x10)),number(w(hit+0x18)),&angle,b->numeric_policy,&pc))
     return fail(s,pc?pc:0x1f8180,GH_PLAYER_FRAME_UNSUPPORTED);
    volatile float rotated=angle+number(0x40490fdb);
    if(gh_id_angle_reference_001f7d48(rotated,&angle))
     return fail(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
    sf(p+0x104,angle);
   }
   s->hurt_phase=7;
  }
  if(s->hurt_phase==7){
   gh_player_init_status status=b->initialize_motion(b->motion_context,&s->pending_motion,&pc);
   if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
       GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
   put(p+0x15b0,fall_pose?40:130);
   p[0x2f6]=1;
   s->hurt_phase=8;
  }
  if(s->hurt_phase==8){
   if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
   if(status)return fail(s,pc?pc:0x124ec0,status);
   if(fall_pose)put(p+0x15f4,w(p+0x15f4)|2u);
   const uint32_t timer=w(p+0x15b0);
   if(timer)put(p+0x15b0,timer-1);
   else b->work->flags|=8u;
   s->hurt_phase=9;
  }
  if(s->hurt_phase==9){
   if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_motion_request request={.player=b->player,.work=b->work,
       .model=b->model,.resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
   int ended;
   gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
   if(status)return fail(s,pc?pc:0x157c18,status);
   if(ended){b->work->flags|=8u;p[0x2f6]=2;}
   s->hurt_phase=10;
  }
  if(s->hurt_phase==10){
   if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
    return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
   s->hurt_phase=11;
  }
  if(s->hurt_phase==11){
   if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
    return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
   s->stage=16;
  }
 }
 if(s->stage==15&&s->state_entry==0x11c608){
  const gh_title_player_view *attacker=b->grab_attacker;
  if(!attacker||!attacker->bytes||attacker->size<0x642||p[0x2f6]>7)
   return fail(s,0x11c608,GH_PLAYER_FRAME_UNSUPPORTED);
  const uint8_t *source=attacker->bytes;
  const unsigned stamp=half(source+0x640);
  const uint32_t dependency=w(source+0x564);
  const int area11=b->work->room==0x102&&dependency==0x202&&stamp==0x17&&
     attacker->size>=0x16c8&&!source[0x1650]&&w(source+0x16c4)==2;
  const int side=b->work->room==0x101&&attacker->size>0x1650&&
     attacker->original_vtable214==0x4479c8&&source[0x1650]==6&&
     ((dependency==0x202&&stamp==0x27)||(dependency==0x203&&stamp==0x28));
  const int registered_em03=registered_default_long_grab_attacker(b);
  if(b->enemies&&b->grab_attacker_handle){
   gh_enemy_ems_live lender={0};
   if (gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &lender) || !lender.enemy202 ||
       !lender.model || lender.actor != &lender.enemy202->entry.object || &lender.actor->view != attacker ||
       lender.enemy202->entry.b.init != b->init || lender.model->work != b->work ||
       (!gh_enemy_entry_model_is_registered(lender.model) &&
        !(gh_r501_em17_binding(&lender.enemy202->motion.motion.b) &&
          gh_enemy_entry_model_is_long_grab_lender(lender.model))) ||
       ((lender.enemy202->entry.request.dependency_kind == 0x202 ||
         (lender.enemy202->entry.request.object_kind == 0x202 &&
          lender.enemy202->entry.request.dependency_kind == 0x203)) &&
        !registered_em03))
     return fail(s, 0x11c608, GH_PLAYER_FRAME_UNSUPPORTED);
  }
  const int arena=r103_grab_attacker(b->work,attacker,0x203);
  const int arena_boss=r103_grab_attacker(b->work,attacker,0x214);
  const int wave_em02=b->work->room==0x100&&dependency==0x202&&
     attacker->original_vtable214==0x4479c8&&w(source+0x214)==0x4479c8&&
     attacker->size>=0x16c8&&!source[0x1650]&&
     ((stamp==29&&w(source+0x16c4)==2)||(stamp==32&&!w(source+0x16c4)));
  if((!arena_boss&&!wave_em02&&!registered_em03&&(p[0x2f6]==4||p[0x2f6]==5))||
     (!registered_em03&&!area11&&!side&&!arena&&!arena_boss&&!wave_em02&&(b->work->room!=0x100||dependency!=0x203||stamp!=19)))
   return fail(s,0x11c608,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->hurt_phase){
   put(p+0x54c,0x40a00000);
   put(p+0x250,w(p+0x250)|0x10000u);
   if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,&b->player->view,0,&pc))
    return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
   b->init->enemies[0x53c]=2;
   s->hurt_phase=1;
  }
  if(s->hurt_phase==1){
   if(p[0x2f6]==0||p[0x2f6]==2){
    gh_player_frame_status status=place_grab_001299f0(s,attacker,0xbd98c7e3u,0x3f231f8au);
    if(status)return status;
   }
   s->hurt_phase=2;
  }
  if(s->hurt_phase==2&&!(p[0x2f6]&1u)){
   if(!p[0x2f6]&&(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698)))
    return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_object_view *resource=&b->grab_resource;
   const unsigned phase=p[0x2f6];
   const unsigned row=phase==4&&(int16_t)half(p+0x54a)<1?0x810:
      phase>=4?0x800:phase==2?0x7f8:0x808;
   if(!b->initialize_motion||!resource->bytes||resource->size<row+8)
    return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_motion_request request={.player=b->player,.model=b->model,
     .work=b->work,.resource=resource->bytes,.resource_bytes=resource->size,
     .motion_offset=w(resource->bytes+row),
     .sequence_candidate_offset=w(resource->bytes+row+4),
     .blend_frames=phase>=4?3:0,.release_previous_sequence=1,.rate=b->rate};
   gh_player_init_status status=b->initialize_motion(b->motion_context,&request,&pc);
   if(status)return fail(s,pc?pc:0x2a8578,status==GH_PLAYER_INIT_UNSUPPORTED?
      GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
   if(phase==4){
    put(p+0x15b0,30);
    s->hurt_phase=14;
   }else if(phase==6){
    p[0x2f6]=7;
    s->hurt_phase=4;
   }else if(p[0x2f6]==2){
    put(p+0x15b0,5);
    p[0x2f6]=3;
    s->hurt_phase=4;
   }else{
    sh(p+0x56e,15);
    s->hurt_phase=3;
   }
  }
  if(s->hurt_phase==3){
   gh_player_frame_status status=damage_score_001fa280(s,320);
   if(status)return status;
   p[0x2f6]=1;
   s->hurt_phase=4;
  }
  if(s->hurt_phase==14){
   if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status=b->death_fade(b->damage_context,&pc);
   if(status)return fail(s,pc?pc:0x2ca718,status);
   s->hurt_phase=15;
  }
  if(s->hurt_phase==15){
   gh_player_frame_status status=damage_score_001fa280(s,1000);
   if(status)return status;
   p[0x2f6]=5;
   s->hurt_phase=4;
  }
  if(p[0x2f6]==1&&half(p+0x56e)&&s->hurt_phase<=4){
   float position[3],offset[3];
   memcpy(position,b->player->view.alias_f0,12);
   memcpy(offset,attacker->bytes+0x550,12);
   for(unsigned i=0;i<3;i++){
    volatile float next=position[i]+offset[i];
    if(!isfinite(next))return fail(s,0x11c738,GH_PLAYER_FRAME_NUMERIC);
    position[i]=next;
   }
   sh(p+0x56e,(uint16_t)(half(p+0x56e)-1));
   memcpy(b->player->view.alias_f0,position,12);
  }
  if(s->hurt_phase<=4)s->hurt_phase=5;
  if(s->hurt_phase==5){
   if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status status=b->grab_camera(b->motion_context,b->model,&pc);
   if(status)return fail(s,pc?pc:0x124ec0,status);
   put(p+0x15f4,w(p+0x15f4)|2u);
   if(p[0x2f6]==5)sh(p+0x434,half(p+0x434)|8u);
   s->hurt_phase=6;
  }
  if(s->hurt_phase==6){
   if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_motion_request request={.player=b->player,.work=b->work,
    .model=b->model,.resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
   int ended=0;
   gh_player_frame_status status=b->advance_motion(b->motion_context,&request,&ended,&pc);
   if(status)return fail(s,pc?pc:0x157c18,status);
   if(p[0x2f6]==1){if(ended)p[0x2f6]=2;}
   else if(p[0x2f6]==5){if(ended)b->work->flags|=8u;}
   else if(p[0x2f6]==7){if(ended)s->hurt_phase=11;}
   else{
    if(ended)put(p+0x15b0,5);
    const uint32_t remaining=w(p+0x15b0);
    if(remaining)put(p+0x15b0,remaining-1);
    if(remaining==1)s->hurt_phase=9;
   }
   if(s->hurt_phase==6)s->hurt_phase=7;
  }
  if(s->hurt_phase==9){
   /* The paired throw applies damage directly from the live grabber's
    * +76C scalar. This original call has no Take entry. */
   if(attacker->size<0x770)return fail(s,0x11c828,GH_PLAYER_FRAME_ARGUMENT);
   fenv_t env;
   if(feholdexcept(&env))return fail(s,0x11c82c,GH_PLAYER_FRAME_NUMERIC);
   if(fesetround(FE_TOWARDZERO)){
    (void)fesetenv(&env);
    return fail(s,0x11c82c,GH_PLAYER_FRAME_NUMERIC);
   }
   volatile float scaled=number(w(attacker->bytes+0x76c))*10.0f;
   if(fesetenv(&env)||!isfinite(scaled)||scaled<0||scaled>=2147483648.0f)
    return fail(s,0x11c830,GH_PLAYER_FRAME_NUMERIC);
   gh_player_frame_status status=damage_hp_0012c0f8(s,(int32_t)scaled);
   if(status)return status;
   s->hurt_phase=10;
  }
  if(s->hurt_phase==10){
   gh_player_frame_status status=hurt_vibration_0012c348(s,0);
   if(status)return status;
   s->hurt_phase=7;
  }
  if(s->hurt_phase==11){
   if(w(p+0x15f4)&2u){
    if(!b->damage_camera_exit)return fail(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
    put(p+0x15f4,w(p+0x15f4)&~2u);
    s->hurt_phase=12;
   }else s->hurt_phase=13;
  }
  if(s->hurt_phase==12){
   gh_player_frame_status status=b->damage_camera_exit(b->damage_context,b,&pc);
   if(status)return fail(s,pc?pc:0x124f60,status);
   s->hurt_phase=13;
  }
  if(s->hurt_phase==13){
   p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
   s->hurt_phase=7;
  }
  if(s->hurt_phase==7){
   if(gh_player_root_rotation_0014f9f0(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
    return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
   s->hurt_phase=8;
  }
  if(gh_player_root_translation_0014f928(&b->player->view,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11a8f8){
  gh_player_frame_status status=hurt_small_0011a8f8(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x11aaa0){gh_player_frame_status e=hurt_reaction_0011aaa0(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11ac80){gh_player_frame_status e=hurt_deflect_0011ac80(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11add8){gh_player_frame_status e=hurt_fall_0011add8(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11b280){gh_player_frame_status e=hurt_rise_0011b280(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x11b5f8){gh_player_frame_status e=hurt_stagger_0011b5f8(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x1162c0){
  gh_player_frame_status status=r700_sink_001162c0(s);if(status)return status;s->stage=16;
 }
 if (s->stage == 15 && s->state_entry == 0x1161e0) {
   gh_player_frame_status status = pyramid_in_001161e0(s);
   if (status)
     return status;
   s->stage = 16;
 }
 if(s->stage==15&&s->state_entry==0x11a530){
  gh_player_frame_status status=event_wait_0011a530(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x114460){
  const gh_player_frame_status status=taunt_00114460(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&(s->state_entry==0x114120||s->state_entry==0x1142e0)){
  const gh_player_frame_status status=heat_transition_00114120_001142e0(s,s->state_entry==0x1142e0);
  if(status)return status;
  s->stage=16;
 }
 if (s->stage == 15) {
   const camera_action *action = camera_action_for(s->state_entry);
   if (action) {
     const gh_player_frame_status status = camera_action_step(s, action);
     if (status)
       return status;
     s->stage = 16;
   }
 }
 if(s->stage==15&&s->state_entry==0x110e98){gh_player_frame_status e=throw_box_00110e98(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x115310){gh_player_frame_status e=interact_00115310(s);if(e)return e;s->stage=16;}
 const gh_player_reel_attack *reel=s->stage==15?gh_player_reel_attack_for(s->state_entry):NULL;
 if(reel){
  const gh_player_frame_status status=roulette_attack(s,reel);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x112a48){
  const gh_player_frame_status status=roulette_shot_00112a48(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x114608){
  const gh_player_frame_status status=roulette_00114608(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x1156d8){
  gh_player_frame_status status=step_up_001156d8(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10be18){gh_player_frame_status e=idle_frame(s);if(e)return e;s->stage=16;}
 if(s->stage==15&&s->state_entry==0x10cd38){
  gh_player_frame_status status=dodge_0010cd38(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10e230){
  const gh_player_frame_status status=evade_strike_0010e230(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10d0e0){
  const gh_player_frame_status status=forward_evade_0010d0e0(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10c300){gh_player_frame_status e=gh_game_player_walk_0010c300(&s->walk,b);if(e)return fail(s,s->walk.frontier?s->walk.frontier:0x10c300,e);s->stage=16;}
 if(s->stage==15&&s->state_entry==0x10d3a8){
  if(!b->square_attack)return fail(s,0x10d3a8,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status e=b->square_attack(b->square_context,b,&pc);
  if(e)return fail(s,pc?pc:0x10d3a8,e);
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10cb10){
  const gh_player_frame_status status=quick_turn_0010cb10(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10c930){
  gh_player_frame_status status=player_turn_0010c930(s);
  if(status)return status;
  s->stage=16;
 }
 if(s->stage==15&&s->state_entry==0x10c5a8){gh_player_frame_status e=gh_game_player_run_0010c5a8(&s->run,b);if(e)return fail(s,s->run.frontier?s->run.frontier:0x10c5a8,e);s->stage=16;}
 if(s->stage==16){
  /* 10938C follows every state handler. During Heat, 1093B0 refreshes
   * the damage cooldown before the three Take nodes and 12BB38. */
  if(!s->post_take_index&&b->init->heat[0x10])put(p+0x54c,0x40a00000);
  if(!b->take_binding_known)return fail(s,0x1fd610,GH_PLAYER_FRAME_UNSUPPORTED);
  if(b->take_object){
   while(s->post_take_index<3){
    const int16_t index=(int16_t)half(p+0x67c+4*s->post_take_index);
    gh_hitarea_status status=gh_hitarea_object_set_node_active_001fd610(
        b->take_object,index,p[0x1603]==0,&pc);
    if(status)return fail(s,pc?pc:0x1fd610,GH_PLAYER_FRAME_CALLEE);
    s->post_take_index++;
   }
  }else s->post_take_index=3;
  if(s->state_entry==0x10be18&&s->idle_phase==11)s->idle_phase=12;
  const gh_effect_create_bindings effect={.work=b->work,.random=&b->init->random,.model=b->model,
     .storage=b->effects?*b->effects:(gh_effect_release_bindings){0}};
  gh_player_post_status e=gh_player_state_effect_with_create_0012bb38(&s->post_state,&b->player->view,
     b->effects,b->effects?&effect:NULL);if(e)return fail(s,s->post_state.frontier?s->post_state.frontier:0x12bb38,e==GH_PLAYER_POST_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=17;}
 if(s->stage==17){gh_player_post_status e=gh_player_mesh_visibility_resource_001236e8(&s->post_state,b->node_cache,b->save,b->resource,b->resource_bytes);if(e)return fail(s,s->post_state.frontier?s->post_state.frontier:0x1236e8,e==GH_PLAYER_POST_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=18;}
 if(s->stage==18){uint32_t ignored;gh_player_post_status e=gh_player_camera_mode_00123908(b->init,&ignored);if(e)return fail(s,0x138f88,GH_PLAYER_FRAME_CALLEE);s->stage=19;}
 if(s->stage==19){if(!b->player->view.alias_f0)return fail(s,0x1348e8,GH_PLAYER_FRAME_ARGUMENT);memcpy(s->previous_world_position,b->player->view.alias_f0,12);s->stage=20;}
 if(s->stage==20){if(!b->solids)return fail(s,0x1348e8,GH_PLAYER_FRAME_UNSUPPORTED);int original_hit=0;gh_solid_unit_status e=gh_collision_solid_step_resume_001348e8(b->solids,&b->player->view,GH_STATIC_BINARY32_REFERENCE,&s->solid_frame,&original_hit,&pc);if(e)return fail(s,pc?pc:0x1348e8,e==GH_SOLID_UNIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=21;}
 if(s->stage==21){
  if(!(w(p+0x15f4)&0x3000)){
   if(!b->actors)return fail(s,0x132da0,GH_PLAYER_FRAME_UNSUPPORTED);
   s->sphere_call.work=b->work;
   gh_player_terrain_bindings tb={b->actors,&b->player->view,gh_terrain_sphere_query_001321d8,&s->sphere_call};int hit=0;
   /*1094B0 passes one attribute-output identity, t0=0, t1=NULL.*/
   gh_scene_ray_status e=gh_player_terrain_wall_00132da0(&s->wall_call,&tb,.4f,(w(p+0x15f4)&0x80)?0x224:0x200,s->terrain_position,&s->wall_report,0,NULL,&hit,&pc);
   if(e)return fail(s,pc?pc:0x132da0,e==GH_RAY_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
   if(hit){memcpy(b->player->view.alias_f0,s->terrain_position,4);memcpy(b->player->view.alias_f0+8,s->terrain_position+2,4);}
  }s->stage=22;
 }
 if(s->stage==22){put(p+0x474,0);put(p+0x480,0);put(p+0x484,0x3f800000);put(p+0x488,0);s->stage=23;}
 if(s->stage==23){
  if(!(w(p+0x15f4)&0x80)){
   if(!b->actors||!b->player->view.alias_f0)return fail(s,0x1329c0,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!s->floor_call.active)s->floor_height=number(w(b->player->view.alias_f0+4));
   gh_player_terrain_bindings tb={.tables=b->actors,.actor=&b->player->view};int hit=0;
   gh_scene_ray_status e=gh_player_terrain_floor_001329c0(&s->floor_call,&tb,20,s->terrain_position,s->terrain_normal,&s->floor_report,&hit,&pc);
   if(e)return fail(s,pc?pc:0x1329c0,e==GH_RAY_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
   float floor_y=hit?s->terrain_position[1]:s->floor_height,current_y=number(w(b->player->view.alias_f0+4)),velocity=number(w(p+0x1608));
   if(!isfinite(floor_y)||!isfinite(current_y)||!isfinite(velocity))return fail(s,0x10954c,GH_PLAYER_FRAME_NUMERIC);
   if(hit&&(!s->floor_report.attributes||s->floor_report.attribute_bytes<2))return fail(s,0x109534,GH_PLAYER_FRAME_ARGUMENT);
   volatile float threshold=floor_y+.4f;
   if(velocity==0&&current_y<threshold){current_y=floor_y;velocity=0;}
   else {float gravity=number(w(p+0x1604));if(!isfinite(gravity))return fail(s,0x10959c,GH_PLAYER_FRAME_NUMERIC);velocity=sub(velocity,gravity);volatile float next=current_y+velocity;current_y=next;}
   if(current_y<floor_y){current_y=floor_y;velocity=0;}
   if(!isfinite(current_y)||!isfinite(velocity))return fail(s,0x1095cc,GH_PLAYER_FRAME_NUMERIC);
   /*109534 is LHU, zero extended into the word474; not a pointer/SW load.*/
   if(hit){put(p+0x474,half(s->floor_report.attributes));memcpy(p+0x480,s->terrain_normal,12);}
   else {put(p+0x480,0);put(p+0x484,0x3f800000);put(p+0x488,0);}
   sf(b->player->view.alias_f0+4,current_y);sf(p+0x1608,velocity);
  }s->stage=24;
 }
 if(s->stage==24){
  /*14FB48 consumes the SAME ordered eight SEQ effect slots. Keep unknown
   * positive producers precise; skip and release branches are original work.*/
  while(s->sequence_effect_index<half(p+0x3ae)){
   if(s->sequence_effect_index>=8)return fail(s,0x14fb48,GH_PLAYER_FRAME_ARGUMENT);
   const uint8_t*entry=p+0x3b0+s->sequence_effect_index*12;uint8_t flags=entry[9];
   if(!((flags&4)&&p[0x436])){
    if(flags&0x80){
     if(!b->effects)return fail(s,0x306200,GH_PLAYER_FRAME_UNSUPPORTED);uint32_t raw=w(entry+4);int32_t kind;memcpy(&kind,&raw,4);unsigned slot=0;
     gh_effect_status e=gh_game_effect_release_00306200(b->effects,(flags&1)?&b->player->view:NULL,kind,2,&pc,&slot);
     if(e)return fail(s,pc?pc:0x306200,GH_PLAYER_FRAME_CALLEE);
    }else{
     const uint32_t mode=w(entry+4);
     const int r700_sink=entry[0]==1&&!mode&&entry[8]==255&&s->state_entry==0x1162c0&&
       gh_r700_sink_effect(b->model,&b->player->view,entry[1],flags);
     const int takeoff=s->state_entry==0x1156d8&&half(p+0x2f4)==0x3100&&
       p[0x2f6]==1&&!p[0x2f7]&&entry[1]==0x3f&&mode==UINT32_MAX;
     const int rise=(entry[1]==0x3e&&mode==UINT32_MAX)||wake_up_effect(s,entry);
     const int grab=entry[1]==0x42&&mode==0&&s->state_entry==0x11c348;
     const int heat_finish=entry[1]==0x28&&mode==0&&s->state_entry==0x1142e0;
     const uint8_t *em42_record=s->state_entry==0x1205d8&&b->model?gh_effect_r607_player_hold_record(b->model,&b->player->view):NULL;
     const int em79_hold=entry[0]==0xd0&&!mode&&entry[8]==0xff&&flags==7&&em79_hold_owner(b)&&
       ((s->state_entry==0x11e748&&(entry[1]==0x78||entry[1]==0x79))||
        (s->state_entry==0x11de30&&(entry[1]==0x46||entry[1]==6)));
     /*Original EM76 SEQ2428/2430 each contain exactly one frame0
      *CD record. Retain the actual borrowed model/source and phase.*/
     const gh_actor_motion *native10_motion = b->model ? b->model->motion_owner : NULL;
     const unsigned native10_row = p[0x2f6] == 1 ? 0x2428u : p[0x2f6] == 3 ? 0x2430u : 0;
     const int native10_hold =
         s->state_entry == 0x11da30 && r700_player10_owner(b) && native10_row && native10_motion &&
         native10_motion->b.model == b->model && native10_motion->b.borrowed_resource_entry &&
         native10_motion->b.borrowed_resource_owner ==
             &native10_motion->b.borrowed_resource_entry->initialize.model.model &&
         native10_motion->b.borrowed_resource_handle == b->grab_attacker_handle &&
         &native10_motion->b.borrowed_resource_entry->object.view == b->grab_attacker &&
         native10_motion->b.resource == b->grab_resource.bytes &&
         native10_motion->motion.offset == w(b->grab_resource.bytes + native10_row) &&
         native10_motion->sequence_offset == w(b->grab_resource.bytes + native10_row + 4) &&
         !native10_motion->start_frame_bits && !native10_motion->blend_frames && !native10_motion->flags &&
         entry[0] == 0xcd && entry[1] == (p[0x2f6] == 1 ? 0x71 : 0x1d) && !mode && entry[8] == 0xff &&
         flags == 7;
     const int em0f_hold=s->state_entry==0x11c988&&b->model&&!entry[0]&&entry[1]==0x49&&
       !mode&&entry[8]==0xff&&flags==7&&
       gh_effect_em0f_player_hold_record(b->model,&b->player->view)!=NULL;
     const int r200_near_hold=s->state_entry==0x11f0d0&&r200_em1a_player15_owner(b)&&
       b->model&&gh_r200_em1a_player15_bound(b->model->motion_owner)&&!entry[0]&&!mode&&
       entry[8]==0xff&&flags==7&&((p[0x2f6]==1&&entry[1]==0x47)||(p[0x2f6]==3&&entry[1]==0x48));
     const int em42_hold=em42_record&&!entry[0]&&entry[1]==em42_record[8]&&!mode&&entry[8]==0xff&&flags==7;
     const int em0a_grab=s->state_entry==0x11baf8&&p[0x2f6]==3&&
       entry[1]==0x35&&mode==UINT32_MAX&&flags==1&&em0a_grab_impact_source(b);
     const int r203_hold=(s->state_entry==0x120bc0&&entry[0]==0x63&&entry[1]==0x3c&&
       entry[8]==0xff&&flags==1&&mode==UINT32_MAX&&b->model&&
       b->model->root.bytes==b->player->view.bytes&&gh_actor_motion_bound_r203_hold(b->model->motion_owner))||
       (s->state_entry==0x1209a0&&!entry[0]&&entry[1]==0x3a&&entry[8]==0xff&&flags==1&&
        mode==UINT32_MAX&&b->model&&gh_r700_em0f64_player_bound(b->model->motion_owner));
     const int shield_hold=s->state_entry==0x11ecb0&&!entry[0]&&entry[1]==0x45&&entry[8]==0xff&&
       flags==7&&!mode&&b->model&&gh_r203_shield_hold_bound(b->model->motion_owner);
     const int boss_throw=b->work->room==0x103&&s->state_entry==0x11d4b0&&
       p[0x2f6]==1&&p[0x2f7]<=1&&entry[0]==0x6c&&entry[1]==(p[0x2f7]?0x3b:1)&&
       mode==UINT32_MAX&&flags==1;
     const int roulette_radial=b->work->room==0x103&&s->state_entry==0x10f1f0&&
       half(p+0x2f4)==0x1900&&p[0x2f6]==1&&!p[0x2f7]&&entry[1]==0x24&&mode==0;
     const int roulette_launch=gh_reel_scene_bound(b->work->room)&&s->state_entry==0x112a48&&
       p[0x2f6]==1&&!p[0x2f7]&&entry[1]==0x39&&mode==0;
     const int heat=entry[1]==0x22&&mode==UINT32_MAX&&s->state_entry==0x114120&&flags==1&&
       gh_player_heat_model(b->model) && b->model->root.bytes == p && b->model->work == b->work;
     const int forward_evade=s->state_entry==0x10d0e0&&
       p[0x2f6]==1&&!p[0x2f7]&&entry[1]>=0x29&&entry[1]<=0x2b&&mode==0;
     const int held_impact=(b->work->room==0x104||(b->model&&gh_actor_motion_bound_r202_pair(b->model->motion_owner)))&&s->state_entry==0x11bf20&&p[0x2f6]==3&&!p[0x2f7]&&
       entry[0]==0xa8&&entry[1]==0x19&&!entry[8]&&mode==UINT32_MAX&&flags==1;
     const uint8_t *em64_record = s->state_entry == 0x1212d0 && em64_hold_owner(b) && b->model
                                      ? gh_r602_em64_hold_effect_record(b->model->motion_owner)
                                      : NULL;
     const int em64_hold_fx = em64_record && entry[0] == 0xbc && entry[1] == 0x65 && !mode &&
                              entry[8] == 0xff && flags == 7 && em64_record[7] == 0xbc &&
                              em64_record[8] == 0x65;
     const int em65_hold=s->state_entry==0x121798&&em65_hold_owner(b)&&half(p+0x2f4)==0x1f01&&
        !p[0x2f7]&&entry[0]==0xbd&&entry[8]==0xff&&!mode&&flags==7&&
        ((p[0x2f6]==1&&entry[1]==0x29)||(p[0x2f6]==3&&entry[1]==0x2a));
     const int em25_far=s->state_entry==0x11f438&&r702_far_hold_owner(b)&&
       half(p+0x2f4)==0x1601&&p[0x2f6]==1&&!p[0x2f7]&&entry[0]==0x72&&entry[1]==1&&
       entry[8]==0xff&&!mode&&flags==7;
     const int devil_grab=s->state_entry==0x11cee8&&
       p[0x2f4]==1&&p[0x2f5]==0xd&&p[0x2f6]==1&&!p[0x2f7]&&
       entry[0]==0&&entry[1]==0x38&&entry[8]==0xff&&mode==0&&flags==5&&
       b->grab_attacker&&b->grab_attacker->bytes&&b->grab_attacker->size>=0x1944&&
       half(b->grab_attacker->bytes+0x2fe)==0x220&&
       (w(b->grab_attacker->bytes+0x564)==0x220||
        (w(b->grab_attacker->bytes+0x564)==0x221&&b->model&&
         gh_actor_motion_bound_devil_hold(b->model->motion_owner)&&
         b->grab_attacker==&b->model->motion_owner->b.borrowed_resource_entry->object.view))&&
       half(b->grab_attacker->bytes+0x640)==0xff;
     if (!b->effect_create ||
         (!held_impact &&
          (entry[8] != 0xff ||
           (!(r700_sink || native10_hold || em64_hold_fx || em65_hold || boss_throw || r203_hold || em79_hold || em25_far) &&
            (entry[0] != 0 ||
             (!(flags == 7 && (rise || takeoff || grab || heat_finish || roulette_launch ||
                               roulette_radial || forward_evade || shield_hold || em42_hold || em0f_hold || r200_near_hold)) &&
              !em0a_grab && !heat && !devil_grab))) ||
           (half(p + 0x434) & 2u))))
       return fail(s,
                   entry[8] != 0xff ? 0x306900
                   : (flags & 8)    ? 0x306838
                                    : 0x306528,
                   GH_PLAYER_FRAME_UNSUPPORTED);
     const gh_player_frame_effect_request request={.actor=&b->player->view,.kind=entry[1],
       .parameter_bits=entry[0],.mode=mode,.selector=-1,.sequence_scale=held_impact?0x3f800000u:w(p+0x114)};
     if(!request.sequence_scale)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
     gh_player_frame_status status=b->effect_create(b->effect_context,&request,&pc);
     if(status)return fail(s,pc?pc:0x306528,status);
    }
   }s->sequence_effect_index++;
  }s->stage=25;
 }
 if(s->stage==25){gh_player_ground_status e=gh_player_ground_pose_00108ab0(&s->ground_pose,&b->player->view,b->model,b->ground_globals);if(e)return fail(s,s->ground_pose.frontier?s->ground_pose.frontier:0x1095f4,e==GH_GROUND_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=26;}
 if(s->stage==26){
  if(s->model_failure_latched)return s->model_failure_status;
  if(!b->model||b->model->root.bytes!=p)return fail(s,0x149eb8,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_actor_model_status e=gh_actor_model_update_hierarchy_00149eb8(b->model,GH_STATIC_BINARY32_REFERENCE);
  if(e){s->model_failure_latched=1;s->model_failure_status=e==GH_ACTOR_MODEL_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;return fail(s,b->model->frontier?b->model->frontier:0x149eb8,s->model_failure_status);}s->stage=27;
 }
 if(s->stage==27){
  gh_motion_solve_bindings mb={.model=b->model,.work=b->work,.actors=b->actors,.ik_globals=b->ik_globals,.atan_coeff=b->atan_coeff};
  gh_actor_motion_status e=gh_actor_motion_solve_00152a20(&s->pose_solve,&mb,GH_STATIC_BINARY32_REFERENCE,&pc);if(e)return fail(s,pc?pc:0x152a20,e==GH_ACTOR_MOTION_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=28;
 }
 if(s->stage==28){
  gh_actor_model_status e=gh_actor_finish_model_resume_0014a038(&s->finish_model,b->model,GH_STATIC_BINARY32_REFERENCE);
  if(e)return fail(s,b->model->frontier?b->model->frontier:0x14a038,e==GH_ACTOR_MODEL_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=29;
 }
 if(s->stage==29){
  gh_player_opacity_bindings ob={.init=b->init,.camera=b->opacity_camera?b->opacity_camera:b->camera,.globals=b->opacity_globals,.aux_68c=b->aux_68c,.auxiliary_binding_known=b->auxiliary_68c_binding_known,.policy=b->numeric_policy};
  gh_player_opacity_status e=gh_player_opacity_00123160(&s->opacity_call,&b->player->view,&ob);if(e)return fail(s,s->opacity_call.frontier?s->opacity_call.frontier:0x123160,e==GH_OPACITY_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);s->stage=30;
 }
 if(s->stage==30){
  gh_player_frame_tail_bindings tb={.player=b->player,.work=b->work,.init=b->init,.save=b->save,.save_binding_known=1,.previous_world_position=s->previous_world_position,
   .target_644=b->target_644,.aux_698=b->aux_698,.aux_6a0=b->aux_6a0,.auxiliary_bindings_known=b->auxiliary_bindings_known,.cockpit_flags_1ca0=b->cockpit_flags_1ca0,.effects=b->effects,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_player_frame_tail_status e=gh_game_player_frame_tail_001097e0(&s->tail,&tb);if(e)return fail(s,s->tail.frontier?s->tail.frontier:0x1097e0,e==GH_PLAYER_TAIL_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  if(!s->tail.complete)return fail(s,0x1097e0,GH_PLAYER_FRAME_CALLEE);s->stage=31;s->bound=0;s->frontier=0;return GH_PLAYER_FRAME_OK;
 }
 return fail(s,s->state_entry?s->state_entry:0x10931c,GH_PLAYER_FRAME_UNSUPPORTED);
}
gh_player_frame_status gh_game_player_frame_00108ab0(gh_game_player_frame*s,const gh_player_frame_bindings*b){if(!s||!b||!b->player||!b->player->view.bytes||b->player->view.size<GH_TITLE_PLAYER_BYTES||!b->work||!b->init)return GH_PLAYER_FRAME_ARGUMENT;if(s->bound&&!same(&s->b,b))return GH_PLAYER_FRAME_BUSY;if(!s->bound){s->b=*b;s->bound=1;s->stage=0;s->effect_pending=0;s->heat_stage=0;s->damage_stage=0;s->damage_region_hit=0;s->hurt_phase=s->step_up_phase=s->script_wait_phase=0;s->give_index=s->give_phase=0;s->state_entry=0;s->idle_phase=0;s->pending_motion=(gh_player_motion_request){0};s->motion_step_complete=s->idle_end_prefix_done=s->idle_end_needs_random=0;s->input_started=s->post_take_index=0;s->input_result=0;s->post_state=(gh_game_player_post_state){0};s->wall_call=(gh_player_terrain_call){0};s->floor_call=(gh_player_terrain_call){0};s->sphere_call=(gh_terrain_sphere_call){.work=b->work};s->wall_report=(gh_scene_ray_report){0};s->floor_report=(gh_scene_ray_report){0};s->ground_pose=(gh_player_ground_pose_call){0};s->pose_solve=(gh_motion_solve){0};s->model_failure_latched=0;s->sequence_effect_index=0;s->opacity_call=(gh_player_opacity_call){0};s->tail=(gh_game_player_frame_tail){0};s->finish_model=(gh_actor_finish_model_call){0};s->walk=(gh_player_walk_call){0};s->run=(gh_player_run_call){0};}fenv_t env;if(feholdexcept(&env))return GH_PLAYER_FRAME_NUMERIC;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_PLAYER_FRAME_NUMERIC;}gh_player_frame_status e=body(s);if(fesetenv(&env))return GH_PLAYER_FRAME_NUMERIC;return e;}
