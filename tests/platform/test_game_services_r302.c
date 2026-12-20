#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R302 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x302);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn,fn,ln;
 uint8_t*raw=load(disc,"st3/r302.dat",&rn),*file=load(disc,"ol/ol0a.dat",&fn),*language_data=load(disc,"etc/core_usa.bin",&ln);
 const uint64_t rh=hash(raw,rn),fh=hash(file,fn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==14);
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x302,&state)&&!gh_room_state_select_002bebc8(&prepare,0x302,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x302};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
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
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x40a,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x40a,file,fn));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.save=save,.room_state=&s->room_state,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,3));
 /* Exact actual first two rows, not substitute doors or an enlarged actor. */
 for(unsigned i=0;i<2;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row)&&row.type==0x40a);C(!gh_om_factory_create_record(&s->om_factory,&row,&original)&&original);gh_om_object*o=s->om_factory.objects+i;C(o->view.size==0x610&&u32(o->view.bytes+0x214)==0x420850);}
 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));}C(lc.done&&!lc.e&&s->module.room==0x302&&s->module.init_offset==0x1a0&&s->module.move_offset==0x370&&!running(s));
 gh_sound_control sound={0};s->b.sound_control=&sound;
 gh_bundle language;gh_bundle_entry idd;gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*runtime;
 C(id&&!gh_bundle_open(language_data,ln,&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(runtime,id,&init->random,&s->cockpit)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,save));s->b.id=id;
 const size_t before=gh_heap_used(heap);work.room=0x300;C(room_r302_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r302_work.pointer);work.room=0x302;
 /* A missing original Snd borrow preserves the three completed layer calls. */
 s->b.sound_control=NULL;
 C(room_r302_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2d0ab8&&s->r302_init_stage==3&&!running(s));
 const size_t sound_pause=gh_heap_used(heap);
 C(room_r302_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2d0ab8&&s->r302_init_stage==3&&!running(s)&&gh_heap_used(heap)==sound_pause);
 C(!room_r302_doors(s,0,&pc)&&!pc); /* both original work slots still null */
 s->b.sound_control=&sound;
 /* Real boss widget is deliberately absent once; prefix/task ownership survives. */
 gh_game_cockpit*actual=s->cockpit;s->cockpit=NULL;
 C(room_r302_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13c818&&s->r302_init_stage==5&&running(s)==1&&sound.bgm_state_13c==1);
 const size_t paused=gh_heap_used(heap);C(room_r302_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13c818&&s->r302_init_stage==5&&running(s)==1&&gh_heap_used(heap)==paused);
 s->cockpit=actual;
 gh_scene_status e=room_r302_init(s,&pc);if(e!=GH_SCENE_UNSUPPORTED||pc!=0x1bdce8)fprintf(stderr,"Init%d pc%x stage%u\n",e,pc,s->r302_init_stage);
 C(e==GH_SCENE_UNSUPPORTED&&pc==0x1bdce8&&s->r302_init_stage==8&&running(s)==1);
 C(u32(s->r302_work.pointer)==s->om_factory.objects[0].handle&&u32((uint8_t*)s->r302_work.pointer+4)==s->om_factory.objects[1].handle);
 const size_t stopped=gh_heap_used(heap);uint8_t snapshots[2][0x610];for(unsigned i=0;i<2;i++)memcpy(snapshots[i],s->om_factory.objects[i].view.bytes,0x610);
 for(unsigned n=0;n<3;n++)C(room_r302_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x1bdce8&&s->r302_init_stage==8&&running(s)==1&&gh_heap_used(heap)==stopped);
 for(unsigned i=0;i<2;i++)C(!memcmp(snapshots[i],s->om_factory.objects[i].view.bytes,0x610));
 for(unsigned i=0;i<s->meshes.count;i++){const gh_scene_mesh_object*o;C(!gh_scene_meshes_object_at(&s->meshes,i,&o));const uint8_t*b=o->allocation.pointer;if(b[0x2fd]>=2&&b[0x2fd]<=4)C(!!(u32(b+0x250)&2)==(b[0x2fd]!=2));}
 C(room_r302_move(s,&pc)==GH_SCENE_ARGUMENT);C(!memcmp(&mt,&init->random,sizeof(mt)));
 /* Each unsupported original Door2 call keeps its own real address. */
 const uint32_t frontiers[]={0x1bdce8,0x1bdc20,0x1bdc48,0x1bdbf8};for(unsigned i=0;i<4;i++)C(room_r302_doors(s,i,&pc)&&pc==frontiers[i]);
 /* Put the actual third OMS row after the two doors. Only the proven
  * setCloseFix early return can complete in this configuration. */
 size_t cn;uint8_t *card=load(disc,"om/ome1.dat",&cn);
 C(!gh_game_objects_add_pinned_001fece0(global,0x3e1,card,cn,&added)&&added&&
   !gh_game_objects_set_file_extent(global,0x3e1,card,cn));
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,2,&row)&&row.type==0x3e1);
 C(!gh_om_factory_create_record(&s->om_factory,&row,&original)&&original);
 gh_om_object *objects=s->om_factory.objects;
 for(unsigned i=0;i<2;i++){
  gh_om_object *next=objects+i+1;
  C((uintptr_t)next->view.bytes-(uintptr_t)objects[i].view.bytes==0x630&&next->view.bytes[0x144]==0);
  next->view.bytes[0x144]=1;
  C(room_r302_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x1bdce8&&s->r302_init_stage==8);
  next->view.bytes[0x144]=0;
  next->resource.source.generation++;
  C(room_r302_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x1bdce8&&s->r302_init_stage==8);
  next->resource.source.generation--;
 }
 C(!room_r302_init(s,&pc)&&!pc&&s->r302_init_stage==10&&running(s)==1);
 C(!room_r302_init(s,&pc)&&!room_r302_move(s,&pc)&&running(s)==1);
 for(unsigned i=0;i<2;i++)C(!memcmp(snapshots[i],objects[i].view.bytes,0x610));
 /* Retire native task stacks before releasing captured OM resources. */
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!running(s));
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_om_factory_release(&s->om_factory));
 C(!gh_heap_release(heap,s->r302_work));s->r302_work=(gh_r207_allocation){0};
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_cockpit_abort_boss(s->cockpit)&&!gh_game_cockpit_destroy(s->cockpit)&&!gh_id_runtime_destroy(runtime));free(id);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);
 C(hash(raw,rn)==rh&&hash(file,fn)==fh&&!memcmp(&mt,&init->random,sizeof(mt)));free(card);free(language_data);free(init);free(file);free(raw);free(s);
 puts("PASS R302 actual REL/module/meshes/two OL40A Init prefix, boss-widget retry, 4 exact Door2 refusal PCs, registered card00 and bounded close checks, source/MT unchanged and heap0");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,(size_t)n);free(elf);gh_disc_close(d);return 0;}
