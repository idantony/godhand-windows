#include "game_actor_motion_arena_md2.h"

/* CORE 01 is a separate 271D5C request after the reaction has changed.
 * Verify the queued AFD row even when the actor starts another motion. */
static int arena_critical_voice(gh_enemy_actor *enemy,gh_disc *disc,const void *elf,size_t elf_size)
{
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    uint8_t *p=model->root.bytes;
    const uint8_t power=p[0x17b4];
    const uint8_t flags_hi=p[0x3ad];
    const uint32_t saved_hp=word(p+0x17ac);
    const int twin_activation=gh_enemy_r103_twin_activation_critical(model);
    const int clamped=word(p+0x2f4)==0x0701&&!(word(p+0x548)>>16)&&power==24;
    const int lethal_fall=clamped&&model->work->room==0x100;
    const int md1=word(p+0x564)==0x203&&!lethal_fall;
    const int swing=md1&&enemy->entry.request.object_kind==0x202;
    gh_actor_motion *charge_motion=model->motion_owner==&enemy->motion.motion?&enemy->motion.motion:NULL;
    const int charge=word(p+0x564)==0x20a&&model->work->room==0x103&&
        enemy->entry.request.object_kind==0x204&&charge_motion&&charge_motion->original_call.complete&&
        !charge_motion->original_call.release_previous&&charge_motion->motion.offset==word(enemy->entry.resource.bytes+0x95c);
    const int reverse=word(p+0x564)==0x20a&&model->work->room==0x103&&
        enemy->entry.request.object_kind==0x204&&charge_motion&&charge_motion->original_call.complete&&
        charge_motion->original_call.release_previous&&charge_motion->blend_frames==3&&
        charge_motion->motion.offset==word(enemy->entry.resource.bytes+0x8fc);
    gh_actor_motion saved_charge={0};gh_actor_model saved_charge_model={0};
    uint8_t *charge_actor=NULL,*charge_parts=NULL;
    if(charge||reverse){
        saved_charge=*charge_motion;saved_charge_model=*model;
        charge_actor=malloc(model->root.size);charge_parts=malloc(model->part_count*0x220u);
        CHECK(charge_actor&&charge_parts);memcpy(charge_actor,p,model->root.size);
        for(unsigned i=0;i<model->part_count;i++)memcpy(charge_parts+i*0x220u,model->parts[i].bytes,0x220);
    }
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
    if(charge||reverse){
        for(unsigned bad=0;bad<14;bad++){
            if(!bad)charge_motion->original_call.release_previous=reverse?0:1;
            if(bad==1)charge_motion->original_call.candidate_offset+=4;
            if(bad==2)charge_motion->b.borrowed_resource_handle=1;
            if(bad==3)charge_motion->original_call.blend_frames=charge_motion->blend_frames=10;
            if(bad==4)charge_motion->original_call.start_frame_bits=charge_motion->start_frame_bits=1;
            if(bad==5)charge_motion->sequence_time++;
            if(bad==6)charge_motion->sequence_window=reverse?2:1;
            if(bad==7)charge_motion->step_dt=reverse?2:1;
            if(bad==8)charge_motion->sequence_pending=1;
            if(bad==9)p[0x16d1]^=0x10;
            if(bad==10)charge_motion->original_call.work=NULL;
            if(bad==11)charge_motion->sequence_offset=charge_motion->original_call.candidate_offset=word(enemy->entry.resource.bytes+(reverse?0x8f4:0x960));
            if(bad==12){charge_motion->sequence_time=reverse?19:16;memcpy(p+0x41c,&charge_motion->sequence_time,4);}
            if(bad==13)p[0x17bc]=1;
            /* CORE121 also serves other impacts. Check the shared birth
             * predicate directly and the domain-specific CORE01 request. */
            CHECK(reverse?!gh_actor_motion_arena_critical(charge_motion):!gh_enemy_md2_charge_critical_post(model));
            gh_voice_status refused=gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,1,0,0,
                linked_voice_probe,&env,linked_voice_draw,&random,&handle);
            if(!refused||handle||random.calls)fprintf(stderr,"charge voice mutation %u status %u handle %u calls %u\n",bad,refused,handle,random.calls);
            CHECK(refused&&!handle&&!random.calls);
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
            *charge_motion=saved_charge;memcpy(p,charge_actor,model->root.size);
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
        if(twin_activation&&trial<6){
            uint32_t refused_follow=0;
            CHECK(gh_se_voice_request_attached(voices,enemy,&refused_follow,model,-1,0,0x121,0,0,
                linked_voice_probe,&env,linked_voice_draw,&random,&refused_follow)&&!refused_follow&&!random.calls);
        }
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
    if(!md1&&((power==6&&gh_enemy_entry_model_is_r103_balcony(model))||gh_enemy_r103_leap_critical_post(model)||charge||reverse||gh_enemy_md2_heat_critical_post(model)||lethal_fall||saved_hp==(word(p+0x548)>>16)+36u||gh_enemy_r103_twin_activation_critical(model)||(power==5&&word(p+0x564)==0x227))){
        /* The separate 271DF4 request uses the existing finite CORE transport. */
        CHECK(!gh_se_voice_request_attached(voices,enemy,&follow,model,-1,0,0x121,0,0,
            linked_voice_probe,&env,linked_voice_draw,&random,&follow)&&follow&&
            !gh_se_voice_query(voices,follow,&info)&&info.pending&&info.sample_slot==147&&info.rate==20000);
    }
    if(charge||reverse){
        /* Run the real no-mirror 253DE8 C1, including original effect
         * release. Both queued CORE voices retain their C0/C1 birth resource. */
        gh_actor_motion_call fall={0};const gh_object_view *r=&enemy->entry.resource;
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&fall,charge_motion,&charge_motion->b,
            word(r->bytes+0xabc),word(r->bytes+0xac0),0,5,0,1)&&
            !gh_actor_motion_call_step_002a8578(&fall)&&fall.complete&&charge_motion->original_call.release_previous&&
            charge_motion->motion.offset==word(r->bytes+0xabc)&&charge_motion->sequence_offset==word(r->bytes+0xac0)&&
            charge_motion->blend_frames==5&&!charge_motion->flags&&follow&&!random.calls);
    }
    p[0x2f6]=1;p[0x3ad]=8;enemy->entry.resource.source.generation++;
    CHECK(gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
    if(charge||reverse)CHECK(!gh_se_voice_query(voices,follow,&info)&&info.pending&&!info.native_voice);
    enemy->entry.resource.source.generation--;
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice);
    CHECK(!gh_se_voice_update(voices)&&!random.calls);
    if(follow)CHECK(!gh_se_voice_query(voices,follow,&info)&&!info.pending&&info.native_voice);
    CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
    p[0x2f6]=0;p[0x3ad]=flags_hi;
    gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
    if(charge||reverse){
        memcpy(p,charge_actor,saved_charge_model.root.size);*model=saved_charge_model;*charge_motion=saved_charge;
        for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,charge_parts+i*0x220u,0x220);
        free(charge_parts);free(charge_actor);
        puts(reverse?"PASS registered R103 MD2 reverse C1 CORE01/121 muted voices,14 invalid reverse samples,real ABC/C1 replacement and resource-generation retry":
            "PASS registered R103 MD2 C0 charge CORE01/121 muted voices,14 invalid charge samples,real ABC/C1 replacement and resource-generation retry");
    }
    printf("PASS %03X amplified CORE01 AFD26 muted voice, changed action, %u guards and resource retry\n",word(p+0x564),swing?16:md1?12:lethal_fall?(enemy->entry.request.appearance==5?20:14):6);
    return 0;
}
