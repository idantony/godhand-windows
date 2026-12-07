#include "game_om_item_benefit.h"
#include "game_om_initialize.h"
#include <math.h>
#include <string.h>
static uint32_t word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static gh_object_step_status stop(gh_om_item_heat_benefit *c,uint32_t pc,uint32_t *out,gh_object_step_status status)
{c->frontier=pc;*out=pc;return status;}

int gh_om_item_heat_benefit_owner(const gh_om_factory *factory,const gh_title_player_view *view,const gh_om_object **out)
{
 if(out)*out=NULL;
 const gh_om_object *o=NULL;
 if(!out||!gh_om_factory_runtime_item_owner(factory,view,0x3e2,&o)||
    !gh_om_runtime_item_resource(o)||!o->initialization||!o->initialization->model.ready||
    view->bytes[0x2f4]||view->bytes[0x2f5]||view->bytes[0x2f6]!=4||view->bytes[0x2f7])return 0;
 gh_bundle bundle;gh_bundle_entry md;
 if(gh_bundle_open(o->resource.bytes,o->resource.file_extent,&bundle)||
    gh_bundle_find(&bundle,"MD",0,&md)||o->initialization->geometry.bytes!=md.bytes||
    o->initialization->geometry.size!=md.size||o->initialization->model.script.bytes!=md.bytes||
    o->initialization->model.script.size!=md.size)return 0;
 *out=o;return 1;
}
static int actual_player(const gh_om_item_heat_benefit_bindings *b)
{
 const gh_game_title_player *player=b->player;const gh_actor_model *model=b->player_model;
 if(!player||!player->ready||!model||model->native_identity!=model||!model->ready||
    !player->view.bytes||player->view.size<0x15f8||player->view.original_vtable214!=0x41d220||
    word(player->view.bytes+0x214)!=0x41d220||(word(player->view.bytes+0x2fc)>>16)!=0x100)return 0;
 return model->root.bytes==player->view.bytes&&model->root.size==player->view.size&&
    model->root.alias_f0==player->view.alias_f0&&model->work==b->work&&model->pools==b->factory->bindings.pools;
}
static int same_bindings(const gh_om_item_heat_benefit_bindings *a,const gh_om_item_heat_benefit_bindings *b)
{
 return a->factory==b->factory&&a->init==b->init&&a->work==b->work&&a->save.bytes==b->save.bytes&&
    a->save.size==b->save.size&&a->player==b->player&&a->player_model==b->player_model;
}
/* Actual 1C2408 ->1FA6C0/1FA750(a2=0), then13E2F8 returns immediately.
 * Preserve original wrapping addition before signed money saturation. */
