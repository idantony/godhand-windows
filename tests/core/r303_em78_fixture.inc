/* Original R303 whole EMS: row0 EM78 boss; row1 remains deferred EM78/20F. */
/* Component fixture uses original missing-local-bank and queued-core branches.
 * The production voice engine receives each genuine sequence request. */
#include "game_actor_sequence.h"
#include "game_effects_frame.h"
#include "game_effects_trans.h"
static uint32_t r303_fx_clock(void *context){uint32_t *clock=context;return ++*clock;}
static gh_effect_status r303_fx_packet(void *context,const gh_effect_trans_packet *packet)
{unsigned *count=context;C(packet);if(packet->kind==GH_EFFECT_PASS_SPRITE){C(packet->quad_count||packet->triangle_vertices);++*count;}return GH_EFFECT_OK;}

typedef struct {gh_enemy_se_banks *banks;gh_se_voice_engine *voices;gh_boot_work *work;unsigned local,core;
 gh_audio_registry *registry;gh_game_mt *random,expected;uint32_t local_handle;uint8_t local_owner;int actual_local;} r303_partner_audio;
static gh_voice_status r303_partner_random(void *context,uint32_t *out,uint32_t *pc)
{r303_partner_audio *a=context;*pc=0;return gh_game_mt_next_0030f348(a->random,out)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}

static gh_voice_status r303_partner_probe(void *context,const float position[4],int seh,gh_se_attached_environment *env,uint32_t *pc)
{
 r303_partner_audio *a=context;(void)position;(void)seh;
 *env=(gh_se_attached_environment){.system_flags_5e4=word((const uint8_t*)a->work+0x5e4),.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00};
 *pc=0;return GH_VOICE_OK;
}
static gh_actor_motion_status r303_partner_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 r303_partner_audio *a=context;C(request&&request->sequence_owner&&request->model==request->sequence_owner->b.model);
 *handle=0;*pc=0;
 if(request->bank==1){
  int32_t bank;C(!gh_enemy_se_resolve_002cb418(a->banks,0x20f,&bank));
  if(!a->actual_local){C(bank==-1);a->local++;return GH_ACTOR_MOTION_OK;}
  C(bank==7&&!a->local&&request->program==4);gh_actor_motion *motion=(gh_actor_motion*)request->model->motion_owner;
  gh_enemy_entry *e=(gh_enemy_entry*)request->model->enemy_entry;uint8_t *p=request->model->root.bytes;
  const gh_game_mt before=*a->random;
  for(unsigned bad=0;bad<6;bad++){
   const uint32_t blend=motion->original_call.blend_frames;const size_t row=motion->motion.offset;
   const uint8_t stamp=p[0x1651],mirror=p[0x17c3];
   if(!bad)e->resource.source.generation++;if(bad==1)motion->original_call.blend_frames=1;
   if(bad==2)motion->motion.offset++;if(bad==3)p[0x1651]=2;if(bad==4)p[0x17c3]^=1;
   gh_voice_status denied=bad==5?gh_se_voice_request_attached(a->voices,&a->local_owner,request,request->model,-1,bank,4,0,0,
    r303_partner_probe,a,r303_partner_random,a,handle):
    gh_se_voice_request_attached_sequence_resolved(a->voices,&a->local_owner,request,request->model,-1,bank,4,0,0,
     r303_partner_probe,a,r303_partner_random,a,handle,request,a->banks);
   C(denied==GH_VOICE_UNSUPPORTED&&!*handle&&!memcmp(&before,a->random,sizeof(before))&&
     !gh_se_voice_abort_attached_owner(a->voices,&a->local_owner)&&!gh_se_voice_active_nodes(a->voices));
   if(!bad)e->resource.source.generation--;motion->original_call.blend_frames=blend;motion->motion.offset=row;p[0x1651]=stamp;p[0x17c3]=mirror;
  }
  gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(a->voices,&a->local_owner,request,request->model,-1,bank,4,0,0,
   r303_partner_probe,a,r303_partner_random,a,handle,request,a->banks);
  if(status){*pc=gh_se_voice_frontier(a->voices);fprintf(stderr,"R303 local voice status%d pc%X\n",status,*pc);return GH_ACTOR_MOTION_UNSUPPORTED;}
  C(*handle);a->local_handle=*handle;a->local++;
  uint32_t draw;C(!gh_game_mt_next_0030f348(&a->expected,&draw)&&!memcmp(&a->expected,a->random,sizeof(a->expected)));
  gh_se_voice_info info={0};C(!gh_se_voice_query(a->voices,*handle,&info)&&info.pending&&info.bank==7&&(info.program==4||info.program==5));
  gh_sound_span descriptor,compressed;gh_adpcm_pcm decoded={0};size_t nonzero=0;
  C(info.sample_slot==(p[0x17c3]?4u:3u)&&!gh_audio_sample_at(a->registry,7,info.sample_slot,&descriptor,&compressed)&&descriptor.size==16&&
    !gh_audio_decode_ps_adpcm(compressed.data,compressed.size,&decoded)&&decoded.frames);
  for(size_t i=0;i<decoded.frames;i++)nonzero+=decoded.samples[i]!=0;
  C(nonzero);gh_audio_pcm_release(&decoded);
  return GH_ACTOR_MOTION_OK;
 }
 C(!request->bank);gh_voice_status status=gh_se_voice_request_attached_sequence(a->voices,a,request,request->model,-1,
  request->bank,request->program,request->argument7,(int32_t)request->argument8,r303_partner_probe,a,NULL,NULL,handle,request);
 if(status){*pc=gh_se_voice_frontier(a->voices);return GH_ACTOR_MOTION_UNSUPPORTED;}
 C(*handle);gh_se_voice_info info={0};
 C(!gh_se_voice_query(a->voices,*handle,&info)&&info.pending&&info.attached_model==request->model&&
   info.bank==request->bank&&info.program==request->program);
 a->core++;return GH_ACTOR_MOTION_OK;
}

