#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R700 line%d %s pc%x stage%u\n",__LINE__,#x,pc,s?s->r700_stage:0);exit(1);}}while(0)
static uint32_t pc;static gh_game_services *s;
static uint8_t *load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(void){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&s->module,0x700);c->done=1;}
static void check_arena(void)
{
  uint32_t stop = 0;
  C(room_r700_arena_1b50(s, 5, &stop) && stop == 0x1c90);
  for (unsigned selected = 0; selected < 5; selected++) {
    uint8_t current[15];
    gh_at_native_unit unit;
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      current[id] = unit.bytes[0x34] & 1u;
    }
    stop = 0;
    C(!room_r700_arena_1b50(s, selected, &stop) && !stop);
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      C((unit.bytes[0x34] & 1u) == (id == 9 || id == 13 || id == 14 ? current[id] : 0));
    }
    C(!room_r700_arena_1d10(s, selected, &stop) && !stop);
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      C((unit.bytes[0x34] & 1u) == current[id]);
    }
  }
}
static unsigned notice2470_half(const uint8_t *p)
{
  return (unsigned)p[0] | (unsigned)p[1] << 8;
}
/* Real R700 MSD1000 and the original2470 boundary. This isolated seam
 * deliberately has no sound/player-abort provider: it must preserve that
 * honest126770 frontier after publishing the message and stopping input. */
static void check_notice2470(const gh_bundle *room, const gh_bundle *language)
{
  gh_game_services *notice = calloc(1, sizeof(*notice));
  C(notice);
  gh_boot_work work = {.room = 0x700, .language = 1};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &notice->title_player.view));
  w32(raw + 0x2f4, 0);
  notice->b.work = &work;
  gh_task_record32 record = {0};
  notice->scenario = (gh_task_manager){.records = &record, .count = 1, .capacity = 1, .current_index = -1};
  notice->scenario_scalar[0x112] = notice->scenario_scalar[0x113] = 255;
  gh_menu_state menu = {0};
  C(!gh_menu_load_tables_002ae990(&menu, language) &&
    !gh_scene_message_initialize_002aea18(&notice->scene_ui, &menu, room, 1));
  const gh_scene_scenario_view scene = {notice->scenario_scalar, sizeof(notice->scenario_scalar),
                                        &notice->scenario};
  uint32_t stop = 0;
  int active = 1;
  /* Not-start-ok cannot open a notice or increment soft depth. Outside a
  * task, its real sleep is an explicit boundary rather than fake success. */
  w32((uint8_t *)&work + 0x5e4, 0x40000000u);
  room_r700_area_task_body(notice, 0x2470, &stop);
  C(stop == 0x2d5aa0 && !u32(notice->scenario_scalar + 0xd8) &&
    !notice2470_half(notice->scenario_scalar + 0xe8));
  C(!gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && !active);
  w32((uint8_t *)&work + 0x5e4, 0);
  stop = 0;
  room_r700_area_task_body(notice, 0x2470, &stop);
  C(stop == 0x126770 && notice2470_half(notice->scenario_scalar + 0xd8) == 0x1000 &&
    !u32(notice->scenario_scalar + 0xdc) && !notice->scenario_scalar[0xe4] &&
    !notice->scenario_scalar[0xe5] && u32(notice->scenario_scalar + 0xe0) == 2 &&
    notice2470_half(notice->scenario_scalar + 0xe8) == 1 &&
    (u32((uint8_t *)&work + 0x5e4) & 0x40000040u) == 0x40000040u &&
    (u32((uint8_t *)&work + 0x5d8) & 0x500000u) == 0x500000u);
  C(!gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && active);
  const int slot = notice->scene_ui.active_head;
  C(slot >= 0 && slot < 16 && notice->scene_ui.sources[slot].bound);
  const gh_scene_message_text text = notice->scene_ui.sources[slot].primary;
  C(text.bytes >= notice->scene_ui.room_data.bytes &&
    text.bytes < notice->scene_ui.room_data.bytes + notice->scene_ui.room_data.size);
  C(!gh_scenario_message_close_002c4390(scene, &notice->scene_ui, &pc) &&
    !gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && !active);
  free(notice);
}

