/* Same completed original C1 as the live REL2288 destination actor's idle.
 * Existing MD0 vectors cover the common arithmetic; here exercise its MD1
 * owner, far/clock paths, full MT and strict resource/call negatives. */
static void registered_md1_destination_idle(const uint8_t *elf,size_t elf_bytes,
 gh_enemy_actor *enemy,const gh_title_player_view *player,const gh_motion_ik_globals *ik,
 const uint8_t *baseline,const gh_enemy_request *request,const gh_object_view *resource)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_boot_work *work=enemy->entry.b.work;
 const unsigned occurrence=enemy->entry.initialize.model.occurrence;
 C(occurrence==1&&request->dependency_kind==0x203);
 const uint32_t player_hp=read_word(player->bytes+0x548);
 word_at(player->bytes+0x548,0x00640002); /* Live two-HP caller, as in the replay. */
 for(unsigned trial=0;trial<11;++trial){
  uint8_t *raw=model->root.bytes;memcpy(raw,baseline,GH_EM202_BYTES);
  enemy->entry.request=*request;enemy->entry.resource=*resource;enemy->entry.published=1;
  enemy->entry.initialize.model.occurrence=occurrence;model->native_identity=model;
  work->room=0x100;word_at((uint8_t *)work+0x210,1);
  landing_release_probe release={.actor=&model->root};
  enemy->motion.motion=(gh_actor_motion){.b={.model=model,.work=work,
   .resource=resource->bytes,.resource_bytes=resource->file_extent,.ik_globals=ik,
   .effect=landing_release,.context=&release},.bound=1,.complete=1};
  model->motion_owner=&enemy->motion.motion;
  word_at(raw+0x570,7);word_at(raw+0x574,2);
  gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&enemy->motion.motion,
   &enemy->motion.motion.b,read_word(resource->bytes+0x648),read_word(resource->bytes+0x64c),0,10,0,1));
  C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  word_at(raw+0x2f4,0x10000);word_at(raw+0x548,0x004a004a);word_at(raw+0x16c4,1);
  word_at(raw+0x16c0,0);word_at(raw+0x1734,0);word_at(raw+0x770,0);word_at(raw+0x17cc,0);
  word_at(raw+0x16d0,0x04000402);word_at(raw+0x16d4,0x08000000);word_at(raw+0x16d8,trial==1?4:0);
  word_at(raw+0x1644,0x40000000);word_at(raw+0x768,0);word_at(raw+0x760,0);
  word_at(raw+0x104,0);word_at(raw+0x618,0x43800000);word_at(raw+0x5f4,trial==1?2:0);
  float target[3];memcpy(target,model->root.alias_f0,12);target[2]+=16;
  memcpy(raw+0x16a0,target,12);
  word_at(raw+0x6ec,0);word_at(raw+0x16ec,0);word_at(raw+0x17d0,0);raw[0x17c3]=0;
  switch(trial){
   case 2:model->native_identity=NULL;break;
   case 3:enemy->entry.published=0;break;
   case 4:enemy->motion.motion.original_call.blend_frames=3;break;
   case 5:word_at(raw+0x16c4,5);break;
   case 6:enemy->entry.request.dependency_flags=1;break;
   case 7:enemy->entry.resource.file_extent_known=0;break;
   case 8:enemy->entry.initialize.model.occurrence=0;break;
   case 9:enemy->entry.request.entry_number++;break;
   case 10:enemy->motion.motion.original_call.resource_bytes--;break;
  }
  uint8_t before[GH_EM202_BYTES];memcpy(before,raw,sizeof(before));
  gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,91);
  const gh_game_mt expected=enemy->entry.b.init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
  if(trial<2){
   if(move.frontier==0x212670||move.frontier==0x262aa8)
    fprintf(stderr,"MD1 idle trial%u pc%X state%X\n",trial,move.frontier,read_word(raw+0x2f4));
   C(move.frontier!=0x212670&&move.frontier!=0x262aa8);
   if(read_word(raw+0x2f4)!=(trial==1?0x10000u:0x600u))
    fprintf(stderr,"MD1 idle state trial%u actual%X pc%X stage%u clock%u\n",trial,read_word(raw+0x2f4),move.frontier,move.substate67_stage,read_word(raw+0x5f4));
   C(read_word(raw+0x2f4)==(trial==1?0x10000u:0x600u));
   C(read_word(raw+0x5f4)==(trial==1?1u:0u));
   const unsigned stage=move.substate67_stage;
   (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
   C(move.substate67_stage==stage);
  }else{
   C(status!=GH_ACTOR_MOTION_OK&&!memcmp(before,raw,sizeof(before)));
  }
  C(!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected))&&
    read_word(raw+0x548)==0x004a004a);
 }
 enemy->entry.request=*request;enemy->entry.resource=*resource;enemy->entry.published=1;
 enemy->entry.initialize.model.occurrence=occurrence;model->native_identity=model;
 word_at(player->bytes+0x548,player_hp);
 puts("PASS canonical MD1 mode1 idle212670: real C1, far approach and wait-clock tail, fullMT/HP/retry and9 owner/unsupported-call negatives");
}

