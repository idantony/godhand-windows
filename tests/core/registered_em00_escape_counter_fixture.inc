/* Real plain MD0, original25BCC0 constructor and post-sampler C boundaries. */
static void registered_em00_escape_counter_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t bytes,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const uint8_t *baseline)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_boot_work *work=entry->b.work;uint8_t *raw=model->root.bytes;
 const gh_enemy_request request=entry->request;const gh_object_view original=entry->resource;
 const gh_model_view script=model->script;const uint32_t handle=entry->handle;
 const uint32_t player_kind=read_word(player->bytes+0x2fc);word_at(player->bytes+0x2fc,0x01000000);
 const uint8_t stage=((uint8_t*)work)[0x5b1];((uint8_t*)work)[0x5b1]=0;
 gh_game_collision_solids solids={0};gh_collision_solid_unit *unit=NULL;uint32_t pc=0;
 C(!gh_collision_solid_create_unit_001346f8(&solids,entry->b.room_heap,&entry->object.view,1,0x3f800000,&unit,&pc)&&unit);
 enemy->b.solids=&solids;gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 for(unsigned trial=0;trial<12;++trial){
  memcpy(raw,baseline,GH_EM202_BYTES);entry->request=request;entry->resource=original;
  entry->published=1;entry->handle=handle;model->native_identity=model;model->script=script;
  const unsigned hp=trial==1?40:74;word_at(raw+0x548,hp|(hp<<16));
  word_at(raw+0x2f4,0x01001d01);word_at(raw+0x16c4,0);word_at(raw+0x6ec,0);
  raw[0x3ac]=raw[0x3ad]=raw[0x3ae]=raw[0x3af]=0;work->room=0x101;
  landing_release_probe release={.actor=&model->root,.reject=1};
  const gh_actor_motion_bindings bindings={.model=model,.work=work,.resource=resource,
    .resource_bytes=bytes,.ik_globals=&ik,.effect=short_release_probe,.context=&release};
  enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
  const gh_actor_motion motion_before=enemy->motion.motion;
  model->motion_owner=&enemy->motion.motion;enemy->b.canonical_rate=NULL;
  switch(trial){
   case 2:raw[0x2f7]=0;break;
   case 3:raw[0x2f6]=2;break;
   case 4:model->script.bytes++;break;
   case 5:model->native_identity=NULL;break;
   case 6:entry->resource.file_extent--;break;
   case 7:entry->request.dependency_flags=1;break;
   case 8:raw[0x2f6]=1;break; /* No real528/530 call yet. */
   case 9:enemy->motion.motion.b.resource_bytes--;break;
   case 10:enemy->motion.motion.b.borrowed_resource_handle=1;break;
   case 11:work->room=0x100;raw[0x640]=20;entry->request.entry_number=20;model->native_identity=NULL;break;
  }
  const gh_game_mt random=entry->b.init->random;
  gh_enemy202_move move={.stage=8};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  gh_actor_motion_call *call=&move.substate67_motion;
  if(trial>=2){
   if(move.frontier!=0x24c0f0)fprintf(stderr,"MD0 counter negative%u pc%X\n",trial,move.frontier);
   C(move.frontier==0x24c0f0&&!call->active&&!release.attempts);
  }else{
   const size_t row=trial?0x530:0x528;
   if(move.frontier!=0x306200)fprintf(stderr,"MD0 counter positive%u pc%X stage%u\n",trial,move.frontier,move.substate67_stage);
   C(move.frontier==0x306200&&call->pending&&call->release_previous&&release.attempts==1&&
     call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4)&&
     !call->start_frame_bits&&!call->blend_frames&&!call->flags&&raw[0x2f6]==0);
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x306200&&release.attempts==2&&read_word(raw+0x548)==(hp|(hp<<16)));
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&call->complete&&raw[0x2f6]==1&&raw[0x568]==trial&&
     read_word(raw+0x548)==(hp|(hp<<16)));
   const unsigned attempts=release.attempts;uint8_t paused[GH_EM202_BYTES];memcpy(paused,raw,sizeof(paused));
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&release.attempts==attempts&&!memcmp(paused,raw,sizeof(paused)));
   const gh_actor_motion bound=enemy->motion.motion;
   /* Real25BECC HEAT continuation: enter HIT233 for the real50 Take, then
    * A missing leaf dependency must retain stage234; repairing it awards10
    * once and reaches the existing sampler boundary without replaying HIT. */
   uint8_t heat_before[sizeof(entry->b.init->heat)];memcpy(heat_before,entry->b.init->heat,sizeof(heat_before));
   const gh_core_save_view save_before=entry->b.save;const uint8_t difficulty=save_before.bytes[0x1f];
   const uint32_t hp_before=read_word(raw+0x548),hit_flag_before=read_word(raw+0x5f4);
   word_at(raw+0x548,hp_before);word_at(raw+0x3ac,0);
   memset(entry->b.init->heat,0,sizeof(entry->b.init->heat));word_at(entry->b.init->heat,0x42f00000);
   for(unsigned bad_heat=0;bad_heat<10;++bad_heat){
    enemy->motion.motion=bound;entry->resource=original;
    if(bad_heat==0)enemy->motion.motion.original_call.release_previous=0;
    if(bad_heat==1)enemy->motion.motion.sequence_offset++;
    if(bad_heat==2)enemy->motion.motion.original_call.start_frame_bits=0x3f800000;
    if(bad_heat==3)enemy->motion.motion.original_call.blend_frames=1;
    if(bad_heat==4)enemy->motion.motion.original_call.flags=2;
    if(bad_heat==5)enemy->motion.motion.original_call.resource_bytes--;
    if(bad_heat==6)entry->resource.source.generation++;
    if(bad_heat==7)enemy->motion.motion.b.borrowed_resource_handle=1;
    if(bad_heat==8)enemy->motion.motion.original_call.model=NULL;
    if(bad_heat==9)raw[0x2f6]=0;
    uint32_t heat_pc=0;C(gh_enemy_counter_heat_002a9978(enemy,&heat_pc)&&heat_pc==0x2a9978&&!read_word(entry->b.init->heat+4));
    raw[0x2f6]=1;C(!memcmp(&random,&entry->b.init->random,sizeof(random)));
   }
   enemy->motion.motion=bound;entry->resource=original;entry->b.save.size=0;
   gh_enemy202_move heat={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x25bcc0,.substate67_stage=233};
   const uint32_t hit_hp=(hp_before&0xffffu)|(trial?0u:24u<<16);
   C(gh_enemy202_move_00208be0(&heat,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&heat.frontier==0x2a9978&&heat.substate67_stage==234&&!read_word(entry->b.init->heat+4)&&read_word(raw+0x548)==hit_hp);
   C(gh_enemy202_move_00208be0(&heat,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&heat.frontier==0x2a9978&&heat.substate67_stage==234&&!read_word(entry->b.init->heat+4)&&read_word(raw+0x548)==hit_hp);
   entry->b.save=save_before;entry->b.save.bytes[0x1f]=1;
   C(gh_enemy202_move_00208be0(&heat,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&heat.frontier==0x157c18&&heat.substate67_stage==235&&read_word(entry->b.init->heat+4)==0x41200000&&read_word(raw+0x548)==hit_hp);
   C(gh_enemy202_move_00208be0(&heat,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&heat.frontier==0x157c18&&read_word(entry->b.init->heat+4)==0x41200000&&read_word(raw+0x548)==hit_hp&&release.attempts==attempts&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
   memcpy(entry->b.init->heat,heat_before,sizeof(heat_before));entry->b.save.bytes[0x1f]=difficulty;word_at(raw+0x548,hp_before);word_at(raw+0x5f4,hit_flag_before);
   /* 25BF20 ignores the transform result. A nonzero manager delay
    * consumes one count even with 16D0 bit 9 set. A stale invocation
    * must fail before consuming either the delay or a draw. */
   if(trial){
    const uint8_t delay=entry->b.init->enemies[0x53e];
    for(unsigned bad=0;bad<4;bad++){
     enemy->motion.motion=bound;memcpy(raw,paused,sizeof(paused));
     word_at(raw+0x548,hp);word_at(raw+0x16d0,0x04200202);
     word_at(raw+0x16d4,bad==2?0x09000000:0x08000000);word_at(raw+0x1644,0);
     entry->b.init->enemies[0x53e]=4;
     if(bad==1)enemy->motion.motion.original_call.release_previous=0;
     if(bad==3)enemy->motion.motion.original_call.candidate_offset++;
     gh_enemy202_move choose=move;choose.substate67_stage=236;
     (void)gh_enemy202_move_00208be0(&choose,enemy,player,elf,elf_bytes);
     C(entry->b.init->enemies[0x53e]==(bad?4:3)&&!choose.pending_transform_resource&&
       !memcmp(&random,&entry->b.init->random,sizeof(random)));
     if (bad == 2) {
       /* 25FE8C jumps to the ready list even with a pending wait.
        * This fixture has no ready transform, so 25BF18 still commits
        * its death substate without changing the wait or the MT. */
       C(read_word(raw + 0x2f4) == 0x202 && choose.substate67_stage != 236);
     } else if (bad)
       C(choose.frontier == 0x25fe30 || choose.frontier == 0x25bcc0 || choose.frontier == 0x24c0f0);
     else C(read_word(raw+0x2f4)==0x202&&choose.substate67_stage!=236);
    }
    entry->b.init->enemies[0x53e]=delay;memcpy(raw,paused,sizeof(paused));enemy->motion.motion=bound;
   }
   /* Genuine completed528/530 C1, post-sample terrain tail. No synthetic
    * animation completion or sound acknowledgment is used here. */
   const uint8_t ground_parts=raw[0x2b4];
   const uint32_t ground_normal=read_word(raw+0x480);
   for(unsigned terrain=0;terrain<9;++terrain){
    enemy->motion.motion=bound;entry->resource=original;
    word_at(raw+0x3ac,8);word_at(raw+0x1708,0x3f800000);word_at(raw+0x100,0x3e800000);
    gh_enemy202_move ground={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x25bcc0,
      .substate67_stage=11};
    if(terrain==1)enemy->motion.motion.original_call.release_previous=0;
    if(terrain==2)enemy->motion.motion.sequence_offset++;
    if(terrain==3)enemy->motion.motion.original_call.start_frame_bits=0x3f800000;
    if(terrain==4)enemy->motion.motion.original_call.blend_frames=1;
    if(terrain==5)enemy->motion.motion.original_call.resource_bytes--;
    if(terrain==6)entry->resource.source.generation++;
    if(terrain==7)enemy->motion.motion.b.borrowed_resource_handle=1;
    if(terrain==8)enemy->motion.motion.original_call.model=NULL;
    C(gh_enemy202_move_00208be0(&ground,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
    if(terrain){fprintf(stderr,"ground guard%u pc%X cursor%u pitch%X\n",terrain,ground.frontier,ground.death_ground_cursor,read_word(raw+0x1708));C((ground.frontier==0x26eb20||ground.frontier==0x25bcc0||ground.frontier==0x24c0f0)&&!ground.death_ground_cursor&&read_word(raw+0x1708)==0x3f800000);}
    else{
     if(ground.frontier!=0x131e10)fprintf(stderr,"ground original typed C1 missing-manager pc%X\n",ground.frontier);
     C(ground.frontier==0x131e10&&!ground.death_ground_cursor&&read_word(raw+0x1708)==0x3f800000);
     C(gh_enemy202_move_00208be0(&ground,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&ground.frontier==0x131e10&&!ground.death_ground_cursor);
     /* Real original broad-phase miss, not a fake ray callback: manager AKG
      * exists but the vertical origin ray is outside its X bounds. */
     const uint8_t akg=0;gh_game_scene_tables floor={.akg={.bytes=&akg,.size=1},.actors_ready=1};
     word_at(floor.actor_vec30,0x42c80000);word_at(floor.actor_vec40,0x43480000);
     enemy->b.actors=&floor;
     uint8_t matrix[64];memcpy(matrix,raw+0x80,64);memset(raw+0x80,0,64);
     for(unsigned d=0;d<4;++d)word_at(raw+0x80+d*20,0x3f800000);
     word_at(raw+0x80+9*4,0x3f000000);
     /* A genuine numeric boundary in the FOLLOWING275668 call freezes the
      * tail after both samples, so retry must not repeat rays or pitch. */
     C(ground_parts);word_at(raw+0x480,0x7fc00000);
     C(gh_enemy202_move_00208be0(&ground,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
     if(ground.frontier!=0x27571c)fprintf(stderr,"ground floor resume pc%X stage%u cursor%u queries%llu\n",ground.frontier,ground.substate67_stage,ground.death_ground_cursor,(unsigned long long)floor.ray.native_queries);
     C(ground.frontier==0x27571c&&ground.substate67_stage==12&&ground.death_ground_cursor==2&&floor.ray.native_queries==14);
     const uint32_t pitch=read_word(raw+0x1708);C(pitch&&pitch==read_word(raw+0x100)&&pitch!=0x3f800000);
     const uint64_t queries=floor.ray.native_queries;
     C(gh_enemy202_move_00208be0(&ground,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&ground.frontier==0x27571c&&floor.ray.native_queries==queries&&read_word(raw+0x1708)==pitch);
     memcpy(raw+0x80,matrix,64);word_at(raw+0x480,ground_normal);enemy->b.actors=NULL;
    }
    C(!memcmp(&random,&entry->b.init->random,sizeof(random))&&release.attempts==attempts);
   }
   enemy->motion.motion=bound;entry->resource=original;word_at(raw+0x3ac,0);
   enemy->motion.motion.sequence_offset++;
   gh_enemy202_move fresh={.stage=8};
   C(gh_enemy202_move_00208be0(&fresh,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     fresh.frontier==0x24c0f0&&release.attempts==attempts);
   for(unsigned bad_call=0;bad_call<4;++bad_call){
    enemy->motion.motion=bound;model->native_identity=model;
    work->room=0x100;raw[0x640]=20;entry->request.entry_number=20;
    if(!bad_call)enemy->motion.motion.original_call.release_previous=0;
    if(bad_call==1)enemy->motion.motion.sequence_offset++;
    if(bad_call==2)model->native_identity=NULL;
    if(bad_call==3)enemy->motion.motion.original_call.work=NULL;
    gh_enemy202_move denied={.stage=8};
    C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      denied.frontier==0x24c0f0&&release.attempts==attempts);
    denied=(gh_enemy202_move){.stage=10,.dispatch_pc=0x24c0f0,.state1_phase=6,.pending_ai_pc=0x25bcc0};
    C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      denied.frontier==0x25bcc0&&release.attempts==attempts);
   }
   entry->request=request;raw[0x640]=(uint8_t)request.entry_number;model->native_identity=model;work->room=0x101;
   /* Original ROTATE/TRANSLATE/tail no longer reads the prior sampler call.
    * Reuse the pre-call motion exactly as the existing post-sample fixture. */
   enemy->motion.motion=motion_before;model->motion_owner=&enemy->motion.motion;
   word_at(raw+0x2f4,0x0202);raw[0x3ac]=raw[0x3ad]=raw[0x3ae]=raw[0x3af]=0;
   gh_enemy202_move post=move;post.substate67_stage=237;
   (void)gh_enemy202_move_00208be0(&post,enemy,player,elf,elf_bytes);
   if(post.frontier==0x25bcc0||post.frontier==0x24c0f0||post.frontier==0x14fb48)
    fprintf(stderr,"MD0 counter post%u pc%X stage%u\n",trial,post.frontier,post.substate67_stage);
   C(post.frontier!=0x25bcc0&&post.frontier!=0x24c0f0&&post.frontier!=0x14fb48&&release.attempts==attempts);
   post.pending_ai_pc=0x25bcc0;post.death_effect_cursor=0;
   C(gh_enemy_sequence_effects_0014fb48(&post)==GH_ACTOR_MOTION_OK);
   enemy->motion.motion=bound;
  }
  C(!memcmp(&random,&entry->b.init->random,sizeof(random))&&read_word(raw+0x548)==(hp|(hp<<16)));
 }
 memcpy(raw,baseline,GH_EM202_BYTES);entry->request=request;entry->resource=original;
 entry->published=1;entry->handle=handle;model->native_identity=model;model->script=script;
 word_at(player->bytes+0x2fc,player_kind);((uint8_t*)work)[0x5b1]=stage;
 C(!gh_collision_solid_release_unit_001347e8(&solids,&entry->object.view,&pc)&&gh_collision_solid_units_empty(&solids));
 enemy->b.solids=NULL;
 puts("PASS real MD0 original escaped-counter528/530 preview C1 binding+cleanup and sampler retries, fresh-phase1 wrongSEQ rejection, ten identity/phase/borrowed/R100-disguise guards, post-sampler empty-stream continuation without old-call recheck; constructor preview leaves HP/fullMT unchanged");
}
