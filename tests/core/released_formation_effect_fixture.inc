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
