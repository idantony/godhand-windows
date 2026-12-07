/* Real E2 factory/model/resource fixture; the original sound provider remains
 * strict. No successful fake award or bank substitution is used. */
#include "game_om_item_benefit.h"
#include "audio_startup.h"
#include <windows.h>
static void e2_put(void *p,uint32_t value){memcpy(p,&value,4);}
static void e2_float(void *p,float value){memcpy(p,&value,4);}
static void e2_voice_update(gh_se_voice_engine *voices,const char *phase)
{
 const gh_voice_status status=gh_se_voice_update(voices);
 if(status)fprintf(stderr,"E2_NATIVE_VOICE_STOP phase%s status%u pc%08X\n",phase,status,gh_se_voice_frontier(voices));
 C(!status);
}
typedef struct {gh_sound_scene *scene;gh_bundle *room;gh_boot_work *work;
 gh_dvd_jobs *dvd;gh_heap *heap;gh_task_threads *threads;int done;} e2_audio_load;
static void e2_load_audio(void *opaque,int32_t unused)
{
 (void)unused;e2_audio_load *load=opaque;
 C(!gh_sound_scene_initialize_002cabe8(load->scene,load->room,load->work,load->dvd,load->heap,load->threads));
 load->done=1;
}
static void check_e2_heat_benefit(gh_disc *disc,gh_om_factory *factory,gh_om_object *object,
 gh_game_scene_tables *tables)
{
 const gh_om_initializer_bindings *initializer=factory->bindings.initializer;
 gh_game_init_state *init=initializer->init;gh_boot_work *work=initializer->work;
 uint8_t *save=initializer->save.bytes;
 uint8_t saved_heat[sizeof(init->heat)],saved_save[GH_CORE_SAVE_BYTES];
 memcpy(saved_heat,init->heat,sizeof(saved_heat));memcpy(saved_save,save,sizeof(saved_save));
 const gh_game_mt saved_mt=init->random;
 const uint32_t saved_work594=w((const uint8_t *)work+0x594),saved_work59c=w((const uint8_t *)work+0x59c);
 e2_put((uint8_t *)work+0x594,0);e2_put((uint8_t *)work+0x59c,0);
 size_t bytes;uint8_t *pl=load(disc,"pl/pl00.dat",&bytes);gh_bundle bundle;gh_bundle_entry md,texture;
 C(!gh_bundle_open(pl,bytes,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 _Alignas(16) uint8_t player_raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_game_title_player player={.ready=1};C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player.view));
 e2_put(player_raw+0x2fc,0x01000000);e2_put(player_raw+0x4f0,0x200);
 gh_actor_model model={0};int original=0;
 C(!gh_actor_model_bind_packet_inputs(&model,initializer->packet_heap,initializer->fog_rgb));
 const gh_actor_model_status made=gh_actor_model_initialize_00149738(&model,&player.view,work,
   factory->bindings.pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original);
 if(made)fprintf(stderr,"E2 player model status%u pc%08X stage%u\n",made,model.frontier,model.stage);
 C(!made&&original&&model.ready&&model.native_identity==&model);
 const gh_om_item_heat_benefit_bindings bindings={.factory=factory,.init=init,.work=work,
   .save=initializer->save,.player=&player,.player_model=&model};
 const gh_om_object *owned=NULL;C(gh_om_item_heat_benefit_owner(factory,&object->view,&owned)&&owned==object);
 C(gh_om_runtime_pickup_supported(work->room,0x3e2));
 for(unsigned full=0;full<2;++full)for(unsigned devil=0;devil<2;++devil){
  memcpy(save,saved_save,sizeof(saved_save));save[0x1f]=2;e2_put(save+0x20,50);e2_put(save+0x24,0);
  if(full)save[0x10]=1;else save[0x10]=save[0x11]=0;
  memset(init->heat,0,sizeof(init->heat));e2_float(init->heat,240);e2_float(init->heat+4,full?240:60);
  e2_float(init->heat+8,full?240:60);e2_float(init->heat+12,120);init->heat[0x10]=1;
  e2_put(player_raw+0x15f4,devil?0x1000:0);e2_put(player_raw+0x4f0,0x200);
  gh_game_mt before=init->random;
  gh_game_init_state *expected=malloc(sizeof(*expected));C(expected);*expected=*init;
  uint8_t expected_player[GH_TITLE_PLAYER_BYTES];memcpy(expected_player,player_raw,sizeof(expected_player));
  gh_title_player_view expected_view=player.view;expected_view.bytes=expected_player;
  uint32_t pc=0;C(!gh_game_heat_gain_parameters_002a9978(expected,work,initializer->save,1,120,&expected_view,&pc));
  uint8_t expected_save[GH_CORE_SAVE_BYTES];memcpy(expected_save,save,sizeof(expected_save));
  if(full){e2_put(expected_save+0x20,2050);e2_put(expected_save+0x24,1);e2_put(expected_save+0x28,2000);}
  gh_om_item_heat_benefit call={0};
  C(gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
    pc==0x2cba48&&call.stage==3&&call.bound&&!call.complete&&call.full==full&&
    call.sound.bank==(devil?2:0)&&call.sound.program==(devil?0xc8:0xde)&&
    call.sound.model==&model&&call.sound.actor==&player.view&&!call.sound.argument7&&!call.sound.argument8);
  C(!memcmp(init->heat,expected->heat,sizeof(init->heat))&&!memcmp(player_raw,expected_player,sizeof(player_raw))&&
    !memcmp(save,expected_save,sizeof(expected_save))&&!memcmp(&init->random,&before,sizeof(before)));
  /* The original12C530 result is captured once, even if the player's mode
   * changes while its exact sound request is suspended. */
  e2_put(player_raw+0x15f4,devil?0:0x1000);memcpy(expected_player,player_raw,sizeof(expected_player));
  for(unsigned retry=0;retry<3;++retry)C(gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
    pc==0x2cba48&&call.sound.bank==(devil?2:0)&&call.sound.program==(devil?0xc8:0xde)&&
    !memcmp(init->heat,expected->heat,sizeof(init->heat))&&!memcmp(player_raw,expected_player,sizeof(player_raw))&&
    !memcmp(save,expected_save,sizeof(expected_save))&&!memcmp(&init->random,&before,sizeof(before)));
  C(!gh_om_item_heat_benefit_abort(&call,&pc)&&!gh_om_item_heat_benefit_abort(&call,&pc));
  C(gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1c1370);
  free(expected);
 }
 /* Gold commits before Heat; a missing/invalid later Heat dependency must
  * neither grant it twice nor skip original full-gain/event writes. */
 memcpy(save,saved_save,sizeof(saved_save));save[0x10]=save[0x11]=0;save[0x1f]=2;
 e2_put(save+0x20,50);e2_put(save+0x24,0);memset(init->heat,0,sizeof(init->heat));
 e2_float(init->heat,240);e2_float(init->heat+4,240);e2_put(init->heat+8,0x7fc00000);
 e2_put(player_raw+0x15f4,0);e2_put(player_raw+0x4f0,0x200);
 gh_om_item_heat_benefit heat_pause={0};uint32_t pc=0;
 C(gh_om_item_heat_benefit_001c1370(&heat_pause,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2a9978&&heat_pause.stage==2&&w(save+0x20)==1050&&w(save+0x24)==1&&w(player_raw+0x4f0)==0x200);
 e2_float(init->heat+8,240);
 C(gh_om_item_heat_benefit_001c1370(&heat_pause,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2cba48&&heat_pause.stage==3&&w(save+0x20)==1050&&w(save+0x24)==1&&w(player_raw+0x4f0)==0x01000200);
 C(!gh_om_item_heat_benefit_abort(&heat_pause,&pc));
 /* Actual1FA750 wraps32 before signed saturation; a full16-entry award
  * ledger stays full, and the original premium/maximum-money flags apply. */
 for(unsigned edge=0;edge<3;++edge){
  memcpy(save,saved_save,sizeof(saved_save));save[0x10]=save[0x11]=0;save[0x1f]=2;
  e2_put((uint8_t *)work+0x59c,edge==1?0x40000:0);e2_put((uint8_t *)work+0x594,edge==2?0x2000000:0);
  e2_put(save+0x20,edge==0?0x7fffffffu:edge==1?999500u:0xffffffffu);
  e2_put(save+0x24,edge==0?16u:edge==1?15u:0u);e2_put(save+0x28,0xdeadbeef);
  memset(init->heat,0,sizeof(init->heat));e2_float(init->heat,240);e2_float(init->heat+4,240);e2_put(init->heat+8,0x7fc00000);
  gh_om_item_heat_benefit gold={0};
  C(gh_om_item_heat_benefit_001c1370(&gold,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2a9978&&gold.stage==2);
  C(w(save+0x20)==(edge?999999u:0u)&&w(save+0x24)==(edge==2?1u:16u)&&
    w(save+0x28)==(edge==2?1000u:0xdeadbeefu));
  if(edge==1)C(w(save+0x28+15*4)==2000);
  C(!gh_om_item_heat_benefit_abort(&gold,&pc));
 }
 e2_put((uint8_t *)work+0x594,0);e2_put((uint8_t *)work+0x59c,0);
 /* Original assets and shared native sound provider. A later provider pause
  * must not repeat the gold/Heat prefix;2:C8 keeps the actual NULL return. */
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native=0;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 gh_sound_control control={0};gh_sound_scene scene={0};
 C(!gh_sound_control_from_startup(&control,disc,registry)&&!gh_sound_scene_from_startup(&scene,&control,registry));
 size_t sound_room_bytes;uint8_t *sound_room_data=load(disc,"st1/r102.dat",&sound_room_bytes);gh_bundle sound_room;
 C(!gh_bundle_open(sound_room_data,sound_room_bytes,&sound_room));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads=NULL;C(!gh_task_threads_create(&manager,&threads));
 const uint32_t work5e4=w((const uint8_t *)work+0x5e4);
 e2_audio_load loading={&scene,&sound_room,work,&dvd,initializer->packet_heap,threads,0};int32_t slot;
 C(!gh_task_threads_start(threads,2,e2_load_audio,&loading,0,&slot));
 for(unsigned i=0;!loading.done&&i<16;++i)C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
 C(loading.done&&scene.ready&&gh_audio_token_complete(registry,scene.bank2)&&scene.ratios60[1]==0x3f800000);
 uint8_t devil_descriptor[48];const gh_audio_status devil_lookup=gh_audio_get_program(registry,2,0xc8,0,devil_descriptor);
 C(devil_lookup==GH_AUDIO_BOUNDS);
 gh_se_mix mix;gh_se_voice_engine *voices=NULL;
 C(!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,output,&mix,&voices));
 for(unsigned devil=0;devil<2;++devil){
  memcpy(save,saved_save,sizeof(saved_save));save[0x1f]=2;
  memset(init->heat,0,sizeof(init->heat));e2_float(init->heat,240);e2_float(init->heat+4,60);e2_float(init->heat+8,60);
  e2_put(player_raw+0x15f4,devil?0x1000:0);e2_put(player_raw+0x4f0,0x200);
  gh_om_item_heat_benefit call={0};
  C(gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48);
  uint8_t committed_heat[sizeof(init->heat)],committed_save[GH_CORE_SAVE_BYTES];
  memcpy(committed_heat,init->heat,sizeof(committed_heat));memcpy(committed_save,save,sizeof(committed_save));
  const gh_actor_attached_sound_bindings audio={voices,&control,&scene,work,&init->random};
  gh_actor_attached_sound source={0};
  C(!gh_actor_attached_sound_bind(&source,&audio)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
  call.sound_source=&source;const uint32_t gain=control.gain_bits[0];if(!devil)control.gain_bits[0]=0;
  const gh_object_step_status status=gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc);
  fprintf(stderr,"E2_BENEFIT_SOUND original1C1370 bank%u program%X status%u pc%08X stage%u reservations%u playerBorrow%u\n",
    (unsigned)call.sound.bank,(unsigned)call.sound.program,status,pc,call.stage,
    gh_se_voice_attached_reservations(voices),model.sound_borrowers);
  if(!devil)C(status==GH_OBJSTEP_UNSUPPORTED&&!call.complete&&call.stage==3&&pc==0x375630);
  else C(!status&&!pc&&call.complete&&call.stage==4&&!call.sound_handle&&!model.sound_borrowers&&!gh_se_voice_attached_reservations(voices));
  const uint32_t stopped=pc;const gh_game_mt pending_mt=init->random;
  C(gh_om_item_heat_benefit_001c1370(&call,&bindings,&object->view,&pc)==status&&pc==stopped&&
    !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save))&&
    !memcmp(&pending_mt,&init->random,sizeof(pending_mt)));
  gh_motion_sound_request unrelated=call.sound;
  if(!devil){
   uint32_t handle=0;
   C(gh_actor_attached_sound_motion(&source,&unrelated,&handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
     !handle&&model.sound_borrowers==2&&gh_se_voice_attached_reservations(voices)==2);
  }
  C(!gh_om_item_heat_benefit_abort(&call,&pc)&&
    model.sound_borrowers==(!devil?1u:0u)&&gh_se_voice_attached_reservations(voices)==(!devil?1u:0u));
  C(source.bound&&!gh_actor_attached_sound_cancel_request(&source,&unrelated)&&
    !model.sound_borrowers&&!gh_se_voice_attached_reservations(voices));
  control.gain_bits[0]=gain;
  if(!devil){
   /* Independent original invocation: a corrupt real sample still stops at
    *35FC. Repairing it resumes the same reservation with no second payout. */
   memcpy(save,saved_save,sizeof(saved_save));save[0x10]=save[0x11]=0;save[0x1f]=2;
   e2_put(save+0x20,50);e2_put(save+0x24,0);e2_float(init->heat+4,240);e2_float(init->heat+8,240);
   gh_om_item_heat_benefit completed={0};completed.sound_source=&source;
   gh_sound_span descriptor,tail;C(!gh_audio_sample_at(registry,3,20,&descriptor,&tail)&&descriptor.size==16);
   uint8_t sample[16];memcpy(sample,descriptor.data,sizeof(sample));e2_put((uint8_t *)descriptor.data,w(sample)+16);
   C(gh_om_item_heat_benefit_001c1370(&completed,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
     pc==0x35fc&&completed.stage==3&&w(save+0x20)==1050&&w(save+0x24)==1);
   memcpy((uint8_t *)descriptor.data,sample,sizeof(sample));const gh_game_mt selected_mt=init->random;
   C(!gh_om_item_heat_benefit_001c1370(&completed,&bindings,&object->view,&pc)&&completed.complete&&completed.sound_handle&&
     w(save+0x20)==1050&&w(save+0x24)==1&&!memcmp(&selected_mt,&init->random,sizeof(selected_mt)));
   const uint32_t handle=completed.sound_handle;const int16_t *pcm=NULL;size_t frames=0;
   C(!gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&frames);
   size_t nonzero=0;for(size_t i=0;i<frames;++i)nonzero+=pcm[i]!=0;C(nonzero);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.bank==3&&info.program==0x16&&info.rate==11025);
   /* Cancelling the completed invocation must not cancel its playing voice
    * or require the collected item's frame storage to remain alive. */
   C(!gh_om_item_heat_benefit_abort(&completed,&pc)&&!gh_se_voice_query(voices,handle,&info)&&model.sound_borrowers==1);
   e2_voice_update(voices,"submit");C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending);
   const ULONGLONG until=GetTickCount64()+3000;uint64_t progress=0;
   while(GetTickCount64()<until){
    e2_voice_update(voices,"progress");if(gh_se_voice_query(voices,handle,&info)==GH_VOICE_BOUNDS)break;
    int active=0;uint64_t played=0;C(!gh_audio_output_active(output,info.native_voice,&active,&played));
    if(played>progress)progress=played;Sleep(5);
   }
   C(progress&&gh_se_voice_query(voices,handle,&info)==GH_VOICE_BOUNDS&&!model.sound_borrowers);
   fprintf(stderr,"E2_BENEFIT_NATIVE_DE decoded%zu nonzero%zu played%llu EOS1 gain0 independent_completed_voice1\n",
     frames,nonzero,(unsigned long long)progress);
  }
  C(!gh_actor_attached_sound_abort(&source));
 }
 gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 C(!gh_task_threads_destroy(threads));free(sound_room_data);e2_put((uint8_t *)work+0x5e4,work5e4);
 /* Genuine same-address valid A-to-B replacement after admission. The
  * current object may validate B; the old pending benefit still retains A. */
 memset(init->heat,0,sizeof(init->heat));e2_float(init->heat,240);e2_float(init->heat+4,60);e2_float(init->heat+8,60);
 save[0x1f]=2;e2_put(player_raw+0x15f4,0);
 gh_om_item_heat_benefit stale={0};
 C(gh_om_item_heat_benefit_001c1370(&stale,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48);
 const gh_object_view admitted=object->resource;int added=0;gh_object_view replacement;
 C(!gh_game_objects_add_pinned_001fece0(object->resource_manager,0x3e2,admitted.bytes,admitted.size,&added)&&added&&
   !gh_game_objects_set_file_extent(object->resource_manager,0x3e2,admitted.bytes,admitted.file_extent)&&
   !gh_game_objects_find(object->resource_manager,0x3e2,&replacement)&&replacement.bytes==admitted.bytes&&
   replacement.file_extent==admitted.file_extent&&replacement.source.generation!=admitted.source.generation&&
   !gh_game_objects_validate_source(object->resource_manager,&replacement.source,replacement.bytes,replacement.file_extent)&&
   gh_game_objects_validate_source(object->resource_manager,&admitted.source,admitted.bytes,admitted.file_extent));
 object->resource.source=replacement.source;C(gh_om_item_heat_benefit_owner(factory,&object->view,&owned));
 uint8_t committed_heat[sizeof(init->heat)],committed_save[GH_CORE_SAVE_BYTES];
 memcpy(committed_heat,init->heat,sizeof(committed_heat));memcpy(committed_save,save,sizeof(committed_save));
 const gh_game_mt mt=init->random;
 C(gh_om_item_heat_benefit_001c1370(&stale,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1c1370&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save))&&
   !memcmp(&mt,&init->random,sizeof(mt)));
 C(!gh_om_item_heat_benefit_abort(&stale,&pc));
 gh_stage_slots foreign_slots={0};gh_game_objects *foreign_holder=NULL;gh_object_view foreign_resource;
 C(!gh_game_objects_create(&foreign_slots,1,&foreign_holder)&&!gh_stage_slots_reset(&foreign_slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(foreign_holder,0x3e2,admitted.bytes,admitted.size,&added)&&added&&
   !gh_game_objects_set_file_extent(foreign_holder,0x3e2,admitted.bytes,admitted.file_extent)&&
   !gh_game_objects_find(foreign_holder,0x3e2,&foreign_resource)&&
   !gh_game_objects_validate_source(foreign_holder,&foreign_resource.source,admitted.bytes,admitted.file_extent));
 object->resource.source=foreign_resource.source;gh_om_item_heat_benefit wrong_holder={0};
 C(gh_om_item_heat_benefit_001c1370(&wrong_holder,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&!wrong_holder.bound&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save)));
 object->resource.source=replacement.source;gh_game_objects_destroy(foreign_holder);
 const gh_model_view item_script=object->initialization->model.script;
 ++object->initialization->model.script.bytes;gh_om_item_heat_benefit wrong_md={0};
 C(gh_om_item_heat_benefit_001c1370(&wrong_md,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&!wrong_md.bound&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save)));
 object->initialization->model.script=item_script;
 gh_title_player_view foreign=object->view;foreign.bytes=player_raw;gh_om_item_heat_benefit denied={0};
 C(gh_om_item_heat_benefit_001c1370(&denied,&bindings,&foreign,&pc)==GH_OBJSTEP_UNSUPPORTED&&!denied.bound&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save)));
 gh_actor_model fake_player=model;gh_om_item_heat_benefit_bindings fake_bindings=bindings;fake_bindings.player_model=&fake_player;
 gh_om_item_heat_benefit wrong_player={0};
 C(gh_om_item_heat_benefit_001c1370(&wrong_player,&fake_bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&!wrong_player.bound&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&!memcmp(committed_save,save,sizeof(committed_save)));
 C(!gh_actor_model_release(&model));free(pl);
 memcpy(init->heat,saved_heat,sizeof(saved_heat));memcpy(save,saved_save,sizeof(saved_save));init->random=saved_mt;
 e2_put((uint8_t *)work+0x594,saved_work594);e2_put((uint8_t *)work+0x59c,saved_work59c);
 puts("PASS actual E2 benefit: full/nonfull x normal/devil, original premium/wrapping/capped gold then force1 Heat120/event;0:DE real PCM/native progress/EOS and2:C8 originalNULL, unchanged payout on Heat/provider/sample retries, strict source/MD/holder and pending-only cancellation");
}
