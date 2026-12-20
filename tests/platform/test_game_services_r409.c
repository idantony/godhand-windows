#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R409room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x409);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void wall(gh_game_services*s,const char*name,int disabled){unsigned found=0;uint16_t count;memcpy(&count,s->scene_tables.akg.bytes+0x20,2);
 for(unsigned i=0;i<count;i++){const uint8_t*key=s->scene_tables.actor_links[0].view.bytes+i*20;if(memcmp(key+12,name,8))continue;uint16_t first,n;memcpy(&first,key+8,2);memcpy(&n,key+10,2);C(n);found++;
  for(unsigned j=0;j<n;j++)C(!!(u32(s->scene_tables.actor_links[4].view.bytes+(first+j)*20+16)&2u)==disabled);}
 C(found==1);}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st4/r409.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==16);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x409,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x409,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x409,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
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
 const unsigned kinds[]={0x30a,0x33f,0x425};const char*paths[]={"om/om0a.dat","om/om3f.dat","ol/ol25.dat"};uint8_t*files[3];
 for(unsigned i=0;i<3;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,16));
 for(unsigned i=0;i<16;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}

 const gh_game_mt mt=init->random;
 float base_y[2];for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+14+i;
  C(o->source.type==0x425&&!memcmp(&o->source.key,i?"standst1":"standst0",8));memcpy(base_y+i,o->view.alias_f0+4,4);}
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));}
 C(lc.done&&!lc.e&&s->module.room==0x409&&s->module.init_offset==0x1a0&&s->module.move_offset==0x250&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x409,1));
 const size_t before=gh_heap_used(heap);work.room=0x408;
 C(room_r409_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r409_work.pointer);work.room=0x409;
 gh_om_object*stale=s->om_factory.objects+14;stale->resource.source.generation++;
 C(room_r409_init(s,&pc)!=GH_SCENE_OK&&pc==0x14fd98&&s->r409_stage==3&&!running(s));
 const size_t pause=gh_heap_used(heap);C(room_r409_init(s,&pc)!=GH_SCENE_OK&&pc==0x14fd98&&s->r409_stage==3&&gh_heap_used(heap)==pause&&!running(s));stale->resource.source.generation--;
 const int round=fegetround();C(!fesetround(FE_DOWNWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_scene_status e=room_r409_init(s,&pc);if(e)fprintf(stderr,"R409 flags%x Init%d pc%x stage%u\n",flags,e,pc,s->r409_stage);
 C(!e&&!pc&&s->r409_stage==18&&fegetround()==FE_DOWNWARD&&fetestexcept(FE_DIVBYZERO));C(!fesetround(round));
 const size_t done_heap=gh_heap_used(heap);const uint8_t done_serial=serial;const unsigned tasks=(!(flags&0x80000000u))+(!(flags&0x40000000u));
 C(running(s)==tasks&&!memcmp(&mt,&init->random,sizeof(mt)));
 wall(s,"cagew0b",1);wall(s,"cagew1b",1);
 for(unsigned i=0;i<3;i++)C(!room_r409_init(s,&pc)&&!room_r409_move(s,&pc)&&!pc&&gh_heap_used(heap)==done_heap&&serial==done_serial&&running(s)==tasks&&!memcmp(&mt,&init->random,sizeof(mt)));
 for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+14+i;float y;memcpy(&y,o->view.alias_f0+4,4);
  C(y==base_y[i]+5&&u32((uint8_t*)s->r409_work.pointer+8+4*i)==o->handle&&s->r409_stands[i].model==&o->initialization->model&&s->r409_stands[i].stage==2);
  uint8_t*sub=(uint8_t*)s->r409_work.pointer+(i?0x190:0x30);C(sub[0]==0&&sub[1]==1&&sub[3]==9&&u32(sub+0x30)==0x42b40000&&u32(sub+0x140)==0x41000000&&u32(sub+0x144)==0x41000000&&u32(sub+0x148)==0x40000000&&!u32(sub+0x14c)&&u32(sub+0x150)==0x40000000);
  void*mesh;C(!gh_room_object_lookup(&s->pools,u32((uint8_t*)s->r409_work.pointer+4*i),GH_ROOM_OBJECT_SCROLL_MESH,&s->meshes,&mesh)&&mesh&&!memcmp(((gh_scene_mesh_object*)mesh)->descriptor.mesh.name,i?"zcage1":"zcage0",7));
 }
 gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,7,&area)&&area.bytes);C(u32(area.bytes+0x3c)==((flags&0x20000000u)?0:0x258));
 for(unsigned i=0;i<3;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);
 C(!s->r409_task_frontier&&!s->r409_task_stage[0]&&!s->r409_task_stage[1]&&u32(s->room_state.active+4)==flags&&running(s)==tasks&&!memcmp(&mt,&init->random,sizeof(mt)));
 if(flags==0xc0000000u){
  int made=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);
  uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;
  int returned=0;const unsigned count=running(s);
  for(unsigned bad=0;bad<6;bad++){uint8_t bytes[0x9c];memcpy(bytes,area.bytes,sizeof(bytes));gh_at_native_unit wrong=area;
   if(!bad)wrong.bytes=bytes;if(bad==1)wrong.handle++;if(bad==2)area.bytes[0x36]=6;if(bad==3)w32(area.bytes+0x3c,0x260);if(bad==4)w32(area.bytes+0x40,1);if(bad==5)area.bytes[0x44]=0;
   C(gh_game_services_r409_area_dispatch(s,0x2c2138,wrong,area.bytes[0x3b],&returned,&pc)==GH_AT_UNSUPPORTED&&running(s)==count&&!s->checkpoint.captured&&u32(s->room_state.active+4)==flags);
   memcpy(area.bytes,bytes,sizeof(bytes));
  }
  C(!gh_game_services_r409_area_dispatch(s,0x2c2138,area,area.bytes[0x3b],&returned,&pc)&&returned==1&&!pc);
  gh_task_run_result run=gh_tasks_run_matching_002d52a0(&s->scenario);fprintf(stderr,"checkpoint task status%d pc%X capture%u running%u savedHP%u\n",run.status,s->r409_task_frontier,s->checkpoint.captured,running(s),u32(save+0x84));
  C(!run.status&&!s->r409_task_frontier&&s->checkpoint.captured&&!running(s));
  const uint32_t position[]={0xc1126666u,0xc1880000u,0xc148cccdu},rotation[]={0,0xbfce147bu,0};
  C(!memcmp(s->checkpoint.tail.position,position,12)&&!memcmp(s->checkpoint.tail.rotation,rotation,12)&&u32(s->room_state.active+4)==0xe0000000u&&!(area.bytes[0x34]&1)&&!memcmp(&mt,&init->random,sizeof(mt)));
  C(!gh_game_title_player_release(&s->title_player));s->b.stage=NULL;s->b.save=(gh_core_save_view){0};free(save);free(stage);
 }
 if(flags==0||flags==0x80000000u){const unsigned id=flags?4:3;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&area)&&area.bytes);w32(area.bytes+0x50,u32(area.bytes+0x50)|0x80000000u);
  for(unsigned i=0;i<3&&!s->r409_task_frontier;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);
  C(s->r409_task_frontier==(flags?0x2650u:0x6d0u)&&s->r409_task_stage[flags?1:0]==1&&u32(s->room_state.active+4)==(flags| (flags?0x40000000u:0x80000000u))&&!memcmp(&mt,&init->random,sizeof(mt)));
  wall(s,"cagew0b",flags?1:0);wall(s,"cagew1b",1);
 }
 /* Original REL has no Exit export. Retire host companions at the existing
  * room boundary after its native scheduler is stopped, without inventing one. */
 for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory));
 C(!release_stage2_room_init(s)&&!s->r409_work.pointer&&!s->r409_task_frontier&&!s->r409_stage&&!s->r409_stands[0].model&&!s->r409_stands[1].model&&!s->r409_task_stage[0]&&!s->r409_task_stage[1]);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);
 C(hash(raw,rn)==rh&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);for(unsigned i=0;i<3;i++)free(files[i]);free(raw);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R409 flags%08x real16OMS/SCP/REL Init+Move,raised2Sub/noMT/retry,waittasks%u/checkpoint/precise-fence-frontier/heap0\n",flags,tasks);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);const uint32_t flags[]={0,0x80000000u,0x40000000u,0xc0000000u,0xe0000000u};for(unsigned i=0;i<5;i++)check(d,elf,(size_t)n,flags[i]);free(elf);gh_disc_close(d);return 0;}
