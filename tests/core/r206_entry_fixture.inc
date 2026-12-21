/* Real SetEm7/EM0C plus its registered left-hand366. Enter through the
 * full native Move; controlled player position and frame serial are inputs. */
static void verify_r206_shield_entry(gh_enemy_ems*owner,gh_enemy_ems_live*live,const gh_enemy_actor_bindings*b,const gh_bundle*bundle,gh_room_state*room,const void*elf,size_t elf_size)
{
 gh_enemy_actor*enemy=live[6].enemy202;gh_actor_motion*m=&enemy->motion.motion;uint8_t*p=live[6].actor->view.bytes;
 C(enemy->entry.request.entry_number==7&&word(p+0x564)==0x21a&&gh_registered_equipment_owner(&enemy->entry,gh_enemy_timers_held_weapon(&enemy->timers),0x366));
 gh_game_init_state*init=b->entry.init;gh_boot_work*work=b->entry.work;uint32_t pc=0;const gh_game_mt initial=init->random;
 gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);put(player.view.bytes+0x548,0x00640064);
 const float*from=(const float*)live[6].actor->view.alias_f0;const float to[4]={from[0],from[1],from[2]+2,1};memcpy(player.view.alias_f0,to,16);memcpy(player.view.bytes+0x630,to,12);
 C(!gh_enemy_ems_set_stamp_suspend_00295bc0(owner,init,7,0,&pc)&&!gh_enemy_ems_set_stamp_goto_timed_00295f80(owner,init,7,to,2,0,0x497423fe,&pc));
 gh_scene_nearcheck nav={0};gh_scene_at_manager areas={0};gh_bundle_entry pfd;C(!gh_bundle_find(bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&areas,bundle,b->entry.room_heap,0x206,1));
 gh_game_pl_camera camera={0};gh_game_camera*prior_camera=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;memcpy(camera.fields+0x200,from,12);memcpy(camera.fields+0x210,to,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 /* SetEm 6 is an airborne EM05 in EM0C, with no held weapon. */
 {
   gh_enemy_actor *air = live[5].enemy202;
   gh_actor_motion *am = &air->motion.motion;
   uint8_t *ap = air->entry.object.view.bytes;
   C(air->entry.request.entry_number == 6 && word(ap + 0x564) == 0x205 && word(ap + 0x2f4) == 0x200);
   for (unsigned tick = 0; tick < 3; tick++) {
     gh_enemy202_move wait = {0};
     C(!gh_enemy202_move_bind_navigation(&wait, &nav) &&
       !gh_enemy202_move_bind_scene_jump(&wait, &areas, bundle) &&
       !gh_enemy202_move_bind_opacity(&wait, &opacity));
     gh_actor_motion_status moved = gh_enemy202_move_00208be0(&wait, air, &player.view, elf, elf_size);
     if (moved)
       fprintf(stderr, "R206 air tick%u pc%X stage%u state%X\n", tick, wait.frontier, wait.stage,
               word(ap + 0x2f4));
     C(!moved && wait.original_returned && word(ap + 0x2f4) == 0x10200 && am->original_call.complete &&
       am->original_call.release_previous && !am->original_call.blend_frames &&
       am->motion.offset == word(am->b.resource + 0x1560) &&
       am->sequence_offset == word(am->b.resource + 0x1564) &&
       !memcmp(&initial, &init->random, sizeof(initial)));
   }
   am->original_call.candidate_offset++;
   gh_enemy202_move bad = {.stage = 10, .pending_ai_pc = 0x210ee8};
   C(gh_enemy202_move_00208be0(&bad, air, &player.view, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
     bad.frontier == 0x210ee8 && !memcmp(&initial, &init->random, sizeof(initial)));
   am->original_call.candidate_offset--;
   puts("PASS R206 airborne original 1560/1564, release, hold and stale rejection");
   /* A real 15C4 landing precedes the first 218C48 walk. Use the
    * original timed destination setter with the same wall actor. */
   const size_t raw_size = air->entry.object.view.size;
   uint8_t *saved = malloc(raw_size);
   C(saved);
   memcpy(saved, ap, raw_size);
   const gh_actor_motion before = *am;
   const gh_effect_release_bindings release = {b->entry.effects,
                                               b->entry.effects->esp_storage,
                                               b->entry.effects->emitter_storage,
                                               b->entry.effects->esp_storage_bytes,
                                               b->entry.effects->emitter_storage_bytes,
                                               gh_effect_create_actor_match,
                                               b->entry.effects};
   gh_actor_motion_bindings binding = am->b;
   binding.effect = r206_evade_effect;
   binding.context = (void *)&release;
   gh_actor_motion_call land = {0};
   put(ap + 0x2f4, 0x37500);
   C(!gh_actor_motion_call_open_parameters_002a8578(&land, am, &binding, word(binding.resource + 0x15c4),
                                                    word(binding.resource + 0x15c8), 0, 3, 0, 1) &&
     !gh_actor_motion_call_step_002a8578(&land));
   const float *start = (const float *)air->entry.object.view.alias_f0;
   const float destination[4] = {start[0], start[1], start[2] + 10.0f, 1.0f};
   C(!gh_enemy_ems_set_stamp_goto_timed_00295f80(owner, init, 6, destination, 2, 0, 0x497423fe, &pc));
   put(ap + 0x2f4, 0x1300);
   const gh_game_mt saved_mt = init->random;
   am->original_call.candidate_offset++;
   gh_enemy202_move stale = {.stage = 10, .pending_ai_pc = 0x218c48};
   C(gh_enemy202_move_00208be0(&stale, air, &player.view, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
     stale.frontier == 0x218c48 && !memcmp(&saved_mt, &init->random, sizeof(saved_mt)));
   am->original_call.candidate_offset--;
   gh_enemy202_move step = {.stage = 10, .pending_ai_pc = 0x218c48};
   C(!gh_enemy202_move_bind_navigation(&step, &nav) &&
     !gh_enemy202_move_bind_scene_jump(&step, &areas, bundle) &&
     !gh_enemy202_move_bind_room_state(&step, room) && !gh_enemy202_move_bind_opacity(&step, &opacity));
   const gh_actor_motion_status moved = gh_enemy202_move_00208be0(&step, air, &player.view, elf, elf_size);
   if (moved)
     fprintf(stderr, "R206 EM05 step pc%X stage%u state%X home%u\n", step.frontier, step.substate67_stage,
             word(ap + 0x2f4), word(ap + 0x16c4));
   C(!moved && step.original_returned && am->motion.offset == word(am->b.resource + 0x1578) &&
     am->sequence_offset == word(am->b.resource + 0x157c) && am->original_call.complete &&
     am->original_call.blend_frames == 10 && am->original_call.release_previous);
   /* A wall detected by 24BB68 replaces the active 1578 approach
    * with 15BC. Reject an unrelated issued pair before it can mutate. */
   put(ap + 0x2f4, 0x7500);
   am->original_call.candidate_offset++;
   gh_enemy202_move bad_wall = {.stage = 10, .pending_ai_pc = 0x240548};
   C(gh_enemy202_move_00208be0(&bad_wall, air, &player.view, elf, elf_size) ==
         GH_ACTOR_MOTION_UNSUPPORTED &&
     bad_wall.frontier == 0x240548);
   am->original_call.candidate_offset--;
   gh_enemy202_move wall = {.stage = 10, .pending_ai_pc = 0x240548};
   C(!gh_enemy202_move_bind_navigation(&wall, &nav) &&
     !gh_enemy202_move_bind_scene_jump(&wall, &areas, bundle) &&
     !gh_enemy202_move_bind_room_state(&wall, room) && !gh_enemy202_move_bind_opacity(&wall, &opacity));
   const gh_actor_motion_status jump = gh_enemy202_move_00208be0(&wall, air, &player.view, elf, elf_size);
   if (jump)
     fprintf(stderr, "R206 jump pc%X stage%u state%X\n", wall.frontier, wall.substate67_stage,
             word(ap + 0x2f4));
   C(!jump && wall.original_returned && am->motion.offset == word(am->b.resource + 0x15bc) &&
     am->sequence_offset == word(am->b.resource + 0x15c0) && am->original_call.blend_frames == 3);
   memcpy(ap, saved, raw_size);
   free(saved);
   *am = before;
   init->random = initial;
   puts("PASS R206 wall EM05 15C4 landing to 1578 walk and stale landing rejection");
 }
 const gh_actor_motion original=*m;unsigned sounds=0;const gh_effect_release_bindings storage={b->entry.effects,b->entry.effects->esp_storage,b->entry.effects->emitter_storage,b->entry.effects->esp_storage_bytes,b->entry.effects->emitter_storage_bytes,gh_effect_create_actor_match,b->entry.effects};m->b.effect=r206_evade_effect;m->b.context=(void*)&storage;m->b.sound=r206_evade_sound;m->b.sound_context=&sounds;
 gh_enemy_weapon_init*shield=(gh_enemy_weapon_init*)gh_enemy_timers_held_weapon(&enemy->timers);C(shield&&shield->attach_stage==5);
 const uint8_t attach=shield->attach_stage;shield->attach_stage=4;
 gh_enemy202_move pending={0};C(!gh_enemy202_move_bind_navigation(&pending,&nav)&&!gh_enemy202_move_bind_scene_jump(&pending,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&pending,room)&&!gh_enemy202_move_bind_opacity(&pending,&opacity));
 gh_game_mt expected=init->random;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
 C(gh_enemy202_move_00208be0(&pending,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&pending.frontier==0x2705d8&&pending.substate67_stage==93&&word(p+0x2f4)==0x20100&&
  m->motion.offset==word(m->b.resource+0x10a8)&&m->sequence_offset==word(m->b.resource+0x10ac)&&!memcmp(&expected,&init->random,sizeof(expected)));
 shield->attach_stage=attach;
 const uint32_t sample=word(p+0x430);const uint32_t flags=enemy->entry.request.flags;const uint64_t generation=enemy->entry.resource.source.generation;
 for(unsigned bad=0;bad<9;bad++){
  if(!bad)shield->attach_stage=4;if(bad==1)enemy->entry.request.flags^=1;if(bad==2)enemy->entry.resource.source.generation++;
  if(bad==3)m->original_call.candidate_offset++;if(bad==4)m->original_call.release_previous=0;if(bad==5)put(p+0x6ec,1);if(bad==6)put(p+0x6f0,1);if(bad==7)p[0x2f6]=1;if(bad==8)m->original_call.blend_frames=1;
  for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&pending,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&pending.frontier==0x2705d8&&pending.substate67_stage==93&&word(p+0x430)==sample&&!memcmp(&expected,&init->random,sizeof(expected)));
  shield->attach_stage=attach;enemy->entry.request.flags=flags;enemy->entry.resource.source.generation=generation;
  if(bad==3)m->original_call.candidate_offset--;m->original_call.release_previous=1;put(p+0x6ec,0);put(p+0x6f0,0);p[0x2f6]=2;m->original_call.blend_frames=0;
 }
 C(!gh_enemy202_move_00208be0(&pending,enemy,&player.view,elf,elf_size)&&pending.original_returned&&word(p+0x2f4)==0x1300&&!memcmp(&expected,&init->random,sizeof(expected)));
 /* Initial walk keeps the original entryC1 until its authentic10C0 bind. */
 const uint64_t shield_generation=shield->weapon->resource.source.generation;
 for(unsigned bad=0;bad<7;bad++){
  if(!bad)shield->attach_stage=4;if(bad==1)enemy->entry.resource.source.generation++;if(bad==2)put(p+0x6ec,1);if(bad==3)p[0x2f7]=1;if(bad==4)p[0x17c3]=1;if(bad==5)shield->weapon->resource.source.generation++;if(bad==6)p[0x2f6]=1;
  for(unsigned retry=0;retry<2;retry++){gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x218c48};C(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&reject.frontier==0x218c48&&word(p+0x430)==sample&&!memcmp(&expected,&init->random,sizeof(expected)));}
  shield->attach_stage=attach;enemy->entry.resource.source.generation=generation;put(p+0x6ec,0);p[0x2f7]=p[0x17c3]=p[0x2f6]=0;shield->weapon->resource.source.generation=shield_generation;
 }
 gh_enemy202_move follow={0};C(!gh_enemy202_move_bind_navigation(&follow,&nav)&&!gh_enemy202_move_bind_scene_jump(&follow,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&follow,room)&&!gh_enemy202_move_bind_opacity(&follow,&opacity));
 gh_actor_motion_status next=gh_enemy202_move_00208be0(&follow,enemy,&player.view,elf,elf_size);
 fprintf(stderr,"R206 entry continuation status%d pc%X ai%X state%X\n",next,follow.frontier,follow.pending_ai_pc,word(p+0x2f4));
 C(!next&&follow.original_returned&&m->motion.offset==word(m->b.resource+0x10c0)&&m->sequence_offset==word(m->b.resource+0x10c4)&&m->original_call.blend_frames==10&&m->original_call.release_previous);
 C(word(p+0x2f4)==0x1000800);
 const uint32_t walk_sample=word(p+0x430);const gh_game_mt walk_random=init->random;
 for(unsigned bad=0;bad<7;bad++){
  if(!bad)shield->attach_stage=4;if(bad==1)p[0x17c3]=1;if(bad==2)enemy->entry.resource.source.generation++;if(bad==3)m->original_call.candidate_offset++;if(bad==4)p[0x2f7]=0;if(bad==5)m->original_call.blend_frames=0;if(bad==6)m->original_call.release_previous=0;
  for(unsigned retry=0;retry<2;retry++){gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x214298};C(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&reject.frontier==0x214298&&word(p+0x430)==walk_sample&&!memcmp(&walk_random,&init->random,sizeof(walk_random)));}
  shield->attach_stage=attach;p[0x17c3]=0;enemy->entry.resource.source.generation=generation;if(bad==3)m->original_call.candidate_offset--;p[0x2f7]=1;m->original_call.blend_frames=10;m->original_call.release_previous=1;
 }
 unsigned turn_frames=0;
 for(;turn_frames<100&&(word(p+0x2f4)&0xffffu)==0x800;turn_frames++){
  gh_enemy202_move turn={0};C(!gh_enemy202_move_bind_navigation(&turn,&nav)&&!gh_enemy202_move_bind_scene_jump(&turn,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&turn,room)&&!gh_enemy202_move_bind_opacity(&turn,&opacity));
  gh_actor_motion_status e=gh_enemy202_move_00208be0(&turn,enemy,&player.view,elf,elf_size);
  if(e)fprintf(stderr,"R206 turn frame%u e%d pc%X ai%X stage%u state%X\n",turn_frames,e,turn.frontier,turn.pending_ai_pc,turn.substate67_stage,word(p+0x2f4));C(!e);
  C(turn.original_returned&&m->original_call.blend_frames==5&&m->original_call.release_previous&&
   ((m->motion.offset==word(m->b.resource+0x10cc)&&m->sequence_offset==word(m->b.resource+0x10d0))||
    (m->motion.offset==word(m->b.resource+0x10d4)&&m->sequence_offset==word(m->b.resource+0x10d8))));
 }
 fprintf(stderr,"R206 turn completed%u state%X\n",turn_frames,word(p+0x2f4));
 C(turn_frames==11&&word(p+0x2f4)==0x1300);
 unsigned walking=0;
 for(;walking<100;walking++){
  gh_enemy202_move walk={0};C(!gh_enemy202_move_bind_navigation(&walk,&nav)&&!gh_enemy202_move_bind_scene_jump(&walk,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&walk,room)&&!gh_enemy202_move_bind_opacity(&walk,&opacity));
  gh_actor_motion_status e=gh_enemy202_move_00208be0(&walk,enemy,&player.view,elf,elf_size);
  if(e)fprintf(stderr,"R206 walk next%u e%d pc%X ai%X state%X\n",walking,e,walk.frontier,walk.pending_ai_pc,word(p+0x2f4));C(!e&&walk.original_returned);
  if(word(p+0x2f4)!=0x11300){fprintf(stderr,"R206 walk departed%u state%X\n",walking,word(p+0x2f4));break;}
 }

 C(walking==100&&word(p+0x2f4)==0x11300);
 float reached[4];memcpy(reached,live[6].actor->view.alias_f0,16);
 C(!gh_enemy_ems_set_stamp_goto_timed_00295f80(owner,init,7,reached,2,0,0x497423fe,&pc));
 gh_enemy202_move arrived={0};C(!gh_enemy202_move_bind_navigation(&arrived,&nav)&&!gh_enemy202_move_bind_scene_jump(&arrived,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&arrived,room)&&!gh_enemy202_move_bind_opacity(&arrived,&opacity));
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&arrived,enemy,&player.view,elf,elf_size);
 fprintf(stderr,"R206 arrival status%d pc%X stage%u state%X noExtraMT%d\n",result,arrived.frontier,arrived.substate67_stage,word(p+0x2f4),!memcmp(&expected,&init->random,sizeof(expected)));
 C(!result&&arrived.original_returned&&!word(p+0x16c0)&&!word(p+0x2f4)&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_enemy202_move idle={0};C(!gh_enemy202_move_bind_navigation(&idle,&nav)&&!gh_enemy202_move_bind_scene_jump(&idle,&areas,bundle)&&!gh_enemy202_move_bind_room_state(&idle,room)&&!gh_enemy202_move_bind_opacity(&idle,&opacity));
 C(!gh_enemy202_move_bind_player_aux_698(&idle,NULL));
 const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&idle,enemy,&player.view,elf,elf_size);
 fprintf(stderr,"R206 idle %d pc%X state%X blend%u\n",resumed,idle.frontier,word(p+0x2f4),m->original_call.blend_frames);
 C(!resumed&&idle.original_returned&&m->original_call.complete&&m->original_call.release_previous&&
   m->motion.offset==word(m->b.resource+0x10a8)&&m->sequence_offset==word(m->b.resource+0x10ac));
 *m=original;init->random=initial;init->active_camera=prior_camera;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 printf("PASS R206 actualSetEm7/left366 timedGoto2 entry/10C0walk/11turn/100walk/arrival->idle10A8, original211C08 state%X\n",word(p+0x2f4));
}
