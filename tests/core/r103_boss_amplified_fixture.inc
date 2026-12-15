/* CORE 01 is a separate 271D5C request after the reaction has changed.
 * Verify the queued AFD row even when the actor starts another motion. */
static int em14_critical_voice(gh_enemy_actor *enemy,gh_disc *disc,const void *elf,size_t elf_size)
{
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    uint8_t *p=model->root.bytes;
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
    for(unsigned trial=0;trial<7;trial++){
        if(trial==0)++enemy->entry.resource.source.generation;
        if(trial==1)++p[0x17ac];
        if(trial==2)p[0x17b4]=12;
        if(trial==3)++p[0x2f6];
        if(trial==4)p[0x3ad]=8;
        if(trial==5)enemy->entry.published=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,1,0,0,
            linked_voice_probe,&env,linked_voice_draw,&random,&handle);
        if(trial==0)--enemy->entry.resource.source.generation;
        if(trial==1)--p[0x17ac];
        if(trial==2)p[0x17b4]=24;
        if(trial==3)--p[0x2f6];
        if(trial==4)p[0x3ad]=9;
        if(trial==5)enemy->entry.published=1;
        if(trial<6){
            CHECK(status&&!handle&&!random.calls);
            CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
        }else{
            if(status)fprintf(stderr,"amplified voice %d pc%08x\n",status,gh_se_voice_frontier(voices));
            CHECK(!status&&handle&&!random.calls&&!gh_se_voice_query(voices,handle,&info)&&
                info.pending&&!info.native_voice&&info.sample_slot==26&&info.rate==48000);
        }
    }
    p[0x2f6]=1;p[0x3ad]=8;enemy->entry.resource.source.generation++;
    CHECK(gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
    enemy->entry.resource.source.generation--;
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice);
    CHECK(!gh_se_voice_update(voices)&&!random.calls);
    CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
    p[0x2f6]=0;p[0x3ad]=9;
    gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
    puts("PASS EM14 amplified CORE01 AFD26 muted voice, changed action, six guards and resource retry");
    return 0;
}

/* 21FD50 binds EM14 row 1B24. The next published Give12 arrives
 * while its real sequence has the amplified bit set. */
