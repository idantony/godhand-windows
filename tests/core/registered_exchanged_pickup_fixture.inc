/* Original TXE0 factory, mode8 C0/C8, then23F970's same-resource488/48C.
 * Effect consumer is a release contract probe, not a rendered-effect claim. */
static void registered_exchanged_pickup_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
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
 gh_boot_work work={.room=0x102};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,.dependency_flags=1,.entry_number=4};
 const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
 C(gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
   enemy->entry.frontier==0x28ebf0&&enemy->entry.published);
 word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=model->root.bytes;
 C(read_word(raw+0x564)==0x227&&enemy->entry.initialize.model.occurrence==0&&
   gh_enemy_entry_model_has_registered_resource(model));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 uint8_t player_raw[0x640]={0};
 const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
 uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,raw,sizeof(baseline));
 const gh_object_view original_resource=enemy->entry.resource;const gh_model_view md=model->script;
 for(unsigned trial=0;trial<19;trial++){
  memcpy(raw,baseline,sizeof(baseline));enemy->entry.request=request;enemy->entry.resource=original_resource;
  model->native_identity=model;model->script=md;init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
  work.room=trial==1?0x100:0x102;
  word_at(raw+0x2f4,0x1300);word_at(raw+0x548,0x01420142);word_at(raw+0x16c4,8);
  word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x6ec,0);
  landing_release_probe release={.actor=&model->root,.reject=1};
  gh_actor_motion_bindings binding={.model=model,.work=&work,.resource=resource,
    .resource_bytes=resource_bytes,.ik_globals=&ik,.effect=landing_release,.context=&release};
  enemy->motion.motion=(gh_actor_motion){.b=binding,.bound=1,.complete=1};enemy->b.canonical_rate=NULL;
  switch(trial){
   case 2:enemy->entry.request.dependency_flags=3;break;
   case 3:model->native_identity=NULL;break;
   case 4:enemy->entry.resource.source.generation++;break;
   case 5:enemy->entry.request.entry_number++;break;
   case 6:enemy->entry.resource.file_extent_known=0;break;
   case 7:enemy->motion.motion.b.resource_bytes--;break;
   case 8:word_at(raw+0x6ec,1);break;
   case 9:raw[0x2f7]=1;break;
   case 10:raw[0x2f6]=2;break;
   case 11:enemy->entry.request.object_kind=0x203;break;
   case 12:word_at(raw+0x16c4,3);break;
   case 13:enemy->entry.resource.kind=0x203;break;
   case 14:init->enemy_actors[enemy->entry.slot]=NULL;break;
   case 15:model->script.bytes++;break;
   case 16:word_at(raw+0x1644,1);break;
   case 17:raw[0x2f6]=1;break;
   case 18:word_at(raw+0x564,0x200);break;
  }
  gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt random=init->random;
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x218c48};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes));
  gh_actor_motion_call *call=&move.substate67_motion;
  if(trial>=2){
   C(move.frontier==0x218c48&&!call->active&&!release.attempts);
  }else{
   C(move.frontier==0x306200&&call->active&&call->pending&&call->release_previous&&
     call->motion_offset==read_word(resource+0xc0)&&call->candidate_offset==read_word(resource+0xc8)&&
     call->blend_frames==10&&!call->start_frame_bits&&!call->flags&&release.attempts==1);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x306200&&release.attempts==2&&!release.accepted);
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x157c18&&call->complete&&release.accepted==1);
   const unsigned attempts=release.attempts;
   word_at(raw+0x2f4,0x01000800);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x157c18&&release.attempts==attempts);
   /* A new component frame must retain the authenticated C0/C8 C1 too. */
   word_at(raw+0x2f4,0x00011300);
   gh_enemy202_move fresh={.stage=8,.pending_ai_pc=0x218c48};
   C(gh_enemy202_move_00208be0(&fresh,enemy,&player,elf,elf_bytes)&&
     fresh.frontier==0x157c18&&!fresh.substate67_motion.active&&release.attempts==attempts);
   /* Expired timer wins even when already at the destination: call the
    * original chooser, rather than manufacture a pickup animation. */
   uint8_t before_expiry[GH_EM202_BYTES];memcpy(before_expiry,raw,sizeof(before_expiry));
   word_at(raw+0x2f4,0x00011300);word_at(raw+0x16c0,0);raw[0x1864]=0;
   memcpy(raw+0x16b0,model->root.alias_f0,12);
   gh_enemy202_move expired=move;expired.substate67_stage=99;
   (void)gh_enemy202_move_00208be0(&expired,enemy,&player,elf,elf_bytes);
   C(expired.frontier!=0x2705d8&&read_word(raw+0x2f4)!=0x7300&&
     !read_word(raw+0x16c0)&&release.attempts==attempts&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(raw,before_expiry,sizeof(before_expiry));
   /* Resume the committed original call; only the branch inputs change.
    * This isolates arrival from the absent enclosing body/terrain services. */
   word_at(raw+0x2f4,0x00011300);memcpy(raw+0x16b0,model->root.alias_f0,12);
   word_at(raw+0x16c0,0x43960000);const float rate=1;enemy->b.canonical_rate=&rate;
   (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(read_word(raw+0x2f4)==0x7300&&release.attempts==attempts&&
     enemy->motion.motion.original_call.complete&&!enemy->motion.motion.step_stage);
   /* Same authenticated MD0 reaches the original pickup clip. */
   enemy->b.canonical_rate=NULL;move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x157c18&&
     move.substate67_motion.complete&&move.substate67_motion.motion_offset==read_word(resource+0x488)&&
     move.substate67_motion.candidate_offset==read_word(resource+0x48c)&&
     move.substate67_motion.blend_frames==3&&move.substate67_motion.release_previous&&raw[0x2f6]==1);
   const gh_actor_motion issued=enemy->motion.motion;
   enemy->motion.motion.original_call.complete=0;
   gh_enemy202_move bad_pickup={.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&bad_pickup,enemy,&player,elf,elf_bytes)&&
     bad_pickup.frontier==0x23f970&&!bad_pickup.substate67_motion.active);
   enemy->motion.motion=issued;
   gh_enemy202_move resume_pickup={.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&resume_pickup,enemy,&player,elf,elf_bytes)&&
     resume_pickup.frontier==0x157c18&&!resume_pickup.substate67_motion.active);
  }
  C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x01420142);
 }
 init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;model->native_identity=model;model->script=md;
 enemy->entry.request=request;enemy->entry.resource=original_resource;
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 puts("PASS real TXE0 exchanged227 mode8 C0/C8 ->arrival7300 ->488/48C, two rooms, release/sample/turn/new-frame retries, seventeen source/owner rejects and zeroHP/MT changes");
}
