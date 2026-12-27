#include "game_actor_attached_sound.h"
#include "game_scene_at_geometry.h"
#include "game_scene_meshes.h"
#include "game_om_item_benefit.h"
#include "enemy_se_banks.h"
#include "game_om_frame.h"
#include <string.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static gh_voice_status fail(gh_actor_attached_sound*s,uint32_t pc,gh_voice_status e,uint32_t*f){s->frontier=pc;if(f)*f=pc;return e;}
static gh_voice_status random_word(void*opaque,uint32_t*out,uint32_t*f){gh_actor_attached_sound*s=opaque;if(!s||!s->bound||!s->b.random||gh_game_mt_next_0030f348(s->b.random,out))return s?fail(s,0x31cfe0,GH_VOICE_ARGUMENT,f):GH_VOICE_ARGUMENT;return GH_VOICE_OK;}
gh_voice_status gh_actor_sound_reverb_002cae10(gh_bundle_entry *entry,const float *position,uint8_t *out)
{
 if(!entry||!position||!out)return GH_VOICE_ARGUMENT;
 if(!entry->bytes){if(entry->size)return GH_VOICE_BOUNDS;*out=0;return GH_VOICE_OK;}
 if(entry->size<8)return GH_VOICE_BOUNDS;
 if(w(entry->bytes+4)!=0x3f8ccccdu){*entry=(gh_bundle_entry){0};*out=0;return GH_VOICE_OK;}
 if(entry->size<10)return GH_VOICE_BOUNDS;
 const unsigned count=entry->bytes[8];
 if(count&&(entry->size<0x20||count>(entry->size-0x20)/0x38))return GH_VOICE_BOUNDS;
 /* Reverse priority. An inactive record never masks an earlier region. */
 for(unsigned n=count;n;n--){
  const uint8_t *r=entry->bytes+0x20+(n-1)*0x38;
  if(w(r+0x34))continue;
  int hit=0;
  if(gh_scene_at_volume_contains_002c0a98(r,position,1,&hit))return GH_VOICE_UNSUPPORTED;
  if(hit){*out=w(r+0x2c)!=0;return GH_VOICE_OK;}
 }
 *out=entry->bytes[9]!=0;
 return GH_VOICE_OK;
}

static gh_voice_status probe(void*opaque,const float*position,int check_seh,gh_se_attached_environment*out,uint32_t*f){gh_actor_attached_sound*s=opaque;if(!s||!s->bound||!out||!position)return GH_VOICE_ARGUMENT;gh_sound_control*c=s->b.control;gh_sound_scene*scene=s->b.scene;if(!c->initialized||!scene->startup_bound||scene->control!=c||!gh_se_voice_uses_registry(s->b.voices,scene->registry))return fail(s,0x2cdd18,GH_VOICE_ARGUMENT,f);/* Actualboot375630 scalarprofile; future settings require realwriter. */static const uint32_t gains[6]={0x42fe0000,0x42fe0000,0x42fe0000,0x42b40000,0x42fe0000,0x42b40000};for(unsigned i=0;i<6;i++)if(c->gain_bits[i]!=gains[i])return fail(s,0x375630,GH_VOICE_UNSUPPORTED,f);const uint8_t*work=(const uint8_t*)s->b.work;gh_se_attached_environment env={.system_flags_5e4=w(work+0x5e4),.game_flags_5d8=w(work+0x5d8),.gain64_bits=scene->ratios60[1],.se_level_q8=0x5a00,.output_mode=c->output_mode};uint32_t debug=w(work+0x58c);memcpy(&env.debug58c,&debug,4);
 if(check_seh&&!(env.system_flags_5e4&0x08000000u)){
  const gh_voice_status status=gh_actor_sound_reverb_002cae10(&scene->seh,position,&env.reverb);
  if(status)return fail(s,status==GH_VOICE_UNSUPPORTED?0x2c0a98:0x2cae10,status,f);
 }
 env.gain68_bits=scene->ratios60[2];env.gain68_known=1;
 memcpy(env.listener_position_c0,c->listener_position_c0,sizeof(env.listener_position_c0));
 memcpy(env.listener_matrix_d0,c->listener_matrix_d0,sizeof(env.listener_matrix_d0));
 env.listener_mode110=c->listener_mode110;
 env.sound_flags_ac=&c->flags_ac;
 env.sound_flags_b0=&c->flags_b0;
 env.scene_tables=s->scene_tables;
 *out=env;return GH_VOICE_OK;}