static int registered_em14_amplified(gh_enemy_ems *owner,gh_game_init_state *init,
    gh_disc *disc,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects,unsigned stamp)
{
    gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
    const gh_actor_motion *old_owner=live.model->motion_owner;
    const gh_object_view resource=entry->resource;
    gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*pre=malloc(n);
    uint8_t *parts=malloc((size_t)live.model->part_count*0x220);CHECK(saved&&bound&&pre&&parts);
    memcpy(saved,p,n);const gh_game_mt random=init->random;
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
    uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    memcpy(p+0x2f4,&(uint32_t){0x1600},4);p[0x17c3]=0;
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x1b24),
        word(resource.bytes+0x1b28),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;memcpy(p+0x430,&(float){15},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        word(p+0x430)==0x41800000u&&(word(p+0x3ac)&0xffffu)==0x900);
    gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
    memcpy(p+0x548,&(uint32_t){541u<<16|621},4);memset(p+0x54c,0,4);
    memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
    memcpy(p+0x760,&(uint32_t){0x3ccb0100},4);
    memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x770,0,4);memset(p+0x17ca,0,6);
    memset(p+0x17a4,0,8);p[0x17b9]=p[0x17bb]=p[0x17bd]=1;p[0x17ba]=2;p[0x17bc]=0;
    init->hitarea_native->last_hit_actors[body->index]=&player;
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(bound,p,n);const gh_actor_motion issued=*m;
    for(unsigned trial=stamp?14:0;trial<(stamp?15u:16u);trial++){
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        memcpy(body->bytes+0x4c,&(uint32_t){trial==1?11:12},4);
        if(trial==2)m->original_call.release_previous=0;
        if(trial==3)m->original_call.blend_frames=m->blend_frames=3;
        if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b84);
        if(trial==5)entry->resource.source.generation++;
        if(trial==6)p[0x2f7]=1;
        if(trial==7)m->b.borrowed_resource_handle=1;
        if(trial==8)p[0x17ba]=3;
        if(trial==9)p[0x16d5]^=0x20;
        if(trial==10)p[0x3ac]=4;
        if(trial==11)memcpy(p+0x54a,&(uint16_t){24},2);
        if(trial==14){
            /* 2581FC uses 5F0 with blend 3. The published Give12
             * interrupts this stun without the 1B24 damage multiplier. */
            gh_actor_motion_call stun={0};
            memcpy(p+0x2f4,&(uint32_t){0x0f01},4);
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&stun,m,&m->b,word(resource.bytes+0x5f0),
                word(resource.bytes+0x5f4),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&stun)&&stun.complete);
            p[0x2f6]=1;memcpy(p+0x430,&(float){stamp?37:35},4);
            CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                word(p+0x430)==(stamp?0x42180000u:0x42100000u)&&!(word(p+0x3ac)&0xffffu));
            memcpy(p+0x54a,&(uint16_t){stamp?429:412},2);memcpy(p+0x17cc,&(float){100},4);
            memcpy(p+0x16d0,&(uint32_t){0x04200082},4);
            memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        }else if(trial==15){
            gh_actor_motion_call attack={0};
            memcpy(p+0x2f4,&(uint32_t){0x1500},4);
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&attack,m,&m->b,word(resource.bytes+0x1ac),
                word(resource.bytes+0x1b0),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&attack)&&attack.complete);
            p[0x2f6]=1;memcpy(p+0x430,&(float){27},4);
            CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                word(p+0x430)==0x41e00000u&&(word(p+0x3ac)&0xffffu)==0x900);
            memcpy(p+0x54a,&(uint16_t){448},2);
        }else if(trial>=12){
            memcpy(p+0x54a,&(uint16_t){trial==12?544:462},2);
            if(trial==13)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                word(p+0x430)==0x41880000u&&(word(p+0x3ac)&0xffffu)==0x900);
        }
        memcpy(pre,p,n);gh_enemy202_hit_call hit={0};
        gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc);
        CHECK(!memcmp(&init->random,&random,sizeof(random)));
        if(trial>=12){
            CHECK(!result&&!pc&&hit.reacted&&word(p+0x2f4)==0x0701&&
                (word(p+0x548)>>16)==(trial==12?520u:trial==13?438u:trial==15?424u:stamp?417u:400u));
            CHECK(!em14_knockdown(enemy,&player,disc,elf,elf_size,effects));
            continue;
        }
        if(trial){
            CHECK(result&&pc==0x20a4e8&&!hit.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat)));
            continue;
        }
        if(result||pc)fprintf(stderr,"EM14 amplified status%d pc%08x phase%u\n",result,pc,hit.phase);
        CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0701&&
            (word(p+0x548)>>16)==517&&word(p+0x17ac)==541&&word(p+0x17b4)==24&&
            word(p+0x17a4)==24&&word(p+0x17a8)==24&&word(p+0x54c)==0x40400000);
        CHECK(!em14_critical_voice(enemy,disc,elf,elf_size));
        memcpy(pre,p,n);uint8_t after[sizeof(heat)];memcpy(after,init->heat,sizeof(heat));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&!memcmp(pre,p,n)&&
            !memcmp(after,init->heat,sizeof(heat))&&!memcmp(&init->random,&random,sizeof(random)));
    }
    memcpy(p,saved,n);*m=old;entry->resource=resource;live.model->motion_owner=old_owner;
    memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=last;
    memcpy(init->heat,heat,sizeof(heat));
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
    free(parts);free(pre);free(bound);free(saved);
    if(!stamp)puts("PASS EM14 1B24 sample16 1600p1 amplified Give12 541-24, 0701 without counter RNG, retry and 11 rejects");
    return 0;
}