static gh_object_step_status full_gold(gh_om_item_heat_benefit *c,uint32_t *pc)
{
 uint8_t *save=c->bindings.save.bytes;const uint8_t *work=(const uint8_t *)c->bindings.work;
 int32_t count;memcpy(&count,save+0x24,4);
 if(count<0)return stop(c,0x1fa750,pc,GH_OBJSTEP_UNSUPPORTED);
 const int premium=save[0x10]||save[0x11]||(word(work+0x59c)&0x40000u);
 const uint32_t amount=premium?2000u:1000u;
 if(count<16){put(save+0x28+4*(size_t)count,amount);put(save+0x24,(uint32_t)count+1u);}
 const uint32_t sum=word(save+0x20)+amount;
 const int64_t signed_sum=sum<=INT32_MAX?(int64_t)sum:(int64_t)sum-INT64_C(4294967296);
 const uint32_t money=(word(work+0x594)&0x2000000u)||signed_sum>999999?999999u:
    signed_sum<0?0u:(uint32_t)signed_sum;
 put(save+0x20,money);return GH_OBJSTEP_OK;
}
gh_object_step_status gh_om_item_heat_benefit_001c1370(gh_om_item_heat_benefit *c,
 const gh_om_item_heat_benefit_bindings *b,const gh_title_player_view *item,uint32_t *pc)
{
 if(pc)*pc=0;
 if(!c||!b||!pc)return GH_OBJSTEP_ARGUMENT;
 if(c->complete)return c->identity==c?GH_OBJSTEP_OK:GH_OBJSTEP_ARGUMENT;
 if(c->cancelled)return stop(c,0x1c1370,pc,GH_OBJSTEP_UNSUPPORTED);
 const gh_om_object *o=NULL;
 if(!b->factory||!b->init||!b->work||!b->save.bytes||b->save.size<GH_CORE_SAVE_BYTES||
    b->factory->bindings.work!=b->work||!actual_player(b)||
    !gh_om_item_heat_benefit_owner(b->factory,item,&o)||o->initialization->bindings->init!=b->init||
    o->initialization->bindings->save.bytes!=b->save.bytes||o->initialization->bindings->save.size!=b->save.size)
  return stop(c,0x1c1370,pc,GH_OBJSTEP_UNSUPPORTED);
 if(c->bound){
  if(c->identity!=c||!c->stage||c->stage>3||!same_bindings(&c->bindings,b)||c->object!=o||c->handle!=o->handle||
     gh_game_objects_validate_source(o->resource_manager,&c->source,o->resource.bytes,o->resource.file_extent))
   return stop(c,0x1c1370,pc,GH_OBJSTEP_UNSUPPORTED);
 }else{
  float maximum,current;memcpy(&maximum,b->init->heat,4);memcpy(&current,b->init->heat+4,4);
  if(!isfinite(maximum)||!isfinite(current))return stop(c,0x2a9978,pc,GH_OBJSTEP_UNSUPPORTED);
  c->identity=c;c->bindings=*b;c->object=o;c->handle=o->handle;c->source=o->resource.source;
  c->full=(uint8_t)(current>=maximum);c->stage=1;c->bound=1;
 }
 if(c->stage==1){
  if(c->full){gh_object_step_status status=full_gold(c,pc);if(status)return status;}
  c->stage=2;
 }
 if(c->stage==2){
  uint32_t next=0;
  if(gh_game_heat_gain_parameters_002a9978(b->init,b->work,b->save,1,120.0f,&b->player->view,&next))
   return stop(c,next?next:0x2a9978,pc,GH_OBJSTEP_UNSUPPORTED);
  const int devil=(word(b->player->view.bytes+0x15f4)&0x1000u)!=0;
  c->sound=(gh_motion_sound_request){.model=b->player_model,.actor=&b->player->view,
      .bank=devil?2:0,.program=devil?0xc8:0xde};
  c->stage=3;
 }
 if(c->stage==3){
  if(!c->sound_source||!c->sound_source->bound||c->sound_source->b.work!=b->work||c->sound_source->b.random!=&b->init->random)
   return stop(c,0x2cba48,pc,GH_OBJSTEP_UNSUPPORTED);
  if(c->sound_owner&&c->sound_owner!=c->sound_source)return stop(c,0x2cba48,pc,GH_OBJSTEP_ARGUMENT);
  c->sound_owner=c->sound_source;
  uint32_t handle=0,next=0;
  const gh_actor_motion_status status=gh_actor_attached_sound_motion(c->sound_source,&c->sound,&handle,&next);
  if(status)return stop(c,next?next:0x2cba48,pc,status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  c->sound_handle=handle;c->stage=4;c->complete=1;
 }
 c->frontier=0;return GH_OBJSTEP_OK;
}
gh_object_step_status gh_om_item_heat_benefit_abort(gh_om_item_heat_benefit *c,uint32_t *pc)
{
 if(pc)*pc=0;if(!c||!pc)return GH_OBJSTEP_ARGUMENT;
 if(!c->bound)return GH_OBJSTEP_OK;
 if(c->identity!=c)return stop(c,0x1c1370,pc,GH_OBJSTEP_ARGUMENT);
 gh_actor_attached_sound *source=c->sound_owner?c->sound_owner:c->sound_source;
 const gh_voice_status status=source?gh_actor_attached_sound_cancel_request(source,&c->sound):GH_VOICE_OK;
 if(status)return stop(c,source->frontier?source->frontier:0x2ce488,pc,GH_OBJSTEP_CALLEE);
 c->sound_source=c->sound_owner=NULL;
 c->cancelled=1;return GH_OBJSTEP_OK;
}
