static int r202_dagger_enabled;
#include "game_effects_frame.h"
#include "r202_boss_opening_fixture.inc"
#include "r202_escort_fixture.inc"
#ifdef GH_TEST_R202_HOLD_FX
#include "r202_hold_fx_fixture.inc"
#endif
#ifdef GH_TEST_R202_MELEE_FX
#include "r202_melee_fx_fixture.inc"
#include "r202_escort_dagger_fixture.inc"
#endif
#ifdef GH_TEST_R202_OPENING_PCM
#include "r202_boss_opening_voice_fixture.inc"
#include "r202_boss_jump_fixture.inc"
#ifdef GH_TEST_R202_DEATH
#include "r202_death_fixture.inc"
#endif
#include "r202_live_reaction_fixture.inc"
#include "r202_run_voice_fixture.inc"
#else
static uint32_t r202_entry_clock(void *opaque){uint32_t *value=opaque;return ++*value;}
#endif
static void verify_r202_boss_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
 size_t room_size=0,em_size=0,core_size=0,aux_size=0;uint8_t *room_data=load(disc,"st2/r202.dat",&room_size),
  *em_data=load(disc,"em/em03.dat",&em_size),*aux_data=load(disc,"em/em20.dat",&aux_size),*core_data=load(disc,"etc/core.dat",&core_size);
 const uint64_t room_hash=hash(room_data,room_size),em_hash=hash(em_data,em_size);
 C(room_size==882080&&em_size==3368832);
 gh_bundle bundle={0};gh_bundle_entry ems={0};gh_heap *heap=NULL;gh_room_pools pools={0};
 C(!gh_bundle_open(room_data,room_size,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&ems.bytes[4]==3&&
   !gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=0x202,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};
 C(!gh_core_save_system_init(save));gh_game_prepare prepare={0};uint8_t state=0;float rate=1;
 C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,0x202,&state)&&!gh_room_state_select_002bebc8(&prepare,0x202,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x203,em_data,em_size,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x203,em_data,em_size)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x220,aux_data,aux_size,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x220,aux_data,aux_size));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core_data,core_size,&bundle));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 gh_game_math_globals math=*parent->shapes.math;C(!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);uint32_t fog=0;
 const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,
   .actor_match=gh_effect_create_actor_match,.context=effects};
 gh_effect_create_bindings spawn={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_collision_scroll_mutation scroll={0};gh_enemy_actor_bindings b=*parent;
 b.entry=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
   .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
   .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_size};
 b.actors=&actors;b.canonical_rate=&work.canonical_rate574;b.solids=&solids;b.default_heap=heap;b.weapon_scroll=&scroll;
 b.shapes=(gh_hitarea_shape_bindings){&pairs,&math,GH_STATIC_BINARY32_REFERENCE};b.spawn_effect=&spawn;
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
#ifdef GH_TEST_R202_OPENING_PCM
 r202_opening_configure_pcm();r202_opening_pcm_open(disc,&b,&bundle,elf,elf_size);
 b.entry.banks=r202_audio.banks;r202_opening_continue=verify_r202_boss_jump;r202_opening_voice_open=NULL;
 r202_live_before=NULL;
 if(r202_live_enabled){r202_live_before=verify_r202_live_reaction;r202_opening_continue=NULL;
  r202_opening_real_sound=r202_live_sound;r202_opening_real_context=&r202_live;r202_opening_voice_close=r202_live_close;}
#ifdef GH_TEST_R202_RUN_PCM
 r202_opening_real_sound=NULL;r202_opening_real_context=NULL;r202_opening_continue=NULL;r202_opening_voice_flush=NULL;r202_opening_voice_close=r202_run_close;
#endif
#endif
 #ifdef GH_TEST_R202_MELEE_FX
 r202_melee_open(disc,&b);r202_next_disc=disc;r202_next_bundle=&bundle;r202_live_before=verify_r202_melee;
#ifdef GH_TEST_R202_ESCORT_DEATH
 r202_live_before=verify_r202_escort_death;
#endif
 if(r202_continuous_mode){r202_continuous_prepare(disc,&b,&bundle,elf,elf_size);rb.banks=r202_melee_banks;rb.resources=b.entry.resources;}
