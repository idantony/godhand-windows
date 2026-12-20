#include "game_om3bb.h"
#include "game_om_frame.h"
#include "r204_3bb_voice_transport.inc"
static uint32_t r204_3bb_elf_word(const uint8_t *e,size_t n,uint32_t va)
{
 C(n>=52);const uint32_t ph=w(e+28),count=e[44]|(unsigned)e[45]<<8,step=e[42]|(unsigned)e[43]<<8;
 for(unsigned i=0;i<count;i++){
  const size_t at=ph+(size_t)i*step;C(at<=n&&n-at>=32);const uint8_t *p=e+at;
  if(w(p)==1&&va>=w(p+8)&&(uint64_t)va+4<=(uint64_t)w(p+8)+w(p+16)){
   const size_t off=w(p+4)+(size_t)(va-w(p+8));C(off<=n&&n-off>=4);return w(e+off);
  }
 }
 C(0);return 0;
}
typedef struct {gh_effect_create_bindings effects;gh_effect_release_bindings release;
 unsigned releases,creates,sounds;gh_actor_attached_sound *real_sound;uint32_t handles[2];} r204_3bb_fire_probe;
static gh_actor_motion_status r204_3bb_release(void *raw,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;unsigned slot=0;++s->releases;
 return gh_game_effect_release_00306200(&s->release,actor,kind,mode,pc,&slot)?
   GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static gh_object_step_status r204_3bb_create(void *raw,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;C(s->effects.model==model);++s->creates;
 gh_effect_status status=gh_game_effect_create_00306528(call,&s->effects);*pc=call->frontier;
 return status?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;
}
static gh_actor_motion_status r204_3bb_unavailable_voice(void *raw,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;++s->sounds;
 C(request->bank==2&&(request->program==0x15||request->program==0x16)&&request->model==s->effects.model&&
   request->actor->bytes==s->effects.model->root.bytes);
 if(s->real_sound){
  gh_actor_motion_status status=gh_actor_attached_sound_motion(s->real_sound,request,handle,pc);
  if(!status)s->handles[request->program==0x16]=*handle;
  return status;
 }
 *handle=0;*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static gh_object_step_status r204_3bb_voice_stop(void *raw,uint32_t handle,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;C(s->real_sound);*pc=0;
 gh_voice_status status=gh_se_voice_stop_actor_002cbba0(s->real_sound->b.voices,handle);
 if(status)*pc=gh_se_voice_frontier(s->real_sound->b.voices);
 return status?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;
}
static void test_r204_runtime_3bb_v2(context *shared,gh_player_factory_bindings fb,
 const gh_room_death_bindings *services,const gh_om_factory_bindings *source)
{
 C(r204_3bb_elf_word(shared->elf,shared->elf_size,0x3121b8)==(0x0c000000u|(0x3164d0u>>2))&&
   r204_3bb_elf_word(shared->elf,shared->elf_size,0x31651c)==(0x0c000000u|(0x1b8108u>>2)));
 size_t rn,on;uint8_t *room=load(fb.disc,"st2/r204.dat",&rn),*om=load(fb.disc,"om/ombb.dat",&on);
 gh_bundle bundle;gh_room_pools pools={0};
 C(!gh_bundle_open(room,rn,&bundle)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,shared->heap));
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x3bb,om,on,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x3bb,om,on));
 C(!gh_game_enemy_reset_00290230(services->hitarea));
 gh_boot_work work={.room=0x204};uint8_t serial=0;
 gh_om_initializer_bindings ib=*source->initializer;ib.work=&work;ib.elf=shared->elf;ib.elf_bytes=shared->elf_size;ib.save=fb.save;
 gh_om_factory_bindings ob=*source;ob.work=&work;ob.pools=&pools;ob.room_objects=objects;
 ob.factory_serial=&serial;ob.initializer=&ib;
 gh_om_factory factory={0};gh_om_runtime_create create={0};gh_om_object *object=NULL;
 C(!gh_om_factory_bind(&factory,&ob,1));work.room=0x200;
 C(gh_om_factory_create_0030fa98(&factory,&create,0x3bb,0xffff,&object)==GH_PLACE_UNSUPPORTED&&
   !object&&!create.bound&&!factory.count&&!serial);work.room=0x204;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x3bb,0xffff,&object)&&object&&
   create.complete&&object->view.size==0x610&&object->view.original_vtable214==0x428b58&&
   object->registered&&object->stage==4&&serial==1&&!object->initialization);
 gh_om_object copy=*object;
 C(gh_om_factory_initialize_runtime_3bb(&factory,&copy)==GH_PLACE_ARGUMENT&&!copy.initialization);
 C(!gh_om_factory_initialize_runtime_3bb(&factory,object)&&object->initialization->stage==5&&
   object->initialization->model.ready&&!object->initialization->catapult_attack_created&&
   !object->initialization->hitarea_created&&services->hitarea->enemy_rate_receivers[0]==&object->view&&
   !services->hitarea->enemy_rate_receivers[1]);
 C(!gh_om_factory_initialize_runtime_3bb(&factory,object)&&!services->hitarea->enemy_rate_receivers[1]);
 uint8_t *raw=object->view.bytes;const uint32_t pos[]={0xc115eb85,0xc094cccd,0xc1eb0a3d};
 memcpy(raw+0x490,pos,12);memcpy(object->view.alias_f0,pos,12);
 gh_object_move_request q={.handle=object->handle,.actor=object->view,.original_entry=0x1b8228};
 gh_om_frame_state frame={0};uint32_t pc=0;const float rate=1;
 gh_om_frame_runtime runtime={.init=services->hitarea,.canonical_rate=&rate,.solids=services->player.solids};
 C(!gh_om_frame_bind_runtime(&frame,&runtime)&&
   !gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&
   !pc&&raw[0x2f6]==1&&(raw[0x434]&8)&&!memcmp(object->view.alias_f0,pos,12)&&
   ((gh_om3bb_state *)object->initialization)->motion.complete);
 C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete);
 size_t cn;uint8_t *core=load(fb.disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(core&&esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 r204_3bb_fire_probe probe={.effects={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060},.model=&object->initialization->model,.work=&work,
   .random=&services->hitarea->random},.release={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects}};
 gh_om_frame_runtime control={.init=services->hitarea,.context=&probe,.release_effect=r204_3bb_release,
   .create_effect=r204_3bb_create,.break_sound=r204_3bb_unavailable_voice,.stop_sound=r204_3bb_voice_stop};
 gh_om3bb_fire_call fire={0};unsigned bomb=999;
 C(!gh_om3bb_ck_bomb_001b8718(&factory,object,&bomb)&&!bomb);
 gh_om_object borrowed=*object;
 C(gh_om3bb_set_fire_001b8480(&fire,&factory,&borrowed,&control,&pc)==GH_OBJSTEP_ARGUMENT&&
   !fire.bound&&!probe.releases&&!probe.creates&&!probe.sounds);
 const gh_game_mt before=services->hitarea->random;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om3bb_set_fire_001b8480(&fire,&factory,object,&control,&pc)==GH_OBJSTEP_CALLEE&&
    pc==0x2cbf78&&fire.stage==4&&!fire.complete&&fire.effect.complete&&fire.effect.count==6&&
    probe.releases==1&&probe.creates==1&&probe.sounds==retry+1&&!raw[0x600]&&!w(raw+0x608));
 }
 gh_effect_emitter_view proof;C(!gh_effect_create_emitter_at(effects,0,&proof));
 const uint64_t generation=object->resource.source.generation;
 for(unsigned bad=0;bad<5;bad++){
  gh_effect_emitter_view malformed=proof;
  if(bad==0)++malformed.serial;
  if(bad==1)malformed.actor=&borrowed.view;
  if(bad==2)object->registered=0;
  if(bad==3)++object->resource.source.generation;
  if(bad==4)object->resource.kind=0x3bd;
  C(!gh_effect_registered_object_emitter_is_bound(effects,&malformed));
  object->registered=1;if(bad==3)object->resource.source.generation=generation;object->resource.kind=0x3bb;
 }
 C(!gh_effect_create_bind_trail_pools(effects,&pools));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
 C(!gh_effects_frame_globals_from_elf(&globals,shared->elf,shared->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,shared->elf,shared->elf_size,&pc));
 const gh_esp_create_bindings children={.storage=probe.effects.storage,.random=&services->hitarea->random,
   .work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
 for(unsigned i=0;i<6;i++){
  gh_effect_emitter_view source_view;gh_effect_esp_view particle;gh_esp_create_call child={0};
  C(!gh_effect_create_emitter_at(effects,i,&source_view)&&
    gh_effect_registered_object_emitter_is_bound(effects,&source_view));
  C(!gh_esp_create_begin_00300e30(&child,i,source_view.serial)&&
    !gh_game_esp_create_00300e30(&child,&children)&&child.complete&&child.allocated&&
    !gh_effect_create_esp_at(effects,child.slot,&particle)&&
    gh_effect_registered_object_esp_is_bound(effects,&particle)&&particle.type==(i==4?9:0));
 }
 uint32_t stop=0;
 C(!r204_3bb_release(&probe,&object->view,0,2,&stop)&&!stop&&
   !memcmp(&before,&services->hitarea->random,sizeof(before)));
 for(unsigned i=0;i<6;i++){
  gh_effect_emitter_view source_view;C(!gh_effect_create_emitter_at(effects,i,&source_view)&&
    (w(source_view.payload+0x114)&0x40000000u));
 }
#ifdef GH_TEST_R204_PCM_TRANSPORT
 gh_audio_registry *registry=NULL;gh_sound_control sound_control={0};gh_sound_scene scene={0};
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,fb.disc)&&
   !gh_sound_control_from_startup(&sound_control,fb.disc,registry)&&!gh_sound_scene_from_startup(&scene,&sound_control,registry));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,fb.disc);gh_task_record32 records[4]={0};
 gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads *threads=NULL;
 C(!gh_task_threads_create(&manager,&threads));
 r204_audio_loader loader={&scene,&bundle,&work,&dvd,shared->heap,threads,0};int32_t slot=-1;
 C(!gh_task_threads_start(threads,2,r204_load_scene,&loader,0,&slot));
 for(unsigned i=0;!loader.done&&i<16;i++)C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
 C(loader.done&&scene.ready);
 gh_se_mix mix;gh_se_voice_engine *voices=NULL;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&r204_audio_identity,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,fb.disc));
 gh_actor_attached_sound sound={0};const gh_actor_attached_sound_bindings sound_bindings={voices,&sound_control,&scene,&work,&services->hitarea->random};
 C(!gh_actor_attached_sound_bind(&sound,&sound_bindings));
 gh_game_scene_tables voice_tables={0};C(!gh_scene_actors_0012e670(&voice_tables,&bundle)&&
   !gh_actor_attached_sound_bind_scene_tables(&sound,&voice_tables));
 probe.real_sound=&sound;
 /* A raw direct request with matching actor/action has no original control receipt. */
 gh_motion_sound_request fabricated=fire.sound;uint32_t refused=0;
 C(gh_actor_attached_sound_motion(&sound,&fabricated,&refused,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(voices));
 C(!gh_om3bb_set_fire_001b8480(&fire,&factory,object,&control,&pc)&&fire.complete&&
   raw[0x600]==1&&w(raw+0x608)==probe.handles[0]&&probe.handles[0]&&probe.creates==1&&
   !gh_om3bb_ck_bomb_001b8718(&factory,object,&bomb)&&!bomb);
 gh_se_voice_info info;C(!gh_se_voice_query(voices,probe.handles[0],&info)&&info.pending&&info.bank==2&&info.program==0x15);
 const uint64_t resource_generation=object->resource.source.generation;++object->resource.source.generation;
 C(gh_se_voice_update(voices)!=GH_VOICE_OK&&!r204_pcm_count);
 object->resource.source.generation=resource_generation;
 C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_om3bb_state *moving=(gh_om3bb_state *)object->initialization;
 const uint32_t counter_before=w(raw+0x430);
 for(unsigned bad=0;bad<3;bad++){
  if(bad==0)object->registered=0;
  if(bad==1)++object->resource.source.generation;
  if(bad==2)++moving->clip.offset;
  C(gh_actor_motion_sample_00158328(&moving->motion,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
    pc==0x158328&&w(raw+0x430)==counter_before);
  object->registered=1;object->resource.source.generation=resource_generation;if(bad==2)--moving->clip.offset;
 }
 /* Actual original Move changes substate2->3 after the native request queued. */
 for(unsigned tick=0;!bomb&&tick<((gh_om3bb_state *)object->initialization)->motion.motion.frames+2u;tick++){
  C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !gh_om3bb_ck_bomb_001b8718(&factory,object,&bomb));
 }
 C(bomb&&raw[0x2f6]==3&&!gh_se_voice_update(voices)&&r204_pcm_count==1&&
   r204_pcm[0].hash&&r204_pcm[0].loop_frames&&!gh_se_voice_query(voices,probe.handles[0],&info)&&
   !info.pending&&info.native_voice&&info.sample_slot==3&&info.rate==18000);
 gh_om3bb_fire_call clear={0};gh_sound_span clear_descriptor,clear_tail;
 C(!gh_audio_sample_at(registry,2,4,&clear_descriptor,&clear_tail)&&clear_descriptor.size==16);
 const uint32_t clear_rate=w(clear_descriptor.data+4);memcpy((uint8_t *)clear_descriptor.data+4,&(uint32_t){18001},4);
 const unsigned clear_creates=probe.creates;
 C(gh_om3bb_clear_fire_001b8518(&clear,&factory,object,&control,&pc)==GH_OBJSTEP_CALLEE&&
   pc==0x35fc&&clear.stage==4&&!clear.complete&&!w(raw+0x608)&&probe.creates==clear_creates+1&&
   gh_se_voice_attached_reservations(voices)==1&&r204_pcm_count==1);
 memcpy((uint8_t *)clear_descriptor.data+4,&clear_rate,4);
 C(!gh_om3bb_clear_fire_001b8518(&clear,&factory,object,&control,&pc)&&clear.complete&&probe.creates==clear_creates+1&&
   !raw[0x600]&&!w(raw+0x608)&&raw[0x2f6]==4&&raw[0x601]&&probe.handles[1]&&
   !gh_se_voice_update(voices)&&r204_pcm_count==2&&r204_pcm[1].hash&&!r204_pcm[1].loop_frames);
 C(!gh_se_voice_query(voices,probe.handles[1],&info)&&info.bank==2&&info.program==0x16&&info.sample_slot==4&&info.rate==16000);
 C(!gh_actor_attached_sound_abort(&sound)&&!object->initialization->model.sound_borrowers&&
   !gh_scene_actors_reset_0012e800(&voice_tables)&&!gh_task_threads_destroy(threads));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);probe.real_sound=NULL;
 C(!r204_3bb_release(&probe,&object->view,0,2,&stop)&&!stop);
 puts("PASS genuine3BB setFire/clearFire/ckBomb, native fire-loop18000+clear16000 PCM hash transport, one queued voice each, producer/epoch refusal and pending action-change retry; no audio device");
#else
 gh_om3bb_fire_call clear={0};
 const unsigned released=probe.releases,created=probe.creates,spoken=probe.sounds;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om3bb_clear_fire_001b8518(&clear,&factory,object,&control,&pc)==GH_OBJSTEP_CALLEE&&
    pc==0x2cbf78&&clear.stage==4&&!clear.complete&&clear.effect.complete&&clear.effect.count==2&&
    probe.releases==released+1&&probe.creates==created+1&&probe.sounds==spoken+retry+1&&!w(raw+0x608));
 }
 C(!r204_3bb_release(&probe,&object->view,0,2,&stop)&&!stop&&
   !memcmp(&before,&services->hitarea->random,sizeof(before)));
#endif
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);free(core);
 C(!gh_om_factory_release(&factory)&&!services->hitarea->enemy_rate_receivers[0]&&
   !services->hitarea->enemy_rate_receivers[1]&&!gh_game_room_pools_release(&pools));
 gh_game_objects_destroy(objects);free(om);free(room);
 puts("PASS verified factory3121B8->3164D0 real3BB610/428B58 Init1B81A8, original rate registration/SparkD, MOT400 firstMove1B8228 and factory abort");
}