static gh_id_error r303_hud_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 gh_enemy_ems_live live={0};
 if(gh_enemy_ems_live_at(context,handle,&live)||!live.enemy202){*frontier=0x143d20;return GH_ID_NOT_FOUND;}
 *view=live.enemy202->entry.object.view;return GH_ID_OK;
}
static unsigned r303_bank_refs(const gh_game_effects *effects,int bank)
{for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==bank)return effects->resources[i].references;return 0;}
static void check_r303_em78_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned live_case)
{
 size_t rn,en,xn,cn,ln;uint8_t *rd=load(disc,"st3/r303.dat",&rn),*em=load(disc,"em/em78.dat",&en),
  *aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn),*language_data=load(disc,"etc/core_usa.bin",&ln);
 const uint64_t rh=hash(rd,rn),eh=hash(em,en);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&word(ems.bytes+4)==2);
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=0x303,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0,state=0;gh_core_save_view save={saved,sizeof(saved)};float rate=1;
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 if(live_case)put(init->heat+4,1119538378u); /* Both real traces: currentHeat. */
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded;
 C(!gh_game_prepare_002a5d40(&prepare,save,0x303,&state)&&!gh_room_state_select_002bebc8(&prepare,0x303,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x278,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x278,em,en)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x220,aux,xn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,xn));
 gh_object_sound_load sounds={0};C(!gh_game_object_sounds_001feaa0(&sounds,objects,0x278,0x278,0,&work,NULL,NULL,&pc)&&
   sounds.count==2&&sounds.requests[0]==0x278&&sounds.requests[1]==0x20f);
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
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save)&&
   !gh_game_cockpit_room_reset_00140de0(cockpit,save,&work,init->heat)&&!gh_game_cockpit_bind_frame_elf(cockpit,elf,elf_bytes));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_enemy_request request;int spawn;int16_t saved_hp;
 C(!gh_enemy_request_from_room_00294ca0(&room,0,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&gh_enemy278_is_r303_entry(&request,0x303));
 /* Init admission must not reuse EM0B Move qualification/pair98. */
 C(gh_enemy_is_cem00_placement(&request,0x303)&&!gh_enemy_stage3_is_cem00_entry(&request,0x303));
 const gh_game_mt initial=init->random;const size_t before=gh_heap_used(heap);
 for(unsigned bad=0;bad<8;bad++){
  gh_enemy_request changed=request;if(!bad)changed.entry_number=1;if(bad==1)changed.appearance=1;if(bad==2)changed.flags=1;
  if(bad==3)changed.dependency_flags=1;if(bad==4)changed.dependency_kind=0x20f;if(bad==5)changed.object_kind=0x279;
  if(bad==6)work.room=0x304;if(bad==7)changed.flags=0x80000000u;
  C(!gh_enemy278_is_r303_entry(&changed,work.room));gh_enemy_entry denied={0};int ready=1;
  C(gh_enemy_entry_002905d0(&denied,&b.entry,&changed,0,0,&ready)==GH_ACTOR_MODEL_UNSUPPORTED&&!ready&&!denied.published&&
    !denied.object.allocation.pointer&&!serial&&gh_heap_used(heap)==before&&!memcmp(&initial,&init->random,sizeof(initial)));
  work.room=0x303;
 }
 gh_object_view resource;gh_bundle_entry banks[2];C(!gh_game_objects_find(objects,0x278,&resource)&&
   !gh_enemy_resource_directory_entry(&resource,0x1fac,"EFF",banks)&&!gh_enemy_resource_directory_entry(&resource,0x3bf8,"EFF",banks+1));
 const gh_effect_view d0={banks[0].bytes,banks[0].size},n9e={banks[1].bytes,banks[1].size};
 C(d0.size==42816&&n9e.size==11904&&!gh_game_effects_register_278_00305758(effects,1,d0));
 gh_enemy_ems_bindings eb={.actor=b};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&owner&&!prefix.spawn_cursor&&serial==1);
 gh_game_title_player *pending;C(!gh_enemy_manager_get_00290868(init,0,&pending)&&pending&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 const size_t paused=gh_heap_used(heap);uint8_t *copy=malloc(pending->view.size);C(copy);memcpy(copy,pending->view.bytes,pending->view.size);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&serial==1&&
   gh_heap_used(heap)==paused&&r303_bank_refs(effects,0xd0)==1&&!memcmp(copy,pending->view.bytes,pending->view.size)&&!memcmp(&initial,&init->random,sizeof(initial)));
 C(!gh_game_effects_release_278_00305778(effects,1,d0)&&!r303_bank_refs(effects,0x9e));
 /* The original reads the live system flag again at HUD registration.
  * Sound registration was already completed before this suspended bank call. */
 put((uint8_t*)&work+0x5e4,word((uint8_t*)&work+0x5e4)&~0x20000000u);
 gh_scene_placement_status entered=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(entered)fprintf(stderr,"R303 EM78 status%d pc%X detail%X cursor%u serial%u\n",entered,pc,detail,prefix.spawn_cursor,serial);
 C(!entered&&prefix.spawn_cursor==2&&prefix.stage==9&&serial==1);
 gh_game_title_player *actor;uint32_t handle;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor);int got_handle=gh_enemy_ems_handle_for_actor(owner,actor,&handle);int got_live=got_handle?9:gh_enemy_ems_live_at(owner,handle,&live);
 fprintf(stderr,"R303 complete actorSame%d handleStatus%d handle%u liveStatus%d stage%u row%u cert%d parts%u occurrence%u\n",actor==pending,got_handle,handle,got_live,live.enemy202?live.enemy202->stage:0,live.physical_row,live.model?gh_enemy_entry_model_has_registered_resource(live.model):0,live.model?live.model->part_count:0,live.enemy202?live.enemy202->entry.initialize.model.occurrence:99);
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor==pending&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.enemy202->stage==13&&live.physical_row==0&&
   gh_enemy_entry_model_has_registered_resource(live.model)&&live.model->part_count==30&&live.enemy202->entry.initialize.model.occurrence==0);
 uint8_t *p=actor->view.bytes;size_t fields_size;const uint8_t *fields=gh_game_cockpit_fields(cockpit,&fields_size);
 C(fields&&fields_size>0x21e8&&fields[0x21e8]==1&&p[0x616]==1&&p[0x622]==1&&p[0x17c1]==1&&p[0x531]==6&&!p[0x1868]&&
   word(p+0x548)==(live_case?1356u:1300u)*0x10001u&&word(p+0x110)==0x3f99999a&&word(p+0x114)==0x3f99999a&&word(p+0x118)==0x3f99999a&&
   word(p+0x2f4)==0x100&&word(p+0x430)==0x3f800000&&word(p+0x76c)==0x40333333&&word(p+0x560)==0xffff&&
   !memcmp(p+0x17b8,(const uint8_t[]){2,3,0,1,0,1},6)&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 C(live.enemy202->motion.motion_offset==word(em+0x1fb0)&&live.enemy202->motion.sequence_offset==word(em+0x1fb4)&&
   live.enemy202->solids.sphere&&live.enemy202->solids.sphere->radius_bits==0x3f333333);
 gh_game_mt expected=initial;uint32_t drawn[4];for(unsigned i=0;i<4;i++)C(!gh_game_mt_next_0030f348(&expected,drawn+i));
 C(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(drawn,live.enemy202->timers.words,3*sizeof(*drawn))&&live.enemy202->final.final_random==drawn[3]);
 const gh_game_mt stable=init->random;memcpy(copy,p,actor->view.size);const size_t complete_used=gh_heap_used(heap);
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==1&&fields[0x21e8]==1&&
   r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1&&gh_heap_used(heap)==complete_used&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 gh_enemy_request changed=request;changed.flags=1;gh_game_title_player *refused=NULL;
 C(gh_enemy_actor_enter_002905d0(live.enemy202,&b,&changed,0,0,&refused)==GH_ACTOR_MOTION_BUSY&&!refused&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 live.enemy202->entry.resource.source.generation++;C(!gh_enemy_entry_model_has_registered_resource(live.model));
 live.enemy202->entry.resource.source.generation--;C(gh_enemy_entry_model_has_registered_resource(live.model));
 /* Numeric expectations from203454 fixed1250 and2035A0 signedhalf bonus.
  * Uneven rank4/rank6 sums distinguish integer /2 and float rounding. */
 static const uint16_t normal[]={1403,1445,1472,1513,1547,1582,1631,1682};
 uint8_t original_save[GH_CORE_SAVE_BYTES];memcpy(original_save,saved,sizeof(saved));saved[0x156]=6;memset(saved+0xa8,1,6);
 const uint32_t old_heat=word(init->heat+4);put(init->heat+4,0x42f00000);
 for(unsigned rank=1;rank<=8;rank++)for(unsigned difficulty=0;difficulty<3;difficulty++){
  p[0x186b]=(uint8_t)rank;saved[0x1f]=(uint8_t)difficulty;gh_enemy_hp hp={0};
  C(gh_enemy_hp_initialize_00202b88(&hp,&live.enemy202->tail,b.numeric_policy)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.stage==1);
  const unsigned value=difficulty==0?(unsigned)(((uint64_t)normal[rank-1]*13421773u)>>24):normal[rank-1]+(difficulty==2?20u:0u);
  C(hp.hp==value&&word(p+0x548)==value*0x10001u&&!memcmp(&stable,&init->random,sizeof(stable)));
 }
 memcpy(saved,original_save,sizeof(saved));put(init->heat+4,old_heat);memcpy(p,copy,actor->view.size);free(copy);
 if(live_case){
  /* Enemy Move runs after PL00: actual stopped-frame positions, plus
   * the preceding QA snapshot for original630/target prediction. */
  static const uint32_t poses[2][4]={{1119158281u,1077936128u,3251109817u,3225647636u},
   {1119092746u,1077936128u,3256507398u,3225428023u}};
  static const uint32_t previous[2][3]={{1119158272u,1077936128u,3251109888u},
   {1119092736u,1077936128u,3256507433u}};
  static const uint32_t distances[]={1139585478u,1116025238u};const uint32_t *xyz=poses[(live_case-1)%2];
  const uint32_t actual_boss[3]={1119086182u,1077936128u,3258646528u};
  memcpy(actor->view.alias_f0,actual_boss,12);memcpy(p+0x630,actual_boss,12);put(p+0x104,3171875381u);
  gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
  put(player.view.bytes+0x548,0x00330064);put(player.view.bytes+0x574,2);put(player.view.bytes+0x104,xyz[3]);
  put(player.view.bytes+0x15f4,32);memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,previous[(live_case-1)%2],12);
  gh_bundle_entry pfd;gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};
  C(!gh_bundle_find(&room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&
    !gh_scene_at_initialize_units_002c0f90(&at,&room_bundle,heap,0x303,1));
  gh_game_pl_camera pl_camera={0};gh_game_camera *prior=init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&pl_camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl_camera.identity;
  memcpy(pl_camera.fields+0x200,actor->view.alias_f0,12);memcpy(pl_camera.fields+0x210,xyz,12);
  gh_object_opacity_environment opacity={init,&pl_camera,&player.view,1};
  if(live_case<=2){
  const gh_game_mt mt=init->random;
  /* New species admission checks the owner before headings/timers or C1. */
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy_entry *entry=&live.enemy202->entry;gh_actor_motion *m=&live.enemy202->motion.motion;gh_actor_model *identity=live.model->native_identity;
   const uint8_t *data=m->b.resource;const uint32_t flags=entry->request.flags,spawn_flags=word(p+0x1644),dependency=word(p+0x564);
   const uint8_t appearance=p[0x1650],mirror=p[0x17c3];
   if(!bad)entry->request.flags=1;if(bad==1)put(p+0x1644,1);if(bad==2)live.model->native_identity=NULL;
   if(bad==3)entry->resource.source.generation++;if(bad==4)m->b.resource=data+16;if(bad==5)p[0x17c3]=2;
   if(bad==6)p[0x1650]=1;if(bad==7)put(p+0x564,0x279);
   const uint64_t unchanged=hash(p,actor->view.size);gh_enemy202_move denied={0};
   C(gh_enemy202_move_00208be0(&denied,live.enemy202,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x208be0&&
     !denied.original_returned&&unchanged==hash(p,actor->view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
   entry->request.flags=flags;put(p+0x1644,spawn_flags);live.model->native_identity=identity;
   if(bad==3)entry->resource.source.generation--;m->b.resource=data;p[0x17c3]=mirror;p[0x1650]=appearance;put(p+0x564,dependency);
  }
  gh_enemy202_move move={0};
  C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  /* Original271410 skips278 entirely. A nonzero unowned1860 must stop
   * at2714E8, and restoring it resumes the same frame without replaying C1. */
  put(p+0x1860,1);gh_actor_motion_status paused_move=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
  if(paused_move!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2714e8)fprintf(stderr,"R303 Move case%u pause status%d pc%X stage%u sub%u\n",live_case,paused_move,move.frontier,move.stage,move.substate67_stage);
  C(paused_move==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned&&word(p+0x618)==distances[live_case-1]);
  const uint32_t sample=word(p+0x430),timer=word(p+0x16e4);const size_t move_used=gh_heap_used(heap);
  put(p+0x1860,0);gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
  if(moved)fprintf(stderr,"R303 Move case%u resume status%d pc%X stage%u sub%u\n",live_case,moved,move.frontier,move.stage,move.substate67_stage);
  C(!moved&&move.original_returned&&p[0x2f6]==1&&word(p+0x430)==sample&&word(p+0x16e4)==timer&&
    gh_heap_used(heap)==move_used&&word(p+0x548)==1356u*0x10001u&&!memcmp(&mt,&init->random,sizeof(mt)));
  const uint64_t returned=hash(p,actor->view.size);C(!gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes)&&hash(p,actor->view.size)==returned);
  for(unsigned frame=1;frame<=2;frame++){
   move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
   if(moved)fprintf(stderr,"R303 Move case%u frame%u status%d pc%X stage%u sub%u\n",live_case,frame,moved,move.frontier,move.stage,move.substate67_stage);
   C(!moved&&move.original_returned&&word(p+0x430)==(frame==1?0x40000000u:0x40400000u)&&word(p+0x5f0)==29u-frame&&
     word(p+0x548)==1356u*0x10001u&&!memcmp(&mt,&init->random,sizeof(mt)));
  }
  } /* Also test the real first HUD call with Boss Move frozen. */
  gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
  C(!gh_game_cockpit_load_middle_boss_0013f330(cockpit,id,&dvd,heap));
  const gh_cockpit_gameplay_bindings hud={.init=init,.player=&player.view,.pools=&pools,.camera=&pl_camera,
   .resolve_handle=r303_hud_resolve,.context=owner,.player_known=1,.room=&room};
  C(!gh_game_cockpit_bind_gameplay(cockpit,&hud));
  const gh_cockpit_frame_callbacks callbacks={.save=save,.scenario_mode14=&scenario};
  const uint32_t real_dependency=word(p+0x564);put(p+0x564,0x279);
  C(gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)==GH_ID_UNSUPPORTED&&
    gh_game_cockpit_frontier(cockpit)==0x13ffd0&&!word(fields+0x1f38));put(p+0x564,real_dependency);
  gh_id_error hud_status=gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks);
  if(hud_status)fprintf(stderr,"R303 HUD case%u status%d pc%X\n",live_case,hud_status,gh_game_cockpit_frontier(cockpit));
  C(!hud_status&&fields[0x21e8]==1&&word(fields+0x1f38)==0x40000000u&&
    word(fields+0x219c)==0x3f65a1cbu&&word(fields+0x21a4)==0x3f6ef9dbu);
  gh_id_base *bar=NULL;gh_id_entry *fill=NULL;int fallback;
  C(!gh_game_cockpit_base(cockpit,0x1f50,&bar)&&!gh_id_base_get_work_002aa410(runtime,bar,1,&fill,&fallback)&&!fallback&&fill->scale_x==1.0f);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&fields[0x21e8]==1);
  gh_id_entry *name=NULL;gh_id_texture expected_name={0};
  gh_id_base *root=NULL;C(!gh_game_cockpit_base(cockpit,0x1e90,&root)&&
   !gh_id_base_get_work_002aa410(runtime,root,1,&name,&fallback)&&!fallback&&
   !gh_id_texture_open(id,0xd,12,&expected_name)&&name->texture.bytes==expected_name.source.bytes&&name->texture.size==expected_name.source.size);
  put(p+0x548,(1355u<<16)|1356u);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&fill->scale_x==(float)1355/(float)1356&&
    fields[0x218c]==29&&fields[0x21e8]==1);
  /* The existing original clear-all path removes the borrowed bar in-place. */
  const uint32_t flags5e4=word((uint8_t*)&work+0x5e4);put((uint8_t*)&work+0x5e4,flags5e4|0x20000000u);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&!fields[0x21e8]);
  put((uint8_t*)&work+0x5e4,flags5e4);put(p+0x548,1356u*0x10001u);
  C(!gh_game_cockpit_abort_middle_boss(cockpit));
  init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 }
 /* R303 event-before-Move and State5 both use the original cEm00 mark;
  * no R200 synthetic release-all flag is required for the registered EM78. */
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_audio_registry *registry=NULL;gh_se_mix mix;gh_se_voice_engine *voices=NULL;max_align_t silent_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output*)&silent_output,&mix,&voices));
 const gh_game_mt retire_mt=init->random;const uint32_t old_handle=handle;const uint8_t hud_before=fields[0x21e8];
 const uint32_t expected_hp=(word(p+0x548)&0xffffu)-7u;put(p+0x548,(expected_hp<<16)|(word(p+0x548)&0xffffu));
 for(unsigned bad=0;bad<6;bad++){
  gh_enemy_request saved_request=live.enemy202->entry.request;const uint32_t old_vt=word(p+0x214);const uint16_t old_room=work.room;
  if(!bad)live.enemy202->entry.request.dependency_kind=0x20f;
  if(bad==1)live.enemy202->entry.request.flags=1;
  if(bad==2)live.enemy202->entry.request.entry_number=1;
  if(bad==3)live.enemy202->entry.request.appearance=1;
  if(bad==4)work.room=0x304;
  if(bad==5)put(p+0x214,0x4479c9);
  const uint64_t before_mark=hash(p,actor->view.size);const size_t used=gh_heap_used(heap);
  gh_enemy_death_mark denied={0};
  C(gh_enemy_death_mark_00312708(&denied,owner,handle,voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x312748&&
    !denied.stage&&before_mark==hash(p,actor->view.size)&&used==gh_heap_used(heap)&&!memcmp(&retire_mt,&init->random,sizeof(retire_mt)));
  if(bad<5){gh_enemy_manager_remove rejected={0};int removed=9;
   C(gh_enemy_ems_remove_00290770(owner,&rejected,handle,voices,&removed,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2956f0&&
     !removed&&!rejected.stage&&live.enemy202->entry.published&&before_mark==hash(p,actor->view.size));}
  live.enemy202->entry.request=saved_request;work.room=old_room;put(p+0x214,old_vt);
 }
 if(live_case>=3){
  gh_enemy_death_mark mark={0};put(p+0x1860,1);
  C(gh_enemy_death_mark_00312708(&mark,owner,handle,voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x30f5c8&&mark.stage==1&&
    !(word(p+0x250)&0x80000000u)&&live.enemy202->entry.published);
  put(p+0x1860,0);put(p+0x6f0,1);
  C(gh_enemy_death_mark_00312708(&mark,owner,handle,voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x1b79b0&&mark.hitarea_cursor==6);
  const uint64_t paused_mark=hash(p,actor->view.size);const size_t paused_used=gh_heap_used(heap);
  C(gh_enemy_death_mark_00312708(&mark,owner,handle,voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x1b79b0&&
    paused_mark==hash(p,actor->view.size)&&paused_used==gh_heap_used(heap));
  put(p+0x6f0,0);C(!gh_enemy_death_mark_00312708(&mark,owner,handle,voices,&pc)&&mark.stage==3&&live.enemy202->entry.published);
  const uint64_t marked=hash(p,actor->view.size);const size_t used=gh_heap_used(heap);
  C(!gh_enemy_death_mark_00312708(&mark,owner,handle,voices,&pc)&&marked==hash(p,actor->view.size)&&used==gh_heap_used(heap));
 }
 gh_enemy_manager_remove remove={0};int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&remove,handle,voices,&removed,&pc)&&removed&&remove.stage==2&&!remove.r200_release_all&&
   !remove.mark.r200_release_all&&!live.enemy202->entry.published&&!init->enemy_top&&!init->enemy_last&&
   (word(p+0x250)&0x80000002u)==0x80000002u&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 uint16_t stored_hp;memcpy(&stored_hp,room.active+12+22,2);C(stored_hp==expected_hp);
 const uint64_t marked=hash(p,actor->view.size);const size_t marked_used=gh_heap_used(heap);
 C(!gh_enemy_ems_remove_00290770(owner,&remove,handle,voices,&removed,&pc)&&removed&&marked==hash(p,actor->view.size)&&marked_used==gh_heap_used(heap));
 r206_ems_retire_context retire={.owner=owner,.bindings={.effects=effects,.dynamic=&dynamic}};
 gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,init));
 const gh_object_move_bindings resolver={r206_ems_resolve,r206_ems_unused_move,&retire,elf,elf_bytes};
 const gh_object_trans_bindings destroy={.invoke=r206_ems_destroy,.context=&retire,.erase=r206_ems_erase};
 C(!gh_game_object_step_bind_live(&trans,&resolver)&&!gh_game_object_step_bind_trans(&trans,&destroy));
 int erased=0;C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)&&!erased&&!retire.invokes&&(word(p+0x250)&0xc0000000u)==0xc0000000u);
 C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)&&!erased&&!retire.invokes&&(word(p+0x250)&0xe0000000u)==0xe0000000u);
 C(!gh_actor_model_sound_borrow(live.model));const size_t borrowed_used=gh_heap_used(heap);
 C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1496c0&&!erased&&
   retire.invokes==1&&!retire.call.stage&&live.model->ready&&gh_heap_used(heap)==borrowed_used&&
   r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 C(!gh_actor_model_sound_return(live.model));
 /* A mismatched second-bank identity must fail after D0 alone completed.
  * Retrying cannot debit D0 a second time or free the still-owned actor. */
 const gh_effect_view second_emd=effects->emd_tables[0x9e];effects->emd_tables[0x9e].bytes++;
 C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x305778&&!erased&&
   retire.call.destructor.stage==2&&live.model->ready&&!r303_bank_refs(effects,0xd0)&&r303_bank_refs(effects,0x9e)==1&&
   !live.enemy202->entry.initialize.effect_bank.bytes&&live.enemy202->entry.initialize.second_effect_bank.bytes);
 const size_t bank_paused=gh_heap_used(heap);
 C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x305778&&!erased&&
   gh_heap_used(heap)==bank_paused&&!r303_bank_refs(effects,0xd0)&&r303_bank_refs(effects,0x9e)==1);
 effects->emd_tables[0x9e]=second_emd;
 gh_object_step_status retired=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc);
 if(retired)fprintf(stderr,"R303 retire case%u status%d pc%X call%u dtor%u\n",live_case,retired,pc,retire.call.stage,retire.call.destructor.stage);
 C(!retired&&erased&&retire.erases==1&&retire.call.stage==7&&!trans.trans_live_phase);
 live=(gh_enemy_ems_live){0};C(!gh_enemy_ems_live_at(owner,old_handle,&live)&&!live.actor&&!r303_bank_refs(effects,0xd0)&&!r303_bank_refs(effects,0x9e)&&
   !effects->emd_tables[0xd0].bytes&&!effects->emd_tables[0x9e].bytes&&gh_collision_solid_units_empty(&solids));
 C(!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_collision_pair_shapes_have_live(&pairs)&&!memcmp(&retire_mt,&init->random,sizeof(retire_mt)));
 /* Reuse the upstream authentic bank collision to pause after muted sound
  * registration, then restore the live flag before original HUD re-read. */
 const uint32_t reentry_flags=word((uint8_t*)&work+0x5e4);put((uint8_t*)&work+0x5e4,reentry_flags|0x20000000u);
 C(!gh_game_effects_register_278_00305758(effects,1,d0));
 gh_enemy_ems_set_call set={0};actor=NULL;
 C(gh_enemy_ems_set_002952d0(owner,&set,0,&actor,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&serial==2&&set.stage==1&&
   r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 C(!gh_game_effects_release_278_00305778(effects,1,d0));put((uint8_t*)&work+0x5e4,reentry_flags);
 gh_scene_placement_status respawn=gh_enemy_ems_set_002952d0(owner,&set,0,&actor,&pc);
 if(respawn)fprintf(stderr,"R303 respawn case%u status%d pc%X stage%u\n",live_case,respawn,pc,set.stage);
 C(!respawn&&actor&&set.stage==2&&serial==2&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle!=old_handle&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.enemy202->stage==13&&live.physical_row==0&&
   gh_enemy_entry_model_has_registered_resource(live.model)&&live.model->part_count==30&&
   word(actor->view.bytes+0x548)==(live_case?1356u:1300u)*0x10001u&&fields[0x21e8]==hud_before+1&&
   r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 /* 2951B0/SetEm intentionally uses fresh Init HP, unlike294CA0 save reload.
  * 208858 never unregisters the middle-boss HUD; its clear belongs to event/room. */
 C(!memcmp(room.active+12+22,&stored_hp,2));
 gh_game_mt reentry_mt=retire_mt;uint32_t next;for(unsigned i=0;i<4;i++)C(!gh_game_mt_next_0030f348(&reentry_mt,&next));
 C(!memcmp(&reentry_mt,&init->random,sizeof(reentry_mt)));
 const size_t reentry_used=gh_heap_used(heap);gh_game_title_player *same=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&set,0,&same,&pc)&&same==actor&&serial==2&&reentry_used==gh_heap_used(heap)&&
   !memcmp(&reentry_mt,&init->random,sizeof(reentry_mt))&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 /* Original REL644 activates the real second row on the same EMS owner. */
 {
  const gh_game_mt partner_mt=init->random;const uint8_t hud=fields[0x21e8];
  const uint32_t serial_before=serial,rate_bits=word((uint8_t*)&work.canonical_rate574);
  const uint16_t saved_partner_hp=11;memcpy(room.active+12+24+22,&saved_partner_hp,2);
  const uint32_t sound_flags=word((uint8_t*)&work+0x5e4);put((uint8_t*)&work+0x5e4,sound_flags|0x20000000u);
  put((uint8_t*)&work.canonical_rate574,0x7fc00000);
  gh_enemy_ems_set_call partner_call={0};gh_game_title_player *partner=NULL;
  gh_scene_placement_status partner_status=gh_enemy_ems_set_002952d0(owner,&partner_call,1,&partner,&pc);
  if(partner_status!=GH_PLACE_UNSUPPORTED||pc!=0x157c18)fprintf(stderr,"R303 partner pause status%d pc%X stage%u serial%u\n",partner_status,pc,partner_call.stage,serial);
  C(partner_status==GH_PLACE_UNSUPPORTED&&pc==0x157c18&&partner_call.stage==1&&!partner&&serial==serial_before+1&&
    !memcmp(&partner_mt,&init->random,sizeof(partner_mt)));
  C(!gh_enemy_manager_get_00290868(init,1,&partner)&&partner);
  C(gh_enemy278_is_r303_partner(&partner_call.request,0x303)&&!gh_enemy278_is_r303_entry(&partner_call.request,0x303)&&
    !gh_enemy_stage3_is_cem00_entry(&partner_call.request,0x303)&&partner_call.request.flags==0x44000000u);
  const uint64_t paused=hash(partner->view.bytes,partner->view.size);const size_t used=gh_heap_used(heap);
  gh_game_title_player *pending_partner=partner;partner=NULL;
  C(gh_enemy_ems_set_002952d0(owner,&partner_call,1,&partner,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x157c18&&!partner&&
    hash(pending_partner->view.bytes,pending_partner->view.size)==paused&&gh_heap_used(heap)==used&&serial==serial_before+1&&
    !memcmp(&partner_mt,&init->random,sizeof(partner_mt)));
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy_request changed=partner_call.request;
   if(!bad)changed.entry_number=0;if(bad==1)changed.appearance=0;if(bad==2)changed.flags=0xc4000000u;
   if(bad==3)changed.flags^=0x40000000u;if(bad==4)changed.dependency_kind=0x278;if(bad==5)changed.dependency_flags=1;
   if(bad==6)changed.object_kind=0x202;uint16_t room_id=work.room;if(bad==7)work.room=0x304;
   gh_enemy_entry denied={0};int ready=1;C(!gh_enemy278_is_r303_partner(&changed,work.room)&&
    gh_enemy_entry_002905d0(&denied,&b.entry,&changed,0,0,&ready)==GH_ACTOR_MODEL_UNSUPPORTED&&!ready&&!denied.published&&
    !denied.object.allocation.pointer&&gh_heap_used(heap)==used&&serial==serial_before+1&&!memcmp(&partner_mt,&init->random,sizeof(partner_mt)));
   work.room=room_id;
  }
  put((uint8_t*)&work+0x5e4,sound_flags); /* Sound prefix already completed. */
  put((uint8_t*)&work.canonical_rate574,rate_bits);
  partner_status=gh_enemy_ems_set_002952d0(owner,&partner_call,1,&partner,&pc);
  if(partner_status)fprintf(stderr,"R303 partner Init status%d pc%X stage%u\n",partner_status,pc,partner_call.stage);
  C(!partner_status&&partner==pending_partner&&partner_call.stage==2&&serial==serial_before+1);
  uint32_t partner_handle;gh_enemy_ems_live companion={0};
  C(!gh_enemy_ems_handle_for_actor(owner,partner,&partner_handle)&&partner_handle&&
    !gh_enemy_ems_live_at(owner,partner_handle,&companion)&&companion.enemy202&&companion.physical_row==1&&
    companion.enemy202->stage==13&&gh_enemy_entry_model_has_registered_resource(companion.model)&&
    companion.enemy202->entry.initialize.model.occurrence==1&&companion.model->part_count==29);
  gh_enemy_actor *em=companion.enemy202;const uint8_t *cp=partner->view.bytes;
  C(word(cp+0x548)==0x00420042&&word(cp+0x2f4)==0x7b00&&word(cp+0x430)==0x3f800000&&
    word(cp+0x110)==0x3f800000&&word(cp+0x114)==0x3f800000&&word(cp+0x118)==0x3f800000&&
    !cp[0x615]&&!cp[0x616]&&!cp[0x622]&&!cp[0x17c1]&&cp[0x531]==3&&cp[0x1868]==1&&
    word(cp+0x76c)==0x3fb33333&&!memcmp(cp+0x17b8,(const uint8_t[]){0,0,0,0,0,2},6)&&
    !em->entry.initialize.effect_bank.bytes&&!em->entry.initialize.second_effect_bank.bytes&&!em->tail.spring_records.pointer&&
    em->motion.motion_offset==word(em->entry.resource.bytes+0xcf8)&&em->motion.sequence_offset==word(em->entry.resource.bytes+0xcfc)&&
    em->motion.motion.motion.frames==41&&em->solids.sphere->radius_bits==0x3e99999a&&fields[0x21e8]==hud&&
    r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
  gh_game_mt expected_partner=partner_mt;uint32_t draws[6];for(unsigned i=0;i<6;i++)C(!gh_game_mt_next_0030f348(&expected_partner,draws+i));
  C(!memcmp(&expected_partner,&init->random,sizeof(expected_partner))&&!memcmp(em->timers.words,draws+2,12)&&
    em->final.final_random==draws[5]&&!(word(cp+0x16d0)&0x200u)); /* Authored04000000 clears random mode. */
  const uint64_t complete=hash(cp,partner->view.size);const size_t complete_used=gh_heap_used(heap);gh_game_title_player *same_partner=NULL;
  C(!gh_enemy_ems_set_002952d0(owner,&partner_call,1,&same_partner,&pc)&&same_partner==partner&&
    complete==hash(cp,partner->view.size)&&complete_used==gh_heap_used(heap)&&serial==serial_before+1&&
    !memcmp(&expected_partner,&init->random,sizeof(expected_partner)));
  C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,1,&pc)&&(word(cp+0x16d0)&0x20000000u)&&word(cp+0x2f4)==0x7b00&&
    !memcmp(&expected_partner,&init->random,sizeof(expected_partner)));
  puts("PASS R303 originalREL644 SetEm1/StartAction,actual278 MD1/29parts/20F HP66/app13 CF8/7B00,noBossFX/HUD/springs,6orderedMT,8request refusals/rate pause/retry/idempotence");
  /* Full Move uses genuine R303 PFD/AT, active PL camera and opacity. */
  gh_game_title_player target={0};int present;C(!gh_game_player_construct_00312f00(&target,&pools,&work,&present)&&present);
  const uint32_t target_xyz[3]={1119158281u,1077936128u,3251109817u};
  put(target.view.bytes+0x548,0x00330064);put(target.view.bytes+0x574,2);put(target.view.bytes+0x104,3225647636u);
  put(target.view.bytes+0x15f4,32);memcpy(target.view.alias_f0,target_xyz,12);memcpy(target.view.bytes+0x630,target_xyz,12);
  gh_bundle_entry pfd;gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};
  C(!gh_bundle_find(&room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&
    !gh_scene_at_initialize_units_002c0f90(&at,&room_bundle,heap,0x303,1));
  gh_game_pl_camera pl_camera={0};gh_game_camera *prior=init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&pl_camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl_camera.identity;
  memcpy(pl_camera.fields+0x200,partner->view.alias_f0,12);memcpy(pl_camera.fields+0x210,target_xyz,12);
  gh_object_opacity_environment opacity={init,&pl_camera,&target.view,1};
  uint8_t *ep=partner->view.bytes;ep[0x17c3]=(uint8_t)(live_case&1u);
  gh_sound_control audio_control={0};gh_dvd_jobs audio_dvd;gh_dvd_jobs_init(&audio_dvd,disc);
  C(!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&audio_control,disc,registry));
  gh_audio_output *voice_output=NULL;gh_se_voice_engine *local_voices=NULL;int32_t native;
  C(!gh_audio_output_create(&voice_output,&native)&&!gh_audio_output_set_gain(voice_output,0)&&
    !gh_se_voice_create(registry,voice_output,&mix,&local_voices)&&!gh_se_voice_bind_pitch_reference(local_voices,disc));
  gh_enemy_se_bindings bank_bindings={.control=&audio_control,.registry=registry,.disc=disc,.dvd=&audio_dvd,.default_heap=heap,.room_heap=heap,.voices=local_voices};
  gh_enemy_se_banks *banks=NULL;C(!gh_enemy_se_banks_from_startup(&bank_bindings,&banks));
  if(live_case<=1){
   const gh_boot_work loading={.room=0x303};int32_t slot=-1;int ready=0;
   /* Actual EM78 resource prefix278/20F occupies original banks1/7. */
   const unsigned requests[]={0x278,0x20f};const int32_t slots[]={1,7};
   for(unsigned i=0;i<2;i++){
    ready=0;C(!gh_enemy_se_request_002cb278(banks,&loading,requests[i],&slot)&&slot==slots[i]);
    for(unsigned n=0;n<32&&!ready;n++)C(!gh_dvd_pump(&audio_dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,slot,&ready));
    C(ready);
   }
  }
  /* Preserve case0's real MT. Case1 separately exercises original alternate5. */
  if(live_case==1){gh_game_mt alternate;uint32_t draw=0;unsigned seed;
   for(seed=1;seed<32;seed++){gh_game_mt_seed_0030f2b0(&alternate,seed);C(!gh_game_mt_next_0030f348(&alternate,&draw));if(draw&1u)break;}
   C(seed<32);gh_game_mt_seed_0030f2b0(&init->random,seed);
  }
  r303_partner_audio audio={.banks=banks,.voices=local_voices,.work=&work,.registry=registry,.random=&init->random,.expected=init->random,.actual_local=live_case<=1};
  em->motion.motion.b.sound=r303_partner_sound;em->motion.motion.b.sound_context=&audio;
  gh_game_mt *move_mt=&audio.expected;
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy_entry *entry=&em->entry;gh_actor_motion *m=&em->motion.motion;
   const uint32_t flags=entry->request.flags,raw=word(ep+0x1644),dep=word(ep+0x564);
   const uint8_t appearance=ep[0x1650],mirror=ep[0x17c3];const uint8_t *resource=m->b.resource;
   gh_actor_model *identity=companion.model->native_identity;
   if(!bad)entry->request.flags=1;if(bad==1)put(ep+0x1644,1);if(bad==2)companion.model->native_identity=NULL;
   if(bad==3)entry->resource.source.generation++;if(bad==4)m->b.resource=resource+16;if(bad==5)ep[0x17c3]=2;
   if(bad==6)ep[0x1650]=0;if(bad==7)put(ep+0x564,0x278);
   const uint64_t before=hash(ep,partner->view.size);gh_enemy202_move denied={0};
   C(gh_enemy202_move_00208be0(&denied,em,&target.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
     denied.frontier==0x208be0&&!denied.stage&&hash(ep,partner->view.size)==before&&!memcmp(move_mt,&init->random,sizeof(*move_mt)));
   entry->request.flags=flags;put(ep+0x1644,raw);companion.model->native_identity=identity;
   if(bad==3)entry->resource.source.generation--;m->b.resource=resource;ep[0x17c3]=mirror;ep[0x1650]=appearance;put(ep+0x564,dep);
  }
  const gh_effect_create_bindings impact={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=&work,.random=&init->random,.model=companion.model,.atan_coeff=camera.atan_coeff};
  unsigned frames=0,entrance_frames=0,landing_frames=0;uint32_t first_sample=0;
  while(ep[0x2f6]<4&&frames<240){
   const uint8_t old_phase=ep[0x2f6];gh_enemy202_move move={0};
   C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   if(old_phase!=2)C(!gh_enemy202_move_bind_impact(&move,&impact));
   if(!frames)put(ep+0x1860,1);
   gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes);
   if(old_phase==2){
    C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&!move.original_returned&&move.substate67_stage==9);
    const uint32_t sample=word(ep+0x430),timer=word(ep+0x16e4);const size_t used=gh_heap_used(heap);
    const gh_game_mt before_effect=init->random;
    for(unsigned bad=0;bad<3;bad++){
     const uint8_t index=ep[0x3b1],flags=ep[0x3b9];
     if(!bad)ep[0x3b1]++;if(bad==1)ep[0x3b9]=0;if(bad==2)em->entry.resource.source.generation++;
     gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes);
     C(rejected==GH_ACTOR_MOTION_UNSUPPORTED&&
       move.frontier==(bad==2?0x208be0u:0x306900u)&&word(ep+0x430)==sample&&word(ep+0x16e4)==timer&&
       gh_heap_used(heap)==used&&!memcmp(&before_effect,&init->random,sizeof(before_effect)));
     ep[0x3b1]=index;ep[0x3b9]=flags;if(bad==2)em->entry.resource.source.generation--;
    }
    C(!gh_enemy202_move_bind_impact(&move,&impact));
    moved=gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes);
    C(!moved&&move.death_effect_create.complete&&move.death_effect_create.request.bank==0x58&&
      move.death_effect_create.request.index==2&&move.death_effect_cursor==1&&word(ep+0x430)==sample&&word(ep+0x16e4)==timer);
    C(move.death_effect_create.row==1&&move.death_effect_create.count==1&&!memcmp(&before_effect,&init->random,sizeof(before_effect)));
   }
   if(!frames){
    if(moved!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2714e8)fprintf(stderr,"partner first status%d pc%X stage%u sub%u ai%X sample%X\n",moved,move.frontier,move.stage,move.substate67_stage,move.pending_ai_pc,word(ep+0x430));
    C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned);
    const uint32_t sample=word(ep+0x430),yaw=word(ep+0x104),timer=word(ep+0x16e4);const size_t used=gh_heap_used(heap);
    uint32_t xyz[3];memcpy(xyz,partner->view.alias_f0,12);
    C(gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes)==moved&&move.frontier==0x2714e8&&
      word(ep+0x430)==sample&&word(ep+0x104)==yaw&&word(ep+0x16e4)==timer&&!memcmp(xyz,partner->view.alias_f0,12)&&gh_heap_used(heap)==used);
    put(ep+0x1860,0);moved=gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes);
    C(word(ep+0x430)==sample&&word(ep+0x104)==yaw&&word(ep+0x16e4)==timer&&gh_heap_used(heap)==used);first_sample=sample;
   }
   if(moved)fprintf(stderr,"partner frame%u state%X status%d pc%X stage%u sub%u ai%X sample%X\n",frames,word(ep+0x2f4),moved,move.frontier,move.stage,move.substate67_stage,move.pending_ai_pc,word(ep+0x430));
   C(!moved&&move.original_returned&&word(ep+0x548)==0x00010001&&!memcmp(move_mt,&init->random,sizeof(*move_mt)));
   const uint64_t returned=hash(ep,partner->view.size);C(!gh_enemy202_move_00208be0(&move,em,&target.view,elf,elf_bytes)&&hash(ep,partner->view.size)==returned);
   if(old_phase<=1){entrance_frames++;C(em->motion.motion.motion.offset==word(em->entry.resource.bytes+0xd60)&&
     word(em->hitareas.units[5].bytes+0x4c)==1);}
   else {landing_frames++;C(em->motion.motion.motion.offset==word(em->entry.resource.bytes+0xd68));}
   frames++;
  }
  fprintf(stderr,"partner complete mirror%u frames%u entrance%u landing%u first%X final%X\n",ep[0x17c3],frames,entrance_frames,landing_frames,first_sample,word(ep+0x2f4));
  C(ep[0x2f6]==4&&entrance_frames==22&&landing_frames==19&&first_sample==0x3f800000);
  /* Actual qa7694: the D68 emitter must update its real ESP1A, draw and expire. */
  gh_effect_emitter_view dust={0};C(!gh_effect_create_emitter_at(effects,0,&dust)&&dust.actor==&em->entry.object.view&&
    gh_effect_stamp19_death_part_is_bound(&dust)&&dust.part==companion.model->parts);
  for(unsigned bad=0;bad<5;bad++){
   gh_effect_emitter_view changed=dust;const uint8_t stamp=ep[0x1651];
   if(!bad)changed.serial++;if(bad==1)changed.part++;if(bad==2)changed.record.bytes++;
   if(bad==3)em->entry.resource.source.generation++;if(bad==4)ep[0x1651]=2;
   C(!gh_effect_stamp19_death_part_is_bound(&changed));
   if(bad==3)em->entry.resource.source.generation--;ep[0x1651]=stamp;
  }
  gh_effects_frame_globals fg={0};gh_game_scene_aux effect_profile={0};gh_display_state display={0};uint32_t effect_clock=0;
  C(!gh_effects_frame_globals_from_elf(&fg,elf,elf_bytes)&&!gh_display_state_from_elf(&display,elf,elf_bytes)&&
    !gh_display_static_initialize_002a48a8(&display,1,0xffff));
  const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&pl_camera,&screen,&pc));
  gh_effects_frame_bindings update={.storage=impact.storage,.work=&work,.init=init,.current_player=&target.view,
    .globals=&fg,.profile=&effect_profile,.clock=r303_fx_clock,.clock_context=&effect_clock,.atan_coeff=camera.atan_coeff,
    .policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors,.camera=&pl_camera,.display=&display};
  gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures));unsigned packets=0;
  const gh_effects_trans_bindings draw={.storage=impact.storage,.work=&work,.globals=&fg,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,
    .cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=r303_fx_packet,.context=&packets,.camera=&pl_camera,.init=init,.textures=textures,.scene_tables=&actors};
  gh_game_effects_frame fx={0};em->entry.resource.source.generation++;
  C(gh_game_effects_frame_update_0030f228(&fx,&update)==GH_EFFECT_UNSUPPORTED&&fx.frontier==0x2b61b0&&fx.emitter_stage==2);
  const uint64_t frozen_emitter=hash(emit,0x26060),frozen_esp=hash(esp,0x100180);const gh_game_mt fx_mt=init->random;
  C(gh_game_effects_frame_update_0030f228(&fx,&update)==GH_EFFECT_UNSUPPORTED&&fx.frontier==0x2b61b0&&
    frozen_emitter==hash(emit,0x26060)&&frozen_esp==hash(esp,0x100180)&&!memcmp(&fx_mt,&init->random,sizeof(fx_mt)));
  em->entry.resource.source.generation--;
  unsigned age=0,children=0,ambient_seeds=0;
  for(;age<128;age++){
   gh_effect_status advanced=gh_game_effects_frame_update_0030f228(&fx,&update);
   if(advanced)fprintf(stderr,"R303 FX age%u status%d pc%X em%u stage%u esp%u espstage%u\n",age,advanced,fx.frontier,fx.emitter_index,fx.emitter_stage,fx.esp_index,fx.esp_stage);
   C(!advanced);
   if(!age){
    /* Original R303 SSD0 starts one seed0 emitter; its first ESP also draws once. */
    for(unsigned i=0;i<256;i++){gh_effect_emitter_view ambient={0};
     if(!gh_effect_create_emitter_at(effects,i,&ambient)&&!ambient.actor&&word(ambient.payload+0x18c)==3&&word(ambient.payload+0x110)==0x2200){
      C(!ambient.record.bytes[0x28e]&&gh_effect_ambient_row_is_bound(effects,0,ambient.record));ambient_seeds++;}}
    C(ambient_seeds==1);
   }
   if(age<=1){gh_game_mt expected=fx_mt;uint32_t draw;
    for(unsigned i=0;i<=age;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
    C(!memcmp(&expected,&init->random,sizeof(expected)));}
   gh_game_effects_trans trans={0};gh_effect_status drawn=gh_game_effects_trans_002fb310(&trans,&draw);
   if(drawn)fprintf(stderr,"R303 FX Trans age%u status%d pc%X\n",age,drawn,trans.frontier);C(!drawn);
   unsigned owned=0;
   for(unsigned i=0;i<1024;i++){gh_effect_esp_view child={0};if(!gh_effect_create_esp_at(effects,i,&child)&&child.actor==&em->entry.object.view){
    C(child.type==0x1a&&gh_effect_knockdown_esp_is_bound(effects,&child));children++;owned++;}}
   if(!word(emit+0x26000)&&!owned)break;
  }
  fprintf(stderr,"R303 ground FX age%u childframes%u packets%u ambientMT2\n",age,children,packets);
  gh_game_mt oracle=fx_mt;uint32_t seed;
  for(unsigned i=0;i<2;i++)C(!gh_game_mt_next_0030f348(&oracle,&seed));
  C(age<128&&children&&packets&&ambient_seeds==1&&!memcmp(&oracle,&init->random,sizeof(oracle)));
  gh_stage_textures_destroy(textures);
  C(audio.local&&audio.core&&gh_se_voice_active_nodes(local_voices)==audio.core+(audio.actual_local?1u:0u)&&!gh_se_voice_abort_attached_owner(local_voices,&audio));
  if(audio.actual_local){
   C(em->motion.motion.motion.offset==word(em->entry.resource.bytes+0xd68));
   em->entry.resource.source.generation++;
   C(gh_se_voice_update(local_voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(local_voices)==0x2ce588);
   em->entry.resource.source.generation--;
   gh_voice_status submitted=gh_se_voice_update(local_voices);gh_se_voice_info info={0};
   if(submitted)fprintf(stderr,"R303 local pending status%d pc%X\n",submitted,gh_se_voice_frontier(local_voices));
   C(!submitted&&!gh_se_voice_query(local_voices,audio.local_handle,&info)&&!info.pending&&info.native_voice&&info.frames==(ep[0x17c3]?18452u:9045u)&&info.bank==7&&info.program==(ep[0x17c3]?5:4));
   fprintf(stderr,"R303 local PCM mirror%u selected%u frames%u sample%u\n",ep[0x17c3],info.program,info.frames,info.sample_slot);
   C(!gh_se_voice_abort_attached_owner(local_voices,&audio.local_owner));
  }
  C(!companion.model->sound_borrowers);em->motion.motion.b.sound=NULL;em->motion.motion.b.sound_context=NULL;
  C(!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(local_voices);gh_audio_output_destroy(voice_output);
  init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&target));
  puts("PASS R303 partner full7B D60/HP1/bodyGive2E1 and D68 landing,both mirrors,real7/4+5 PCM/oneMT/6voice denials/pending after D68/source retry,8owner denials/3effect mutations,postpose pause/stable retry/idempotence");

 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);C(!gh_scene_dynamic_release(&dynamic));
 puts("PASS R303 EM78 manager/direct mark,6owner negatives,2Trans aging/mode3/sound-borrow retry,D0+9E release,savedHP page/recreate freshHP/newhandle/4MT/HUDincrement/idempotence");
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!r303_bank_refs(effects,0xd0)&&!r303_bank_refs(effects,0x9e)&&
   !effects->emd_tables[0xd0].bytes&&!effects->emd_tables[0x9e].bytes&&!init->enemy_top&&!init->enemy_last&&
   gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&
   !gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(id);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(rh==hash(rd,rn)&&eh==hash(em,en));free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(aux);free(core);free(language_data);
 puts("PASS R303 full2row EMS/real EM78 Init, originaldualD0/9E bank collision retry,30parts/HP/motion/scale/AI/HUD/4MT,24rankdifficulty HP cases,scope nativecleanup/sourceimmutable");
}
static void check_r303_em78(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 for(unsigned variant=0;variant<5;variant++)check_r303_em78_case(disc,elf,elf_bytes,variant);
 puts("PASS R303 actual qa7254/go303 +qa7255/save300 HP1356/poses, full3Moves,8owner negatives/case,2714E8 pause/resume/idempotence/noMT, original1FB0 wait pair; realEM78 HUD both moving/frozen, unknown-profile retry, texture12/UV, HPshadow/clearall");
}
