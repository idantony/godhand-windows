/* CORE 01 is a separate 271D5C request after the reaction has changed.
 * Verify the queued AFD row even when the actor starts another motion. */
static int arena_critical_voice(gh_enemy_actor *enemy,gh_disc *disc,const void *elf,size_t elf_size)
{
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    uint8_t *p=model->root.bytes;
    const uint8_t power=p[0x17b4];
    const uint8_t flags_hi=p[0x3ad];
    const uint32_t saved_hp=word(p+0x17ac);
    const int clamped=word(p+0x2f4)==0x0701&&!(word(p+0x548)>>16)&&power==24;
    const int lethal_fall=clamped&&model->work->room==0x100;
    const int md1=word(p+0x564)==0x203&&!lethal_fall;
    const int swing=md1&&enemy->entry.request.object_kind==0x202;
    gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
    gh_sound_control control={0};gh_se_mix mix;gh_se_voice_engine *voices=NULL;
    CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
        !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&
        !gh_sound_control_from_startup(&control,disc,registry)&&
        !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
        !gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc)&&
        !gh_se_voice_bind_external_adx(voices,disc,&control,elf,elf_size));
    linked_voice_environment env={0};linked_voice_random random={0};uint32_t handle=0;
    gh_se_voice_info info;
    if(lethal_fall){
        const int pursuit=enemy->entry.request.appearance==5;
        for(unsigned bad=0;bad<(pursuit?7u:4u);bad++){
            if(!bad)memcpy(p+0x17ac,&(uint32_t){25},4);
            if(bad==1)p[0x640]^=1;
            if(bad==2)p[0x564]^=1;
            if(bad==3)p[0x6ec]=1;
            if(bad==4)p[0x16c4]=6;
            if(bad==5)enemy->entry.request.flags^=0x04000000u;
            if(bad==6)p[0x1650]^=1;
            CHECK(gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,1,0,0,
                linked_voice_probe,&env,linked_voice_draw,&random,&handle)&&!handle&&!random.calls);
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
            const gh_voice_status rejected=gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,0x121,0,0,
                linked_voice_probe,&env,linked_voice_draw,&random,&handle);
            if(!rejected||handle||random.calls)fprintf(stderr,"lethal follow negative %u dep%x status%d handle%u calls%u\n",
                bad,word(p+0x564),rejected,handle,random.calls);
            CHECK(rejected&&!handle&&!random.calls);
            if(!bad)memcpy(p+0x17ac,&saved_hp,4);
            if(bad==1)p[0x640]^=1;
            if(bad==2)p[0x564]^=1;
            if(bad==3)p[0x6ec]=0;
            if(bad==4)p[0x16c4]=1;
            if(bad==5)enemy->entry.request.flags^=0x04000000u;
            if(bad==6)p[0x1650]^=1;
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
        }
    }
    if(md1){
        gh_actor_motion *motion=&enemy->motion.motion;
        const gh_actor_motion active=*motion;
        const uint32_t borrowers=model->external_borrowers;
        for(unsigned bad=0;bad<(swing?10u:6u);bad++){
            if(!bad)motion->original_call.release_previous=0;
            if(bad==1)motion->original_call.candidate_offset=++motion->sequence_offset;
            if(bad==2)motion->b.borrowed_resource_handle=1;
            if(bad==3)motion->original_call.blend_frames=motion->blend_frames=active.blend_frames+1;
            if(bad==4)motion->sequence_time=28;
            if(bad==5)p[0x17ac]=25;
            if(bad==6)model->external_borrowers=0;
            if(bad==7)p[0x1644]^=1;
            if(bad==8)--p[0x17ca];
            if(bad==9)p[0x16d5]^=0x80;
            CHECK(gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,1,0,0,
                linked_voice_probe,&env,linked_voice_draw,&random,&handle)&&!handle&&!random.calls);
            *motion=active;memcpy(p+0x17ac,&saved_hp,4);
            model->external_borrowers=borrowers;
            if(bad==7)p[0x1644]^=1;
            if(bad==8)++p[0x17ca];
            if(bad==9)p[0x16d5]^=0x80;
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
        }
    }
    for(unsigned trial=0;trial<7;trial++){
        if(trial==0)++enemy->entry.resource.source.generation;
        if(trial==1)memcpy(p+0x17ac,&(uint32_t){md1||clamped?0:saved_hp+1},4);
        if(trial==2)p[0x17b4]=12;
        if(trial==3)++p[0x2f6];
        if(trial==4)p[0x3ad]=8;
        if(trial==5)enemy->entry.published=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,1,0,0,
            linked_voice_probe,&env,linked_voice_draw,&random,&handle);
        if(trial==0)--enemy->entry.resource.source.generation;
        if(trial==1)memcpy(p+0x17ac,&saved_hp,4);
        if(trial==2)p[0x17b4]=power;
        if(trial==3)--p[0x2f6];
        if(trial==4)p[0x3ad]=flags_hi;
        if(trial==5)enemy->entry.published=1;
        if(trial<6){
            if(!status||handle||random.calls)fprintf(stderr,"amplified negative %u status%d handle%u\n",trial,status,handle);
            CHECK(status&&!handle&&!random.calls);
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
        }else{
            if(status)fprintf(stderr,"amplified voice %d pc%08x\n",status,gh_se_voice_frontier(voices));
            CHECK(!status&&handle&&!random.calls&&!gh_se_voice_query(voices,handle,&info)&&
                info.pending&&!info.native_voice&&info.sample_slot==26&&info.rate==48000);
        }
    }
    uint32_t follow=0;
    if(!md1&&(lethal_fall||saved_hp==(word(p+0x548)>>16)+36u||(power==5&&word(p+0x564)==0x227))){
        /* The separate 271DF4 request uses the existing finite CORE transport. */
        CHECK(!gh_se_voice_request_attached(voices,enemy,&follow,model,-1,0,0x121,0,0,
            linked_voice_probe,&env,linked_voice_draw,&random,&follow)&&follow&&
            !gh_se_voice_query(voices,follow,&info)&&info.pending&&info.sample_slot==147&&info.rate==20000);
    }
    p[0x2f6]=1;p[0x3ad]=8;enemy->entry.resource.source.generation++;
    CHECK(gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
    enemy->entry.resource.source.generation--;
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice);
    CHECK(!gh_se_voice_update(voices)&&!random.calls);
    if(follow)CHECK(!gh_se_voice_query(voices,follow,&info)&&!info.pending&&info.native_voice);
    CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
    p[0x2f6]=0;p[0x3ad]=flags_hi;
    gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
    printf("PASS %03X amplified CORE01 AFD26 muted voice, changed action, %u guards and resource retry\n",word(p+0x564),swing?16:md1?12:lethal_fall?(enemy->entry.request.appearance==5?20:14):6);
    return 0;
}
