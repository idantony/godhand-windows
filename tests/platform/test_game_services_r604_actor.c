#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_dynamic_corners.h"
#include "enemy_se_banks.h"
#include "game_scene_dynamic_geometry.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R604soft line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;gh_room_pack_status pack;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->pack=gh_game_room_pack_load_0031cc48(&c->s->room_pack,0x604);if(!c->pack)c->e=gh_room_module_load_002be708(&c->s->module,0x604);if(!c->pack&&!c->e){gh_bundle room;C(!gh_game_room_pack_bundle(&c->s->room_pack,&room));gh_sound_scene_status audio=gh_sound_scene_initialize_002cabe8(c->s->b.sound_scene,&room,c->s->b.work,c->s->b.assets->dvd,c->s->b.assets->heap,c->s->scenario_threads);if(audio)fprintf(stderr,"R604 audio init%d pc%X\n",audio,c->s->b.sound_scene->frontier);C(!audio&&c->s->b.sound_scene->ready);}c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static gh_door_status null_aux(void*context,uint32_t address,uint32_t*pc){gh_game_services*s=context;unsigned offset=address==0x12ac60?0x698:address==0x12b9f0?0x6a0:0;C(offset&&s->title_player.ready&&!u32(s->title_player.view.bytes+offset));*pc=0;return GH_DOOR_OK;}

