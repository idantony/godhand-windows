#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_hitarea_objects.h"
#include "game_math_globals.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R206 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*r206_load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct{gh_game_services*s;int returned;gh_room_module_status result;} r206_load_context;
static void r206_load_task(void*p,int32_t arg){r206_load_context*c=p;C(!arg);c->result=gh_room_module_load_002be708(&c->s->module,0x206);c->returned=1;}
static void r206_visits(gh_game_services*s,unsigned n){for(unsigned i=0;i<n;++i)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);}
static unsigned r206_running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;++i)n+=s->scenario_records[i].running!=0;return n;}
#include "r206_lever_fixture.inc"
static void r206_component(gh_disc*disc,const uint8_t*elf,size_t elf_size,int restored){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;uint8_t*raw=r206_load(disc,"st2/r206.dat",&rn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x206,&state)&&!gh_room_state_select_002bebc8(&prepare,0x206,0,&s->room_state));
 if(restored)w32(s->room_state.active+4,0xc0000000u);
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={0};work.room=0x206;gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);s->b.init=init;
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&s->scene_tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const uint16_t kinds[]={0x34e,0x34f,0x356,0x35e,0x35f};const char*paths[]={"om/om4e.dat","om/om4f.dat","om/om56.dat","om/om5e.dat","om/om5f.dat"};uint8_t*files[5];
 for(unsigned i=0;i<5;++i){size_t n;int added;files[i]=r206_load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,7));
 gh_bundle_entry oms;gh_om_scene_placements placement={0};int original;C(!gh_bundle_find(&room,"OMS",0,&oms)&&gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18);
 const unsigned rows[]={7,8,9,10,12,13,14};gh_om_object*objects[7];
 for(unsigned i=0;i<7;++i){gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,rows[i],&row));C(!gh_om_factory_create_record(&s->om_factory,&row,&original)&&original);objects[i]=s->om_factory.objects+i;}
 C(serial==7);gh_om_object*sw1=objects[0],*sw2=objects[1],*lever=objects[2],*gate=objects[3],*stone1=objects[4],*stone2=objects[5],*door=objects[6];
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);s->module.input=(gh_room_pack){0};
 s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 r206_load_context load={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,r206_load_task,&load,0,&slot));
 for(unsigned n=0;!load.returned&&n<8;++n){r206_visits(s,1);C(!gh_dvd_pump(&dvd));}C(load.returned&&!load.result&&gh_room_module_r206_globals(&s->module));
 C(!r206_running(s)&&!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x206,1));
 gh_audio_registry*registry;gh_se_mix mix;gh_se_voice_engine*voices;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));s->b.voices=voices;
 const size_t used=gh_heap_used(heap);const gh_game_mt mt=init->random;
 const uint16_t wrong_room=work.room;work.room=0x205;C(room_r206_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r206_work.pointer&&gh_heap_used(heap)==used);work.room=wrong_room;
 s->module.r206_globals.done=0;C(room_r206_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r206_work.pointer&&gh_heap_used(heap)==used);s->module.r206_globals.done=1;
 if(!restored){lever->resource.source.generation++;C(room_r206_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r206_init_stage==12&&s->r206_work.pointer&&r206_running(s)==2);lever->resource.source.generation--;}
 const gh_scene_status init_status=room_r206_init(s,&pc);if(init_status)fprintf(stderr,"Init status%d pc%x stage%u restored%d\n",init_status,pc,s->r206_init_stage,restored);C(!init_status&&!pc&&s->r206_init_stage==27&&s->r206_work.pointer&&r206_running(s)==(restored?1u:3u));
 C(u32((uint8_t*)s->r206_work.pointer)==sw1->handle&&u32((uint8_t*)s->r206_work.pointer+4)==sw2->handle&&u32((uint8_t*)s->r206_work.pointer+8)==stone1->handle&&u32((uint8_t*)s->r206_work.pointer+12)==stone2->handle);
 C(u32(lever->view.bytes+0x790)==door->handle&&((gh_om34f_state*)lever->initialization)->door_cached==door);
 const size_t after=gh_heap_used(heap);const unsigned tasks=r206_running(s);C(!room_r206_init(s,&pc)&&gh_heap_used(heap)==after&&r206_running(s)==tasks&&serial==7&&!room_r206_move(s,&pc)&&!pc);
 for(unsigned id=3;id<=5;++id){gh_at_native_unit a;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&a)&&a.bytes&&a.bytes[0x35]==2&&a.bytes[0x3b]==1&&a.bytes[0x44]==0xff&&u32(a.bytes+0x3c)==(id==3?0x1600u:id==4?0x1638u:0x1678u)&&u32(a.bytes+0x40)==0&&!!(a.bytes[0x34]&1u)==!restored);}
 const gh_room_r206_globals*g=gh_room_module_r206_globals(&s->module);
 if(restored){C((u32(gate->view.bytes+0x250)&0x80000002u)==0x80000002u&&(u32(gate->view.bytes+0x5a0)&1u)&&u32(sw1->view.alias_f0+4)==0xbe4ccccd&&u32(sw2->view.alias_f0+4)==0xbe4ccccd&&stone1->view.bytes[0x2f4]==1&&stone2->view.bytes[0x2f4]==1&&!memcmp(stone1->view.alias_f0,g->vectors_1c00_1c10[0],12)&&!memcmp(stone2->view.alias_f0,g->vectors_1c00_1c10[1],12));}
 else{C((u32(gate->view.bytes+0x5b8)&8u)&&!stone1->view.bytes[0x2f4]&&!stone2->view.bytes[0x2f4]);w32(s->room_state.active+0x1610,4);}
 r206_visits(s,2);C(!s->r206_task_frontier&&r206_running(s)==(restored?1u:2u)&&!memcmp(&mt,&init->random,sizeof(mt)));
 /* Kill actual suspended tasks before isolated control/sample probes. */
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};C(!gh_scenario_quit_002c32c0(scene,s->scenario_threads,&pc)&&!r206_running(s));
 if(!restored)check_r206_lever_hot(disc,s,lever,door,&room,heap,registry,elf,elf_size);
 if(!restored){
  for(unsigned id=3;id<=4;++id){gh_at_native_unit a;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&a));int ret=-7;
   for(unsigned bad=0;bad<6;++bad){uint8_t copied[0x9c];memcpy(copied,a.bytes,sizeof(copied));gh_at_native_unit mutated=a;const uint8_t enabled=a.bytes[0x34],trigger=a.bytes[0x3b];const uint32_t fn=u32(a.bytes+0x3c);if(!bad)mutated.bytes=copied;if(bad==1)mutated.handle++;if(bad==2)a.bytes[0x34]&=0xfe;if(bad==3)a.bytes[0x3b]=2;if(bad==4)w32(a.bytes+0x3c,0x1678);const uint8_t trig=bad==5?0:1;
    C(gh_game_services_r206_area_dispatch(s,0x2c2138,mutated,trig,&ret,&pc)==GH_AT_UNSUPPORTED&&pc==0x2c2138&&ret==-7&&!r206_running(s));a.bytes[0x34]=enabled;a.bytes[0x3b]=trigger;w32(a.bytes+0x3c,fn);}
   C(gh_game_services_r206_area_dispatch(s,0x2c2138,a,0x12,&ret,&pc)==GH_AT_UNSUPPORTED&&ret==-7&&!r206_running(s));
   const uint8_t masks[]={1,0x11,0x13,0x21,0x41};
   for(unsigned m=0;m<sizeof masks;++m){
    ret=-7;
    w32((uint8_t*)&work+0x5ec,id==3?0:0x80000000u);
    C(!gh_game_services_r206_area_dispatch(s,0x2c2138,a,masks[m],&ret,&pc)&&ret==1&&!pc&&r206_running(s)==1);
    for(unsigned i=0;i<16;++i)if(s->scenario_records[i].running)
     C(u32(s->scenario_scalar+0x58+i*8)==masks[m]);
    r206_visits(s,1);
    C(!r206_running(s)&&!s->r206_task_frontier&&!!(u32((uint8_t*)&work+0x5ec)&0x80000000u)==(id==3));
   }
  }
 }
 /* Source-authentic SetPosition and true target/sw crossing. */
 C(!room_r206_position(s,stone1,g->vectors_1c00_1c10[0],&pc)&&!room_r206_position(s,stone2,g->vectors_1c00_1c10[1],&pc));int complete=0;C(!room_r206_puzzle_sample(s,&complete,&pc)&&complete&&u32(sw1->view.alias_f0+4)==0xbe4ccccd&&u32(sw2->view.alias_f0+4)==0xbe4ccccd);
 stone1->view.bytes[0x624]=1;C(!room_r206_puzzle_sample(s,&complete,&pc)&&!complete&&!u32(sw2->view.alias_f0+4)&&u32(sw1->view.alias_f0+4)==0xbe4ccccd);stone1->view.bytes[0x624]=0;
 float boundary[4];memcpy(boundary,g->vectors_1c00_1c10[0],16);boundary[0]+=3.0f;C(!room_r206_position(s,stone1,boundary,&pc));int near=0;C(!room_r206_near_stone(s,0,g->vectors_1c00_1c10[0],&near,&pc)&&near);boundary[0]+=.01f;C(!room_r206_position(s,stone1,boundary,&pc)&&!room_r206_near_stone(s,0,g->vectors_1c00_1c10[0],&near,&pc)&&!near);
 const uint32_t owned=u32((uint8_t*)s->r206_work.pointer+8);w32((uint8_t*)s->r206_work.pointer+8,door->handle);uint8_t before[0x600];memcpy(before,sw1->view.bytes,sizeof(before));C(room_r206_puzzle_sample(s,&complete,&pc)&&pc==0x14fd98&&!memcmp(before,sw1->view.bytes,sizeof(before)));w32((uint8_t*)s->r206_work.pointer+8,owned);
 /* Authentic gate movement helper preserves caller FEnv and advances both real parts. */
 const gh_actor_part*left,*right;C(!gh_actor_model_part_at(&gate->initialization->model,0,&left)&&!gh_actor_model_part_at(&gate->initialization->model,1,&right));float start_x,lx;memcpy(&start_x,right->alias_d0,4);memcpy(&lx,left->alias_d0,4);int done=0;unsigned steps=0;
 for(;steps<60;++steps){C(!room_r206_gate_step(s,gate->handle,start_x,&done,&pc));if(done)break;}float end_x,end_l;memcpy(&end_x,right->alias_d0,4);memcpy(&end_l,left->alias_d0,4);C(done&&steps>=50&&steps<=52&&end_x-start_x>5&&end_l<lx-4.99f&&!memcmp(&mt,&init->random,sizeof(mt)));
 /* Original monitor spawns only on the third eligible visit, never before;
  * real wave task waits on the genuine system event-busy bit. */
 if(!restored){w32(s->room_state.active+0x1610,0);w32((uint8_t*)&work+0x5ec,0x80000000u);w32((uint8_t*)&work+0x5e4,0x40000000u);C(!room_r206_schedule(s,room_r206_monitor_00000780,0,&pc));r206_visits(s,2);C(r206_running(s)==1&&!s->r206_task_frontier);r206_visits(s,1);C(r206_running(s)==2&&!s->r206_task_frontier);r206_visits(s,5);C(r206_running(s)==2&&!u32(s->room_state.active+0x1610)&&!memcmp(&mt,&init->random,sizeof(mt)));C(!gh_scenario_quit_002c32c0(scene,s->scenario_threads,&pc));w32((uint8_t*)&work+0x5e4,0);w32((uint8_t*)&work+0x5ec,0);}
 /* Actual wrapper-missing branch: no invented enemies. Exercise the exact
  * initial 0 and reset900 counters through native task sleeps/Goto leaves. */
 uint8_t*player_bytes=calloc(1,GH_TITLE_PLAYER_BYTES);C(player_bytes&&!gh_title_player_construct_00107e40(player_bytes,GH_TITLE_PLAYER_BYTES,&s->title_player.view));
 w32(s->room_state.active+0x1614,0);C(!room_r206_schedule(s,room_r206_entry_00000850,0,&pc));r206_visits(s,1);C(!u32(s->room_state.active+0x1614)&&r206_running(s)==1);r206_visits(s,1);C(u32(s->room_state.active+0x1614)==1&&r206_running(s)==1&&!s->r206_task_frontier);r206_visits(s,900);C(u32(s->room_state.active+0x1614)==1&&r206_running(s)==1);r206_visits(s,1);C(u32(s->room_state.active+0x1614)==1);r206_visits(s,1);C(u32(s->room_state.active+0x1614)==2&&r206_running(s)==1);r206_visits(s,1);C(!r206_running(s)&&!s->r206_task_frontier&&!memcmp(&mt,&init->random,sizeof(mt)));free(player_bytes);s->title_player.view=(gh_title_player_view){0};
 /* A missing real EMS producer must stop at SetEm, preserving only the
  * original callback's preceding flag prefix; it cannot fake four spawns. */
 w32((uint8_t*)&work+0x5ec,0x80000000u);const uint32_t saved_flags=u32(s->room_state.active+4);room_r206_area_task(s,0x1678);C(s->r206_task_frontier==0x2952d0&&!(u32((uint8_t*)&work+0x5ec)&0x80000000u)&&(u32(s->room_state.active+4)&0x80000000u)&&!r206_running(s));s->r206_task_frontier=0;w32(s->room_state.active+4,saved_flags);
 room_r206_entry_00000850(s,1);C(s->r206_task_frontier==0x850);room_r206_stop(s,0x123456);C(s->r206_task_frontier==0x850);s->frontier_module_code=17;C(!strcmp(gh_game_services_frontier_module(s),"r206.rel"));
 C(!gh_scenario_quit_002c32c0(scene,s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_heap_release(heap,s->r206_work));s->r206_work=(gh_r207_allocation){0};C(!gh_room_module_release(&s->module)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc));
 gh_om300_retire_bindings rb={.factory=&s->om_factory,.tables=&s->scene_tables,.scroll=&s->r100.collision,.solids=&solids};
 for(unsigned i=0;i<7;++i){w32(objects[i]->view.bytes+0x250,0xa0000002u);gh_om300_full_retirement death={0};C(!gh_om_retire_0030f8b0(&death,&rb,objects[i]->handle)&&death.stage==5&&!objects[i]->registered);}
 C(!s->scene_tables.pending_actor_count&&gh_collision_solid_units_empty(&solids)&&!gh_om_factory_release_retired(&s->om_factory)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));free(init);gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));for(unsigned i=0;i<5;++i)free(files[i]);free(raw);free(s);
 printf("PASS R206 %s: real module/7 OMS Init/retry/AT/wait tasks/target crossing/gate steps/native mode3 cleanup, noMT;850 missing-wrapper exact902-visit gap\n",restored?"restored":"fresh");
}
#include "r304_exit_fixture.inc"
#include "r304_room_fixture.inc"
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);r206_component(d,elf,(size_t)n,0);r206_component(d,elf,(size_t)n,1);for(unsigned branch=0;branch<3;branch++)check_r304_room(d,elf,(size_t)n,branch);free(elf);gh_disc_close(d);return 0;}
