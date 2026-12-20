#include "registered_reaction_voice_rig.inc"

static int registered_em15_combo_voice(gh_enemy_actor *enemy,gh_disc *disc)
{
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_actor_model *model=motion->b.model;uint8_t *p=model->root.bytes;
    gh_actor_motion saved_motion=*motion;uint8_t saved[0x1980];memcpy(saved,p,sizeof(saved));
    gh_actor_motion_call call;linked_sequence_capture observed;
    const gh_motion_sound_request *request;gh_motion_sound_request forged;
    linked_voice_environment environment={0};gh_se_voice_info info;
    for(unsigned high=0;high<2;high++){
        /* The second twin's 21FF40 combo authors four direct 5s before 6.
         * Walk both real SEQs and drain the pending voice after each cue. */
        *motion=saved_motion;memcpy(p,saved,sizeof(saved));
        memcpy(p+0x2f4,&(uint32_t){0x11600},4);memcpy(p+0x570,&(uint16_t){0xffff},2);
        motion->sequence_valid=0;call=(gh_actor_motion_call){0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
            word(enemy->entry.resource.bytes+0x138),word(enemy->entry.resource.bytes+(high?0x140:0x13c)),
            0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
        r103_md2_voice_rig rig={0};
        CHECK(!r103_md2_voice_open(&rig,disc,model));
        gh_se_voice_engine *voices=rig.voices;
        int32_t bank=-1;
        CHECK(!gh_enemy_se_resolve_002cb418(rig.banks,0x215,&bank)&&bank==1);
        observed=(linked_sequence_capture){0};
        motion->b.sound=pause_linked_sequence;motion->b.sound_context=&observed;
        unsigned count=0;
        for(unsigned frame=0;frame<120&&(count<6||observed.accepted_voice);frame++){
            uint32_t pc=0;int end=0;
            /* A high-rank sample can cross the CORE swing and a local
             * cue together. Resume the first before reading the second. */
            const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
                *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&end,&pc);
            if(observed.accepted_voice){
                observed.accepted_voice=0;
                CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
            }
            if(!status)continue;
            request=observed.request;
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&request==&motion->pending_sound);
            const unsigned local=request->bank,program=request->program;
            CHECK(local?program==(count<4?5:6):(count==5?program==0x84:(program==0xaa||program==0x85)));
            uint32_t key=0;linked_voice_random draws={0};
            if(local){
                forged=*request;forged.sequence_record[0]^=1;
                CHECK(gh_se_voice_request_attached_sequence_resolved(voices,enemy,&key,model,-1,local,program,0,0,
                    linked_voice_probe,&environment,linked_voice_draw,&draws,&key,&forged,rig.banks)&&!key&&!draws.calls);
            }
            const gh_voice_status result=gh_se_voice_request_attached_sequence_resolved(voices,enemy,&key,model,-1,
                local,program,0,0,linked_voice_probe,&environment,linked_voice_draw,&draws,&key,request,rig.banks);
            if(result)fprintf(stderr,"combo16 voice %u/%u count%u error%u pc%08X\n",local,program,count,result,gh_se_voice_frontier(voices));
            CHECK(!result&&key&&!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,key,&info)&&
                info.native_voice&&info.frames&&!info.pending);
            if(local){
                CHECK(!draws.calls&&info.program==(int)program&&info.sample_slot==program-1);
            }
            if(local||program==0x84)count++;
            observed.accepted_program=program;observed.accepted_voice=key;observed.request=NULL;
        }
        CHECK(count==6&&!observed.accepted_voice);
        CHECK(!r103_md2_voice_close(&rig));
    }
    *motion=saved_motion;memcpy(p,saved,sizeof(saved));
    return 0;
}

/* Isolated audio component: real R103 EM04 MD0 registration and original
 * 528 C1/SEQ records. This does not acknowledge the authored FX records. */
