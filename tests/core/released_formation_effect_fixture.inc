/* Actual factory actor -> original selected6B0 -> pending SEQ -> existing EST,
 * emitter/ESP/draw/lifetime services. No hardware audio claim at the sound seam. */
static int verify_released_formation_effect(gh_disc *disc,const gh_bundle *room,
 gh_enemy_actor *enemy,gh_game_title_player *player,const gh_scene_nearcheck *navigation,
 const gh_object_opacity_environment *opacity,const gh_effect_create_bindings *source,
 const uint8_t *elf,size_t elf_size)
{
 uint8_t *p=enemy->entry.object.view.bytes,saved[0x1978];memcpy(saved,p,sizeof(saved));
 const gh_actor_motion saved_motion=enemy->motion.motion;
 gh_game_init_state *init=enemy->entry.b.init;const gh_game_mt saved_rng=init->random;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *owner=calloc(1,sizeof(*owner));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&owner&&esp&&emit&&!gh_game_effects_initialize_00305a68(owner,esp,0x100180,emit,0x26060,core,core_bytes,room));
 gh_effect_create_bindings effects=*source;effects.storage=(gh_effect_release_bindings){.effects=owner,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060};
 memcpy(p+0x2f4,&(uint32_t){0x1500},4);memset(p+0x16c4,0,4);memset(p+0x3ac,0,2);
 memcpy(p+0x618,&(uint32_t){0x3fa5a77d},4);memcpy(p+0x5a8,&(float){1},4);
 enemy->motion.motion.b.sound=record_stamp19_attack_sound;enemy->motion.motion.b.sound_context=enemy;
 gh_game_mt_seed_0030f2b0(&init->random,0);gh_game_mt selected=init->random;uint32_t draw;
 CHECK(!gh_game_mt_next_0030f348(&selected,&draw)&&draw%3u==2);
 gh_enemy202_move first={.stage=10};
 CHECK(!gh_enemy202_move_bind_navigation(&first,navigation)&&!gh_enemy202_move_bind_opacity(&first,opacity));
 CHECK(!gh_enemy202_move_00208be0(&first,enemy,&player->view,elf,elf_size)&&first.original_returned&&
   first.reaction_resource_offset==0x6b0&&first.substate67_motion.complete&&
   first.substate67_motion.release_previous&&enemy->motion.motion.original_call.release_previous&&
   !memcmp(&selected,&init->random,sizeof(selected)));
 gh_enemy202_move next={.stage=10};
 CHECK(!gh_enemy202_move_bind_navigation(&next,navigation)&&!gh_enemy202_move_bind_opacity(&next,opacity));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size);
 fprintf(stderr,"formation2D source%u status%d pc%08X count%u cursor%u seq%zx\n",p[0x640],status,next.frontier,
   word(p+0x3ae)&0xffffu,next.death_effect_cursor,enemy->motion.motion.sequence_offset);
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&next.frontier==0x306528&&
   (word(p+0x3ae)&0xffffu)==1&&!next.death_effect_cursor&&!next.death_effect_create.active);
 const gh_game_mt paused_rng=init->random;const uint8_t member=p[0x3b1],flags=p[0x3b9],part=p[0x3b8];
 const uint32_t mode=word(p+0x3b4);
 for(unsigned bad=0;bad<4;bad++){
  if(bad==0)p[0x3b1]=0x2c;if(bad==1)p[0x3b9]=7;if(bad==2)p[0x3b8]=0;
  if(bad==3)memcpy(p+0x3b4,&(uint32_t){1},4);
  CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    next.frontier==0x14fb48&&!next.death_effect_cursor&&!next.death_effect_create.active&&
    !memcmp(&paused_rng,&init->random,sizeof(paused_rng)));
  p[0x3b1]=member;p[0x3b9]=flags;p[0x3b8]=part;memcpy(p+0x3b4,&mode,4);
 }
 CHECK(!gh_enemy202_move_bind_impact(&next,&effects));
 CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&next.original_returned&&
   next.death_effect_cursor==1&&next.death_effect_create.complete&&next.death_effect_create.row==4);
 const gh_game_mt completed_rng=init->random;uint8_t completed[sizeof(saved)];memcpy(completed,p,sizeof(completed));
 CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&
   !memcmp(&completed_rng,&init->random,sizeof(completed_rng))&&!memcmp(completed,p,sizeof(completed)));
 CHECK(!verify_stamp19_attack_effect(&next,&effects,enemy,&player->view,init,enemy->b.actors,elf,elf_size));
 gh_effect_create_forget_on_owner_destroy(owner);free(emit);free(esp);free(owner);free(core);
 memcpy(p,saved,sizeof(saved));enemy->motion.motion=saved_motion;init->random=saved_rng;
 printf("PASS real formation dep%X frame1 SEQ58:2D,4 queue rejects/noMT,resource-bound part15 warp/trail lifecycle and retry without duplicate\n",word(p+0x564));
 return 0;
}

