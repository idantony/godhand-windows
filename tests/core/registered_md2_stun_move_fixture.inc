/* Native own-MD2 stun lifecycle; initial HP/timer/front pose are fixture inputs. */
static int check_registered_md2_stun_move(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_room_state *room,gh_disc *disc,
 const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation,size_t prior_row)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;uint8_t *a=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=0x220u*model->parts_allocated;
 uint8_t *saved=malloc(bytes),*parts=malloc(part_bytes),*before=malloc(bytes);CHECK(saved&&parts&&before);
 memcpy(saved,a,bytes);for(unsigned i=0;i<model->parts_allocated;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*motion;const gh_actor_model saved_model=*model;
 const gh_enemy_actor_bindings saved_bindings=enemy->b;const gh_object_view resource=entry->resource;
 gh_game_mt random=init->random;const gh_game_mt original_random=init->random;const gh_boot_work work=*entry->b.work;
 uint8_t heat[sizeof(init->heat)],packet[0x70],manager[sizeof(init->enemies)],hit_bytes[6][0x70];
 memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
 for(unsigned i=0;i<6;++i){CHECK(enemy->hitareas.created[i]&&enemy->hitareas.units[i].size<=0x70);memcpy(hit_bytes[i],enemy->hitareas.units[i].bytes,enemy->hitareas.units[i].size);}
 uint8_t *solid_flags[64];uint32_t solid_words[64];unsigned solid_count=0;
 for(gh_collision_solid_unit *u=enemy->b.solids->native_units;u;u=u->next)if(u->object->bytes==a)
  for(gh_collision_native_sphere *q=u->spheres;q;q=q->next){CHECK(solid_count<64);solid_flags[solid_count]=(uint8_t*)q->allocation.pointer+8;solid_words[solid_count]=word(solid_flags[solid_count]);++solid_count;}
 gh_hitarea_object *body=&enemy->hitareas.units[0];CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);
 const gh_core_save_view original_save=entry->b.save;uint8_t save[GH_CORE_SAVE_BYTES]={0};entry->b.save=(gh_core_save_view){save,sizeof(save)};
 const uint8_t ambient=init->enemies[0x518];
 const uint8_t wait=init->enemies[0x53e];const uint32_t defeats=word(room->active+0x1610);
 const gh_game_camera *active=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 const float rate=1;enemy->b.canonical_rate=&rate;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 gh_effect_create_bindings effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 effect.storage.actor_match=gh_effect_create_actor_match;effect.storage.context=effects;
 original_motion_release_fixture release={&effect,&entry->object.view,0,0,0};
 md2_zero_move_sound sound={model,&entry->object.view,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=md2_zero_move_cue;motion->b.sound_context=&sound;
 /* Explicit original front pose, natively bound/sampled; the existing
  * 24CCF0 countdown must publish0F itself. No packed0F is injected. */
 memcpy(a+0x2f4,&(uint32_t){1},4);a[0x17c3]=0;
 gh_actor_motion_call prior={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,motion,&motion->b,
  word(resource.bytes+prior_row),word(resource.bytes+prior_row+4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&prior));
 for(unsigned sample=0;sample<8&&word(a+0x430)!=0x40a00000u;++sample){int ended;uint32_t pc=0;
  sound.attempts=1;CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
 CHECK(word(a+0x430)==0x40a00000u&&!death_half(a+0x3ac));
 memcpy(a+0x2f4,&(uint32_t){0x00010001},4);memcpy(a+0x54a,&(uint16_t){25},2);
 memcpy(a+0x16d0,&(uint32_t){0x04200082},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(a+0x17cc,&(float){3},4);memcpy(a+0x600,&(float){1},4);memcpy(a+0x5a8,&(float){1},4);
 memset(a+0x16c0,0,4);memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x16c4,0,4);
 memset(a+0x1704,0,4);memset(a+0x54c,0,4);memset(init->enemies+0x514,0,4);init->heat[0x10]=0;
 init->enemies[0x518]=0;gh_effect_create_call stun={0};effect.model=model;
 CHECK(!gh_effect_create_registered_em0a_stun_part4_00306900(&stun,&entry->object.view,model)&&
  !gh_game_effect_create_00306528(&stun,&effect)&&stun.complete);
 gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
 gh_enemy202_move select={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24c3c8,.state1_phase=14,
  .impact_bindings=effect,.grab_buttons=&buttons,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_navigation(&select,navigation)&&!gh_enemy202_move_bind_opacity(&select,&opacity));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&select,enemy,&player->view,elf,elf_size);
 if(status)fprintf(stderr,"MD2_STUN_SELECT row%zX status%u pc%X phase%u tail%u\n",prior_row,status,select.frontier,select.state1_phase,select.substate67_stage);
 CHECK(!status&&select.original_returned&&word(a+0x2f4)==0x0f01&&!word(a+0x600));
 random=init->random;uint8_t *post=malloc(bytes);CHECK(post);memcpy(post,a,bytes);const gh_actor_motion selected=*motion;
 for(unsigned bad=0;bad<15;++bad){
  memcpy(a,post,bytes);*motion=selected;entry->resource=resource;
  if(bad==0)motion->original_call.release_previous=0;if(bad==1)motion->original_call.blend_frames=3;
  if(bad==2)motion->original_call.candidate_offset++;if(bad==3)motion->original_call.model=NULL;
  if(bad==4)motion->b.resource_bytes--;if(bad==5)entry->resource.source.generation++;
  if(bad==6)a[0x2f7]=1;if(bad==7)a[0x17c3]=1;if(bad==8)a[0x2f6]=2;
  if(bad==9)motion->b.borrowed_resource_handle=1;if(bad==10)memset(a+0x54a,0,2);
  if(bad==11)memset(a+0x17cc,0,4);if(bad==12)memcpy(a+0x17cc,&(uint32_t){0x7fc00000},4);
  if(bad==13)memcpy(a+0x600,&(uint32_t){0x7fc00000},4);if(bad==14)memcpy(a+0x5a8,&(uint32_t){0x7fc00000},4);
  memcpy(before,a,bytes);const gh_actor_motion untouched=*motion;gh_enemy202_move denied={.stage=8};
  status=gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size);
  if(!status||denied.frontier!=0x24c0f0||denied.state1_phase||memcmp(before,a,bytes)||memcmp(&untouched,motion,sizeof(untouched)))
   fprintf(stderr,"MD2_STUN_MOVE_DENY row%zX bad%u status%u pc%X phase%u raw%d motion%d\n",prior_row,bad,status,denied.frontier,denied.state1_phase,!memcmp(before,a,bytes),!memcmp(&untouched,motion,sizeof(untouched)));
  CHECK(status&&denied.frontier==0x24c0f0&&!denied.state1_phase&&!memcmp(before,a,bytes)&&
   !memcmp(&untouched,motion,sizeof(untouched))&&!memcmp(&random,&init->random,sizeof(random)));
 }
 memcpy(a,post,bytes);*motion=selected;entry->resource=resource;free(post);
 unsigned frames=0,adc=0,recovery=0;
 do{
  const unsigned phase=a[0x2f6];
  /* TIMERS=3 is the real2090C4 prefix, not a fixture decrement. Damage
   * was already consumed. Texture/solid/hitarea/target services also run. */
  gh_enemy202_move move={.stage=frames?3u:8u,.impact_bindings=effect,.grab_buttons=&buttons,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  if(!frames||phase==8)enemy->b.canonical_rate=NULL;
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(!frames||phase==8){
   const size_t row=phase==8?0x828:0xadc;const unsigned blend=phase==8?10:3;
   if(move.frontier!=0x157c18)fprintf(stderr,"MD2_STUN_MOVE_BIND row%zX phase%u status%u pc%X statephase%u\n",prior_row,phase,status,move.frontier,move.state1_phase);
   CHECK(status&&move.frontier==0x157c18&&move.state1_phase==7&&move.substate67_motion.complete);
   CHECK(motion->motion.offset==word(resource.bytes+row)&&motion->sequence_offset==word(resource.bytes+row+4)&&
    motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.blend_frames==blend&&
    !motion->original_call.start_frame_bits&&!motion->original_call.flags);
   const gh_actor_motion paused=*motion;const gh_game_mt paused_rng=init->random;memcpy(before,a,bytes);
   entry->resource.source.generation++;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x24c0f0&&
    !memcmp(before,a,bytes)&&!memcmp(&paused,motion,sizeof(paused))&&!memcmp(&paused_rng,&init->random,sizeof(paused_rng)));
   entry->resource=resource;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x157c18&&
    !memcmp(before,a,bytes)&&!memcmp(&paused,motion,sizeof(paused))&&!memcmp(&paused_rng,&init->random,sizeof(paused_rng)));
   enemy->b.canonical_rate=&rate;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(phase==8)++recovery;else ++adc;
  }
  if(status)fprintf(stderr,"MD2_STUN_MOVE row%zX frame%u status%u pc%X mode%08X phase%u tail%u\n",prior_row,frames,status,move.frontier,word(a+0x2f4),move.state1_phase,move.substate67_stage);
  CHECK(!status&&move.original_returned&&death_half(a+0x54a)==25&&!memcmp(&random,&init->random,sizeof(random)));
  const gh_game_mt done=init->random;memcpy(before,a,bytes);
  CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   !memcmp(before,a,bytes)&&!memcmp(&done,&init->random,sizeof(done)));
  ++frames;
 }while(death_half(a+0x2f4)==0x0f01&&frames<64);
 CHECK(frames>15&&frames<64&&adc==1&&recovery==1&&a[0x2f4]==0&&
  init->enemies[0x53e]==wait&&word(room->active+0x1610)==defeats&&!(word(a+0x16d0)&0x80u));
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(effects);free(core);
 *motion=original;*model=saved_model;memcpy(a,saved,bytes);enemy->b=saved_bindings;entry->resource=resource;
 for(unsigned i=0;i<model->parts_allocated;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 entry->b.save=original_save;memcpy(init->heat,heat,sizeof(heat));memcpy(body->bytes,packet,body->size);
 *entry->b.work=work;init->random=original_random;init->enemies[0x518]=ambient;init->enemies[0x53e]=wait;init->camera=identity;init->active_camera=(gh_game_camera*)active;
 memcpy(init->enemies,manager,sizeof(manager));
 for(unsigned i=0;i<6;++i)memcpy(enemy->hitareas.units[i].bytes,hit_bytes[i],enemy->hitareas.units[i].size);
 for(unsigned i=0;i<solid_count;++i)memcpy(solid_flags[i],solid_words+i,4);
 free(before);free(parts);free(saved);
 printf("PASS registered MD2 stun Move room%X prior%zX: original600 selection -> ADC C1/mix3 -> real timer expiry ->828 C1/mix10/15-frame recovery ->2705D8, %u native frames,15 guards and rate/source retries, unchangedHP/fullMT/death counters; voice contracts only\n",work.room,prior_row,frames);
 return 0;
}
