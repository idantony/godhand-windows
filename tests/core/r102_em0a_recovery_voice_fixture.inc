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

/* A registered resource/sequence consumer test; the live producer is replayed
 * separately. Decode the existing CORE archive through the shared backend. */
static void check_registered_em0a_wall_voice(gh_enemy_entry *entry,gh_audio_registry *registry,
 gh_disc *disc,gh_sound_control *control,const void *elf,size_t elf_bytes)
{
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *p=model->root.bytes;
 gh_boot_work *work=entry->b.work;const int16_t old_room=work->room;
 uint8_t saved[0x1980];CHECK(model->root.size<=sizeof(saved));memcpy(saved,p,model->root.size);
 const gh_actor_motion *old_owner=model->motion_owner;
 gh_actor_motion motion={.b={.model=model,.work=work,.resource=entry->resource.bytes,
  .resource_bytes=entry->resource.file_extent},.bound=1,.complete=1,.sequence_valid=1};
 motion.motion.bytes=entry->resource.bytes;motion.motion.size=entry->resource.file_extent;
 model->motion_owner=&motion;work->room=0x100;
 memcpy(p+0x2f4,&(uint32_t){0x00030401},4);memcpy(p+0x17b4,&(uint32_t){80},4);
 memcpy(p+0x54a,&(uint16_t){34},2);
 const gh_actor_motion_bindings good=motion.b;recorded_voice reference={0};
 for (unsigned test = 0; test < 16; ++test) {
   /* Stage zero pays 80 on contact then 10 at the wall, leaving 34.
   * A stale ledger or missing wall table must reject the voice. */
   memcpy(p + 0x17ac, &(uint32_t){test == 12 ? 123 : 124}, 4);
   entry->b.boot_elf_bytes = test == 13 ? 0 : elf_bytes;
   entry->published = 1;
   motion.b = good;
   motion.sequence_valid = 1;
   /* 43F110/43F310 for dep20A lead to 2512C8/25144C. The default
   * 578/59C rows are different clips and cannot authorize this cue. */
   p[0x2f6] = 3;
   p[0x2f7] = (uint8_t)(test == 1 || test == 15);
   const size_t row = test >= 14 ? (p[0x2f7] ? 0x59c : 0x578) : (p[0x2f7] ? 0xa50 : 0xa30);
   memcpy(&motion.motion.offset, entry->resource.bytes + row, 4);
   memcpy(&motion.sequence_offset, entry->resource.bytes + row + 4, 4);
   if (test == 2)
     entry->published = 0;
   if (test == 3)
     motion.b.resource++;
   if (test == 4)
     motion.sequence_offset++;
   if (test == 5)
     motion.motion.offset++;
   if (test == 6)
     p[0x2f6] = 2;
   if (test == 7)
     p[0x2f7] = 2;
   if (test == 8)
     motion.sequence_valid = 0;
   if (test == 9)
     model->motion_owner = NULL;
   if (test == 10)
     memcpy(p + 0x54a, &(uint16_t){0}, 2);
   gh_se_voice_engine *voices = new_engine(registry, disc, control, elf, elf_bytes);
   uint32_t handle = 0;
   const unsigned before = transport.count;
   gh_voice_status status =
       gh_se_voice_request_attached(voices, model, &handle, model, test == 11 ? 1 : -1, 0, 7, 0, 0,
                                    attached_sequence_probe, NULL, NULL, NULL, &handle);
   if (test >= 2) {
     if (!status && handle)
       status = gh_sound_control_flush_se_002ca5d8(control, voices);
     CHECK(status == GH_VOICE_UNSUPPORTED && transport.count == before);
   } else {
     if (status)
       fprintf(stderr, "EM0A wall request %u PC%08x\n", status, gh_se_voice_frontier(voices));
     CHECK(!status && handle && voice_info(voices, handle).pending);
     uint32_t duplicate = 99;
     CHECK(!gh_se_voice_request_attached(voices, model, &duplicate, model, -1, 0, 7, 0, 0,
                                         attached_sequence_probe, NULL, NULL, NULL, &duplicate) &&
           !duplicate);
     if (test == 1) {
       transport.fail_next = 1;
       CHECK(gh_sound_control_flush_se_002ca5d8(control, voices) == GH_VOICE_PLATFORM &&
             transport.count == before && voice_info(voices, handle).pending);
     }
     CHECK(!gh_sound_control_flush_se_002ca5d8(control, voices) && transport.count == before + 1);
     const gh_se_voice_info info = voice_info(voices, handle);
     const recorded_voice actual = transport.voices[info.native_voice - 1];
     CHECK(!info.pending && info.bank == 0 && info.program == 7 && actual.channels == 2 && actual.frames &&
           actual.nonzero);
     if (!test)
       reference = actual;
     else
       CHECK(actual.frames == reference.frames && actual.hash == reference.hash);
   }
   gh_se_voice_destroy(voices);
   CHECK(!model->sound_borrowers);
   model->motion_owner = &motion;
   memcpy(p + 0x54a, &(uint16_t){34}, 2);
 }
 entry->b.boot_elf_bytes=elf_bytes;
 entry->published=1;model->motion_owner=old_owner;work->room=old_room;memcpy(p,saved,model->root.size);
 printf("PASS registered EM0A wall CORE7 A30/A50, stereo PCM%016llx frames%zu,14 rejects, duplicate and endpoint retry\n",
  (unsigned long long)reference.hash,reference.frames);
}

