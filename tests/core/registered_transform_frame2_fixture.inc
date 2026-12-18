/* Private component: genuine constructor and initializer; CORE5 is a unit
 * callback acknowledgment only. The frame2 SEQ uses unchanged real services. */
#include "game_enemy_motion.h"
#include "game_actor_motion_call.h"
#include "registered_transform_retreat_voice_fixture.inc"
#include "registered_transform_sixb_voice_fixture.inc"
#include "registered_transform_deflect_step_voice_fixture.inc"
#include "registered_transform_ranged_voice_fixture.inc"
#include "registered_transform_held_voice_fixture.inc"
typedef struct {
 gh_disc *disc;gh_audio_registry *registry;gh_dvd_jobs *dvd;gh_game_cockpit *cockpit;
 const gh_actor_attached_sound_bindings *binding;gh_actor_attached_sound source;
 unsigned core_calls,seq_calls;uint32_t handle;const gh_motion_sound_request *request;
} transform_frame2_fixture;
static void transform_bad_source(gh_enemy_entry*e,unsigned field)
{
 gh_object_source_witness*w=&e->resource.source;
 switch(field){case 0:w->generation++;break;case 1:w->owner_identity++;break;
 case 2:w->bytes++;break;case 3:w->size--;break;case 4:w->kind^=1;break;
 case 5:w->owner=e->b.global_objects;break;default:C(0);}
}
static gh_actor_motion_status transform_frame2_sound(void*opaque,const gh_motion_sound_request*r,uint32_t*h,uint32_t*pc)
{
 transform_frame2_fixture*f=opaque;
 if(!r->sequence_owner){C(!r->bank&&r->program==5);++f->core_calls;*h=1;*pc=0;return GH_ACTOR_MOTION_OK;}
 gh_sequence_sound_proof proof;C(gh_actor_motion_sequence_sound_proof(r,&proof)&&proof.source_bank==1&&!proof.source_program&&proof.bank==1&&!proof.program&&!proof.variations&&!proof.source_flags);
 gh_actor_motion*motion=(gh_actor_motion*)r->sequence_owner;gh_enemy_entry*entry=(gh_enemy_entry*)r->model->enemy_entry;
 const gh_game_mt before=*f->source.b.random;const unsigned submitted_before=submissions;
 for(unsigned bad=0;bad<8;bad++){
  gh_motion_sound_request copy=*r;uint32_t rejected=0,reject_pc=0;const size_t seq=motion->sequence_offset;const gh_object_source_witness source=entry->resource.source;
  if(bad==1)motion->sequence_offset=word(entry->resource.bytes+0x1bc4);if(bad>=2)transform_bad_source(entry,bad-2);
  gh_actor_motion_status reject_status=gh_actor_attached_sound_motion(&f->source,bad? r:&copy,&rejected,&reject_pc);
  fprintf(stderr,"TRANSFORM_FRAME2 negative%u status%u pc%08X handle%u MTsame%d submitted%u\n",bad,reject_status,reject_pc,rejected,!memcmp(&before,f->source.b.random,sizeof(before)),submissions-submitted_before);
  C(reject_status&&reject_pc&&!rejected&&!memcmp(&before,f->source.b.random,sizeof(before))&&submissions==submitted_before);
  motion->sequence_offset=seq;entry->resource.source=source;
 }
 ++f->seq_calls;f->request=r;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&f->source,r,h,pc);if(!status)f->handle=*h;
 return status;
}
static void transform_frame2_hook(gh_enemy_devil_entry*call,gh_enemy_entry_tail*tail,void*opaque)
{
 transform_frame2_fixture*f=opaque;
 gh_enemy_entry*e=&call->entry;gh_actor_model*model=&e->initialize.model.model;uint8_t*a=model->root.bytes;
 const uint32_t disabled=word((uint8_t*)e->b.work+0x5e4);memcpy((uint8_t*)e->b.work+0x5e4,&(uint32_t){disabled&~0x20000000u},4);
 int32_t bank=-1;int ready=0;C(!gh_enemy_se_request_002cb278(e->b.banks,e->b.work,0x220,&bank));
 if(bank==-1)C(!gh_enemy_se_resolve_002cb418(e->b.banks,0x220,&bank));fprintf(stderr,"TRANSFORM_FRAME2 requestedbank%d frontier%08X\n",bank,gh_enemy_se_frontier(e->b.banks));C(bank==16);
 for(unsigned i=0;i<32&&!ready;i++)C(!gh_dvd_pump(f->dvd)&&!gh_enemy_se_banks_update_002cf440(e->b.banks)&&!gh_enemy_se_ready_002cb778(e->b.banks,bank,&ready));C(ready);
 C(!gh_enemy_se_resolve_002cb418(e->b.banks,0x220,&bank)&&bank==16);
 gh_se_mix mix;gh_se_voice_engine*voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(f->registry,(gh_audio_output*)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,f->disc));
 gh_actor_attached_sound_bindings binding=*f->binding;binding.voices=voices;binding.random=&e->b.init->random;
 gh_game_scene_tables geometry={0};C(!gh_actor_attached_sound_bind(&f->source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&f->source,&geometry));
 C(gh_enemy_devil_continue_002022d0(tail,call,f->cockpit)==GH_ACTOR_MODEL_UNSUPPORTED&&tail->stage==3&&tail->frontier==0x202b88);
 verify_transform_held_voice(e,f->disc,&f->source,&binding,&geometry,voices);
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_motion_ik_globals ik={0};
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(f->disc);uint8_t*elf=malloc(elf_bytes);C(elf&&!gh_disc_read_boot_elf(f->disc,0,elf,elf_bytes)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));free(elf);
 const gh_game_mt before_init=e->b.init->random;
 gh_enemy_devil_initialize init={.tail=*tail};gh_enemy_devil_bindings b={.cockpit=f->cockpit,.solids=&solids,.ik=&ik,.sound=transform_frame2_sound,.sound_context=f,.rate=1};
 gh_actor_motion_status status=gh_enemy_devil_initialize_0028ebf0(&init,call,&b);
 fprintf(stderr,"TRANSFORM_FRAME2 init status%u pc%08X stage%u motionstage%u row%zX state%08X sample%08X phase%u MT%u/%u\n",status,init.frontier,init.stage,init.motion.stage,init.selected.row,word(a+0x2f4),word(a+0x430),e->b.work->phase569,before_init.index,e->b.init->random.index);
 const int street=e->request.dependency_kind==0x221;
 const size_t initial_row=street?0x1cf0:e->request.flags?0x1ce8:0x1bc0;
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&init.frontier==0x152a20&&init.selected.row==initial_row&&init.motion.stage==4&&word(a+0x2f4)==(e->request.flags?0xe01u:0x400u)&&word(a+0x430)==0x3f800000&&!memcmp(&before_init,&e->b.init->random,sizeof(before_init)));
 if(street||!e->request.flags){
  if(street)verify_transform_ranged_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices);
  else verify_transform_deflect_step_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices,f->registry);
  gh_actor_motion_call release={0};C(!gh_actor_motion_call_open_release_002a84a8(&release,&init.motion.motion,NULL,NULL)&&!gh_actor_motion_call_release_step_002a84a8(&release));model->motion_owner=NULL;
  gh_se_voice_destroy(voices);memcpy((uint8_t*)e->b.work+0x5e4,&disabled,4);return;
 }
 gh_actor_motion original=init.motion.motion;C(original.motion.offset==word(e->resource.bytes+0x1ce8)&&original.sequence_offset==word(e->resource.bytes+0x1cec));
 uint8_t*saved=malloc(model->root.size);C(saved);memcpy(saved,a,model->root.size);
 gh_sound_span programs,sys,samples,afd;C(!gh_audio_bank_views(f->registry,16,&programs,&sys,&samples,&afd));
 uint8_t*descriptor=(uint8_t*)programs.data+word(programs.data+4);C(descriptor[0x21]==2);
 for(unsigned wanted=0;wanted<3;wanted++){
  memcpy(a,saved,model->root.size);gh_actor_motion motion=original;model->motion_owner=&motion;
  gh_game_mt input=before_init,expected;uint32_t draw=0;
  for(unsigned n=0;;n++){C(n<64);expected=input;C(!gh_game_mt_next_0030f348(&expected,&draw));if(draw%3==wanted)break;C(!gh_game_mt_next_0030f348(&input,&draw));}
  e->b.init->random=input;f->seq_calls=f->handle=0;f->request=NULL;C(!gh_actor_attached_sound_bind(&f->source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&f->source,&geometry));
  unsigned submitted_before=submissions;int ended;uint32_t pc=0;
  /* 157C18 consumes SEQ at the current counter before advancing it. The
   * initializer left1; first ordinary step consumes1, next consumes2. */
  for(unsigned tick=0;tick<4&&!f->seq_calls;tick++){
   status=gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(status)break;if(!f->seq_calls)C(!memcmp(&input,&e->b.init->random,sizeof(input)));
  }
  fprintf(stderr,"TRANSFORM_FRAME2 variant%u status%u pc%08X bank16 logical1 raw0 calls%u handle%u draw%u MT%u->%u\n",wanted,status,pc,f->seq_calls,f->handle,draw,input.index,e->b.init->random.index);
  C(!status&&!pc&&f->seq_calls==1&&f->handle&&!memcmp(&expected,&e->b.init->random,sizeof(expected))&&submissions==submitted_before);
  gh_se_voice_info info;C(!gh_se_voice_query(voices,f->handle,&info)&&info.bank==16&&info.program==(int16_t)wanted&&info.pending&&!info.native_voice);
  const int16_t*pcm;size_t frames;C(!gh_se_voice_pcm_view(voices,f->handle,&pcm,&frames)&&frames);const uint64_t hash=pcm_hash(pcm,frames);
  uint8_t*selected=descriptor+wanted*48;const uint8_t saved_gain=selected[16];const gh_object_source_witness source=e->resource.source;
  if(wanted==0){
   gh_sound_span sample,tail_bytes;C(!gh_audio_sample_at(f->registry,16,(int16_t)(selected[4]|(unsigned)selected[5]<<8),&sample,&tail_bytes));uint8_t header[16];memcpy(header,sample.data,16);
   memcpy((uint8_t*)sample.data,&(uint32_t){word(sample.data)+16},4);
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==submitted_before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));memcpy((uint8_t*)sample.data,header,16);
   selected[16]^=1;C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==submitted_before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));selected[16]=saved_gain;
  }
  if(wanted==1)for(unsigned field=0;field<6;field++){transform_bad_source(e,field);C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==submitted_before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));e->resource.source=source;}
  if(wanted==2){recorded_output_fail_once=1;C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==submitted_before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));}
  C(!gh_se_voice_update(voices)&&submissions==submitted_before+1&&submitted[submitted_before].frames==frames&&submitted[submitted_before].hash==hash&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  printf("PASS transform frame2 logical1:0 physical16:%u prepared/submitted%zu PCM FNV%016llx; exactlyone originalMT\n",wanted,frames,(unsigned long long)hash);
  C(!gh_actor_attached_sound_abort(&f->source)&&!model->sound_borrowers);
 }
 /* Genuine same manager, same payload address, new successful registration.
  * A currently valid B must not renew an already prepared A invocation. */
 memcpy(a,saved,model->root.size);gh_actor_motion old_pending=original;model->motion_owner=&old_pending;
 e->b.init->random=before_init;f->seq_calls=f->handle=0;C(!gh_actor_attached_sound_bind(&f->source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&f->source,&geometry));
 unsigned before_replace=submissions;int ended;uint32_t pc=0;
 for(unsigned tick=0;tick<4&&!f->seq_calls;tick++)C(!gh_actor_motion_step_00157c18(&old_pending,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));C(f->handle);
 const gh_game_mt committed=e->b.init->random;const gh_object_view source_a=e->resource;int added;
 C(!gh_game_objects_add_pinned_001fece0(e->b.room_objects,0x220,source_a.bytes,source_a.size,&added)&&added&&!gh_game_objects_set_file_extent(e->b.room_objects,0x220,source_a.bytes,source_a.file_extent));
 C(!gh_game_objects_find(e->b.room_objects,0x220,&e->resource)&&e->resource.bytes==source_a.bytes&&e->resource.source.generation!=source_a.source.generation&&gh_enemy_entry_has_registered_transform_resource(e));
 C(gh_game_objects_validate_source(source_a.source.owner,&source_a.source,source_a.bytes,source_a.file_extent)!=GH_OBJECT_OK&&!gh_game_objects_validate_source(e->resource.source.owner,&e->resource.source,e->resource.bytes,e->resource.file_extent));
 C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before_replace&&!memcmp(&committed,&e->b.init->random,sizeof(committed)));
 C(!gh_actor_attached_sound_abort(&f->source)&&!model->sound_borrowers);
 memcpy(a,saved,model->root.size);gh_actor_motion fresh=original;model->motion_owner=&fresh;f->seq_calls=f->handle=0;
 C(!gh_actor_attached_sound_bind(&f->source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&f->source,&geometry));
 gh_game_mt expected_b=committed;uint32_t next;C(!gh_game_mt_next_0030f348(&expected_b,&next));
 for(unsigned tick=0;tick<4&&!f->seq_calls;tick++)C(!gh_actor_motion_step_00157c18(&fresh,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
 C(f->handle&&!memcmp(&expected_b,&e->b.init->random,sizeof(expected_b))&&!gh_se_voice_update(voices)&&submissions==before_replace+1);
 printf("PASS transform same-address genuine source generation%llu->%llu: validB refuses pendingA twice/0MT, freshB originaloneMT/onePCM\n",(unsigned long long)source_a.source.generation,(unsigned long long)e->resource.source.generation);
 C(!gh_actor_attached_sound_abort(&f->source)&&!model->sound_borrowers);
 e->b.init->random=before_init;memcpy(a,saved,model->root.size);free(saved);model->motion_owner=&init.motion.motion;
 verify_transform_ranged_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices);
 verify_transform_retreat_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices,f->registry);
 verify_transform_sixb_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices);
 verify_transform_deflect_step_voice(e,&init.motion.motion,&f->source,&binding,&geometry,voices,f->registry);
 gh_actor_motion_call release={0};C(!gh_actor_motion_call_open_release_002a84a8(&release,&init.motion.motion,NULL,NULL)&&!gh_actor_motion_call_release_step_002a84a8(&release));model->motion_owner=NULL;
 gh_se_voice_destroy(voices);memcpy((uint8_t*)e->b.work+0x5e4,&disabled,4);
}
static void verify_registered_transform_frame2(gh_disc*disc,const gh_enemy_entry_bindings*entry,gh_audio_registry*registry,const gh_actor_attached_sound_bindings*binding,gh_dvd_jobs*dvd)
{
 (void)registry;(void)dvd;
 /* The surrounding long component has filled all12 slots. Use an isolated
  * real startup owner; eight authored SES loads occupy the original first
  * eight slots, so220 naturally receives16. This is component occupancy,
  * not a claim about the earlier R102 scene's load order. */
 gh_audio_registry*local_registry;gh_sound_control control={0};gh_sound_scene scene={0};gh_heap*sound_heap;
 C(!gh_audio_registry_create(&local_registry)&&!gh_audio_startup_load(local_registry,disc)&&!gh_sound_control_from_startup(&control,disc,local_registry)&&!gh_sound_scene_from_startup(&scene,&control,local_registry)&&!gh_heap_create(64*1024*1024,&sound_heap));
 gh_se_mix mix;gh_se_voice_engine*loading_voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(local_registry,(gh_audio_output*)&transport,&mix,&loading_voices));
 gh_dvd_jobs jobs;gh_dvd_jobs_init(&jobs,disc);gh_enemy_se_banks*banks;gh_enemy_se_bindings sb={.control=&control,.registry=local_registry,.disc=disc,.dvd=&jobs,.default_heap=sound_heap,.room_heap=sound_heap,.voices=loading_voices};C(!gh_enemy_se_banks_from_startup(&sb,&banks));
 gh_boot_work occupancy_work=*entry->work;memcpy((uint8_t*)&occupancy_work+0x5e4,&(uint32_t){0},4);
 for(unsigned dep=0x200;dep<0x208;dep++){
  int32_t bank=-1;int ready=0;C(!gh_enemy_se_request_002cb278(banks,&occupancy_work,(int32_t)dep,&bank)&&bank!=-1);
  for(unsigned n=0;n<32&&!ready;n++)C(!gh_dvd_pump(&jobs)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));C(ready);
 }
 gh_enemy_entry_bindings local_entry=*entry;local_entry.banks=banks;
 gh_actor_attached_sound_bindings local_binding=*binding;local_binding.control=&control;local_binding.scene=&scene;
 size_t size;uint8_t*core=read_file(disc,"etc/core_usa.bin",&size);gh_bundle bundle;gh_bundle_entry idd;C(!gh_bundle_open(core,size,&bundle)&&!gh_id_find_language_data(&bundle,&idd));
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 const gh_game_mt random=entry->init->random;gh_game_cockpit*c;C(!gh_game_cockpit_create(runtime,ids,&entry->init->random,&c)&&!gh_game_cockpit_initialize_00140c88(c,entry->save));
 transform_frame2_fixture f={.disc=disc,.registry=local_registry,.dvd=&jobs,.cockpit=c,.binding=&local_binding};
 const uint32_t flags=word((uint8_t*)entry->work+0x5e4);memcpy((uint8_t*)entry->work+0x5e4,&(uint32_t){flags|0x20000000u},4);
 check_transform_factory_vectors(disc,&local_entry,transform_frame2_hook,&f,1,0,transform_frame2_hook,NULL);
 memcpy((uint8_t*)entry->work+0x5e4,&flags,4);C(!gh_game_cockpit_destroy(c));gh_id_runtime_destroy(runtime);free(ids);free(core);entry->init->random=random;
 C(!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(loading_voices);C(!gh_heap_used(sound_heap)&&!gh_heap_destroy(sound_heap));gh_audio_registry_destroy(local_registry);
}
