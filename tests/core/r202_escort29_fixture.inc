#ifndef GH_TEST_R202_OPENING_PCM
/* Keep the natural265808->2673BC self-target destination. */
static gh_actor_motion_status escort29_cue(void*x,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 (void)x;const gh_actor_motion*m=q?q->sequence_owner:NULL;C(m&&m->b.model==q->model&&m->b.resource_bytes>m->sequence_offset+32);
 const uint8_t*seq=m->b.resource+m->sequence_offset;const size_t n=r202_opening_half(seq+14),off=r202_opening_half(seq+12);C(seq[0x1a]==1&&q->sequence_record_index<n&&off>=32&&m->sequence_offset+off+12*n<=m->b.resource_bytes);
 C(!memcmp(seq+off+12*q->sequence_record_index,q->sequence_record,12));*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void check_r202_escort29(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;C(word(p+0x2f4)==0x2900);
 const size_t bytes=a->entry.object.view.size;uint8_t*saved=malloc(bytes);gh_game_init_state*original=malloc(sizeof(*init));C(saved&&original);memcpy(saved,p,bytes);*original=*init;const gh_actor_motion old=a->motion.motion;const gh_enemy_timers timers=a->timers;const uint32_t tick=word((const uint8_t*)work+0x210);a->motion.motion.b.sound=escort29_cue;
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));const gh_effect_create_bindings impact=*a->b.spawn_effect;
 gh_game_scene_aux profile={0};gh_display_state display={0};uint32_t clock=0,pc=0;C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc)&&!gh_effect_create_bind_trail_pools(impact.storage.effects,a->entry.b.pools));
 const gh_effects_frame_bindings fx={.storage=impact.storage,.work=work,.init=init,.globals=&r202_escort_evade_fx_globals,.profile=&profile,.clock=r202_escort_evade_clock,.clock_context=&clock,.atan_coeff=a->b.atan_coeff,.actors=a->b.actors,.current_player=&player->view,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned moves=0,gives=0,paused=0,emitted=0;for(unsigned frame=0;frame<140;frame++){
  put((uint8_t*)work+0x210,tick+frame+1);gh_enemy202_move move={0};const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene)&&!gh_enemy202_move_bind_impact(&move,&impact));
  if(frame<2){const gh_actor_motion bound=a->motion.motion;const gh_object_view resource=a->entry.resource;const gh_enemy_request request=a->entry.request;const uint32_t sample=word(p+0x430);const gh_game_mt random=init->random;
   for(unsigned bad=0;bad<6;bad++){if(!bad)a->entry.request.flags^=1;if(bad==1)a->entry.resource.source.generation++;if(bad==2)a->motion.motion.original_call.candidate_offset++;if(bad==3)a->motion.motion.original_call.release_previous=0;if(bad==4)p[0x17c3]=1;if(bad==5)put(p+0x6f0,1);for(unsigned retry=0;retry<2;retry++){gh_enemy202_move denied={0};C(!gh_enemy202_move_bind_opacity(&denied,opacity));C(gh_enemy202_move_00208be0(&denied,a,&player->view,elf,elf_size)&&denied.frontier==0x2282b8&&word(p+0x430)==sample&&!memcmp(&random,&init->random,sizeof(random)));}a->entry.request=request;a->entry.resource=resource;a->motion.motion=bound;p[0x17c3]=0;put(p+0x6f0,0);}
  }
  if(!paused)move.impact_bindings.storage.effects=NULL;
  gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
  if(e&&move.frontier==0x306528&&!paused){paused=1;C(gh_effect_registered_r203_evade_record(a->motion.motion.b.model,&a->entry.object.view));
   const gh_actor_motion held=a->motion.motion;const uint64_t generation=a->entry.resource.source.generation;const uint32_t flags=word(p+0x3b8);
   for(unsigned bad=0;bad<6;bad++){if(!bad)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;if(bad==2)a->entry.resource.source.generation++;if(bad==3)put(p+0x3b8,0x5ff);if(bad==4)a->motion.motion.sequence_time=9;if(bad==5)a->motion.motion.sequence_window=0;C(!gh_effect_registered_r203_evade_record(a->motion.motion.b.model,&a->entry.object.view));a->motion.motion=held;a->entry.resource.source.generation=generation;put(p+0x3b8,flags);}
   uint8_t *copy = malloc(bytes);
   C(copy);
   memcpy(copy, p, bytes);
   const gh_game_mt random = init->random;
   for (unsigned retry = 0; retry < 2; retry++)
     C(gh_enemy202_move_00208be0(&move, a, &player->view, elf, elf_size) == e &&
       move.frontier == 0x306528 && !memcmp(copy, p, bytes) &&
       !memcmp(&random, &init->random, sizeof(random)));
   free(copy);
   C(!gh_enemy202_move_bind_impact(&move, &impact));
   /* 14FB48 consumes the completed sample even if the AI callback has
    * returned. An expired generation cannot authorize the same bytes. */
   const uint32_t pending = move.pending_ai_pc;
   move.pending_ai_pc = 0;
   a->entry.resource.source.generation++;
   C(gh_enemy_sequence_effects_0014fb48(&move) == GH_ACTOR_MOTION_UNSUPPORTED &&
     move.frontier == 0x14fb48 && !move.death_effect_cursor && !move.death_effect_create.active &&
     !memcmp(&random, &init->random, sizeof(random)));
   a->entry.resource.source.generation = generation;
   C(!gh_enemy_sequence_effects_0014fb48(&move) && move.death_effect_cursor == 1 &&
     move.death_effect_create.complete && move.death_effect_create.request.bank == 0x58 &&
     move.death_effect_create.request.index == 0x54);
   const unsigned slot = move.death_effect_create.slot;
   const gh_game_mt after = init->random;
   C(!gh_enemy_sequence_effects_0014fb48(&move) && move.death_effect_cursor == 1 &&
     move.death_effect_create.slot == slot && !memcmp(&after, &init->random, sizeof(after)));
   move.pending_ai_pc = pending;
   e = gh_enemy202_move_00208be0(&move, a, &player->view, elf, elf_size);
  }
  fprintf(stderr,"ESC29 stamp%u frame%u e%u pc%X state%X stage%u sample%g mask%X\n",r202_opening_half(p+0x640),frame,e,move.frontier,word(p+0x2f4),move.substate67_stage,field(p+0x430),r202_opening_half(p+0x3ac));C(!e&&move.original_returned);moves++;
  if(!frame)C(a->motion.motion.motion.offset==word(a->entry.resource.bytes+0x15f0)&&a->motion.motion.sequence_offset==word(a->entry.resource.bytes+0x15f4)&&a->motion.motion.blend_frames==10&&a->motion.motion.original_call.release_previous);
  if(r202_opening_half(p+0x3ac)&3u){C(r202_opening_half(a->hitareas.units[4].bytes+0x46)==0x46&&word(a->hitareas.units[4].bytes+0x4c)==24&&word(a->hitareas.units[4].bytes+0x40)==UINT32_MAX&&!r202_opening_half(a->hitareas.units[4].bytes+0x44));gives++;}
  for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(impact.storage.effects,slot,&v)&&v.actor==&a->entry.object.view&&word(v.payload+0x18c)==0x540058){C(gh_effect_em00_attack_emitter_is_bound(&v)&&v.part==a->entry.initialize.model.model.parts+21);if(!emitted){gh_effect_emitter_view changed=v;changed.serial++;C(!gh_effect_em00_attack_emitter_is_bound(&changed));changed=v;changed.part=NULL;C(!gh_effect_em00_attack_emitter_is_bound(&changed));const uint64_t generation=a->entry.resource.source.generation;a->entry.resource.source.generation++;C(!gh_effect_em00_attack_emitter_is_bound(&v));a->entry.resource.source.generation=generation;const size_t candidate=a->motion.motion.original_call.candidate_offset;a->motion.motion.original_call.candidate_offset++;C(gh_effect_em00_attack_emitter_is_bound(&v));a->motion.motion.original_call.candidate_offset=candidate;}emitted=1;}}
  gh_game_effects_frame step={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&step,&fx);if(status)fprintf(stderr,"ESC29FX e%u pc%X\n",status,step.frontier);C(!status);if(word(p+0x2f4)!=0x12900)break;
 }
 for(unsigned age=0;age<180;age++){int live=0;C(!gh_effect_create_actor_has_live_refs(impact.storage.effects,&a->entry.object.view,&live));if(!live)break;gh_game_effects_frame step={0};C(!gh_game_effects_frame_update_0030f228(&step,&fx));if(age==179)C(0);}
 C(moves<140&&gives&&paused&&emitted&&!word(p+0x2f4));memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=timers;put((uint8_t*)work+0x210,tick);free(saved);free(original);C(!gh_scene_at_units_release(&areas));printf("PASS R202205 stamp%u naturalfocus29/15F0/realGive46/CORE58:54/idle moves%u gives%u\n",r202_opening_half(p+0x640),moves,gives);
}
#endif