gh_voice_status gh_actor_attached_sound_bind(gh_actor_attached_sound*s,const gh_actor_attached_sound_bindings*b){if(!s||!b||!b->voices||!b->control||!b->scene||!b->work||!b->random||!b->control->initialized||!b->scene->startup_bound||b->scene->control!=b->control||!gh_se_voice_uses_registry(b->voices,b->scene->registry))return GH_VOICE_ARGUMENT;if(s->bound)return s->b.voices==b->voices&&s->b.control==b->control&&s->b.scene==b->scene&&s->b.work==b->work&&s->b.random==b->random?GH_VOICE_OK:GH_VOICE_ARGUMENT;s->b=*b;s->bound=1;s->frontier=0;return GH_VOICE_OK;}
gh_actor_motion_status gh_actor_attached_sound_roulette(const gh_om_item_heat_benefit *c,
 uint32_t *handle,uint32_t *frontier)
{
 if(!c||!c->sound_owner||!handle||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 gh_actor_attached_sound *s=c->sound_owner;*handle=*frontier=0;
 const gh_voice_status status=gh_se_voice_request_roulette(c,probe,random_word,handle);
 s->detail=(int)status;s->frontier=gh_se_voice_frontier(s->b.voices);
 if(!status)return GH_ACTOR_MOTION_OK;
 *frontier=s->frontier?s->frontier:0x2cba48;
 return status==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:
     status==GH_VOICE_ARGUMENT||status==GH_VOICE_BOUNDS?GH_ACTOR_MOTION_ARGUMENT:GH_ACTOR_MOTION_CALLEE;
}
gh_actor_motion_status gh_actor_attached_sound_slot2_positioned(void *opaque, const void *owner,
                                                                gh_se_positioned_authorize authorize,
                                                                int16_t program, const float position[4],
                                                                uint32_t *handle, uint32_t *pc)
{
  gh_actor_attached_sound *s = opaque;
  if (!s || !s->bound || !owner || !authorize || !position || !handle || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_voice_status status = gh_se_voice_request_slot2_002cb968(s->b.voices, owner, authorize, program,
                                                              position, probe, s, handle);
  s->detail = status;
  *pc = s->frontier = gh_se_voice_frontier(s->b.voices);
  return status ? (status == GH_VOICE_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE)
                : GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_actor_attached_sound_dograce_positioned(void *opaque, const void *owner,
                                                                  gh_se_positioned_authorize authorize,
                                                                  int16_t program, const float position[4],
                                                                  uint32_t *handle, uint32_t *pc)
{
  gh_actor_attached_sound *s = opaque;
  if (!s || !s->bound || !owner || !authorize || !position || !handle || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_voice_status status = gh_se_voice_request_dograce_002cb968(s->b.voices, owner, authorize, program,
                                                                position, probe, s, handle);
  s->detail = status;
  *pc = s->frontier = gh_se_voice_frontier(s->b.voices);
  return status ? (status == GH_VOICE_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE)
                : GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status
gh_actor_attached_sound_dograce_result_positioned(void *opaque, const void *owner,
                                                  gh_se_positioned_authorize authorize, int16_t program,
                                                  const float position[4], uint32_t *handle, uint32_t *pc)
{
  gh_actor_attached_sound *s = opaque;
  if (!s || !s->bound || !owner || !authorize || !position || !handle || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_voice_status status = gh_se_voice_request_dograce_result_002cb968(
      s->b.voices, owner, authorize, program, position, probe, s, s->b.random, handle);
  s->detail = status;
  *pc = s->frontier = gh_se_voice_frontier(s->b.voices);
  return status ? (status == GH_VOICE_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE)
                : GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_actor_attached_sound_r301_cannon_positioned(void *opaque, const void *owner,
                                                                      gh_se_positioned_authorize authorize,
                                                                      int16_t program,
                                                                      const float position[4],
                                                                      uint32_t *handle, uint32_t *pc)
{
  gh_actor_attached_sound *s = opaque;
  if (!s || !s->bound || !owner || !authorize || !position || !handle || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_voice_status status = gh_se_voice_request_r301_cannon_002cb968(s->b.voices, owner, authorize, program,
                                                                    position, probe, s, handle);
  s->detail = status;
  *pc = s->frontier = gh_se_voice_frontier(s->b.voices);
  return status ? (status == GH_VOICE_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE)
                : GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_actor_attached_sound_r801_positioned(void*opaque,const gh_actor_model*model,
 int16_t program,const float position[4],uint32_t*handle,uint32_t*frontier)
{
 gh_actor_attached_sound*s=opaque;if(!s||!s->bound||!model||model->work!=s->b.work||!handle||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 gh_voice_status status=gh_se_voice_request_r801_002cb968(s->b.voices,model,program,position,probe,s,handle);
 s->detail=status;*frontier=s->frontier=gh_se_voice_frontier(s->b.voices);
 return status?status==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_actor_attached_sound_motion(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *f)
{
 gh_actor_attached_sound *s=opaque;
 if(f)*f=0;
 if(handle)*handle=0;
 if(!s||!s->bound||!r||!handle||!f||!r->model||!r->actor||!r->actor->bytes||
    r->actor->bytes!=r->model->root.bytes||r->actor->size!=r->model->root.size||
    r->actor->alias_f0!=r->model->root.alias_f0||r->actor->size<0x300)
  return GH_ACTOR_MOTION_ARGUMENT;
 s->frontier=0;
 int16_t bank=r->bank;
 /* 2CBA48 uses the fifth argument for logical bank 1, while 2CDD18
  * uses the fourth argument as the source position. */
 const gh_title_player_view *bank_actor=r->other_actor?r->other_actor:r->actor;
 if(r->other_actor&&(bank!=1||!bank_actor->bytes||bank_actor->size<0x568))
  return GH_ACTOR_MOTION_ARGUMENT;
 unsigned actor_kind=(unsigned)bank_actor->bytes[0x2fe]|(unsigned)bank_actor->bytes[0x2ff]<<8;
 /*109D38 reads projectile+424, then2CBA48's bank1 resolver falls
  * back to source+300 when its constructor's zero564 has no alias. */
 if (bank == 1 && r->other_actor && actor_kind == 0x3be && r->program == 0x25 &&
     r->model->work == s->b.work && r->model->root.original_vtable214 == 0x41d220 && !r->part &&
     !r->argument7 && !r->argument8 && !w(bank_actor->bytes + 0x424) && !w(bank_actor->bytes + 0x564) &&
     ((unsigned)bank_actor->bytes[0x300] | (unsigned)bank_actor->bytes[0x301] << 8) == 0x3be &&
     gh_om3be_r704_give(r->model->pools, s->b.work, bank_actor)) {
   int32_t resolved;
   const gh_enemy_se_status status =
       gh_enemy_se_resolve_002cb418(s->b.control->enemy_se_banks, 0x3be, &resolved);
   if (status) {
     s->detail = status;
     *f = s->frontier = 0x2cb418;
     return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   if (resolved == -1)
     return GH_ACTOR_MOTION_OK; /* Original completed search found no loaded bank. */
   bank = (int16_t)resolved;
 } else if (actor_kind >= 0x200 && actor_kind <= 0x2ff && bank != 0 && bank != 2) {
   int32_t dependency, actual_bank;
   if (bank_actor->size < 0x568) {
     *f = s->frontier = 0x2cb418;
     return GH_ACTOR_MOTION_BOUNDS;
   }
   memcpy(&dependency, bank_actor->bytes + 0x564, 4);
   gh_enemy_se_status e =
       gh_enemy_se_resolve_002cb418(s->b.control->enemy_se_banks, dependency, &actual_bank);
   if (e) {
     s->detail = e;
     *f = s->frontier = 0x2cb418;
     return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   if (actual_bank == -1)
     return GH_ACTOR_MOTION_OK;
   bank = (int16_t)actual_bank;
 } else if (bank == 1) {
   *f = s->frontier = 0x2cb3a8;
   return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 int32_t part = -1;
 if (r->part) {
   unsigned i;
   for (i = 0; i < r->model->part_count; i++)
     if (r->part == r->model->parts + i) {
       part = (int32_t)i;
       break;
     }
   if (i == r->model->part_count)
     return GH_ACTOR_MOTION_ARGUMENT;
 }
 int32_t delay;
 memcpy(&delay, &r->argument8, 4);
 gh_voice_status e = gh_se_voice_request_attached_sequence_resolved(
     s->b.voices, s, r, r->model, part, bank, r->program, r->argument7, delay, probe, s, random_word, s,
     handle, r, s->b.control->enemy_se_banks);
 s->detail = (int)e;
 s->frontier = gh_se_voice_frontier(s->b.voices);
 if (e) {
   *f = s->frontier ? s->frontier : 0x2cba48;
   return e == GH_VOICE_UNSUPPORTED                        ? GH_ACTOR_MOTION_UNSUPPORTED
          : e == GH_VOICE_ARGUMENT || e == GH_VOICE_BOUNDS ? GH_ACTOR_MOTION_ARGUMENT
                                                           : GH_ACTOR_MOTION_CALLEE;
 }
 return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_actor_attached_sound_r407_shutter(void*opaque,const struct gh_scene_meshes*meshes,uint32_t mesh,const void*key,uint32_t*handle,uint32_t*pc){
 gh_actor_attached_sound*s=opaque;if(!s||!s->bound||!meshes||meshes->work!=s->b.work||meshes->tables!=s->scene_tables||!handle||!pc)return GH_ACTOR_MOTION_ARGUMENT;
 gh_voice_status e=gh_se_voice_request_r407_shutter_002cba48(s->b.voices,s,key,meshes,mesh,probe,s,random_word,s,handle);s->detail=e;s->frontier=gh_se_voice_frontier(s->b.voices);*pc=s->frontier;
 return !e?GH_ACTOR_MOTION_OK:e==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
gh_voice_status gh_actor_attached_sound_abort(gh_actor_attached_sound*s){if(!s)return GH_VOICE_ARGUMENT;if(!s->bound)return GH_VOICE_OK;gh_voice_status e=gh_se_voice_abort_attached_owner(s->b.voices,s);if(e){s->frontier=gh_se_voice_frontier(s->b.voices);return e;}s->bound=0;s->frontier=0;s->scene_tables=NULL;return GH_VOICE_OK;}
gh_voice_status gh_actor_attached_sound_cancel_request(gh_actor_attached_sound *s,const gh_motion_sound_request *request)
{
 if(!s||!request)return GH_VOICE_ARGUMENT;
 if(!s->bound)return GH_VOICE_OK;
 const gh_voice_status status=gh_se_voice_abort_attached_request(s->b.voices,s,request);
 s->frontier=status?gh_se_voice_frontier(s->b.voices):0;
 return status;
}

gh_voice_status gh_actor_attached_sound_bind_scene_tables(gh_actor_attached_sound *s,
 struct gh_game_scene_tables *tables)
{
 if(!s||!s->bound||!tables||(s->scene_tables&&s->scene_tables!=tables))return GH_VOICE_ARGUMENT;
 s->scene_tables=tables;
 return GH_VOICE_OK;
}