#include "r604_jump_sound_fixture.inc"
static gh_actor_motion_status active_real_sound(void*context,const gh_motion_sound_request*r,uint32_t*handle,uint32_t*pc){
 r604_check_jump_sound(context,r);
 fprintf(stderr,"R604 CUE bank%d prog%d args%u,%u part%d\n",r->bank,r->program,r->argument7,r->argument8,r->part?(int)(r->part-r->model->parts):-1);
 gh_actor_motion_status e=gh_actor_attached_sound_motion(context,r,handle,pc);fprintf(stderr,"R604 CUE result%d handle%u pc%X\n",e,*handle,*pc);return e;
}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags,int real_sound,int close_side){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r604.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==20);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x604,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x604,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x604,.phase569=2,.canonical_rate574=1};w32((uint8_t*)&work+0x5e4,0x20000000);gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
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
 const unsigned kinds[]={0x34f,0x309,0x325,0x3ae,0x3da,0x3dc,0x42b,0x42c,0x225,0x209};const char*paths[]={"om/om4f.dat","om/om09.dat","om/om25.dat","om/omae.dat","om/omda.dat","om/omdc.dat","ol/ol2b.dat","ol/ol2c.dat","em/em25.dat","em/em09.dat"};uint8_t*files[10];
 for(unsigned i=0;i<10;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(i>=8?local:global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(i>=8?local:global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=s->scene_buffer_a,*emitters=s->scene_buffer_b;gh_game_effects*effects=&s->effects;C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));s->b.camera_envelope=&envelope;gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,20));
 unsigned entered=0;for(unsigned i=0;i<20;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==++entered);}C(entered==20);s->objects=global;s->room_objects=local;





 /* All20 true OMS include Zippo42C, arm42B and
  * two live3AE native206 effects and both actual casket models. */
 gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_audio_registry*audio_registry;gh_sound_control sound={0};
 C(!gh_audio_registry_create(&audio_registry));gh_audio_status audio_status=gh_audio_startup_load(audio_registry,disc);C(!audio_status);gh_voice_status sound_status=gh_sound_control_from_startup(&sound,disc,audio_registry);C(!sound_status);s->b.sound_control=&sound;
 C(!u32(s->title_player.view.bytes+0x6a8));s->player_weapon=(gh_event_weapon_slot){.known=1};
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;
 gh_sound_scene sound_scene={0};gh_se_mix mix;gh_se_voice_engine*voices;max_align_t unused_output;
 C(!gh_sound_scene_from_startup(&sound_scene,&sound,audio_registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio_registry,(gh_audio_output*)&unused_output,&mix,&voices));s->b.sound_scene=&sound_scene;s->b.voices=voices;s->b.audio_registry=audio_registry;
 gh_enemy_se_banks*enemy_banks;const gh_enemy_se_bindings enemy_bank_bindings={.control=&sound,.registry=audio_registry,.disc=disc,.dvd=&dvd,.default_heap=heap,.room_heap=heap,.voices=voices};C(!gh_enemy_se_banks_from_startup(&enemy_bank_bindings,&enemy_banks));int32_t no_se_slot=0;C(!gh_enemy_se_request_002cb278(enemy_banks,&work,0x204,&no_se_slot)&&no_se_slot==-1);
 s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 s->room_pack=(gh_room_pack){.dvd=&dvd,.heap=heap,.threads=s->scenario_threads};loader lc={.s=s};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<64;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.pack&&!lc.e&&s->module.room==0x604&&s->module.init_offset==0x1a0&&s->module.move_offset==0x2c0&&s->module.end_offset==0x350&&!running(s));
 const size_t before=gh_heap_used(heap);work.room=0x607;C(room_r604_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r604_work.pointer);work.room=0x604;
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements em={0};uint8_t stop=0;em.stop_flag=&stop;int loaded;
 C(!gh_em_scene_load_native_00294b98(&em,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==10);
 for(unsigned i=1;i<10;i++)s->room_state.active[0xc+i*24+0x14]=1;
 gh_motion_ik_globals ik={0};gh_enemy_node_names nodes={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_enemy_node_names_from_elf(&nodes,elf,elf_size));
 uint8_t scenario=0;gh_frame_random preload_random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
 size_t language_size;uint8_t*language_core=load(disc,"etc/core_usa.bin",&language_size);gh_bundle language_bundle;gh_bundle_entry idd;
 C(!gh_bundle_open(language_core,language_size,&language_bundle)&&!gh_id_find_language_data(&language_bundle,&idd));
 gh_id_state*ids=calloc(1,sizeof(*ids));gh_id_runtime*id_runtime;gh_game_cockpit*cockpit;
 C(ids&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,s->b.save));
 gh_enemy_actor_bindings actor_bindings={.entry={.init=init,.pools=&s->pools,.global_objects=global,.room_objects=local,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=s->b.save,.scenario14=&scenario,.factory_serial=&serial,.effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_size},
 .cockpit=cockpit,.ik=&ik,.actors=&s->scene_tables,.atan_coeff=envelope.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,.node_names=&nodes,.shapes=shapes,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&s->r100.collision};
 actor_bindings.entry.banks=enemy_banks;gh_enemy_ems_bindings eb={.actor=actor_bindings};gh_em_resource_bindings rb={.em=&em,.room=&s->room_state,.room_objects=local,.work=&work,.scenario14=&scenario,.frame_random=&preload_random,.save=s->b.save,.elf=elf,.elf_bytes=elf_size};
 gh_em_resource_prefix prefix={0};int detail;C(!gh_em_resources_00294ca0(&prefix,&rb)&&prefix.stage==9&&prefix.prefix_complete&&prefix.spawn_cursor==10&&prefix.live_count==1);
 C(!gh_enemy_ems_spawn_00294ca0(&s->enemies,&prefix,&s->room_state,&eb,&pc,&detail)&&s->enemies);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x604,1));
 C(!room_r604_init(s,&pc)&&!pc&&s->r604_stage==18&&s->r604_release_cursor==3&&running(s)==((flags&0x40000000u)?1:2)&&s->scenario_exit.call==room_r604_exit&&u32(s->scenario_scalar+0xec)==0x350);
 for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+i;const gh_actor_part*part;C(o->source.type==0x34f&&o->view.bytes[0x762]==1&&o->view.bytes[0x761]==i&&!gh_actor_model_part_at(&o->initialization->model,0,&part)&&u32(part->bytes+0x100)==(i?0xbfc90fdbu:0xbf860a92u));}
 gh_om_object*casket=NULL;C(!room_r206_find(s,"CasketG",0x3dc,&casket,&pc)&&casket&&u32(casket->view.bytes+0x560)==0x3d0);C(!room_r206_find(s,"CasketR",0x3da,&casket,&pc)&&casket&&u32(casket->view.bytes+0x560)==0xa3a);
 gh_om_object*real_arm=NULL;C(!room_r206_find(s,"arm",0x42b,&real_arm,&pc)&&real_arm&&gh_ol2b_registered_owner(&real_arm->initialization->model,NULL)==real_arm);int arm_state=-1;C(!gh_ol2b_get_state_00180688(real_arm,&arm_state,&pc)&&!arm_state);
 C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r604_frontier&&s->r604_set.stage==2);
 gh_game_title_player*participant=NULL;uint32_t participant_handle;gh_enemy_ems_live live;C(!gh_enemy_manager_get_00290868(init,0,&participant)&&participant&&!gh_enemy_ems_handle_for_actor(s->enemies,participant,&participant_handle)&&participant_handle&&!gh_enemy_ems_live_at(s->enemies,participant_handle,&live)&&live.enemy202&&live.enemy202->final.complete);
 const gh_actor_model*model=gh_enemy_ems_cem00_take_model(s->enemies,&participant->view);C(model&&gh_enemy225_is_r604_entry(&live.enemy202->request,0x604)&&live.enemy202->entry.initialize.model.occurrence==2&&u32(participant->view.bytes+0x110)==0x3f99999a&&participant->view.bytes[0x17c1]&&!participant->view.bytes[0x622]&&u32(participant->view.bytes+0x560)==0xa23&&(u32(participant->view.bytes+0x16d4)&0x1000));
 unsigned expected_hp=1500;if(!(u32(save+0x14)&0x4000000u)){if(!save[0x1f])expected_hp=1200;else if(save[0x1f]==2)expected_hp=1520;}C((u32(participant->view.bytes+0x548)&65535)==expected_hp&&(u32(participant->view.bytes+0x548)>>16)==expected_hp);
 C(live.enemy202->motion.motion.motion.offset==u32(live.enemy202->entry.resource.bytes+0x98)&&live.enemy202->motion.motion.sequence_offset==u32(live.enemy202->entry.resource.bytes+0x9c));
 mt=init->random;const uint64_t participant_hash=hash(participant->view.bytes,participant->view.size);const size_t entry_heap=gh_heap_used(heap);gh_actor_model copied=*model;C(gh_enemy_set_no_lost_00274140(&copied,&pc)==GH_ACTOR_MODEL_ARGUMENT&&pc==0x274140&&hash(participant->view.bytes,participant->view.size)==participant_hash);
 live.enemy202->entry.resource.source.generation++;C(gh_enemy_set_no_lost_00274140(model,&pc)==GH_ACTOR_MODEL_ARGUMENT&&hash(participant->view.bytes,participant->view.size)==participant_hash);live.enemy202->entry.resource.source.generation--;C(!gh_enemy_set_no_lost_00274140(model,&pc)&&!pc&&hash(participant->view.bytes,participant->view.size)==participant_hash&&gh_heap_used(heap)==entry_heap&&!memcmp(&mt,&init->random,sizeof(mt)));
 for(unsigned n=0;n<8;n++){gh_enemy_request wrong=live.enemy202->request;uint16_t target=0x604;if(!n)wrong.entry_number=1;if(n==1)wrong.flags|=0x80000000u;if(n==2)wrong.dependency_kind=0x201;if(n==3)wrong.dependency_flags=1;if(n==4)target=0x608;if(n==5)wrong.object_kind=0x224;if(n==6)wrong.appearance=1;if(n==7)wrong.flags^=2;C(!gh_enemy225_is_r604_entry(&wrong,target));}
 const uint32_t original_counter=u32(s->r604_work.pointer);const size_t completed=gh_heap_used(heap);const uint8_t saved_serial=serial;
 /* Room Move and the separate878 task remain independently scheduled.
  * The true area collision later resumes878 to its exact next callee. */
 for(unsigned i=0;i<100;i++)C(!room_r604_init(s,&pc)&&!room_r604_move(s,&pc)&&!room_r604_exit(s,&pc)&&!s->r604_frontier&&u32(s->r604_work.pointer)==original_counter&&gh_heap_used(heap)==completed&&serial==saved_serial&&!memcmp(&mt,&init->random,sizeof(mt)));
 w32((uint8_t*)&work+0x5ec,u32((uint8_t*)&work+0x5ec)|0x20000000u);C(!room_r604_move(s,&pc)&&u32(s->r604_work.pointer)==original_counter);w32((uint8_t*)&work+0x5ec,u32((uint8_t*)&work+0x5ec)&~0x20000000u);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_object_opacity_environment opacity={init,&camera,&s->title_player.view,1};const float rate=1;gh_om_frame_runtime moving={.init=init,.context=s,.break_effect=om_break_effect,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables};
 gh_scene_nearcheck navigation={0};gh_bundle_entry pfd;C(!gh_bundle_find(&room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
 gh_enemy202_move actor_move={0};C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&opacity));
 gh_actor_motion_status moved=gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size);fprintf(stderr,"R604 firstMove%d pc%X stage%u state%X sample%X\n",moved,actor_move.frontier,actor_move.stage,u32(participant->view.bytes+0x2f4),u32(participant->view.bytes+0x440));C(!moved&&actor_move.original_returned);
 for(unsigned n=1;n<100;n++){actor_move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&opacity));moved=gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size);if(moved)fprintf(stderr,"R604 Move%u error%d pc%X state%X\n",n,moved,actor_move.frontier,u32(participant->view.bytes+0x2f4));C(!moved&&actor_move.original_returned&&!memcmp(&mt,&init->random,sizeof(mt)));}
 C(u32(participant->view.bytes+0x2f4)==0x10100&&live.enemy202->motion.motion.motion.offset==u32(live.enemy202->entry.resource.bytes+0x98)&&live.enemy202->motion.motion.sequence_offset==u32(live.enemy202->entry.resource.bytes+0x9c));
 for(unsigned n=0;n<20;n++){gh_om_object*o=s->om_factory.objects+n;const int box=o->source.type==0x3da||o->source.type==0x3dc;
  if(!box&&o->source.type!=0x3ae&&o->source.type!=0x42c)continue;
  gh_om_frame_state f={0};gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=o->source.type==0x42c?0x180fd0:box?0x1c0378:0x1c9860};
  if(box){
   gh_om_frame_state rejected={0};uint8_t*id=o->view.bytes+0x560;uint32_t saved=u32(id);
   w32(id,saved==0x3d0?0xa3a:0x3d0);
   C(!gh_om_frame_bind_environment(&rejected,&opacity)&&!gh_om_frame_bind_runtime(&rejected,&moving));
   C(gh_om_frame_move(&rejected,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_ARGUMENT&&pc==0x30f15c);
   w32(id,saved);
  }
  C(!gh_om_frame_bind_environment(&f,&opacity)&&!gh_om_frame_bind_runtime(&f,&moving));for(unsigned i=0;i<3;i++){if(i)C(!gh_om_frame_next_call(&f));
   gh_object_step_status e=gh_om_frame_move(&f,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(e||!f.complete||memcmp(&mt,&init->random,sizeof(mt)))
    fprintf(stderr,"R604 Move%X tick%u e%d pc%X phase%u MT%d\n",o->source.type,i,e,pc,f.phase,memcmp(&mt,&init->random,sizeof(mt)));
   C(!e&&f.complete&&!memcmp(&mt,&init->random,sizeof(mt)));
   if(box&&i==2)C(s->om_break_effect.complete&&!s->om_break_effect_owner&&s->om_break_effect.request.index==0x1b);
  }
 }
 /* Phase2 is a different original branch: refuse it rather than widening
  * the recovered phase0/1 waiting loop. This mutation is a negative only. */
 const uint8_t prior_phase=participant->view.bytes[0x2f6];participant->view.bytes[0x2f6]=2;actor_move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&opacity));C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x210a58&&!memcmp(&mt,&init->random,sizeof(mt)));participant->view.bytes[0x2f6]=prior_phase;
 gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&!room_action_jump_unit(s,jump.bytes,&checked,&pc)&&checked.bytes==jump.bytes);
 gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_stage2_action_offer(s,&q,&pc));uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);
 const unsigned arrivals[]={2,4};for(unsigned i=0;i<2;i++){gh_at_native_unit u;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,arrivals[i],&u)&&u.bytes&&u.bytes[0x7a]==1);q.unit=u;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);}
 /* Advance878 before testing the separate door branch: original Door.begin
  * suspends scenario tasks, so a request cannot be used to hide this stop. */
 for(unsigned n=0;n<100;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r604_frontier&&!memcmp(&mt,&init->random,sizeof(mt))&&gh_heap_used(heap)==completed);
 C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_OK&&!pc);
 gh_dynamic_corner_tables corners={0};C(!gh_dynamic_corners_from_elf(&corners,elf,elf_size)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff)&&!gh_scene_dynamic_step_0012e840(&dynamic,&corners,&work,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_game_motion_camera motion_camera={0};gh_camera_follow follow={0};gh_display_state entrance_display={0};
 C(!gh_display_state_from_elf(&entrance_display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&entrance_display,1,0xffff));
 C(!gh_game_camera_bind_default_00139db8(&follow,&camera,init,&s->title_player.view,&work,elf,elf_size,&pc));s->b.camera_follow=&follow;s->b.motion_camera=&motion_camera;s->b.display=&entrance_display;
 const gh_camera_projection_display projection={&entrance_display.screen_width,&entrance_display.screen_height_bits,&entrance_display.pixel_aspect_bits,&entrance_display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_at_native_unit encounter_area;float center[3];C(!gh_scene_at_find_id_002c3118(&s->scene_at,2,&encounter_area)&&encounter_area.bytes&&!gh_scene_at_center_002c0e78(encounter_area,center));memcpy(s->title_player.view.alias_f0,center,12);
 int at_return;gh_scene_at_status at_status=gh_scene_at_step_native_002c1618(&s->scene_at,&s->scene_tables,&s->title_player.view,&work,NULL,&at_return,&pc);fprintf(stderr,"R604 realAT%d pc%X area2=%X kind%u mask%X center%.9g,%.9g,%.9g\n",at_status,pc,u32(encounter_area.bytes+0x50),encounter_area.bytes[0x35],encounter_area.bytes[0x3b],center[0],center[1],center[2]);
 C(!at_status&&!pc&&(u32(encounter_area.bytes+0x50)&0x80000000u));
 C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);fprintf(stderr,"R604 afterArea pc%X depth%u cameraFrames%u mode%u\n",s->r604_frontier,s->scenario_scalar[0xe8],motion_camera.motion.frames,init->camera.mode);C(!s->r604_frontier&&s->scenario_scalar[0xe8]==1&&motion_camera.motion.frames==90&&init->active_camera==&motion_camera.identity&&sound.bgm_state_13c==1);
 unsigned entrance_frames=0;
 C((u32((uint8_t*)&work+0x5d8)&0x2000000u)&&(u32(s->title_player.view.bytes+0x250)&0x8000u)&&!(u32(participant->view.bytes+0x250)&0x8000u)&&!u32(participant->view.bytes+0x16c0));
 while(s->scenario_scalar[0xe8]&&entrance_frames++<100){
  C(!gh_game_motion_camera_move_00138600(&motion_camera,init,&work,&projection,&pc));
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);if(s->r604_frontier)fprintf(stderr,"R604 entranceTick%u pc%X depth%u\n",entrance_frames,s->r604_frontier,s->scenario_scalar[0xe8]);C(!s->r604_frontier);
  if(entrance_frames==14)C(!u32(participant->view.bytes+0x16c0));
  if(entrance_frames==15)C(u32(participant->view.bytes+0x16c0)==0x497423feu&&s->scenario_scalar[0xe8]==1);
  if(entrance_frames==88)C(s->scenario_scalar[0xe8]==1);
 }
 C(entrance_frames==89&&!s->scenario_scalar[0xe8]&&!(s->scenario.flags&1)&&!(u32((uint8_t*)&work+0x5d8)&0x2000000u)&&!(u32(s->title_player.view.bytes+0x250)&0x8000u)&&!(u32(participant->view.bytes+0x250)&0x8000u)&&init->active_camera==&init->camera&&init->camera.mode==1);
 C(u32(participant->view.bytes+0x16b0)==0xbd8f5c29u&&u32(participant->view.bytes+0x16b4)==0xc0c66666u&&u32(participant->view.bytes+0x16b8)==0xc3283333u&&u32(participant->view.bytes+0x16c0)==0x497423feu&&u32(participant->view.bytes+0x16c4)==2);
 /* Verify the original bounded slot counter without altering the live poll's
  * saved maximum: restore canonical save bytes before resuming the task. */
 uint8_t old_slots=save[0x156],old_items[6];memcpy(old_items,save+0xa8,6);save[0x156]=7;memcpy(save+0xa8,(uint8_t[]){1,0,2,0,1,1},6);unsigned item_count=99;C(!room_script_god_item_num(s,&item_count,&pc)&&item_count==4);save[0x156]=old_slots;memcpy(save+0xa8,old_items,6);
 C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_OK&&!pc);
 for(unsigned i=0;i<100;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r604_frontier&&!s->scenario_scalar[0xe8]&&!memcmp(&mt,&init->random,sizeof(mt))&&gh_heap_used(heap)==completed);


 /* Continue the real post-endSoft actor, without synthetic mode/HP/rank. */
 r604_jump_sound_checked=0;r604_jump_sound_enabled=real_sound;r604_jump_sound_disc=disc;
 if(real_sound){memcpy(s->title_player.view.bytes+0x630,s->title_player.view.alias_f0,12);w32((uint8_t*)&work+0x5e4,0);int32_t slot204=-1;C(!gh_enemy_se_request_002cb278(enemy_banks,&work,0x204,&slot204)&&slot204==1);int ready=0;for(unsigned i=0;i<16&&!ready;i++)C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(enemy_banks)&&!gh_enemy_se_ready_002cb778(enemy_banks,1,&ready));C(ready);}
 C(!actor_sound_prepare(s,&s->enemy_sound,&pc)&&s->enemy_sound.bound);live.enemy202->motion.motion.b.sound=active_real_sound;live.enemy202->motion.motion.b.sound_context=&s->enemy_sound;
 const size_t active_completed=gh_heap_used(heap);gh_game_mt active_seed=init->random;unsigned active_frames=0;int near_placed=0,near_returned=0,idle_seen=0,idle_turn_seen=0,creep_seen=0,checked_idle_retry=0,checked_turn_retry=0;int checked_arrival_retry=0;unsigned fall_binds=0,land_binds=0,root_births=0;size_t previous_motion=live.enemy202->motion.motion.motion.offset;int checked_jump_receipt=0,checked_landing_retry=0;
 gh_player_target_bindings targets=gh_game_services_scene_targets(s);
 /* The genuine entry draw is retained even when the destination certificate
  * refuses an altered mode. Restore the producer and retry the SAME cursor. */
 const uint32_t real_mode=u32(participant->view.bytes+0x16c4);C(real_mode==2);w32(participant->view.bytes+0x16c4,1);
 actor_move=(gh_enemy202_move){0};actor_move.enemies=s->enemies;actor_move.projectile_factory=&s->om_factory;
 C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&opacity)&&!gh_enemy202_move_bind_room_state(&actor_move,&s->room_state)&&!gh_enemy202_move_bind_targets(&actor_move,&targets)&&!gh_enemy202_move_bind_player_aux_698(&actor_move,NULL)&&!gh_enemy202_move_bind_impact(&actor_move,&fx));
 C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x2705d8&&actor_move.substate67_stage==93&&u32(participant->view.bytes+0x2f4)==0x20100);
 gh_game_mt one_draw=active_seed;uint32_t ignored;C(!gh_game_mt_next_0030f348(&one_draw,&ignored)&&!memcmp(&one_draw,&init->random,sizeof(one_draw)));const uint64_t rejected=hash(participant->view.bytes,participant->view.size);
 for(unsigned i=0;i<2;i++)C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x210a58&&hash(participant->view.bytes,participant->view.size)==rejected&&!memcmp(&one_draw,&init->random,sizeof(one_draw))&&gh_heap_used(heap)==active_completed);
 w32(participant->view.bytes+0x16c4,real_mode);
 live.enemy202->entry.resource.source.generation++;const uint64_t stale=hash(participant->view.bytes,participant->view.size);
 C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x210a58&&hash(participant->view.bytes,participant->view.size)==stale&&!memcmp(&one_draw,&init->random,sizeof(one_draw)));live.enemy202->entry.resource.source.generation--;
 const uint32_t no_lost=u32(participant->view.bytes+0x16d4);w32(participant->view.bytes+0x16d4,no_lost&~0x1000u);const uint64_t lost=hash(participant->view.bytes,participant->view.size);
 C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x210a58&&hash(participant->view.bytes,participant->view.size)==lost&&!memcmp(&one_draw,&init->random,sizeof(one_draw)));w32(participant->view.bytes+0x16d4,no_lost);
 C(!live.enemy202->timers.room_weapon_handle);live.enemy202->timers.room_weapon_handle=0xffffffffu;const uint64_t wrong_weapon=hash(participant->view.bytes,participant->view.size);
 C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x210a58&&hash(participant->view.bytes,participant->view.size)==wrong_weapon&&!memcmp(&one_draw,&init->random,sizeof(one_draw)));live.enemy202->timers.room_weapon_handle=0;
 C(!gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)&&actor_move.original_returned&&u32(participant->view.bytes+0x2f4)==0x1300&&!memcmp(&one_draw,&init->random,sizeof(one_draw)));
 active_frames=1;
 for(;active_frames<300;active_frames++){
  if(close_side&&!near_placed&&u32(participant->view.bytes+0x2f4)==0x11300&&*(float*)(participant->view.alias_f0+4)<-5){
   const float offset=close_side>0?1.75f:-1.75f;gh_scene_ray_request ray={.mask=7,.segmented=1};memcpy(ray.from,participant->view.alias_f0,12);memcpy(ray.to,ray.from,12);ray.to[0]+=offset;ray.from[1]+=.5f;ray.to[1]+=.5f;ray.from[3]=ray.to[3]=1;int hit=-1;uint32_t point=0;C(!gh_scene_ray_query_00131e10(&s->scene_tables,&ray,&hit,&point)&&!hit);
   memcpy(s->title_player.view.alias_f0,participant->view.alias_f0,12);*(float*)s->title_player.view.alias_f0+=offset;memcpy(s->title_player.view.bytes+0x630,s->title_player.view.alias_f0,12);float yaw;C(!gh_game_angle_001f8180(-offset,0,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&point));memcpy(s->title_player.view.bytes+0x104,&yaw,4);near_placed=1;
   C(!u32((uint8_t*)&work+0x5e4)&&!u32(participant->view.bytes+0x16d8));fprintf(stderr,"R604 NEAR side%d frame%u actor%.6f,%.6f,%.6f hero%.6f,%.6f,%.6f yaw%.6f\n",close_side,active_frames,*(float*)participant->view.alias_f0,*(float*)(participant->view.alias_f0+4),*(float*)(participant->view.alias_f0+8),*(float*)s->title_player.view.alias_f0,*(float*)(s->title_player.view.alias_f0+4),*(float*)(s->title_player.view.alias_f0+8),yaw);
  }
  w32((uint8_t*)&work+0x210,active_frames);
  actor_move=(gh_enemy202_move){0};actor_move.enemies=s->enemies;actor_move.projectile_factory=&s->om_factory;
  C(!gh_enemy202_move_bind_navigation(&actor_move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&actor_move,&s->scene_at,&room)&&!gh_enemy202_move_bind_opacity(&actor_move,&opacity)&&!gh_enemy202_move_bind_room_state(&actor_move,&s->room_state)&&!gh_enemy202_move_bind_targets(&actor_move,&targets)&&!gh_enemy202_move_bind_player_aux_698(&actor_move,NULL)&&!gh_enemy202_move_bind_impact(&actor_move,&fx));
  gh_actor_motion*m=&live.enemy202->motion.motion;
  if(!checked_jump_receipt&&u32(participant->view.bytes+0x2f4)==0x17500u){
   C(m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==3&&!m->original_call.flags);
   m->original_call.release_previous=0;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x240548);
   const uint64_t rejected_jump=hash(participant->view.bytes,participant->view.size);gh_game_mt jump_rng=init->random;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x240548&&hash(participant->view.bytes,participant->view.size)==rejected_jump&&!memcmp(&jump_rng,&init->random,sizeof(jump_rng)));
   m->original_call.release_previous=1;participant->view.bytes[0x2f6]=3;const uint64_t wrong_phase=hash(participant->view.bytes,participant->view.size);
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x240548&&hash(participant->view.bytes,participant->view.size)==wrong_phase&&!memcmp(&jump_rng,&init->random,sizeof(jump_rng)));participant->view.bytes[0x2f6]=1;live.enemy202->entry.resource.source.generation++;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x240548&&hash(participant->view.bytes,participant->view.size)==rejected_jump&&!memcmp(&jump_rng,&init->random,sizeof(jump_rng)));live.enemy202->entry.resource.source.generation--;checked_jump_receipt=1;
  }
  if(!checked_landing_retry&&u32(participant->view.bytes+0x2f4)==0x27500u){
   actor_move.impact_bindings.storage.effects=NULL;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x306528&&actor_move.substate67_stage==9&&u32(participant->view.bytes+0x2f4)==0x37500u&&!actor_move.death_effect_create.active);
   C(m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==3&&m->motion.offset==u32(live.enemy202->entry.resource.bytes+0x10c)&&m->sequence_offset==u32(live.enemy202->entry.resource.bytes+0x110));
   gh_game_mt landing_rng=init->random;actor_move.impact_bindings.storage.effects=effects;C(!participant->view.bytes[0x3b8]);participant->view.bytes[0x3b8]=1;const uint64_t bad_part=hash(participant->view.bytes,participant->view.size);
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x14fb48&&hash(participant->view.bytes,participant->view.size)==bad_part&&!memcmp(&landing_rng,&init->random,sizeof(landing_rng)));participant->view.bytes[0x3b8]=0;
   const uint64_t stale_landing=hash(participant->view.bytes,participant->view.size);live.enemy202->entry.resource.source.generation++;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x240548&&hash(participant->view.bytes,participant->view.size)==stale_landing&&!memcmp(&landing_rng,&init->random,sizeof(landing_rng)));live.enemy202->entry.resource.source.generation--;checked_landing_retry=1;
  }
  if(real_sound&&!close_side&&active_frames==89){
   const uint32_t lost=u32(participant->view.bytes+0x16d4);w32(participant->view.bytes+0x16d4,lost&~0x1000u);
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x218c48);
   const uint64_t paused=hash(participant->view.bytes,participant->view.size);const gh_game_mt random=init->random;
   C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x218c48&&paused==hash(participant->view.bytes,participant->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
   w32(participant->view.bytes+0x16d4,lost);checked_arrival_retry=1;
  }
  if(close_side&&near_placed&&!checked_idle_retry&&!u32(participant->view.bytes+0x2f4)){
   const uint32_t lost=u32(participant->view.bytes+0x16d4),home=u32(participant->view.bytes+0x16c4);const uint8_t release=m->original_call.release_previous;
   for(unsigned bad=0;bad<4;bad++){
    if(bad==0)w32(participant->view.bytes+0x16d4,lost&~0x1000u);
    if(bad==1)live.enemy202->entry.resource.source.generation++;
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)w32(participant->view.bytes+0x16c4,1);
    C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x211c08);
    const uint64_t paused=hash(participant->view.bytes,participant->view.size);const gh_game_mt random=init->random;
    C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x211c08&&paused==hash(participant->view.bytes,participant->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
    if(bad==0)w32(participant->view.bytes+0x16d4,u32(participant->view.bytes+0x16d4)|(lost&0x1000u));if(bad==3)w32(participant->view.bytes+0x16c4,home);m->original_call.release_previous=release;if(bad==1)live.enemy202->entry.resource.source.generation--;
   }
   checked_idle_retry=1;
  }
  if(close_side&&near_placed&&!checked_turn_retry&&(u32(participant->view.bytes+0x2f4)&0xffff)==0x800){
   const uint8_t variant=participant->view.bytes[0x2f7],release=m->original_call.release_previous;
   for(unsigned bad=0;bad<3;bad++){
    if(!bad)participant->view.bytes[0x2f7]=2;
    if(bad==1)live.enemy202->entry.resource.source.generation++;
    if(bad==2)m->original_call.release_previous=0;
    C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x214298);
    const uint64_t paused=hash(participant->view.bytes,participant->view.size);const gh_game_mt random=init->random;
    C(gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&actor_move.frontier==0x214298&&paused==hash(participant->view.bytes,participant->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
    participant->view.bytes[0x2f7]=variant;if(bad==1)live.enemy202->entry.resource.source.generation--;m->original_call.release_previous=release;
   }
   checked_turn_retry=1;
  }
  moved=gh_enemy202_move_00208be0(&actor_move,live.enemy202,&s->title_player.view,elf,elf_size);
  if(moved){fprintf(stderr,"R604 ACTIVE frame%u error%d pc%X stage%u ai%X sub%u state%X sample%X mot%zX seq%zX pos%f,%f,%f timer%X flags%X,%X\n",active_frames,moved,actor_move.frontier,actor_move.stage,actor_move.pending_ai_pc,actor_move.substate67_stage,u32(participant->view.bytes+0x2f4),u32(participant->view.bytes+0x440),live.enemy202->motion.motion.motion.offset,live.enemy202->motion.motion.sequence_offset,*(float*)participant->view.alias_f0,*(float*)(participant->view.alias_f0+4),*(float*)(participant->view.alias_f0+8),u32(participant->view.bytes+0x16c0),u32(participant->view.bytes+0x16d0),u32(participant->view.bytes+0x16d4));fprintf(stderr,"R604 FX flags%X count%u\n",u32(participant->view.bytes+0x3ac)&65535,u32(participant->view.bytes+0x3ac)>>16);for(unsigned j=0;j<(u32(participant->view.bytes+0x3ac)>>16)&&j<8;j++){const uint8_t*r=participant->view.bytes+0x3b0+12*j;fprintf(stderr,"R604 FX%u",j);for(unsigned k=0;k<12;k++)fprintf(stderr," %02X",r[k]);fputc('\n',stderr);}break;}
  C(actor_move.original_returned);
  if(close_side&&near_placed){
   if(actor_move.pending_ai_pc==0x218c48&&!u32(participant->view.bytes+0x16c0)&&!u32(participant->view.bytes+0x2f4))near_returned=1;
   if(actor_move.pending_ai_pc==0x211c08){C(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==10&&!m->flags);
    if(m->motion.offset==u32(live.enemy202->entry.resource.bytes+0x98))idle_seen=1;
    if(m->motion.offset==u32(live.enemy202->entry.resource.bytes+0xb0))idle_turn_seen=1;
   }
   if(actor_move.pending_ai_pc==0x214298){C(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&!m->flags&&
    ((m->motion.offset==u32(live.enemy202->entry.resource.bytes+0xdc)&&m->sequence_offset==u32(live.enemy202->entry.resource.bytes+0xe0))||
     (m->motion.offset==u32(live.enemy202->entry.resource.bytes+0xe4)&&m->sequence_offset==u32(live.enemy202->entry.resource.bytes+0xe8))));idle_turn_seen|=m->motion.offset==u32(live.enemy202->entry.resource.bytes+0xdc)?1:2;}
   if(actor_move.pending_ai_pc==0x2130c8){C(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==10&&!m->flags&&m->motion.offset==u32(live.enemy202->entry.resource.bytes+0xb0)&&m->sequence_offset==u32(live.enemy202->entry.resource.bytes+0xb4));creep_seen=1;}
  }
  if(m->motion.offset!=previous_motion){
   if(m->motion.offset==u32(live.enemy202->entry.resource.bytes+0x104)){fall_binds++;C(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&!m->flags&&m->sequence_offset==u32(live.enemy202->entry.resource.bytes+0x108));const gh_hitarea_object*g=&live.enemy202->hitareas.units[5];C(live.enemy202->hitareas.created[5]&&(u32(g->bytes+0x44)>>16)==0x2e&&u32(g->bytes+0x4c)==1);}
   if(m->motion.offset==u32(live.enemy202->entry.resource.bytes+0x10c)){land_binds++;C(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&!m->flags);}
   previous_motion=m->motion.offset;
  }
  if(actor_move.death_effect_create.complete){const gh_effect_create_call*q=&actor_move.death_effect_create;C(q->request.bank==0x58&&q->request.index==2&&q->request.mode==-1&&q->request.selector==-1&&q->request.actor==&participant->view&&q->count==1&&q->configuration_death_part_zero==1);root_births++;}
 }
 unsigned active_draws=0;while(memcmp(&active_seed,&init->random,sizeof(active_seed))&&active_draws<32){uint32_t draw;C(!gh_game_mt_next_0030f348(&active_seed,&draw));active_draws++;}fprintf(stderr,"R604 ACTIVE draws%u\n",active_draws);fprintf(stderr,"R604 300-end state%X pos%.9g,%.9g,%.9g falls%u lands%u roots%u\n",u32(participant->view.bytes+0x2f4),*(float*)participant->view.alias_f0,*(float*)(participant->view.alias_f0+4),*(float*)(participant->view.alias_f0+8),fall_binds,land_binds,root_births);if(close_side||real_sound){fprintf(stderr,"R604 END side%d frame%u pc%X ai%X sub%u state%X draws%u near%d return%d idle%d turn%d creep%d retry%d turnretry%d\n",close_side,active_frames,actor_move.frontier,actor_move.pending_ai_pc,actor_move.substate67_stage,u32(participant->view.bytes+0x2f4),active_draws,near_placed,near_returned,idle_seen,idle_turn_seen,creep_seen,checked_idle_retry,checked_turn_retry);C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&fall_binds==1&&land_binds==1&&root_births==1&&checked_jump_receipt&&checked_landing_retry);
   /* Both close approaches take the second draw in 263EB4 (4449B0, stamp
  * 204). With these seeds they choose action 16, after different turns. */
   if (close_side) {
     C(near_placed && near_returned && idle_seen && checked_idle_retry && checked_turn_retry &&
       actor_move.frontier == 0x21fd50 && actor_move.pending_ai_pc == 0x21fd50 &&
       !actor_move.substate67_stage && u32(participant->view.bytes + 0x2f4) == 0x1600);
     C(active_frames == (close_side > 0 ? 96u : 89u) && active_draws == (close_side > 0 ? 11u : 9u) &&
       idle_turn_seen == (close_side > 0 ? 2 : 1) && creep_seen == (close_side > 0));
   } else
     C(active_frames == 91 && active_draws == 5 && checked_arrival_retry &&
       actor_move.frontier == 0x213710 && u32(participant->view.bytes + 0x2f4) == 0x600);
   const uint32_t boundary = actor_move.frontier;
   const uint64_t paused = hash(participant->view.bytes, participant->view.size);
   const gh_game_mt random = init->random;
   for (unsigned retry = 0; retry < 2; retry++)
     C(gh_enemy202_move_00208be0(&actor_move, live.enemy202, &s->title_player.view, elf, elf_size) ==
           GH_ACTOR_MOTION_UNSUPPORTED &&
       actor_move.frontier == boundary && paused == hash(participant->view.bytes, participant->view.size) &&
       !memcmp(&random, &init->random, sizeof(random)));}else C(active_frames==300&&!moved&&active_draws==7&&checked_jump_receipt&&checked_landing_retry&&fall_binds==6&&land_binds==5&&root_births==5);mt=init->random;
 C(!real_sound||r604_jump_sound_checked==1);
 C(gh_se_voice_active_nodes(voices)>=1);gh_se_voice_info cue;if(!close_side)C(!gh_se_voice_query(voices,1,&cue)&&cue.pending&&cue.bank==0&&(cue.program==182||cue.program==183));
 gh_menu_state menu={0};C(!gh_scene_message_initialize_002aea18(&s->scene_ui,&menu,&room,0));gh_display_state display={0};gh_screen_fade fade={0};C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_game_loop loop={.work=&work,.game_state={4}};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.messages=&s->scene_ui,.prepare=&s->prepare,.player=&s->title_player,.scene_step=&s->step,.fade=&fade,.display=&display,.external=null_aux,.context=s};C(!gh_game_door_from_elf(&s->door,elf,elf_size));gh_action_step_status action=gh_game_services_room_jump_action(s,&db,jump.bytes,&pc);fprintf(stderr,"R604 door action%d pc%x doorpc%x target%x point%u kind%u flags%u force%u fade%u\n",action,pc,s->door.frontier,s->door.target_room,s->door.point,s->door.kind,s->door.flags,s->door.force3a,fade.time);C(!action&&!pc&&s->door.target_room==0x602&&s->door.point==0&&s->door.kind==0&&s->door.flags==2&&!s->door.force3a&&fade.time==30);

 C(!gh_actor_attached_sound_abort(&s->enemy_sound));C(!gh_enemy_ems_release_native(&s->enemies,&pc));C(!gh_enemy_se_banks_destroy(enemy_banks));gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio_registry);C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);free(language_core);for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory)&&!release_stage2_room_init(s)&&!s->r604_work.pointer&&!s->r604_stage&&!s->r604_frontier);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_game_room_pack_release(&s->room_pack)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<10;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(core);free(s);
 printf("PASS R604 flags%08X actual20OMS+trueEM25/204 Entry/1500baseHP/scale1.2/NoLost/100room+100actor+100taskWait/A08-real75fall-land58:02-300actor/C1release-rootRetry/real6-7PCM/near-idle-turn-creep-to21A538-or-far213710/strict-owner-retries/R602Door/9EMS-isolated/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0x80000000u,0,0);check(d,elf,n,0xc0000000u,0,0);check(d,elf,n,0x80000000u,1,0);check(d,elf,n,0x80000000u,1,1);check(d,elf,n,0xc0000000u,1,-1);free(elf);gh_disc_close(d);return 0;}
