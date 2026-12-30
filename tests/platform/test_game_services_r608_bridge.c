#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_enemy_row2.h"
#include "game_enemy_retire.h"
#include "game_stage.h"
#include "game_om35ef.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R608room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x608);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r608.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==13);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x608,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x608,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x608,.phase569=2,.canonical_rate574=1};w32((uint8_t*)&work+0x5e4,0x20000000);gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;C(!gh_core_save_system_init(s->b.save)&&!gh_core_save_game_init(s->b.save,&work));float initialization_rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&initialization_rate,s->b.save));work.canonical_rate574=1;
 int made;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);

 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&s->scene_tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_textures *textures;gh_game_world_light*light=calloc(1,sizeof(*light));C(light&&!gh_stage_textures_create(&textures)&&!gh_game_world_light_construct_002d6d80(light));
 uint8_t serial=0;s->meshes.factory_serial=&serial;const gh_scene_mesh_construction_bindings construction={textures,light,elf,elf_size};
 C(!gh_scene_meshes_bind_construction(&s->meshes,&construction));
 gh_scene_mesh_status mesh=gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap);
 if(mesh)fprintf(stderr,"mesh%d pc%x idx%zu\n",mesh,s->meshes.frontier,s->meshes.current_index);C(!mesh&&s->meshes.count);
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 const unsigned kinds[]={0x34f,0x304,0x35a,0x309,0x310,0x325,0x3af,0x421,0x422,0x214,0x220};const char*paths[]={"om/om4f.dat","om/om04.dat","om/om5a.dat","om/om09.dat","om/om10.dat","om/om25.dat","om/omaf.dat","ol/ol21.dat","ol/ol22.dat","em/em14.dat","em/em20.dat"};uint8_t*files[11];
 for(unsigned i=0;i<11;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(i>=9?local:global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(i>=9?local:global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26080);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26080,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26080,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,13));
 unsigned entered=0;for(unsigned i=0;i<13;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==++entered);}C(entered==13);s->objects=global;s->room_objects=local;




 /* Complete thirteen authored OMS, including real fixed-open bridge422. */
 w32(s->title_player.view.bytes+0x15f4,(u32(s->title_player.view.bytes+0x15f4)|0x100u)&~0x400000u);
 gh_game_mt mt=init->random;gh_frame_random auxiliary={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
 gh_om_object*lever=s->om_factory.objects;C(lever->source.type==0x34f);const gh_actor_part*part;C(!gh_actor_model_part_at(&lever->initialization->model,0,&part));
 float angle;uint32_t bits=0xbf9c61aa;memcpy(&angle,&bits,4);
 C(!gh_om34f_set_angles_001a4fe0(lever,angle,0,&pc)&&!gh_om34f_set_event_mode_001a4f20(lever,0,&pc)&&!gh_om34f_open_fix_001a4e00(lever,&pc));
 C(lever->view.bytes[0x761]==1&&u32(part->bytes+0x100)==bits&&!u32(part->bytes+0x104)&&!u32(part->bytes+0x108));
 C(!gh_om34f_close_fix_001a4e88(lever,&pc)&&!lever->view.bytes[0x761]&&!u32(part->bytes+0x100));
 const uint64_t controls=hash(lever->view.bytes,lever->view.size);lever->resource.source.generation++;
 C(gh_om34f_set_angles_001a4fe0(lever,1,2,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4fe0&&gh_om34f_set_event_mode_001a4f20(lever,1,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4f20&&gh_om34f_open_fix_001a4e00(lever,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4e00&&hash(lever->view.bytes,lever->view.size)==controls);lever->resource.source.generation--;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&s->module.room==0x608&&s->module.init_offset==0x1a0&&s->module.move_offset==0x280&&s->module.end_offset==0x288&&!running(s));
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements em={0};uint8_t stop=0;em.stop_flag=&stop;int loaded;C(!gh_em_scene_load_native_00294b98(&em,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==6);
 for(unsigned i=1;i<6;i++)s->room_state.active[0xc+i*24+0x14]=1;
 gh_enemy_request authored;int spawn_row;int16_t saved_hp;C(!gh_enemy_request_from_room_00294ca0(&s->room_state,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&authored,&spawn_row,&saved_hp,&pc)&&spawn_row&&gh_enemy214_is_r608_entry(&authored,0x608));
 for(unsigned negative=0;negative<5;negative++){gh_enemy_request wrong=authored;uint16_t target=0x608;if(!negative)wrong.appearance=0;if(negative==1)wrong.flags^=0x20000;if(negative==2)wrong.entry_number=1;if(negative==3)wrong.dependency_kind=0x20c;if(negative==4)target=0x607;C(!gh_enemy214_is_r608_entry(&wrong,target));}
 /* Authored stamp0 remains alive in the saved page; native Entry creates it.
  * This is the real event participant required by GetEm0, never a dummy. */
 gh_motion_ik_globals ik={0};gh_enemy_node_names nodes={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_enemy_node_names_from_elf(&nodes,elf,elf_size));
 uint8_t scenario=0;gh_frame_random preload_random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
 size_t language_size;uint8_t*language_core=load(disc,"etc/core_usa.bin",&language_size);gh_bundle language_bundle;gh_bundle_entry idd;
 C(!gh_bundle_open(language_core,language_size,&language_bundle)&&!gh_id_find_language_data(&language_bundle,&idd));
 gh_id_state*ids=calloc(1,sizeof(*ids));gh_id_runtime*id_runtime;gh_game_cockpit*cockpit;
 C(ids&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,s->b.save));
 gh_enemy_actor_bindings actor_bindings={.entry={.init=init,.pools=&s->pools,.global_objects=global,.room_objects=local,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=s->b.save,.scenario14=&scenario,.factory_serial=&serial,.effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_size},
 .cockpit=cockpit,.ik=&ik,.actors=&s->scene_tables,.atan_coeff=envelope.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,.node_names=&nodes,.shapes=shapes,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&s->r100.collision};
 gh_enemy_ems_bindings entered_bindings={.actor=actor_bindings};gh_em_resource_bindings resource_bindings={.em=&em,.room=&s->room_state,.room_objects=local,.work=&work,.scenario14=&scenario,.frame_random=&preload_random,.save=s->b.save,.elf=elf,.elf_bytes=elf_size};
 C(gh_em_resources_00294ca0(&s->em_resources,&resource_bindings)==GH_PLACE_UNSUPPORTED&&s->em_resources.prefix_complete&&s->em_resources.frontier==0x2905d0);
 int detail;gh_scene_placement_status spawned=gh_enemy_ems_spawn_00294ca0(&s->enemies,&s->em_resources,&s->room_state,&entered_bindings,&pc,&detail);if(spawned)fprintf(stderr,"R608 EM0 spawn%d pc%x detail%d\n",spawned,pc,detail);C(!spawned&&s->enemies);
 gh_game_title_player*participant=NULL;uint32_t participant_handle=0;gh_enemy_ems_live live;
 C(!gh_enemy_manager_get_00290868(init,0,&participant)&&participant&&!gh_enemy_ems_handle_for_actor(s->enemies,participant,&participant_handle)&&participant_handle&&!gh_enemy_ems_live_at(s->enemies,participant_handle,&live)&&live.enemy202&&live.enemy202->final.complete);
 C(u32(participant->view.bytes+0x2f4)==0x6800&&u32(participant->view.bytes+0x16d0)&0x400000u);mt=init->random;uint8_t*participant_before=malloc(participant->view.size);C(participant_before);memcpy(participant_before,participant->view.bytes,participant->view.size);

 const size_t before=gh_heap_used(heap);work.room=0x607;C(room_r608_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r608_work.pointer);work.room=0x608;
 C(room_r608_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c3118&&s->r608_stage==5&&running(s)==1);
 const size_t held=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r608_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c3118&&s->r608_stage==5&&gh_heap_used(heap)==held&&running(s)==1&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x608,1));
 /* fRand duration is reached before unavailable auxiliary InitMove. Repeated
  * pause preserves that one draw and resumes the same duration/centers. */
 C(room_r608_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x17db60&&s->r608_stage==5&&s->r608_float_cursor==0&&s->r608_float_phase==2);
 gh_game_mt one=mt,expected=mt;uint32_t draw;C(!gh_game_mt_next_0030f348(&one,&draw)&&!memcmp(&one,&init->random,sizeof(one)));
 for(unsigned retry=0;retry<2;retry++)C(room_r608_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x17db60&&!memcmp(&one,&init->random,sizeof(one)));
 gh_frame_random expected_aux=auxiliary;uint8_t byte;for(unsigned i=0;i<3;i++){C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_frame_random_byte_0031cef8(&expected_aux,&byte));}
 const uint32_t pending_handle=u32((uint8_t*)s->r608_work.pointer+8);w32((uint8_t*)s->r608_work.pointer+8,pending_handle+100000);
 C(room_r608_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x14fd98&&!memcmp(&one,&init->random,sizeof(one)));w32((uint8_t*)s->r608_work.pointer+8,pending_handle);
 s->b.frame_random=&auxiliary;C(!room_r608_init(s,&pc)&&!pc&&s->r608_stage==12&&s->r608_float_cursor==3&&!s->r608_float_phase&&s->scenario_exit.call==room_r608_exit&&u32(s->scenario_scalar+0xec)==0x288&&running(s)==3);
 C(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(&expected_aux,&auxiliary,sizeof(auxiliary)));mt=init->random;
 gh_om_object*bridge=NULL;C(!room_r206_find(s,"bridge",0x422,&bridge,&pc)&&bridge&&bridge->view.bytes[0x601]&&s->r608_bridge_cursor==8);
 C(u32(s->r608_work.pointer)==lever->handle&&u32((uint8_t*)s->r608_work.pointer+4)==bridge->handle&&u32(participant->view.bytes+0x2f4)==0x46800);
 w32(participant_before+0x2f4,0x46800);C(!memcmp(participant_before,participant->view.bytes,participant->view.size));free(participant_before);
 const gh_actor_motion_bindings*motion_bindings=&live.enemy202->motion.motion.b;const uint8_t*event_resource=live.enemy202->entry.resource.bytes;const uint32_t event_mot=u32(event_resource+0xbf0),event_seq=u32(event_resource+0xbf4);
 C(gh_actor_motion_parameters_supported(motion_bindings,event_mot,event_seq,0x42800000,0,0)&&gh_actor_motion_seek_start_for_motion(motion_bindings,event_mot,event_seq,0x42800000,0,0));
 for(unsigned negative=0;negative<9;negative++){gh_actor_motion_bindings bad=*motion_bindings;uint32_t mot=event_mot,seq=event_seq,start=0x42800000,blend=0;uint16_t mirror=0;
  if(!negative)start=0x427c0000;if(negative==1)start=0x42820000;if(negative==2)blend=1;if(negative==3)mot=u32(event_resource+0xbe8);if(negative==4)seq=u32(event_resource+0xbec);if(negative==5)mirror=2;if(negative==6)mirror=0x40;if(negative==7)bad.borrowed_resource_snapshot_known=1;if(negative==8)bad.resource++;
  C(!gh_actor_motion_parameters_supported(&bad,mot,seq,start,blend,mirror)&&!memcmp(&mt,&init->random,sizeof(mt)));}
 gh_om_frame_state bridge_frame={0};gh_object_move_request bridge_request={.handle=bridge->handle,.original_entry=0x17e230,.actor=bridge->view};
 gh_om_object*floats[3];static const char*float_names[]={"Float01","Float02","Float03"};
 gh_om_frame_state frames[3]={{0}};gh_object_move_request requests[3];
 const float far[]={10000,0,10000};memcpy(s->title_player.view.alias_f0,far,12);w32(init->enemies+0x548,0x3f800000);
 gh_game_pl_camera camera={0};gh_game_camera*prior_camera=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,participant->view.alias_f0,12);memcpy(camera.fields+0x210,s->title_player.view.alias_f0,12);
 const float rate=1;gh_object_opacity_environment environment={.init=init,.camera=&camera,.current_player=&s->title_player.view,.player_binding_known=1};
 /* Match player_factory stage 4. PL00 shares 754C58 with the platforms. */
 s->player_factory.b.player=&s->title_player;s->player_factory.b.pools=&s->pools;
 uint16_t kind=0x100;memcpy(s->title_player.view.bytes+0x2fe,&kind,2);
 C(!gh_room_object_register(&s->pools,&s->title_player,&s->title_player,GH_ROOM_OBJECT_PLAYER,9,&s->player_factory.handle));
 s->player_factory.complete=1;
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.resolve_actor=om_canopy_actor,.context=s};
 for(unsigned i=0;i<3;i++){C(!room_r206_find(s,float_names[i],0x421,floats+i,&pc)&&floats[i]&&u32((uint8_t*)s->r608_work.pointer+8+4*i)==floats[i]->handle);
  C(!gh_om_frame_bind_environment(frames+i,&environment)&&!gh_om_frame_bind_runtime(frames+i,&runtime));requests[i]=(gh_object_move_request){.handle=floats[i]->handle,.original_entry=0x17d6b0,.actor=floats[i]->view};}
 C(dynamic.allocation_count>=27);
 C(!lever->view.bytes[0x763]&&u32(lever->view.bytes+0x794)==bits&&!u32(lever->view.bytes+0x798));
 for(unsigned id=8;id<=17;id++){if(id==14||id==15)continue;gh_at_native_unit unit;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)&&unit.bytes&&u32(unit.bytes+0x3c)==(id<14?0xfb0u:id==16?0x1408u:0x1450u));}
 const size_t completed=gh_heap_used(heap);const uint8_t saved_serial=serial;
 C(!gh_om_frame_bind_environment(&bridge_frame,&environment)&&!gh_om_frame_bind_runtime(&bridge_frame,&runtime));
 gh_scene_nearcheck navigation={0};gh_bundle_entry pfd;C(!gh_bundle_find(&room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
 gh_enemy202_move actor_move={0};
 for(unsigned i=0;i<100;i++){
  C(!gh_om_frame_move(&bridge_frame,&s->om_factory,&bridge_request,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&bridge_frame.complete&&!gh_om_frame_next_call(&bridge_frame));
  actor_move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&environment));gh_actor_motion_status moved=gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size);if(moved||!actor_move.original_returned||u32(participant->view.bytes+0x2f4)!=0x56800)fprintf(stderr,"EM0 move%d pc%x stage%u state%x sample%x\n",moved,actor_move.frontier,actor_move.stage,u32(participant->view.bytes+0x2f4),u32(participant->view.bytes+0x440));C(!moved&&actor_move.original_returned&&u32(participant->view.bytes+0x2f4)==0x56800);
  for(unsigned f=0;f<3;f++)C(!gh_om_frame_move(frames+f,&s->om_factory,requests+f,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frames[f].complete&&!gh_om_frame_next_call(frames+f));if(i==30)init->enemies[0x53c]=1;if(i==60)init->enemies[0x53c]=0;C(!room_r608_init(s,&pc)&&!room_r608_move(s,&pc)&&!room_r608_exit(s,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r608_frontier&&gh_heap_used(heap)==completed&&serial==saved_serial&&!memcmp(&mt,&init->random,sizeof(mt))&&running(s)==1);for(unsigned id=8;id<14;id++){gh_at_native_unit unit;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&unit)&&unit.bytes&&!!(unit.bytes[0x34]&1)==(i<30||i>=60));}}
 for(unsigned f=0;f<3;f++){gh_at_native_unit u;C(!gh_scene_at_find_id_002c3118(&s->scene_at,8+f,&u)&&u.bytes);
  for(unsigned j=0;j<4;j++)for(unsigned k=0;k<2;k++){const float expected_value=room_r608_float_number(floats[f]->view.alias_f0+8*k)+room_r608_float_number((uint8_t*)s->r608_work.pointer+0x14+8*j+4*k);C(!memcmp(u.bytes+0x14+8*j+4*k,&expected_value,4));}}
 gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&!room_action_jump_unit(s,jump.bytes,&checked,&pc)&&checked.bytes==jump.bytes);
 gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_stage2_action_offer(s,&q,&pc));uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);
 /* A standalone module can offer its linked exit before Main3. */
 q.unit = jump;
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
 C(!gh_game_services_r103_action_offer(s, &q, &pc) && !pc &&
   s->action_buttons.entries[0].callback_argument == jump.bytes);
 q.unit.bytes = copy;
 C(gh_game_services_r103_action_offer(s, &q, &pc) == GH_AT_UNSUPPORTED);
 q.unit = jump;
 {
   /* Publish the same actual native module hooks/loop used by Main3,
   * after the real R608 module load and room_r608_init above. */
   const gh_scene_hook init_hook = s->module.hook8, move_hook = s->module.hook12;
   const gh_room_pack saved_pack = s->room_pack;
   gh_game_loop *saved_loop = s->b.loop;
   gh_game_loop active_loop = {.work = &work, .game_state = {4}};
   s->b.loop = &active_loop;
   s->module.hook8 = (gh_scene_hook){GH_SCENE_HOOK_NATIVE, room_r608_init, s};
   s->module.hook12 = (gh_scene_hook){GH_SCENE_HOOK_NATIVE, room_r608_move, s};
   s->room_pack = (gh_room_pack){.loaded = 1, .room = 0x608, .allocation.pointer = raw, .file_bytes = rn};
   C(!room_registered_default_jump_unit(s, jump.bytes, &checked, &pc) && checked.bytes == jump.bytes &&
     !pc);
   C(room_registered_default_jump_unit(s, copy, &checked, &pc) == GH_AT_UNSUPPORTED);
   C(room_action_jump_unit(s, copy, &checked, &pc) == GH_AT_UNSUPPORTED);
   /* Neither a generated SCA id nor a cached task stage supplies
    * 2C20A8's two arguments. The linked AT unit and JMP bundle do. */
   const uint16_t id = (jump.bytes[0x36] | jump.bytes[0x37] << 8);
   const uint8_t saved_index = jump.bytes[0x79];
   const unsigned stage = s->r608_stage;
   s->r608_stage = 0;
   jump.bytes[0x36] ^= 0x20;
   C(!room_action_jump_unit(s, jump.bytes, &checked, &pc) && !pc && checked.bytes == jump.bytes);
   gh_bundle_entry jumps;
   C(!gh_bundle_find(&room, "JMP", 0, &jumps) && jumps.size >= 44);
   const uint32_t count = u32(jumps.bytes);
   C(count >= 2 && saved_index == 1);
   jump.bytes[0x79] = 0;
   C(!room_action_jump_unit(s, jump.bytes, &checked, &pc) && checked.bytes == jump.bytes &&
     checked.bytes[0x79] == 0);
   /* Invoke the same callback as the prompt. The original work lock
    * blocks the room change after setting the used bit. */
   gh_game_door_bindings bindings = {.work = &work};
   const uint32_t used = u32(jump.bytes + 0x50);
   gh_boot_work saved_work = work;
   w32((uint8_t *)&work + 0x584, u32((uint8_t *)&work + 0x584) | 8u);
   w32(jump.bytes + 0x50, used & ~0x02000000u);
   C(!gh_game_services_room_jump_action(s, &bindings, jump.bytes, &pc) && !pc &&
     (u32(jump.bytes + 0x50) & 0x02000000u));
   work = saved_work;
   w32(jump.bytes + 0x50, used);
   jump.bytes[0x79] = saved_index;
   /* Count and physical extent are independent bounds. Keep the ISO
    * bytes intact by editing only the loaded copy and restoring it. */
   uint8_t *header = raw + (jumps.bytes - raw);
   w32(header, 1);
   C(room_action_jump_unit(s, jump.bytes, &checked, &pc) == GH_AT_UNSUPPORTED);
   w32(header, 0x100);
   jump.bytes[0x79] = 0xff;
   C(room_action_jump_unit(s, jump.bytes, &checked, &pc) == GH_AT_UNSUPPORTED);
   w32(header, count);
   jump.bytes[0x79] = saved_index;
   jump.bytes[0x36] ^= 0x20;
   C((jump.bytes[0x36] | jump.bytes[0x37] << 8) == id);
   s->r608_stage = stage;
   for (unsigned bad = 0; bad < 7; ++bad) {
     const uint8_t enabled = jump.bytes[0x34], kind = jump.bytes[0x35], tail = jump.bytes[0x7a];
     const uint32_t callback = u32(jump.bytes + 0x3c);
     const uint16_t owner = s->module.room;
     if (!bad)
       jump.bytes[0x34] &= ~1u;
     if (bad == 1)
       jump.bytes[0x35] = 4;
     if (bad == 2)
       w32(jump.bytes + 0x3c, 0x1234);
     if (bad == 3)
       jump.bytes[0x7a] = 1;
     if (bad == 4)
       s->module.room ^= 1;
     if (bad == 5)
       s->module.hook8.context = NULL;
     if (bad == 6)
       active_loop.game_state[0] = 3;
     C(room_registered_default_jump_unit(s, jump.bytes, &checked, &pc) == GH_AT_UNSUPPORTED);
     C(room_action_jump_unit(s, jump.bytes, &checked, &pc) == GH_AT_UNSUPPORTED);
     jump.bytes[0x34] = enabled;
     jump.bytes[0x35] = kind;
     jump.bytes[0x7a] = tail;
     w32(jump.bytes + 0x3c, callback);
     s->module.room = owner;
     s->module.hook8.context = s;
     active_loop.game_state[0] = 4;
   }
   s->room_pack = saved_pack;
   s->b.loop = saved_loop;
   s->module.hook8 = init_hook;
   s->module.hook12 = move_hook;
 }

 gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.prepare=&s->prepare,.player=&s->title_player};gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,1,0,2,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==0x603&&door.point==0);
 gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,16,&area)&&area.bytes);int returned;uint8_t copied[0x9c];memcpy(copied,area.bytes,sizeof(copied));gh_at_native_unit bad=area;bad.bytes=copied;C(gh_game_services_r608_area_dispatch(s,0x2c2138,bad,1,&returned,&pc)==GH_AT_UNSUPPORTED&&running(s)==1);
 C(!gh_game_services_r608_area_dispatch(s,0x2c2138,area,1,&returned,&pc)&&returned&&running(s)==2&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&s->r608_frontier==0x142c);
 C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x142c&&!strcmp(gh_game_services_frontier_module(s),"r608.rel"));
 for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 /* A mismatched final quad must reject the entire chain before any free. */
 gh_ol21_state *last=(gh_ol21_state*)floats[2]->initialization;gh_scene_dynamic_box_view view;
 C(!gh_scene_dynamic_box_view_at(&dynamic,last->quads[8],&view));
 size_t pending=dynamic.allocation_count;
 w32((uint8_t*)view.bytes+0x5c,0x41d558);
 C(gh_scene_dynamic_room_quit_0012ecf0(&dynamic)==GH_DYNAMIC_UNSUPPORTED&&dynamic.allocation_count==pending);
 w32((uint8_t*)view.bytes+0x5c,0x41d580);
 C(!gh_scene_dynamic_room_quit_0012ecf0(&dynamic)&&!dynamic.allocation_count);
 for(unsigned i=0;i<3;i++)for(unsigned j=0;j<9;j++)C(!((gh_ol21_state*)floats[i]->initialization)->quads[j]);
 /* The live transition marks the original EM14 before physical retirement.
  * A bad placement must fail before detaching any hit area or solid. */
 gh_audio_registry *registry=NULL;gh_se_mix mix;gh_se_voice_engine *voices=NULL;max_align_t silent_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output*)&silent_output,&mix,&voices));
 gh_enemy_death_mark mark={0};const size_t mark_heap=gh_heap_used(heap);
 live.enemy202->entry.request.appearance=22;
 C(gh_enemy_death_mark_00312708(&mark,s->enemies,participant_handle,voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x312748&&!mark.stage&&mark_heap==gh_heap_used(heap));
 live.enemy202->entry.request.appearance=23;
 C(!gh_enemy_death_mark_00312708(&mark,s->enemies,participant_handle,voices,&pc)&&mark.stage==3&&(u32(participant->view.bytes+0x250)&0x80000002u)==0x80000002u);
 const uint64_t marked=hash(participant->view.bytes,participant->view.size);
 C(!gh_enemy_death_mark_00312708(&mark,s->enemies,participant_handle,voices,&pc)&&hash(participant->view.bytes,participant->view.size)==marked);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 init->active_camera=prior_camera;gh_scene_nearcheck_release(&navigation);C(!gh_enemy_ems_release_native(&s->enemies,&pc)&&!s->enemies);C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);free(language_core);
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory)&&!release_stage2_room_init(s)&&!s->r608_work.pointer&&!s->r608_stage&&!s->r608_frontier);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_player_factory_release_prefix(&s->player_factory)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<11;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R608 flags%08X actual13OMS+trueEM14Entry/SetEnd68:4/100room+400OM+100enemyMove/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0xc0000000u);free(elf);gh_disc_close(d);return 0;}
