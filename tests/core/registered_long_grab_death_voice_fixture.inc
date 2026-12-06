#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
static gh_actor_motion_status long_death_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{(void)context;(void)actor;(void)kind;(void)mode;*pc=0;return GH_ACTOR_MOTION_OK;}
typedef struct {gh_actor_attached_sound *source;unsigned trial,prefix_submissions;uint32_t handle;
 gh_game_mt prefix_random;} long_death_voice_sink;
static gh_actor_motion_status long_death_voice_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 long_death_voice_sink *sink=context;gh_motion_sound_request saved=*r,copy=*r;
 gh_motion_sound_request *live=(gh_motion_sound_request *)r;
 const int target=!r->bank&&r->program==0xd6;
 if(target&&sink->trial==12)live->argument7=1;if(target&&sink->trial==13)live->argument8=1;
 if(target&&sink->trial==14)live->sequence_record[2]^=1;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->source,target&&sink->trial==11?&copy:r,handle,pc);
 if(!status&&target)sink->handle=*handle;
 if(!status&&!target){
  const unsigned before=submissions;C(!gh_se_voice_update(sink->source->b.voices));
  sink->prefix_submissions+=submissions-before;sink->prefix_random=*sink->source->b.random;
 }
 *live=saved;return status;
}
/* Real MD1 factory, PL00 parts, original C1 and authored810 D6 record. */
static void check_registered_long_grab_death_voice(gh_enemy_entry *template,gh_disc *disc,
 gh_audio_registry *registry,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *tables)
{
 if(template->request.dependency_kind!=0x203)return;
 const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings local=*binding;local.voices=voices;binding=&local;
 size_t pn,sn;uint8_t *pl=read_file(disc,"pl/pl00.dat",&pn),*ses=read_file(disc,"se/pl00.ses",&sn);
 check_original_ses_row(registry,ses,sn,3,14);free(ses);
 gh_bundle bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,3,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(registry,3,13,&sample,&tail)&&sample.size==16);
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+14*48,row[48],header[16];
 memcpy(row,descriptor,48);memcpy(header,sample.data,16);
 for(unsigned i=0;i<12;++i)fprintf(stderr,"D6ROW%u=%08X%s",i,word(row+i*4),i==11?"\n":" ");
 fprintf(stderr,"D6SAMPLE %08X %08X %08X %08X\n",word(header),word(header+4),word(header+8),word(header+12));
 uint8_t normalized[48];C(!gh_audio_get_program(registry,3,14,0,normalized)&&
   word(normalized)==0x000e0003&&!memcmp(normalized+4,row+4,44));
 C(!memcmp(row,(uint32_t[]){0,0x000f000d,0x55,0x00210000,0x00780078,0x005a0040,
   0,0x00ff0000,5,0,0xffff,0},48)&&word(sample.data)==0x8d80&&word(sample.data+4)==11025&&
   word(sample.data+8)==0x5fcb80ff&&!word(sample.data+12));
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);
 const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 fprintf(stderr,"D6 RAW frames%zu/hash%016llX\n",raw_frames,(unsigned long long)raw_hash);
 const gh_game_mt saved_random=*binding->random;const int16_t room=template->b.work->room;
 size_t pcm_frames=0;uint64_t pcm_digest=0;
 for(unsigned trial=0;trial<17;++trial){
  fprintf(stderr,"D6 TRIAL%u factory\n",trial);
  template->b.work->room=trial==1?0x107:(trial==3||trial==14||trial==16)?0x100:0x101;
  gh_enemy_entry lender={0};int original;
  gh_actor_model_status made=gh_enemy_entry_002905d0(&lender,&template->b,&template->request,0,0,&original);
  C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&lender.published&&
    lender.initialize.model.occurrence==1&&gh_enemy_entry_model_is_registered(&lender.initialize.model.model));
  fprintf(stderr,"D6 TRIAL%u player-model\n",trial);
  uint8_t *p=calloc(1,GH_TITLE_PLAYER_BYTES);gh_title_player_view player;
  C(p&&!gh_title_player_construct_00107e40(p,GH_TITLE_PLAYER_BYTES,&player));
  memcpy(p+0x2fe,&(uint16_t){0x100},2);memcpy(p+0x2f4,&(uint32_t){0x00040b01},4);store(p+0x5a8,1);
  memcpy(p+0x54a,&(uint16_t){0},2);
  gh_actor_model model={0};
  C(gh_actor_model_initialize_00149738(&model,&player,template->b.work,template->b.pools,&md,&tm,
    0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,tables));
  long_death_voice_sink sink={.source=&source,.trial=trial};
  const gh_object_view resource=lender.resource;
  gh_actor_motion_bindings b={.model=&model,.resource=resource.bytes,.resource_bytes=resource.size,
    .work=template->b.work,.ik_globals=&ik,.effect=long_death_release,
    .sound=long_death_voice_sound,.sound_context=&sink,
    .borrowed_resource_owner=&lender.initialize.model.model,.borrowed_resource_entry=&lender,
    .borrowed_resource_pools=lender.b.pools,.borrowed_resource_handle=lender.handle};
  C(gh_actor_motion_capture_borrowed_resource(&b,&lender.initialize.model.model));
  gh_actor_motion motion={.b=b,.bound=1,.complete=1};model.motion_owner=&motion;
  gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,
    word(resource.bytes+0x810),word(resource.bytes+0x814),0,3,0,1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  fprintf(stderr,"D6 TRIAL%u sample\n",trial);
  memcpy(p+0x2f4,&(uint32_t){0x00050b01},4);p[0x434]|=8;p[0x420]|=1;
  memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
  if(trial==2||trial==15||trial==16)memcpy((uint8_t *)sample.data,&(uint32_t){0x8d90},4);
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
  while(!status&&!sink.handle&&ticks++<96)status=gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  const unsigned cue_before=before+sink.prefix_submissions;
  if(sink.prefix_submissions)expected_random=sink.prefix_random;
  fprintf(stderr,"D6 TRIAL%u result%u pc%X handle%u frame%X\n",trial,status,pc,sink.handle,word(p+0x430));
  if(trial==0||trial==1){
   C(!status&&sink.handle&&submissions==cue_before);handle=sink.handle;
  }else if(trial>=3&&trial<=14){
   C(status&&submissions==cue_before);
   C(gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&submissions==cue_before);
  }else{
   C(status&&submissions==cue_before&&pc==0x35fc);
   const uint32_t captured_frame=word(p+0x430);
   C(gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     word(p+0x430)==captured_frame&&submissions==cue_before&&!memcmp(&expected_random,binding->random,sizeof(expected_random)));
   if(trial==15||trial==16){
    const uint32_t old_handle=lender.handle;C(!gh_enemy_entry_abort_prefix(&lender));
    made=gh_enemy_entry_002905d0(&lender,&template->b,&template->request,0,0,&original);
    C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&lender.published&&lender.handle!=old_handle);
    expected_random=*binding->random; /* Original factory draws are separate from audio. */
    /* The reserved event retains its old source registration, not this new actor. */
    model.motion_owner=NULL;memcpy(p+0x2f4,&(uint32_t){0},4);memcpy(p+0x54a,&(uint16_t){7},2);
    motion.b.borrowed_resource_entry=(const gh_enemy_entry*)(uintptr_t)1;
    motion.b.borrowed_resource_owner=(const gh_actor_model*)(uintptr_t)1;
   }
   memcpy((uint8_t *)sample.data,header,16);
   C(!gh_actor_attached_sound_motion(&source,&motion.pending_sound,&handle,&pc)&&handle&&!pc);
  }
  if(trial<3||trial>=15){
   gh_se_voice_info info;const int16_t *prepared;size_t frames;
   C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==3&&info.program==14&&info.sample_slot==13&&info.rate==11025&&
     !gh_se_voice_pcm_view(voices,handle,&prepared,&frames)&&frames&&submissions==cue_before);
   const uint64_t prepared_hash=pcm_hash(prepared,frames);
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     submissions==cue_before+1&&submitted[cue_before].channels==1&&submitted[cue_before].frames==frames&&
     submitted[cue_before].hash==prepared_hash);
   if(!pcm_frames){pcm_frames=submitted[cue_before].frames;pcm_digest=submitted[cue_before].hash;}
   C(submitted[cue_before].frames==pcm_frames&&submitted[cue_before].hash==pcm_digest);
  }
  C(!memcmp(&expected_random,binding->random,sizeof(expected_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);
  model.motion_owner=NULL;C(!gh_actor_model_release(&model));C(!gh_enemy_entry_abort_prefix(&lender));free(p);
 }
 memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
 template->b.work->room=room;*binding->random=saved_random;gh_se_voice_destroy(voices);free(pl);free(elf);
 printf("PASS original borrowed810 literalD6->PL00 3:E offset8D80/rate11025 raw%zu/%016llX PCM%zu/%016llX; captured event survives laterclip/retired lender and newslot; transport only\n",
   raw_frames,(unsigned long long)raw_hash,pcm_frames,(unsigned long long)pcm_digest);
}
