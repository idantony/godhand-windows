/* Canonical plain constructor, actual MD0 resource; no room/stamp admission. */
static void registered_em00_choice_case(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room,int grab_only)
{
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
 C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
   !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
 int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
 gh_boot_work work={.room=0x101};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
 const int linked=grab_only==5;
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,
    .entry_number=linked?9:18,.appearance=linked?4:0,.dependency_flags=linked};
 const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
 const gh_actor_model_status created=gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original);
 C((created==GH_ACTOR_MODEL_OK||created==GH_ACTOR_MODEL_UNSUPPORTED)&&enemy->entry.published);
 word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
 gh_actor_model *model=&enemy->entry.initialize.model.model;C(gh_enemy_entry_model_is_registered(model));
 C(enemy->entry.initialize.model.occurrence==0);
 uint8_t player_raw[0x700]={0};word_at(player_raw+0x548,0x00640064);
 const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
 uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,model->root.bytes,sizeof(baseline));
 const gh_object_view actual_resource=enemy->entry.resource;const gh_model_view actual_script=model->script;
 const uint32_t actual_handle=enemy->entry.handle;
 if(grab_only==1){
 gh_motion_ik_globals grab_ik={0};C(!gh_motion_ik_globals_from_elf(&grab_ik,elf,elf_bytes));
 registered_em02_grab_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player,&grab_ik,baseline,&request,&actual_resource);
  goto cleanup;
 }
 if(grab_only==4||linked){
  C(read_word(model->root.bytes+0x564)==(linked?0x227u:0x200u));
  registered_em00_getup_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player);
  goto cleanup;
 }
 if(grab_only==3){
  registered_em00_escape_counter_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player,baseline);
  goto cleanup;
 }
 if(grab_only==2){
  registered_em00_short_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player,baseline);
  goto cleanup;
 }
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 for(unsigned trial=0;trial<14;++trial){
  uint8_t *raw=model->root.bytes;memcpy(raw,baseline,sizeof(baseline));
  enemy->entry.request=request;enemy->entry.resource=actual_resource;enemy->entry.published=1;enemy->entry.handle=actual_handle;
  model->native_identity=model;model->script=actual_script;work.room=trial?0x106:0x101;
  enemy->entry.entry_room=(uint16_t)work.room;
  C(gh_enemy_entry_matches_spawn(&enemy->entry,&work,init));
  word_at(raw+0x2f4,0x00010000);word_at(raw+0x548,0x004a004a);word_at(raw+0x618,0x42200000);
  word_at(raw+0x760,0);word_at(raw+0x16c0,0x41200000);word_at(raw+0x6ec,0);
  landing_release_probe choice_release={.actor=&model->root};
  enemy->motion.motion = (gh_actor_motion){.b = {.model = model,
                                                 .work = &work,
                                                 .resource = resource,
                                                 .resource_bytes = actual_resource.file_extent,
                                                 .ik_globals = &ik,
                                                 .effect = landing_release,
                                                 .context = &choice_release},
                                           .bound = 1,
                                           .complete = 1};
  model->motion_owner = &enemy->motion.motion;
  word_at(raw + 0x570, 7);
  word_at(raw + 0x574, 2);
  /* This fixture also injects stage46. Bind and sample the real98/9C idle
   * before any identity/resource mutation, just like the MD1 destination. */
  gh_actor_motion_call idle_call = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle_call, &enemy->motion.motion,
                                                   &enemy->motion.motion.b, read_word(resource + 0x98),
                                                   read_word(resource + 0x9c), 0, 10, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&idle_call) && idle_call.complete);
  sample_destination_idle(&enemy->motion.motion);
  switch(trial){
   case 2:model->native_identity=NULL;break;
   case 3:enemy->entry.published=0;break;
   case 4:enemy->entry.resource.file_extent_known=0;break;
   case 5:enemy->motion.motion.b.resource_bytes--;break;
   case 6:model->script.bytes++;break;
   case 7:word_at(raw+0x6ec,1);break;
   case 8:enemy->entry.request.dependency_flags=1;break;
   case 9:enemy->entry.request.entry_number++;break;
   case 10:case 11:case 12:case 13:
    /*Known native invalidity must beat the old R100 EM00 profile. */
    work.room=0x100;enemy->entry.request.entry_number=20;raw[0x640]=20;raw[0x641]=0;raw[0x1650]=0;
    if(trial==10)model->native_identity=NULL;
    if(trial==11)model->script.bytes++;
    if(trial==12)enemy->entry.resource.file_extent_known=0;
    if(trial==13)enemy->entry.handle^=0x10000u;
    break;
  }
  gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt random=init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(trial<2){
   if(move.frontier==0x262aa8)fprintf(stderr,"canonical choice trial%u blocked\n",trial);
   C(move.frontier!=0x262aa8&&read_word(raw+0x2f4)==0x1300);
   const unsigned stage=move.substate67_stage;
   (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(read_word(raw+0x2f4)==0x1300&&move.substate67_stage==stage);
  }else{
   if(status==GH_ACTOR_MOTION_OK||read_word(raw+0x2f4)!=0x00010000)fprintf(stderr,"choice negative trial%u pc%X state%X\n",trial,move.frontier,read_word(raw+0x2f4));
   C(status!=GH_ACTOR_MOTION_OK&&read_word(raw+0x2f4)==0x00010000);
  }
  C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x004a004a);
 }
 /*Original211C08 post-zero-choice tail: far approach uses no draw;
  * <=36 approach and the close wait each use their own original draw. */
 for(unsigned trial=0;trial<3;trial++){
  uint8_t *raw=model->root.bytes;memcpy(raw,baseline,sizeof(baseline));
  model->native_identity=model;model->script=actual_script;work.room=0x101;
  enemy->entry.entry_room=(uint16_t)work.room;
  enemy->entry.request=request;enemy->entry.resource=actual_resource;enemy->entry.published=1;enemy->entry.handle=actual_handle;
  landing_release_probe tail_release={.actor=&model->root};
  enemy->motion.motion=(gh_actor_motion){.b={.model=model,.work=&work,.resource=resource,
    .resource_bytes=actual_resource.file_extent,.ik_globals=&ik,
    .effect=landing_release,.context=&tail_release},.bound=1,.complete=1};model->motion_owner=&enemy->motion.motion;
  word_at(raw+0x2f4,0x00010000);word_at(raw+0x548,0x004a004a);word_at(raw+0x16c0,0);
  word_at(raw+0x1734,0);word_at(raw+0x770,0);word_at(raw+0x17cc,0);
  /*This vector excludes the separate periodic weapon scan by original clock phase. */
  word_at((uint8_t *)&work+0x210,1);word_at(raw+0x17d0,0);
  word_at(raw+0x16d0,0x4000402);word_at(raw+0x16d4,0);word_at(raw+0x16d8,0);
  word_at(raw+0x1644,0x40000000);word_at(raw+0x768,0);word_at(raw+0x104,0);
  word_at(raw+0x618,trial==0?0x42200000:trial==1?0x41100000:0x3f800000);
  word_at(raw+0x16a0,0);word_at(raw+0x16a4,0);word_at(raw+0x16a8,0x40c00000);
  word_at(raw+0x6ec,0);word_at(raw+0x16dc,0);word_at(raw+0x16ec,0);raw[0x1864]=0;
  word_at(raw + 0x570, 7);
  word_at(raw + 0x574, 2);
  gh_actor_motion_call idle_tail = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle_tail, &enemy->motion.motion,
                                                   &enemy->motion.motion.b, read_word(resource + 0x98),
                                                   read_word(resource + 0x9c), 0, 10, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&idle_tail) && idle_tail.complete);
  sample_destination_idle(&enemy->motion.motion);
  gh_game_mt_seed_0030f2b0(&init->random,91);gh_game_mt expected=init->random;uint32_t draw=0;
  if(trial)C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1};
  (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(move.frontier==0x262aa8||move.frontier==0x212670)fprintf(stderr,"choice tail trial%u pc%X state%X\n",trial,move.frontier,read_word(raw+0x2f4));
  C(move.frontier!=0x262aa8&&move.frontier!=0x212670);
  if(memcmp(&expected,&init->random,sizeof(expected)))fprintf(stderr,"choice tail draws trial%u expected%u actual%u pc%X stage%u state%X\n",trial,expected.index,init->random.index,move.frontier,move.substate67_stage,read_word(raw+0x2f4));
  C(!memcmp(&expected,&init->random,sizeof(expected))&&read_word(raw+0x548)==0x004a004a);
  if(!trial)C(read_word(raw+0x2f4)==0x600);
  else if(trial==1)C(read_word(raw+0x2f4)==((draw&1u)?0x600u:0x500u));
  else C(read_word(raw+0x5f4)==60+20*(draw%10));
  const unsigned stage=move.substate67_stage;
  (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  C(move.substate67_stage==stage&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* A model retains blend_globals across successive calls. Give both
  * the approach and every attack the same live IK context. */
 /* Original 213710 C0/C4 with the same live actor in two valid placements. */
 {
   gh_enemy_actor *saved_owner = enemy->entry.actor_owner;
   const uint16_t saved_room = enemy->entry.entry_room;
   enemy->entry.actor_owner = enemy;
   enemy->entry.entry_room = 0x101;
   uint8_t *raw = model->root.bytes;
   memcpy(raw, baseline, sizeof(baseline));
   model->native_identity = model;
   model->script = actual_script;
   work.room = 0x101;
   enemy->entry.request = request;
   enemy->entry.resource = actual_resource;
   enemy->entry.published = 1;
   word_at(raw + 0x2f4, 0x600);
   word_at(raw + 0x548, 0x004a004a);
   word_at(raw + 0x618, 0x42200000);
   word_at(raw + 0x570, 7);
   word_at(raw + 0x574, 2);
   word_at(raw + 0x6ec, 0);
   raw[0x17c3] = 0;
   landing_release_probe release = {.actor = &model->root, .reject = 1};
   enemy->motion.motion = (gh_actor_motion){.b = {.model = model,
                                                  .work = &work,
                                                  .resource = resource,
                                                  .resource_bytes = actual_resource.file_extent,
                                                  .ik_globals = &ik,
                                                  .effect = landing_release,
                                                  .context = &release},
                                            .bound = 1,
                                            .complete = 1};
   model->motion_owner = &enemy->motion.motion;
   enemy->b.canonical_rate = NULL;
   gh_game_mt_seed_0030f2b0(&init->random, 91);
   gh_game_mt expected = init->random;
   uint32_t draw;
   gh_enemy202_move move = {.stage = 10, .pending_ai_pc = 0x213710};
   (void)gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes);
   C(move.frontier == 0x306200 && move.substate67_motion.pending && release.attempts == 1 &&
     !memcmp(&expected, &init->random, sizeof(expected)));
   C(move.substate67_motion.motion_offset == read_word(resource + 0xc0) &&
     move.substate67_motion.candidate_offset == read_word(resource + 0xc4) &&
     move.substate67_motion.release_previous && move.substate67_motion.blend_frames == 10 &&
     !move.substate67_motion.flags && !move.substate67_motion.start_frame_bits);
   (void)gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes);
   C(move.frontier == 0x306200 && release.attempts == 2 &&
     !memcmp(&expected, &init->random, sizeof(expected)));
   release.reject = 0;
   C(!gh_game_mt_next_0030f348(&expected, &draw));
   (void)gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes);
   C(move.frontier == 0x157c18 && move.substate67_motion.complete && release.accepted == 1 &&
     read_word(raw + 0x5f0) == 90 && read_word(raw + 0x5f4) == 120 + draw % 60 && raw[0x2f6] == 1 &&
     !memcmp(&expected, &init->random, sizeof(expected)));
   const gh_actor_motion bound = enemy->motion.motion;
   const unsigned attempts = release.attempts;
   for (unsigned bad = 0; bad < 10; bad++) {
     enemy->motion.motion = bound;
     model->motion_owner = &enemy->motion.motion;
     work.room = 0x106;
     enemy->entry.entry_room = (uint16_t)work.room;
     enemy->entry.actor_owner = enemy;
     switch (bad) {
     case 1:
       enemy->motion.motion.original_call.complete = 0;
       break;
     case 2:
       enemy->motion.motion.sequence_offset++;
       break;
     case 3:
       enemy->motion.motion.original_call.model = NULL;
       break;
     case 4:
       enemy->motion.motion.original_call.release_previous = 0;
       break;
     case 5:
       model->motion_owner = NULL;
       break;
     case 6:
       enemy->motion.motion.original_call.resource++;
       break;
     case 7:
       enemy->motion.motion.b.resource_bytes--;
       break;
     case 8:
       enemy->entry.actor_owner = NULL;
       break;
     case 9:
       enemy->entry.entry_room = 0x101;
       break;
     }
     gh_enemy202_move continuation = {.stage = 10, .pending_ai_pc = 0x213710};
     (void)gh_enemy202_move_00208be0(&continuation, enemy, &player, elf, elf_bytes);
     if (continuation.frontier != (bad ? 0x213710u : 0x157c18u))
       fprintf(stderr, "approach continuation bad%u pc%X\n", bad, continuation.frontier);
     C(continuation.frontier == (bad ? 0x213710u : 0x157c18u) && release.attempts == attempts &&
       !memcmp(&expected, &init->random, sizeof(expected)) && read_word(raw + 0x548) == 0x004a004a);
   }
  enemy->motion.motion=bound;model->motion_owner=&enemy->motion.motion;
  enemy->entry.actor_owner = saved_owner;
  enemy->entry.entry_room = saved_room;
  puts("PASS canonical MD0 approach C0/C4 C1 pending cleanup, original single draw, durable phase1 and nine provenance rejects");
 }
 /*Original21A538 level1/2/5 bridge, using the same actual MD0 factory. */
 for(unsigned level_index=0;level_index<3;level_index++)
 for(unsigned rank=1;rank<=5;rank+=4)for(unsigned range=0;range<3;range++)for(unsigned seed=0;seed<2;seed++){
  static const unsigned levels[]={1,2,5},level_points[]={0,1000,4000};
  const unsigned level=levels[level_index];
  uint8_t *raw=model->root.bytes;memcpy(raw,baseline,sizeof(baseline));
  model->native_identity=model;model->script=actual_script;work.room=0x101;
  enemy->entry.request=request;enemy->entry.resource=actual_resource;enemy->entry.published=1;enemy->entry.handle=actual_handle;
  word_at(raw+0x2f4,0x1500);word_at(raw+0x548,0x004a004a);word_at(raw+0x6ec,0);raw[0x17c3]=0;
  raw[0x186b]=(uint8_t)rank;{const uint16_t points=(uint16_t)level_points[level_index];memcpy(save+0x1c,&points,2);}
  const uint32_t distance=range==0?0x40000000:range==1?0x40400000:0x40a00000;
  word_at(raw+0x618,distance);word_at(raw+0x760,0);word_at(raw+0x570,7);word_at(raw+0x574,2);
  for(unsigned h=1;h<5;h++){enemy->hitareas.created[h]=1;enemy->hitareas.units[h].fallback=1;}
  landing_release_probe release={.actor=&model->root,.reject=1};
  enemy->motion.motion=(gh_actor_motion){.b={.model=model,.work=&work,.resource=resource,
    .resource_bytes=actual_resource.file_extent,.ik_globals=&ik,.effect=landing_release,.context=&release},.bound=1,.complete=1};
  model->motion_owner=&enemy->motion.motion;enemy->b.canonical_rate=NULL;
  gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t first,alternate,far=0;
  C(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&alternate));
  unsigned row=level==1?(first&1u?0x1ac:0x150):first%3u==0?0x12c:first%3u==1?0x150:0x1ac;
  unsigned power=level>1&&first%3u==0?15:20,shape=0,timed=0,tracking=alternate&1u?30:15;
  if((alternate&1u)&&rank>=5){row=0x21c;power=20;}
  if(range==1){row=0x144;shape=1;power=20;}
  if(range==2){C(!gh_game_mt_next_0030f348(&expected,&far));row=far&1u?0x18c:0x19c;timed=!(far&1u);power=timed?15:20;}
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538};
  (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  const gh_actor_motion_call *call=&move.substate67_motion;
  if(move.frontier!=0x306200)fprintf(stderr,"MD0 attack rank%u range%u seed%u pc%X\n",rank,range,seed,move.frontier);
  if(call->motion_offset!=read_word(resource+row)||call->candidate_offset!=read_word(resource+row+(level==5?8:4))){
   fflush(stdout);
   fprintf(stderr,"MD0_ATTACK_VECTOR_MISMATCH level%u rank%u range%u seed%u expected_row%X expected_motion%u actual_motion%zu expected_seq%u actual_seq%zu fullMT_equal%u\n",
    level,rank,range,seed,row,read_word(resource+row),call->motion_offset,
    read_word(resource+row+(level==5?8:4)),call->candidate_offset,!memcmp(&expected,&init->random,sizeof(expected)));
  }
  C(move.frontier==0x306200&&call->pending&&call->release_previous&&call->blend_frames==10&&
    !call->start_frame_bits&&!call->flags&&call->motion_offset==read_word(resource+row)&&
    call->candidate_offset==read_word(resource+row+(level==5?8:4))&&release.attempts==1&&
    read_word(raw+0x1870)==shape&&read_word(raw+0x1874)==power&&read_word(raw+0x1878)==0x37&&
    read_word(raw+0x5f0)==(level==1?tracking*3/4:level==2?tracking*4/5:tracking)&&read_word(raw+0x5f4)==timed&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  C(move.frontier==0x306200&&release.attempts==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  release.reject=0;(void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  C(move.frontier==0x157c18&&call->complete&&release.accepted==1&&raw[0x2f6]==1&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  /*Column order is frozen in the private matrix receipt; exact full MT is
   * checked above, while these bounded original draw words explain selection. */
  printf("MD0_ATTACK_VECTOR [%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,1]\n",
    level,rank,distance,seed,row,read_word(resource+row),read_word(resource+row+(level==5?8:4)),
    power,shape,0x37u,level==1?tracking*3/4:level==2?tracking*4/5:tracking,timed,
    range==2?3u:2u,init->random.index,first,alternate,far);
  fflush(stdout);
  const gh_actor_motion bound=enemy->motion.motion;const unsigned attempts=release.attempts;
  for(unsigned bad=0;bad<7;bad++){
   enemy->motion.motion=bound;model->motion_owner=&enemy->motion.motion;work.room=0x100;
   /*Live selector/rank/mirror changes do not reselect the original bind. */
   raw[0x186b]=7;raw[0x17c3]=1;word_at(raw+0x5f0,0);
   switch(bad){
    case 1:enemy->motion.motion.original_call.complete=0;break;
    case 2:enemy->motion.motion.sequence_offset++;break;
    case 3:enemy->motion.motion.original_call.release_previous=0;break;
    case 4:model->motion_owner=NULL;break;
    case 5:enemy->motion.motion.original_call.resource++;break;
    case 6:enemy->motion.motion.motion.offset=read_word(resource+0xc0);
     enemy->motion.motion.sequence_offset=read_word(resource+0xc4);
     enemy->motion.motion.original_call.motion_offset=enemy->motion.motion.motion.offset;
     enemy->motion.motion.original_call.candidate_offset=enemy->motion.motion.sequence_offset;break;
   }
   gh_enemy202_move continuation={.stage=10,.pending_ai_pc=0x21a538};
   (void)gh_enemy202_move_00208be0(&continuation,enemy,&player,elf,elf_bytes);
   if(continuation.frontier!=(bad?0x21a538u:0x157c18u))fprintf(stderr,"MD0 attack continuation bad%u pc%X\n",bad,continuation.frontier);
   C(continuation.frontier==(bad?0x21a538u:0x157c18u)&&release.attempts==attempts&&
     !memcmp(&expected,&init->random,sizeof(expected))&&read_word(raw+0x548)==0x004a004a);
  }
 }
 puts("PASS MD0 level1/2/5 attack36 real-resource vectors, original 2/3MT selection+C1 cleanup retry, durable phase1 and six R100 legacy-disguise provenance rejects");
 model->native_identity=model;model->script=actual_script;enemy->entry.request=request;
 enemy->entry.resource=actual_resource;enemy->entry.published=1;enemy->entry.handle=actual_handle;
 cleanup:
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 puts("PASS canonical plain MD0 262AA8 original slide selection/retry, two rooms, eight ownership/resource/held negatives plus four known-native R100 legacy disguises, no HP/MT mutation");
}

static void registered_em00_choice(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
{
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,0);
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,1);
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,2);
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,3);
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,4);
 registered_em00_choice_case(elf,elf_bytes,resource,resource_bytes,room,5);
}
