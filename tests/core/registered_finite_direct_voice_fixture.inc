#include "se_pitch.h"
/* Genuine direct platform requests: no manufactured SEQ provenance or AI gate.
 * The existing recorded native transport never opens an audible device. */
static void check_registered_finite_direct_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_se_voice_engine *voices,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables)
{
 gh_se_mix mix;gh_se_voice_engine *isolated;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&isolated)&&!gh_se_voice_bind_pitch_reference(isolated,disc));
 gh_se_pitch_reference expected_pitch={0};C(!gh_se_pitch_load_reference(&expected_pitch,disc));
 gh_actor_attached_sound_bindings local_binding=*binding;local_binding.voices=isolated;binding=&local_binding;voices=isolated;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model));
 const unsigned dependency=word(actor+0x564);C(dependency==0x200||dependency==0x203);
 int32_t bank=-1;C(!gh_enemy_se_resolve_002cb418(entry->b.banks,(int32_t)dependency,&bank)&&bank==7);
 for(unsigned selected=8;selected<=9;++selected){
 size_t ses_bytes;uint8_t *ses=read_file(disc,dependency==0x203?"se/em03.ses":"se/em00.ses",&ses_bytes);
 check_original_ses_row(registry,ses,ses_bytes,(int16_t)bank,(int16_t)selected);free(ses);
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,(int16_t)bank,&programs,&sys,&samples,&afd));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+selected*48,row[48],header[16];
 const unsigned sample_slot=descriptor[4]|(unsigned)descriptor[5]<<8;
 C(!gh_audio_sample_at(registry,(int16_t)bank,(int16_t)sample_slot,&sample,&tail));
 memcpy(row,descriptor,48);memcpy(header,sample.data,16);
 C(descriptor[32]==0x45&&descriptor[34]==1&&word(descriptor+36)==0x400&&word(sample.data+4)==11025&&word(sample.data+8)==0x5fcb80ff);
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);
 const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const int16_t room=entry->b.work->room;const gh_model_view script=model->script;
 const size_t extent=entry->resource.file_extent;const gh_game_mt saved_random=*binding->random;
 gh_game_mt initial,expected;
 for(uint32_t seed=1;;++seed){uint32_t first,second;gh_game_mt_seed_0030f2b0(&initial,seed);expected=initial;
  C(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&second));
  if((first&1u)==selected-8&&(second&1u)==selected-8)break;
 }
 const uint32_t ac=binding->control->flags_ac,b0=binding->control->flags_b0;
 for(unsigned trial=0;trial<20;++trial){
  *binding->random=initial;expected=initial;
  memcpy(actor,saved,model->root.size);model->native_identity=model;model->script=script;entry->published=1;
  entry->resource.file_extent=extent;memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
  entry->b.work->room=trial==1?0x107:0x105;
  memcpy(actor+0x2f4,&(uint32_t){trial==1?0x03021400:0x0102},4);
  memcpy(actor+0x548,&(uint32_t){trial==1?37u<<16:74},4);store(actor+0x5a8,1);
  const uint32_t hp=word(actor+0x548);
  binding->control->flags_ac&=~0x04000000u;binding->control->flags_b0&=~0x04000000u;
  if(trial==6)model->native_identity=NULL;if(trial==7)entry->published=0;
  if(trial==8)entry->resource.file_extent=0x40;if(trial==9)model->script.bytes++;
  if(trial==10)descriptor[0x20]=0x85;if(trial==13)memcpy((uint8_t *)sample.data+12,&(uint32_t){1},4);
  if(trial==14){descriptor[0x18]=0;descriptor[0x19]=0x80;descriptor[0x1a]=0xff;descriptor[0x1b]=0x7f;}
  if(trial==15)descriptor[0x25]=0x80;if(trial==16)memcpy((uint8_t *)sample.data+4,&(uint32_t){999},4);
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  gh_motion_sound_request request={.model=model,.actor=&entry->object.view,.bank=1,.program=8,
    .argument7=trial==11,.argument8=trial==12};
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  const uint8_t encoded_first=tail.data[0];
  if(trial==18)((uint8_t *)tail.data)[0]=0xf0; /* Unavailable codec leaf, originalmetadata remains fixed. */
  gh_actor_motion_status status=trial==17?registry_motion(source,&request,&handle,&pc):
    gh_actor_attached_sound_motion(source,&request,&handle,&pc);
  if(trial!=6&&trial!=11&&trial!=12){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==selected-8);}
  if(trial==18){
   C(status&&!handle&&pc==0x35fc&&!memcmp(&expected,binding->random,sizeof(expected))&&model->sound_borrowers==1);
   ((uint8_t *)tail.data)[0]=encoded_first;
   C(!gh_actor_attached_sound_motion(source,&request,&handle,&pc)&&!pc&&handle&&
     !memcmp(&expected,binding->random,sizeof(expected)));status=GH_ACTOR_MOTION_OK;
  }
  if(trial>=6&&trial<18){
   if(!status||handle)fprintf(stderr,"FINITE DIRECT trial%u status%u pc%08X handle%u\n",trial,status,pc,handle);
   C(status&&!handle&&submissions==before);
  }else{
   if(status)fprintf(stderr,"FINITE DIRECT positive dep%X trial%u status%u pc%08X\n",dependency,trial,status,pc);
   C(!status&&!pc&&handle&&model->sound_borrowers==1);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==bank&&info.program==(int16_t)selected&&info.sample_slot==sample_slot&&info.rate==11025&&submissions==before);
   uint32_t duplicate=99,draw;C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==selected-8);
   C(!gh_actor_attached_sound_motion(source,&request,&duplicate,&pc)&&!duplicate&&!pc&&model->sound_borrowers==1);
   memcpy(actor+0x2f4,&(uint32_t){0x00011500},4); /* Deferred PCM is not an AI re-entry. */
   if(trial==2)memcpy((uint8_t *)sample.data,&(uint32_t){word(header)+16},4);
   if(trial==3)entry->resource.file_extent--;if(trial==4)entry->published=0;if(trial==5)descriptor[16]^=1;
   if(trial>=2&&trial<=5){C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
      !(binding->control->flags_ac&0x04000000u)&&!(binding->control->flags_b0&0x04000000u));
    memcpy((uint8_t *)sample.data,header,16);entry->resource.file_extent=extent;entry->published=1;memcpy(descriptor,row,48);
   }
   int low=(int16_t)(row[24]|(unsigned)row[25]<<8),high=(int16_t)(row[26]|(unsigned)row[27]<<8);
   int16_t offset;uint16_t pitch;
   C(!gh_se_pitch_choose_0037d760(&expected_pitch,(int16_t)low,(int16_t)high,&offset)&&
     !gh_se_pitch_q12_000038e4(&expected_pitch,offset,11025,&pitch));
   if(trial==19){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before&&
      !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&info.pitch_q12==pitch);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&info.pitch_q12==pitch&&
     submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>raw_frames&&submitted[before].hash&&
     (binding->control->flags_ac&binding->control->flags_b0&0x04000000u));
   printf("FINITE DIRECT registeredMD%u dep%X selected%u sample%u raw%zu/%016llX submitted%zu/%016llX pitch%u flags40+SEH1C5 trial%u\n",
     entry->initialize.model.occurrence,dependency,selected,sample_slot,raw_frames,(unsigned long long)raw_hash,submitted[before].frames,
     (unsigned long long)submitted[before].hash,(unsigned)pitch,trial);
  }
  C(!memcmp(&expected,binding->random,sizeof(expected))&&word(actor+0x548)==hp);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(actor,saved,model->root.size);entry->b.work->room=room;memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
 binding->control->flags_ac=ac;binding->control->flags_b0=b0;*binding->random=saved_random;free(saved);
 }
 gh_se_voice_destroy(isolated);
 puts("PASS common direct finite PCM actualMD0/MD1 selected8/9, no fabricatedSEQ/AI/room/HP gate; duplicate and four transactional deferred failures restored once,12 domain/owner exclusions; original descriptor birth draws and independent pitch-reference progression preserved, no HP change");
}
