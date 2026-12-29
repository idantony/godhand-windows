#include "game_services.h"
#include "../core/game_gate.h"
#include "../core/sound_scene_tick.h"
#include "../platform/audio_startup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {
 gh_game_services_bindings bindings;gh_game_services *services;gh_game_gate gate;
 gh_audio_registry *audio;gh_bgm_requests *bgm;gh_game_event event;gh_display_state display;gh_screen_fade fade;gh_disc *disc;gh_sound_control sound_control;gh_sound_scene sound_scene;int main_returned,assets_returned;gh_game_status main_result,assets_result;
 unsigned calls[4];
} context;
static void warm_arena_phases(context *);
static int cover(void*p,gh_game_loop*l){context*c=p;(void)l;return gh_game_gate_002a6ca8(&c->gate);}
static int modal(void*p,gh_game_loop*l){context*c=p;(void)l;return gh_game_gate_002a6da8(&c->gate);}
static int state0(void*p,gh_game_loop*l){context*c=p;c->calls[0]++;return gh_game_init_002a5b18(c->bindings.init,c->bindings.work,&l->game_state[0],c->bindings.rate,c->bindings.save);}
static void warm_stage_reentry(context *);
static int state1(void*p,gh_game_loop*l){context*c=p;(void)l;c->calls[1]++;if(!c->services){gh_game_services_status e=gh_game_services_create(&c->bindings,&c->services);if(e)return e;
 uint32_t collected_frontier=1;
 CHECK(!gh_game_services_collect_deferred_enemies(c->services,&collected_frontier)&&!collected_frontier);
 CHECK(gh_game_services_collect_deferred_enemies(c->services,NULL)==GH_SERVICES_ARGUMENT);
 CHECK(gh_game_services_collect_deferred_enemies(NULL,&collected_frontier)==GH_SERVICES_ARGUMENT);
 gh_r207_allocation room_work_owners[GH_DEFAULT_ROOM_WORK_COUNT];
 CHECK(!gh_game_services_default_room_work_owners(c->services,room_work_owners)&&!room_work_owners[0].pointer&&!room_work_owners[1].pointer);
 for(unsigned wi=0;wi<GH_DEFAULT_ROOM_WORK_COUNT;wi++)CHECK(!room_work_owners[wi].pointer);
 CHECK(gh_game_services_default_room_work_owners(c->services,NULL)==GH_SERVICES_ARGUMENT);
 gh_r207_allocation tutorial_owner;size_t tutorial_bytes;
 CHECK(!gh_game_services_tutorial_owner(c->services,&tutorial_owner,&tutorial_bytes)&&!tutorial_owner.pointer&&!tutorial_bytes);
 CHECK(gh_game_services_tutorial_owner(c->services,NULL,&tutorial_bytes)==GH_SERVICES_ARGUMENT);
 gh_game_services_scene_view scene;CHECK(gh_game_services_get_scene_view(c->services,&scene)==GH_SERVICES_OK);
 CHECK(scene.scenario_bytes_size==0x114&&scene.scenario_bytes[15]==0x3f&&scene.scenario_bytes[0x112]==0);scene.scenario_bytes[0x14]=0xa5;
 memset(scene.scene_buffer_a,0xa5,scene.scene_buffer_a_size);memset(scene.scene_buffer_b,0xa5,scene.scene_buffer_b_size);*scene.main_word4=999;
 for(unsigned i=0;i<scene.main_record_count;i++){scene.main_records[i].kind=123;scene.main_records[i].handle=777;scene.main_records[i].field=99;}
 }int result=gh_game_services_state1(c->services);if(!result){warm_stage_reentry(c);warm_arena_phases(c);}return result;}
