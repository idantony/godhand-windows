#include "../../src/platform/game_services.c"
#include "disc.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R702 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{gh_game_services*s;int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&c->s->module,0x702);c->done=1;}
typedef struct{unsigned calls;}jump_probe;
static gh_door_status jump(void*context,uint16_t room,const float pos[3],float yaw,uint8_t kind,uint32_t flags,uint8_t force,uint32_t*pc){jump_probe*p=context;const uint32_t exact[]={0,0x4226ce3c,0xc28075d0};C(room==0x703&&!memcmp(pos,exact,12)&&yaw==0&&!kind&&flags==2&&!force);p->calls++;*pc=0;return GH_DOOR_OK;}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t room_bytes;uint8_t*raw=load(disc,"st7/r702.dat",&room_bytes);const uint64_t source_hash=hash(raw,room_bytes);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,room_bytes,&room)&&!gh_bundle_find(&room,"OMS",0,&oms)&&u32(oms.bytes+4)==12);
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x702,&state)&&!gh_room_state_select_002bebc8(&prepare,0x702,0,&s->room_state));s->prepare=prepare;
 w32(s->room_state.active+0x1610,0xdeadbeef);gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x702};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;int player_return=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&player_return)&&player_return);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.result&&s->module.room==0x702&&s->module.init_offset==0x1a0&&s->module.move_offset==0x248&&!running(s));
 uint32_t pc=0;const size_t before=gh_heap_used(heap);work.room=0x701;C(room_r702_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->side_encounter_work.pointer);work.room=0x702;
 /* Real missing SCA retains allocation, free[0] reset and exactly one task. */
 C(room_r702_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c2790&&s->side_encounter_stage==2&&running(s)==1&&!u32(s->room_state.active+0x1610));
 const size_t paused=gh_heap_used(heap);w32(s->room_state.active+0x1610,7);C(room_r702_init(s,&pc)==GH_SCENE_CALLEE&&gh_heap_used(heap)==paused&&running(s)==1&&u32(s->room_state.active+0x1610)==7);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x702,1));C(!room_r702_init(s,&pc)&&!pc&&s->side_encounter_stage==6&&running(s)==1);const size_t completed=gh_heap_used(heap);const gh_game_mt mt=init->random;
 for(unsigned i=1;i<=3;i++){gh_at_native_unit at;C(!gh_scene_at_find_id_002c3118(&s->scene_at,i,&at)&&at.bytes&&!(at.bytes[0x34]&1));if(i==3)C(!at.bytes[0x35]&&at.bytes[0x3b]==8&&u32(at.bytes+0x3c)==0xf58&&!u32(at.bytes+0x40)&&at.bytes[0x44]==0xff);}
 C(!room_r702_init(s,&pc)&&gh_heap_used(heap)==completed&&running(s)==1&&u32(s->room_state.active+0x1610)==7);
 for(unsigned n=0;n<600;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r702_move(s,&pc)&&!s->side_encounter_frontier&&running(s)==1);
 /* Test the authentic constructor's position alias, all host rounding modes,
  * vertical displacement ignored, and the inclusive 9^2+2^2 boundary. */
 fenv_t env;C(!fegetenv(&env));const int modes[]={FE_TONEAREST,FE_UPWARD,FE_DOWNWARD,FE_TOWARDZERO};
 for(unsigned i=0;i<4;i++){C(!fesetround(modes[i]));float p[3]={9,10000,1.999998f};memcpy(s->title_player.view.alias_f0,p,12);int outer;C(!room_r702_outer(s,&outer,&pc)&&!outer&&fegetround()==modes[i]);p[2]=2;memcpy(s->title_player.view.alias_f0,p,12);C(!room_r702_outer(s,&outer,&pc)&&outer&&fegetround()==modes[i]);}C(!fesetenv(&env));
 /* Crossing the threshold schedules2F0; missing real sound/playerAbort remains
  * a frontier, without spawning enemies, advancing free[0], or enabling exit. */
 for(unsigned n=0;n<4&&!s->side_encounter_frontier;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);
 C(s->side_encounter_frontier==0x126770&&!running(s)&&u32(s->room_state.active+0x1610)==7);C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x126770&&!gh_game_services_frontier_module(s));
 gh_at_native_unit at;C(!gh_scene_at_find_id_002c3118(&s->scene_at,3,&at));
 gh_scene_at_task_request req={at,at.bytes[0x39],at.bytes[0x3a],0x2c2138,0,2};
 C(gh_game_services_r702_action_offer(s,&req,&pc)==GH_AT_UNSUPPORTED&&!running(s));
 C(gh_game_services_r702_area_action(s,0x2c2138,at.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 /* Isolated original SetEnable3->action offer->2C2138->F58 seam. This
  * does not claim the unrecovered encounter/effect completed. */
 int applied;C(!gh_scene_at_set_enabled(&s->scene_at,at,1,&applied)&&applied);uint8_t copy[0x9c];memcpy(copy,at.bytes,sizeof(copy));gh_at_native_unit cloned={copy,sizeof(copy),at.handle};req.unit=cloned;C(gh_game_services_r702_action_offer(s,&req,&pc)==GH_AT_UNSUPPORTED);req.unit=at;req.group++;C(gh_game_services_r702_action_offer(s,&req,&pc)==GH_AT_UNSUPPORTED);req.group--;
 C(gh_game_services_r702_area_action(s,0x2c2078,at.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);C(gh_game_services_r702_area_action(s,0x2c2138,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r702_action_offer(s,&req,&pc));C(s->action_buttons.entries[0].callback_id10==0x2c2138&&s->action_buttons.entries[0].callback_argument==at.bytes&&s->action_buttons.entries[0].kind==2);
 jump_probe jp={0};s->b.begin_event_room_jump=jump;s->b.event_room_context=&jp;s->side_encounter_frontier=0;C(!gh_game_services_r702_area_action(s,0x2c2138,at.bytes,&pc)&&running(s)==1);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!running(s)&&!s->side_encounter_frontier&&jp.calls==1);
 C(!memcmp(&mt,&init->random,sizeof(mt))&&hash(raw,room_bytes)==source_hash);work.room=0x703;C(room_r702_move(s,&pc)==GH_SCENE_ARGUMENT);work.room=0x702;
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc));C(!gh_task_threads_destroy(s->scenario_threads)&&!gh_heap_release(heap,s->side_encounter_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module));C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(s);
 puts("PASS R702 trueREL/SCA/free0/retry/600waitMoves/inclusive85/FEnv/strictperformance/canonicalF58-R703/noMT/heap0");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,(size_t)n);free(elf);gh_disc_close(d);return 0;}
