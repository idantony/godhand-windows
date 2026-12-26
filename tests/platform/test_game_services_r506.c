#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R506 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{gh_game_services*s;int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&c->s->module,0x506);c->done=1;}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,uint32_t flags)
{
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t room_bytes,language_bytes;
 uint8_t*raw=load(disc,"st5/r506.dat",&room_bytes),*language_raw=load(disc,"etc/core_usa.bin",&language_bytes);
 const uint64_t source_hash=hash(raw,room_bytes);gh_bundle room,language;gh_bundle_entry oms,idd;
 C(!gh_bundle_open(raw,room_bytes,&room)&&!gh_bundle_find(&room,"OMS",0,&oms)&&u32(oms.bytes+4)==12);
 C(!gh_bundle_open(language_raw,language_bytes,&language)&&!gh_id_find_language_data(&language,&idd));
 gh_game_prepare prepare={0};uint8_t state=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x506,&state)&&!gh_room_state_select_002bebc8(&prepare,0x506,0,&s->room_state));s->prepare=prepare;w32(s->room_state.active+4,flags);
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x506};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_case1 *stage=calloc(1,sizeof(*stage));C(stage);s->b.stage=stage;
 uint8_t save_bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save));
 s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.save=save;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;
 int player_return=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&player_return)&&player_return);
 gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*runtime;C(id&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 C(!gh_game_cockpit_create(runtime,id,&init->random,&s->cockpit)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,save));s->b.id=id;
 gh_sound_control sound={0};s->b.sound_control=&sound;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.result&&s->module.room==0x506&&s->module.init_offset==0x1a0&&s->module.move_offset==0x1e8&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x506,1));
 const unsigned scheduled=(flags&0x10000000u)?!(flags&0x08000000u):!(flags&0x20000000u);
 uint32_t pc=0;const size_t before=gh_heap_used(heap);work.room=0x508;C(room_r506_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r506_work.pointer);work.room=0x506;
 /* A missing true HUD leaves the constructor's one scheduled task and AT
  * binding intact. Retrying restores the HUD without scheduling twice. */
 gh_game_cockpit*owned=s->cockpit;s->cockpit=NULL;
 C(room_r506_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&s->r506_stage==2&&running(s)==scheduled);s->cockpit=owned;
 const size_t paused=gh_heap_used(heap);s->cockpit=NULL;
 C(room_r506_init(s,&pc)==GH_SCENE_CALLEE&&running(s)==scheduled&&gh_heap_used(heap)==paused);s->cockpit=owned;
 C(!room_r506_init(s,&pc)&&!pc&&s->r506_stage==3&&running(s)==scheduled);
 const size_t completed=gh_heap_used(heap);const gh_game_mt mt=init->random;
 C(!room_r506_init(s,&pc)&&gh_heap_used(heap)==completed&&running(s)==scheduled&&!memcmp(&mt,&init->random,sizeof(mt)));
 gh_at_native_unit jump;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&jump.size==0x9c);
 C(u32(jump.bytes+0x3c)==((flags&0x80000000u)?0:0x628u)&&!u32(jump.bytes+0x40));
 if(!(flags&0x80000000u))C(jump.bytes[0x44]==0xff&&jump.bytes[0x3b]==8);
 C(!room_r506_move(s,&pc));work.room=0x505;C(room_r506_move(s,&pc)==GH_SCENE_ARGUMENT);work.room=0x506;
 if(!scheduled){
  for(unsigned n=0;n<600;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r506_move(s,&pc)&&!s->r506_frontier&&!running(s));
  C(u32(s->room_state.active+4)==flags&&!sound.bgm_state_13c);
 }else{
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!running(s));
  /* The re-entry task now reaches SetEm(3). This fixture has no
   * enemy registry, so it must fail before touching the room state. */
  if (flags & 0x10000000u)
    C(s->r506_frontier == 0x2952d0 && !s->checkpoint.captured && !sound.bgm_state_13c &&
      u32(s->room_state.active + 4) == flags);
  else if(!(flags&0x40000000u)){
   /* The actual EV5C request reaches native playerAbort, whose full player\n    * initialization is outside this room fixture. No false event success. */
   C(s->r506_frontier==0x126770&&u32(s->room_state.active+4)==flags&&!s->checkpoint.captured);
  }else{
    /* Both missing wrappers are dead at 295CA8. REL0470 now calls
    * CreateObj(3D9) and reaches the missing native object factory.
    * Neither the drop-complete bit nor its borrowed areas may publish. */
    C((flags & 0x40000000u) && s->r506_frontier == 0x30fb70 && s->checkpoint.captured &&
      sound.bgm_state_13c == 1);
    C(!s->r506_areas[0].bytes && !s->r506_areas[1].bytes && !s->r506_areas[2].bytes);
    C(u32(s->room_state.active + 4) == flags);
  }
  C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==s->r506_frontier&&(pc<0x100000?!strcmp(gh_game_services_frontier_module(s),"r506.rel"):!gh_game_services_frontier_module(s)));
 }
 C(!memcmp(&mt,&init->random,sizeof(mt))&&hash(raw,room_bytes)==source_hash);
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc));
 C(!gh_task_threads_destroy(s->scenario_threads)&&!gh_heap_release(heap,s->r506_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module));
 C(!gh_game_cockpit_abort_middle_boss(s->cockpit));gh_game_cockpit_destroy(s->cockpit);gh_id_runtime_destroy(runtime);free(id);
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(stage);free(init);free(raw);free(language_raw);free(s);
 printf("PASS R506 flags%08X trueREL/AT/HUD/task selection, repeatInit/noMT/heap0%s\n",flags,scheduled?"":"/600emptyMoves");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);const uint32_t flags[]={0xa0000000u,0xe0000000u,0xf8000000u,0x20000000u,0xc0000000u,0x90000000u,0x80000000u};for(unsigned i=0;i<sizeof(flags)/sizeof(flags[0]);i++)check(d,elf,(size_t)n,flags[i]);free(elf);gh_disc_close(d);return 0;}
