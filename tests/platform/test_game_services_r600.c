#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R600room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x600);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r600.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==16);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x600,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x600,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x600,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;
 C(!gh_core_save_system_init(s->b.save)&&!gh_core_save_game_init(s->b.save,&work));
 int made=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);s->title_player.view.bytes[0x15f5]|=1;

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
 const unsigned kinds[]={0x3ae,0x41d,0x3dd,0x338,0x429,0x42d,0x309,0x310,0x325,0x353};const char*paths[]={"om/omae.dat","ol/ol1d.dat","om/omdd.dat","om/om38.dat","ol/ol29.dat","ol/ol2d.dat","om/om09.dat","om/om10.dat","om/om25.dat","om/om53.dat"};uint8_t*files[10];
 for(unsigned i=0;i<10;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.save=s->b.save,.player=&s->title_player.view,.room_state=&s->room_state};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,17));
 for(unsigned i=0;i<16;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}


 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 /* These focused fixtures invoke room Init separately below. Run the real
  * Scenario scalar prefix first and stop at its unresolved room callback;
  * calloc is not the original message-id FFFF initialization. */
 C(gh_scene_initialize_room_002c3440(
       (gh_scene_scenario_view){s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario}, &work,
       (gh_scene_hook){.kind = GH_SCENE_HOOK_UNRESOLVED}, &pc) == GH_SCENE_UNSUPPORTED &&
   pc == 0x2c34d8);
 C(s->scenario_scalar[0x112] == 255 && s->scenario_scalar[0x113] == 255);
 pc = 0;
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&s->module.room==0x600&&s->module.init_offset==0x1a0&&s->module.move_offset==0x648&&s->module.end_offset==0x650&&!running(s));
 /* Use real core_usa ID data and the original cockpit scroll queue. */
 size_t un;uint8_t*usa=load(disc,"etc/core_usa.bin",&un);gh_bundle ub;gh_bundle_entry idd;gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*runtime=NULL;
 C(id&&!gh_bundle_open(usa,un,&ub)&&!gh_id_find_language_data(&ub,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 C(!gh_game_cockpit_create(runtime,id,&init->random,&s->cockpit)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,s->b.save)&&!gh_game_cockpit_room_reset_00140de0(s->cockpit,s->b.save,&work,init->heat));
 gh_audio_registry*registry=NULL;gh_se_mix mix;gh_se_voice_engine*voices=NULL;max_align_t unused_output;
 /* ReleaseObj has no submitted voices here: the real engine still validates
  * and sweeps its empty actor list; the output transport is never called. */
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));
 if(!(flags&0x20000000u))s->b.voices=voices;
 const gh_game_mt mt=init->random;const size_t before=gh_heap_used(heap);work.room=0x601;C(room_r600_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r600_work.pointer);work.room=0x600;
 if(!(flags&0x10000000u)){
  const size_t used=gh_heap_used(heap);gh_game_cockpit*bound=s->cockpit;s->cockpit=NULL;
  C(room_r600_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x146978&&s->r600_stage==2&&gh_heap_used(heap)==used+0x150&&!running(s)&&!s->checkpoint.captured&&!(u32(save+0x130)&0x10000000u));
  const size_t paused=gh_heap_used(heap);C(room_r600_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x146978&&gh_heap_used(heap)==paused&&!running(s));s->cockpit=bound;
 }
 gh_scene_status e=room_r600_init(s,&pc);if(e)fprintf(stderr,"first Init%d pc%X stage%u\n",e,pc,s->r600_stage);
 C(e==GH_SCENE_CALLEE&&pc==0x2c2790&&s->r600_stage==9);
 const unsigned tasks=(flags&0x80000000u)?((flags&0x40000000u)?0:2):4;C(running(s)==tasks);
 size_t fields_n;const uint8_t*fields=gh_game_cockpit_fields(s->cockpit,&fields_n);C(fields&&fields_n>0x1dc0);
 if(!(flags&0x10000000u)){C(s->checkpoint.captured&&(u32(save+0x130)&0x10000000u)&&u32(s->room_state.active+4)==(flags|0x10000000u)&&fields[0x1cb0+0xf0]==0xed&&fields[0x1cb0+0xf1]==0x30);unsigned n=0;for(unsigned i=0;i<10;i++)n+=save[0x98+i]==0x1c;C(n==1);}
 const size_t paused=gh_heap_used(heap);const uint8_t serial0=serial;
 for(unsigned i=0;i<2;i++)C(room_r600_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c2790&&s->r600_stage==9&&gh_heap_used(heap)==paused&&serial==serial0&&running(s)==tasks);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x600,1));
 e=room_r600_init(s,&pc);
 if(flags&0x20000000u){C(e==GH_SCENE_CALLEE&&pc==0x2cbe18&&s->r600_stage==14&&s->om_factory.count==16&&!(u32(s->om_factory.objects[2].view.bytes+0x250)&0x80000000u));const size_t used=gh_heap_used(heap);for(unsigned retry=0;retry<2;retry++)C(room_r600_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2cbe18&&s->r600_stage==14&&gh_heap_used(heap)==used&&s->om_factory.count==16);s->b.voices=voices;e=room_r600_init(s,&pc);}
 if(e)fprintf(stderr,"R600 Init%d pc%X stage%u factory%X\n",e,pc,s->r600_stage,s->om_factory.frontier);C(!e&&!pc&&s->r600_stage==19&&running(s)==tasks+1&&s->om_factory.count==17);
 C(!memcmp(&mt,&init->random,sizeof(mt))&&s->r600_mount.object==s->om_factory.objects+16);
 gh_om_object*mount=s->r600_mount.object;const uint32_t xyz[]={0x40a80000,0xc2358f5c,0x428d8a3d};
 C(mount->runtime_kind==0x353&&mount->initialization->stage==4&&u32(mount->view.bytes+0x620)==0xc2620000&&u32(mount->view.bytes+0x628)==60&&!memcmp(mount->view.alias_f0,xyz,12)&&u32(mount->view.bytes+0x104)==0xc01e147b);
 C(u32((uint8_t*)s->r600_work.pointer+0x148)==s->om_factory.objects[2].handle&&u32((uint8_t*)s->r600_work.pointer+0x14c)==mount->handle&&u32(s->om_factory.objects[3].view.bytes+0x560)==0xa50);
 C(u32(s->scenario_scalar+0xec)==0x650&&s->scenario_exit.call==room_r600_exit);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 const gh_object_opacity_environment opacity={init,&camera,&s->title_player.view,1};const float rate=1;gh_om_frame_runtime moving={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables};
 gh_om_frame_state mf={0};C(!gh_om_frame_bind_environment(&mf,&opacity)&&!gh_om_frame_bind_runtime(&mf,&moving));const gh_object_move_request mq={.handle=mount->handle,.actor=mount->view,.original_entry=0x1a7880};
 for(unsigned i=0;i<100;i++){if(i)C(!gh_om_frame_next_call(&mf));gh_object_step_status me=gh_om_frame_move(&mf,&s->om_factory,&mq,&work,GH_STATIC_BINARY32_REFERENCE,&pc);if(me)fprintf(stderr,"mount Move%d pc%X phase%u\n",me,pc,mf.phase);C(!me&&mf.complete&&!memcmp(&mt,&init->random,sizeof(mt)));}
 const size_t complete=gh_heap_used(heap);for(unsigned i=0;i<100;i++){C(!room_r600_init(s,&pc)&&!room_r600_move(s,&pc)&&!room_r600_exit(s,&pc)&&!pc&&gh_heap_used(heap)==complete&&serial==serial0+1);if(!(flags&0x80000000u)|| (flags&0x40000000u))C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r600_frontier);}
 gh_at_native_unit area[2];C(!gh_scene_at_find_id_002c3118(&s->scene_at,9,area)&&!gh_scene_at_find_id_002c3118(&s->scene_at,11,area+1));
 C(u32(area[0].bytes+0x3c)==0x1688&&u32(area[1].bytes+0x3c)==0x1bd0);
 if(!(flags&0x80000000u)||(flags&0x40000000u)){
  C(area[1].bytes[0x34]&1);w32(s->title_player.view.bytes+0x6a0,1);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!(area[1].bytes[0x34]&1));w32(s->title_player.view.bytes+0x6a0,0);
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&(area[1].bytes[0x34]&1));
 }
 /* Every control uses the actual OMS5 model/registry/resource. */
 gh_om_object*slide=s->om_factory.objects+5;int open;uint8_t*sp=slide->view.bytes;const uint32_t sentinel=u32(sp+0x49c);uint8_t pos[16];memcpy(pos,slide->view.alias_f0,16);
 C(!gh_ol29_is_open_0017faf0(slide,&open,&pc)&&!open);C(!gh_ol29_control(slide,0,&pc)&&u32(sp+0x2f4)==1&&!sp[0x764]);C(!gh_ol29_control(slide,2,&pc)&&sp[0x764]==1&&!u32(sp+0x2f4)&&u32(sp+0x49c)==sentinel&&!memcmp(pos,slide->view.alias_f0,16));
 C(!gh_ol29_control(slide,1,&pc)&&u32(sp+0x2f4)==2);C(!gh_ol29_control(slide,3,&pc)&&!sp[0x764]&&!u32(sp+0x2f4));
 slide->resource.source.generation++;uint8_t snapshot[0x770];memcpy(snapshot,sp,sizeof(snapshot));C(gh_ol29_control(slide,0,&pc)==GH_PLACE_ARGUMENT&&!memcmp(snapshot,sp,sizeof(snapshot)));slide->resource.source.generation--;
 /* The original ID9 captions come from this exact room MSD bank.
  * Opening/reopening them must retain the real source and free the slot. */
 {
   gh_menu_state menu = {0};
   gh_game_scene_ui ui = {0};
   C(!gh_menu_load_tables_002ae990(&menu, &ub) &&
     !gh_scene_message_initialize_002aea18(&ui, &menu, &room, 1));
   uint8_t scalar[0x114] = {0};
   scalar[0x112] = scalar[0x113] = 255;
   gh_scene_scenario_view scene = {scalar, sizeof(scalar), &s->scenario};
   for (uint16_t message = 0x1000; message <= 0x1003; message++) {
     C(!gh_scenario_message_open_002c42e0(scene, &ui, &work, message, &pc));
     int active = 0;
     C(!gh_scenario_message_active_002c4350(scene, &ui, &active, &pc) && active);
     C(!gh_scenario_message_close_002c4390(scene, &ui, &pc) &&
       !gh_scenario_message_close_002c4390(scene, &ui, &pc));
     C(!gh_scenario_message_active_002c4350(scene, &ui, &active, &pc) && !active);
   }
 }
 /* Actual bound SCA9 action starts the registered OL29. Use its original
  * fixed-open API to isolate the subsequent original isOpen branch. This is
  * a component seam, not proof that its still-unported animated Move ran. */
 gh_scene_at_task_request lever={area[0],area[0].bytes[0x39],area[0].bytes[0x3a],0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r600_action_offer(s,&lever,&pc));
 C(!gh_game_services_r600_area_action(s,0x2c2138,area[0].bytes,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r600_frontier&&!(area[0].bytes[0x34]&1)&&sp[0x2f4]==1);
 /* Without scene UI, stop at the real message-open dependency, before
  * any reinforcement scheduling, branch flag or slide-close commit. */
 const uint32_t before_upcut = u32((uint8_t *)&work + 0x5ec);
 C(!gh_ol29_control(slide, 2, &pc) && !gh_tasks_run_matching_002d52a0(&s->scenario).status &&
   s->r600_frontier == 0x2aeb68);
 C(u32((uint8_t *)&work + 0x5ec) == before_upcut && sp[0x764] == 1 && !(area[0].bytes[0x34] & 1));
 const uint16_t expected_message = (before_upcut & 0x20000000u)   ? 0x1002
                                   : (before_upcut & 0x40000000u) ? 0x1001
                                                                  : 0x1000;
 uint16_t selected_message;
 memcpy(&selected_message, s->scenario_scalar + 0xd8, 2);
 C(selected_message == expected_message && !s->scene_ui.ready && s->scenario_scalar[0x112] == 255 &&
   s->scenario_scalar[0x113] == 255);
 s->r600_frontier = 0;
 int enabled;
 C(!gh_scene_at_set_enabled(&s->scene_at, area[0], 1, &enabled) && enabled);
 /* JMP0 is the sole actual departure; SCA1/JMP1 is the original 7A=1 arrival marker, never an action.
  * Decode both real table rows while refusing the arrival marker.
  * Request/pose decoding is tested without skipping the later native teardown. */
 for(unsigned i=0;i<2;i++){gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,i,&jump)&&jump.bytes);if(!i){C(room_action_jump_unit(s,jump.bytes,&checked,&pc)==GH_AT_UNSUPPORTED);C(!gh_scene_at_reset_unit_002c2808(&s->scene_at,jump));C(room_action_jump_unit(s,jump.bytes,&checked,&pc)==GH_AT_UNSUPPORTED);w32((uint8_t*)&work+0x5ec,u32((uint8_t*)&work+0x5ec)|0x20000000u);}
  gh_scene_at_status je=room_action_jump_unit(s,jump.bytes,&checked,&pc);C((i?je==GH_AT_UNSUPPORTED:!je&&checked.bytes==jump.bytes));
  gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);gh_scene_at_status offer=gh_game_services_r600_action_offer(s,&q,&pc);C(i?offer==GH_AT_UNSUPPORTED:!offer&&s->action_buttons.entries[0].callback_argument==jump.bytes);
  uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_r600_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);
  gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_scene_step step={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.prepare=&s->prepare,.player=&s->title_player,.scene_step=&step};
  gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));gh_door_status ds=gh_game_door_request_jump_002004c8(&door,&db,&jmp,(uint8_t)i,0,2,0);C(ds==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==(i?-1:0x606)&&door.point==(i?2:0));
  const gh_game_door paused_door=door;C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,(uint8_t)i,0,2,0)==GH_DOOR_UNSUPPORTED&&!memcmp(&door,&paused_door,sizeof(door)));

  w32((uint8_t*)&work+0x5d8,u32((uint8_t*)&work+0x5d8)&~0x2100000u);w32((uint8_t*)&work+0x5e0,u32((uint8_t*)&work+0x5e0)&~0x800000u);
 }
 /* Real bound cliff callback refuses copied/stale units and stops at the
  * original, genuinely missing lookCliff entry instead of completing it. */
 const unsigned prior=running(s);uint8_t bytes[0x9c];memcpy(bytes,area[1].bytes,sizeof(bytes));C(gh_game_services_r600_area_action(s,0x2c2138,bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED&&running(s)==prior);
 for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));s->r600_frontier=0;
 gh_action_step_status ac=gh_game_services_r600_area_action(s,0x2c2138,area[1].bytes,&pc);gh_task_run_result rr=gh_tasks_run_matching_002d52a0(&s->scenario);fprintf(stderr,"cliff ac%d pc%X run%d fr%X count%u raw",ac,pc,rr.status,s->r600_frontier,running(s));for(unsigned k=0x34;k<0x48;k++)fprintf(stderr,"%02x",area[1].bytes[k]);fprintf(stderr,"\n");C(!ac&&!rr.status&&s->r600_frontier==0x12ce20&&!running(s));
 C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x12ce20&&!gh_game_services_frontier_module(s));
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory));
 C(!release_stage2_room_init(s)&&!s->r600_work.pointer&&!s->r600_stage&&!s->r600_frontier&&!s->r600_mount.bound);C(!release_stage2_room_init(s));
 C(!gh_game_cockpit_destroy(s->cockpit));gh_id_runtime_destroy(runtime);free(id);free(usa);C(!gh_se_voice_active_nodes(voices));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<10;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R600 flags%08X actual16OMS+runtime353/REL/SCP/SCA Init/retry/Reel1C/HUD/checkpoint/cold100/2JMP-seams/OL29controls/strictcliff/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));const uint32_t flags[]={0,0xc0000000u,0xe0000000u};for(unsigned i=0;i<3;i++)check(d,elf,n,flags[i]);free(elf);gh_disc_close(d);return 0;}
