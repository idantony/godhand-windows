#include "game_om_initialize.h"
#include "game_om300_retire.h"
static unsigned r202_projectile_core8;static const gh_room_state *r202_projectile_room;
static gh_actor_motion_status r202_projectile_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)opaque;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof)&&gh_actor_motion_bound_r202_ranged(q->sequence_owner,0));
 if(q->bank==1){int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x251,&bank)&&bank==-1);*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 C(!q->bank&&q->program==8);gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);if(status)return status;
 C(!gh_se_voice_update(r202_next_voices));gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,*handle,&info)&&!info.pending&&info.native_voice&&info.frames);r202_projectile_core8++;return GH_ACTOR_MOTION_OK;
}
typedef struct {gh_effect_create_bindings effects;gh_effect_create_call impact;unsigned impacts;int enabled;} r202_projectile_probe;
static gh_object_step_status r202_projectile_impact(void *context,const gh_actor_model *model,const uint32_t pos[3],uint32_t yaw,uint32_t *pc)
{
 r202_projectile_probe *probe=context;C(!yaw);probe->effects.model=model;
 if(!probe->impact.active)C(!gh_effect_create_em03_projectile_impact_00306838(&probe->impact,pos));
 C(gh_om3be_r202_em50_impact_request(model,&probe->impact));
 if(!probe->enabled){*pc=0x306838;return GH_OBJSTEP_UNSUPPORTED;}
 const gh_effect_status status=gh_game_effect_create_00306528(&probe->impact,&probe->effects);*pc=probe->impact.frontier;
 if(status)return GH_OBJSTEP_UNSUPPORTED;C(probe->impact.complete);++probe->impacts;return GH_OBJSTEP_OK;
}
static gh_actor_motion_status r202_projectile_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{r202_projectile_probe *probe=context;unsigned slot=0;return gh_game_effect_release_00306200(&probe->effects.storage,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static gh_object_step_status r202_projectile_remove_sound(void *context,gh_actor_model *model,uint32_t *pc)
{(void)context;*pc=0;return gh_se_voice_detach_actor_002ce488(r202_next_voices,model)?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static void r202_projectile_flight(gh_om_factory *factory,gh_om_object *object,const gh_enemy_actor_bindings *b,
 const gh_title_player_view *player,const gh_object_opacity_environment *opacity,const gh_effect_create_bindings *effects,const void *elf,size_t elf_size)
{
 gh_om3be_state *state=(gh_om3be_state*)object->initialization;uint8_t *p=object->view.bytes;uint32_t pc=0;
 gh_display_state display={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc));
 const gh_effects_frame_bindings update={.storage=effects->storage,.work=b->entry.work,.init=b->entry.init,.globals=&r202_melee_fx_globals,.profile=&profile,
  .clock=r202_melee_fx_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=player,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 r202_projectile_probe probe={.effects=*effects};gh_om_frame_state frame={0};
 const gh_om_frame_runtime runtime={.init=b->entry.init,.canonical_rate=b->canonical_rate,.solids=b->solids,.scene_tables=b->actors,
  .context=&probe,.break_effect=r202_projectile_impact,.release_effect=r202_projectile_release,.remove_sound=r202_projectile_remove_sound};
 const gh_object_move_request request={.handle=object->handle,.original_entry=0x1b92f0,.actor=object->view};
 C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,opacity));
 unsigned flight=0,particles=0;gh_object_step_status status=GH_OBJSTEP_OK;
 for(;flight<250;flight++){
  const gh_game_mt mt=b->entry.init->random;float before[3],velocity[3],rate;memcpy(before,object->view.alias_f0,12);memcpy(velocity,p+0x580,12);
  memcpy(&rate,b->entry.init->enemies+0x548,4);rate*=*b->canonical_rate;
  status=gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status){fprintf(stderr,"PROJECTILE flight%u e%u pc%X phase%u special%u state%u pos%g/%g/%g\n",flight,status,pc,frame.phase,frame.special_phase,p[0x2f4],*(float*)object->view.alias_f0,*(float*)(object->view.alias_f0+4),*(float*)(object->view.alias_f0+8));break;}
  C(frame.complete&&!p[0x2f4]&&word(state->attack.bytes+0x4c)==60&&(word(state->attack.bytes+0x44)>>16)==0x41);
  for(unsigned k=0;k<3;k++){volatile float delta=velocity[k]*rate,next=before[k]+delta;float got;memcpy(&got,object->view.alias_f0+4*k,4);C(got==next);}
  C(!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
  gh_game_effects_frame fx={0};gh_effect_status effect=gh_game_effects_frame_update_0030f228(&fx,&update);
  if(effect)fprintf(stderr,"PROJECTILE FX flight%u e%u pc%X emitter%u esp%u\n",flight,effect,fx.frontier,fx.emitter_index,fx.esp_index);C(!effect);
  for(unsigned k=0;k<1024;k++){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(effects->storage.effects,k,&v)||word(v.payload+0x23a)!=0xf00a8u)continue;
   C(!v.type&&gh_effect_registered_object_esp_is_bound(effects->storage.effects,&v)&&gh_effect_em03_esp_is_bound(effects->storage.effects,&v));particles++;
   if(particles==1){gh_effect_esp_view bad=v;bad.serial^=1;C(!gh_effect_em03_esp_is_bound(effects->storage.effects,&bad));bad=v;bad.creator_identity^=1;C(!gh_effect_em03_esp_is_bound(effects->storage.effects,&bad));
    uint8_t copy[0x400];memcpy(copy,v.payload,sizeof(copy));bad=v;bad.payload=copy;C(!gh_effect_em03_esp_is_bound(effects->storage.effects,&bad));
    const uint64_t epoch=state->em50_resource.source.generation;state->em50_resource.source.generation--;C(!gh_effect_em03_esp_is_bound(effects->storage.effects,&v));state->em50_resource.source.generation=epoch;C(gh_effect_em03_esp_is_bound(effects->storage.effects,&v));}
  }
  C(!gh_om_frame_next_call(&frame));
 }
 C(flight<250&&status==GH_OBJSTEP_UNSUPPORTED&&pc==0x306838&&frame.special_phase==5&&state->em50_impact_frame==&frame&&probe.impact.active&&!probe.impact.complete);
 uint8_t saved[0x630];memcpy(saved,p,sizeof(saved));const gh_game_mt mt=b->entry.init->random;
 C(gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==status&&pc==0x306838&&!memcmp(saved,p,sizeof(saved))&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 for(unsigned bad=0;bad<6;bad++){gh_effect_create_call changed=probe.impact;const gh_effect_create_request q=changed.request;
  if(!bad)changed.request.actor=&object->view;if(bad==1)changed.request.mode=0;if(bad==2)changed.request.index=0xf;if(bad==3)changed.configuration_positioned=0;
  if(bad==4)changed.configuration_positioned_position[1]^=1;if(bad==5)changed.request.selector=0;
  C(!gh_om3be_r202_em50_impact_request(&state->common.model,&changed));changed.request=q;
 }
 probe.enabled=1;C(!gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&p[0x2f4]==1&&probe.impacts==1&&!state->em50_impact_frame);
 C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&(word(p+0x250)&0x80000002u)==0x80000002u&&probe.impacts==1);
 unsigned drain=0;for(;drain<200;drain++){int live=0;C(!gh_effect_create_actor_has_live_refs(effects->storage.effects,&object->view,&live));if(!live)break;
  gh_game_effects_frame fx={0};gh_effect_status effect=gh_game_effects_frame_update_0030f228(&fx,&update);if(effect)fprintf(stderr,"PROJECTILE drain%u e%u pc%X\n",drain,effect,fx.frontier);C(!effect);}
 C(drain<200&&particles);
 /* Original Trans mode3 observes the removed actor after marking its retire bit. */
 put(p+0x250,word(p+0x250)|0x20000000u);const uint32_t handle=object->handle;
 gh_collision_scroll_mutation scroll={0};const gh_om300_retire_bindings rb={.factory=factory,.tables=b->actors,.scroll=&scroll,.solids=b->solids,.effects=effects->storage};
 gh_om300_full_retirement retired={0};gh_room_pool_status gone=gh_om_retire_0030f8b0(&retired,&rb,handle);
 if(gone)fprintf(stderr,"PROJECTILE retire e%u pc%X stage%u prefix%u\n",gone,retired.frontier,retired.stage,retired.prefix.stage);
 C(!gone&&retired.stage==5&&!object->view.bytes&&!object->registered&&!gh_om_factory_release_retired(factory)&&!gh_collision_scroll_mutation_release(&scroll));
 /* Positioned A8:10 has no actor borrow and continues after its projectile retires. */
 for(unsigned i=0;i<120;i++){gh_game_effects_frame fx={0};C(!gh_game_effects_frame_update_0030f228(&fx,&update));}
 fprintf(stderr,"PASS R202 real3BE0 %u scaled flight/60 Give41 frames, %u ESP00 observations, wall A8:10 pause/retry/native5rows, drain%u/fullmode3/120detachedFXframes\n",flight,particles,drain);
}
static void r202_projectile_after_fx(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;uint32_t pc=0;
 r202_next_audio(b,elf,elf_size);motion->b.sound=r202_projectile_sound;r202_projectile_core8=0;
 size_t size=0;uint8_t *be=load(r202_next_disc,"om/ombe.dat",&size);gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(size==992&&!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,b->entry.room_heap)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x3be,be,size,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x3be,be,size));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.room_heap));
 gh_om_initializer_bindings ib={.work=b->entry.work,.packet_heap=b->entry.packet_heap,.fog_rgb=b->entry.fog_rgb,.init=b->entry.init,
  .shapes=&b->shapes,.dynamic=&dynamic,.player=player,.elf=elf,.elf_bytes=elf_size};uint8_t serial=1;
 gh_om_factory factory={0};const gh_om_factory_bindings fb={.pools=b->entry.pools,.work=b->entry.work,.room_state=r202_projectile_room,.objects=objects,.room_objects=objects,.factory_serial=&serial,.resources=&b->entry.resources,.initializer=&ib};
 C(!gh_om_factory_bind(&factory,&fb,2));gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;impact.storage.emitters=NULL;
 gh_enemy202_move move={0};gh_actor_motion_status status=GH_ACTOR_MOTION_OK;unsigned tick=0;
 for(;tick<80;tick++){
  move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
   !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));move.projectile_factory=&factory;
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)break;C(move.original_returned&&word(raw+0x2f4)==0x12300u);
 }
 fprintf(stderr,"R202 projectile t%u e%u pc%X serial%u objects%zu raw%X flags%X sample%X core8%u\n",tick,status,move.frontier,serial,factory.count,word(raw+0x2f4),r202_opening_half(raw+0x3ac),word(raw+0x430),r202_projectile_core8);
 C(tick<80&&status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&factory.count==1&&serial==2&&r202_projectile_core8==1);
 gh_om_object *object=factory.objects;gh_om3be_state *state=(gh_om3be_state*)object->initialization;
 C(object->registered&&object->view.size==0x630&&object->resource.kind==0x3be&&state->stage==7&&state->common.model.ready&&
  state->attack_created&&state->contact_created&&state->shooter==&enemy->entry.object.view&&word(object->view.bytes+0x610)==0&&
  gh_om3be_r202_em50_launch_source(&enemy->entry));
 const gh_game_mt mt=b->entry.init->random;uint8_t saved[0x630];memcpy(saved,object->view.bytes,sizeof(saved));
 for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==status&&move.frontier==0x306528&&
  serial==2&&factory.count==1&&!memcmp(saved,object->view.bytes,sizeof(saved))&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 const size_t candidate=motion->original_call.candidate_offset;const float time=motion->sequence_time;const uint64_t generation=enemy->entry.resource.source.generation;const uint32_t flags=word(raw+0x3ac);
 for(unsigned bad=0;bad<7;bad++){
  if(!bad)motion->original_call.candidate_offset+=4;if(bad==1)motion->original_call.release_previous=0;
  if(bad==2)--enemy->entry.resource.source.generation;if(bad==3)motion->sequence_time=0;if(bad==4)raw[0x2f7]=1;
  if(bad==5)raw[0x3ac]=0;if(bad==6)motion->sequence_stage=1;
  gh_om_runtime_create denied={0};gh_om_object *out=NULL;C(gh_om_factory_create_r202_em50_3be(&factory,&denied,&enemy->entry,&out)==GH_PLACE_UNSUPPORTED&&
   !denied.bound&&!out&&serial==2&&factory.count==1&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
  motion->original_call.candidate_offset=candidate;motion->original_call.release_previous=1;enemy->entry.resource.source.generation=generation;
  motion->sequence_time=time;motion->sequence_stage=0;raw[0x2f7]=0;put(raw+0x3ac,flags);
 }
 C(gh_om3be_r202_em50_launch_source(&enemy->entry));
 impact=*b->spawn_effect;impact.model=motion->b.model;C(!gh_enemy202_move_bind_impact(&move,&impact));
 status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 if(status)fprintf(stderr,"PROJECTILE launch resume e%u pc%X stage%u effectstage%u\n",status,move.frontier,state->stage,state->launch_effect.stage);
 C(!status&&move.original_returned&&state->stage==9&&state->launch_effect.complete&&serial==2&&factory.count==1);
 C(gh_om3be_r202_em50_registered_owner(&state->common.model,NULL)==object);
 unsigned launch_rows=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(impact.storage.effects,i,&v)||word(v.payload+0x18c)!=0xf00a8u)continue;
  C(gh_effect_registered_object_emitter_is_bound(impact.storage.effects,&v)&&gh_effect_em03_emitter_is_bound(impact.storage.effects,&v));launch_rows++;
  gh_effect_emitter_view bad=v;bad.serial^=1;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&bad));bad=v;bad.creator_identity^=1;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&bad));
  bad=v;bad.part=NULL;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&bad));uint8_t copy[0x260];memcpy(copy,v.payload,sizeof(copy));bad=v;bad.payload=copy;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&bad));
  const uint64_t epoch=state->em50_resource.source.generation;state->em50_resource.source.generation--;
  C(!gh_om3be_r202_em50_registered_owner(&state->common.model,NULL)&&!gh_effect_em03_emitter_is_bound(impact.storage.effects,&v));state->em50_resource.source.generation=epoch;
  const uint32_t subtype=word(object->view.bytes+0x610);put(object->view.bytes+0x610,4);C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&v));put(object->view.bytes+0x610,subtype);
 }
 C(launch_rows==3);
 const uint32_t prior_state=word(raw+0x2f4);const size_t prior_candidate=motion->original_call.candidate_offset;
 put(raw+0x2f4,0x1500);motion->original_call.candidate_offset+=4;
 C(gh_om3be_r202_em50_registered_owner(&state->common.model,NULL)==object);
 r202_projectile_flight(&factory,object,b,player,opacity,&impact,elf,elf_size);
 put(raw+0x2f4,prior_state);motion->original_call.candidate_offset=prior_candidate;C(!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc));
 C(!gh_scene_dynamic_release(&dynamic));gh_game_objects_destroy(objects);free(be);r202_melee_next_audio_close();
 fprintf(stderr,"PASS R202 23 source/3BE constructor+registration+Init/realCORE8/C1 timed source/7negatives/stableA8:F pause/3launchrows/source-change-independent-flight/native-wall-impact/mode3\n");
}
