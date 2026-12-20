#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
typedef struct {gh_actor_attached_sound *source;unsigned trial,prefix_submissions,first_b4;uint32_t handle;
 gh_game_mt prefix_random;} long_b4_voice_sink;
static gh_actor_motion_status long_b4_voice_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 long_b4_voice_sink *sink=context;gh_motion_sound_request saved=*r,copy=*r;
 gh_motion_sound_request *live=(gh_motion_sound_request *)r;
 const int b4=!r->bank&&r->program==0xb4;
 const int target=b4&&(sink->trial!=17||r->sequence_record_index==3);
 if(target&&sink->trial==12)live->argument7=1;if(target&&sink->trial==13)live->argument8=1;
 if(target&&sink->trial==14)live->sequence_record[2]^=1;
 if(target&&sink->trial==19)live->program=0xd6;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->source,target&&sink->trial==11?&copy:r,handle,pc);
 if(!status&&target)sink->handle=*handle;
 if(!status&&!target){
  if(b4){C(r->sequence_record_index==2&&*handle);++sink->first_b4;}
  const unsigned before=submissions;C(!gh_se_voice_update(sink->source->b.voices));
  sink->prefix_submissions+=submissions-before;sink->prefix_random=*sink->source->b.random;
 }
 *live=saved;return status;
}
/* qa6667: actual11BF20/23A300 selector3, PL00 borrows live R104 EM03.
 * Record real D0/29 PCM; a recording transport is not device/audible proof. */
typedef struct {gh_actor_attached_sound *sound;gh_enemy_entry *lender;
 unsigned calls;uint32_t handle[2];} r104_pair_voice_sink;
static gh_actor_motion_status r104_pair_voice_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 r104_pair_voice_sink *sink=context;gh_actor_motion *motion=(gh_actor_motion *)request->sequence_owner;
 gh_motion_sound_request *q=(gh_motion_sound_request *)request;
 gh_actor_model *model=q->model;gh_enemy_entry *e=sink->lender;
 const gh_actor_motion saved=*motion;const gh_object_view resource=e->resource;
 const gh_enemy_request request_saved=e->request;const uint32_t state=word(model->root.bytes+0x2f4);
 const gh_motion_sound_request original=*request;const int16_t room=model->work->room;
 const unsigned cue=sink->calls;C(cue<2&&!q->bank&&q->program==(cue?0x29:0xd0));
 gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(q,&proof)&&proof.borrowed_r104_pair==1&&
   proof.resource==resource.bytes&&proof.resource_bytes==resource.file_extent&&
   proof.record_index==cue&&proof.sequence_offset==word(resource.bytes+0x1a80)&&
   word(q->sequence_record)==(cue?0x00290016u:0x00d00006u));
 const gh_game_mt random=*sink->sound->b.random;const unsigned before=submissions;
 for(unsigned bad=0;bad<17;++bad){
  *motion=saved;*q=original;e->resource=resource;e->request=request_saved;
  memcpy(model->root.bytes+0x2f4,&state,4);model->work->room=room;
  if(!bad)motion->original_call.release_previous=0;
  if(bad==1)motion->original_call.candidate_offset++;
  if(bad==2)motion->b.borrowed_resource_handle++;
  if(bad==3)motion->b.borrowed_resource_owner=(const gh_actor_model *)(uintptr_t)1;
  if(bad==4)e->resource.source.generation++;
  if(bad==5)model->root.bytes[0x2f7]=1;
  if(bad==6)motion->original_call.flags=motion->flags=2;
  if(bad==7)motion->original_call.blend_frames=motion->blend_frames=3;
  if(bad==8)q->sequence_record[2]^=1;
  if(bad==9)q->program++;
  if(bad==10)model->work->room=0x103;
  if(bad==11)motion->b.borrowed_resource_entry=NULL;
  if(bad==12)q->bank=1;
  if(bad==13)e->request.dependency_kind=0x203;
  if(bad==14)motion->original_call.start_frame_bits=1;
  if(bad==15)motion->b.borrowed_resource_pools=NULL;
  gh_motion_sound_request copy=*q;uint32_t key=0;
  const gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->sound,bad==16?&copy:q,&key,pc);
  C(status&&!key&&*pc==(bad==12?0x2cb3a8u:0x2cbf78u)&&submissions==before&&
    !memcmp(&random,sink->sound->b.random,sizeof(random)));
 }
 *motion=saved;*q=original;e->resource=resource;e->request=request_saved;
 memcpy(model->root.bytes+0x2f4,&state,4);model->work->room=room;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->sound,q,handle,pc);
 if(!status){C(*handle);sink->handle[cue]=*handle;++sink->calls;}
 return status;
}

