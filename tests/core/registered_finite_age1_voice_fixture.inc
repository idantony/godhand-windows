/* qa7261: real R304 EM0B stamp8/dep200/app25 own43C/440, frame3 local16.
 * The recording backend proves PCM submission, never audible playback. */
#include "game_actor_motion_call.h"
#include "se_pitch.h"
static gh_actor_motion_status age1_release_original_effect(void*context,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*pc)
{
 unsigned slot=0;gh_effect_status status=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);return status?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static void check_registered_finite_age1_voice(gh_disc*disc,gh_heap*heap,
 gh_enemy_se_banks*banks,gh_audio_registry*registry,gh_se_voice_engine*voices,
 const gh_actor_attached_sound_bindings*binding,gh_boot_work*work)
{
 gh_se_mix mix;gh_se_voice_engine*isolated;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&transport,&mix,&isolated)&&!gh_se_voice_bind_pitch_reference(isolated,disc));
 gh_actor_attached_sound_bindings private_binding=*binding;private_binding.voices=isolated;binding=&private_binding;voices=isolated;
 const uint32_t ac=binding->control->flags_ac,b0=binding->control->flags_b0;
 const size_t baseline=gh_heap_used(heap);C(binding->work==work);const int16_t old_room=work->room;
 const uint8_t old_phase=work->phase569;const uint32_t sound_flags=word((uint8_t*)work+0x5e4);
 size_t rn,en;uint8_t*raw=read_file(disc,"st3/r304.dat",&rn),*em=read_file(disc,"em/em0b.dat",&en);
 C(en==5366464&&word(em+0x43c)==0x211f40&&word(em+0x440)==0x2147c0);
 const uint8_t*seq=em+word(em+0x440);C(!memcmp(seq,"SEQ\0",4)&&seq[14]==1&&!memcmp(seq+32,(uint32_t[]){0x00100003,0,1},12));
 gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(raw,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_game_prepare prepare={0};gh_room_state room;uint8_t state=0,stop=0;gh_em_scene_placements placement={.stop_flag=&stop};int loaded;
 work->room=0x304;work->phase569=2;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x304,&state)&&!gh_room_state_select_002bebc8(&prepare,0x304,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placement,&room,&ems,work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request;unsigned row=0;for(;row<64;++row){int spawn;int16_t saved;uint32_t pc=0;C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&saved,&pc));if(spawn&&request.entry_number==8)break;}
 C(row<64&&request.object_kind==0x20b&&request.dependency_kind==0x200&&request.appearance==25);
 gh_room_pools pools={0};gh_game_scene_tables tables={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap)&&!gh_scene_actors_0012e670(&tables,&bundle));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));int added;
 C(!gh_game_objects_add_pinned_001fece0(local,0x20b,em,en,&added)&&added&&!gh_game_objects_set_file_extent(local,0x20b,em,en));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save));
 uint8_t scenario=0,serial=0;uint32_t fog=0;gh_enemy_entry entry={0};gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=local,.work=work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.banks=banks,.policy=GH_STATIC_BINARY32_REFERENCE};
 memcpy((uint8_t*)work+0x5e4,&(uint32_t){sound_flags|0x20000000u},4);int original;
 C(gh_enemy_entry_002905d0(&entry,&eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.published);
 memcpy((uint8_t*)work+0x5e4,&sound_flags,4);gh_actor_model*model=&entry.initialize.model.model;uint8_t*a=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&entry.initialize.model.occurrence==0&&model->part_count==30);
 int32_t bank=-1;C(!gh_enemy_se_resolve_002cb418(banks,0x200,&bank)&&bank>0);
 size_t ses_size;uint8_t*ses=read_file(disc,"se/em00.ses",&ses_size);check_original_ses_row(registry,ses,ses_size,(int16_t)bank,16);free(ses);
 gh_sound_span programs,sys,samples,afd,sample,tail;C(!gh_audio_bank_views(registry,(int16_t)bank,&programs,&sys,&samples,&afd)&&!gh_audio_sample_at(registry,(int16_t)bank,12,&sample,&tail));
 uint8_t*descriptor=(uint8_t*)programs.data+word(programs.data+4)+16u*48;uint8_t saved_descriptor[48],saved_sample[16];memcpy(saved_descriptor,descriptor,48);memcpy(saved_sample,sample.data,16);
 C(word(descriptor+32)==0x00010085&&word(descriptor+36)==0x400&&word(sample.data)==0x131a0&&word(sample.data+4)==11025&&word(sample.data+8)==0x5fcb80ff);
 gh_adpcm_pcm decoded={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&decoded)&&decoded.frames==24780);const uint64_t raw_hash=pcm_hash(decoded.samples,decoded.frames);gh_audio_pcm_release(&decoded);
 uint8_t*saved_actor=malloc(model->root.size);C(saved_actor);memcpy(saved_actor,a,model->root.size);const gh_object_view resource=entry.resource;const gh_model_view script=model->script;
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elf_bytes);gh_motion_ik_globals ik={0};C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 size_t core_bytes;uint8_t*core=read_file(disc,"etc/core.dat",&core_bytes),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(core&&esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,&bundle));
 gh_effect_release_bindings effect_storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_se_pitch_reference expected_pitch={0};C(!gh_se_pitch_load_reference(&expected_pitch,disc));
 const gh_game_mt random=*binding->random,entry_random=init->random;unsigned positives=0,negatives=0;
 for(unsigned trial=0;trial<11;++trial){
  memcpy(a,saved_actor,model->root.size);entry.resource=resource;model->script=script;entry.published=1;model->native_identity=model;model->motion_owner=NULL;
  memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t*)sample.data,saved_sample,16);work->room=0x304;
  memcpy(a+0x2f4,&(uint32_t){0x00010100},4);store(a+0x5a8,1);a[0x420]|=1;
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  square4_sequence_sound sink={.source=&source,.require_registered_proof=trial<6,.check_fixed_duplicate=trial==0};
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},frame_before=frame;
  gh_actor_motion motion={0};gh_actor_motion_call call={0};const gh_actor_motion_bindings mb={.model=model,.resource=em,.resource_bytes=en,.work=work,.ik_globals=&ik,.effect=age1_release_original_effect,.context=&effect_storage,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame};
  gh_actor_motion_status initial=gh_actor_motion_begin_initial_00157568(&motion,&mb,word(em+0x98),word(em+0x9c));if(initial)fprintf(stderr,"R304 initial status%d pc%X detail%u stage%u\n",initial,motion.frontier,motion.detail,motion.stage);C(!initial);
  gh_actor_motion_status selected=gh_actor_motion_call_open_002a8578(&call,&motion,&mb,word(em+0x43c),word(em+0x440),0);if(!selected)selected=gh_actor_motion_call_step_002a8578(&call);if(selected)fprintf(stderr,"R304 C1 status%d pc%X stage%u oldSEQ%zX\n",selected,call.frontier,call.stage,motion.sequence_offset);C(!selected&&call.complete&&motion.original_call.complete);
  if(trial==6)descriptor[0x20]=0xa5;if(trial==7)memcpy((uint8_t*)sample.data+4,&(uint32_t){999},4);if(trial==8)model->script.bytes++;
  if(trial==9)descriptor[0x22]=2;if(trial==10)entry.resource.source.generation++;
  const unsigned submitted_before=submissions;uint32_t pc=0;gh_actor_motion_status status=0;
  for(unsigned tick=0;tick<3&&!status;++tick){int ended=0;C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);}
  if(trial>=6){C(status&&!sink.handle&&submissions==submitted_before);const gh_frame_random paused=frame;C(gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(&paused,&frame,sizeof(frame)));negatives++;}
  else{
   if(status)fprintf(stderr,"R304 age1 trial%u status%d pc%X calls%u\n",trial,status,pc,sink.calls);
   C(!status&&sink.handle&&sink.calls==1&&motion.motion.offset==0x211f40&&motion.sequence_offset==0x2147c0);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&info.program==16&&info.bank==bank&&info.sample_slot==12&&info.rate==11025);
   const int16_t*prepared=NULL;size_t frames=0;C(gh_se_voice_pcm_view(voices,sink.handle,&prepared,&frames)==GH_VOICE_UNSUPPORTED&&!info.pitch_q12);
   if(trial==1)memcpy((uint8_t*)sample.data,&(uint32_t){0x131b0},4);if(trial==2)entry.resource.source.generation++;if(trial==3)entry.published=0;if(trial==4)entry.resource.file_extent--;
   if(trial>=1&&trial<=4){C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==submitted_before);memcpy((uint8_t*)sample.data,saved_sample,16);entry.resource=resource;entry.published=1;}
   /* Pending playback keeps the registered source, independently of later AI/C1. */
   if(trial==5){memcpy(a+0x2f4,&(uint32_t){0x0102},4);model->motion_owner=NULL;work->room=0x107;}
   int16_t offset;uint16_t pitch;C(!gh_se_pitch_choose_0037d760(&expected_pitch,-200,100,&offset)&&!gh_se_pitch_q12_000038e4(&expected_pitch,offset,11025,&pitch));
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&!info.pending&&info.pitch_q12==pitch&&submissions==submitted_before+1&&submitted[submitted_before].frames>24780&&submitted[submitted_before].hash);
   printf("R304 age1 nativePCM trial%u frames%zu hash%016llX pitch%u\n",trial,submitted[submitted_before].frames,(unsigned long long)submitted[submitted_before].hash,(unsigned)pitch);
   positives++;
  }
  entry.resource=resource;entry.published=1;model->script=script;model->native_identity=model;model->motion_owner=&motion;memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t*)sample.data,saved_sample,16);
  C(!memcmp(&random,binding->random,sizeof(random))&&!memcmp(&entry_random,&init->random,sizeof(entry_random))&&!memcmp(&frame,&frame_before,sizeof(frame)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);model->motion_owner=NULL;
 }
 memcpy(a,saved_actor,model->root.size);model->motion_owner=NULL;entry.resource=resource;model->script=script;free(saved_actor);work->room=0x304;
 C(!gh_enemy_entry_abort_prefix(&entry));gh_game_objects_destroy(local);gh_game_objects_destroy(global);free(init);C(!gh_game_room_pools_release(&pools)&&!gh_scene_actors_reset_0012e800(&tables));free(em);free(raw);free(elf);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);
 work->room=old_room;work->phase569=old_phase;binding->control->flags_ac=ac;binding->control->flags_b0=b0;gh_se_voice_destroy(isolated);C(gh_heap_used(heap)==baseline);
 printf("PASS realR304 EM0B/stamp8 own43C C1/frame3 literal16 flags85/age1:raw24780/%016llX,%uPCM submissions/%u birth rejects,pending-source retries,duplicate suppression/noMT/scopedzeroheap; no audible claim\n",(unsigned long long)raw_hash,positives,negatives);
}
