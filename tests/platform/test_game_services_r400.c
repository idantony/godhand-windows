#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R400 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,c->s->b.work->room);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check_r402(gh_game_services *s,gh_disc *disc,gh_bundle *room)
{
 gh_heap *heap=s->b.assets->heap;
 size_t before=gh_heap_used(heap);uint32_t pc=0;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};
 C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;
 gh_dvd_jobs_init(&dvd,disc);s->b.assets->dvd=&dvd;
 s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;
 C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&!running(s)&&s->module.room==0x402);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,room,heap,0x402,1));
 uint8_t *cap;
 C(!room_scroll_by_name(s,"Z_Evcap0",&cap,&pc)&&cap);
 cap[0x2b5]=0;
 C(!room_r402_init(s,&pc)&&cap[0x2b5]==0xfc&&running(s)==3);
 const size_t active=gh_heap_used(heap);
 C(!room_r402_init(s,&pc)&&gh_heap_used(heap)==active&&running(s)==3);
 gh_at_native_unit area={0},gate={0},found={0};
 C(!gh_scene_at_find_id_002c3118(&s->scene_at,1,&area)&&area.bytes&&u32(area.bytes+0x3c)==0x2a0);
 C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&gate)&&gate.bytes);
 C(!room_action_jump_unit(s,gate.bytes,&found,&pc)&&gate.bytes==found.bytes);
 w32(s->room_state.active+0x1610,1);
 for(unsigned i=0;i<6;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&
   !room_r402_move(s,&pc)&&!s->r402_task_frontier&&running(s)==3);
 C(u32(s->r402_work.pointer)==1&&u32(s->room_state.active+0x1610)==1);
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!running(s));
 C(!gh_task_threads_destroy(s->scenario_threads)&&!gh_heap_release(heap,s->r402_work));
 C(!gh_room_module_release(&s->module)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&gh_heap_used(heap)==before);
 puts("PASS R402 original REL, cap mesh, three tasks, free[0], area and JMP1");
}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint16_t id){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn,fn;
 uint8_t*raw=load(disc,id==0x402?"st4/r402.dat":"st4/r400.dat",&rn),*file=load(disc,"om/om10.dat",&fn);
 const uint64_t rh=hash(raw,rn),fh=hash(file,fn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room));
 if(id==0x400){C(!gh_bundle_find(&room,"OMS",0,&oms));
 }
 gh_om_scene_placements placements={0};int original;
 if(id==0x400)C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==2);
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},id,&state)&&!gh_room_state_select_002bebc8(&prepare,id,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=id};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);s->b.init=init;
 gh_core_save_view save;uint8_t save_bytes[GH_CORE_SAVE_BYTES];save=(gh_core_save_view){save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save));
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
 if(id==0x402){
  check_r402(s,disc,&room);
  C(!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
  C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
  C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
  gh_stage_textures_destroy(textures);free(light);
  C(hash(raw,rn)==rh);free(init);free(file);free(raw);free(s);return;
 }
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x310,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x310,file,fn));
 uint8_t player[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(player,sizeof(player),&s->title_player.view));
 w32(player+0x600,0x3f800000u);
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.player=&s->title_player.view,.save=save,.room_state=&s->room_state,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,2));
 /* Look up the paired drums using their original names. */
 for(unsigned i=0;i<2;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row)&&row.type==0x310);C(!gh_om_factory_create_record(&s->om_factory,&row,&original)&&original);gh_om_object*o=s->om_factory.objects+i;C(o->view.size==0x920&&u32(o->view.bytes+0x214)==0x423e48);}
 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));}C(lc.done&&!lc.e&&s->module.room==0x400&&s->module.init_offset==0x1e8&&s->module.move_offset==0x240&&!running(s));
 uint8_t skip=0;s->b.em_set_first_byte=&skip;
 C(!room_boss_preinit(s,&pc)&&skip);
 const size_t before=gh_heap_used(heap);work.room=0x300;
 C(room_r400_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before);
 work.room=0x400;
 C(!room_r400_init(s,&pc)&&running(s)==1&&s->r400_work.pointer);
 const size_t active=gh_heap_used(heap);
 C(!room_r400_init(s,&pc)&&running(s)==1&&gh_heap_used(heap)==active);
 C(!room_r400_move(s,&pc)&&!pc&&!(u32(s->room_state.active+4)&0x80000000u));
 /* Keep Event busy while the real task waits. Observe the two original OMS
  * flags before and after the REL0248 searches, then cancel the waiter. */
 for(unsigned i=0;i<2;i++){
  uint8_t *p=s->om_factory.objects[i].view.bytes+0x5b8;
  w32(p,u32(p)|0x140);
 }
 w32((uint8_t*)&work+0x5e4,0x10);
 C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&running(s)==1&&!s->r400_task_frontier);
 C(u32(s->room_state.active+4)&0x80000000u);
 for(unsigned i=0;i<2;i++)C((u32(s->om_factory.objects[i].view.bytes+0x5b8)&0x140)==0x100);

 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!running(s));
 C(!gh_heap_release(heap,s->r400_work));s->r400_work=(gh_r207_allocation){0};s->r400_initialized=0;
 skip=0;C(!room_boss_preinit(s,&pc)&&!skip);
 C(!room_r400_init(s,&pc)&&!running(s)&&gh_heap_used(heap)==active&&!room_r400_move(s,&pc));

 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x400,1));
 gh_at_native_unit gate={0},resolved={0};
 C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,0,&gate)&&gate.bytes);
 C(!room_action_jump_unit(s,gate.bytes,&resolved,&pc)&&resolved.bytes==gate.bytes);
 gh_scene_at_task_request offer={gate,4,0x20,0x2c2078,0,2};
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
 C(!gh_game_services_stage2_action_offer(s,&offer,&pc)&&!pc);
 offer.unit.handle++;
 C(gh_game_services_stage2_action_offer(s,&offer,&pc)==GH_AT_UNSUPPORTED);
 gate.bytes[0x34]^=1;
 C(room_action_jump_unit(s,gate.bytes,&resolved,&pc)==GH_AT_UNSUPPORTED);
 gate.bytes[0x34]^=1;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc));
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_om_factory_release(&s->om_factory));
 C(!gh_heap_release(heap,s->r400_work));s->r400_work=(gh_r207_allocation){0};
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);
 C(hash(raw,rn)==rh&&hash(file,fn)==fh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);free(file);free(raw);free(s);
 puts("PASS R400 original module, first visit EV40 waits with both drums masked, revisit no task, no MT drift and heap0");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,(size_t)n,0x400);check(d,elf,(size_t)n,0x402);free(elf);gh_disc_close(d);return 0;}
