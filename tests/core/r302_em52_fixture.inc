#include "game_player_frame.h"
#ifdef GH_TEST_R302_ATTACK_FX
#include "r302_attack_fx_fixture.inc"
#ifdef GH_TEST_R302_RETAKE
#include "r302_retake_fixture.inc"
#endif
#endif
typedef struct {unsigned sounds,aborts;int block,release;} r302_take_probe;
static gh_actor_motion_status r302_take_sound(void *ctx,const gh_motion_sound_request *r,uint32_t *h,uint32_t *pc)
{
 r302_take_probe *q=ctx;q->sounds++;C(!r->bank&&r->program==0x6e&&!r->other_actor);*h=0;
 if(q->block){q->block=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status r302_take_abort(void *ctx,const gh_player_frame_bindings *b,uint32_t *pc)
{
 (void)b;r302_take_probe *q=ctx;q->aborts++;*pc=0x126770;
 return q->release?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_UNSUPPORTED;
}
/* Isolated original109928 caller contract. The actual EMS/MD0 actor,
 * original21A538 parameters and260B30 geometry publish the real collision.
 * Only its SEQ hit-bit caller input is staged; audio/abort are observed seams.
 * Complete damage settlement stops at the intentionally absent player solid. */
static void r302_player_take(gh_enemy_ems *owner,gh_enemy_ems_live *live,const gh_enemy_actor_bindings *b,
 const gh_bundle *room,const uint8_t *elf,size_t elf_bytes,gh_enemy202_move *attack)
{
 gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,room,b->entry.room_heap,0x302,1));
 gh_enemy_actor *enemy=live->enemy202;uint8_t *p=live->actor->view.bytes;gh_game_init_state *init=b->entry.init;
 C(gh_enemy_ems_cem00_take_model(owner,&live->actor->view)==live->model);
 gh_title_player_view copied=live->actor->view;C(!gh_enemy_ems_cem00_take_model(owner,&copied));
 uint8_t *old=malloc(live->actor->view.size);C(old);memcpy(old,p,live->actor->view.size);
 C(word(p+0x1874)==20&&word(p+0x1878)==0x37&&word(p+0x1888)==20&&word(p+0x188c)==0x3e&&word(p+0x76c)==0x405fffff);
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};fenv_t original;C(!fegetenv(&original));
 uint8_t saved[GH_CORE_SAVE_BYTES];C(b->entry.save.size==sizeof(saved));memcpy(saved,b->entry.save.bytes,sizeof(saved));
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));const gh_game_mt random=init->random;
 for(unsigned rounding=0;rounding<4;rounding++)for(unsigned which=0;which<6;which++){
  memcpy(p,old,live->actor->view.size);memcpy(init->heat,heat,sizeof(heat));
  const unsigned heavy=which>=4,power=69,pending=heavy?52:69;
  const unsigned hp=(const unsigned[]){51,100,11,10,100,10}[which];
  const unsigned expected_hp=(const unsigned[]){20,69,1,0,77,0}[which];
  const uint32_t expected_state=(const uint32_t[]){0x101,0x601,0x101,2,0x301,0x102}[which];
  gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  put(raw+0x548,hp*0x10000u+100);put(raw+0x5a8,0x3f800000);put(raw+0x15d0,0);put(raw+0x15f4,0);put(raw+0x5f4,which==1?100:0);
  gh_hitarea_object take;uint32_t pc=0;int present,index;
  C(!gh_hitarea_object_create_001fe218(init,&player.view,0,&take,&present,&pc)&&present);
  float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};const uint32_t zero[3]={0};
  C(!gh_hitarea_add_sphere_001fdaf0(&take,&b->shapes,(const uint8_t*)matrix,zero,0x41200000,&index,&pc)&&!gh_hitarea_object_set_active_001fd668(&take,1,&pc));
  C(!gh_actor_model_update_hierarchy_00149eb8(live->model,GH_STATIC_BINARY32_REFERENCE));
  memcpy(p+0x3ac,&(uint16_t){heavy?2:1},2);C(!gh_enemy_attack_area_00260b30(attack));
  C(word(enemy->hitareas.units[4].bytes+0x4c)==power);
  {const uint8_t *node,*world;gh_collision_pair_shape shape;
   C(!gh_hitarea_node_at(&enemy->hitareas.units[4],0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&world));
   memcpy(matrix+12,world+48,12);memcpy(player.view.alias_f0,live->actor->view.alias_f0,16);
  }
  C(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
  uint32_t pauses[2];C(!gh_hitarea_pause_words_from_elf(elf,elf_bytes,pauses));
  gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_bytes,.current_player=&player.view,.player_pause_words=pauses};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
  const gh_title_player_view *source=NULL;C(!gh_hitarea_object_last_hit_actor(&take,&source)&&source==&live->actor->view&&word(take.bytes+0x4c)==power&&word(take.bytes+0x40)==UINT32_MAX&&
   (take.bytes[0x46]|(unsigned)take.bytes[0x47]<<8)==(heavy?0x3e:0x37));
  /* The already-published ledger survives a later AI/parameter change. */
  put(p+0x2f4,0);memset(p+0x1870,0,0x28);
  /* Sound seam never dereferences this offline model token; no PL00 skin/PCM claim. */
  gh_actor_model sound_model={0};r302_take_probe probe={.block=1};gh_player_frame_bindings pb={.player=&player,.work=b->entry.work,.init=init,.save=b->entry.save,.elf=elf,.elf_bytes=elf_bytes,
   .model=&sound_model,.scene_at=&at,.take_object=&take,.take_binding_known=1,.enemies=owner,.damage_sound=r302_take_sound,.damage_sound_context=&probe,.damage_abort=r302_take_abort,.damage_context=&probe};
  gh_game_player_frame frame={.b=pb,.bound=1,.stage=10};
  C(!fesetround(modes[rounding]));
  /* Each malformed retained packet must pause twice before any HP/audio. */
  for(unsigned bad=0;bad<6;bad++){
   const uint32_t flags=word(take.bytes+0x60),retained=heavy?17:0;const int owner_slot=enemy->entry.slot;const uint8_t publication=init->enemies[owner_slot*20+16];const size_t extent=enemy->entry.resource.file_extent;
   if(!bad)put(take.bytes+0x40,0);if(bad==1)put(take.bytes+0x60,0);
   if(bad==2)enemy->entry.resource.source.generation++;if(bad==3)enemy->entry.resource.file_extent--;
   if(bad==4)put(raw+0x160c,retained+1);if(bad==5)init->enemies[owner_slot*20+16]=0;
   for(unsigned retry=0;retry<2;retry++){gh_player_frame_status st=gh_game_player_frame_00108ab0(&frame,&pb);C(st==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&frame.damage_stage==4&&
    (word(raw+0x548)>>16)==hp&&!probe.sounds&&!probe.aborts);}
   put(take.bytes+0x40,UINT32_MAX);put(take.bytes+0x60,flags);if(bad==2)enemy->entry.resource.source.generation--;enemy->entry.resource.file_extent=extent;put(raw+0x160c,retained);init->enemies[owner_slot*20+16]=publication;
  }
  gh_player_frame_status committed=gh_game_player_frame_00108ab0(&frame,&pb);C(committed==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&frame.damage_stage==6&&frame.pending_damage==(int32_t)pending&&
   (word(raw+0x548)>>16)==expected_hp&&word(raw+0x160c)==(heavy?17:0)&&probe.sounds==1);
  const uint32_t committed_heat=word(init->heat+4);const int slot=enemy->entry.slot;const uint8_t published=init->enemies[slot*20+16];init->enemies[slot*20+16]=0;
  C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x126770&&probe.sounds==2&&probe.aborts==1);
  probe.release=1;
  C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1351d8&&frame.stage==11&&word(raw+0x2f4)==expected_state);
  const uint32_t stagger=word(raw+0x5f4),cooldown=word(raw+0x5f8);
  for(unsigned retry=0;retry<2;retry++)C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1351d8&&
   (word(raw+0x548)>>16)==expected_hp&&word(init->heat+4)==committed_heat&&probe.sounds==2&&probe.aborts==2&&word(raw+0x5f4)==stagger&&word(raw+0x5f8)==cooldown&&
   word(raw+0x2f4)==expected_state&&!memcmp(&random,&init->random,sizeof(random))&&fegetround()==modes[rounding]);
  init->enemies[slot*20+16]=published;
  C(!gh_hitarea_object_clear_shapes_001fd580(&take,&present,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc)&&!gh_hitarea_forget_actor_native(init,&player.view));
  C(!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc));
 }
 memcpy(b->entry.save.bytes,saved,sizeof(saved));C(!gh_scene_at_units_release(&at));C(!fesetenv(&original));memcpy(p,old,live->actor->view.size);memcpy(init->heat,heat,sizeof(heat));free(old);
 puts("PASS real R302 EM52 authored20/native69 collision Take37/3E, living/stagger130/survival1/lethal<=10, sound/abort retry and four FENV; isolated damage caller through original reaction selector");
}

