#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
static gh_game_services *s;static uint32_t pc;
#define C(x) do{if(!(x)){fprintf(stderr,"R802 line%d %s pc%x stage%u\n",__LINE__,#x,pc,s?s->side_encounter_stage:0);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(void){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&s->module,0x802);c->done=1;}
static int gate_done,gate_error;
static void gate(void*context,int32_t arg){C(context==s&&!arg);uint32_t f=0;gate_error=room_r802_gate(s,0,0,&f);pc=f;gate_done=1;}
static void check(gh_disc*d,const uint8_t*elf,size_t en,uint32_t flags)
{
 s=calloc(1,sizeof(*s));C(s);size_t rn;uint8_t*raw=load(d,"st8/r802.dat",&rn);const uint64_t before_hash=hash(raw,rn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));gh_game_prepare prep={0};uint8_t state=0;
 C(!gh_game_prepare_002a5d40(&prep,(gh_core_save_view){0},0x802,&state)&&!gh_room_state_select_002bebc8(&prep,0x802,0,&s->room_state));s->prepare=prep;w32(s->room_state.active+4,flags);
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));gh_boot_work work={.room=0x802,.canonical_rate574=1};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=en;
 int nonnull;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&nonnull)&&nonnull);s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;loader lc={0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.result&&s->module.init_offset==0x1a0&&s->module.move_offset==0x270);
 gh_game_world_light*light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial;C(!gh_scene_mesh_factory_serial_from_elf(elf,en,&serial));s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings mb={textures,light,elf,en};C(!gh_scene_meshes_bind_construction(&s->meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&!gh_scene_actors_0012e670(&s->scene_tables,&room));
 uint32_t handles[4];C(!room_r802_scrolls(s,1,handles,&pc));uint8_t before_angles[4][12];for(unsigned i=0;i<4;i++){const gh_scene_mesh_object*o;gh_title_player_view v;C(handles[i]&&!gh_scene_meshes_registered_root(&s->meshes,handles[i],&o,&v));memcpy(before_angles[i],v.bytes+0x100,12);}
 work.room=0x801;size_t used=gh_heap_used(heap);C(room_r802_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->side_encounter_work.pointer&&gh_heap_used(heap)==used);work.room=0x802;const gh_game_mt mt=init->random;
 const unsigned first=!(flags&0x80000000u),second=(flags&0x20000000u)&&!(flags&0x40000000u);
 if(!(flags&0x20000000u)){
  C(room_r802_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c2790&&s->side_encounter_stage==1&&running()==first);used=gh_heap_used(heap);C(room_r802_init(s,&pc)==GH_SCENE_CALLEE&&running()==first&&gh_heap_used(heap)==used);
 }
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x802,1));C(!room_r802_init(s,&pc)&&!pc&&s->side_encounter_stage==2&&running()==first+second);used=gh_heap_used(heap);C(!room_r802_init(s,&pc)&&gh_heap_used(heap)==used&&running()==first+second&&!memcmp(&mt,&init->random,sizeof(mt)));
 const int restored=(flags&0x60000000u)==0x60000000u;
 for(unsigned i=0;i<4;i++){const gh_scene_mesh_object*o;gh_title_player_view v;C(!gh_scene_meshes_registered_root(&s->meshes,handles[i],&o,&v));
  if(restored){float in[4]={0,0,0,1},expected[4];memcpy(in,before_angles[i],12);const uint32_t bits=(i&1)?0x3fc90fdb:0xbfc90fdb;float delta;memcpy(&delta,&bits,4);in[1]+=delta;C(!gh_actor_euler_adjust_001f7da0(in,expected,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(v.bytes+0x100,expected,12));}
  else C(!memcmp(v.bytes+0x100,before_angles[i],12));
 }
 for(unsigned n=0;n<600;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_side_encounter_move(s,&pc));
 if(first)C(s->side_encounter_frontier==0x126770&&(u32(s->room_state.active+4)&0x80000000u));
 else if(second)C(s->side_encounter_frontier==0x126770);else C(!s->side_encounter_frontier&&!running());
 C(!memcmp(&mt,&init->random,sizeof(mt)));
 if(!(flags&0x20000000u)){
  gh_at_native_unit at;C(!gh_scene_at_find_id_002c3118(&s->scene_at,2,&at)&&at.bytes&&at.bytes[0x35]==2&&at.bytes[0x3b]==1&&u32(at.bytes+0x3c)==0xbb0&&at.bytes[0x44]==0xff);int returned;uint8_t copy[0x9c];memcpy(copy,at.bytes,sizeof(copy));gh_at_native_unit bad={copy,sizeof(copy),at.handle};C(gh_game_services_r802_area_dispatch(s,0x2c2138,bad,0x11,&returned,&pc)==GH_AT_UNSUPPORTED);C(gh_game_services_r802_area_dispatch(s,0x2c2138,at,0x10,&returned,&pc)==GH_AT_UNSUPPORTED);
  /* Native automatic dispatch preserves all mask bits and disables AT2 only
   * inside BB0. Missing real EMS stops the first SetEm; no checkpoint reward. */
  s->side_encounter_frontier=0;C(!gh_game_services_r802_area_dispatch(s,0x2c2138,at,0x11,&returned,&pc)&&returned);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!(at.bytes[0x34]&1)&&(u32(s->room_state.active+4)&0x20000000u)&&s->side_encounter_frontier==0x2952d0&&!s->checkpoint.captured);
 }
 /* Actual authored JMP0 is the default door toR800, not a custom callback. */
 gh_at_native_unit door;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,0,&door)&&door.bytes);gh_scene_at_task_request request={door,door.bytes[0x39],door.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_stage2_action_offer(s,&request,&pc)&&s->action_buttons.entries[0].callback_argument==door.bytes);
 if(flags==0xe0000000u){
  /* Exercise the real first four scrolls through45-frame angular motion and
   * original vibration/MT, separately from the missing audio/soft producers. */
  gate_done=gate_error=0;C(!gh_task_threads_start(s->scenario_threads,-1,gate,s,0,&slot));unsigned frames=0;while(!gate_done&&frames<100){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);frames++;}C(gate_done&&!gate_error&&!pc&&frames==46&&memcmp(&mt,&init->random,sizeof(mt)));
  uint32_t h[4];C(!room_r802_scrolls(s,0,h,&pc));uint8_t record[0x160]={0};for(unsigned off=0x50;off<=0x120;off+=16)w32(record+off+12,0x3f800000);gh_om_sub_scroll_binding bound={0};const float turn[3]={0,.2f,0};gh_om_sub_scroll_binding rejected={0};C(gh_om_sub_scroll_init_rotation_001c6988(&rejected,record,sizeof(record),&s->meshes,UINT32_MAX,45,turn,.2f,0,&pc)==GH_ACTOR_MOTION_ARGUMENT&&pc==0x1c6988&&!rejected.stage);C(!gh_om_sub_scroll_init_rotation_001c6988(&bound,record,sizeof(record),&s->meshes,h[0],45,turn,.2f,0,&pc));gh_om_sub_scroll_binding bad=bound;bad.scp_identity=NULL;gh_game_mt before=init->random;int moving;C(gh_om_sub_scroll_move_001c3f38(&bad,1,&init->random,&moving,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&before,&init->random,sizeof(before)));C(!gh_om_sub_scroll_reverse_rotation_001c7ca0(&bound,1,&pc)&&!memcmp(&before,&init->random,sizeof(before)));
 }
 C(hash(raw,rn)==before_hash);C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));C(!gh_heap_release(heap,s->side_encounter_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_game_world_light_release_presets(light));gh_stage_textures_destroy(textures);free(light);C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(s);s=NULL;printf("PASS R802 %08x trueREL/meshes/SCA/600Moves/flagpaths/BB0/defaultdoor/MT/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc(n);C(elf&&fread(elf,1,n,f)==(size_t)n);fclose(f);for(unsigned i=0;i<8;i++)check(d,elf,n,(i&1?0x80000000u:0)|(i&2?0x20000000u:0)|(i&4?0x40000000u:0));free(elf);gh_disc_close(d);return 0;}