static void check_wave(gh_game_init_state *init)
{
  uint8_t *free_slots = s->room_state.active + 0x1610;
  uint8_t slots[12], saved[12];
  memcpy(slots, free_slots + 16, sizeof(slots));
  memcpy(saved, s->title_player.view.alias_f0, sizeof(saved));
  memset(s->title_player.view.alias_f0, 0, sizeof(saved));
  const float points[][4] = {{3, 99, 4, 1}, {-4, 0, 3, 1}, {256, 0, 0, 1}};
  float nearest;
  int selected;
  uint32_t stop = 0;
  C(room_wave_nearest_xz(s, NULL, 3, 32, &selected, &nearest, &stop) && stop == 0x1f7eb0);
  stop = 0;
  C(!room_wave_nearest_xz(s, points, 3, 32, &selected, &nearest, &stop) && selected == 0 && nearest == 25);
  C(!room_wave_nearest_xz(s, points, 3, 0, &selected, &nearest, &stop) && selected == 1 && nearest == 25);
  C(!room_wave_nearest_xz(s, points + 2, 1, 32, &selected, &nearest, &stop) && selected == -1 &&
    nearest == 65535);
  memcpy(s->title_player.view.alias_f0, saved, sizeof(saved));

  gh_game_mt before = init->random, oracle = before;
  w32(free_slots + 16, 20);
  C(!room_r700_spawn_1ed8(s, points[0], &stop) && !stop && !memcmp(&before, &init->random, sizeof(before)));
  w32(free_slots + 16, 19);
  w32(free_slots + 20, 0x001ffffeu);
  for (unsigned i = 0; i < 514; i++) {
    uint32_t value;
    C(!gh_game_mt_next_0030f348(&oracle, &value));
  }
  C(!room_r700_spawn_1ed8(s, points[0], &stop) && !stop && !memcmp(&oracle, &init->random, sizeof(oracle)));
  C(u32(free_slots + 16) == 19 && u32(free_slots + 20) == 0x001ffffeu);
  init->random = before;
  memcpy(free_slots + 16, slots, sizeof(slots));
}