#endif
 gh_em_resource_prefix prefix={0};gh_enemy_ems_bindings eb={.actor=b};gh_enemy_ems *owner=NULL;int detail=0;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 /* Missing real emitter storage pauses after the genuine model/Init prefix. */
 spawn.storage.emitters=NULL;
 gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 C(status&&pc==0x306528&&serial==1&&prefix.spawn_cursor==0);
 gh_game_title_player *pending_actor=NULL;C(!gh_enemy_manager_get_00290868(init,0,&pending_actor)&&pending_actor);
 gh_enemy_ems_live pending={0};
 for(size_t i=0;i<pools.object_slots;++i){const gh_room_object_binding *binding=pools.objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_ENEMY||binding->object!=pending_actor)continue;
  void *registered=NULL;C(!gh_room_object_lookup(&pools,binding->handle,GH_ROOM_OBJECT_ENEMY,binding->owner,&registered)&&registered==pending_actor);
  pending.enemy202=(gh_enemy_actor*)binding->owner;pending.actor=pending_actor;
  C(&pending.enemy202->entry.object==pending_actor);pending.model=&pending.enemy202->entry.initialize.model.model;
 }C(pending.enemy202);
 gh_effect_create_call *pending_call=&pending.enemy202->spawn_effect;C(gh_enemy203_spawn_effect_request(pending.model,pending_call));
 gh_effect_create_call copied=*pending_call;C(!gh_enemy203_spawn_effect_request(pending.model,&copied));
 const gh_game_mt blocked_rng=init->random;uint8_t *blocked_raw=malloc(pending_actor->view.size);C(blocked_raw);memcpy(blocked_raw,pending_actor->view.bytes,pending_actor->view.size);
 for(unsigned retry=0;retry<2;++retry){C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&pc==0x306528&&serial==1&&prefix.spawn_cursor==0&&
   !memcmp(&blocked_rng,&init->random,sizeof(blocked_rng))&&!memcmp(blocked_raw,pending_actor->view.bytes,pending_actor->view.size));}
 for(unsigned bad=0;bad<6;++bad){const gh_effect_create_request correct=pending_call->request;
  if(!bad)pending_call->request.bank=0x58;if(bad==1)pending_call->request.index=2;if(bad==2)pending_call->request.mode=0;
  if(bad==3)pending_call->request.selector=0;if(bad==4)pending_call->request.actor=NULL;
  const uint64_t generation=pending.enemy202->entry.resource.source.generation;if(bad==5)--pending.enemy202->entry.resource.source.generation;
  C(!gh_enemy203_spawn_effect_request(pending.model,pending_call));
  pending_call->request=correct;pending.enemy202->entry.resource.source.generation=generation;
 }
 const unsigned raw_fields[]={0x564,0x1648,0x1644,0x164c,0x1650,0x2f4};
 for(unsigned bad=0;bad<6;++bad){uint8_t *field_bytes=pending_actor->view.bytes+raw_fields[bad];const uint32_t original=word(field_bytes);
  put(field_bytes,original^1u);C(!gh_enemy203_spawn_effect_request(pending.model,pending_call));put(field_bytes,original);}
 const gh_effect_create_request true_request=pending_call->request;pending_call->request.mode=0;
 gh_effect_create_bindings denied_spawn=spawn;denied_spawn.model=pending.model;
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(pending_call,&denied_spawn)==GH_EFFECT_UNSUPPORTED&&pending_call->frontier==0x306528&&
   !memcmp(&blocked_rng,&init->random,sizeof(blocked_rng))&&!memcmp(blocked_raw,pending_actor->view.bytes,pending_actor->view.size));
 pending_call->request=true_request;
 free(blocked_raw);spawn.storage.emitters=emit;
 status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(status)fprintf(stderr,"R202 Entry status%u pc%X detail%d cursor%u serial%u\n",status,pc,detail,prefix.spawn_cursor,serial);
 C(!status&&owner&&serial==3&&prefix.stage==9&&prefix.spawn_cursor==3);
 const gh_game_mt completed_rng=init->random;C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==3&&!memcmp(&completed_rng,&init->random,sizeof(completed_rng)));
 gh_enemy_ems_live live[3]={{0}};uint32_t handles[3]={0};
 for(unsigned row=0;row<3;++row){gh_game_title_player *actor=NULL;
  C(!gh_enemy_manager_get_00290868(init,(uint8_t)row,&actor)&&actor&&
    !gh_enemy_ems_handle_for_actor(owner,actor,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row)&&live[row].enemy202);
  gh_enemy_actor *enemy=live[row].enemy202;const uint8_t *p=actor->view.bytes;
  fprintf(stderr,"R202 row%u stage%u occurrence%u kind%X dep%X state%X hp%X scale%X elite%u boss%u pair%zX/%zX expected%X/%X\n",row,enemy->stage,enemy->entry.initialize.model.occurrence,word(p+0x2fc)>>16,word(p+0x564),word(p+0x2f4),word(p+0x548),word(p+0x110),p[0x17c1],p[0x622],enemy->motion.motion.motion.offset,enemy->motion.motion.sequence_offset,word(em_data+(row?0x1560:0x18f0)),word(em_data+(row?0x1564:0x18f4)));
  C(enemy->stage==13&&enemy->final.complete&&enemy->entry.initialize.model.occurrence==(row?2u:1u)&&
    word(p+0x2fc)>>16==0x203&&word(p+0x564)==(row?0x205u:0x251u)&&
    word(p+0x2f4)==(row?0x100u:0x7700u)&&word(p+0x548)==(row?148u:1490u)*0x10001u&&
    word(p+0x110)==(row?0x3f800000u:0x3f99999au)&&p[0x17c1]==!row&&p[0x622]==!row&&
    enemy->motion.motion.motion.offset==word(em_data+(row?0x1560:0x18f0))&&
    enemy->motion.motion.sequence_offset==word(em_data+(row?0x1564:0x18f4)));
  C(enemy->tail.springs_ready==!row&&enemy->spawn_effect.complete==!row);
  if(!row)C(!gh_enemy203_spawn_effect_request(live[row].model,&enemy->spawn_effect)&&enemy->tail.spring_profile.count==4&&word(p+0x1818)==2&&p[0x531]==6&&!p[0x1868]&&p[0x615]==1&&word(p+0x76c)==0x3f800000);
  else C(!p[0x615]);
  C(gh_enemy203_is_r202_entry(&enemy->entry.request,0x202));
  for(unsigned bad=0;bad<6;++bad){gh_enemy_request wrong=enemy->entry.request;
   if(!bad)wrong.appearance^=1;if(bad==1)wrong.flags^=1;if(bad==2)wrong.dependency_flags=1;
   if(bad==3)wrong.object_kind=0x202;if(bad==4)wrong.entry_number=63;
   C(!gh_enemy203_is_r202_entry(&wrong,bad==5?0x104:0x202));}
 }
