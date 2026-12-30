#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_scene_dynamic_geometry.h"
#include "game_scene_exit.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R408 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,c->s->b.work->room);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_size,uint32_t flags)
{
 gh_game_services *s=calloc(1,sizeof(*s));C(s);size_t room_bytes;uint8_t *raw=load(disc,"st4/r408.dat",&room_bytes);const uint64_t original_hash=hash(raw,room_bytes);gh_bundle room;C(!gh_bundle_open(raw,room_bytes,&room));
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x408,&state)&&!gh_room_state_select_002bebc8(&prepare,0x408,0,&s->room_state));
 w32(s->room_state.active+4,flags);
 gh_heap *heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x408};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 uint8_t save_bytes[GH_CORE_SAVE_BYTES];s->b.save=(gh_core_save_view){save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(s->b.save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&s->scene_tables,heap));
 gh_stage_textures *textures;gh_game_world_light *light=calloc(1,sizeof(*light));C(light&&!gh_stage_textures_create(&textures)&&!gh_game_world_light_construct_002d6d80(light));uint8_t serial=0;s->meshes.factory_serial=&serial;
 const gh_scene_mesh_construction_bindings construction={textures,light,elf,elf_size};C(!gh_scene_meshes_bind_construction(&s->meshes,&construction));
 gh_scene_mesh_status me=gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap);if(me)fprintf(stderr,"mesh%d pc%X idx%zu\n",me,s->meshes.frontier,s->meshes.current_index);C(!me&&s->meshes.count);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.e&&s->module.room==0x408&&s->module.init_offset==0x1a0&&s->module.move_offset==0x210&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x408,1));
 const size_t before=gh_heap_used(heap);work.room=0x404;uint32_t pc=0;C(room_r408_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r408_work.pointer);work.room=0x408;
 const gh_game_mt mt=init->random;C(!room_r408_init(s,&pc)&&s->r408_work.pointer&&s->r408_stage==3&&running(s)==(!(flags&0x80000000u))&&s->scenario_exit.kind==GH_SCENE_HOOK_NATIVE&&s->scenario_exit.call==room_r408_exit&&u32(s->scenario_scalar+0xec)==0x218&&!u32(s->scenario_scalar+0xf0));
 const size_t allocated=gh_heap_used(heap);C(!room_r408_init(s,&pc)&&gh_heap_used(heap)==allocated&&running(s)==(!(flags&0x80000000u)));
 gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)&&area.bytes);
 for(unsigned i=0;i<120;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r408_move(s,&pc)&&!s->r408_task_frontier&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(s->r408_task_stage==((flags&0x80000000u)?0:2)&&running(s)==(!(flags&0x80000000u)));
 /* The missing canonical stamp follows original295CA8's true branch.
  * It must not award a kill merely because the room was exited. */
 uint8_t snapshot[GH_CORE_SAVE_BYTES];memcpy(snapshot,save_bytes,sizeof(snapshot));C(!s->scenario_exit.call(s,&pc)&&!memcmp(snapshot,save_bytes,sizeof(snapshot))&&u32(s->room_state.active+4)==flags);
 work.room=0x402;C(room_r408_move(s,&pc)==GH_SCENE_ARGUMENT&&room_r408_exit(s,&pc)==GH_SCENE_ARGUMENT);work.room=0x408;
 if(!(flags&0x80000000u)){
  /* Check both authored named ranges through their actual triangle index
   * slices; do not replace the collision world with an empty fake. */
  const char *names[]={"crenpas","hg_la3"};const gh_scene_table_view n=s->scene_tables.actor_links[0].view,t=s->scene_tables.actor_links[4].view;
  unsigned seen[2]={0};for(size_t i=0;i<n.size/20;i++)for(unsigned k=0;k<2;k++)if(!memcmp(n.bytes+i*20+12,names[k],strlen(names[k])+1)){
   const unsigned first=n.bytes[i*20+8]|(unsigned)n.bytes[i*20+9]<<8,count=n.bytes[i*20+10]|(unsigned)n.bytes[i*20+11]<<8;
   C(count&&first+count<=t.size/20);for(unsigned j=0;j<count;j++)C(!!(u32(t.bytes+(first+j)*20+16)&2)==!k);seen[k]+=count;
  }C(seen[0]&&seen[1]);
  /* The game factory clears the actor block before the constructor. */
  uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&s->title_player.view));gh_title_player_view player=s->title_player.view;
  float center[3]={0};C(!gh_scene_at_center_002c0e78(area,center));memcpy(player.alias_f0,center,12);
  gh_dynamic_corner_tables corners={0};C(!gh_dynamic_corners_from_elf(&corners,elf,elf_size)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff)&&!gh_scene_dynamic_step_0012e840(&dynamic,&corners,&work,GH_STATIC_BINARY32_REFERENCE,&pc));
  int returned=0;gh_scene_at_status at=gh_scene_at_step_native_002c1618(&s->scene_at,&s->scene_tables,&player,&work,NULL,&returned,&pc);if(at)fprintf(stderr,"actual AT center (%f,%f,%f) status%d pc%X areaFlags%X\n",center[0],center[1],center[2],at,pc,u32(area.bytes+0x50));C(!at&&(u32(area.bytes+0x50)&0x80000000u));
  w32((uint8_t*)&work+0x5e4,0x40000000u);
  for(unsigned i=0;i<5;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r408_task_frontier&&s->r408_task_stage==3&&running(s)==1);
  /* This fixture constructs meshes/AT, not the original OM35F door.
   * REL388 is now recovered: it must reach its actual first door callee. */
  gh_om_object *missing_door = NULL;
  C(!room_r206_find(s, "dor1", 0x35f, &missing_door, &pc) && !missing_door);
  w32((uint8_t*)&work+0x5e4,0);
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status && s->r408_task_frontier == 0x1bdda0 &&
    s->r408_task_stage == 4 && !running(s));
  C(gh_game_services_task_status(s, &pc) == GH_SCENE_STEP_UNSUPPORTED && pc == 0x1bdda0 &&
    !gh_game_services_frontier_module(s));
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status && s->r408_task_frontier == 0x1bdda0 &&
    s->r408_task_stage == 4 && !running(s) && !memcmp(snapshot, save_bytes, sizeof(snapshot)) &&
    !memcmp(&mt, &init->random, sizeof(mt)));
 }
 const gh_game_scene_exit_bindings eb={.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.scenario_threads=s->scenario_threads,.scenario_exit_ec=&s->scenario_exit};gh_game_scene_exit exit_state={0};
 C(!gh_game_scene_scenario_stop_002c3858(&exit_state,&eb)&&!running(s)&&!u32(s->scenario_scalar+0xec)&&s->scenario_exit.kind==GH_SCENE_HOOK_ABSENT);
 C(!gh_game_scene_scenario_stop_002c3858(&exit_state,&eb)&&!memcmp(snapshot,save_bytes,sizeof(snapshot)));
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!running(s));
 C(!gh_task_threads_destroy(s->scenario_threads)&&!gh_heap_release(heap,s->r408_work));s->r408_work=(gh_r207_allocation){0};
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module)&&!gh_collision_scroll_mutation_release(&s->r100.collision));
 C(!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,room_bytes)==original_hash&&!memcmp(&mt,&init->random,sizeof(mt)));free(init);free(raw);free(s);
 printf("PASS actualR408 REL Init/Move/exit, flags%08X,120 true taskwaits/named collision ranges/noextraMT/heap0\n",flags);
}
int main(int argc,char **argv){C(argc==3);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));FILE *f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t *elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(disc,elf,(size_t)n,0);check(disc,elf,(size_t)n,0x80000000u);free(elf);gh_disc_close(disc);return 0;}