/* Real factory/resource ownership; original mode1 rows, no room/stamp gate. */
static void registered_destination_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
{
 static const struct {uint16_t room,dependency;uint8_t appearance,stamp;uint32_t flags;} cases[]={
  {0x100,0x200,5,10,0x04000000u},{0x100,0x202,9,18,0x14000004u},
  {0x100,0x203,5,11,0x04000000u},{0x101,0x203,1,0,0},{0x101,0x203,0,13,1},
  {0x101,0x200,4,12,0}
 };
 for(unsigned d=0;d<sizeof(cases)/sizeof(*cases);++d){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
  C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
  gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
  gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
  C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
    !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
  int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
  gh_boot_work work={.room=cases[d].room};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
  const gh_enemy_request request={.object_kind=0x202,.dependency_kind=cases[d].dependency,
    .appearance=cases[d].appearance,.entry_number=cases[d].stamp,.flags=cases[d].flags};
  const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
    .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
  const gh_actor_model_status prefix=gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original);
  if(prefix!=GH_ACTOR_MODEL_UNSUPPORTED||enemy->entry.frontier!=0x28ebf0)
   fprintf(stderr,"destination factory dep%X status%u pc%X published%u handle%u\n",request.dependency_kind,prefix,enemy->entry.frontier,enemy->entry.published,enemy->entry.handle);
  C(prefix==GH_ACTOR_MODEL_UNSUPPORTED&&
    enemy->entry.frontier==0x28ebf0&&enemy->entry.published&&enemy->entry.handle);
  word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
  gh_actor_model *model=&enemy->entry.initialize.model.model;
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
  uint8_t player_raw[0x640]={0};
  const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
  uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,model->root.bytes,sizeof(baseline));
  const gh_object_view original_resource=enemy->entry.resource;
  if(d==3||d==5)registered_rear_evade(elf,elf_bytes,enemy,&player,&ik,baseline);
  if(d==4||d==5){
   r101_linked_partner(elf,elf_bytes,enemy,&player,&ik);
   goto cleanup;
  }
  if(d==1||d==3)registered_em02_grab_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player,&ik,baseline,&request,&original_resource);
  const unsigned row=d?0x650:0xb0;
  C(read_word(resource+row)&&read_word(resource+row+4));
  for(unsigned test=0;test<(d?16u:30u);++test){
   const unsigned trial=d?test:test%15;
   const int pursuit=test>=15;
   uint8_t *raw=model->root.bytes;memcpy(raw,baseline,sizeof(baseline));
   work.room=trial==1?0x101:0x100;enemy->entry.request=request;enemy->entry.resource=original_resource;
   enemy->entry.published=1;model->native_identity=model;init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
   word_at(raw+0x2f4,0x1300);word_at(raw+0x548,0x004a004a);word_at(raw+0x16c4,pursuit?3:1);
   word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x6ec,0);
   landing_release_probe release={.actor=&model->root,.reject=1};
   const gh_actor_motion_bindings bindings={.model=model,.work=&work,.resource=resource,
     .resource_bytes=resource_bytes,.ik_globals=&ik,.effect=landing_release,.context=&release};
   enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};enemy->b.canonical_rate=NULL;
   switch(trial){
    case 2:enemy->entry.request.dependency_flags=1;break;
    case 3:model->native_identity=NULL;break;
    case 4:enemy->entry.published=0;break;
    case 5:enemy->entry.request.entry_number++;break;
    case 6:enemy->entry.resource.file_extent_known=0;break;
    case 7:enemy->motion.motion.b.resource_bytes--;break;
    case 8:word_at(raw+0x6ec,1);break;
    case 9:raw[0x2f7]=1;break;
    case 10:raw[0x2f6]=2;break;
    case 11:enemy->entry.request.object_kind=0x203;break;
    case 12:word_at(raw+0x16c4,5);break;
    case 13:enemy->entry.resource.kind=0x203;break;
    case 14:init->enemy_actors[enemy->entry.slot]=NULL;break;
    case 15:word_at(raw+0x16c4,3);break;
   }
   gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt random=init->random;
   gh_enemy202_move move={.stage=8,.pending_ai_pc=0x218c48};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   if(trial>=2){
    if(move.substate67_motion.active)fprintf(stderr,"destination negative dep%X trial%u pc%X\n",request.dependency_kind,trial,move.frontier);
    C(!move.substate67_motion.active&&!release.attempts);
   }else{
    gh_actor_motion_call *call=&move.substate67_motion;
    C(move.frontier==0x306200&&call->active&&call->pending&&call->release_previous&&
      call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4)&&
      !call->start_frame_bits&&call->blend_frames==10&&release.attempts==1);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x306200&&release.attempts==2&&!release.accepted);
    release.reject=0;
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&call->complete&&release.accepted==1);
    const unsigned attempts=release.attempts;
    /* 219434 can commit a turn before its pose sample. A retry must retain
     * this completed original call despite the new state/variant. */
    word_at(raw+0x2f4,0x01000800);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&release.attempts==attempts);
    /* The completed original turn calls 262AA8. Mode1 retains its actual
     * near-range path and positive destination timer; no replacement draw. */
    word_at(raw+0x618,0x42c80000);word_at(raw+0x760,0);word_at(raw+0x16c0,0x43fa0000);
    move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x214298,.substate67_stage=52};
    (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
    C(move.frontier!=0x262aa8&&read_word(raw+0x2f4)==0x1300&&!move.substate67_motion.active);
   }
   C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x004a004a);
  }
  if(d==2)registered_md1_destination_idle(elf,elf_bytes,enemy,&player,&ik,baseline,&request,&original_resource);
 cleanup:
  init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;model->native_identity=model;
  enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
  C(!gh_enemy_entry_abort_prefix(&enemy->entry));
  gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
  C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 puts("PASS registered mode1 destination EM00/02/03 and mode3 EM00 original B0/650 rows, two rooms, effect-release/constructor retry, no HP/MT changes and13 owner/unsupported-mode guards");
}
