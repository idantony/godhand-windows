static void transform_counter_component(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects)
{
 gh_effect_create_bindings active_effects=*effects;
 active_effects.storage.actor_match=gh_effect_create_actor_match;
 active_effects.storage.context=active_effects.storage.effects;effects=&active_effects;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_game_mt random=e->b.init->random;const gh_core_save_view saved_save=e->b.save;
 const int16_t room=e->b.work->room;
 const uint8_t grab_count=e->b.init->enemies[0x53c];e->b.init->enemies[0x53c]=1;
 uint8_t save[0x20]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 _Alignas(16) uint8_t player_bytes[0x700]={0};tf_put(player_bytes+0x548,0x00640064);
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 memcpy(player.alias_f0,e->object.view.alias_f0,16);
 const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 const gh_actor_motion_bindings previous=motion->b;
 const gh_actor_motion saved_motion=*motion;
 original_motion_release_fixture release={effects,&e->object.view,0,0,0};
 transform_attack_sound_probe sound={.entry=e};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=transform_attack_sound;motion->b.sound_context=&sound;
 gh_game_pl_camera camera={0};gh_game_camera *saved_camera=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,&player,1};
 const uint32_t root_flags=word((uint8_t*)e->b.work+0x5e4);
 tf_put((uint8_t*)e->b.work+0x5e4,root_flags&~0x20000000u);
 unsigned frames=0,pauses=0,rate_retries=0;
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned variant=0;variant<2;++variant)for(unsigned direction=0;direction<2;++direction){
  memcpy(a,saved,sizeof(saved));e->b.work->room=direction?0x104:0x102;memset(save,0,sizeof(save));
  tf_put(a+0x2f4,variant?0x01006900:0x6900);a[0x17c3]=(uint8_t)mirror;
  tf_put(a+0x618,0x42c80000);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x5a8,0x3f800000);
  tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);tf_put(a+0x16ec,0);
  tf_put(a+0x6f0,0);tf_put(a+0x708,0);tf_put(a+0x173c,0x40000000);tf_put(a+0x16d0,0x04200002);
  memcpy(player.alias_f0,e->object.view.alias_f0,16);float xyz[3];memcpy(xyz,player.alias_f0,12);xyz[0]+=direction?-10:10;xyz[2]+=10;memcpy(player.alias_f0,xyz,12);
  e->b.init->random=random;gh_game_mt expected=random;uint32_t draw;
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  unsigned count=0;int exit_seen=0;
  do{
   gh_enemy202_move move={.stage=3,.pending_ai_pc=0x23afd8,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_enemy_actor_bindings sampling=*b;float rate=*b->canonical_rate;
   gh_enemy_move_actor sample_runtime=runtime;sample_runtime.bindings=&sampling;sampling.canonical_rate=&rate;
   if(!count)memcpy(&rate,&(uint32_t){0x7fc00000},4);
   gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(!count){
    TM_CHECK(status&&move.frontier==0x157c18&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
    uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
    TM_CHECK(gh_enemy_devil_move_00208be0(&move,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     move.frontier==0x157c18&&!memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
    rate=*b->canonical_rate;status=gh_enemy_devil_move_00208be0(&move,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);++rate_retries;
   }
   if(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48){
    const gh_game_mt paused=e->b.init->random;const uint32_t turns=word(a+0x5f0);
    status=gh_enemy_devil_move_00208be0(&move,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    TM_CHECK(word(a+0x5f0)==turns&&!memcmp(&paused,&e->b.init->random,sizeof(paused)));++pauses;
   }
   if(status)fprintf(stderr,"COUNTER69 mirror%u variant%u direction%u frame%u status%u pc%08X stage%u state%X\n",mirror,variant,direction,count,status,move.frontier,move.substate67_stage,word(a+0x2f4));
   TM_CHECK(!status&&move.original_returned&&!move.enemy);
   const size_t row=motion->original_call.blend_frames==3?0x1d50:0x1d58;
   TM_CHECK(motion->motion.offset==word(e->resource.bytes+row)&&motion->sequence_offset==word(e->resource.bytes+row+4)&&
    motion->original_call.complete&&motion->original_call.release_previous&&!motion->original_call.start_frame_bits&&
    motion->original_call.flags==2u*mirror&&motion->flags==2u*mirror);
   if(row==0x1d58)exit_seen=1;
   if(!count){
    TM_CHECK(a[0x2f6]==1&&word(a+0x5f0)==4&&(!variant?!word(a+0x604):(word(a+0x604)&0x80000000u)));
    const gh_object_view resource=e->resource;const gh_actor_motion bound=*motion;
    uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));const gh_game_mt mt=e->b.init->random;
    for(unsigned bad=0;bad<9;++bad){
     *motion=bound;e->resource=resource;memcpy(a,before,sizeof(before));
     if(bad==0)e->resource.source.generation++;if(bad==1)motion->b.resource=NULL;
     if(bad==2)motion->b.borrowed_resource_handle=1;if(bad==3)motion->original_call.release_previous=0;
     if(bad==4)motion->original_call.blend_frames=10;if(bad==5)motion->sequence_offset++;
     if(bad==6)motion->original_call.start_frame_bits=0x3f800000;if(bad==7)motion->b.model->motion_owner=NULL;
     if(bad==8){motion->original_call.blend_frames=motion->blend_frames=10;
      motion->original_call.motion_offset=motion->motion.offset=word(resource.bytes+0x1d58);
      motion->original_call.candidate_offset=motion->sequence_offset=word(resource.bytes+0x1d5c);}
     gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x23afd8,.devil_selector=transform_reaction_unused_selector};
     TM_CHECK(gh_enemy_devil_move_00208be0(&denied,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      !memcmp(before,a,sizeof(before))&&!memcmp(&mt,&e->b.init->random,sizeof(mt)));
     bound.b.model->motion_owner=motion;
    }
    *motion=bound;e->resource=resource;memcpy(a,before,sizeof(before));
   }
   ++frames;++count;
  }while(a[0x2f5]==0x69&&count<200);
  TM_CHECK(count>2&&count<200&&exit_seen&&!word(a+0x2f4)&&!sound.pending&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  gh_actor_motion_call end={0};TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&end,motion,original_motion_release,&release)&&
   !gh_actor_motion_call_release_step_002a84a8(&end));
 }
 printf("PASS own220 counter69: %u complete native frames, %u SEQ retries, both variants/mirrors/directions, authored1D50/1D58 C1 and exact two MT, nine identity refusals, %u real sample retries\n",frames,pauses,rate_retries);
 *motion=saved_motion;motion->b=previous;e->b.init->active_camera=saved_camera;tf_put((uint8_t*)e->b.work+0x5e4,root_flags);
 memcpy(a,saved,sizeof(saved));e->b.work->room=room;e->b.save=saved_save;e->b.init->random=random;
 e->b.init->enemies[0x53c]=grab_count;
}