/* Original R302 whole EMS: row0 EM52 boss; rows1/2 remain deferred EM52/204,21E. */
#ifdef GH_TEST_R302_DEATH
#include "r302_death_fixture.inc"
#endif
static unsigned r302_bank_refs(const gh_game_effects *effects,int bank)
{for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==bank)return effects->resources[i].references;return 0;}
#ifdef GH_TEST_R302_WALK05
#include "r302_walk05_fixture.inc"
#endif
static void check_r302_em52_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned attack15_case)
{
 size_t rn,en,xn,cn,ln;uint8_t *rd=load(disc,"st3/r302.dat",&rn),*em=load(disc,"em/em52.dat",&en),
  *aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn),*language_data=load(disc,"etc/core_usa.bin",&ln);
 const uint64_t rh=hash(rd,rn),eh=hash(em,en);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&word(ems.bytes+4)==3);
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=0x302,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0,state=0;gh_core_save_view save={saved,sizeof(saved)};float rate=1;
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded;
 C(!gh_game_prepare_002a5d40(&prepare,save,0x302,&state)&&!gh_room_state_select_002bebc8(&prepare,0x302,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x252,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x252,em,en)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x220,aux,xn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,xn));
 gh_object_sound_load sounds={0};C(!gh_game_object_sounds_001feaa0(&sounds,objects,0x252,0x252,0,&work,NULL,NULL,&pc)&&
   sounds.count==1&&sounds.requests[0]==0x252);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room_bundle));
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&room_bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes)&&
   !gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_bundle language;gh_bundle_entry idd;gh_id_state *id=calloc(1,sizeof(*id));gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(id&&!gh_bundle_open(language_data,ln,&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&
   !gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_enemy_request request;int spawn;int16_t saved_hp;
 C(!gh_enemy_request_from_room_00294ca0(&room,0,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&gh_enemy252_is_r302_entry(&request,0x302));
 C(gh_enemy_is_cem00_placement(&request,0x302)&&!gh_enemy_stage3_is_cem00_entry(&request,0x302));
 for(unsigned i=0;i<3;i++){unsigned occurrence=99;C(!gh_enemy_model_occurrence_002ddea0(0x252,(const uint32_t[]){0x252,0x204,0x21e}[i],&occurrence)&&occurrence==i);}
 gh_event_spring_profile event_profile={0},native_profile={0};
 C(!gh_event_spring_profile_from_elf(&event_profile,0x252,elf,elf_bytes)&&event_profile.count==10&&event_profile.original_scratch==0x61b150&&
   !gh_actor_spring_profile_from_elf(&native_profile,0x252,0x252,elf,elf_bytes)&&native_profile.count==6&&native_profile.original_scratch==0x61b030);
 uint8_t deferred[48];memcpy(deferred,room.active+12+24,48);
 const gh_game_mt initial=init->random;const size_t before=gh_heap_used(heap);
 for(unsigned bad=0;bad<8;bad++){
  gh_enemy_request changed=request;if(!bad)changed.entry_number=1;if(bad==1)changed.appearance=1;if(bad==2)changed.flags=1;
  if(bad==3)changed.dependency_flags=1;if(bad==4)changed.dependency_kind=0x20f;if(bad==5)changed.object_kind=0x279;
  if(bad==6)work.room=0x304;if(bad==7)changed.flags=0x80000000u;
  C(!gh_enemy252_is_r302_entry(&changed,work.room));gh_enemy_entry denied={0};int ready=1;
  C(gh_enemy_entry_002905d0(&denied,&b.entry,&changed,0,0,&ready)==GH_ACTOR_MODEL_UNSUPPORTED&&!ready&&!denied.published&&
    !denied.object.allocation.pointer&&!serial&&gh_heap_used(heap)==before&&!memcmp(&initial,&init->random,sizeof(initial)));
  work.room=0x302;
 }
 gh_object_view resource;gh_bundle_entry banks[2];C(!gh_game_objects_find(objects,0x252,&resource)&&
   !gh_enemy_resource_directory_entry(&resource,0x10a4,"EFF",banks)&&!gh_enemy_resource_directory_entry(&resource,0x24e8,"EFF",banks+1));
 const gh_effect_view b72={banks[0].bytes,banks[0].size},baa={banks[1].bytes,banks[1].size};
 C(b72.size==5824&&baa.size==94080&&!gh_game_effects_register_252_00305758(effects,1,b72));
 gh_enemy_ems_bindings eb={.actor=b};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 gh_scene_placement_status first_status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 fprintf(stderr,"R302 first status%d pc%X serial%u cursor%u detail%d\n",first_status,pc,serial,prefix.spawn_cursor,detail);
 C(first_status==GH_PLACE_UNSUPPORTED&&pc==0x305908&&owner&&!prefix.spawn_cursor&&serial==1);
 gh_game_title_player *pending;C(!gh_enemy_manager_get_00290868(init,0,&pending)&&pending&&r302_bank_refs(effects,0x72)==1&&r302_bank_refs(effects,0xaa)==1);
 const size_t paused=gh_heap_used(heap);uint8_t *copy=malloc(pending->view.size);C(copy);memcpy(copy,pending->view.bytes,pending->view.size);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&serial==1&&
   gh_heap_used(heap)==paused&&r302_bank_refs(effects,0x72)==1&&!memcmp(copy,pending->view.bytes,pending->view.size)&&!memcmp(&initial,&init->random,sizeof(initial)));
 C(!gh_game_effects_release_252_00305778(effects,1,b72)&&!r302_bank_refs(effects,0xaa));
 /* The original reads the live system flag again at HUD registration.
  * Sound registration was already completed before this suspended bank call. */
 put((uint8_t*)&work+0x5e4,word((uint8_t*)&work+0x5e4)&~0x20000000u);
 gh_scene_placement_status entered=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(entered)fprintf(stderr,"R302 EM52 status%d pc%X detail%X cursor%u serial%u\n",entered,pc,detail,prefix.spawn_cursor,serial);
 C(!entered&&prefix.spawn_cursor==3&&prefix.stage==9&&serial==1);
 gh_game_title_player *actor;uint32_t handle;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor);int got_handle=gh_enemy_ems_handle_for_actor(owner,actor,&handle);int got_live=got_handle?9:gh_enemy_ems_live_at(owner,handle,&live);
 fprintf(stderr,"R302 complete actorSame%d handleStatus%d handle%u liveStatus%d stage%u row%u cert%d parts%u occurrence%u\n",actor==pending,got_handle,handle,got_live,live.enemy202?live.enemy202->stage:0,live.physical_row,live.model?gh_enemy_entry_model_has_registered_resource(live.model):0,live.model?live.model->part_count:0,live.enemy202?live.enemy202->entry.initialize.model.occurrence:99);
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor==pending&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.enemy202->stage==13&&live.physical_row==0&&
   gh_enemy_entry_model_has_registered_resource(live.model)&&live.model->part_count==39&&live.enemy202->entry.initialize.model.occurrence==0);
 uint8_t *p=actor->view.bytes;size_t fields_size;const uint8_t *fields=gh_game_cockpit_fields(cockpit,&fields_size);
 fprintf(stderr,"R302 fields hud%u flags615%u 622%u elite%u radar%u hide%u hp%X scale%X state%X sample%X speed%X AI%u/%u/%u/%u/%u/%u\n",fields[0x21e8],p[0x615],p[0x622],p[0x17c1],p[0x531],p[0x1868],word(p+0x548),word(p+0x110),word(p+0x2f4),word(p+0x430),word(p+0x76c),p[0x17b8],p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd]);
 C(fields&&fields_size>0x21e8&&fields[0x21e8]==0&&p[0x615]==1&&p[0x622]==1&&p[0x17c1]==1&&p[0x531]==6&&!p[0x1868]&&
   word(p+0x548)==2000u*0x10001u&&word(p+0x110)==0x3f8ccccd&&word(p+0x114)==0x3f8ccccd&&word(p+0x118)==0x3f8ccccd&&
   word(p+0x2f4)==0x01000100&&word(p+0x430)==0x3f800000&&word(p+0x76c)==0x405fffff&&word(p+0x560)==0xffff&&
   !memcmp(p+0x17b8,(const uint8_t[]){2,3,0,1,0,2},6)&&r302_bank_refs(effects,0x72)==1&&r302_bank_refs(effects,0xaa)==1);
 C(live.enemy202->motion.motion_offset==word(em+0x1418)&&live.enemy202->motion.sequence_offset==word(em+0x141c)&&
   live.enemy202->solids.sphere&&live.enemy202->solids.sphere->radius_bits==0x3f000000);
 C(live.enemy202->tail.springs_ready&&live.enemy202->tail.spring_profile.count==6&&
   live.enemy202->tail.spring_profile.original_scratch==0x61b030&&word(p+0x17e0)==6&&word(p+0x1818)==6&&
   word(p+0x181c)==0x3ba3d70a&&word(p+0x1820)==0x3f000000&&word(p+0x1830)==0x3f000000&&
   !memcmp(deferred,room.active+12+24,48)&&(word(p+0x16d0)&0x20000000u));
 gh_title_player_view copied=actor->view;C(gh_game_cockpit_register_boss_00206fc0(cockpit,&work,&copied)==GH_ID_BUSY&&
   !gh_game_cockpit_register_boss_00206fc0(cockpit,&work,&actor->view)&&gh_game_cockpit_register_r104_boss(cockpit,&work,&actor->view)==GH_ID_ARGUMENT);
 for(unsigned i=0;i<3;i++){
  gh_bundle_entry member;gh_object_view pinned;const uint32_t directory[]={0x24dc,0x24e0,0x24e4},kinds[]={0x253,0x103,0x369};
  C(!gh_enemy_resource_directory_entry(&live.enemy202->entry.resource,directory[i],"DAT",&member)&&
    gh_game_objects_find(global,kinds[i],&pinned)==GH_OBJECT_MISSING&&
    !gh_game_objects_find(objects,kinds[i],&pinned)&&pinned.bytes==member.bytes&&pinned.file_extent_known&&pinned.file_extent==member.size);
 }
 gh_game_mt expected=initial;uint32_t drawn[4];for(unsigned i=0;i<4;i++)C(!gh_game_mt_next_0030f348(&expected,drawn+i));
 C(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(drawn,live.enemy202->timers.words,3*sizeof(*drawn))&&live.enemy202->final.final_random==drawn[3]);
 const gh_game_mt stable=init->random;memcpy(copy,p,actor->view.size);const size_t complete_used=gh_heap_used(heap);
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==1&&fields[0x21e8]==0&&
   r302_bank_refs(effects,0x72)==1&&r302_bank_refs(effects,0xaa)==1&&gh_heap_used(heap)==complete_used&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 gh_enemy_request changed=request;changed.flags=1;gh_game_title_player *refused=NULL;
 C(gh_enemy_actor_enter_002905d0(live.enemy202,&b,&changed,0,0,&refused)==GH_ACTOR_MOTION_BUSY&&!refused&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 live.enemy202->entry.resource.source.generation++;C(!gh_enemy_entry_model_has_registered_resource(live.model));
 live.enemy202->entry.resource.source.generation--;C(gh_enemy_entry_model_has_registered_resource(live.model));
 /* Original203038 fixed1900 plus203580 full equipped/Heat bonus.
  * Uneven rank4/rank6 Heat products distinguish original CVT rounding. */
 static const uint16_t normal[]={2206,2290,2344,2427,2494,2565,2662,2764};
 uint8_t original_save[GH_CORE_SAVE_BYTES];memcpy(original_save,saved,sizeof(saved));saved[0x156]=6;memset(saved+0xa8,1,6);
 const uint32_t old_heat=word(init->heat+4);put(init->heat+4,0x42f00000);
 for(unsigned rank=1;rank<=8;rank++)for(unsigned difficulty=0;difficulty<3;difficulty++){
  p[0x186b]=(uint8_t)rank;saved[0x1f]=(uint8_t)difficulty;gh_enemy_hp hp={0};
  C(gh_enemy_hp_initialize_00202b88(&hp,&live.enemy202->tail,b.numeric_policy)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.stage==1);
  const unsigned value=difficulty==0?(unsigned)(((uint64_t)normal[rank-1]*13421773u)>>24):normal[rank-1]+(difficulty==2?20u:0u);
  C(hp.hp==value&&word(p+0x548)==value*0x10001u&&!memcmp(&stable,&init->random,sizeof(stable)));
 }
 static const uint32_t speeds[]={0x40200000,0x40400000,0x405fffff,0x40800000,0x4097ffff,0x40a7ffff,0x40b7ffff,0x40c80000};
 for(unsigned rank=1;rank<=8;rank++){
  p[0x186b]=(uint8_t)rank;gh_enemy_behavior behavior={0};
  C(gh_enemy_behavior_initialize_002064fc(&behavior,&live.enemy202->timers)==GH_ACTOR_MOTION_UNSUPPORTED&&
    behavior.stage==2&&word(p+0x76c)==speeds[rank-1]&&!memcmp(&stable,&init->random,sizeof(stable)));
 }
 p[0x186b]=0;saved[0x1f]=1;gh_enemy_hp rank0={0};
 C(gh_enemy_hp_initialize_00202b88(&rank0,&live.enemy202->tail,b.numeric_policy)==GH_ACTOR_MODEL_UNSUPPORTED&&rank0.hp==2206);
 memcpy(saved,original_save,sizeof(saved));put(init->heat+4,old_heat);memcpy(p,copy,actor->view.size);free(copy);
 /* A real Move uses the entry clip, then the six-sphere cloth solver.
  * Pause before 2714E8 and resume the same Move without reissuing the clip. */
 gh_game_title_player player={0};int present;
 C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
 const uint32_t origin[]={1096810572,0,1101529163};
 memcpy(player.view.alias_f0,origin,12);memcpy(player.view.bytes+0x630,origin,12);
 put(player.view.bytes+0x548,0x00330064);put(player.view.bytes+0x574,2);put(player.view.bytes+0x15f4,32);
 gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};gh_bundle_entry pfd;
 C(!gh_bundle_find(&room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&
   !gh_scene_at_initialize_units_002c0f90(&at,&room_bundle,heap,0x302,1));
 gh_game_pl_camera pl={0};gh_game_camera *prior=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&pl,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl.identity;
 memcpy(pl.fields+0x200,actor->view.alias_f0,12);memcpy(pl.fields+0x210,origin,12);
 gh_object_opacity_environment opacity={init,&pl,&player.view,1};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_bytes)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&
   !gh_cloth_runtime_from_elf(&globals,elf,elf_bytes)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
   !gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,
  .actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 gh_enemy202_move move={0};
 for(unsigned bad=0;bad<4;bad++){
  const gh_enemy_request original=live.enemy202->entry.request;
  if(!bad)live.enemy202->entry.request.appearance=1;
  if(bad==1)live.enemy202->entry.request.flags=0;
  if(bad==2)live.enemy202->entry.resource.source.generation++;
  if(bad==3)put(p+0x564,0x250);
  const uint64_t unchanged=hash(p,actor->view.size);gh_enemy202_move denied={0};
  C(gh_enemy202_move_00208be0(&denied,live.enemy202,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    denied.frontier==0x208be0&&!denied.original_returned&&unchanged==hash(p,actor->view.size));
  if(bad==2)live.enemy202->entry.resource.source.generation--;
  put(p+0x564,0x252);live.enemy202->entry.request=original;
 }
 C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&
   !gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_room_state(&move,&room));
 gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
 if(move.frontier!=0x2714e8)fprintf(stderr,"EM52 Move %d pc%X stage%u\n",moved,move.frontier,move.stage);
 C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned);
 const gh_actor_motion *motion=&live.enemy202->motion.motion;
 C(motion->motion.offset==word(em+0x24ec)&&motion->sequence_offset==word(em+0x24f0));
 const uint32_t sample=word(p+0x430),timer=word(p+0x16e4);
 C(!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
 moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
 if(moved)fprintf(stderr,"EM52 Resume %d pc%X stage%u\n",moved,move.frontier,move.stage);
 C(!moved&&move.original_returned&&word(p+0x430)==sample&&word(p+0x16e4)==timer);
 const uint64_t returned=hash(p,actor->view.size);
 C(!gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes)&&returned==hash(p,actor->view.size));
 /* Real EMS row0 / registered EM52 MD0. This checks the C1 admission
  * seam, not a synthetic successful player-grab callback. Restore every
  * staged selector before the existing full Move/attack fixture resumes. */
 if (!attack15_case) {
   const uint32_t old_state = word(p + 0x2f4);
   const gh_game_mt old_random = init->random;
   const uint64_t before = hash(p, actor->view.size);
   const gh_actor_motion_bindings binding = motion->b;
   const uint32_t pairs[2][3] = {{0x320ec0, 0x322e00, 0x322ec0}, {0x32fcc0, 0x331a80, 0x331b00}};
   for (unsigned far = 0; far < 2; far++) {
     const unsigned row = far ? 0x1494 : 0x1460;
     C(word(em + row) == pairs[far][0] && word(em + row + 4) == pairs[far][1] &&
       word(em + row + 8) == pairs[far][2]);
     put(p + 0x2f4, 0x4b00u + (far << 24));
     for (unsigned high = 0; high < 2; high++) {
       const size_t mot = word(em + row), seq = word(em + row + 4 + 4 * high);
       C(gh_actor_motion_parameters_supported(&binding, mot, seq, 0, 10, 0));
       C(!gh_actor_motion_parameters_supported(&binding, mot, seq, 0, 5, 0));
       C(!gh_actor_motion_parameters_supported(&binding, mot, seq, 1, 10, 0));
       C(!gh_actor_motion_parameters_supported(&binding, mot, seq, 0, 10, 2));
       C(!gh_actor_motion_parameters_supported(&binding, mot, word(em + (far ? 0x1464 : 0x1498)), 0, 10,
                                               0));
       gh_actor_motion_bindings wrong = binding;
       wrong.resource_bytes--;
       C(!gh_actor_motion_parameters_supported(&wrong, mot, seq, 0, 10, 0));
       live.enemy202->entry.resource.source.generation++;
       C(!gh_actor_motion_parameters_supported(&binding, mot, seq, 0, 10, 0));
       live.enemy202->entry.resource.source.generation--;
     }
   }
   put(p + 0x2f4, old_state);
   C(before == hash(p, actor->view.size) && !memcmp(&old_random, &init->random, sizeof(old_random)));
 }

