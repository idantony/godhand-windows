/* Genuine factory-selected MD0/MD1/MD4. The source caller chooses its row; this fixture
 * observes its real C1 constructor pause and complete bound continuation. */
static void registered_em02_grab_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t bytes,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_motion_ik_globals *ik,const uint8_t *baseline,const gh_enemy_request *request,
 const gh_object_view *original_resource)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_game_init_state *init=entry->b.init;gh_boot_work *work=entry->b.work;
 const unsigned occurrence=entry->initialize.model.occurrence;
 const size_t row=request->dependency_kind==0x200?0x50c:0x7cc;
 gh_bundle_entry md;C((occurrence==0||occurrence==1||occurrence==4)&&
   !gh_enemy_bundle_find(resource,bytes,"MD",occurrence,&md)&&md.bytes==model->script.bytes&&md.size==model->script.size);
 const gh_model_view script=model->script;const int16_t room=work->room;
 const uint32_t handle=entry->handle;
 const uint32_t player_z=read_word(player->bytes+0xf8);word_at(player->bytes+0xf8,0x3f800000);
 /* This fixture starts from the EntryEm prefix. Supply the same actor,
  * ELF and room binding as the full enemy entry for each synthetic spawn.
  * Changing Work alone must leave the old spawn invalid. */
 const uint16_t original_room = entry->entry_room;
 gh_enemy_actor *original_owner = entry->actor_owner;
 const gh_enemy_entry_bindings original_bindings = entry->b, original_actor_bindings = enemy->b.entry;
 for (unsigned trial = 0; trial < 22; ++trial) {
   uint8_t *raw = model->root.bytes;
   memcpy(raw, baseline, GH_EM202_BYTES);
   entry->request = *request;
   entry->resource = *original_resource;
   entry->published = 1;
   entry->handle = handle;
   model->native_identity = model;
   model->enemy_entry = entry;
   model->script = script;
   entry->initialize.model.occurrence = occurrence;
   init->enemy_actors[entry->slot] = &entry->object;
   work->room = trial == 1 ? 0x105 : 0x101;
   entry->actor_owner = enemy;
   entry->entry_room = (uint16_t)work->room;
   entry->b.boot_elf = elf;
   entry->b.boot_elf_bytes = elf_bytes;
   enemy->b.entry = entry->b;
   const int mirrored = !occurrence && trial == 1;
   raw[0x17c3] = (uint8_t)mirrored;
   word_at(raw + 0x2f4, 0x4b00);
   word_at(raw + 0x548, 0x004a004a);
   word_at(raw + 0x16c4, 0);
   word_at(raw + 0x6e4, 0);
   word_at(raw + 0x6e8, 0);
   word_at(raw + 0x6ec, 0);
   word_at(raw + 0x5a8, 0x3f800000);
   word_at(raw + 0x570, 7);
   word_at(raw + 0x574, 2);
   landing_release_probe release = {.actor = &model->root, .reject = 1};
   const gh_actor_motion_bindings bindings = {.model = model,
                                              .work = work,
                                              .resource = resource,
                                              .resource_bytes = bytes,
                                              .ik_globals = ik,
                                              .effect = landing_release,
                                              .context = &release};
   enemy->motion.motion = (gh_actor_motion){.b = bindings, .bound = 1, .complete = 1};
   model->motion_owner = &enemy->motion.motion;
   enemy->b.canonical_rate = NULL;
   switch (trial) {
   case 3:model->script.bytes++;break;
   case 4:init->enemy_actors[entry->slot]=NULL;break;
   case 5:entry->resource.file_extent_known=0;break;
   case 6:enemy->motion.motion.b.resource_bytes--;break;
   case 7:word_at(raw+0x6ec,1);break;
   case 8:entry->request.dependency_flags=1;break;
   case 9:entry->request.object_kind=0x203;break;
   case 10:entry->request.dependency_kind=request->dependency_kind==0x203?0x202:0x203;break;
   case 11:entry->initialize.model.occurrence=occurrence==1?0:1;break;
   case 12:model->enemy_entry=NULL;break;
   case 13:entry->resource.file_extent--;break;
   case 14:raw[0x2f7]=1;break;
   case 15:raw[0x2f6]=2;break;
   case 19:entry->entry_room^=1;break;
   case 20:entry->actor_owner=NULL;break;
   case 21:entry->b.boot_elf_bytes--;break;
   case 16:case 17:case 18:
    work->room=0x100;raw[0x640]=20;entry->request.entry_number=20;
    if(trial==16)model->native_identity=NULL;
    else if(trial==17)model->script.bytes++;
    else entry->handle^=0x10000u;
    break;
  }
  const gh_game_mt random=init->random;
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x234d30};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  gh_actor_motion_call *call=&move.substate67_motion;
  if(trial>=3){
   if(move.frontier!=0x234d30)fprintf(stderr,"line denied trial%u pc%X\n",trial,move.frontier);
   C(move.frontier==0x234d30&&!call->active&&!release.attempts);
  }else{
   if(move.frontier!=0x306200)fprintf(stderr,"MD4 grab trial%u pc%X stage%u call%u MD%u\n",trial,move.frontier,move.substate67_stage,call->active,entry->initialize.model.occurrence);
   C(move.frontier==0x306200&&call->active&&call->pending&&call->release_previous&&
      call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4)&&
      !call->start_frame_bits&&call->blend_frames==10&&call->flags==2u*mirrored&&release.attempts==1);
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x306200&&release.attempts==2&&!release.accepted);
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&call->complete&&release.accepted==1&&raw[0x2f6]==1);
   const unsigned attempts=release.attempts;const uint32_t tracking=read_word(raw+0x5f0),yaw=read_word(raw+0x104);
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&release.attempts==attempts&&read_word(raw+0x5f0)==tracking&&read_word(raw+0x104)==yaw);
   if(mirrored){
    raw[0x17c3]=0;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x234d30&&release.attempts==attempts);
    raw[0x17c3]=1;
   }
   enemy->motion.motion.sequence_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x234d30&&release.attempts==attempts);
  }
  C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x004a004a);
 }
 entry->request=*request;entry->resource=*original_resource;entry->published=1;entry->handle=handle;model->native_identity=model;
 model->enemy_entry=entry;model->script=script;entry->initialize.model.occurrence=occurrence;
 init->enemy_actors[entry->slot]=&entry->object;work->room=room;
 entry->entry_room=original_room;entry->actor_owner=original_owner;
 entry->b=original_bindings;enemy->b.entry=original_actor_bindings;
 memcpy(model->root.bytes,baseline,GH_EM202_BYTES);word_at(player->bytes+0xf8,player_z);
 printf(
     "PASS canonical dep%X actual MD%u grab row%zX start0blend10C1, constructor pause/resume and bound-phase1 no-repeat, wrongSEQ continuation and19 owner/resource/unarmed guards including R100 legacy disguises, no HP or MT changes across rooms\n",
     request->dependency_kind, occurrence, row);
}