static void check(gh_disc*d,const uint8_t*elf,size_t en,uint32_t flags)
{
 s=calloc(1,sizeof(*s));C(s);size_t rn,ln;uint8_t*raw=load(d,"st7/r700.dat",&rn),*lang=load(d,"etc/core_usa.bin",&ln);uint64_t original_hash=hash(raw,rn);gh_bundle room,language;gh_bundle_entry idd;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_open(lang,ln,&language)&&!gh_id_find_language_data(&language,&idd));gh_game_prepare prep={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prep,(gh_core_save_view){0},0x700,&state)&&!gh_room_state_select_002bebc8(&prep,0x700,0,&s->room_state));s->prepare=prep;w32(s->room_state.active+4,flags);
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));gh_boot_work work={.room=0x700};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=en;
 int returned;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&returned)&&returned);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;loader lc={0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.result&&s->module.move_offset==0x950);
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial;C(!gh_scene_mesh_factory_serial_from_elf(elf,en,&serial));s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings mb={textures,light,elf,en};C(!gh_scene_meshes_bind_construction(&s->meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&!gh_scene_actors_0012e670(&s->scene_tables,&room));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x700,1));gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*rt;C(id&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&rt)&&!gh_id_runtime_set_path_policy(rt,GH_ID_PATH_REFERENCE_NEAREST));C(!gh_game_cockpit_create(rt,id,&init->random,&s->cockpit));uint8_t save_data[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_data,sizeof(save_data)};C(!gh_core_save_system_init(save)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,save));s->b.id=id;s->b.save=save;
 if(!flags){
  gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)&&area.bytes&&area.bytes[0x35]==12);
  float xyz[3];C(!gh_scene_at_center_002c0e78(area,xyz));
  gh_title_player_view *v=&s->title_player.view;uint8_t pos[12];memcpy(pos,v->alias_f0,12);memcpy(v->alias_f0,xyz,12);
  gh_player_idle_input_bindings b={.frame={.init=init,.work=&work,.player=&s->title_player,.scene_at=&s->scene_at}};
  gh_player_idle_input idle={.phase=3};int selected=0;
  C(!gh_game_player_idle_input_00123938(&idle,&b,&selected)&&selected&&u32(v->bytes+0x2f4)==0x3700);
  C(!memcmp(v->bytes+0x580,xyz,12)&&u32(v->bytes+0x598)==u32(area.bytes+0x10));
  memcpy(v->alias_f0,pos,12);w32(v->bytes+0x2f4,0);
 }
 w32(s->room_state.active+0x162c,99);w32(s->room_state.active+0x1630,99);const gh_game_mt pre=init->random;
 work.room=0x701;size_t used=gh_heap_used(heap);C(room_r700_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r700_work.pointer&&gh_heap_used(heap)==used);work.room=0x700;
 gh_game_cockpit *owned=s->cockpit;s->cockpit=NULL;C(room_r700_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&s->r700_stage==6&&!running()&&!u32(s->room_state.active+0x162c)&&!u32(s->room_state.active+0x1630));used=gh_heap_used(heap);C(room_r700_init(s,&pc)==GH_SCENE_CALLEE&&gh_heap_used(heap)==used&&!running());s->cockpit=owned;
 gh_scene_status e=room_r700_init(s,&pc);
 if(flags&0x20000000u){C(e==GH_SCENE_UNSUPPORTED&&pc==0x306528&&s->r700_stage==48&&!running());C(!memcmp(&pre,&init->random,sizeof(pre)));}
 else{
  C(!e&&!pc&&s->r700_stage==53&&running()==((flags&0x40000000u)?1:2));used=gh_heap_used(heap);gh_game_mt ready=init->random;C(!room_r700_init(s,&pc)&&gh_heap_used(heap)==used&&!memcmp(&ready,&init->random,sizeof(ready)));
  if(!flags){const unsigned a=u32(s->room_state.active+0x1610),b=u32(s->room_state.active+0x1614);C(a<5&&b<5&&a!=b&&u32(s->room_state.active+0x1618)==(0xf8000000u&~(0x80000000u>>a)&~(0x80000000u>>b)));C(memcmp(&pre,&ready,sizeof(pre)));}
  if(!flags){check_wave(init);check_arena();check_notice2470(&room,&language);}
  for(unsigned n=0;n<600;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r700_move(s,&pc));
  if(!flags){C(s->r700_frontier==0x126770&&running()==2&&u32(s->room_state.active+4)==0x40000000u);C(!memcmp(&ready,&init->random,sizeof(ready)));}
  /* No player model is bound in this fixture. The retry now reaches PL00 reset. */
  else{C(s->r700_frontier==0x12c418&&!running()&&(u32((const uint8_t*)&work+0x5ec)&0xc0000000u)==0xc0000000u);}
  /* Authored AT14 is a notice button. It is never reclassified as a jump. */
  gh_at_native_unit at;C(!gh_scene_at_find_id_002c3118(&s->scene_at,14,&at)&&at.bytes&&at.bytes[0x35]==2&&at.bytes[0x3b]==8&&u32(at.bytes+0x3c)==0x2470);gh_scene_at_task_request request={at,4,2,0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r700_action_offer(s,&request,&pc));uint8_t copy[0x9c];memcpy(copy,at.bytes,sizeof(copy));request.unit.bytes=copy;C(gh_game_services_r700_action_offer(s,&request,&pc)==GH_AT_UNSUPPORTED);C(gh_game_services_r700_area_action(s,0x2c2138,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  if(!flags){C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x126770);}
 }
 C(hash(raw,rn)==original_hash);C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));C(!gh_heap_release(heap,s->r700_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module)&&!gh_game_cockpit_abort_middle_boss(s->cockpit)&&!gh_game_cockpit_destroy(s->cockpit));gh_id_runtime_destroy(rt);free(id);C(!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_game_world_light_release_presets(light));gh_stage_textures_destroy(textures);free(light);C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(lang);free(s);s=NULL;printf("PASS R700 flags%08x realREL/meshes/SCA/HUD/MT/600Moves/strictstops/cleanup0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,n,0);check(d,elf,n,0x40000000u);check(d,elf,n,0x20000000u);free(elf);gh_disc_close(d);return 0;}
