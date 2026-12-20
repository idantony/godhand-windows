#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R404 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x404);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st4/r404.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==23);
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x404,&state)&&!gh_room_state_select_002bebc8(&prepare,0x404,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x404};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);s->b.init=init;
 w32(s->room_state.active+4,flags);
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
 const unsigned kinds[]={0x30a,0x33f,0x35f,0x31f,0x314};const char*paths[]={"om/om0a.dat","om/om3f.dat","om/om5f.dat","om/om1f.dat","om/om14.dat"};uint8_t*files[5];
 for(unsigned i=0;i<5;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,23));
 for(unsigned i=0;i<23;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}
 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));}C(lc.done&&!lc.e&&s->module.room==0x404&&s->module.init_offset==0x1a0&&s->module.move_offset==0xaf0&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x404,1));
 const size_t before=gh_heap_used(heap);work.room=0x300;C(room_r404_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r404_work.pointer);work.room=0x404;
 /* Door preflight cannot consume a stale actual OM14 resource generation. */
 gh_om_object*stale_door=s->om_factory.objects+21;const uint64_t door_before=hash(stale_door->view.bytes,stale_door->view.size);stale_door->resource.source.generation++;
 C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==1&&!s->r404_door_cursor&&door_before==hash(stale_door->view.bytes,stale_door->view.size));
 const size_t door_pause=gh_heap_used(heap);C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==1&&!s->r404_door_cursor&&gh_heap_used(heap)==door_pause);stale_door->resource.source.generation--;
 /* A stale real press resource may not be replaced by a forged model. */
 gh_om_object*first=s->om_factory.objects+16;first->resource.source.generation++;
 gh_scene_status paused=room_r404_init(s,&pc);C(paused==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==8&&s->r404_work.pointer);
 const size_t stop_heap=gh_heap_used(heap);C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==8&&gh_heap_used(heap)==stop_heap);first->resource.source.generation--;
 const int rounding=fegetround();C(!fesetround(FE_DOWNWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_scene_status status=room_r404_init(s,&pc);if(status)fprintf(stderr,"Init flags%x status%d pc%x stage%u\n",flags,status,pc,s->r404_init_stage);C(!status&&!pc&&s->r404_init_stage==23&&fegetround()==FE_DOWNWARD&&fetestexcept(FE_DIVBYZERO));C(!fesetround(rounding));
 const size_t done_heap=gh_heap_used(heap);const uint8_t done_serial=serial;C(!room_r404_init(s,&pc)&&!room_r404_move(s,&pc)&&!pc&&gh_heap_used(heap)==done_heap&&serial==done_serial&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(!u32(s->r404_work.pointer)&&!running(s));
 const uint32_t event_bits[]={0x80000000u,0x08000000u,0x40000000u,0x20000000u,0x10000000u};const uint32_t ids[]={3,4,5,6,7},entries[]={0xc88,0xaf8,0x11e0,0x1358,0x14d0};
 for(unsigned i=0;i<5;i++){gh_at_native_unit u;C(!gh_scene_at_find_id_002c3118(&s->scene_at,ids[i],&u)&&u.bytes);C(u32(u.bytes+0x3c)==((flags&event_bits[i])?0:entries[i]));if(!(flags&event_bits[i]))C(u.bytes[0x44]==0xff&&!u32(u.bytes+0x40));}
 const int all=(flags&0x70000000u)==0x70000000u;
 for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+21+i;C((u32(o->view.bytes+0x620)&3)==((flags&0x80000000u)?3u:2u));}
 gh_om_object*event=s->om_factory.objects+15;C(event->source.type==0x35f&&event->view.bytes[0x774]==all&&!!(u32(event->view.bytes+0x250)&2)==all);
 for(unsigned i=0;i<5;i++){gh_om_object*o=s->om_factory.objects+16+i;C(u32((uint8_t*)s->r404_work.pointer+4+4*i)==o->handle&&u32(o->view.bytes+0x600)==(i>=2)&&u32(o->view.bytes+0x2f4)==(i>=2?0x101u:1u));
  const gh_actor_part*part;C(!gh_actor_model_part_at(&o->initialization->model,1,&part)&&(u32(part->bytes+0x154)&0x18)==(i<2?0x18u:0u));
  for(unsigned n=0;n<o->initialization->model.script.mesh_count;n++){const gh_actor_node_packets*node;C(!gh_actor_model_packet_at(&o->initialization->model,n,&node));if(!node->node[0x40c])C(!!(u32(node->node+0x380)&1)==(i>=2));}
  if(i<2){const uint32_t z=i?0xc13b3333u:0xbe99999au;C(u32(o->view.alias_f0+8)==z&&!memcmp(o->view.bytes+0xb10,o->view.alias_f0,12));const uint32_t range[]={0x4134cccdu,0x420e999au,i?0xc13b3333u:0xc099999au,i?0xc0e66666u:0xbe99999au};C(!memcmp(o->view.bytes+0xaf8,range,16));}
 }
 /* Each authored lamp name has real SCR descriptors and uses original bit2. */
 unsigned lamps=0;for(unsigned i=0;i<s->meshes.count;i++){const gh_scene_mesh_object*o;C(!gh_scene_meshes_object_at(&s->meshes,i,&o));const char*name=o->descriptor.mesh.name;for(unsigned n=0;n<3;n++)if(!strncmp(name,(const char*[]){"lamp0","lamp1","lamp2"}[n],8)){lamps++;if(!all)C(!!(u32((uint8_t*)o->allocation.pointer+0x250)&2)==!(flags&event_bits[n+2]));}}
 C(lamps==3&&!memcmp(&mt,&init->random,sizeof(mt))&&u32(s->room_state.active+4)==flags);
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc));
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory));
 C(!gh_heap_release(heap,s->r404_work));s->r404_work=(gh_r207_allocation){0};
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);
 C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<5;i++)free(files[i]);free(raw);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R404 flags%08x actual23OMS/allmeshes/Init23/5press/type/home/range/start/3lamps/callbacks/2doors+35F/resource-retry/FEnv/noMT/MoveAF0/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);const uint32_t cases[]={0,0x80000000u,0x50000000u,0xf8000000u};for(unsigned i=0;i<4;i++)check(d,elf,(size_t)n,cases[i]);free(elf);gh_disc_close(d);return 0;}
