#include "game_effect_release.h"
#include "game_scene_exit_leaves.h"
#include "game_enemy_actor.h"
#include "game_enemy_timers.h"
#include "game_om382.h"
#include "registered_em27_room363.h"
static gh_actor_motion_status em27_voice_empty_effects(void *opaque,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
 unsigned slot;return gh_game_effect_release_00306200(opaque,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static void check_registered_em27_room363_voice(gh_disc *disc,gh_audio_registry *registry,
 gh_sound_control *control,gh_sound_scene *scene,const gh_bundle *pool_room)
{
 size_t en=(size_t)gh_disc_boot_elf_size(disc),rn,mn,wn;uint8_t *elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,en));
 uint8_t *room_data=read_file(disc,"st1/r102.dat",&rn),*md=read_file(disc,"em/em02.dat",&mn),*weapon_data=read_file(disc,"om/om63.dat",&wn);
 gh_bundle room;C(!gh_bundle_open(room_data,rn,&room));gh_heap *heap;gh_room_pools pools={0};
 C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,pool_room,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));C(init&&enemy);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
   !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x202,md,mn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x202,md,mn)&&
   !gh_game_objects_add_pinned_001fece0(global,0x363,weapon_data,wn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x363,weapon_data,wn));
 gh_boot_work work={.room=0x102};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,.dependency_flags=1,.entry_number=4};
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 memcpy((uint8_t*)&work+0x5e4,&(uint32_t){0x20000000},4);int original=0;
 C(gh_enemy_entry_002905d0(&enemy->entry,&eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&enemy->entry.frontier==0x28ebf0);
 memcpy((uint8_t*)&work+0x5e4,&(uint32_t){0},4);
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *a=model->root.bytes;
 C(gh_enemy_entry_model_has_registered_resource(model)&&word(a+0x564)==0x227);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
 size_t core_size;uint8_t *core=read_file(disc,"etc/core.dat",&core_size),*empty_esp=calloc(1,0x100180),*empty_emit=calloc(1,0x26060);
 gh_game_effects *empty_effects=calloc(1,sizeof(*empty_effects));C(core&&empty_esp&&empty_emit&&empty_effects);
 C(!gh_game_effects_initialize_00305a68(empty_effects,empty_esp,0x100180,empty_emit,0x26060,core,core_size,&room));
 gh_effect_release_bindings release={.effects=empty_effects,.esp=empty_esp,.esp_bytes=0x100180,.emitters=empty_emit,.emitter_bytes=0x26060};
 gh_actor_motion *motion=&enemy->motion.motion;motion->b=(gh_actor_motion_bindings){.model=model,.work=&work,.resource=md,.resource_bytes=mn,.ik_globals=&ik,.effect=em27_voice_empty_effects,.context=&release};
 C(!gh_actor_motion_begin_initial_00157568(motion,&motion->b,word(md+0x98),word(md+0x9c)));
 memcpy(a+0x16c4,&(uint32_t){8},4);memcpy(a+0x2f4,&(uint32_t){0x00017300},4);
 gh_actor_motion_call pickup={0};C(!gh_actor_motion_call_open_parameters_002a8578(&pickup,motion,&motion->b,word(md+0x488),word(md+0x48c),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&pickup));
 gh_game_prepare prepare={0};gh_room_state selected;uint8_t state=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){save,sizeof(save)},0x102,&state)&&!gh_room_state_select_002bebc8(&prepare,0x102,0,&selected));
 gh_game_math_globals math={0};gh_collision_pairs pairs={0};
 C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&
   !gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs)&&
   !gh_hitarea_objects_construct_001fde00(init,NULL)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_game_scene_tables tables={0};gh_scene_dynamic_owner dynamic={0};C(!gh_scene_actors_0012e670(&tables,&room)&&!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=en,.save={save,sizeof(save)}};
 gh_object_resource_bindings resources={0};gh_om_factory factory={0};
 gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&selected,.objects=global,.room_objects=objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 C(!gh_om_factory_bind(&factory,&fb,1));gh_om_runtime_create create={0};gh_om_object *weapon=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&weapon)&&weapon&&!gh_om_factory_initialize_runtime_weapon_001c9268(&factory,weapon));
 gh_om382_state *ws=(gh_om382_state*)weapon->initialization;memcpy(weapon->view.bytes+0x56a,&(uint16_t){2},2);
 float rate=1;uint8_t phase=1;uint32_t pc=0;gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.scene_tables=&tables};
 C(!gh_om382_move_prefix_001c9860(ws,&runtime,NULL,&phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_collision_scroll_mutation scroll={0};C(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,&enemy->entry,&factory,weapon->handle,&tables,&scroll));
 memcpy(a+0x2f4,&(uint32_t){0x00041600},4);gh_actor_motion_call attack={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&attack,motion,&motion->b,word(md+0x4cc),word(md+0x4d0),0,2,0,0)&&!gh_actor_motion_call_step_002a8578(&attack)&&gh_registered_em27_room363_attack_motion(model));
 gh_se_mix mix;gh_se_voice_engine *voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(registry,(gh_audio_output*)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt before=random;
 gh_actor_attached_sound sound={0};gh_actor_attached_sound_bindings sb={voices,control,scene,&work,&random};
 const gh_sound_control old_control=*control;control->listener_mode110=1;
 const gh_object_view source=enemy->entry.resource;gh_actor_motion_invocation call=motion->original_call;
 for(unsigned cue=0;cue<2;cue++){
  const int16_t program=cue?0x11d:0x113;
  for(unsigned bad=0;bad<8;bad++){
   enemy->entry.resource=source;enemy->entry.published=1;enemy->timers.room_weapon_stage=5;
   memcpy(a+0x2f4,&(uint32_t){0x00041600},4);gh_actor_motion_call rebound={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&rebound,motion,&motion->b,word(md+0x4cc),word(md+0x4d0),0,2,0,0)&&!gh_actor_motion_call_step_002a8578(&rebound));
   call=motion->original_call;
   if(bad==1)enemy->entry.resource.source.generation++;
   if(bad==2)enemy->entry.published=0;
   if(bad==3)motion->original_call.candidate_offset+=4;
   if(bad==4)motion->original_call.release_previous=1;
   if(bad==5)ws->common.model.external_child_handle++;
   if(bad==6)weapon->resource.source.generation++;
   if(bad==7)memcpy(a+0x16c4,&(uint32_t){7},4);
   if(bad){C(!gh_registered_em27_room363_attack_motion(model));}
   if(bad>=3){
    if(bad==5)ws->common.model.external_child_handle--;
    if(bad==6)weapon->resource.source.generation--;
    memcpy(a+0x16c4,&(uint32_t){8},4);continue;
   }
   C(!gh_actor_attached_sound_bind(&sound,&sb)&&!gh_actor_attached_sound_bind_scene_tables(&sound,&tables));
   gh_motion_sound_request request_sound={.model=model,.actor=&enemy->entry.object.view,.bank=0,.program=program};
   uint32_t handle=0;const unsigned submission=submissions;
   gh_actor_motion_status result=gh_actor_attached_sound_motion(&sound,&request_sound,&handle,&pc);
   fprintf(stderr,"EM27 WEAPON cue%X bad%u status%u pc%08X handle%u\n",program,bad,result,pc,handle);
   if(bad){
    if(!result){C(handle&&gh_se_voice_update(voices));}
    C(submissions==submission&&!memcmp(&before,&random,sizeof(before)));
   }
   else{
    C(!result&&handle&&!pc);const int16_t *pcm;size_t frames;
    recorded_output_fail_once=1;C(gh_se_voice_update(voices)&&submissions==submission);
    C(!gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&pcm&&frames);const uint64_t expected_hash=pcm_hash(pcm,frames);
    gh_actor_motion_call idle_call={0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&idle_call,motion,&motion->b,word(md+0x44c),word(md+0x450),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle_call));
    /* Source was P4 at queue; retained voice identity survives P5, then the
     * original same-frame return to idle while its issued C1 stays bound. */
    memcpy(a+0x2f4,&(uint32_t){0},4);
    C(!gh_se_voice_update(voices)&&submissions==submission+1&&submitted[submission].channels==1&&
      submitted[submission].frames==frames&&submitted[submission].hash==expected_hash);
    gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&info.bank==0&&info.program==program&&info.sample_slot==(cue?143u:134u)&&info.rate==(cue?20000u:16000u));
    printf("EM27 room363 CORE%X PCM%zu hash%016llX original slot%u rate%u\n",program,frames,(unsigned long long)expected_hash,info.sample_slot,info.rate);
    memcpy(a+0x2f4,&(uint32_t){0x00051600},4);
   }
   if(bad==5)ws->common.model.external_child_handle--;
   if(bad==6)weapon->resource.source.generation--;
   memcpy(a+0x16c4,&(uint32_t){8},4);
   C(!gh_actor_attached_sound_abort(&sound)&&!model->sound_borrowers);
  }
 }
 enemy->entry.resource=source;motion->original_call=call;enemy->entry.published=1;enemy->timers.room_weapon_stage=5;
 C(!memcmp(&before,&random,sizeof(before)));gh_se_voice_destroy(voices);*control=old_control;
 C(!gh_enemy_timers_release_room_weapon(&enemy->timers)&&!gh_om_factory_release(&factory));
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic));
 C(!gh_hitarea_shapes_abort(init,&pc)&&!gh_game_object_pool_release_001fdfa8(init,&pc));int freed;
 C(!gh_collision_pairs_free_002a7280(&pairs,&freed)&&freed&&!gh_collision_pairs_release(&pairs));
 C(!gh_effect_create_begin_native_shutdown(empty_effects));gh_effect_create_forget_on_owner_destroy(empty_effects);free(empty_effects);free(empty_esp);free(empty_emit);free(core);
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(weapon_data);free(md);free(room_data);free(elf);
 puts("PASS registered exchanged227 real room363 attachment CORE113/11D owned PCM and retained idle, zeroMT, four provider source refusals and ten caller C1/borrow refusals");
}