#ifdef GH_TEST_R202_MELEE_FX
#ifdef GH_TEST_R202_DUAL_WARNING
 r202_dual_peer=live[2].enemy202;
#endif
 if(r202_dagger_enabled)verify_r202_dagger(disc,live[1].enemy202,&b,&room,elf,elf_size);
#endif
 /* Keep the two escorts' random draws out of the independent leader cases. */
 if(!r202_dagger_enabled&&r202_ai_case<0&&!r202_live_before){r202_escort_motion_scene=&bundle;verify_r202_escort(owner,&b,&room,elf,elf_size);}
#ifdef GH_TEST_R202_DEATH
 r202_death_room=&room;
#endif
#ifdef GH_TEST_R202_HOLD_FX
 (void)verify_r202_boss_opening;
 verify_r202_hold_fx(disc,owner,&b,&bundle,elf,elf_size);
#else
 #ifdef GH_TEST_R202_MELEE_FX
 r202_grab_receiver_owner=owner;
#endif
#ifdef GH_TEST_R202_ESCORT_DEATH
 r202_ed_owner=owner;r202_ed_room=&room;
#endif
#ifdef GH_TEST_R202_PROJECTILE
 r202_projectile_room=&room;
#endif
#ifdef GH_TEST_R202_CHARGE
 r202_charge_scene=&bundle;r202_charge_room=&room;
#endif
 if(!r202_dagger_enabled)verify_r202_boss_opening(disc,owner,&b,&bundle,elf,elf_size);
#endif
 unsigned emitters=0;for(unsigned i=0;i<256;++i){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(effects,i,&v))continue;
  if(!v.actor){C(!v.selector&&!v.model&&(word(v.payload+0x18c)&0xffffu)==3&&gh_effect_ambient_row_is_bound(effects,word(v.payload+0x18c)>>16,v.record));continue;}
  if(word(v.payload+0x18c)==0x00020058u){C(gh_effect_stamp19_death_part_is_bound(&v));continue;}
  C(v.actor==&live[0].actor->view&&v.selector==v.actor&&v.model==live[0].model&&v.part==live[0].model->parts+29&&
    gh_effect_em03_emitter_is_bound(effects,&v));++emitters;}C(emitters==3);
 gh_game_effects_frame fx_frame={0};
#ifdef GH_TEST_R202_OPENING_PCM
 gh_effects_frame_globals *globals=&r202_jump_fx_globals;

 const gh_effects_frame_bindings update={.storage=storage,.work=&work,.init=init,.globals=globals,.profile=&r202_jump_fx_profile,
   .current_player=&r202_opening_live_player->view,.clock=r202_jump_clock,.clock_context=&r202_jump_fx_clock,.atan_coeff=envelope.atan_coeff,.actors=&actors,.policy=GH_STATIC_BINARY32_REFERENCE};
#else
#ifdef GH_TEST_R202_MELEE_FX
 gh_effects_frame_globals *frame_globals=&r202_melee_fx_globals;
