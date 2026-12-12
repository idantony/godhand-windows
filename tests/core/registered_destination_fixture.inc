/* Real factory/resource ownership; original mode1 rows, no room/stamp gate. */
static void registered_destination_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
{
 const unsigned dependencies[]={0x200,0x202,0x203,0x203};
 for(unsigned d=0;d<4;++d){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
  C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
  gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
  gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
  C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
    !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
  int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
  gh_boot_work work={.room=d==3?0x101:0x100};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
  const gh_enemy_request request={.object_kind=0x202,.dependency_kind=dependencies[d],
    .appearance=d==3?1:d==1?9:5,.entry_number=d==3?0:d==0?10:d==1?18:11,
    .flags=d==3?0:d==1?0x14000004u:0x04000000u};
  const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
    .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
  const gh_actor_model_status prefix=gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original);
  if(prefix!=GH_ACTOR_MODEL_UNSUPPORTED||enemy->entry.frontier!=0x28ebf0)
   fprintf(stderr,"destination factory dep%X status%u pc%X published%u handle%u\n",dependencies[d],prefix,enemy->entry.frontier,enemy->entry.published,enemy->entry.handle);
  C(prefix==GH_ACTOR_MODEL_UNSUPPORTED&&
    enemy->entry.frontier==0x28ebf0&&enemy->entry.published&&enemy->entry.handle);
  word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
  gh_actor_model *model=&enemy->entry.initialize.model.model;
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
  uint8_t player_raw[0x640]={0};
  const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
  uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,model->root.bytes,sizeof(baseline));
  const gh_object_view original_resource=enemy->entry.resource;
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
    if(move.substate67_motion.active)fprintf(stderr,"destination negative dep%X trial%u pc%X\n",dependencies[d],trial,move.frontier);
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
  init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;model->native_identity=model;
  enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
  C(!gh_enemy_entry_abort_prefix(&enemy->entry));
  gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
  C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 puts("PASS registered mode1 destination EM00/02/03 and mode3 EM00 original B0/650 rows, two rooms, effect-release/constructor retry, no HP/MT changes and13 owner/unsupported-mode guards");
}
