#include "game_om_r202_dagger.h"
#include "game_om382.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
typedef struct {gh_effect_create_bindings bindings;unsigned allow,impact_allow,sound_allow,impact_calls,sound_calls,voice_handle;} r202_dagger_fx_probe;
static gh_object_step_status r202_dagger_fx(void *context,gh_effect_create_call *call,const gh_actor_model *model,uint32_t *pc)
{r202_dagger_fx_probe *p=context;const int impact=call->request.index==0x52;
 C(impact?gh_om_r202_dagger_impact_request(model,call):gh_om_r202_dagger_effect_request(model,call));
 gh_effect_create_call copied=*call;C(impact?!gh_om_r202_dagger_impact_request(model,&copied):!gh_om_r202_dagger_effect_request(model,&copied));
 if(impact){++p->impact_calls;call->configuration_positioned_position[0]^=1;C(!gh_om_r202_dagger_impact_request(model,call));call->configuration_positioned_position[0]^=1;
  call->request.mode=8;C(!gh_om_r202_dagger_impact_request(model,call));call->request.mode=-1;}
 gh_effect_create_bindings b=p->bindings;b.model=model;if(impact?!p->impact_allow:!p->allow)b.storage.emitters=NULL;
 gh_effect_status status=gh_game_effect_create_00306528(call,&b);*pc=call->frontier?call->frontier:status?0x306528:0;
 return status==GH_EFFECT_OK?GH_OBJSTEP_OK:status==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;}