static int state2(void*p,gh_game_loop*l){context*c=p;(void)l;c->calls[2]++;return gh_game_services_state2(c->services);}
static int state3(void*p,gh_game_loop*l){context*c=p;(void)l;c->calls[3]++;return gh_game_services_state3(c->services);}
static void warm_stage_reentry(context *c){
 gh_game_services_scene_view scene;CHECK(!gh_game_services_get_scene_view(c->services,&scene));
 /* A pending SetEffect cursor cannot be rebound to a later call,
  * another owner or an actor-attached ABI. Refusal must not consume MT. */
 {
   gh_game_mt before = c->bindings.init->random;
   gh_effect_create_call call = {0};
   uint32_t pc = 99;
   const gh_effect_create_request request = {.bank = 1, .index = 6, .mode = -1, .selector = -1};
   CHECK(!gh_effect_create_begin(&call, &request));
   gh_effect_create_call saved = call;
   CHECK(gh_game_services_set_effect_00306528(c->services, &call, 1, 7, &pc) == GH_EFFECT_ARGUMENT && !pc &&
         !memcmp(&call, &saved, sizeof(call)));
   CHECK(gh_game_services_set_effect_00306528(c->services, &call, 0, 6, &pc) == GH_EFFECT_ARGUMENT &&
         !memcmp(&call, &saved, sizeof(call)));
   call.request.actor = &scene.title_player->view;
   saved = call;
   CHECK(gh_game_services_set_effect_00306528(c->services, &call, 1, 6, &pc) == GH_EFFECT_ARGUMENT &&
         !memcmp(&call, &saved, sizeof(call)));
   call.request.actor = NULL;
   call.random_identity = &before;
   saved = call;
   CHECK(gh_game_services_set_effect_00306528(c->services, &call, 1, 6, &pc) == GH_EFFECT_ARGUMENT &&
         !memcmp(&call, &saved, sizeof(call)));
   call.random_identity = NULL;
   call.identity = NULL;
   saved = call;
   CHECK(gh_game_services_set_effect_00306528(c->services, &call, 1, 6, &pc) == GH_EFFECT_ARGUMENT &&
         !memcmp(&call, &saved, sizeof(call)));
   CHECK(gh_game_services_set_effect_00306528(NULL, &call, 1, 6, &pc) == GH_EFFECT_ARGUMENT &&
         !memcmp(&before, &c->bindings.init->random, sizeof(before)));
 }
 gh_game_cockpit *cockpit=scene.cockpit;gh_game_children *children=*c->bindings.children;
 gh_stage_textures *textures=c->bindings.stage->textures;gh_stage_texture_cursor cursor,before_cursor;
 CHECK(!gh_stage_texture_cursor_get(textures,&before_cursor));
 gh_id_state *id=c->bindings.id,*before=malloc(sizeof(*before));CHECK(before);*before=*id;
 const gh_font_state font=*c->bindings.font;const gh_game_mt random=c->bindings.init->random;
 const void *core=c->bindings.assets->core.pointer;const uint64_t epoch=gh_game_services_ui_resource_epoch(c->services);
 CHECK(id->pool_used==405&&id->job_count==39&&gh_game_cockpit_ready(cockpit));
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_ARGUMENT);
 c->bindings.loop->game_state[0]=0;
 size_t core_size=c->bindings.assets->core_size;c->bindings.assets->core_size--;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY);
 c->bindings.assets->core_size=core_size;
 gh_r207_allocation core_owner=c->bindings.assets->core;c->bindings.assets->core.owner=NULL;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY);
 c->bindings.assets->core=core_owner;
 CHECK(!memcmp(before,id,sizeof(*before))&&gh_game_cockpit_ready(cockpit));
 gh_id_pool_run foreign;int freed=0;
 CHECK(!gh_id_pool_allocate_002ace48(*c->bindings.runtime,1,777,0,&foreign));
 *before=*id;
 const uint32_t used=id->pool_used,runs=id->job_count;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY);
 CHECK(id->pool_used==used&&id->job_count==runs&&gh_game_cockpit_ready(cockpit));
 CHECK(!memcmp(before,id,sizeof(*before)));
 CHECK(!gh_id_pool_release_002acf30(*c->bindings.runtime,foreign,777,&freed)&&freed);
 *before=*id;
 CHECK(scene.effects&&!scene.effects->native);
 scene.effects->native_shutdown=1;scene.effects->event_registered_41c=1;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY&&scene.effects->native_shutdown);
 scene.effects->event_registered_41c=0;
 gh_camera_envelope *camera=c->bindings.camera_envelope;
 const gh_actor_model *original=camera->player_model;CHECK(original);
 gh_actor_model other={0};camera->player_model=&other;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY&&camera->player_model==&other);
 camera->player_model=NULL;
 CHECK(!gh_game_services_prepare_main_reentry(c->services)&&!scene.effects->native_shutdown&&camera->player_model==original);
 c->bindings.assets->core_size--;
 CHECK(gh_game_services_prepare_main_reentry(c->services)==GH_SERVICES_BUSY);
 c->bindings.assets->core_size=core_size;
 CHECK(!gh_game_services_prepare_main_reentry(c->services));
 CHECK(!memcmp(before,id,sizeof(*before))&&!memcmp(&random,&c->bindings.init->random,sizeof(random)));
 CHECK(gh_game_services_ui_resource_epoch(c->services)==epoch);
 CHECK(!gh_game_init_002a5b18(c->bindings.init,c->bindings.work,&c->bindings.loop->game_state[0],c->bindings.rate,c->bindings.save));
 CHECK(!gh_game_services_state1(c->services)&&c->bindings.loop->game_state[0]==2);
 CHECK(!gh_game_services_get_scene_view(c->services,&scene)&&scene.cockpit==cockpit);
 CHECK(*c->bindings.children==children&&c->bindings.stage->textures==textures&&c->bindings.assets->core.pointer==core);
 CHECK(id->pool_used==405&&id->job_count==39&&gh_game_cockpit_ready(cockpit));
 CHECK(!memcmp(&font,c->bindings.font,sizeof(font)));
 CHECK(!gh_stage_texture_cursor_get(textures,&cursor)&&!memcmp(&cursor,&before_cursor,sizeof(cursor)));
 CHECK(gh_game_services_ui_resource_epoch(c->services)==epoch+1);
 c->bindings.loop->game_state[0]=1;
 CHECK(gh_game_services_state1(c->services)==GH_SERVICES_BUSY);
 c->bindings.loop->game_state[0]=2;
 free(before);puts("PASS warm Main0/1 real stage reinit: same Cockpit/texture/font/children owners,405 IDs39 runs, foreign owner rejected unchanged");
}
static void warm_arena_phases(context *c)
{
 gh_game_services_scene_view v;CHECK(!gh_game_services_get_scene_view(c->services,&v));
 gh_heap *heap=c->bindings.assets->heap;size_t baseline=gh_heap_used(heap);uint32_t f;
 gh_r207_allocation persistent={0};CHECK(!gh_heap_allocate(heap,80,16,&persistent));
 memset(persistent.pointer,0x5a,80);
 CHECK(!gh_game_services_arena_phase_0030ecf8(c->services,1,0x754200,&f)&&!f);
 CHECK(gh_game_services_arena_phase_0030ecf8(c->services,0,0x754200,&f)==GH_SERVICES_FRONTIER&&f==0x30ecf8);
 CHECK(gh_game_services_arena_phase_0030ecf8(c->services,1,0x754210,&f)==GH_SERVICES_FRONTIER&&f==0x30ed5c);
 CHECK(gh_game_services_arena_phase_0030ecf8(c->services,1,0x754230,&f)==GH_SERVICES_FRONTIER&&f==0x30ed74);
 CHECK(gh_game_services_arena_phase_0030ecf8(c->services,1,0x1234,&f)==GH_SERVICES_ARGUMENT);
 static const uint32_t arenas[]={0x754c20,0x754240,0x754c10};
 for(unsigned i=0;i<3;i++){
  CHECK(!gh_heap_allocate(heap,64,16,&v.pools->arenas[i].allocation));
  v.pools->heap=heap;v.pools->arenas[i].bytes=64;v.pools->arenas[i].live_allocations=1;
  void *backing=v.pools->arenas[i].allocation.pointer;
  CHECK(gh_game_services_arena_phase_0030ecf8(c->services,1,arenas[i],&f)==GH_SERVICES_BUSY&&f==0x2a9680);
  CHECK(v.pools->arenas[i].allocation.pointer==backing);
  v.pools->arenas[i].live_allocations=0;
  gh_room_object_binding object={.object=&object};v.pools->objects=&object;v.pools->object_slots=1;
  CHECK(gh_game_services_arena_phase_0030ecf8(c->services,1,arenas[i],&f)==GH_SERVICES_BUSY&&f==0x30f8b0);
  CHECK(v.pools->arenas[i].allocation.pointer==backing);v.pools->objects=NULL;v.pools->object_slots=0;
  CHECK(!gh_game_services_arena_phase_0030ecf8(c->services,1,arenas[i],&f)&&!f&&!v.pools->arenas[i].allocation.pointer);
  CHECK(!gh_game_services_arena_phase_0030ecf8(c->services,1,arenas[i],&f));
 }
 CHECK(!gh_heap_allocate(heap,128,16,&v.room_pack->allocation));
 v.room_pack->allocated_bytes=128;v.room_pack->file_bytes=128;v.room_pack->room=0x20;
 const gh_font_slot saved=c->bindings.font->slots[4];
 c->bindings.font->slots[4].mst=v.room_pack->allocation.pointer;c->bindings.font->slots[4].mst_size=128;
 const gh_bundle_entry common_seh=v.sound_scene->seh;
 v.sound_scene->seh=(gh_bundle_entry){.bytes=v.room_pack->allocation.pointer,.size=128};
 CHECK(!gh_game_services_arena_phase_0030ecf8(c->services,1,0x754220,&f)&&!f);
 CHECK(!v.room_pack->allocation.pointer&&!c->bindings.font->slots[4].mst&&!v.sound_scene->seh.bytes);
 CHECK(!gh_game_services_arena_phase_0030ecf8(c->services,1,0x754220,&f));
 c->bindings.font->slots[4]=saved;v.sound_scene->seh=common_seh;
 for(unsigned i=0;i<80;i++)CHECK(((unsigned char*)persistent.pointer)[i]==0x5a);
 CHECK(!gh_heap_release(heap,persistent)&&gh_heap_used(heap)==baseline);
}
static void main_task(void*p,int32_t arg){context*c=p;(void)arg;gh_game_platform platform={.context=c,.dvd_cover=cover,.modal_input=modal,.states={state0,state1,state2,state3,NULL,NULL}};c->main_result=gh_game_main_002a5998(c->bindings.loop,&platform);c->main_returned=1;}
static int sound(void*p){context*c=p;gh_audio_status e=gh_audio_startup_load(c->audio,c->disc);if(e)return e;
 if(!c->sound_control.initialized&&gh_sound_control_from_startup(&c->sound_control,c->disc,c->audio))return 1;
 if(!c->sound_scene.startup_bound&&gh_sound_scene_from_startup(&c->sound_scene,&c->sound_control,c->audio))return 1;
 if(!c->bgm){size_t bytes=(size_t)gh_disc_boot_elf_size(c->disc);uint8_t*elf=malloc(bytes);gh_adx_key key;
  CHECK(elf&&!gh_disc_read_boot_elf(c->disc,0,elf,bytes)&&!gh_adx_key_from_elf(elf,bytes,&key)&&!gh_game_event_from_elf(&c->event,elf,bytes)&&!gh_display_state_from_elf(&c->display,elf,bytes));free(elf);CHECK(!gh_display_static_initialize_002a48a8(&c->display,1,0xffff));
  CHECK(!gh_bgm_requests_create(c->audio,&c->sound_control,c->disc,c->bindings.assets->heap,&c->bgm)&&!gh_bgm_requests_enable_native(c->bgm,&key,1,GH_BGM_GAIN_NATIVE_DB_REFERENCE));c->bindings.bgm_requests=c->bgm;
 }return 0;
}
static void assets_task(void*p,int32_t arg){context*c=p;(void)arg;c->assets_result=gh_game_assets_0030d5c8(c->bindings.assets,gh_core_save_costume(c->bindings.save));c->assets_returned=1;}
static void *payload(gh_disc*d,const char*path,size_t*bytes){size_t index;gh_disc_entry e;CHECK(gh_disc_find(d,path,&index)==GH_DISC_OK&&gh_disc_entry_at(d,index,&e)==GH_DISC_OK);void*p=malloc((size_t)e.size);CHECK(p&&gh_disc_read(d,index,0,p,(size_t)e.size)==GH_DISC_OK);*bytes=(size_t)e.size;return p;}
#include "r102_return_jump_fixture.inc"
static void roulette_command(context *c,gh_game_services_scene_view *scene)
{
 uint8_t *player=scene->title_player->view.bytes,saved[0x1660];
 CHECK(player&&scene->title_player->view.size>=sizeof(saved));
 memcpy(saved,player,sizeof(saved));
 const int16_t original_room=c->bindings.work->room;
 const uint32_t flags_b0=c->sound_control.flags_b0,flags_ac=c->sound_control.flags_ac;
 const uint16_t rooms[]={0x100,0x103,0x104,0x200,0x103};
 for(unsigned i=0;i<sizeof(rooms)/sizeof(rooms[0]);++i){
  memcpy(player,saved,sizeof(saved));c->bindings.work->room=rooms[i];
  memset(player+0x698,0,4);memset(player+0x6a0,0,4);memset(player+0x161c,0,4);
  memcpy(player+0x2f4,&(uint32_t){0x00012b00},4);
  memcpy(player+0x165c,&(uint32_t){1},4);memcpy(player+0x640,&(uint32_t){1},4);
  c->sound_control.flags_b0=flags_b0|0x400000u;c->sound_control.flags_ac=flags_ac|0x400000u;
  uint32_t frontier;
  CHECK(!gh_game_services_roulette_command_00125f38(c->services,i==4?11:14,&frontier)&&!frontier);
  CHECK(!memcmp(player+0x2f4,&(uint32_t){i==4?0x2900:0x2300},4)&&
        !memcmp(player+0x165c,&(uint32_t){0},4)&&
        !memcmp(player+0x54c,&(uint32_t){0x41f00000},4)&&player[0x648]==0x5a&&
        !(c->sound_control.flags_b0&0x400000u)&&!(c->sound_control.flags_ac&0x400000u));
 }
 for(unsigned trial=0;trial<8;++trial){
  memcpy(player,saved,sizeof(saved));c->bindings.work->room=trial==1?0x101:0x100;
  memset(player+0x698,0,4);memset(player+0x6a0,0,4);memset(player+0x161c,0,4);
  memcpy(player+0x2f4,&(uint32_t){0x00012b00},4);
  if(trial>=2&&trial<=5)++player[0x2f4+trial-2];
  if(trial>=6)memcpy(player+(trial==6?0x698:0x6a0),&(uint32_t){1},4);
  uint8_t before[0x1660];memcpy(before,player,sizeof(before));
  uint32_t frontier;
  CHECK(gh_game_services_roulette_command_00125f38(c->services,trial<2?(trial?32:31):14,&frontier)==GH_SCENE_STEP_UNSUPPORTED&&
        frontier==(trial==6?0x12ac28u:trial==7?0x12b928u:0x125f38u)&&
        !memcmp(before,player,sizeof(before)));
 }
 memcpy(player,saved,sizeof(saved));c->bindings.work->room=original_room;
 c->sound_control.flags_b0=flags_b0;c->sound_control.flags_ac=flags_ac;
 puts("PASS original Roulette handoffs, table bounds, state and retry guards");
}
int main(int argc,char**argv){
 gh_disc*disc;CHECK(argc==2&&gh_disc_open(argv[1],&disc)==GH_DISC_OK);size_t core_bytes,language_bytes;
 void*core=payload(disc,"etc/core.bin",&core_bytes),*language=payload(disc,"etc/core_usa.bin",&language_bytes);gh_bundle bundle;gh_bundle_entry idd;
 CHECK(gh_bundle_open(language,language_bytes,&bundle)==GH_BUNDLE_OK&&gh_id_find_language_data(&bundle,&idd)==GH_MENU_OK);
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(elf_size);CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 for(unsigned borrowed=0;borrowed<2;borrowed++){
  gh_boot_work work={0};work.language=1;work.room=0x20;gh_game_init_state*init=calloc(1,sizeof(*init));gh_stage_case1*stage=calloc(1,sizeof(*stage));gh_id_state*id=calloc(1,sizeof(*id));
  gh_game_children*children=NULL,*original_child=NULL;gh_id_state*id_global=id;gh_id_runtime*runtime;gh_font_state font={0};gh_menu_state menu={0};gh_heap*heap;gh_dvd_jobs dvd;
  gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;
  gh_game_assets assets={0};gh_game_loop loop={0};uint8_t save_bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_bytes,sizeof(save_bytes)};float rate=0;
  CHECK(init&&stage&&id&&gh_heap_create(32*1024*1024,&heap)==GH_MEM_OK);gh_dvd_jobs_init(&dvd,disc);
  CHECK(gh_task_threads_create(&manager,&threads)==GH_THREAD_OK);gh_game_init_state_initialize(init);CHECK(gh_core_save_system_init(save)==GH_INIT_OK);
  CHECK(gh_id_system_init_002acc70(id,&idd)==GH_MENU_OK&&gh_id_runtime_create(id,1,&runtime)==GH_ID_OK);
  if(borrowed){CHECK(gh_game_children_create(NULL,&children)==GH_CHILD_OK);original_child=children;}
  assets=(gh_game_assets){.work=&work,.dvd=&dvd,.heap=heap,.threads=threads};loop=(gh_game_loop){.work=&work,.threads=threads};
  uint8_t em_set_first_byte=0xa5;context c={.disc=disc};gh_movie_pool*movie_pool;CHECK(gh_movie_pool_create_002b4960(&movie_pool)==GH_MOVIE_OK);CHECK(gh_audio_registry_create(&c.audio)==GH_AUDIO_OK);assets.sound_context=&c;assets.sound_startup=sound;
  gh_camera_envelope camera={.loaded=1};
  c.bindings = (gh_game_services_bindings){.boot_elf = elf,
                                           .boot_elf_bytes = elf_size,
                                           .camera_envelope = &camera,
                                           .assets = &assets,
                                           .loop = &loop,
                                           .init = init,
                                           .stage = stage,
                                           .children = &children,
                                           .save = save,
                                           .rate = &rate,
                                           .work = &work,
                                           .threads = threads,
                                           .id = id,
                                           .id_global = &id_global,
                                           .runtime = &runtime,
                                           .font = &font,
                                           .menu = &menu,
                                           .core_bin = core,
                                           .core_bin_size = core_bytes,
                                           .language = &bundle,
                                           .sound_control = &c.sound_control,
                                           .movie_pool = movie_pool,
                                           .audio_registry = c.audio,
                                           .em_set_first_byte = &em_set_first_byte,
                                           .sound_scene = &c.sound_scene,
                                           .event = &c.event,
                                           .display = &c.display,
                                           .fade = &c.fade};
  c.gate=(gh_game_gate){.work=&work,.dvd=&dvd,.threads=threads,.game_state=loop.game_state};int32_t slot;
  CHECK(gh_task_threads_start(threads,0,main_task,&c,0,&slot)==GH_THREAD_OK&&slot==0);
  CHECK(gh_task_threads_start(threads,2,assets_task,&c,0,&slot)==GH_THREAD_OK&&slot==2);
  unsigned visits=0;while((!c.main_returned||!c.assets_returned)&&visits<200){CHECK(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK);CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);if(c.sound_scene.startup_bound)CHECK(!gh_sound_scene_tick_002caf28(&c.sound_scene,&work,children));if(c.bgm)CHECK(!gh_bgm_requests_update_002d0938(c.bgm,&work));visits++;}
  CHECK(c.main_returned&&c.assets_returned&&c.main_result==GH_GAME_UNAVAILABLE&&c.assets_result==GH_GAME_OK);
  for(unsigned i=0;i<4;i++)CHECK(c.calls[i]==1);CHECK(c.services&&loop.game_state[0]==4&&rate==.5f);
  gh_game_services_snapshot snapshot;gh_game_services_inspect(c.services,&snapshot);
  CHECK(snapshot.frontier==0&&snapshot.cockpit_ready&&snapshot.id_entries==443&&snapshot.id_runs==40&&!snapshot.scenario_active&&snapshot.room_loaded&&snapshot.room_pools_ready);
  gh_game_services_scene_view scene;CHECK(gh_game_services_get_scene_view(c.services,&scene)==GH_SERVICES_OK);
  CHECK(scene.root->assets==&assets&&scene.root->init==init&&scene.root->children==&children&&scene.root->loop==&loop);
  roulette_command(&c,&scene);
  if(!borrowed)r102_return_jump(&c,&scene);
  CHECK(scene.scenario->records!=records&&scene.scenario->count==16&&scene.scenario_threads!=threads&&scene.scenario_bytes[0x14]==0xa5);
  CHECK(!em_set_first_byte&&scene.module->bound&&scene.module->hook4.kind==GH_SCENE_HOOK_ABSENT&&scene.module->hook8.kind==GH_SCENE_HOOK_NATIVE&&scene.module->hook12.kind==GH_SCENE_HOOK_NATIVE);
  CHECK(scene.title_player->ready&&scene.title_player->view.alias_f0==scene.title_player->view.bytes+0xb0&&scene.scene_tables->actors_ready&&!scene.collision_solids->unit_head);
  CHECK(scene.world_light->ready&&scene.model_packets->packet_count3c==0&&scene.sound_scene==&c.sound_scene);
  CHECK(scene.effects->ready&&scene.filters->ready&&scene.effects->resources[0].kind==0);
  CHECK(scene.sound_scene->ready&&scene.sound_scene->registry==c.audio&&scene.collision_pairs->records.pointer&&scene.collision_pairs->count==400);
  CHECK(scene.room_pack->loaded&&scene.room_pack->file_bytes==25568&&scene.pools->initialized&&scene.pl_camera->identity==&init->camera);
  CHECK(scene.room_state->active==scene.prepare->fields+8&&!*scene.main_word4&&scene.main_record_count==32);
  for(unsigned i=0;i<32;i++)CHECK(scene.main_records[i].kind==0xffff&&scene.main_records[i].handle==-1&&!scene.main_records[i].field);
  for(size_t i=0;i<scene.scene_buffer_a_size;i++)CHECK(!scene.scene_buffer_a[i]);for(size_t i=0;i<scene.scene_buffer_b_size;i++)CHECK(!scene.scene_buffer_b[i]);
  {uint32_t f;void *pack=scene.room_pack->allocation.pointer;size_t used=gh_heap_used(heap);
   CHECK(gh_game_services_arena_phase_0030ecf8(c.services,1,0x754220,&f)==GH_SERVICES_BUSY&&f==0x2a94f0);
   CHECK(scene.room_pack->allocation.pointer==pack&&gh_heap_used(heap)==used);}
  CHECK(scene.title&&scene.checkpoint->captured&&scene.scene_ui->ready&&scene.scene_at->ready&&scene.step->cooldown_1b0==15&&scene.room_texture_ready);
  gh_r020_title_view title_view;CHECK(!gh_r020_title_inspect(scene.title,&title_view)&&title_view.initialized&&title_view.exit_registered&&title_view.id_base->entry_count==38);
  CHECK(scene.event==&c.event&&scene.display==&c.display&&scene.root->bgm_requests==c.bgm&&scene.scenario_exit->kind==GH_SCENE_HOOK_NATIVE);
  int32_t selected;CHECK(gh_bgm_requests_scene_event(c.bgm,&selected)&&selected==2&&!gh_bgm_requests_active(c.bgm));
  CHECK(loop.failed_entry==0x2a6690); /*case3completed;thisfixturedoesnotinstallstate4*/
  CHECK(id_global==id&&children&&(borrowed?children==original_child:1));CHECK(stage->global_slots.count==80&&stage->room_slots.count==32&&stage->skills.image&&stage->skills.count==114);
  CHECK(stage->assets==&assets&&stage->game_state==loop.game_state&&init->active_camera==&init->camera);
  if(!borrowed){gh_game_children*created=children;children=NULL;CHECK(gh_game_services_destroy(c.services)==GH_SERVICES_BUSY);children=created;}
  gh_stage_textures*created_texture=stage->textures;stage->textures=NULL;CHECK(gh_game_services_destroy(c.services)==GH_SERVICES_BUSY);stage->textures=created_texture;
  /* A laterindependentIDallocationmustblockdestruction beforeownermutation. */
  gh_id_pool_run later;int freed;CHECK(gh_id_pool_allocate_002ace48(runtime,1,777,0,&later)==GH_ID_OK);
  CHECK(gh_game_services_destroy(c.services)==GH_SERVICES_BUSY);gh_game_services_inspect(c.services,&snapshot);CHECK(snapshot.cockpit_ready&&children);
  CHECK(gh_id_pool_release_002acf30(runtime,later,777,&freed)==GH_ID_OK&&freed);
  CHECK(gh_game_services_destroy(c.services)==GH_SERVICES_OK);c.services=NULL;CHECK(c.sound_scene.startup_bound&&!c.sound_scene.ready&&c.sound_scene.registry==c.audio);
  CHECK(id->pool_used==0&&id->job_count==0&&!stage->global_slots.configured&&!stage->room_slots.configured&&!stage->textures&&!stage->skills.image);
  CHECK(borrowed?children==original_child:children==NULL);if(children)gh_game_children_destroy(children);
  CHECK(gh_task_threads_destroy(threads)==GH_THREAD_OK&&gh_id_runtime_destroy(runtime)==GH_ID_OK);
  gh_bgm_requests_destroy(c.bgm);CHECK(gh_game_assets_release(&assets)==GH_GAME_OK&&gh_heap_used(heap)==0&&gh_heap_destroy(heap)==GH_MEM_OK);
  CHECK(gh_movie_pool_destroy(movie_pool)==GH_MOVIE_OK);gh_audio_registry_destroy(c.audio);free(init);free(stage);free(id);
  printf("services %s child identity: true GameMain0/1/2/3,443entries40runs, assets finished %u ticks, realcase3complete->state4boundary2A6690, all owned resources released\n",borrowed?"borrowed":"owned",visits);
 }
 free(elf);
 free(core);
 free(language);
 gh_disc_close(disc);
 puts(
     "PASS actual GameMain/DVD/audio/assets integrated services, canonical identity, nested Scenario lifetime and safe cleanup");
 return 0;
}