#ifdef GH_TEST_R302_DEATH
 (void)attack15_case;(void)r302_player_take;verify_r302_death(
#if defined(GH_TEST_R302_DEATH_PCM)||defined(GH_TEST_R302_DEATH_FX)
 disc,&actors,heap,
#endif
 live.enemy202,&player.view,elf,elf_bytes,&room,&opacity,&cloth,&pivot,effects,esp,emit);
 #else
 /* Start from the real first Move above. Only the original chooser's
  * published 1500 decision is staged; every attack C1 is opened/stepped
  * through 208BE0, with the actual player, room/nav and cloth owners. */
#ifdef GH_TEST_R302_WALK05
 check_r302_walk05(&live,&b,&player,&room,&opacity,&cloth,&pivot,&nav,&at,&room_bundle,elf,elf_bytes);
 (void)attack15_case;
#else
 unsigned attack15_cases=0;
 const uint16_t heat_before=(uint16_t)(saved[0x1c]|saved[0x1d]<<8);
 for(unsigned high=0;high<2;high++)for(unsigned activation=0;activation<2;activation++)for(unsigned variant=0;variant<4;variant++){
  if(attack15_case!=high*8+activation*4+variant)continue;
  uint32_t seed=0,draw=0,extra=0;gh_game_mt expected;
  do {gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&3u)!=variant);
  if(activation)C(!gh_game_mt_next_0030f348(&expected,&extra));
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  saved[0x1c]=high?255:0;saved[0x1d]=high?127:0;put(player.view.bytes+0x15f4,activation?0x1000:32);
  put(p+0x2f4,0x1500);put(p+0x6ec,0);p[0x1864]=0;
  gh_enemy202_move attack={0};
  C(!gh_enemy202_move_bind_navigation(&attack,&nav)&&!gh_enemy202_move_bind_scene_jump(&attack,&at,&room_bundle)&&
    !gh_enemy202_move_bind_opacity(&attack,&opacity)&&!gh_enemy202_move_bind_room_state(&attack,&room)&&
    !gh_enemy204_move_bind_springs(&attack,&cloth,&pivot));
  const unsigned row=activation?(extra&1u?0x257c:0x2584):(const unsigned[]){0x2534,0x2540,0x2570,0x2564}[variant];
  moved=gh_enemy202_move_00208be0(&attack,live.enemy202,&player.view,elf,elf_bytes);
  fprintf(stderr,"A15 h%u a%u v%u status%d pc%X stage%u/%u row%X sample%08X flags%X phase%u mt%u\n",high,activation,variant,moved,attack.frontier,attack.stage,attack.substate67_stage,attack.reaction_resource_offset,word(p+0x430),(unsigned)(p[0x3ac]|p[0x3ad]<<8),p[0x2f6],init->random.index);
  C(motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.start_frame_bits==0&&
    motion->original_call.blend_frames==10&&motion->original_call.flags==0&&
    motion->motion.offset==word(em+row)&&motion->sequence_offset==word(em+row+(high&&!activation?8:4)));
  C(word(p+0x1874)==(activation?5:20)&&word(p+0x1888)==(activation?5:20)&&
    word(p+0x1870)==(activation?3:0)&&word(p+0x1884)==(activation?3:0)&&
    word(p+0x1878)==0x37&&word(p+0x188c)==(activation?0x37:0x3e));
  if(variant<2){
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&attack.frontier==0x306528&&attack.substate67_stage==168&&
     !p[0x2f6]&&word(p+0x5f0)==(high?50:37)&&!memcmp(&expected,&init->random,sizeof(expected)));
   const gh_game_mt mt=init->random;const uint64_t unchanged=hash(p,actor->view.size);
   C(gh_enemy202_move_00208be0(&attack,live.enemy202,&player.view,elf,elf_bytes)==moved&&
     attack.frontier==0x306528&&unchanged==hash(p,actor->view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
#ifdef GH_TEST_R302_ATTACK_FX
   r302_attack_fx_resume(&attack,live.enemy202,&player.view,&b,&opacity,effects,esp,emit,elf,elf_bytes);
#ifdef GH_TEST_R302_RETAKE
   if(r302_retake_enabled){r302_retake_probe(disc,live.enemy202,&player.view,&b,&nav,&at,&room_bundle,&opacity,&room,&cloth,&pivot,elf,elf_bytes);attack15_cases++;goto r302_retake_done;}
#endif
#endif
  }else {
   C(!moved&&attack.original_returned&&p[0x2f6]==1&&word(p+0x5f0)==(high?49:36));
   uint32_t cloth_draw;C(!gh_game_mt_next_0030f348(&expected,&cloth_draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(variant==3&&!activation&&!high)r302_player_take(owner,&live,&b,&room_bundle,elf,elf_bytes,&attack);
  if(variant>=2
#ifdef GH_TEST_R302_ATTACK_FX
   ||1
#endif
  ){
   for(unsigned bad=0;bad<2;bad++){
    const uint32_t mode=word(p+0x2f4);const gh_game_mt no_draw=init->random;
    if(bad)p[0x2f7]=1;else p[0x2f6]=2;gh_enemy202_move denied={0};
    C(gh_enemy202_move_00208be0(&denied,live.enemy202,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x21a538&&!memcmp(&no_draw,&init->random,sizeof(no_draw)));put(p+0x2f4,mode);
   }
   for(unsigned frame=1;frame<120;frame++){
    attack=(gh_enemy202_move){0};
    C(!gh_enemy202_move_bind_navigation(&attack,&nav)&&!gh_enemy202_move_bind_scene_jump(&attack,&at,&room_bundle)&&
      !gh_enemy202_move_bind_opacity(&attack,&opacity)&&!gh_enemy202_move_bind_room_state(&attack,&room)&&
      !gh_enemy204_move_bind_springs(&attack,&cloth,&pivot));
    moved=gh_enemy202_move_00208be0(&attack,live.enemy202,&player.view,elf,elf_bytes);
    if(moved||p[0x2f5]!=0x15){fprintf(stderr,"A15 continuation h%u a%u v%u frame%u status%d pc%X state%X stage%u sample%08X flags%X\n",high,activation,variant,frame,moved,attack.frontier,word(p+0x2f4),attack.substate67_stage,word(p+0x430),(unsigned)(p[0x3ac]|p[0x3ad]<<8));break;}
   }
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&attack.frontier==0x2cb418);
#ifdef GH_TEST_R302_ATTACK_VOICE
   if(variant>=2)em52_voice_resume(disc,&attack,live.enemy202,&player.view,elf,elf_bytes,&actors,heap);
#endif
  }
  attack15_cases++;
 }
#ifdef GH_TEST_R302_RETAKE
r302_retake_done:
#endif
 saved[0x1c]=(uint8_t)heat_before;saved[0x1d]=(uint8_t)(heat_before>>8);put(player.view.bytes+0x15f4,32);
 C(attack15_cases==1);
#endif
 #endif
 init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!r302_bank_refs(effects,0x72)&&!r302_bank_refs(effects,0xaa)&&
   !effects->emd_tables[0x72].bytes&&!effects->emd_tables[0xaa].bytes&&!init->enemy_top&&!init->enemy_last&&
   gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&
   !gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(id);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(rh==hash(rd,rn)&&eh==hash(em,en));free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(aux);free(core);free(language_data);
 puts("PASS R302 full3row EMS/real EM52 Init,72/AA collision retry,39parts/HP2000/motion1418/scale1.1/AI/sixspring/singleBossHUD/4MT,24HP+rank0/8speedranks,three pinnedDATs,deferredrows/sourceimmutable/nativecleanup");
}
/* Each case reaches a genuine suspended original call. It owns its full
 * Init/Move/cleanup lifetime; never rebind a later case over pending audio. */
static void check_r302_em52(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 for(unsigned which=0;which<16;which++)check_r302_em52_case(disc,elf,elf_bytes,which);
}
