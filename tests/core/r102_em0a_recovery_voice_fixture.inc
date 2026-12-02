/* Existing R102 EM0A program6, observed at ordinary tick2268. This is an
 * isolated sound-consumer fixture, not a fabricated actor-constructor claim.
 * Original SES bytes and the platform ADPCM decoder supply all sound data. */
static void check_r102_em0a_6b_recovery_voice(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t ses_bytes;
    uint8_t *ses=read_asset(disc,"se/em0a.ses",&ses_bytes);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,8,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    uint8_t descriptor[48];gh_sound_span sample,tail;
    CHECK(!gh_audio_get_program(registry,8,6,0,descriptor));
    uint64_t descriptor_hash=UINT64_C(14695981039346656037);
    for(size_t i=0;i<sizeof(descriptor);++i)
        descriptor_hash=(descriptor_hash^descriptor[i])*UINT64_C(1099511628211);
    CHECK(descriptor_hash==UINT64_C(0x15382214ec9a14f6));
    CHECK(!gh_audio_sample_at(registry,8,5,&sample,&tail)&&sample.size==16);
    uint32_t sample_words[4];memcpy(sample_words,sample.data,sizeof(sample_words));
    CHECK(sample_words[0]==0xbbb0&&sample_words[1]==11025&&
        sample_words[2]==0x5fcb80ff&&!sample_words[3]);
    gh_adpcm_pcm decoded={0};
    CHECK(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&decoded)&&decoded.frames&&
        decoded.source_bytes<=tail.size&&!decoded.loop_frames);
    CHECK(decoded.frames==14728&&decoded.source_bytes==8416&&
        pcm_hash(decoded.samples,decoded.frames)==UINT64_C(0x8d92ee68a201d3af));
    printf("PASS actual EM0A slot5 platform ADPCM frames%zu bytes%zu PCM%016llx\n",
        decoded.frames,decoded.source_bytes,(unsigned long long)pcm_hash(decoded.samples,decoded.frames));
    gh_audio_pcm_release(&decoded);

    gh_boot_work work={.room=0x102};uint8_t actor[0x1980]={0};
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=actor,.size=sizeof(actor),.alias_f0=actor+0xb0,.original_vtable214=0x4479c8}};
    model.native_identity=&model;
    memcpy(actor+0x2fe,&(const uint16_t){0x202},2);
    memcpy(actor+0x564,&(const uint32_t){0x20a},4);
    memcpy(actor+0x640,&(const uint16_t){2},2);actor[0x1650]=5;
    memcpy(actor+0x548,&(const uint32_t){148u<<16|148u},4);
    memcpy(actor+0x5a8,&(const float){1},4);
    memcpy(actor+0x16d0,&(const uint32_t){0x04200002},4);
    memcpy(actor+0x16d4,&(const uint32_t){0x08000000},4);
    memcpy(model.root.alias_f0,(const float[]){3,0,0,1},16);
    recorded_voice reference={0};gh_se_voice_info reference_info={0};
    uint8_t saved[sizeof(actor)];memcpy(saved,actor,sizeof(saved));
    for(unsigned test=0;test<14;++test){
        memcpy(actor,saved,sizeof(saved));work.room=0x102;
        model.root.size=sizeof(actor);model.root.original_vtable214=0x4479c8;
        memcpy(actor+0x2f4,&(const uint32_t){test?0x00016b00:0x00016c00},4);
        switch(test){
        case 2:actor[0x640]=3;break;
        case 3:actor[0x1650]=0;break;
        case 4:actor[0x2f6]=0;break;
        case 5:actor[0x2f6]=2;break;
        case 6:actor[0x2f7]=1;break;
        case 7:memcpy(actor+0x564,&(const uint32_t){0x20b},4);break;
        case 8:memcpy(actor+0x2fe,&(const uint16_t){0x201},2);break;
        case 9:work.room=0x104;break;
        case 10:model.root.size=0x16c7;break;
        case 11:model.root.original_vtable214=0x41d220;break;
        case 12:memcpy(actor+0x16c4,&(const uint32_t){1},4);break;
        case 13:memcpy(actor+0x2f4,&(const uint16_t){0x6a00},2);break;
        default:break;
        }
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));uint32_t handle=0;
        const unsigned before=transport.count;
        gh_voice_status status=gh_se_voice_request_attached(voices,&model,&handle,&model,-1,8,6,0,0,
            attached_sequence_probe,NULL,NULL,NULL,&handle);
        if(test>=2){
            if(!status&&handle)status=gh_sound_control_flush_se_002ca5d8(control,voices);
            CHECK(status==GH_VOICE_UNSUPPORTED&&transport.count==before);
        }else{
            if(status)fprintf(stderr,"EM0A recovery test%u request=%u pc%X\n",test,status,gh_se_voice_frontier(voices));
            CHECK(!status&&handle);
            gh_se_voice_info info=voice_info(voices,handle);
            CHECK(info.pending&&info.bank==8&&info.program==6&&info.sample_slot==5&&
                info.rate==11025&&info.adsr1==0x80ff&&info.adsr2==0x5fcb&&model.sound_borrowers==1);
            uint32_t duplicate=99;
            CHECK(!gh_se_voice_request_attached(voices,&model,&duplicate,&model,-1,8,6,0,0,
                attached_sequence_probe,NULL,NULL,NULL,&duplicate)&&!duplicate&&model.sound_borrowers==1);
            if(test==1){
                transport.fail_next=1;
                CHECK(gh_sound_control_flush_se_002ca5d8(control,voices)==GH_VOICE_PLATFORM&&
                    voice_info(voices,handle).pending&&transport.count==before);
            }
            status=gh_sound_control_flush_se_002ca5d8(control,voices);
            if(status)fprintf(stderr,"EM0A recovery test%u flush=%u pc%X\n",test,status,gh_se_voice_frontier(voices));
            CHECK(!status);info=voice_info(voices,handle);
            CHECK(!info.pending&&info.native_voice&&transport.count==before+1);
            const recorded_voice actual=transport.voices[info.native_voice-1];
            CHECK(actual.channels==1&&actual.frames&&!actual.loop_frames);
            if(!test){reference=actual;reference_info=info;}
            else CHECK(actual.frames==reference.frames&&actual.hash==reference.hash&&
                actual.gain==reference.gain&&actual.right_gain==reference.right_gain&&
                info.pitch_q12==reference_info.pitch_q12&&info.level_q14==reference_info.level_q14);
            printf("PASS actual EM0A program6 state%s identical PCM%016llx frames%zu pitch%u\n",
                test?"6B":"6C",(unsigned long long)actual.hash,actual.frames,info.pitch_q12);
        }
        gh_se_voice_destroy(voices);CHECK(!model.sound_borrowers);
    }
    puts("PASS EM0A original6C/6B host sample equivalence, twelve negative sources/state, duplicate and failed endpoint retry");
}
