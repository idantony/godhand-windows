/* Continue the real clip to its authored marker, no forced SEQ sample. */
if(room_id==0x406&&!r406_ranged_case)C(!gh_om3be_r406_launch_source(&native_enemy.entry));
if(room_id==0x406&&r406_ranged_case){
 size_t be_size;uint8_t*be=load(disc,"om/ombe.dat",&be_size);int registered=0;
 C(be_size==992&&!gh_game_objects_add_pinned_001fece0(objects,0x3be,be,be_size,&registered)&&registered&&!gh_game_objects_set_file_extent(objects,0x3be,be,be_size));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_om_initializer_bindings ib={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&bindings.shapes,.dynamic=&dynamic,.player=&player.view,.elf=elf,.elf_bytes=elf_bytes};
 uint8_t serial=0;gh_om_factory factory={0};gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&room,.objects=objects,.room_objects=objects,.factory_serial=&serial,.resources=&b.resources,.initializer=&ib};
 C(!gh_om_factory_bind(&factory,&fb,2));
 gh_actor_motion_status result=GH_ACTOR_MOTION_OK;gh_enemy202_move shot={0};unsigned ticks=0;uint32_t last_pc=0;
 const gh_game_mt before=init->random;
 for(;ticks<1200;ticks++){
  shot=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_impact(&shot,&fx)&&!gh_enemy202_move_bind_navigation(&shot,&nav)&&!gh_enemy202_move_bind_scene_jump(&shot,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&shot,&opacity)&&!gh_enemy202_move_bind_room_state(&shot,&room)&&!gh_enemy204_move_bind_springs(&shot,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&shot,NULL));shot.projectile_factory=&factory;
  late_put((uint8_t*)&work+0x210,602+ticks);
  result=gh_enemy202_move_00208be0(&shot,&native_enemy,&player.view,elf,elf_bytes);
  last_pc=shot.frontier;if(result||factory.count)break;
  C(shot.original_returned);
  if(!r406_ranged_case)late_fx_step(&effect_frame,&frame_bind,&part_births);
 }
 fprintf(stderr,"R406 shot case%u t%u result%d pc%X count%zu serial%u sample%X marker%X\n",r406_ranged_case,ticks,result,last_pc,factory.count,serial,late_word(p+0x430),late_word(p+0x3ac)&0xffffu);
 C(ticks<1200&&factory.count==1&&serial==1);
 gh_om_object*object=factory.objects;gh_om3be_state*state=(gh_om3be_state*)object->initialization;
 const unsigned variant=p[0x2f7],type=variant==6?24:variant==7?25:26;
 C(object->registered&&state&&state->common.model.ready&&state->attack_created&&state->contact_created&&state->r406_issued&&state->r406_shooter==&native_enemy.entry&&state->shooter==&native_enemy.entry.object.view&&late_word(object->view.bytes+0x610)==type&&state->common.model.pools==&pools);
 gh_game_mt expected=before;unsigned draws=0;for(;draws<256;draws++){if(!memcmp(&expected,&init->random,sizeof(expected)))break;uint32_t word;C(!gh_game_mt_next_0030f348(&expected,&word));}C(r406_ranged_case==0||(draws<256&&draws>=1));
 fprintf(stderr,"SHOT native actor frames+commonInit+ctor draws%u armed%X source%d\n",draws,late_word(p+0x5f8),gh_om3be_r406_launch_source(&native_enemy.entry));
 C(!late_word(p+0x5f8)&&gh_om3be_r406_launch_source(&native_enemy.entry));
 const gh_actor_motion_invocation source=native_enemy.motion.motion.original_call;const uint32_t marks=late_word(p+0x3ac);const uint64_t gen=native_enemy.entry.resource.source.generation;
 for(unsigned bad=0;bad<4;bad++){
  if(!bad)native_enemy.motion.motion.original_call.release_previous=0;
  if(bad==1)native_enemy.motion.motion.original_call.candidate_offset++;
  if(bad==2)native_enemy.entry.resource.source.generation++;
  if(bad==3)late_put(p+0x3ac,marks^1u);
  C(!gh_om3be_r406_launch_source(&native_enemy.entry));native_enemy.motion.motion.original_call=source;native_enemy.entry.resource.source.generation=gen;late_put(p+0x3ac,marks);
 }
 C(gh_om3be_r406_launch_source(&native_enemy.entry));

 if(variant==6){C(!result&&shot.original_returned&&state->stage==9&&late_word(object->view.bytes+0x618)==0x40400000&&late_word(object->view.bytes+0x61c)==10);}
 else{
   /* Both original trails now finish creation. The call must own the
   * actual registered projectile and retain the issuing resource epoch. */
   const gh_effect_create_call *trail = &state->launch_effect;
   C(!result && shot.original_returned && state->stage == 9);
   C(trail->active && trail->complete && trail->identity == trail && trail->request.actor == &object->view);
   C(!trail->request.mode && trail->request.selector == -1);
   C(trail->request.bank == (type == 25 ? 0xae : 0) && trail->request.index == (type == 25 ? 6 : 0x3c));
   C(trail->count == (type == 25 ? 2u : 4u));
   if (type == 26) {
     C(late_word(object->view.bytes + 0x624) == 0x43160000);
     C(!late_word(object->view.bytes + 0x580) && !late_word(object->view.bytes + 0x584));
     C(late_word(object->view.bytes + 0x588) == 0x3e99999a);
   }
   C(!gh_om3be_em56_init_effect_request(&state->common.model, trail));
   C(gh_om3be_em56_registered_owner(&state->common.model, NULL) == object);
   state->r406_resource.source.generation++;
   C(!gh_om3be_em56_registered_owner(&state->common.model, NULL));
   state->r406_resource.source.generation--;
   C(gh_om3be_em56_registered_owner(&state->common.model, NULL) == object);
   /* 1B93E8 requests mode 2 retirement before removing the actor.
   * Step the real deferred destructors while the fixture still owns it. */
   gh_effect_release_bindings trail_storage = {
       effects, esp, emit, 0x100180, 0x26060, gh_effect_create_actor_match, effects};
   uint32_t release_pc = 0;
   unsigned release_slot = 0;
   C(!gh_game_effect_release_00306200(&trail_storage, &object->view, 0, 2, &release_pc, &release_slot));
   for (unsigned tick = 0; tick < 3; tick++)
     late_fx_step(&effect_frame, &frame_bind, &part_births);
 }
 /* Native abort releases the actual A-pool box, sphere, solid/model, registry. */
 C(!gh_om_factory_release(&factory)&&!gh_scene_dynamic_release(&dynamic));free(be);
}
