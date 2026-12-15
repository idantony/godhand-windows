#include "game_om382.h"
#include "registered_em27_room363.h"
#include "game_math_globals.h"
#include "game_collision_pairs.h"
static void check_registered_om363_ground_voice(gh_disc *disc,gh_audio_registry *registry,
 gh_sound_control *control,gh_sound_scene *scene,gh_boot_work *work,const gh_bundle *room,const gh_room_state *room_state)
{
 gh_heap *heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc),resource_size;uint8_t *elf=malloc(elf_size),*data=read_file(disc,"om/om63.dat",&resource_size);
 gh_game_math_globals math={0};C(elf&&data&&!gh_disc_read_boot_elf(disc,0,elf,elf_size)&&!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added=0;C(!gh_game_objects_add_pinned_001fece0(global,0x363,data,resource_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x363,data,resource_size));
 const int16_t old_room=work->room;work->room=0x102;float fog=1;uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_initializer_bindings initializer={.work=work,.init=init,.shapes=&shapes,.packet_heap=heap,.fog_rgb=&fog,.elf=elf,.elf_bytes=elf_size};
 gh_om_factory_bindings fb={.pools=&pools,.work=work,.room_state=room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,1));gh_om_runtime_create create={0};gh_om_object *object=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&object)&&object&&!gh_om_factory_initialize_runtime_weapon_001c9268(&factory,object));
 gh_om382_state *state=(gh_om382_state *)object->initialization;gh_actor_model *model=&state->common.model;uint8_t *a=object->view.bytes;
 memcpy(a+0x2f4,&(uint32_t){0x00010000},4);memset(a+0x600,0,4);memset(a+0x630,0,2);a[0x531]=2;
 memcpy(object->view.alias_f0,(float[4]){1,0,3,1},16);
 fprintf(stderr,"OM363_FACTORY stage%u common%u resource%X acquired%u ext%zu source%p handle%u\n",object->stage,state->common.stage,object->resource.kind,object->acquired,object->resource.file_extent,(void*)object->source.bytes,object->handle);
 C(gh_om_landing_363_owner(model,&model->root)==object&&gh_om_landing_363_owner(model,&object->view)==object);
 store(a+0x630,1);C(!gh_om_landing_363_owner(model,&model->root));memset(a+0x630,0,4);
 gh_game_scene_tables tables={.actors_ready=1};C(!gh_scene_actors_0012e670(&tables,room));
 gh_se_mix mix;gh_se_voice_engine *voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt before=random;gh_se_pitch_reference expected_pitch={0};C(!gh_se_pitch_load_reference(&expected_pitch,disc));
 gh_actor_attached_sound sound={.b={.voices=voices,.control=control,.scene=scene,.work=work,.random=&random},.bound=1};
 gh_sound_span programs,sys,vs,af,sh,tail;C(!gh_audio_bank_views(registry,0,&programs,&sys,&vs,&af)&&!gh_audio_sample_at(registry,0,144,&sh,&tail));
 size_t ses_size;uint8_t *ses=read_file(disc,"se/core.ses",&ses_size);check_original_ses_row(registry,ses,ses_size,0,0x11e);free(ses);
 uint8_t *descriptor=(uint8_t*)programs.data+word(programs.data+4)+0x11e*48,row[48],sample_row[16];memcpy(row,descriptor,48);memcpy(sample_row,sh.data,16);
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);C(raw_frames==14896&&raw_hash==UINT64_C(0x09a76a63b17be16a));gh_audio_pcm_release(&raw);
 const gh_actor_model good=*model;const gh_object_view resource=object->resource;const uint32_t pose=word(a+0x2f4);
 for(unsigned bad=0;bad<9;bad++){
  if(bad==0)store(a+0x630,1);if(bad==1)memcpy(a+0x600,&(uint32_t){1},4);if(bad==2)model->external_owner=object;
  if(bad==3)model->external_parent=model;if(bad==4)a[0x531]=1;if(bad==5)a[0x2f6]=2;
  if(bad==6)object->resource.source.generation++;if(bad==7)object->runtime_kind=0x361;if(bad==8)object->registered=0;
  C(!gh_om_landing_363_owner(model,&model->root));*model=good;object->resource=resource;object->runtime_kind=0x363;object->registered=1;
  memset(a+0x630,0,4);memset(a+0x600,0,4);memcpy(a+0x2f4,&pose,4);a[0x531]=2;
 }
 gh_title_player_view copy=model->root;C(!gh_om_landing_363_owner(model,&copy));
 for(unsigned trial=0;trial<12;trial++){
  memcpy(a+0x2f4,&pose,4);a[0x531]=2;memset(a+0x630,0,4);object->resource=resource;object->registered=1;*model=good;
  memcpy(descriptor,row,48);memcpy((uint8_t*)sh.data,sample_row,16);
  sound=(gh_actor_attached_sound){.b={.voices=voices,.control=control,.scene=scene,.work=work,.random=&random},.bound=1};
  C(!gh_actor_attached_sound_bind_scene_tables(&sound,&tables));
  gh_motion_sound_request request={.model=model,.actor=&model->root,.bank=0,.program=0x11e};uint32_t handle=0;const unsigned emitted=submissions;
  if(trial==1)memcpy(a+0x600,&(uint32_t){1},4);if(trial==2)model->native_identity=NULL;if(trial==3)object->resource.source.generation++;
  if(trial==4)descriptor[36]^=1;if(trial==5)memcpy((uint8_t*)sh.data,&(uint32_t){word(sample_row)+16},4);
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&sound,&request,&handle,&pc);
  fprintf(stderr,"OM363_11E trial%u status%u pc%08X handle%u emitted%u/%u\n",trial,status,pc,handle,submissions,emitted);
  if(trial>=1&&trial<=4){C(status&&!handle&&submissions==emitted);}
  else{
   if(trial==5){C(status&&!handle&&submissions==emitted);memcpy((uint8_t*)sh.data,sample_row,16);a[0x2f6]=2;C(!gh_actor_attached_sound_motion(&sound,&request,&handle,&pc));}
   C(handle&&!pc);gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&info.bank==0&&info.program==0x11e&&info.sample_slot==144);
   /* The effect commits phase2/clears531 before sound-manager submission. */
   a[0x2f6]=2;a[0x531]=0;
   if(trial==6)object->resource.source.generation++;if(trial==7)descriptor[16]^=1;
   if(trial==8)memcpy((uint8_t*)sh.data,&(uint32_t){word(sample_row)+16},4);if(trial==9)object->registered=0;
   if(trial>=6&&trial<=9){C(gh_se_voice_update(voices)!=GH_VOICE_OK&&submissions==emitted);
    object->resource=resource;object->registered=1;memcpy(descriptor,row,48);memcpy((uint8_t*)sh.data,sample_row,16);}
   int16_t offset;uint16_t pitch;C(!gh_se_pitch_choose_0037d760(&expected_pitch,-512,-400,&offset)&&!gh_se_pitch_q12_000038e4(&expected_pitch,offset,20000,&pitch));
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&submissions==emitted+1&&info.pitch_q12==pitch);
   const size_t frames=((uint64_t)raw_frames*4096+pitch-1)/pitch;
   C(submitted[emitted].frames==frames&&submitted[emitted].channels==1&&submitted[emitted].hash);
   printf("OM363 11E raw%zu/%016llX prepared+submitted%zu/%016llX rate%u trial%u\n",raw_frames,(unsigned long long)raw_hash,frames,(unsigned long long)submitted[emitted].hash,info.rate,trial);
   memcpy(object->view.alias_f0,(float[4]){2,0,4,1},16);C(!gh_se_voice_update(voices)&&submissions==emitted+1);
   if(trial==10){C(!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);
    const uint32_t old=object->handle;C(!gh_room_object_unregister(&pools,old,&factory)&&!gh_room_object_register(&pools,object,&factory,GH_ROOM_OBJECT_OM,9,&object->handle)&&object->handle!=old);
    C(!gh_se_voice_update(voices)&&submissions==emitted+1);}
   if(trial==11){const uint32_t old=object->handle;C(!gh_room_object_unregister(&pools,old,&factory)&&!gh_room_object_register(&pools,object,&factory,GH_ROOM_OBJECT_OM,9,&object->handle)&&object->handle!=old);C(gh_se_voice_update(voices)!=GH_VOICE_OK&&submissions==emitted+1);}
  }
  C(!memcmp(&before,&random,sizeof(before)));model->native_identity=good.native_identity;object->resource=resource;object->registered=1;memset(a+0x600,0,4);
  memcpy(descriptor,row,48);memcpy((uint8_t*)sh.data,sample_row,16);C(!gh_actor_attached_sound_abort(&sound)&&!model->sound_borrowers&&stops==submissions);
 }
 puts("PASS actual runtime OM363 factory/model landing11E original SES/ADPCM native submission,0MT,10 landing-owner refuses,sample retry without duplicate submission,pending resource/descriptor/registration refuses,phase2/moving/detached tail and recycled registry lifetime");
 C(!gh_om_factory_release(&factory));
 /* The EMS factory publishes a different registry type. Supply its real
  * OM63 and the post-detach pose at the sound boundary. The Take fixture
  * covers the actual 26B1E8 handoff and first falling Move separately. */
 gh_enemy_weapon item={0};gh_enemy_weapon_init child={0};int live=0;
 const gh_enemy_entry_bindings bindings={.pools=&pools,.room_objects=local,.global_objects=global,
    .work=work,.factory_serial=&serial,.init=init,.packet_heap=heap,.fog_rgb=&fog,.policy=GH_STATIC_BINARY32_REFERENCE};
 C(!gh_enemy_weapon_create_0030fa98(&item,&bindings,&live)&&live&&
   !gh_enemy_weapon_initialize_001c9268(&child,&item,&shapes,&live)&&live);
 model=&child.model;a=model->root.bytes;
 memcpy(a+0x2f4,&pose,4);a[0x531]=2;memset(a+0x630,0,4);
 memcpy(model->root.alias_f0,(float[4]){1,0,3,1},16);
 C(!gh_ems363_landing_owner(model,&model->root));
 item.loose_model=model;
 C(gh_ems363_landing_owner(model,&model->root)==&item&&gh_ems363_landing_owner(model,&item.object.view)==&item);
 gh_title_player_view alias=model->root;C(!gh_ems363_landing_owner(model,&alias));
 for(unsigned trial=0;trial<4;trial++){
  sound=(gh_actor_attached_sound){.b={.voices=voices,.control=control,.scene=scene,.work=work,.random=&random},.bound=1};
  C(!gh_actor_attached_sound_bind_scene_tables(&sound,&tables));
  gh_motion_sound_request request={.model=model,.actor=&model->root,.bank=0,.program=0x11e};
  const unsigned count=submissions;uint32_t handle=0;
  if(trial==0)item.resource.source.generation++;
  if(trial==1)store(a+0x630,1);
  if(trial==2)item.loose_model=NULL;
  gh_actor_motion_status rc=gh_actor_attached_sound_motion(&sound,&request,&handle,&pc);
  if(trial<3)C(rc&&!handle&&submissions==count);
  else{
   C(!rc&&handle&&!pc&&submissions==count);
   a[0x2f6]=2;a[0x531]=0;item.resource.source.generation++;
   C(gh_se_voice_update(voices)!=GH_VOICE_OK&&submissions==count);
   item.resource.source.generation--;
   gh_se_voice_info info;C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&
      info.native_voice&&!info.pending&&info.sample_slot==144&&submissions==count+1&&submitted[count].hash);
   C(!gh_se_voice_update(voices)&&submissions==count+1);
  }
  if(!trial)item.resource.source.generation--;
  item.loose_model=model;memset(a+0x630,0,4);
  C(!gh_actor_attached_sound_abort(&sound)&&!model->sound_borrowers&&!memcmp(&before,&random,sizeof(before)));
 }
 C(!gh_enemy_weapon_release_init(&child)&&!gh_enemy_weapon_release_factory(&item));
 puts("PASS independent EMS363 11E real sample144, typed registration, stale generation rejected before and after prepare, phase2 submission once");
 gh_se_voice_destroy(voices);gh_game_objects_destroy(global);gh_game_objects_destroy(local);
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
 work->room=old_room;free(data);free(elf);free(init);
}