static void check_r104_registered_pair_voice(gh_enemy_entry *template,gh_disc *disc,
 gh_audio_registry *registry,const gh_actor_attached_sound_bindings *parent,
 gh_game_scene_tables *tables,gh_dvd_jobs *dvd)
{
 if(template->request.dependency_kind!=0x203)return;
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc),en,pn;
 uint8_t *elf=malloc(elf_bytes),*em=read_file(disc,"em/em03.dat",&en),*pl=read_file(disc,"pl/pl00.dat",&pn);
 C(elf&&em&&pl&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes)&&elf_bytes>0x11c028-0xff000&&
   word(elf+0x11c01c-0xff000)==0x24050003u&&word(elf+0x11c024-0xff000)==0x0c08e8c0u&&
   en>0x304d40&&word(em+0x1a7c)==0x2ff740u&&word(em+0x1a80)==0x301380u);
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));init->random=*parent->random;
 gh_boot_work work=*template->b.work;work.room=0x104;
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,template->b.room_heap)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x203,em,en,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x203,em,en));
 gh_enemy_entry_bindings eb=template->b;uint8_t serial=0,scenario=0;
 size_t core_bytes,room_bytes;
 uint8_t *core=read_file(disc,"etc/core.dat",&core_bytes),*room_data=read_file(disc,"st1/r104.dat",&room_bytes);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));gh_bundle real_room;
 C(core&&room_data&&esp&&emit&&effects&&!gh_bundle_open(room_data,room_bytes,&real_room)&&
   !gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&real_room));
 eb.init=init;eb.work=&work;eb.room_objects=objects;eb.factory_serial=&serial;eb.scenario14=&scenario;
 eb.effects=effects;
 int32_t bank=-1;int ready=0;
 C(!gh_enemy_se_request_002cb278(eb.banks,&work,0x250,&bank));
 for(unsigned pump=0;pump<64&&!ready;++pump)C(!gh_dvd_pump(dvd)&&
   !gh_enemy_se_banks_update_002cf440(eb.banks)&&!gh_enemy_se_ready_002cb778(eb.banks,bank,&ready));
 C(ready);
 const gh_enemy_request authored={.object_kind=0x203,.dependency_kind=0x250,.flags=0x80000};
 gh_enemy_entry lender={0};int original=0;
 const gh_actor_model_status made=gh_enemy_entry_002905d0(&lender,&eb,&authored,0,0,&original);
 C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&lender.published&&
   gh_enemy_entry_model_is_registered(&lender.initialize.model.model)&&
   gh_enemy_entry_model_has_registered_resource(&lender.initialize.model.model));
 gh_bundle bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 uint8_t *p=calloc(1,GH_TITLE_PLAYER_BYTES);gh_title_player_view player;gh_actor_model model={0};
 C(p&&!gh_title_player_construct_00107e40(p,GH_TITLE_PLAYER_BYTES,&player));
 memcpy(p+0x2fe,&(uint16_t){0x100},2);memcpy(p+0x2f4,&(uint32_t){0x00010901},4);
 memcpy(p+0x548,&(uint32_t){0x00010064},4);memcpy(p+0x570,&(uint16_t){0xffff},2);
 memcpy(p+0x574,&(uint32_t){2},4);store(p+0x5a8,1);
 const gh_actor_model_status model_status=gh_actor_model_initialize_00149738(&model,&player,&work,
   eb.pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original);
 C((model_status==GH_ACTOR_MODEL_OK||model_status==GH_ACTOR_MODEL_UNSUPPORTED)&&model.parts_ready);
 gh_se_mix mix;gh_se_voice_engine *voices=NULL;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings binding=*parent;binding.voices=voices;binding.work=&work;binding.random=&init->random;
 gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,tables));
 r104_pair_voice_sink sink={.sound=&source,.lender=&lender};
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const gh_object_view resource=lender.resource;
 gh_actor_motion_bindings mb={.model=&model,.work=&work,.resource=resource.bytes,.resource_bytes=resource.size,
   .ik_globals=&ik,.save=eb.save,.save_binding_known=1,.sound=r104_pair_voice_sound,.sound_context=&sink,
   .borrowed_resource_owner=&lender.initialize.model.model,.borrowed_resource_entry=&lender,
   .borrowed_resource_pools=eb.pools,.borrowed_resource_handle=lender.handle};
 gh_actor_motion motion={.b=mb,.bound=1,.complete=1};model.motion_owner=&motion;
 gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&mb,
   word(resource.bytes+0x1a7c),word(resource.bytes+0x1a80),0,0,0,1)&&
   !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 const gh_game_mt before=init->random;const unsigned submitted_before=submissions;
 uint32_t pc=0;int ended=0;
 for(unsigned frame=0;frame<=22;++frame){
  C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  if(frame!=6&&frame!=22)continue;
  const unsigned cue=frame==22;gh_se_voice_info info;
  C(sink.calls==cue+1&&sink.handle[cue]&&!gh_se_voice_query(voices,sink.handle[cue],&info)&&
    info.pending&&!info.native_voice&&submissions==submitted_before+cue);
  if(cue){
   /* The already-queued CORE29 survives the actual next borrowed C1,
    * while all fresh requests still require their current owner/record. */
   memcpy(p+0x2f4,&(uint32_t){0x00020901},4);gh_actor_motion_call next={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&next,&motion,&mb,
     word(resource.bytes+0x1a84),word(resource.bytes+0x1a88),0,3,0,1)&&
     !gh_actor_motion_call_step_002a8578(&next)&&next.complete);
   memcpy(p+0x2f4,&(uint32_t){0x00030901},4);
  }
  recorded_output_fail_once=1;
  C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==submitted_before+cue&&
    !memcmp(&before,&init->random,sizeof(before)));
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle[cue],&info)&&
    info.native_voice&&!info.pending&&info.bank==(cue?0:3)&&info.program==(cue?0x29:8)&&
    info.rate==(cue?16000u:11025u)&&submissions==submitted_before+cue+1&&
    submitted[submitted_before+cue].channels==1&&submitted[submitted_before+cue].frames&&
    submitted[submitted_before+cue].hash&&!memcmp(&before,&init->random,sizeof(before)));
 }
 C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);
 model.motion_owner=NULL;C(!gh_actor_model_release(&model)&&!gh_enemy_entry_abort_prefix(&lender));
 C(!lender.initialize.effect_bank.bytes);
 gh_se_voice_destroy(voices);gh_game_objects_destroy(objects);free(init);free(p);free(pl);free(em);free(elf);
 free(effects);free(emit);free(esp);free(room_data);free(core);
 puts("PASS actual R104 borrowed1A7C D0/29 PCM,34 provenance refusals, two output retries, later1A84 pending cue and unchanged MT; transport only");
}

