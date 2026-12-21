#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R406 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static unsigned task_running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void slopes(void *ctx,int32_t arg)
{
 gh_game_services *s=ctx;
 C(arg==-1);
 room_r406_open_slopes(s,&s->factory_encounter_frontier);
}

int main(int argc,char **argv)
{
 C(argc==3);
 gh_disc *disc;C(!gh_disc_open(argv[1],&disc));
 const size_t en=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(en);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,en));
 gh_game_services*s=calloc(1,sizeof(*s));C(s);gh_boot_work work={.room=0x406,.canonical_rate574=1};gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=(size_t)en;
 size_t rn;uint8_t*raw=load(disc,"st4/r406.dat",&rn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));C(!gh_scene_actors_0012e670(&s->scene_tables,&room));
 gh_stage_textures*textures;gh_game_world_light light={0};C(!gh_stage_textures_create(&textures)&&!gh_game_world_light_construct_002d6d80(&light));uint8_t serial=0;s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings cb={textures,&light,elf,(size_t)en};C(!gh_scene_meshes_bind_construction(&s->meshes,&cb));gh_scene_mesh_status me=gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap);if(me)fprintf(stderr,"meshes%d pc%X idx%zu\n",me,s->meshes.frontier,s->meshes.current_index);C(!me&&s->meshes.constructed_count==s->meshes.count);
 uint32_t pc=0;
 uint8_t *slopes_raw[2];
 C(!room_scroll_by_name(s,"Slope0",slopes_raw,&pc)&&slopes_raw[0]);
 C(!room_scroll_by_name(s,"Slope1",slopes_raw+1,&pc)&&slopes_raw[1]);
 float y[2],now[2];
 for(unsigned i=0;i<2;i++)memcpy(y+i,slopes_raw[i]+0xb4,4);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};
 C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 const gh_game_mt before=init->random;
 int32_t slot;
 C(!gh_task_threads_start(s->scenario_threads,1,slopes,s,-1,&slot));
 unsigned visits=0;
 while(task_running(s)&&visits<110){
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);
  if(s->factory_encounter_frontier)fprintf(stderr,"slope visit%u pc%X\n",visits,s->factory_encounter_frontier);
  C(!s->factory_encounter_frontier);
  ++visits;
  for(unsigned i=0;i<2;i++){
   memcpy(now+i,slopes_raw[i]+0xb4,4);
   if(visits==50)C(fabsf(now[i]-y[i]+2.5f)<.2f);
  }
 }
 C(!task_running(s)&&visits==101);
 C(memcmp(&before,&init->random,sizeof(before)));
 for(unsigned i=0;i<2;i++)C(fabsf(now[i]-y[i])<.0001f);
 C(!gh_task_threads_destroy(s->scenario_threads));
 C(!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_collision_scroll_mutation_release(&s->r100.collision));
 C(!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_game_room_pools_release(&s->pools));
 gh_stage_textures_destroy(textures);
 C(!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(init);free(raw);free(s);free(elf);gh_disc_close(disc);
 return 0;
}
