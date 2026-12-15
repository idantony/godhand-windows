/* Shared by the registered EM04 twins and MD2 clips. Keep the actual
 * registry, DVD jobs and bank resolver alive until all PCM is released. */
typedef struct {
 gh_audio_registry *registry;gh_audio_output *output;
 gh_se_mix mix;gh_sound_control control;gh_se_voice_engine *voices;
 gh_heap *heap;gh_dvd_jobs jobs;gh_enemy_se_banks *banks;
} r103_md2_voice_rig;

static int r103_md2_voice_open(r103_md2_voice_rig *rig,gh_disc *disc,const gh_actor_model *model)
{
 int32_t native;gh_dvd_jobs_init(&rig->jobs,disc);
 CHECK(!gh_audio_registry_create(&rig->registry)&&!gh_audio_startup_load(rig->registry,disc)&&
  !gh_sound_control_from_startup(&rig->control,disc,rig->registry)&&!gh_heap_create(8*1024*1024,&rig->heap)&&
  !gh_audio_output_create(&rig->output,&native)&&!gh_audio_output_set_gain(rig->output,0)&&
  !gh_se_mix_boot_defaults_002c9e78(&rig->mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(rig->registry,rig->output,&rig->mix,&rig->voices)&&
  !gh_se_voice_bind_pitch_reference(rig->voices,disc));
 const gh_enemy_se_bindings binding={.control=&rig->control,.registry=rig->registry,.disc=disc,
  .dvd=&rig->jobs,.default_heap=rig->heap,.room_heap=rig->heap,.voices=rig->voices};
 CHECK(!gh_enemy_se_banks_from_startup(&binding,&rig->banks));
 gh_boot_work loading=*model->work;memset((uint8_t *)&loading+0x5e4,0,4);
 const int twin=word(model->root.bytes+0x564)==0x215;
 const int dependencies[]={twin?0x214:0x200,0x203,0x20a};int32_t bank=-1;
 for(unsigned i=0;i<(twin?1u:3u);i++){
  int ready=0;
  CHECK(!gh_enemy_se_request_002cb278(rig->banks,&loading,dependencies[i],&bank)&&bank>0);
  for(unsigned n=0;n<32&&!ready;n++)CHECK(!gh_dvd_pump(&rig->jobs)&&
   !gh_enemy_se_banks_update_002cf440(rig->banks)&&!gh_enemy_se_ready_002cb778(rig->banks,bank,&ready));
  CHECK(ready);
 }
 CHECK(bank==(twin?1:8));return 0;
}

static int r103_md2_voice_close(r103_md2_voice_rig *rig)
{
 CHECK(!gh_enemy_se_banks_destroy(rig->banks)&&!gh_heap_used(rig->heap)&&!gh_heap_destroy(rig->heap));
 gh_se_voice_destroy(rig->voices);gh_audio_output_destroy(rig->output);gh_audio_registry_destroy(rig->registry);
 return 0;
}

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
