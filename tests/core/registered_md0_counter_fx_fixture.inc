static uint32_t md0_fx_clock(void *opaque){return ++*(uint32_t*)opaque;}
static gh_effect_status md0_fx_frame(gh_game_effects_frame *frame,const gh_effects_frame_bindings *b)
{
 const gh_effect_status status=gh_game_effects_frame_update_0030f228(frame,b);
 if(status)fprintf(stderr,"MD0 FX frame status%u pc%X stage%u emitter%u/%u esp%u/%u childPC%X updatePC%X\n",
   status,frame->frontier,frame->stage,frame->emitter_index,frame->emitter_stage,frame->esp_index,frame->esp_stage,
   frame->esp_call.frontier,frame->esp_update.frontier);
 return status;
}
/* Actual registered plain MD0/528 -> authored27 -> existing type7/1A. */
static void registered_md0_counter_fx_fixture(gh_disc *disc,gh_enemy_ems *enemies,
 gh_room_state *room,gh_game_init_state *init,gh_boot_work *work,const gh_bundle *room_bundle,
 const uint8_t *elf,size_t elf_bytes,const gh_enemy_retire_bindings *retire_source,
 gh_game_scene_tables *actors,const float *atan_coeff)
{
 gh_game_title_player *actor=NULL;uint32_t pc=0,handle=0;
 C(!gh_enemy_manager_get_00290868(init,18,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(enemies,actor,&handle)&&handle);
 gh_enemy_ems_live live={0};C(!gh_enemy_ems_live_at(enemies,handle,&live)&&live.enemy202&&live.model);
 gh_enemy_entry *entry=&live.enemy202->entry;gh_actor_model *model=live.model;
 C(entry->initialize.model.occurrence==0&&gh_enemy_entry_model_is_default_counter(model));
 uint8_t *raw=actor->view.bytes;const gh_object_view resource=entry->resource;
 const gh_model_view script=model->script;const unsigned occurrence=entry->initialize.model.occurrence;
 gh_actor_motion *motion=&live.enemy202->motion.motion;gh_motion_ik_globals ik={0};
 C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=model,.work=work,.resource=resource.bytes,
   .resource_bytes=resource.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 *motion=(gh_actor_motion){.b=mb,.bound=1,.complete=1};model->motion_owner=motion;
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,word(resource.bytes+0x528),
   word(resource.bytes+0x52c),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 put(raw+0x2f4,0x01011d01);const gh_actor_motion bound=*motion;
 const uint32_t hp=word(raw+0x548),scale=word(raw+0x114);const gh_game_mt original_random=init->random;
 const gh_effect_create_request request={.bank=0x58,.index=0x27,.actor=&actor->view,.mode=0,.selector=-1};
 int ended=0;C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   (word(raw+0x3ac)>>16)==1);
 uint8_t packet[12];memcpy(packet,raw+0x3b0,sizeof(packet));
 gh_enemy202_move consumer={.enemy=live.enemy202,.runtime={.entry=entry,.motion=motion,
   .timers=&live.enemy202->timers,.hitareas=&live.enemy202->hitareas},.pending_ai_pc=0x25bcc0,.elf=elf,.elf_bytes=elf_bytes};
 C(gh_enemy_sequence_effects_0014fb48(&consumer)==GH_ACTOR_MOTION_UNSUPPORTED&&
   consumer.frontier==0x306528&&!consumer.death_effect_create.active);
 for(unsigned bad_record=0;bad_record<4;++bad_record){
  memcpy(raw+0x3b0,packet,sizeof(packet));
  if(!bad_record)raw[0x3b9]^=4;
  if(bad_record==1)raw[0x3b1]++;
  if(bad_record==2)raw[0x3b8]=0;
  if(bad_record==3)put(raw+0x3b4,1);
  C(gh_enemy_sequence_effects_0014fb48(&consumer)==GH_ACTOR_MOTION_UNSUPPORTED&&
    consumer.frontier==0x14fb48&&!consumer.death_effect_create.active&&
    !memcmp(&original_random,&init->random,sizeof(original_random)));
 }
 memcpy(raw+0x3b0,packet,sizeof(packet));

 for(unsigned bad=0;bad<13;++bad){
  *motion=bound;model->native_identity=model;model->script=script;entry->resource=resource;entry->published=1;
  entry->initialize.model.occurrence=occurrence;gh_effect_create_request candidate=request;
  uint32_t candidate_scale=scale;gh_title_player_view copied=actor->view;
  switch(bad){
   case 1:model->native_identity=NULL;break;
   case 2:entry->published=0;break;
   case 3:entry->resource.file_extent--;break;
   case 4:motion->original_call.release_previous=0;break;
   case 5:motion->original_call.work=NULL;break;
   case 6:model->script.bytes++;break;
   case 7:entry->initialize.model.occurrence=1;break;
   case 8:entry->resource.source.generation++;break;
   case 9:candidate.index=0x59;break;
   case 10:candidate.actor=&copied;break;
   case 11:candidate_scale++;break;
   case 12:motion->sequence_offset++;break;
  }
  gh_effect_create_call call={0};
  C(gh_effect_create_actor_sequence_model_0014fb48(&call,&candidate,candidate_scale,model)==
    (bad?GH_EFFECT_UNSUPPORTED:GH_EFFECT_OK));
  C((bad?!call.active:call.active)&&!memcmp(&original_random,&init->random,sizeof(original_random))&&word(raw+0x548)==hp);
 }
 *motion=bound;model->native_identity=model;model->script=script;entry->resource=resource;entry->published=1;
 entry->initialize.model.occurrence=occurrence;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *fx=calloc(1,sizeof(*fx));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(fx&&esp&&emit&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 gh_effect_create_bindings b={.storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=fx},
   .work=work,.random=&init->random,.model=model,.atan_coeff=atan_coeff};
 gh_effect_view est;C(!gh_effect_est_at_00306030(fx,0x58,0x27,&est)&&word(est.bytes+4)==4);
 gh_game_mt expected=init->random;for(unsigned i=0;i<4;i++)if(!est.bytes[16+i*0x2f0+0x28e]){uint32_t v;C(!gh_game_mt_next_0030f348(&expected,&v));}
 gh_effect_create_call create={0};C(!gh_effect_create_actor_sequence_model_0014fb48(&create,&request,scale,model));
 const unsigned parts=model->parts_allocated;model->parts_allocated=2;
 C(gh_game_effect_create_00306528(&create,&b)==GH_EFFECT_BOUNDS&&create.stage==3&&create.row==0&&create.frontier==0x303a30);
 const gh_game_mt suspended=init->random;const uint32_t serial=create.serial;
 model->native_identity=NULL;
 C(gh_game_effect_create_00306528(&create,&b)==GH_EFFECT_UNSUPPORTED&&create.serial==serial&&
   !memcmp(&suspended,&init->random,sizeof(suspended)));
 model->native_identity=model;model->parts_allocated=parts;
 C(!gh_game_effect_create_00306528(&create,&b)&&create.complete&&create.count==4&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 const gh_game_mt completed=init->random;
 C(!gh_game_effect_create_00306528(&create,&b)&&!memcmp(&completed,&init->random,sizeof(completed)));
 gh_game_effects *copied_owner=malloc(sizeof(*copied_owner));C(copied_owner);*copied_owner=*fx;
 gh_effect_emitter_view stale={0};
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(fx,i,&v)&&v.initialized&&v.model==model&&
   v.part==model->parts+(i<2?2:0)&&v.record.bytes==est.bytes+16+i*0x2f0&&
   gh_effect_player_attachment_emitter_is_bound(&v));
  float matrix[16];C(!gh_effect_node_world_matrix_native(fx,1,i,v.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
  gh_effect_emitter_view forged=v;forged.serial++;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.record.bytes+=0x2f0;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.part=model->parts+1;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.creator=NULL;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.creator_identity++;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.creator=copied_owner;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  forged=v;forged.model=(const gh_actor_model*)(uintptr_t)1;C(!gh_effect_player_attachment_emitter_is_bound(&forged));
  if(!i)stale=v;
 }
 free(copied_owner);
 /* Already born effects do not read the former AI, HP or sampler invocation. */
 put(raw+0x2f4,0x0202);put(raw+0x548,0);motion->original_call=(gh_actor_motion_invocation){0};
 for(unsigned i=0;i<4;i++){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(fx,i,&v)&&gh_effect_player_attachment_emitter_is_bound(&v));}
 *motion=bound;put(raw+0x548,hp);
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
 gh_game_pl_camera camera={0};gh_game_camera camera_identity={0};gh_display_state display={0};
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&camera_identity,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&
   !gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const float eye[3]={2,2,5},target[3]={0,0,0};
 memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
   &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740(&camera,&projection,&pc));
 gh_game_camera *saved_camera=init->active_camera;init->active_camera=camera.identity;
 C(!gh_effect_create_bind_frame_globals(fx,&globals)&&!gh_effect_create_bind_frame_actors(fx,actors));
 const gh_esp_create_bindings children={.storage=b.storage,.random=&init->random,.work=work,.globals=&globals,
   .actors=actors,.atan_coeff=atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(fx,i,&v));gh_esp_create_call child={0};
  C(!gh_esp_create_begin_00300e30(&child,i,v.serial)&&!gh_game_esp_create_00300e30(&child,&children)&&child.complete);
  gh_effect_esp_view e;C(!gh_effect_create_esp_at(fx,child.slot,&e)&&e.initialized&&e.type==(i<2?7:0x1a)&&
   gh_effect_player_attachment_esp_is_bound(fx,&e));
  gh_effect_esp_view bad=e;bad.creator_identity++;C(!gh_effect_player_attachment_esp_is_bound(fx,&bad));
 }
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 gh_game_scene_aux profile={0};uint32_t ticks=0,ratio=0;const uint32_t old_rate=word(init->enemies+0x548);
 C(!gh_effects_frame_set_speed_00292f38(&globals,init,&ratio,0x3f800000));
 const gh_effects_frame_bindings frame_bind={.storage=b.storage,.work=work,.init=init,.current_player=&player.view,
   .globals=&globals,.profile=&profile,.clock=md0_fx_clock,.clock_context=&ticks,.actors=actors,
   .atan_coeff=atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.display=&display};
 gh_game_effects_frame frame={0};
 C(!md0_fx_frame(&frame,&frame_bind));
 unsigned slot=0;C(!gh_game_effect_release_00306200(&b.storage,&actor->view,0,0,&pc,&slot));
 int refs=1;unsigned frames=0;
 while(refs&&frames++<90){C(!md0_fx_frame(&frame,&frame_bind));C(!gh_effect_create_actor_has_live_refs(fx,&actor->view,&refs));}
 C(!refs&&!gh_effect_player_attachment_emitter_is_bound(&stale));
 /* The other 25BCC0 choice binds 530/534 and publishes 58:59. */
 gh_actor_motion_call alternate={0};gh_effect_create_request burst=request;burst.index=0x59;
 C(!gh_actor_motion_call_open_parameters_002a8578(&alternate,motion,&mb,word(resource.bytes+0x530),
   word(resource.bytes+0x534),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&alternate)&&alternate.complete);
 put(raw+0x2f4,0x01011d01);
 create=(gh_effect_create_call){0};
 C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,scale,model)==GH_EFFECT_UNSUPPORTED&&!create.active);
 C(!gh_effect_create_actor_sequence_model_0014fb48(&create,&burst,scale,model)&&
   !gh_game_effect_create_00306528(&create,&b)&&create.complete&&create.count==10);
 gh_effect_view est59;C(!gh_effect_est_at_00306030(fx,0x58,0x59,&est59)&&word(est59.bytes+4)==10);
 for(unsigned i=0;i<10;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(fx,i,&v)&&v.initialized&&v.model==model&&
     v.record.bytes==est59.bytes+16+i*0x2f0&&gh_effect_player_attachment_emitter_is_bound(&v));
  gh_effect_emitter_view wrong=v;wrong.serial++;C(!gh_effect_player_attachment_emitter_is_bound(&wrong));
 }
 C(!md0_fx_frame(&frame,&frame_bind));
 C(!gh_game_effect_release_00306200(&b.storage,&actor->view,0,0,&pc,&slot));
 refs=1;frames=0;while(refs&&frames++<120){C(!md0_fx_frame(&frame,&frame_bind));C(!gh_effect_create_actor_has_live_refs(fx,&actor->view,&refs));}
 C(!refs);
 *motion=bound;
 create=(gh_effect_create_call){0};C(!gh_effect_create_actor_sequence_model_0014fb48(&create,&request,scale,model)&&
   !gh_game_effect_create_00306528(&create,&b)&&create.complete);
 gh_effect_emitter_view next;C(!gh_effect_create_emitter_at(fx,0,&next)&&next.serial!=stale.serial&&
   next.creator_identity==stale.creator_identity&&!gh_effect_player_attachment_emitter_is_bound(&stale));
 /* A whole host-owner reset is distinct from the original live-effect kill. */
 const uint32_t active=word(emit+0x26000);
 C(!gh_effect_create_begin_native_shutdown(fx)&&word(emit+0x26000)==active&&
   !gh_effect_player_attachment_emitter_is_bound(&next));
 /* A new host pool incarnation starts with fresh storage; shutdown above did not emulate Kill. */
 memset(esp,0,0x100180);memset(emit,0,0x26060);memset(fx,0,sizeof(*fx));C(!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 create=(gh_effect_create_call){0};C(!gh_effect_create_actor_sequence_model_0014fb48(&create,&request,scale,model)&&
   !gh_game_effect_create_00306528(&create,&b)&&create.complete);
 C(!gh_effect_create_bind_frame_globals(fx,&globals)&&!gh_effect_create_bind_frame_actors(fx,actors));
 gh_effect_emitter_view incarnation;C(!gh_effect_create_emitter_at(fx,0,&incarnation)&&
   incarnation.serial==stale.serial&&incarnation.creator_identity!=stale.creator_identity&&
   !gh_effect_player_attachment_emitter_is_bound(&stale));
 /* Original manager unlink leaves the registered allocation alive for FX. */
 unsigned physical=0;while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=18)physical++;
 C(physical<room->active[8]);room->active[12+physical*24+0x14]=1;
 put(raw+0x250,word(raw+0x250)|0xa0000000u);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;gh_audio_output *output;int32_t error;
 C(!gh_audio_output_create(&output,&error)&&!gh_audio_output_set_gain(output,0)&&!gh_audio_registry_create(&registry)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices));
 gh_enemy_manager_remove removal={0};int removed=0;
 C(!gh_enemy_ems_remove_00290770(enemies,&removal,handle,voices,&removed,&pc)&&removed&&!entry->published);
 C(!gh_effect_create_emitter_at(fx,0,&incarnation)&&gh_effect_player_attachment_emitter_is_bound(&incarnation));
 C(!gh_game_effect_release_00306200(&b.storage,&actor->view,0,0,&pc,&slot));
 refs=1;frames=0;while(refs&&frames++<90){C(!md0_fx_frame(&frame,&frame_bind));C(!gh_effect_create_actor_has_live_refs(fx,&actor->view,&refs));}
 C(!refs);gh_enemy_retire_bindings retire=*retire_source;retire.effects=fx;retire.effect_context=&b.storage;
 gh_enemy_full_retirement retired={0};C(!gh_enemy_ems_retire_0030f8b0(enemies,&retired,handle,&retire,&pc)&&retired.stage==7);
 C(!gh_effect_player_attachment_emitter_is_bound(&incarnation));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);gh_audio_output_destroy(output);
 init->active_camera=saved_camera;put(init->enemies+0x548,old_rate);C(!gh_effect_create_begin_native_shutdown(fx));free(fx);free(esp);free(emit);free(core);
 puts("PASS registered MD0 actual528/C1 authored58:27 four EST rows, real type7/1A particles+node/frame/release, paused ctor no repeated seed, 12 birth guards, forged creator/serial/part/record/model rejection, post-action and unlinked lifetime, pool-slot and owner-incarnation reuse");
}