/* Consumer fixture with a genuinely registered EM02-model/EM0A-bank owner.
 * It does not claim to execute the charge producer. */
static void check_r102_em0a_charge_start_voice(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t rn,en;uint8_t *room=read_asset(disc,"st1/r102.dat",&rn);
    uint8_t *resource=read_asset(disc,"em/em02.dat",&en);gh_bundle bundle;
    CHECK(!gh_bundle_open(room,rn,&bundle));gh_heap *heap;gh_room_pools pools={0};
    CHECK(!gh_heap_create(32*1024*1024,&heap));
    CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
    gh_enemy_entry *entry=calloc(1,sizeof(*entry));
    gh_game_init_state *init=calloc(1,sizeof(*init));CHECK(entry&&init);
    gh_game_init_state_initialize(init);CHECK(!gh_game_enemy_reset_00290230(init));
    gh_boot_work work={.room=0x102};int present;uint32_t fog=0,pc;
    CHECK(!gh_enemy202_allocate_003130e0(&entry->object,heap,&work,&present)&&present);
    uint8_t *actor=entry->object.view.bytes;
    entry->b=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.work=&work,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
    entry->request=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x20a,.entry_number=2};
    gh_stage_slots slots = {0};
    gh_game_objects *objects = NULL;
    int added = 0;
    CHECK(!gh_game_objects_create(&slots, 1, &objects) && !gh_stage_slots_reset(&slots, heap));
    CHECK(!gh_game_objects_add_pinned_001fece0(objects, 0x202, resource, en, &added) && added);
    CHECK(!gh_game_objects_set_file_extent(objects, 0x202, resource, en));
    entry->b.room_objects = objects;
    entry->resource_from_room = 1;
    CHECK(!gh_game_objects_find(objects, 0x202, &entry->resource));
    memcpy(actor+0x564,&(uint32_t){0x20a},4);memcpy(actor+0x2fe,&(uint16_t){0x202},2);
    memcpy(actor+0x640,&(uint16_t){2},2);actor[0x1650]=5;
    CHECK(!gh_enemy_model_initialize_00208268(&entry->initialize.model,&entry->object.view,
        &entry->resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&present)&&present);
    gh_actor_model *model=&entry->initialize.model.model;model->enemy_entry=entry;
    CHECK(!gh_room_object_register(&pools,&entry->object,entry,GH_ROOM_OBJECT_ENEMY,9,&entry->handle));
    entry->slot=0;CHECK(!gh_enemy_manager_insert_00290048(init,0,&entry->object,0,&pc));
    entry->published=1;entry->stage=1; /* Own the manually constructed consumer prefix for cleanup. */
    CHECK(gh_enemy_entry_model_is_registered(model));
    memcpy(actor+0x548,&(uint32_t){148u<<16|148u},4);
    memcpy(actor+0x5a8,&(float){1},4);memcpy(model->root.alias_f0,(float[]){3,0,0,1},16);
    for(unsigned test=0;test<5;++test){
        memcpy(actor+0x2f4,&(uint32_t){0x00011a00},4);entry->published=1;
        if(test==1)actor[0x2f6]=0;
        if(test==2)actor[0x2f6]=2;
        if(test==3)actor[0x2f7]=1;
        if(test==4)entry->published=0;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));uint32_t handle=0;
        const unsigned before=transport.count;
        gh_voice_status status=gh_se_voice_request_attached(voices,model,&handle,model,-1,8,6,0,0,
            attached_sequence_probe,NULL,NULL,NULL,&handle);
        if(!status&&handle)status=gh_sound_control_flush_se_002ca5d8(control,voices);
        if(test)CHECK(status==GH_VOICE_UNSUPPORTED&&transport.count==before);
        else{
            CHECK(!status&&handle&&transport.count==before+1);
            gh_se_voice_info info=voice_info(voices,handle);
            CHECK(info.bank==8&&info.program==6&&info.sample_slot==5&&info.rate==11025&&
                info.adsr1==0x80ff&&info.adsr2==0x5fcb&&info.native_voice);
        }
        gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    entry->published=1;
    CHECK(gh_enemy_entry_model_has_registered_resource(model));
    check_registered_em0a_wall_voice(entry,registry,disc,control,elf,elf_bytes);
    CHECK(!gh_enemy_entry_abort_prefix(entry));free(entry);free(init);
    gh_game_objects_destroy(objects);
    CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
    free(resource);free(room);
    puts("PASS R102 registered charge1A00 program6, original EM0A slot5 and four phase/owner negatives");
}
