#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R607room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x607);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r607.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==14);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x607,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x607,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x607,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;C(!gh_core_save_system_init(s->b.save)&&!gh_core_save_game_init(s->b.save,&work));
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
 const unsigned kinds[]={0x420,0x309,0x310,0x325};const char*paths[]={"ol/ol20.dat","om/om09.dat","om/om10.dat","om/om25.dat"};uint8_t*files[4];
 for(unsigned i=0;i<4;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26070);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26070,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26070,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,14));
 for(unsigned i=0;i<14;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}



 const gh_game_mt mt=init->random;gh_game_mt expected_mt=mt;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&s->module.room==0x607&&s->module.init_offset==0x1a0&&s->module.move_offset==0x318&&s->module.end_offset==0x320&&!running(s));
 const size_t before=gh_heap_used(heap);work.room=0x606;C(room_r607_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r607_work.pointer);work.room=0x607;
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements em={0};uint8_t stop=0,scenario=0;em.stop_flag=&stop;int loaded;
 C(!gh_em_scene_load_native_00294b98(&em,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==11);
 /* Actual authored page, saved after all enemies died: construct its real
  * empty EMS owner through294CA0, never manufacture prefix completion. */
 for(unsigned i=0;i<11;i++)s->room_state.active[0xc+i*24+0x14]=1;
 gh_enemy_ems_bindings eb={.actor={.entry={.pools=&s->pools,.init=init,.work=&work,.room_objects=local,.global_objects=global},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE}};
 gh_em_resource_bindings rb={.em=&em,.room=&s->room_state,.room_objects=local,.work=&work,.scenario14=&scenario};gh_em_resource_prefix prefix={0};int detail;
 if(flags){
  C(room_r607_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2952d0&&s->r607_stage==1&&!s->r607_cursor);
  size_t held=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r607_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2952d0&&gh_heap_used(heap)==held&&!running(s));
  C(!gh_em_resources_00294ca0(&prefix,&rb)&&prefix.stage==9&&prefix.prefix_complete&&prefix.spawn_cursor==11&&!prefix.live_count);
  C(!gh_enemy_ems_spawn_00294ca0(&s->enemies,&prefix,&s->room_state,&eb,&pc,&detail)&&s->enemies);
  C(room_r607_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c29a0&&s->r607_stage==3&&s->r607_cursor==9&&s->r607_door_cursor==5&&!s->r607_spawn_phase&&!s->r607_set.stage&&!running(s));
  held=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r607_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c29a0&&gh_heap_used(heap)==held&&s->r607_cursor==9&&s->r607_door_cursor==5);
  C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x607,1)&&!room_r607_init(s,&pc)&&!pc&&s->r607_stage==8&&s->scenario_exit.call==room_r607_exit&&u32(s->scenario_scalar+0xec)==0x320);
  for(unsigned i=2;i<6;i++){gh_at_native_unit unit;C(!gh_scene_at_find_id_002c3118(&s->scene_at,i,&unit)&&unit.bytes&&!(unit.bytes[0x34]&1));}
  for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+i;C(o->source.type==0x420&&gh_ol20_registered_owner(&o->initialization->model,NULL)==o&&(u32(o->view.bytes+0x620)&3)==3);}
  const size_t completed=gh_heap_used(heap);const uint8_t saved_serial=serial;
  gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
  gh_object_opacity_environment opacity={init,&camera,&s->title_player.view,1};const float rate=1;gh_om_frame_runtime moving={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables};
  for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+i;gh_om_frame_state f={0};gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x17d560};C(!gh_om_frame_bind_environment(&f,&opacity)&&!gh_om_frame_bind_runtime(&f,&moving));for(unsigned n=0;n<100;n++){if(n)C(!gh_om_frame_next_call(&f));C(!gh_om_frame_move(&f,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&f.complete);}}
  for(unsigned i=0;i<100;i++)C(!room_r607_init(s,&pc)&&!room_r607_move(s,&pc)&&!room_r607_exit(s,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&gh_heap_used(heap)==completed&&serial==saved_serial&&!memcmp(&mt,&init->random,sizeof(mt))&&!running(s));
  gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&!room_action_jump_unit(s,jump.bytes,&checked,&pc)&&checked.bytes==jump.bytes);
  gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_stage2_action_offer(s,&q,&pc));
  uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);
  const unsigned arrivals[]={2,4,6};for(unsigned n=0;n<3;n++){gh_at_native_unit u;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,arrivals[n],&u)&&u.bytes&&u.bytes[0x7a]==1);q.unit=u;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);}
  gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.prepare=&s->prepare,.player=&s->title_player};gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,1,0,2,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==0x608&&door.point==0);
 }else{
   /* Fresh4A0 now executes its real MT&1 prefix. The fixture has
   * deliberately not initialized AT units: stop at native getCenterPos,
   * retain its selected side, and consume exactly ONE draw over retries. */
   uint32_t draw;
   C(!gh_game_mt_next_0030f348(&expected_mt, &draw));
   size_t paused = 0;
   for (unsigned i = 0; i < 3; i++) {
     C(room_r607_init(s, &pc) == GH_SCENE_UNSUPPORTED && pc == 0x2c0e78 && s->r607_stage == 1 &&
       !s->r607_cursor && !running(s));
     const uint8_t *w = s->r607_work.pointer;
     C(!u32(w) && !u32(w + 8) && u32(w + 0xc) == 13 && u32(w + 0x10) == 0x43e10000 && !u32(w + 0x18));
     C(s->r607_inline242.stage == 1 && s->r607_inline242.side == (draw & 1u) &&
       !s->r607_inline_enter.stage && !s->enemies && !s->r607_inline242.request.object_kind &&
       !memcmp(&expected_mt, &init->random, sizeof(expected_mt)));
     if (!i)
       paused = gh_heap_used(heap);
     else
       C(gh_heap_used(heap) == paused);
   }
   C(!gh_game_services_frontier_module(s));
 }
 C(!gh_enemy_ems_release_native(&s->enemies,&pc));
 for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory)&&!release_stage2_room_init(s)&&!s->r607_work.pointer&&!s->r607_stage);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
 gh_stage_textures_destroy(textures);
 free(light);
 C(hash(raw, rn) == rh && !memcmp(&expected_mt, &init->random, sizeof(expected_mt)));
 free(init);
 for (unsigned i = 0; i < 4; i++)
   free(files[i]);
 free(raw);
 free(save);
 free(stage);
 gh_effect_create_forget_on_owner_destroy(effects);
 free(effects);
 free(esp);
 free(emitters);
 free(core);
 free(s);
 printf(
     "PASS R607 flags%08X actual14OMS/SCP/SCA/REL, real11-killed-EMS owner,Init/retry/100room+200doorMove/R608/arrivalreject/fresh4A0-one-draw-AT-refusal/heap0\n",
     flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0);check(d,elf,n,0x10000000u);check(d,elf,n,0x18000000u);free(elf);gh_disc_close(d);return 0;}