static gh_actor_motion_status r202_dagger_fx_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{r202_dagger_fx_probe *p=context;unsigned slot;C(kind==8&&mode==2);gh_effect_status status=gh_game_effect_release_00306200(&p->bindings.storage,actor,kind,mode,pc,&slot);return status?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static gh_object_step_status r202_dagger_remove_sound(void *context,gh_actor_model *model,uint32_t *pc)
{(void)context;gh_voice_status status=gh_se_voice_detach_actor_002ce488(r202_next_voices,model);*pc=gh_se_voice_frontier(r202_next_voices);return status?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static gh_actor_motion_status r202_dagger_impact_sound(void *context,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r202_dagger_fx_probe *probe=context;++probe->sound_calls;C(gh_om_r202_dagger_sound_request(q->model,q));
 const gh_game_mt before=r202_next_bindings.entry.init->random;gh_motion_sound_request copy=*q;uint32_t denied=0;
 C(!gh_om_r202_dagger_sound_request(q->model,&copy));C(gh_actor_attached_sound_motion(&r202_next_adapter,&copy,&denied,pc)&&!denied&&!memcmp(&before,&r202_next_bindings.entry.init->random,sizeof(before)));
 if(!probe->sound_allow){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(r202_melee_control.listener_position_c0,listener,16);
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);
 fprintf(stderr,"DAGGER CORE101 request %u pc%X handle%u\n",status,*pc,*handle);if(status)return status;
 gh_voice_status update=gh_se_voice_update(r202_next_voices);fprintf(stderr,"DAGGER CORE101 update%u pc%X PCM%u\n",update,gh_se_voice_frontier(r202_next_voices),r202_pcm_count);C(!update);
 gh_game_mt expected=before;uint32_t draw=0;C(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&r202_next_bindings.entry.init->random,sizeof(expected)));
 gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,*handle,&info)&&!info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count);
 const r202_pcm_record *record=r202_pcm+info.native_voice-1;C(!record->loop_frames&&record->pitch==4096&&info.rate==14000&&record->frames==(r202_pcm_count==1?15449u:15622u)&&record->hash==(r202_pcm_count==1?UINT64_C(0x5802D19DD36A38E0):UINT64_C(0x071779A195247019)));
 fprintf(stderr,"DAGGER CORE101 truePCM frames%zu hash%016llX pitch%u rate%u selected%X\n",record->frames,(unsigned long long)record->hash,record->pitch,info.rate,info.program);
 probe->voice_handle=*handle;return GH_ACTOR_MOTION_OK;
}
static uint32_t r202_dagger_fx_clock(void *context){return ++*(uint32_t*)context;}
typedef struct {gh_om300_retire_bindings bindings;gh_om300_full_retirement state;unsigned calls;} r202_dagger_retirement;
static gh_object_step_status r202_dagger_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{r202_dagger_retirement *r=context;*pc=0;return gh_om_factory_object_view(r->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static gh_object_step_status r202_dagger_destroy(void *context,const gh_object_trans_request *q,const gh_boot_work *work,uint32_t *pc)
{r202_dagger_retirement *r=context;C(work==r->bindings.factory->bindings.work&&q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&q->original_entry==0x1c91b0&&q->original_vtable==0x42aa98);++r->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&r->state,&r->bindings,q->handle,&q->actor,q->original_entry);*pc=r->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
#ifdef GH_TEST_R202_DUAL_WARNING
#include "r202_dual_warning_fixture.inc"
#endif
static void verify_r202_dagger(gh_disc *disc,gh_enemy_actor *enemy,const gh_enemy_actor_bindings *b,
 const gh_room_state *room,const void *elf,size_t elf_size)
{
 C(!gh_effects_frame_globals_from_elf(&r202_melee_fx_globals,elf,elf_size));
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;uint32_t pc=0;
 gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,b->entry.work,&present)&&present);
 float target[4];memcpy(target,entry->object.view.alias_f0,16);target[2]+=9;memcpy(player.view.alias_f0,target,16);
 size_t file_size=0;uint8_t *file=load(disc,"om/om65.dat",&file_size);gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,b->entry.room_heap)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x365,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x365,file,file_size));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.room_heap));
 gh_om_initializer_bindings ib={.work=b->entry.work,.packet_heap=b->entry.packet_heap,.fog_rgb=b->entry.fog_rgb,.init=b->entry.init,
  .shapes=&b->shapes,.dynamic=&dynamic,.solids=b->solids,.player=&player.view,.elf=elf,.elf_bytes=elf_size};
 const gh_object_resource_bindings resources={0};
 const gh_om_factory_bindings fb={.pools=b->entry.pools,.work=b->entry.work,.room_state=room,.objects=objects,.room_objects=objects,
  .factory_serial=b->entry.factory_serial,.initializer=&ib,.resources=&resources};gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,3));
 /* Controlled source action entry, then real C1 samples produce both marks. */
 put(p+0x2f4,0x060c00);gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,word(entry->resource.bytes+0x1634),word(entry->resource.bytes+0x1638),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&bind));
 p[0x2f6]=7;r202_next_audio(b,elf,elf_size);const gh_actor_motion_bindings saved_bindings=motion->b;motion->b.sound=gh_actor_attached_sound_motion;motion->b.sound_context=&r202_next_adapter;
 gh_om_r202_dagger_call calls[2]={{0}};unsigned fired=0;
 gh_game_pl_camera camera={0};gh_game_camera *prior=b->entry.init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&b->entry.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));b->entry.init->active_camera=camera.identity;
 const gh_object_opacity_environment opacity={b->entry.init,&camera,&player.view,1};
 C(!gh_effect_create_bind_trail_pools(b->spawn_effect->storage.effects,b->entry.pools));
 gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame effects_frame={0};
 const gh_effects_frame_bindings update={.storage=b->spawn_effect->storage,.work=b->entry.work,.init=b->entry.init,.current_player=&player.view,.globals=&r202_melee_fx_globals,.profile=&profile,.clock=r202_dagger_fx_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=b->actors};
 for(unsigned tick=0;tick<32&&fired<2;tick++){
  if(!(fired==1&&(r202_opening_half(p+0x3ac)&2u))){int ended=0;C(!gh_actor_motion_step_00157c18(motion,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
   C(!gh_actor_model_update_hierarchy_00149eb8(&entry->initialize.model.model,GH_STATIC_BINARY32_REFERENCE));}
  unsigned index=fired;if(!(r202_opening_half(p+0x3ac)&(1u<<index)))continue;
  const unsigned part=index?16:10;gh_om_r202_dagger_call *call=calls+index;
  const gh_game_mt before=b->entry.init->random;const size_t objects_before=factory.count;
  for(unsigned bad=0;bad<5;bad++){
   gh_om_r202_dagger_call denied={0};const uint64_t generation=entry->resource.source.generation;const float time=motion->sequence_time;
   if(bad==0)entry->resource.source.generation++;if(bad==1)p[0x17c3]=1;if(bad==2)p[0x2f7]=1;if(bad==4)motion->sequence_time=0;
   C(gh_om_r202_escort_dagger_0026aa30(&denied,&factory,entry,&player.view,bad==3?9:part,NULL,NULL,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!denied.stage&&factory.count==objects_before&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
   entry->resource.source.generation=generation;p[0x17c3]=0;p[0x2f7]=0;motion->sequence_time=time;
  }
  gh_actor_motion_status status=gh_om_r202_escort_dagger_0026aa30(call,&factory,entry,&player.view,part,NULL,NULL,&pc);
  fprintf(stderr,"R202 dagger mark%u tick%u sample%g state%X e%u pc%X callstage%u objects%zu\n",part,tick,field(p+0x430),word(p+0x2f4),status,pc,call->stage,factory.count);
  C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&call->stage==3&&call->object&&factory.count==objects_before+1);
  gh_game_mt expected=before;uint32_t draw;for(unsigned n=0;n<3;n++)C(!gh_game_mt_next_0030f348(&expected,&draw));C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  const uint8_t serial=*b->entry.factory_serial;uint8_t saved[0x790];memcpy(saved,call->object->view.bytes,sizeof(saved));
  for(unsigned retry=0;retry<2;retry++)C(gh_om_r202_escort_dagger_0026aa30(call,&factory,entry,&player.view,part,NULL,NULL,&pc)==status&&pc==0x2cba48&&!memcmp(&expected,&b->entry.init->random,sizeof(expected))&&*b->entry.factory_serial==serial&&!memcmp(saved,call->object->view.bytes,sizeof(saved)));
  const uint64_t knife_generation=call->object->resource.source.generation;call->object->resource.source.generation++;
  C(gh_om_r202_escort_dagger_0026aa30(call,&factory,entry,&player.view,part,NULL,NULL,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x26b240&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  call->object->resource.source.generation=knife_generation;
  int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x205,&bank)&&bank==-1);
  C(!gh_om_r202_escort_dagger_0026aa30(call,&factory,entry,&player.view,part,gh_actor_attached_sound_motion,&r202_next_adapter,&pc)&&call->complete&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  gh_om_object *object=call->object;gh_om382_state *state=(gh_om382_state*)object->initialization;
  fprintf(stderr,"DAGGER registered%u res%X extent%zu/%zu bytes%zu init%u ready%u hits%p/%p dur%u state%X owner%u/%u xyz%u velocity%u\n",object->registered,object->resource.kind,object->resource.file_extent,file_size,object->view.size,state->common.stage,state->common.model.ready,(void*)state->hit[0].bytes,(void*)state->hit[1].bytes,word(object->view.bytes+0x668),word(object->view.bytes+0x2f4),word(object->view.bytes+0x670),entry->handle,memcmp(object->view.alias_f0,call->origin,12),memcmp(object->view.bytes+0x640,call->velocity,12));
  C(object->registered&&object->resource.kind==0x365&&object->resource.file_extent==file_size&&object->view.size==0x790&&state->common.stage==6&&state->common.model.ready&&state->hit[0].bytes&&state->hit[1].bytes&&word(object->view.bytes+0x668)==100&&word(object->view.bytes+0x2f4)==0x300&&word(object->view.bytes+0x670)==entry->handle&&!memcmp(object->view.alias_f0,call->origin,12)&&!memcmp(object->view.bytes+0x640,call->velocity,12));
  const float speed=sqrtf(call->velocity[0]*call->velocity[0]+call->velocity[1]*call->velocity[1]+call->velocity[2]*call->velocity[2]);C(fabsf(speed-.6f)<.000001f);
  const uint64_t queries_before=b->actors->ray.native_queries;
  r202_dagger_fx_probe probe={.bindings=*b->spawn_effect};
  gh_om_frame_runtime runtime={.init=b->entry.init,.canonical_rate=b->canonical_rate,.solids=b->solids,.scene_tables=b->actors,.context=&probe,.create_effect=r202_dagger_fx,.release_effect=r202_dagger_fx_release,.break_sound=r202_dagger_impact_sound,.remove_sound=r202_dagger_remove_sound};gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&opacity));
  const gh_object_move_request move={.handle=object->handle,.original_entry=0x1c9860,.actor=object->view};
  C(gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_CALLEE&&pc==0x306528&&!frame.complete);
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_CALLEE&&pc==0x306528&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  probe.allow=1;gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(moved)fprintf(stderr,"DAGGER firstMove status%u pc%X special%u setup%u effect%X\n",moved,pc,frame.special_phase,state->dagger_setup,state->dagger_effect[state->dagger_setup<2?state->dagger_setup:1].frontier);
  C(!moved&&frame.complete&&state->dagger_setup==2&&field(object->view.bytes+0x660)==89&&r202_opening_half(state->hit[0].bytes+0x46)==0x37&&word(state->hit[0].bytes+0x4c)==10);
  gh_game_mt effect_expected=expected;for(unsigned draw_index=0;draw_index<4;draw_index++)C(!gh_game_mt_next_0030f348(&effect_expected,&draw));C(!memcmp(&effect_expected,&b->entry.init->random,sizeof(effect_expected)));
  #ifdef GH_TEST_R202_DUAL_WARNING
  verify_r202_dual_warning(object,b,&player,&opacity,room,elf,elf_size);
  #endif
  C(gh_om_r202_dagger_give(b->entry.pools,b->entry.work,&object->view));
  gh_title_player_view alias=object->view;
  C(!gh_om_r202_dagger_give(b->entry.pools,b->entry.work,&alias));
  state->hit[0].bytes[0x4c]=11;
  C(!gh_om_r202_dagger_give(b->entry.pools,b->entry.work,&object->view));
  state->hit[0].bytes[0x4c]=10;
  const uint8_t *shape_record;gh_collision_pair_shape attack_shape;C(!gh_hitarea_node_at(&state->hit[0],0,&shape_record,&attack_shape)&&word(attack_shape.record+0x1f0)==0x3e99999a&&!memcmp(state->hit[0].bytes+0x10,object->view.bytes+0x640,12));
  unsigned born=0;for(unsigned slot_index=0;slot_index<256;slot_index++){gh_effect_emitter_view view={0};if(gh_effect_create_emitter_at(b->spawn_effect->storage.effects,slot_index,&view)||view.actor!=&object->view)continue;
   C(gh_effect_registered_object_emitter_is_bound(b->spawn_effect->storage.effects,&view));gh_effect_emitter_view copied=view;copied.serial++;C(!gh_effect_registered_object_emitter_is_bound(b->spawn_effect->storage.effects,&copied));
   object->resource.source.generation++;C(!gh_effect_registered_object_emitter_is_bound(b->spawn_effect->storage.effects,&view));object->resource.source.generation--;C(gh_effect_registered_object_emitter_is_bound(b->spawn_effect->storage.effects,&view));++born;}C(born==4);
  unsigned flight=1;gh_effect_status fx_status=gh_game_effects_frame_update_0030f228(&effects_frame,&update);
  if(fx_status)fprintf(stderr,"DAGGER first FX %u pc%X emitter%u esp%u\n",fx_status,effects_frame.frontier,effects_frame.emitter_index,effects_frame.esp_index);C(!fx_status);
  for(;flight<100;flight++){
   C(!gh_om_frame_next_call(&frame));moved=gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(moved)break;C(frame.complete);fx_status=gh_game_effects_frame_update_0030f228(&effects_frame,&update);
   if(fx_status)fprintf(stderr,"DAGGER FX tick%u %u pc%X emitter%u esp%u\n",flight,fx_status,effects_frame.frontier,effects_frame.emitter_index,effects_frame.esp_index);C(!fx_status);
  }
  fprintf(stderr,"DAGGER flight%u stopped%u pc%X phase%u setup%u impact%u xyz%g,%g,%g\n",flight,moved,pc,object->view.bytes[0x2f6],state->dagger_setup,state->dagger_impact_stage,field(object->view.alias_f0),field(object->view.alias_f0+4),field(object->view.alias_f0+8));
  C(moved==GH_OBJSTEP_CALLEE&&pc==0x306528&&flight==21&&state->dagger_impact_stage==1&&object->view.bytes[0x2f6]==2&&field(object->view.bytes+0x660)==69&&b->actors->ray.native_queries-queries_before==21
#ifdef GH_TEST_R202_DUAL_WARNING
    +r202_dual_queries
#endif
  );
  const gh_game_mt impact_before=b->entry.init->random;
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_CALLEE&&pc==0x306528&&!memcmp(&impact_before,&b->entry.init->random,sizeof(impact_before)));
  probe.impact_allow=1;moved=gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  fprintf(stderr,"DAGGER impact resume %u pc%X stage%u rows%u sound%u\n",moved,pc,state->dagger_impact_stage,state->landing_effect.row,probe.sound_calls);
  C(moved==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&state->dagger_impact_stage==2&&state->landing_effect.complete&&state->landing_effect.count==3);
  gh_game_mt impact_expected=impact_before;uint32_t impact_draw=0;C(!gh_game_mt_next_0030f348(&impact_expected,&impact_draw)&&!memcmp(&impact_expected,&b->entry.init->random,sizeof(impact_expected)));
  const gh_game_mt sound_before=b->entry.init->random;const unsigned impact_calls=probe.impact_calls;
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&probe.impact_calls==impact_calls&&!memcmp(&sound_before,&b->entry.init->random,sizeof(sound_before)));
  unsigned detached=0;for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(b->spawn_effect->storage.effects,slot,&v)||word(v.payload+0x18c)!=0x00520058)continue;
   C(!v.actor&&!v.selector&&!memcmp(v.payload+0x1c0,object->view.alias_f0,12)&&word(v.payload+0x110)==UINT32_MAX);++detached;}C(detached==3);
  probe.sound_allow=1;moved=gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  C(!moved&&frame.complete&&state->dagger_impact_stage==3&&object->view.bytes[0x2f6]==3&&r202_opening_half(object->view.bytes+0x568)==29&&probe.impact_calls==impact_calls);
  for(unsigned after=1;after<=29;after++){C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete);
   C(r202_opening_half(object->view.bytes+0x568)==29-after&&word(state->hit[0].bytes+0x4c)==0);
   C(!gh_game_effects_frame_update_0030f228(&effects_frame,&update)&&!gh_se_voice_update(r202_next_voices));}
  C(word(object->view.bytes+0x2f4)==1&&probe.impact_calls==impact_calls);
  C(!gh_om_frame_next_call(&frame));moved=gh_om_frame_move(&frame,&factory,&move,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);fprintf(stderr,"DAGGER remove status%u pc%X complete%u raw250%X 531%X phase%u\n",moved,pc,frame.complete,word(object->view.bytes+0x250),object->view.bytes[0x531],frame.phase);C(!moved&&frame.complete&&object->view.bytes[0x531]==0xff&&(word(object->view.bytes+0x250)&0x80000002u)==0x80000002u);
  gh_se_voice_info detached_voice={0};C(!gh_se_voice_query(r202_next_voices,probe.voice_handle,&detached_voice)&&!detached_voice.attached&&detached_voice.native_voice);
  for(unsigned after=0;after<80;after++)C(!gh_game_effects_frame_update_0030f228(&effects_frame,&update)&&!gh_se_voice_update(r202_next_voices));
  C(r202_pcm[detached_voice.native_voice-1].live);r202_pcm[detached_voice.native_voice-1].live=0;C(!gh_se_voice_update(r202_next_voices));
  fprintf(stderr,"PASS native OM365 wall impact52 detached%u CORE101 PCM%u timer30->29->0 remove\n",detached,r202_pcm_count);
  int refs=1;unsigned drain=0;
  for(;drain<20;drain++){C(!gh_effect_create_actor_has_live_refs(b->spawn_effect->storage.effects,&object->view,&refs));if(!refs)break;
   fx_status=gh_game_effects_frame_update_0030f228(&effects_frame,&update);if(fx_status)fprintf(stderr,"DAGGER drain %u pc%X\n",fx_status,effects_frame.frontier);C(!fx_status);}
  C(!refs&&drain<20);fprintf(stderr,"DAGGER true wall queries%llu born%u timer%g nativeMode2Drain%u\n",(unsigned long long)(b->actors->ray.native_queries-queries_before),born,field(object->view.bytes+0x660),drain);
  fprintf(stderr,"PASS R202 actual OM365 part%u model%u native3MT,NoSE1E branch,launchspeed%g and true trail/flight/wall52/CORE101/30-tick removal\n",part,state->common.model.part_count,speed);++fired;
 }
 C(fired==2);motion->b=saved_bindings;
 gh_collision_scroll_mutation scroll={0};const gh_om300_retire_bindings rb={.factory=&factory,.tables=b->actors,.scroll=&scroll,.solids=b->solids,.effects=b->spawn_effect->storage};
 for(unsigned i=0;i<factory.count;i++){gh_om_object *object=factory.objects+i;const uint32_t handle=object->handle;C((word(object->view.bytes+0x250)&0xe0000000u)==0x80000000u);
  r202_dagger_retirement retirement={.bindings=rb};gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,b->entry.init));
  trans.live_objects=(gh_object_move_bindings){.resolve=r202_dagger_resolve,.context=&retirement,.elf=elf,.elf_bytes=elf_size};trans.live_bound=1;
  const gh_object_trans_bindings t={.invoke=r202_dagger_destroy,.context=&retirement};C(!gh_game_object_step_bind_trans(&trans,&t));int erased=0;
  for(unsigned pass=0;pass<2;pass++)C(!gh_object_live_trans_one_0030f650(&trans,b->entry.pools,b->entry.work,handle,&erased,&pc)&&!erased&&!retirement.calls&&(word(object->view.bytes+0x250)&0xe0000000u)==(pass?0xe0000000u:0xc0000000u));
  gh_object_step_status status=gh_object_live_trans_one_0030f650(&trans,b->entry.pools,b->entry.work,handle,&erased,&pc);if(status)fprintf(stderr,"DAGGER manager destroy e%u pc%X stage%u\n",status,pc,retirement.state.stage);
  C(!status&&erased&&retirement.calls==1&&retirement.state.stage==5&&!object->registered);void *lookup=NULL;C(gh_room_object_lookup(b->entry.pools,handle,GH_ROOM_OBJECT_OM,&factory,&lookup)==GH_POOL_BOUNDS);}
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc));
 gh_game_objects_destroy(objects);free(file);b->entry.init->active_camera=prior;C(!gh_game_title_player_release(&player));r202_melee_next_audio_close();
}
