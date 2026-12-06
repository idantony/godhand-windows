/* Actual528/52C frame37 records2/3/4 all use their real consumers. The old
 * genuine runtime227 family is the independent PCM compatibility control. */
static size_t legacy_core134_frames;
static uint64_t legacy_core134_hash;
typedef struct {gh_actor_attached_sound*source;unsigned trial,count;int16_t order[5];uint32_t handles[3];} default_core134_sink;
static gh_actor_motion_status default_core134_consumer(void*opaque,const gh_motion_sound_request*r,uint32_t*h,uint32_t*pc)
{
 default_core134_sink*s=opaque;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(r,&proof)&&!proof.source_bank&&!proof.bank&&proof.source_program==(unsigned)r->program&&!proof.variations&&!proof.source_flags);
 C(s->count<5);s->order[s->count++]=r->program;
 gh_actor_motion*m=(gh_actor_motion*)r->sequence_owner;const gh_actor_motion_invocation call=m->original_call;
 gh_motion_sound_request saved=*r,copy=*r;
 if(r->program==0x134){
  if(s->trial==3)r=&copy;
  if(s->trial==4)m->pending_sound.program=7; /* A134 record cannot mint a7 grant. */
  if(s->trial==6)m->original_call.release_previous=0;
  if(s->trial==7)m->original_call.complete=0;
  if(s->trial==8)m->original_call.candidate_offset++;
  if(s->trial==11){copy.sequence_owner=NULL;copy.sequence_record_index=0;copy.sequence_surface=0;memset(copy.sequence_record,0,12);r=&copy;}
  if(s->trial==13)m->original_call.flags^=2;
  if(s->trial==14)m->original_call.start_frame_bits=0x3f800000;
  if(s->trial==15)m->original_call.blend_frames++;
 }
 gh_actor_motion_status status=gh_actor_attached_sound_motion(s->source,r,h,pc);
 m->original_call=call;m->pending_sound=saved;
 if(!status){C(*h);unsigned index=saved.program==7?0:saved.program==0x123?1:2;s->handles[index]=*h;}
 return status;
}
static void verify_registered_default_grab134(gh_enemy_entry*entry,gh_disc*disc,
 gh_audio_registry*registry,const gh_actor_attached_sound_bindings*input,int exchanged)
{
 gh_actor_model*model=&entry->initialize.model.model;uint8_t*actor=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&(exchanged?word(actor+0x564)==0x227:gh_enemy_entry_model_is_default_counter(model)));
 const gh_object_view resource=entry->resource;const gh_actor_motion*old_owner=model->motion_owner;const gh_motion_ik_globals*old_blend=model->blend_globals;
 uint8_t*saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const int16_t room=entry->b.work->room;const uint8_t phase=entry->b.work->phase569;
 const gh_game_mt global_random=*input->random,entry_random=entry->b.init->random;
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elf_bytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const size_t mtb=word(resource.bytes+0x528),seq=word(resource.bytes+0x52c),table=seq+(resource.bytes[seq+12]|(unsigned)resource.bytes[seq+13]<<8);
 C(mtb==2385024&&seq==2395840&&word(resource.bytes+table+2*12)==0x00070025&&word(resource.bytes+table+3*12)==0x01230025&&word(resource.bytes+table+4*12)==0x01340025);
 gh_sound_span programs,sys,samples,afd,sample,tail;C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd)&&!gh_audio_sample_at(registry,0,163,&sample,&tail));
 uint8_t*descriptor=(uint8_t*)programs.data+word(programs.data+4)+0x134*48,row[48],header[16];memcpy(row,descriptor,48);memcpy(header,sample.data,16);
 uint8_t resolved[48];C(!gh_audio_get_program(registry,0,0x134,0,resolved));
 C(word(resolved)==0x01340000&&word(descriptor+4)==0x010000a3&&word(descriptor+20)==0x010e0040&&word(descriptor+40)==0xffff&&word(sample.data)==0x35460&&word(sample.data+4)==18000&&word(sample.data+8)==0x5fc080ff&&!word(sample.data+12));
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw));const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 unsigned positive=0,negative=0;
 for(unsigned trial=0;trial<16;trial++){
  if(exchanged&&trial!=0&&trial!=1&&trial!=2&&trial!=3&&trial!=5&&trial!=10)continue;
  memcpy(actor,saved,model->root.size);entry->resource=resource;model->motion_owner=NULL;
  memcpy(descriptor,row,48);memcpy((uint8_t*)sample.data,header,16);
  entry->b.work->room=trial==12?0x107:room;entry->b.work->phase569=2;
  memcpy(actor+0x2f4,&(uint32_t){0x01011d01},4);actor[0x570]=actor[0x571]=0xff;memcpy(actor+0x574,&(uint32_t){2},4);
  gh_se_mix mix;gh_se_voice_engine*voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&transport,&mix,&voices)&&!gh_se_voice_bind_external_adx(voices,disc,input->control,elf,elf_bytes)&&!gh_se_voice_bind_pitch_reference(voices,disc));
  gh_game_mt random=global_random;gh_actor_attached_sound_bindings binding=*input;binding.voices=voices;binding.random=&random;
  gh_actor_attached_sound source={0};gh_game_scene_tables geometry={0};C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  default_core134_sink sink={.source=&source,.trial=trial};gh_actor_motion motion={0};
  gh_actor_motion_bindings b={.model=model,.work=entry->b.work,.resource=resource.bytes,.resource_bytes=resource.file_extent,.sound=default_core134_consumer,.sound_context=&sink,.ik_globals=&ik};
  C(!gh_actor_motion_begin_002a8578(&motion,&b,mtb,SIZE_MAX,0));gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,mtb,seq,0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion.original_call.complete&&motion.original_call.release_previous);
  store(actor+0x430,37);store(actor+0x41c,-1);store(actor+0x444,1);store(actor+0x440,1);store(actor+0x3a8,1);store(actor+0x5a8,1);actor[0x420]|=1; /* Sound component only; no FX acknowledgment. */
  if(trial==1)memcpy((uint8_t*)sample.data,&(uint32_t){word(sample.data)+16},4);
  if(trial==2)descriptor[16]^=1;
  if(trial==5)entry->resource.source.generation++;
  const unsigned before=submissions;uint32_t pc=0;gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial==5){C(status&&pc&&!sink.handles[0]&&!sink.handles[1]&&!sink.handles[2]&&submissions==before);++negative;}
  else{
   C(sink.order[0]==7&&sink.order[1]==0x123&&sink.order[2]==0x134&&sink.handles[0]&&sink.handles[1]);
   const int bad=trial==2||trial==3||trial==4||trial==6||trial==7||trial==8||trial==11||trial==13||trial==14||trial==15;
   if(bad){if(!status||sink.handles[2])fprintf(stderr,"CORE134 bad%u exchanged%d status%u pc%X handle%u\n",trial,exchanged,status,pc,sink.handles[2]);C(status&&pc&&!sink.handles[2]&&submissions==before);++negative;}
   else{
    if(trial==1){C(status&&pc&&!sink.handles[2]);memcpy((uint8_t*)sample.data,header,16);status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);C(sink.count==4&&sink.order[3]==0x134);}
    if(status)fprintf(stderr,"CORE134 positive%u exchanged%d status%u pc%X calls%u\n",trial,exchanged,status,pc,sink.count);
    C(!status&&!pc&&sink.handles[2]&&submissions==before);
    if(trial==9){entry->resource.source.generation++;C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);entry->resource=resource;}
    if(trial==10){recorded_output_fail_once=1;C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before);}
    C(!gh_se_voice_update(voices)&&submissions==before+3);gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.handles[2],&info)&&info.native_voice&&!info.pending&&info.bank==0&&info.program==0x134&&info.sample_slot==163&&info.rate==18000);
    const recorded_voice*pcm=submitted+info.native_voice-1;C(pcm->channels==1&&pcm->rate==48000&&pcm->frames);
    if(!legacy_core134_frames){C(exchanged);legacy_core134_frames=pcm->frames;legacy_core134_hash=pcm->hash;}C(pcm->frames==legacy_core134_frames&&pcm->hash==legacy_core134_hash);
    C(!gh_se_voice_update(voices)&&submissions==before+3);++positive;
    printf("CORE134 %s MD%u trial%u sourceRAW%zu/%016llx PCM%zu/%016llx pitch%u originalMT0 real7+123+134queued\n",exchanged?"legacy227":"canonical",entry->initialize.model.occurrence,trial,raw_frames,(unsigned long long)raw_hash,pcm->frames,(unsigned long long)pcm->hash,info.pitch_q12);
   }
  }
  entry->resource=resource;memcpy(descriptor,row,48);memcpy((uint8_t*)sample.data,header,16);
  C(!memcmp(&random,&global_random,sizeof(random))&&!memcmp(&entry_random,&entry->b.init->random,sizeof(entry_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);
  /* Native fixture teardown after every sound borrower is gone. This
   * sound-only component does not acknowledge the later authored2A84A8
   * effect-table release, which requires its real306200 provider. */
  model->motion_owner=NULL;gh_se_voice_destroy(voices);
 }
 memcpy(actor,saved,model->root.size);model->motion_owner=old_owner;model->blend_globals=old_blend;entry->b.work->room=room;entry->b.work->phase569=phase;free(saved);free(elf);
 printf("PASS %s CORE134 true C1/expected-program/source %u exact legacyPCM positives/%u guards; original7/123 real callbacks, sample/source/output retry, fullMT0, no audible/live claim\n",exchanged?"legacy227":"canonical",positive,negative);
}