static int registered_r103_escape_counter_voices(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned stamp)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&
  gh_enemy_entry_model_is_r103_balcony(live.model));
 gh_enemy_entry *entry=&live.enemy202->entry;gh_actor_model *model=live.model;
 const gh_actor_motion *old_owner=model->motion_owner;const gh_motion_ik_globals *old_blend=model->blend_globals;
 const gh_object_view resource=entry->resource;const gh_enemy_request request=entry->request;
 const gh_model_view script=model->script;const gh_game_mt mt=init->random;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,p,actor->view.size);
 CHECK(resource.kind==0x204&&!entry->initialize.model.occurrence&&
  word(resource.bytes+0x528)==2631104&&word(resource.bytes+0x52c)==2641920);
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model)&&
  !gh_se_voice_bind_external_adx(rig.voices,disc,&rig.control,elf,elf_bytes));
 gh_motion_ik_globals ik={0};CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 memcpy(p+0x2f4,&(uint32_t){0x01011d01},4);p[0x570]=p[0x571]=0xff;
 memcpy(p+0x574,&(uint32_t){2},4);
 linked_sequence_capture observed={0};gh_actor_motion motion={0};
 const gh_actor_motion_bindings binding={.model=model,.work=entry->b.work,.resource=resource.bytes,
  .resource_bytes=resource.file_extent,.ik_globals=&ik,.sound=pause_linked_sequence,.sound_context=&observed};
 CHECK(!gh_actor_motion_begin_002a8578(&motion,&binding,word(resource.bytes+0x528),SIZE_MAX,0));
 gh_actor_motion_call c1={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&c1,&motion,&binding,
  word(resource.bytes+0x528),word(resource.bytes+0x52c),0,0,0,1)&&
  !gh_actor_motion_call_step_002a8578(&c1)&&c1.complete&&motion.original_call.release_previous);
 /* Original sound records2/3/4 share frame37. Record1 is COREB4@90. */
 const unsigned programs[]={7,0x123,0x134,0xb4};uint32_t keys[4]={0};
 linked_voice_environment environment={0};linked_voice_random random={0};uint32_t pc=0;
 memcpy(p+0x430,&(float){37},4);memcpy(p+0x41c,&(float){-1},4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x440,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 p[0x420]|=1; /* Sound-only invocation, not a successful FX consumer. */
 for(unsigned i=0;i<4;i++){
  if(i==3){
   CHECK(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc));
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,entry)&&!model->sound_borrowers);
   observed=(linked_sequence_capture){0};memcpy(p+0x430,&(float){90},4);
  }
  CHECK(gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x2cba48&&observed.request==&motion.pending_sound);
  if(i&&i!=3)CHECK(!gh_se_voice_abort_attached_owner(rig.voices,entry)&&!model->sound_borrowers);
  const gh_motion_sound_request *cue=observed.request;gh_sequence_sound_proof proof;
  CHECK(!cue->bank&&cue->program==(int)programs[i]&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
   !proof.source_bank&&!proof.bank&&proof.source_program==programs[i]&&!proof.source_flags&&!proof.variations);
  if(!i){
   for(unsigned bad=0;bad<10;bad++){
    const gh_actor_motion_invocation call=motion.original_call;const gh_motion_sound_request pending=motion.pending_sound;
    gh_motion_sound_request copy=*cue;const gh_motion_sound_request *candidate=cue;
    int part=-1;
    if(bad==0)motion.original_call.release_previous=0;
    if(bad==1)motion.original_call.complete=0;
    if(bad==2)motion.original_call.candidate_offset++;
    if(bad==3)entry->resource.source.generation++;
    if(bad==4)candidate=&copy;
    if(bad==5)model->script.bytes++;
    if(bad==6)entry->request.object_kind=0x202;
    if(bad==7)entry->resource.kind=0x202;
    if(bad==8)part=0;
    if(bad==9)motion.pending_sound.program=0x134; /* A7 record cannot certify134. */
    uint32_t rejected=0;
    CHECK(gh_se_voice_request_attached_sequence_resolved(rig.voices,entry,&keys[i],model,part,0,
     candidate->program,0,0,linked_voice_probe,&environment,linked_voice_draw,&random,&rejected,candidate,rig.banks)&&!rejected);
    motion.original_call=call;motion.pending_sound=pending;entry->resource=resource;
    entry->request=request;model->script=script;
    CHECK(!gh_se_voice_abort_attached_owner(rig.voices,entry)&&!model->sound_borrowers&&!random.calls&&
     !memcmp(&mt,&init->random,sizeof(mt)));
   }
   uint32_t direct=0;
   CHECK(gh_se_voice_request_attached(rig.voices,entry,&keys[i],model,-1,0,7,0,0,
    linked_voice_probe,&environment,linked_voice_draw,&random,&direct)&&!direct);
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,entry)&&!model->sound_borrowers);
  }
  const gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(rig.voices,entry,&keys[i],model,-1,0,
   cue->program,0,0,linked_voice_probe,&environment,linked_voice_draw,&random,&keys[i],cue,rig.banks);
  if(status)fprintf(stderr,"R103 counter sound program%X status%u pc%X\n",programs[i],status,gh_se_voice_frontier(rig.voices));
  CHECK(!status&&keys[i]&&!random.calls&&!memcmp(&mt,&init->random,sizeof(mt)));
  gh_se_voice_info info;CHECK(!gh_se_voice_query(rig.voices,keys[i],&info)&&info.pending&&!info.native_voice);
  if(i==0||i==2){
   entry->resource.source.generation++;
   CHECK(gh_se_voice_update(rig.voices)==GH_VOICE_UNSUPPORTED&&
    !gh_se_voice_query(rig.voices,keys[i],&info)&&info.pending&&!info.native_voice);
   entry->resource=resource;
  }
  /* A queued clip keeps its certified source when the actor advances to
   * the next selector before actual backend submission. */
  memcpy(p+0x2f4,&(uint32_t){0xd01},4);
  CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,keys[i],&info)&&
   info.native_voice&&!info.pending&&!info.bank&&info.program==(int)programs[i]&&info.frames&&
   !random.calls&&!memcmp(&mt,&init->random,sizeof(mt)));
  if(!i)CHECK(info.sample_slot==20&&info.rate==48000&&info.frames==225044);
  else{
   gh_sound_span sample,tail;uint8_t row[48];
   CHECK(!gh_audio_get_program(rig.registry,0,(int16_t)programs[i],0,row)&&
    !gh_audio_sample_at(rig.registry,0,(int16_t)(row[4]|(unsigned)row[5]<<8),&sample,&tail)&&
    info.sample_slot==(unsigned)(row[4]|(unsigned)row[5]<<8)&&info.rate==word(sample.data+4));
  }
  memcpy(p+0x2f4,&(uint32_t){0x01011d01},4);
  observed.accepted_program=cue->program;observed.accepted_voice=keys[i];observed.request=NULL;
 }
 CHECK(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_se_voice_abort_attached_owner(rig.voices,entry)&&!model->sound_borrowers&&!r103_md2_voice_close(&rig));
 model->motion_owner=old_owner;model->blend_globals=old_blend;entry->resource=resource;entry->request=request;
 model->script=script;memcpy(p,saved,actor->view.size);free(saved);
 printf("PASS real R103 counter528 originalSEQ CORE7/123/134 at37+B4 at90, real muted PCM,11 malformed/direct refusals, source-generation retry, queued selector change, MT0\n");
 return 0;
}