/* Real MD1 factory, PL00 parts, original C1 and authored810 B4 record. */
static void check_registered_long_grab_b4_voice(gh_enemy_entry *template,gh_disc *disc,
 gh_audio_registry *registry,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *tables,const gh_room_state *authored,gh_dvd_jobs *dvd)
{
 if(template->request.dependency_kind!=0x203)return;
 const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings local=*binding;local.voices=voices;binding=&local;
 size_t pn,sn;uint8_t *pl=read_file(disc,"pl/pl00.dat",&pn),*ses=read_file(disc,"se/pl00.ses",&sn);
 free(ses);
 gh_bundle bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(registry,0,108,&sample,&tail)&&sample.size==16);
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+180*48,row[48],header[16];
 memcpy(row,descriptor,48);memcpy(header,sample.data,16);
 for(unsigned i=0;i<12;++i)fprintf(stderr,"B4ROW%u=%08X%s",i,word(row+i*4),i==11?"\n":" ");
 fprintf(stderr,"B4SAMPLE %08X %08X %08X %08X\n",word(header),word(header+4),word(header+8),word(header+12));
 uint8_t normalized[48];C(!gh_audio_get_program(registry,0,180,0,normalized)&&
   word(normalized)==0x00b40000&&!memcmp(normalized+4,row+4,44));
 C(!memcmp(row,(uint32_t[]){0,0x0420006c,0x25a,0x00200000,0x00640064,0x005a0040,
   0x0080ff80,0x00010000,0x00060005,0x301,0xffff,0},48)&&word(sample.data)==0xe6d0&&word(sample.data+4)==16000&&
   word(sample.data+8)==0x5fc080ff&&!word(sample.data+12));
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);
 const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 fprintf(stderr,"B4 RAW frames%zu/hash%016llX\n",raw_frames,(unsigned long long)raw_hash);
 const gh_game_mt saved_random=*binding->random;const int16_t room=template->b.work->room;
 size_t pcm_frames=0;uint64_t pcm_digest=0;
 for(unsigned md_case=0;md_case<2;++md_case){
  gh_enemy_request request=template->request;
  if(md_case){
   unsigned slot;int spawn=0;int16_t saved=0;uint32_t pc=0;
   for(slot=0;slot<64;++slot){
    C(!gh_enemy_request_from_room_00294ca0(authored,slot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &request,&spawn,&saved,&pc));
    if(spawn&&request.entry_number==4)break;
   }
   C(slot<64&&request.object_kind==0x202&&request.dependency_kind==0x202);
   template->b.work->room=0x100;
   int32_t bank=-1;int ready=0;
   C(!gh_enemy_se_request_002cb278(template->b.banks,template->b.work,request.dependency_kind,&bank));
   for(unsigned pump=0;pump<32&&!ready;++pump)
    C(!gh_dvd_pump(dvd)&&!gh_enemy_se_banks_update_002cf440(template->b.banks)&&
      !gh_enemy_se_ready_002cb778(template->b.banks,bank,&ready));
   C(ready);
  }
 for(unsigned trial=0;trial<20;++trial){
  fprintf(stderr,"B4 TRIAL%u factory\n",trial);
  const int16_t playback_room=trial==1?0x107:(trial==3||trial==14||trial==16)?0x100:0x101;
  /* This second real factory vector is authored in R100. Its already-bound
   * shared audio capability is exercised in the later playback room. */
  template->b.work->room=md_case?0x100:playback_room;
  gh_enemy_entry lender={0};int original;
  gh_actor_model_status made=gh_enemy_entry_002905d0(&lender,&template->b,&request,0,0,&original);
  if(!lender.published)fprintf(stderr,"B4 MD%u factory status%u pc%X dep%X app%u stamp%u\n",
    md_case?4u:1u,made,lender.frontier,request.dependency_kind,request.appearance,request.entry_number);
  C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&lender.published&&
    lender.initialize.model.occurrence==(md_case?4u:1u)&&gh_enemy_entry_model_is_registered(&lender.initialize.model.model));
  template->b.work->room=playback_room;
  fprintf(stderr,"B4 TRIAL%u player-model\n",trial);
  uint8_t *p=calloc(1,GH_TITLE_PLAYER_BYTES);gh_title_player_view player;
  C(p&&!gh_title_player_construct_00107e40(p,GH_TITLE_PLAYER_BYTES,&player));
  memcpy(p+0x2fe,&(uint16_t){0x100},2);memcpy(p+0x2f4,&(uint32_t){0x00040b01},4);store(p+0x5a8,1);
  memcpy(p+0x54a,&(uint16_t){0},2);
  memcpy(p+0x570,&(uint16_t){0xffff},2);memcpy(p+0x574,&(uint32_t){2},4);
  gh_actor_model model={0};
  C(gh_actor_model_initialize_00149738(&model,&player,template->b.work,template->b.pools,&md,&tm,
    0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,tables));
  long_b4_voice_sink sink={.source=&source,.trial=trial};
  const gh_object_view original_resource=lender.resource;
  gh_stage_slots epoch_slots={0};gh_game_objects *epoch_source=NULL;
  if(trial==18){
   int added=0;
   C(!gh_game_objects_create(&epoch_slots,1,&epoch_source)&&!gh_stage_slots_reset(&epoch_slots,NULL)&&
     !gh_game_objects_add_pinned_001fece0(epoch_source,lender.resource.kind,lender.resource.bytes,
       lender.resource.file_extent,&added)&&added&&
     !gh_game_objects_capture_source(epoch_source,lender.resource.kind,lender.resource.bytes,
       lender.resource.file_extent,&lender.resource.source));
  }
  const gh_object_view resource=lender.resource;
  gh_actor_motion_bindings b={.model=&model,.resource=resource.bytes,.resource_bytes=resource.size,
    .work=template->b.work,.ik_globals=&ik,.effect=NULL,
    .sound=long_b4_voice_sound,.sound_context=&sink,
    .borrowed_resource_owner=&lender.initialize.model.model,.borrowed_resource_entry=&lender,
    .borrowed_resource_pools=lender.b.pools,.borrowed_resource_handle=lender.handle};
  C(gh_actor_motion_capture_borrowed_resource(&b,&lender.initialize.model.model));
  gh_actor_motion motion={.b=b,.bound=1,.complete=1};model.motion_owner=&motion;
  gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,
    word(resource.bytes+0x810),word(resource.bytes+0x814),0,3,0,1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  fprintf(stderr,"B4 TRIAL%u sample\n",trial);
  memcpy(p+0x2f4,&(uint32_t){0x00050b01},4);p[0x434]|=8;p[0x420]|=1;
  memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
  if(trial==2||trial==15||trial==16)memcpy((uint8_t *)sample.data,&(uint32_t){0xe6e0},4);
  if(trial==3)motion.b.borrowed_resource_snapshot.source.generation++;
  if(trial==4)motion.original_call.release_previous=0;
  if(trial==5)motion.b.borrowed_resource_occurrence=0;
  if(trial==6)motion.original_call.resource++;
  if(trial==7)descriptor[0x20]|=0x80;
  if(trial==8)memcpy((uint8_t *)sample.data+12,&(uint32_t){1},4);
  if(trial==9)descriptor[0x23]=1;
  if(trial==10)motion.b.borrowed_resource_snapshot.file_extent=0x817;
  const gh_game_mt random=*binding->random;gh_game_mt expected_random=random;const unsigned before=submissions;
  uint32_t pc=0,handle=0;int ended=0;gh_actor_motion_status status=0;unsigned ticks=0;
  while(!status&&!sink.handle&&ticks++<96){
   status=gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(trial==17&&sink.first_b4&&!status&&!sink.handle)C(!gh_se_voice_update(voices));
  }
  const unsigned cue_before=before+sink.prefix_submissions;
  if(sink.prefix_submissions)expected_random=sink.prefix_random;
  fprintf(stderr,"B4 TRIAL%u result%u pc%X handle%u frame%X\n",trial,status,pc,sink.handle,word(p+0x430));
  if(trial==0||trial==1||trial==17||trial==18){
   C(!status&&sink.handle&&submissions==cue_before);handle=sink.handle;
  }else if((trial>=3&&trial<=14)||trial==19){
   C(status&&submissions==cue_before);
   C(gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&submissions==cue_before);
  }else{
   C(status&&submissions==cue_before&&pc==0x35fc);
   const uint32_t captured_frame=word(p+0x430);
   C(gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     word(p+0x430)==captured_frame&&submissions==cue_before&&!memcmp(&expected_random,binding->random,sizeof(expected_random)));
   if(trial==15||trial==16){
    const uint32_t old_handle=lender.handle;C(!gh_enemy_entry_abort_prefix(&lender));
    template->b.work->room=md_case?0x100:playback_room;
    made=gh_enemy_entry_002905d0(&lender,&template->b,&request,0,0,&original);
    C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&lender.published&&lender.handle!=old_handle);
    template->b.work->room=playback_room;
    expected_random=*binding->random; /* Original factory draws are separate from audio. */
    /* The reserved event retains its old source registration, not this new actor. */
    model.motion_owner=NULL;memcpy(p+0x2f4,&(uint32_t){0},4);memcpy(p+0x54a,&(uint16_t){7},2);
    motion.b.borrowed_resource_entry=(const gh_enemy_entry*)(uintptr_t)1;
    motion.b.borrowed_resource_owner=(const gh_actor_model*)(uintptr_t)1;
   }
   memcpy((uint8_t *)sample.data,header,16);
   if(trial==16){
    motion.pending_sound.program=0xd6;
    C(gh_actor_attached_sound_motion(&source,&motion.pending_sound,&handle,&pc)&&!handle&&
      !memcmp(&expected_random,binding->random,sizeof(expected_random)));
    motion.pending_sound.program=0xb4;
   }
   C(!gh_actor_attached_sound_motion(&source,&motion.pending_sound,&handle,&pc)&&handle&&!pc);
  }
  if(trial<3||(trial>=15&&trial<=18)){
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==0&&info.program==180&&info.sample_slot==108&&info.rate==16000&&
     !info.pitch_q12&&submissions==cue_before);
   if(trial==18){
    int added=0;gh_object_source_witness replacement;
    C(!gh_game_objects_add_pinned_001fece0(epoch_source,resource.kind,resource.bytes,
      resource.file_extent,&added)&&added&&
      !gh_game_objects_capture_source(epoch_source,resource.kind,resource.bytes,resource.file_extent,&replacement)&&
      replacement.owner==resource.source.owner&&replacement.owner_identity==resource.source.owner_identity&&
      replacement.bytes==resource.source.bytes&&replacement.size==resource.source.size&&
      replacement.kind==resource.source.kind&&replacement.generation!=resource.source.generation&&
      !gh_game_objects_validate_source(epoch_source,&replacement,resource.bytes,resource.file_extent));
    motion.b.borrowed_resource_snapshot.source=replacement;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==cue_before);
    C(gh_actor_attached_sound_motion(&source,&motion.pending_sound,&handle,&pc)&&submissions==cue_before);
   }else{
   if(trial==17){
    C(sink.first_b4==1&&motion.pending_sound.sequence_record_index==3);
    recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==cue_before&&
      !memcmp(&expected_random,binding->random,sizeof(expected_random)));
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     submissions==cue_before+1&&submitted[cue_before].channels==1&&submitted[cue_before].frames&&
     submitted[cue_before].hash);
   if(!pcm_frames){pcm_frames=submitted[cue_before].frames;pcm_digest=submitted[cue_before].hash;}
   /* B4 keeps the existing random pitch range; each actual output is recorded. */
   }
  }
  C(!memcmp(&expected_random,binding->random,sizeof(expected_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);
  model.motion_owner=NULL;C(!gh_actor_model_release(&model));lender.resource=original_resource;
  C(!gh_enemy_entry_abort_prefix(&lender));if(epoch_source)gh_game_objects_destroy(epoch_source);free(p);
 }
 }
 memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
 template->b.work->room=room;*binding->random=saved_random;gh_se_voice_destroy(voices);free(pl);free(elf);
 printf("PASS original borrowed810 literalB4->CORE0:B4 offsetE6D0/rate16000 raw%zu/%016llX PCM%zu/%016llX; captured event survives laterclip/retired lender and newslot; transport only\n",
   raw_frames,(unsigned long long)raw_hash,pcm_frames,(unsigned long long)pcm_digest);
}