/* Real factory MD1 owners and both original25E790 default row pairs.
 * Fixture actor state is explicit; production replay supplies the lethal hit. */
static int verify_released_formation_standing_death(gh_enemy_actor *enemy)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 uint8_t *p=model->root.bytes,saved[0x1978];memcpy(saved,p,sizeof(saved));
 const gh_actor_motion saved_motion=enemy->motion.motion;
 const gh_object_view resource=enemy->entry.resource;
 const gh_model_view script=model->script;const struct gh_actor_motion *old_owner=model->motion_owner;
 gh_game_init_state *init=enemy->entry.b.init;const gh_game_mt random=init->random;
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
 for(unsigned row=0x338;row<=0x340;row+=8){
  memcpy(p,saved,sizeof(saved));enemy->motion.motion=saved_motion;
  memcpy(p+0x2f4,&(uint32_t){0x00010002},4);memset(p+0x54a,0,2);
  memset(p+0x3ac,0,4);memcpy(p+0x570,&(uint32_t){0xffff},4);memset(p+0x574,0,4);
  gh_actor_motion_call call={0};gh_actor_motion *motion=&enemy->motion.motion;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
    word(resource.bytes+row),word(resource.bytes+row+4),0,5,0,1));
  CHECK(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion->original_call.release_previous);
  p[0x434]|=8;
  const gh_actor_motion bound=*motion;uint8_t bound_actor[sizeof(saved)];memcpy(bound_actor,p,sizeof(saved));
  for(unsigned bad=0;bad<12;bad++){
   *motion=bound;memcpy(p,bound_actor,sizeof(saved));model->motion_owner=motion;
   enemy->entry.resource=resource;model->script=script;model->native_identity=model;
   switch(bad){
    case 0:motion->original_call.release_previous=0;break;
    case 1:motion->original_call.complete=0;break;
    case 2:motion->original_call.resource++;break;
    case 3:motion->original_call.candidate_offset+=4;break;
    case 4:motion->blend_frames=3;break;
    case 5:enemy->entry.resource.file_extent_known=0;break;
    case 6:model->script.bytes++;break;
    case 7:model->native_identity=NULL;break;
    case 8:p[0x54a]=1;break;
    case 9:p[0x2f7]=1;break;
    case 10:motion->sequence_offset+=4;break;
    case 11:motion->flags=1;break;
   }
   uint8_t before[sizeof(saved)];memcpy(before,p,sizeof(saved));
   int ended=0;uint32_t pc=0;
   CHECK(gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
     pc==0x157c18&&!memcmp(before,p,sizeof(saved))&&!memcmp(&random,&init->random,sizeof(random)));
  }
  *motion=bound;memcpy(p,bound_actor,sizeof(saved));model->motion_owner=motion;
  enemy->entry.resource=resource;model->script=script;model->native_identity=model;
  int ended=0;uint32_t pc=0;
  CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !pc&&!ended&&!motion->step_stage&&word(p+0x430)==0x3f800000&&
    !memcmp(&random,&init->random,sizeof(random)));
 }
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
 free(parts);memcpy(p,saved,sizeof(saved));enemy->motion.motion=saved_motion;
 enemy->entry.resource=resource;model->script=script;model->motion_owner=old_owner;model->native_identity=model;
 printf("PASS real formation dep%X original25E790 both338/340 C1+bit8 complete sample/root delta,12 owner/resource/ABI/state negatives per row, fullMT retained; no death-credit claim\n",word(p+0x564));
 return 0;
}
