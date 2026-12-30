#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
static gh_game_services*s;static uint32_t pc;static unsigned aux_calls;
static unsigned room_id;
#define C(x) do{if(!(x)){fprintf(stderr,"R%03X line%d %s pc%x stage%u frontier%x\n",room_id,__LINE__,#x,pc,s?s->side_boss_stage:0,s?s->side_boss_frontier:0);exit(1);}}while(0)
static unsigned running(void){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static uint8_t*load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{int done;gh_room_pack_status pack;gh_room_module_status module;}loader;
static void load_room(void*p,int32_t a){loader*c=p;C(!a);c->pack=gh_game_room_pack_load_0031cc48(&s->room_pack,room_id);if(!c->pack)c->module=gh_room_module_load_002be708(&s->module,room_id);c->done=1;}
static gh_door_status null_aux(void*context,uint32_t address,uint32_t*f){C(context==s);unsigned off=address==0x12ac60?0x698:address==0x12b9f0?0x6a0:0;C(off&&s->title_player.ready&&!u32(s->title_player.view.bytes+off));aux_calls++;*f=0;return GH_DOOR_OK;}
static void check(gh_disc*d,const uint8_t*elf,size_t en,uint32_t flags,int rounding)
{
 s=calloc(1,sizeof(*s));C(s);gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_boot_work work={.room=room_id,.canonical_rate574=1};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=en;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;s->room_pack=(gh_room_pack){.dvd=&dvd,.heap=heap,.threads=s->scenario_threads};loader lc={0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,load_room,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<64;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.pack&&!lc.module&&s->module.init_offset==0x1a0&&s->module.move_offset==(room_id==0x803?0x1f8:0x208)&&!s->module.end_offset&&!running());
 gh_bundle room;C(!gh_game_room_pack_bundle(&s->room_pack,&room));const uint64_t original_hash=hash(room.bytes,room.size);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&s->room_state));s->prepare=prepare;w32(s->room_state.active+4,flags);
 /* Load the actual EMS save page, but deliberately do not construct
  * its boss. This tests the ORIGINAL absent-wrapper branch, not battle/AI. */
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements placements={0};int loaded;C(!gh_em_scene_load_native_00294b98(&placements,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==(room_id==0x804?1:3)&&!init->enemy_top);
 C(!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));int nonnull;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&nonnull)&&nonnull);
 gh_game_math_globals math;C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));s->b.math_globals=&math;
 gh_game_world_light*light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial;C(!gh_scene_mesh_factory_serial_from_elf(elf,en,&serial));s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings mb={textures,light,elf,en};C(!gh_scene_meshes_bind_construction(&s->meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&!gh_scene_actors_0012e670(&s->scene_tables,&room));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,room_id,1));gh_at_native_unit jump;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&jump.bytes[0x36]==0&&jump.bytes[0x35]==1&&jump.bytes[0x3b]==8&&jump.bytes[0x39]==4&&jump.bytes[0x3a]==0x20);const size_t units_before=gh_scene_at_native_unit_count(&s->scene_at);
 size_t ln;uint8_t*lr=load(d,"etc/core_usa.bin",&ln);gh_bundle language;gh_bundle_entry idd;C(!gh_bundle_open(lr,ln,&language)&&!gh_id_find_language_data(&language,&idd));gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*runtime;C(id&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));uint8_t sv[GH_CORE_SAVE_BYTES];gh_core_save_view save={sv,sizeof(sv)};C(!gh_core_save_system_init(save));C(!gh_game_cockpit_create(runtime,id,&init->random,&s->cockpit)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,save));s->b.id=id;s->b.save=save;gh_sound_control sound={0};s->b.sound_control=&sound;
 const gh_game_mt mt=init->random;const unsigned scheduled=!(flags&0x80000000u);work.room=0x802;size_t used=gh_heap_used(heap);C(room_side_boss_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->side_boss_work.pointer&&gh_heap_used(heap)==used);work.room=room_id;
 if(room_id!=0x803){gh_game_cockpit*owned=s->cockpit;s->cockpit=NULL;C(room_side_boss_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&!s->side_boss_stage&&!running());used=gh_heap_used(heap);C(room_side_boss_init(s,&pc)==GH_SCENE_CALLEE&&gh_heap_used(heap)==used&&!running());s->cockpit=owned;}
 C(!room_side_boss_init(s,&pc)&&!pc&&s->side_boss_stage==2&&running()==scheduled);size_t bytes;C(!gh_heap_allocation_bytes(heap,s->side_boss_work,&bytes)&&bytes==0x9c);used=gh_heap_used(heap);C(!room_side_boss_init(s,&pc)&&gh_heap_used(heap)==used&&running()==scheduled&&!memcmp(&mt,&init->random,sizeof(mt)));
 /* The clear tail must preserve the calling thread's FP rounding/flags. */
 fenv_t saved;C(!fegetenv(&saved)&&!fesetround(rounding));C(!feraiseexcept(FE_INVALID));const int exceptions=fetestexcept(FE_ALL_EXCEPT);unsigned disabled_frames=0,first_message=0,last_disabled=0;
 for(unsigned i=0;i<600;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_side_boss_move(s,&pc));if(!(jump.bytes[0x34]&1)){disabled_frames++;last_disabled=i+1;}if(s->side_boss_message_area.bytes&&!first_message)first_message=i+1;}
 C(fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==exceptions&&!fesetenv(&saved));
 const int cleared=scheduled&&(flags&0x40000000u);C(!running()&&!memcmp(&mt,&init->random,sizeof(mt)));
 if(cleared){C(!s->side_boss_frontier&&!s->side_boss_work.pointer&&s->side_boss_message_area.bytes&&!sound.bgm_state_13c&&(jump.bytes[0x34]&1)&&u32(s->room_state.active+4)==(flags|0x80000000u));C(first_message==1&&disabled_frames==76&&last_disabled==76&&gh_scene_at_native_unit_count(&s->scene_at)==units_before+1);
  const uint8_t*p=s->side_boss_message_area.bytes;C(p[0x35]==4&&p[0x39]==1&&p[0x3a]==2&&p[0x3b]==8&&p[0x5e]==0&&p[0x5f]==0x10&&p[0x34]==3&&!memcmp(p+8,math.zero_vector+1,4));
  for(size_t i=0;i<s->meshes.constructed_count;i++){const gh_scene_mesh_object*o;C(!gh_scene_meshes_object_at(&s->meshes,i,&o));const uint8_t*p=o->allocation.pointer;if(p[0x2fd]==3)C((u32(p+0x250)&2)&&u32(p+0x24c)==0x3da3d73e&&u32(p+0x31c)==0x3da3d73e);}
  used=gh_heap_used(heap);C(!room_side_boss_init(s,&pc)&&gh_heap_used(heap)==used&&!running());
  gh_game_action_buttons_reset_001f72c0(&s->action_buttons);gh_scene_at_task_request mr={s->side_boss_message_area,1,2,0x2c2330,0,2};C(!gh_game_services_stage2_action_offer(s,&mr,&pc));uint8_t copy[0x9c];memcpy(copy,mr.unit.bytes,sizeof(copy));mr.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&mr,&pc)==GH_AT_UNSUPPORTED&&gh_game_services_r103_message_action(s,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  /* The real registered2C2330 unit survives failed offers, but neither
   * forged request metadata nor a dead room binding can authorize it. */
  mr.unit = s->side_boss_message_area;
  uint8_t buttons_before[sizeof(s->action_buttons)];
  memcpy(buttons_before, &s->action_buttons, sizeof(buttons_before));
  const unsigned tasks_before = running();
  mr.group = 5;
  C(gh_game_services_stage2_action_offer(s, &mr, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f7858);
  mr.group = 1;
  mr.mode = 14;
  C(gh_game_services_stage2_action_offer(s, &mr, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f7858);
  mr.mode = 2;
  mr.unit.handle ^= 1u;
  C(gh_game_services_stage2_action_offer(s, &mr, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f7858);
  mr.unit = s->side_boss_message_area;
  C(!memcmp(buttons_before, &s->action_buttons, sizeof(buttons_before)) && running() == tasks_before);
  const int module_was_bound = s->module.bound;
  s->module.bound = 0;
  C(gh_game_services_stage2_action_offer(s, &mr, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f7858 &&
    gh_game_services_r103_message_action(s, mr.unit.bytes, &pc) == GH_ACTION_STEP_UNSUPPORTED &&
    pc == 0x2c2330);
  s->module.bound = module_was_bound;
  const unsigned message_room = work.room;
  work.room = 0x800;
  C(gh_game_services_stage2_action_offer(s, &mr, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f7858 &&
    gh_game_services_r103_message_action(s, mr.unit.bytes, &pc) == GH_ACTION_STEP_UNSUPPORTED &&
    pc == 0x2c2330);
  work.room = message_room;
  C(!memcmp(buttons_before, &s->action_buttons, sizeof(buttons_before)) && running() == tasks_before);
  gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
  C(!gh_game_services_stage2_action_offer(s, &mr, &pc) && !pc);
  /* The existing FE_TONEAREST case below executes this same real unit
   * through2C2330, slot1 and2C2368, including its original frontier. */
  gh_at_native_unit duplicate;C(gh_scene_at_add_boss_message_002c2f90(&s->scene_at,0x802,(gh_r207_allocation){0},math.zero_vector,&duplicate)==GH_AT_UNSUPPORTED);
 }else if(scheduled){C(s->side_boss_frontier==0x126770&&u32(s->room_state.active+4)==(flags|0x40000000u)&&!s->checkpoint.captured&&sound.bgm_state_13c==1&&!disabled_frames&&gh_scene_at_native_unit_count(&s->scene_at)==units_before);C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x126770&&!gh_game_services_frontier_module(s));}
 else C(!s->side_boss_frontier&&!s->side_boss_message_area.bytes&&u32(s->room_state.active+4)==flags&&!sound.bgm_state_13c&&!disabled_frames&&gh_scene_at_native_unit_count(&s->scene_at)==units_before);
 /* All three return to R800 via JMP1, with different authored points. */
 if(!scheduled||(cleared&&rounding!=FE_TONEAREST)){gh_menu_state menu={0};C(!gh_scene_message_initialize_002aea18(&s->scene_ui,&menu,&room,0));gh_display_state display={0};gh_screen_fade fade={0};C(!gh_display_state_from_elf(&display,elf,en)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_game_loop loop={.work=&work,.game_state={4}};gh_game_door_bindings b={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.messages=&s->scene_ui,.prepare=&s->prepare,.player=&s->title_player,.scene_step=&s->step,.fade=&fade,.display=&display,.external=null_aux,.context=s};C(!gh_game_door_from_elf(&s->door,elf,en));gh_game_action_buttons_reset_001f72c0(&s->action_buttons);gh_scene_at_task_request q={jump,4,0x20,0x2c2078,0,2};C(!gh_game_services_stage2_action_offer(s,&q,&pc));uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED&&gh_game_services_room_jump_action(s,&b,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);q.unit=jump;int enabled;C(!gh_scene_at_set_enabled(&s->scene_at,jump,0,&enabled));C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);C(!gh_scene_at_set_enabled(&s->scene_at,jump,1,&enabled));aux_calls=0;C(!gh_game_services_room_jump_action(s,&b,jump.bytes,&pc)&&!pc&&s->door.target_room==0x800&&s->door.point==(room_id==0x803?6:room_id==0x805?4:2)&&s->door.kind==1&&s->door.flags==2&&!s->door.force3a&&aux_calls==2&&fade.time==30);}
 if(cleared&&rounding==FE_TONEAREST){gh_menu_state menu={0};C(!gh_scene_message_initialize_002aea18(&s->scene_ui,&menu,&room,0));C(!gh_game_services_r103_message_action(s,s->side_boss_message_area.bytes,&pc)&&running()==1);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);C(s->scenario_scalar[0xd8]==0&&s->scenario_scalar[0xd9]==0x10);C(s->side_boss_frontier==0x126770&&!running());C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x126770&&!gh_game_services_frontier_module(s));}
 C(hash(room.bytes,room.size)==original_hash&&!memcmp(&mt,&init->random,sizeof(mt)));C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));if(s->side_boss_work.pointer)C(!gh_heap_release(heap,s->side_boss_work));C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_game_world_light_release_presets(light));gh_stage_textures_destroy(textures);free(light);C(!gh_game_cockpit_abort_middle_boss(s->cockpit));gh_game_cockpit_destroy(s->cockpit);gh_id_runtime_destroy(runtime);free(id);free(lr);C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_game_room_pack_release(&s->room_pack)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(s);s=NULL;printf("PASS R%03X %08x round%d trueREL/pack/SCA/HUD/600Moves/nativeTask/0MT/heap0 disabled%u\n",room_id,flags,rounding,disabled_frames);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc(n);C(elf&&fread(elf,1,n,f)==(size_t)n);fclose(f);for(room_id=0x803;room_id<=0x805;room_id++){check(d,elf,n,0,FE_TONEAREST);check(d,elf,n,0x40000000u,FE_TONEAREST);check(d,elf,n,0x40000000u,FE_UPWARD);check(d,elf,n,0x40000000u,FE_DOWNWARD);check(d,elf,n,0x80000000u,FE_TONEAREST);check(d,elf,n,0xc0000000u,FE_TONEAREST);}free(elf);gh_disc_close(d);return 0;}
