#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R606room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x606);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r606.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==15);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x606,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x606,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x606,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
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
 const unsigned kinds[]={0x3a8,0x309,0x325};const char*paths[]={"om/oma8.dat","om/om09.dat","om/om25.dat"};uint8_t*files[3];
 for(unsigned i=0;i<3;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,15));
 for(unsigned i=0;i<15;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}


 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&s->module.room==0x606&&s->module.init_offset==0x1a0&&s->module.move_offset==0x2b8&&s->module.end_offset==0x2c0&&!running(s));
 const size_t before=gh_heap_used(heap);work.room=0x607;C(room_r606_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r606_work.pointer);work.room=0x606;
 /* Actor wrappers' genuine null branch is isolated here: this component
  * owns15 actual OMS; it does not pretend the23 EMS entered or test live HmMess. */
 gh_scene_status e=room_r606_init(s,&pc);if(!flags){C(e==GH_SCENE_CALLEE&&pc==0x2c2790&&s->r606_stage==6&&running(s)==4);const size_t paused=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r606_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c2790&&s->r606_stage==6&&gh_heap_used(heap)==paused&&running(s)==4);}else C(!e&&s->r606_stage==9&&running(s)==1);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x606,1));C(!room_r606_init(s,&pc)&&!pc&&s->r606_stage==9&&s->r606_cursor==14&&s->scenario_exit.call==room_r606_exit&&u32(s->scenario_scalar+0xec)==0x2c0);
 const size_t completed=gh_heap_used(heap);const uint8_t saved_serial=serial;
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_object_opacity_environment opacity={init,&camera,&s->title_player.view,1};const float rate=1;gh_om_frame_runtime moving={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables};
 for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+i;gh_om_frame_state f={0};gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1c9860};C(!gh_om_frame_bind_environment(&f,&opacity)&&!gh_om_frame_bind_runtime(&f,&moving));for(unsigned n=0;n<100;n++){if(n)C(!gh_om_frame_next_call(&f));C(!gh_om_frame_move(&f,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&f.complete);}}
 for(unsigned i=0;i<100;i++)C(!room_r606_init(s,&pc)&&!room_r606_move(s,&pc)&&!room_r606_exit(s,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r606_frontier&&gh_heap_used(heap)==completed&&serial==saved_serial&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(running(s)==(flags?1:3));
 gh_at_native_unit key,checkpoint;C(!gh_scene_at_find_id_002c3118(&s->scene_at,1,&key)&&key.bytes&&!gh_scene_at_find_id_002c3118(&s->scene_at,6,&checkpoint)&&checkpoint.bytes);
 C(u32(key.bytes+0x3c)==(flags?0:0xbd8)&&u32(checkpoint.bytes+0x3c)==(flags?0:0xd00));
 if(!flags){
  gh_scene_at_task_request q={key,key.bytes[0x39],key.bytes[0x3a],0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r606_action_offer(s,&q,&pc));uint8_t copy[0x9c];memcpy(copy,key.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_r606_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);C(gh_game_services_r606_area_action(s,0x2c2138,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  /* The no-key branch now calls real UpCut1000. This OMS-only
   * fixture has no message UI owner: use the native empty message ID,
   * then require the actual CreateMessage dependency refusal, without
   * consuming a key, opening the gate or resetting its callback. */
  C(!s->scene_ui.ready);
  s->scenario_scalar[0x112] = s->scenario_scalar[0x113] = 0xff;
  const gh_game_mt no_key_mt = init->random;
  const size_t no_key_heap = gh_heap_used(heap);
  C(!gh_game_services_r606_area_action(s, 0x2c2138, key.bytes, &pc) &&
    !gh_tasks_run_matching_002d52a0(&s->scenario).status && s->r606_frontier == 0x2aeb68 &&
    !u32(save + 0x6c) && !u32(s->room_state.active + 4) && u32(key.bytes + 0x3c) == 0xbd8);
  C(s->scenario_scalar[0xd8] == 0 && s->scenario_scalar[0xd9] == 0x10 && !u32(s->scenario_scalar + 0xdc) &&
    !s->scenario_scalar[0xe4] && !s->scenario_scalar[0xe5] && s->scenario_scalar[0x112] == 0xff &&
    s->scenario_scalar[0x113] == 0xff && gh_heap_used(heap) == no_key_heap &&
    !memcmp(&no_key_mt, &init->random, sizeof(no_key_mt)));
  C(gh_game_services_task_status(s, &pc) == GH_SCENE_STEP_UNSUPPORTED && pc == 0x2aeb68 &&
    !gh_game_services_frontier_module(s));
  s->r606_frontier = 0;
  /* Isolated original completion seam: reset cannot open the gate before
   * the exact saved key-gate bit, and a different unit cannot substitute it. */
  gh_at_native_unit checked;C(room_action_jump_unit(s,key.bytes,&checked,&pc)==GH_AT_UNSUPPORTED);C(!gh_scene_at_reset_unit_002c2808(&s->scene_at,key));C(room_action_jump_unit(s,key.bytes,&checked,&pc)==GH_AT_UNSUPPORTED);w32(s->room_state.active+4,0x80000000u);
 }
 for(unsigned n=0;n<2;n++){const unsigned i=n?4:1;gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,i,&jump)&&jump.bytes&&!room_action_jump_unit(s,jump.bytes,&checked,&pc)&&checked.bytes==jump.bytes);
  gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r606_action_offer(s,&q,&pc));
  gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.prepare=&s->prepare,.player=&s->title_player};gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,(uint8_t)i,0,2,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==(n?-1:0x607)&&door.point==(n?5:0));if(n){s->door=door;C(!gh_game_services_same_room_door_step(s,&s->door,0x2c4de0,&pc));}
 }
 const unsigned arrivals[]={2,6,8};for(unsigned n=0;n<3;n++){gh_at_native_unit u,denied;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,arrivals[n],&u)&&u.bytes&&u.bytes[0x7a]==1&&room_action_jump_unit(s,u.bytes,&denied,&pc)==GH_AT_UNSUPPORTED);}
 if(!flags){
  const unsigned prior=running(s);uint8_t copied[0x9c];memcpy(copied,checkpoint.bytes,sizeof(copied));gh_at_native_unit bad=checkpoint;bad.bytes=copied;int returned;C(gh_game_services_r606_area_dispatch(s,0x2c2138,bad,1,&returned,&pc)==GH_AT_UNSUPPORTED&&running(s)==prior);
  C(!gh_game_services_r606_area_dispatch(s,0x2c2138,checkpoint,1,&returned,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&s->r606_frontier==0x2d0ab8&&!s->checkpoint.captured);s->r606_frontier=0;
  gh_sound_control sound={0};s->b.sound_control=&sound;room_r606_area_body(s,0xd00,&pc);C(!pc&&!sound.bgm_state_13c&&s->checkpoint.captured&&!(checkpoint.bytes[0x34]&1)&&running(s)==prior+1);s->b.sound_control=NULL;
 }
 for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory)&&!release_stage2_room_init(s)&&!s->r606_work.pointer&&!s->r606_frontier&&!s->r606_stage);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<3;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R606 flags%08X actual15OMS/SCP/SCA/REL, null-EMS wrapper component,Init/retry/100room+200weaponMove,keyfrontier/R607+samearea5/arrivalreject/checkpoint/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0);check(d,elf,n,0x80000000u);free(elf);gh_disc_close(d);return 0;}