#else
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_effects_frame_globals *frame_globals=r202_escort_evade_fx_ran?&r202_escort_evade_fx_globals:&globals;
#endif
 gh_game_scene_aux profile={0};uint32_t clock=0;
 const gh_effects_frame_bindings update={
#ifdef GH_TEST_R202_MELEE_FX
   .current_player=r202_continuous_player?&r202_continuous_player->view:NULL,
#endif
   .storage=storage,.work=&work,.init=init,.globals=frame_globals,.profile=&profile,
   .clock=r202_entry_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&actors,.policy=GH_STATIC_BINARY32_REFERENCE};
#endif
 for(unsigned i=0;i<3;++i){gh_effect_status frame_status=
#ifdef GH_TEST_R202_DEATH
 r202_death_continue_fx(&update)
#else
 gh_game_effects_frame_update_0030f228(&fx_frame,&update)
#endif
;
  if(frame_status)fprintf(stderr,"R202 FX step%u status%u pc%X emitter%u esp%u\n",i,frame_status,fx_frame.frontier,fx_frame.emitter_index,fx_frame.esp_index);C(!frame_status);}
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_audio_registry *registry=NULL;gh_se_mix mix={0};gh_se_voice_engine *voices=NULL;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));
 for(unsigned row=0;row<3;++row){
#ifdef GH_TEST_R202_ESCORT_DEATH
#ifdef GH_TEST_R202_ESCORT_RETIRE
 if(row==r202_ed_stamp)continue;
#endif
 if(!live[row].enemy202->entry.published){C(word(live[row].actor->view.bytes+0x250)&0x80000000u);continue;}
#endif
 gh_enemy_manager_remove remove={.release_placements=1};int removed=0;
  gh_actor_motion_status removed_status=gh_enemy_ems_remove_00290770(owner,&remove,handles[row],voices,&removed,&pc);
  if(removed_status)fprintf(stderr,"R202 remove row%u status%u pc%X\n",row,removed_status,pc);
  C(!removed_status&&removed&&(word(live[row].actor->view.bytes+0x250)&0x80000002u)==0x80000002u);
 }
 unsigned drain=0;for(;drain<200;++drain){int refs=1;C(!gh_effect_create_actor_has_live_refs(effects,&live[0].actor->view,&refs));if(!refs)break;
  gh_effect_status frame_status=
#ifdef GH_TEST_R202_DEATH
 r202_death_continue_fx(&update)
#else
 gh_game_effects_frame_update_0030f228(&fx_frame,&update)
#endif
;
  if(frame_status)fprintf(stderr,"R202 FX drain%u status%u pc%X\n",drain,frame_status,fx_frame.frontier);C(!frame_status);}
 C(drain<200);
 if(!r202_opening_real_sound){C(!gh_enemy_ems_release_native(&owner,&pc));}
 else for(unsigned row=0;row<3;++row){r206_ems_retire_context context={.owner=owner,.bindings={.effects=effects,.dynamic=&dynamic}};
#ifdef GH_TEST_R202_RUN_FX
  context.bindings.release_effect=r202_run_effect_release;context.bindings.effect_context=&r202_run_release_storage;
#endif
  gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,init));
  const gh_object_move_bindings resolver={r206_ems_resolve,r206_ems_unused_move,&context,elf,elf_size};
  const gh_object_trans_bindings destroy={.invoke=r206_ems_destroy,.context=&context,.erase=r206_ems_erase};
  C(!gh_game_object_step_bind_live(&trans,&resolver)&&!gh_game_object_step_bind_trans(&trans,&destroy));int erased=0;
  for(unsigned age=0;age<3;++age){gh_object_step_status retired=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handles[row],&erased,&pc);
   if(retired)fprintf(stderr,"R202 mode3 row%u age%u status%u pc%X stage%u\n",row,age,retired,pc,context.call.stage);
   C(!retired&&erased==(age==2));}
  C(context.invokes==1&&context.erases==1&&context.call.stage==7);
 }
 C(!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 C(!gh_scene_dynamic_release(&dynamic));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);
 #ifdef GH_TEST_R202_MELEE_FX
 if(r202_continuous_player){C(!gh_game_title_player_release(r202_continuous_player));r202_continuous_player=NULL;}
#endif
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
#ifdef GH_TEST_R202_OPENING_PCM
 r202_opening_pcm_dispose();
#endif
#ifdef GH_TEST_R202_OPENING_PCM
 C(!gh_game_title_player_release(r202_opening_live_player));r202_opening_live_player=NULL;
#endif
#ifdef GH_TEST_R202_MELEE_FX
 r202_melee_close();
#endif
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(room_data,room_size)&&em_hash==hash(em_data,em_size));
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);free(elf);free(init);free(aux_data);free(core_data);free(em_data);free(room_data);
 printf("PASS R202 actual three EMS: 203/251 MD1 app11 base1400+90=1490HP + two203/205 MD2 148HP; fullInit/A8:1 three part29 emitters/nativeFX stop-drain%u/identity negatives/heap0\n",drain);
}
