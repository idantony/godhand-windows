#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
static gh_game_services*s;static uint32_t pc;static unsigned aux_calls;
#define C(x) do{if(!(x)){fprintf(stderr,"R800 line%d %s pc%x stage%u\n",__LINE__,#x,pc,s?s->side_encounter_stage:0);exit(1);}}while(0)
static unsigned running(void){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{int done;gh_room_pack_status pack;gh_room_module_status module;}loader;
static void load_room(void*p,int32_t a){loader*c=p;C(!a);c->pack=gh_game_room_pack_load_0031cc48(&s->room_pack,0x800);if(!c->pack)c->module=gh_room_module_load_002be708(&s->module,0x800);c->done=1;}
static gh_door_status null_aux(void*context,uint32_t address,uint32_t*f){C(context==s);unsigned off=address==0x12ac60?0x698:address==0x12b9f0?0x6a0:0;C(off&&s->title_player.ready&&!u32(s->title_player.view.bytes+off));aux_calls++;*f=0;return GH_DOOR_OK;}
static void check(gh_disc*d,const uint8_t*elf,size_t en,uint32_t flags,unsigned exercise)
{
 s=calloc(1,sizeof(*s));C(s);gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_boot_work work={.room=0x800,.canonical_rate574=1};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=en;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;s->room_pack=(gh_room_pack){.dvd=&dvd,.heap=heap,.threads=s->scenario_threads};loader lc={0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,load_room,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<64;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.pack&&!lc.module&&s->module.init_offset==0x1a0&&s->module.move_offset==0x228&&!running());
 gh_bundle room;C(!gh_game_room_pack_bundle(&s->room_pack,&room));const uint64_t original_hash=hash(room.bytes,room.size);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x800,&state)&&!gh_room_state_select_002bebc8(&prepare,0x800,0,&s->room_state));s->prepare=prepare;w32(s->room_state.active+4,flags);
 C(!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));int nonnull;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&nonnull)&&nonnull);
 gh_game_world_light*light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial;C(!gh_scene_mesh_factory_serial_from_elf(elf,en,&serial));s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings mb={textures,light,elf,en};C(!gh_scene_meshes_bind_construction(&s->meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&!gh_scene_actors_0012e670(&s->scene_tables,&room));
 const gh_game_mt mt=init->random;const unsigned scheduled=!(flags&0x80000000u);work.room=0x802;size_t used=gh_heap_used(heap);C(room_r800_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->side_encounter_work.pointer&&gh_heap_used(heap)==used);work.room=0x800;
 C(room_r800_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2c2750&&s->side_encounter_stage==1&&running()==scheduled);used=gh_heap_used(heap);C(room_r800_init(s,&pc)==GH_SCENE_CALLEE&&gh_heap_used(heap)==used&&running()==scheduled);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x800,1)&&!room_r800_init(s,&pc)&&!pc&&s->side_encounter_stage==2&&running()==scheduled);used=gh_heap_used(heap);C(!room_r800_init(s,&pc)&&gh_heap_used(heap)==used&&running()==scheduled&&!memcmp(&mt,&init->random,sizeof(mt)));
 gh_at_native_unit gondola;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,7,&gondola)&&gondola.bytes&&gondola.bytes[0x36]==0&&gondola.bytes[0x79]==7&&gondola.bytes[0x3b]==8&&u32(gondola.bytes+0x3c)==0x328&&gondola.bytes[0x44]==0xff);
 for(unsigned i=0;i<600;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_side_encounter_move(s,&pc));
 if(scheduled){const uint32_t pose[]={0x3efae148,0x3ca3d70a,0x41fa147b};C(s->side_encounter_frontier==0x126770&&!running()&&!memcmp(s->title_player.view.alias_f0,pose,12)&&u32(s->title_player.view.bytes+0x104)==0x40400000&&u32(s->room_state.active+4)==(flags|0x80000000u));}
 else C(!s->side_encounter_frontier&&!running()&&u32(s->room_state.active+4)==flags);
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);gh_scene_at_task_request gr={gondola,4,0x20,0x2c2138,0,2};C(!gh_game_services_r800_action_offer(s,&gr,&pc));uint8_t copy[0x9c];memcpy(copy,gondola.bytes,sizeof(copy));gr.unit.bytes=copy;C(gh_game_services_r800_action_offer(s,&gr,&pc)==GH_AT_UNSUPPORTED);C(gh_game_services_r800_gondola_action(s,0x2c2138,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);gr.unit=gondola;gr.entry_address=0x2c2078;C(gh_game_services_r800_action_offer(s,&gr,&pc)==GH_AT_UNSUPPORTED);
 if(exercise==1){C(!scheduled);gh_menu_state menu={0};C(!gh_scene_message_initialize_002aea18(&s->scene_ui,&menu,&room,0));gh_display_state display={0};gh_screen_fade fade={0};C(!gh_display_state_from_elf(&display,elf,en)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_game_loop loop={.work=&work,.game_state={4}};gh_game_door_bindings b={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.messages=&s->scene_ui,.prepare=&s->prepare,.player=&s->title_player,.scene_step=&s->step,.fade=&fade,.display=&display,.external=null_aux,.context=s};
  C(!gh_game_door_from_elf(&s->door,elf,en));const unsigned indices[]={1,3,5},destinations[]={0x804,0x805,0x803};aux_calls=0;
  for(unsigned i=0;i<3;i++){gh_at_native_unit u;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,indices[i],&u)&&u.bytes);gh_scene_at_task_request r={u,4,0x20,0x2c2078,0,2};C(!gh_game_services_r800_action_offer(s,&r,&pc));C(!gh_game_services_room_jump_action(s,&b,u.bytes,&pc)&&!pc&&s->door.target_room==(int16_t)destinations[i]&&s->door.point==0&&s->door.kind==0&&s->door.flags==2&&!s->door.force3a);}
  C(aux_calls==2&&s->step.cooldown_1b0==30&&fade.time==30);C(gh_game_services_room_jump_action(s,&b,gondola.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 }
 if(exercise==2){C(!scheduled&&!gh_game_services_r800_gondola_action(s,0x2c2138,gondola.bytes,&pc)&&running()==1);C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!running()&&s->side_encounter_frontier==0x126770);}
 if (exercise == 3) {
   C(!scheduled);
   /* Real R800 SCP roots. Focus on the typed six-scroll/player move;
   * omit vibration so the exact authored six-unit translation is visible. */
   static const char *const names[] = {"_8a", "_8b", "_8d", "_8e", "_8f", "_8g"};
   uint32_t handles[6] = {0};
   gh_title_player_view roots[6];
   float before[7][3];
   for (unsigned i = 0; i < 6; i++) {
     uint8_t *bytes = NULL;
     C(!room_scroll_by_name(s, names[i], &bytes, &pc) && bytes);
     for (size_t j = 0; j < s->meshes.constructed_count; j++) {
       const gh_scene_mesh_object *o = NULL;
       C(!gh_scene_meshes_object_at(&s->meshes, j, &o));
       if (o->allocation.pointer == bytes) {
         handles[i] = o->handle;
         break;
       }
     }
     const gh_scene_mesh_object *o = NULL;
     C(handles[i] && !gh_scene_meshes_registered_root(&s->meshes, handles[i], &o, roots + i));
     memcpy(before[i], roots[i].alias_f0, 12);
   }
   memcpy(before[6], s->title_player.view.alias_f0, 12);
   uint8_t record[0x160] = {0};
   gh_om_sub_scroll_binding motion = {0};
   for (unsigned off = 0x50; off <= 0x120; off += 16)
     w32(record + off + 12, 0x3f800000);
   const float offset[] = {0, 6, 0};
   C(!gh_om_sub_scroll_init_position_001c6898(&motion, record, sizeof(record), &s->meshes, handles[0], 90,
                                              offset, .2f, .2f, &pc));
   for (unsigned tick = 0; tick < 90; tick++) {
     int moving = -1;
     C(!gh_om_sub_scroll_ride_001c3f38(&motion, &s->title_player.view, NULL, handles + 1,
                                       work.canonical_rate574, &init->random, &moving, &pc) &&
       !pc);
   }
   for (unsigned i = 0; i < 7; i++) {
     float after[3];
     memcpy(after, i < 6 ? roots[i].alias_f0 : s->title_player.view.alias_f0, 12);
     C(fabsf(after[0] - before[i][0]) < .0001f && fabsf(after[2] - before[i][2]) < .0001f &&
       fabsf((after[1] - before[i][1]) - 6.0f) < .0001f);
   }
   C(!memcmp(&mt, &init->random, sizeof(mt)));
 }
 C(!memcmp(&mt, &init->random, sizeof(mt)) && hash(room.bytes, room.size) == original_hash);
 C(!gh_scenario_quit_002c32c0(
       (gh_scene_scenario_view){s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario},
       s->scenario_threads, &pc) &&
   !gh_task_threads_destroy(s->scenario_threads));
 C(!gh_heap_release(heap, s->side_encounter_work) && !gh_scene_at_quit_002c1270(&s->scene_at, &pc) &&
   !gh_room_module_release(&s->module) && !gh_collision_scroll_mutation_release(&s->r100.collision) &&
   !gh_scene_actors_reset_0012e800(&s->scene_tables) && !gh_scene_meshes_release_prefix(&s->meshes) &&
   !gh_game_world_light_release_presets(light));
 gh_stage_textures_destroy(textures);
 free(light);
 C(!gh_game_title_player_release(&s->title_player) && !gh_game_room_pools_release(&s->pools) &&
   !gh_game_room_pack_release(&s->room_pack) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
 free(init);
 free(s);
 s = NULL;
 printf(
     "PASS R800 %08x exercise%u trueREL/pack/meshes/SCA/600Moves/poseflag/JMP1,3,5/gondola7/ride6units/0MT/heap0\n",
     flags, exercise);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc(n);C(elf&&fread(elf,1,n,f)==(size_t)n);fclose(f);check(d,elf,n,0,0);check(d,elf,n,0x60000000u,0);for(unsigned i=1;i<=3;i++)check(d,elf,n,0x80000000u,i);free(elf);gh_disc_close(d);return 0;}
