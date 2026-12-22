#include "../../src/platform/game_services.c"
#include "disc.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R701 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{gh_game_services*s;int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&c->s->module,0x701);c->done=1;}
typedef struct{unsigned calls;} jump_probe;
static gh_door_status jump(void*context,uint16_t room,const float p[3],float yaw,uint8_t kind,uint32_t flags,uint8_t force,uint32_t*pc)
{jump_probe*q=context;C(room==0x704&&!p[0]&&p[1]==.02f&&p[2]==17&&yaw==0x1.921fb6p+1f&&!kind&&flags==2&&!force);q->calls++;*pc=0;return GH_DOOR_OK;}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,uint32_t flags)
{
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t room_bytes;
 uint8_t*raw=load(disc,"st7/r701.dat",&room_bytes);const uint64_t source_hash=hash(raw,room_bytes);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,room_bytes,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_game_prepare prepare={0};uint8_t state=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x701,&state)&&!gh_room_state_select_002bebc8(&prepare,0x701,0,&s->room_state));s->prepare=prepare;w32(s->room_state.active+4,flags);
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x701};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_game_enemy_reset_00290230(init)&&!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save));
 s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.save=save;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;
 int player_return=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&player_return)&&player_return);
 memcpy(s->title_player.view.alias_f0,(float[3]){-24,0,49},12);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.result&&s->module.room==0x701&&s->module.init_offset==0x1a0&&s->module.move_offset==0x538&&s->module.vector_constructors==1&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x701,1));
 /* The actual authored om5a is initialized from its own original resource.
  * Enemies and scenery are intentionally not published by this room fixture. */
 gh_stage_slots gs={0},rs={0};C(!gh_game_objects_create(&gs,0,&s->objects)&&!gh_game_objects_create(&rs,1,&s->room_objects)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t weapon_bytes;uint8_t*weapon=load(disc,"om/om5a.dat",&weapon_bytes);int original;
 C(!gh_game_objects_add_pinned_001fece0(s->objects,0x35a,weapon,weapon_bytes,&original)&&!gh_game_objects_set_file_extent(s->objects,0x35a,weapon,weapon_bytes));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 C(!gh_collision_pairs_construct_002b8ae0(&s->collision_pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&s->collision_pairs));
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room)&&!gh_scene_dynamic_bind(&s->dynamic_objects,&s->scene_tables,heap));
 gh_game_collision_solids_reset_00134690(&s->collision_solids);
 gh_hitarea_shape_bindings shapes={&s->collision_pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint32_t fog=0;uint8_t serial=0;
 gh_om_initializer_bindings om_init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&s->dynamic_objects,.solids=&s->collision_solids,.elf=elf,.elf_bytes=elf_bytes};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings ob={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=s->objects,.room_objects=s->room_objects,.factory_serial=&serial,.initializer=&om_init,.resources=&resources};
 C(!gh_om_factory_bind(&s->om_factory,&ob,8));gh_om_scene_placements placement={0};C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 unsigned authored_doors=0;for(unsigned i=0;i<placement.count;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,i,&row));if(row.type!=0x35a)continue;
  gh_scene_placement_status made=gh_om_factory_create_record(&s->om_factory,&row,&original);if(made||!original)fprintf(stderr,"R701 door row%u Init%d PC%X detail%u original%d\n",i,made,s->om_factory.frontier,s->om_factory.detail,original);C(!made&&original);authored_doors++;
 }C(authored_doors==1);
 const gh_game_mt before=init->random;work.room=0x700;C(room_r701_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r701_work.pointer);work.room=0x701;
 C(!room_r701_init(s,&pc)&&!pc&&s->r701_stage==11&&running(s)==2&&u32(room_r701_free(s,3))==0);
 gh_om_object*door=s->om_factory.objects;C(u32(door->view.bytes+0x600)==1&&!!door->view.bytes[0x60d]==!!(flags&0x08000000u));
 gh_at_native_unit area2,area3;C(!gh_scene_at_find_id_002c3118(&s->scene_at,2,&area2)&&!gh_scene_at_find_id_002c3118(&s->scene_at,3,&area3)&&area2.bytes&&area3.bytes);
 if(flags&0x80000000u){float control[3]={0};C(!gh_scene_at_center_002c0e78(area3,control));printf("R701 AT3 control center %.6f %.6f %.6f trigger%02X type%u; AT2 trigger%02X\n",control[0],control[1],control[2],area3.bytes[0x3b],area3.bytes[0x35],area2.bytes[0x3b]);}
 C(u32(area2.bytes+0x3c)==0xc30&&u32(area3.bytes+0x3c)==((flags&0x80000000u)?0x1410u:0xe28u));
 const size_t complete_heap=gh_heap_used(heap);C(!room_r701_init(s,&pc)&&running(s)==2&&gh_heap_used(heap)==complete_heap&&!memcmp(&before,&init->random,sizeof(before)));
 if(flags&0x80000000u){
  /* Explicit original wave-counter terminal input; this does not claim
   * that these battles were played. The complete gate's AT is genuine. */
  w32(room_r701_free(s,5),6);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r701_frontier&&!u32(room_r701_free(s,3)));
  jump_probe jp={0};s->b.begin_event_room_jump=jump;s->b.event_room_context=&jp;
  int returned=0;gh_at_native_unit bad=area3;bad.handle++;
  C(gh_game_services_r701_area_dispatch(s,0x2c2138,bad,area3.bytes[0x3b],&returned,&pc)==GH_AT_UNSUPPORTED&&!jp.calls);
  gh_scene_at_task_request offer={area3,area3.bytes[0x39],area3.bytes[0x3a],0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
  C(!gh_game_services_r701_action_offer(s,&offer,&pc)&&s->action_buttons.entries[0].callback_id10==0x2c2138&&s->action_buttons.entries[0].callback_argument==area3.bytes&&s->action_buttons.entries[0].kind==2);
  offer.group++;C(gh_game_services_r701_action_offer(s,&offer,&pc)==GH_AT_UNSUPPORTED);offer.group--;
  C(gh_game_services_r701_area_action(s,0x2c2078,area3.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  C(!gh_game_services_r701_area_action(s,0x2c2138,area3.bytes,&pc));
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&jp.calls==1&&!s->r701_frontier);
  for(unsigned n=0;n<120;n++)C(!room_r701_move(s,&pc)&&!s->r701_frontier);
 }else if(flags==0x08000000u){
  /* Isolate the original card-camera entry with the wave counter's
   * terminal input. This component case does not claim six played waves. */
  w32(room_r701_free(s,5),6);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!running(s)&&!s->r701_frontier);
  w32(save.bytes+0x68,2);gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
  gh_scene_at_task_request offer={area3,area3.bytes[0x39],area3.bytes[0x3a],0x2c2138,0,2};
  C(!gh_game_services_r701_action_offer(s,&offer,&pc)&&!gh_game_services_r701_area_action(s,0x2c2138,area3.bytes,&pc));
  C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&s->r701_frontier==0x126770&&!running(s));
  C(u32(save.bytes+0x68)==2&&!u32(room_r701_free(s,4))&&u32(s->room_state.active+4)==flags);
 }else{
  /* Bank 1 is unloaded in this fixture. The original nearest-point scan
   * must reach the first effect request, without committing a spawn. */
  C(!s->effects.resources[1].tbl0.bytes&&!s->effects.resources[1].tbl1.bytes);
  uint32_t wave_pc=0;
  w32(room_r701_free(s,5),6);
  C(!room_r701_spawn_wave(s,s->module.vectors.r701_1a80[1],&wave_pc)&&!wave_pc);
  w32(room_r701_free(s,5),0);
  w32(room_r701_free(s,0),12);
  C(room_r701_spawn_wave(s,s->module.vectors.r701_1a80[1],&wave_pc)&&wave_pc==0x7c0);
  w32(room_r701_free(s,0),0);
  for(unsigned n=0;n<480&&!s->r701_frontier;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r701_move(s,&pc));
  C(s->r701_frontier==0x306838&&u32(room_r701_free(s,3))==1&&!u32(room_r701_free(s,0))&&!u32(room_r701_free(s,1))&&!u32(room_r701_free(s,5)));
  C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x306838&&!gh_game_services_frontier_module(s));
 }
 C(hash(raw,room_bytes)==source_hash&&!memcmp(&before,&init->random,sizeof(before)));
 C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));
 C(!gh_heap_release(heap,s->r701_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module));
 C(!gh_om_factory_release(&s->om_factory)&&!gh_scene_dynamic_release(&s->dynamic_objects)&&!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&s->collision_pairs));
 gh_game_objects_destroy(s->room_objects);gh_game_objects_destroy(s->objects);free(weapon);
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(s);
 printf("PASS R701 flags%08X originalREL/AT/realom5a/Initretry/zeroMT/cleanup; %s\n",flags,(flags&0x80000000u)?"real AT3 button/action scheduled R704 jump":flags==0x08000000u?"real AT3 card entry/playerAbort frontier, no cards consumed":"nearest-wave effect request without bank 1, counters unchanged");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,(size_t)n,0);check(d,elf,(size_t)n,0x08000000u);check(d,elf,(size_t)n,0x88000000u);free(elf);gh_disc_close(d);return 0;}
