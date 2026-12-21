/* Same registered actor selected by the real idle->walk->23 route. */
if(room_id==0x406){
 /* Additional cases control only native rank/heat/MT inputs on this real EMS actor. */
 if(r406_ranged_case){
  p[0x186b]=r406_ranged_case==4?4:1;
  uint16_t heat=r406_ranged_case==5?0:32767;memcpy(save_data+0x1c,&heat,2);
  const unsigned want=r406_ranged_case==1||r406_ranged_case==5?6:r406_ranged_case==3?9:7;
  unsigned seed=0;
  for(;;seed++){
   gh_game_mt probe;gh_game_mt_seed_0030f2b0(&probe,seed);uint32_t d=0;unsigned v=6;
   if(p[0x186b]!=4){C(!gh_game_mt_next_0030f348(&probe,&d));if(d&1u)v=9;}
   if(v!=9){C(!gh_game_mt_next_0030f348(&probe,&d));if(!(d&1u)&&heat)v=7;}
   if(v==want)break;C(seed<100);
  }
  gh_game_mt_seed_0030f2b0(&init->random,seed);
 }
 gh_game_mt expected=init->random;uint32_t d=0;unsigned v=6,draws=0;
 if(p[0x186b]!=4){C(!gh_game_mt_next_0030f348(&expected,&d));draws++;if(d&1u)v=9;}
 if(v!=9){C(!gh_game_mt_next_0030f348(&expected,&d));draws++;if(!(d&1u)&&r406_ranged_case&&r406_ranged_case!=5)v=7;}
 gh_enemy202_move attack={0};C(!gh_enemy202_move_bind_navigation(&attack,&nav)&&!gh_enemy202_move_bind_scene_jump(&attack,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&attack,&opacity)&&!gh_enemy202_move_bind_room_state(&attack,&room)&&!gh_enemy204_move_bind_springs(&attack,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&attack,NULL));
 if(!r406_ranged_case)late_put((uint8_t*)&work+0x5e4,late_word((uint8_t*)&work+0x5e4)|0x40u);
 late_put((uint8_t*)&work+0x210,601);
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&attack,&native_enemy,&player.view,elf,elf_bytes);
 fprintf(stderr,"R406 ranged v%u phase%u row%zx sample%08X result%d pc%X MT%u\n",p[0x2f7],p[0x2f6],(size_t)attack.reaction_resource_offset,late_word(p+0x430),result,attack.frontier,draws);
 C(p[0x2f7]==v&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_actor_motion*m=&native_enemy.motion.motion;const size_t row=v==9?0x278c:v==7?0x2910:0x28a8;
 C(m->bound&&m->complete&&m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&!m->original_call.start_frame_bits&&!m->original_call.flags&&m->motion.offset==late_word(native_enemy.entry.resource.bytes+row)&&m->sequence_offset==late_word(native_enemy.entry.resource.bytes+row+4));
 C(result&&attack.frontier==0x306528&&p[0x2f6]==1&&(late_word(p+0x16d4)&0x00400000u));
 C(late_word(p+0x5f0)==(r406_ranged_case&&r406_ranged_case!=5?(v==9?79u:24u):(v==9?59u:17u))&&late_word(p+0x5f4)==(v==9?79u:29u));
 C(gh_actor_motion_bound_r406_ranged(m));
 const gh_actor_motion_invocation call=m->original_call;
 const uint64_t generation=native_enemy.entry.resource.source.generation;
 for(unsigned bad=0;bad<6;bad++){
  if(!bad)m->original_call.release_previous=0;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)m->original_call.blend_frames=3;
  if(bad==3)native_enemy.entry.resource.source.generation++;
  if(bad==4)m->original_call.start_frame_bits=0x3f800000;
  if(bad==5)m->original_call.flags^=2;
  C(!gh_actor_motion_bound_r406_ranged(m));m->original_call=call;native_enemy.entry.resource.source.generation=generation;
 }
 C(gh_actor_motion_bound_r406_ranged(m));
 const gh_game_mt held=init->random;const uint32_t sample=late_word(p+0x430);uint8_t queue[12];memcpy(queue,p+0x3b0,12);
 for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&attack,&native_enemy,&player.view,elf,elf_bytes)&&attack.frontier==0x306528&&!memcmp(&held,&init->random,sizeof(held))&&sample==late_word(p+0x430)&&!memcmp(queue,p+0x3b0,12));
 C(!gh_enemy202_move_bind_impact(&attack,&fx));
 result=gh_enemy202_move_00208be0(&attack,&native_enemy,&player.view,elf,elf_bytes);
 fprintf(stderr,"R406 FX real resume result%d pc%X rows%u/%u cursor%u\n",result,attack.frontier,attack.death_effect_create.row,attack.death_effect_create.count,attack.death_effect_cursor);
 C(!result&&attack.original_returned&&attack.death_effect_create.complete&&attack.death_effect_create.row==(v==6?17u:v==7?13u:21u));
 C(!gh_effect_create_bind_trail_pools(effects,&pools));
 unsigned born=0;
 for(unsigned slot=0;slot<256;slot++)if(late_word(emit+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31))){
  gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,slot,&view));
  if((late_word(view.payload+0x18c)&0xffffu)==0xae){born++;C(gh_effect_registered_object_emitter_is_bound(effects,&view)&&view.part&&view.model==&native_enemy.entry.initialize.model.model);
   const uint32_t config=late_word(view.payload+0x1e8);C(config==(!r406_ranged_case?2u:0u));
   late_put(view.payload+0x1e8,config|4u);C(!gh_effect_registered_object_emitter_is_bound(effects,&view));late_put(view.payload+0x1e8,config);
   const uint32_t state=late_word(p+0x2f4);late_put(p+0x2f4,0);C(gh_effect_registered_object_emitter_is_bound(effects,&view));late_put(p+0x2f4,state);
   gh_effect_emitter_view wrong=view;wrong.serial++;C(!gh_effect_registered_object_emitter_is_bound(effects,&wrong));
   const uint64_t gen=native_enemy.entry.resource.source.generation;native_enemy.entry.resource.source.generation++;C(!gh_effect_registered_object_emitter_is_bound(effects,&view));native_enemy.entry.resource.source.generation=gen;
  }
 }

 C(born==(v==6?17u:v==7?13u:21u));
 part_births+=born;
 if(!r406_ranged_case){
  for(unsigned age=0;age<12;age++)late_fx_step(&effect_frame,&frame_bind,&part_births);
  gh_effect_emitter_view retained;C(!gh_effect_create_emitter_at(effects,0,&retained)&&gh_effect_registered_object_emitter_is_bound(effects,&retained));
  C(native_enemy.entry.published&&init->enemy_actors[native_enemy.entry.slot]==&native_enemy.entry.object);
  native_enemy.entry.published=0;init->enemy_actors[native_enemy.entry.slot]=NULL;init->enemies[native_enemy.entry.slot*20+16]=0;
  C(!gh_effect_registered_object_emitter_is_bound(effects,&retained));
  late_put(p+0x250,retire_flags|0x80000002u);
  C(gh_enemy_entry_model_has_marked_resource(&native_enemy.entry.initialize.model.model)&&gh_effect_registered_object_emitter_is_bound(effects,&retained));
  C(!gh_r406_attack_record(&native_enemy.entry.initialize.model.model));
  const uint64_t epoch=native_enemy.entry.resource.source.generation;native_enemy.entry.resource.source.generation++;
  C(!gh_effect_registered_object_emitter_is_bound(effects,&retained));native_enemy.entry.resource.source.generation=epoch;
  for(unsigned slot=0;slot<1024;slot++)if(late_word(esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31))){gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,slot,&child));if((late_word(child.payload+0x23a)&0xffffu)==0xae)C(gh_effect_registered_object_esp_is_bound(effects,&child));}
  /* Advance the genuine pause/unlink before preparing EV18 mode3. */
  late_put(p+0x250,retire_flags|0xe0000002u);
  for(unsigned step=0;step<3;step++)late_fx_step(&effect_frame,&frame_bind,&part_births);
  int borrowed=0;C(!gh_effect_create_actor_has_live_refs(effects,&native_enemy.entry.object.view,&borrowed)&&borrowed);
  C(!gh_effect_create_prepare_actor_retirement(effects,&native_enemy.entry.object.view));
  C(!gh_effect_create_actor_has_live_refs(effects,&native_enemy.entry.object.view,&borrowed));
  fprintf(stderr,"R406 EV18 prepare remaining actor borrow%d\n",borrowed);
  C(!borrowed);
  unsigned retained_count=0;
  for(unsigned slot=0;slot<1024;slot++)if(late_word(esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31))){gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,slot,&child));if((late_word(child.payload+0x23a)&0xffffu)==0xae){C(!child.actor&&!child.selector&&child.type==0&&child.retired_actor.valid&&child.retired_actor.flags==late_word(p+0x250));retained_count++;}}
  C(retained_count);
  const gh_effect_view bank=native_enemy.entry.initialize.effect_bank;
  C(gh_effect_retired_boss_bank_is_bound(effects,bank,0xae));
  gh_effect_view wrong_bank=bank;wrong_bank.bytes+=16;wrong_bank.size-=16;C(!gh_effect_retired_boss_bank_is_bound(effects,wrong_bank,0xae));
  unsigned resource_slot=0;while(resource_slot<64&&effects->resources[resource_slot].kind!=0xae)resource_slot++;C(resource_slot<64);
  effects->resources[resource_slot].references++;C(!gh_effect_retired_boss_bank_is_bound(effects,bank,0xae));effects->resources[resource_slot].references--;
  unsigned test_slot=0;while(test_slot<1024&&!(late_word(esp+0x100000+(test_slot>>5)*4)&(0x80000000u>>(test_slot&31))))test_slot++;C(test_slot<1024);
  gh_effect_esp_view test_child;C(!gh_effect_create_esp_at(effects,test_slot,&test_child));
  late_put(test_child.payload+4,1);C(!gh_effect_retired_boss_bank_is_bound(effects,bank,0xae));late_put(test_child.payload+4,0);
  const gh_game_mt paused_random=init->random;uint8_t masks[0x180];memcpy(masks,esp+0x100000,sizeof(masks));
  C(gh_effect_release_retired_boss_bank(effects,bank,0xae)==GH_EFFECT_UNSUPPORTED&&!memcmp(masks,esp+0x100000,sizeof(masks))&&!memcmp(&paused_random,&init->random,sizeof(paused_random)));
  C(!gh_enemy_actor_shutdown_native(&native_enemy)&&!native_enemy.bound&&!native_enemy.entry.object.view.bytes);
  C(!gh_effect_create_source_has_live_refs(effects,bank.bytes,bank.size,&borrowed)&&!borrowed);
  for(unsigned deferred=0;deferred<2;deferred++)late_fx_step(&effect_frame,&frame_bind,&part_births);
  for(unsigned mask=0;mask<8;mask++)C(!late_word(emit+0x26000+mask*4));for(unsigned mask=0;mask<32;mask++)C(!late_word(esp+0x100000+mask*4));
  fprintf(stderr,"PASS R406 EV18 original bank pause/native actor+model free/two deferred destroy passes/zero source borrows\n");

 }

}
