#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_object_live_trans.h"
#include "game_math_globals.h"
#include "game_actor_motion_ik.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R305 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*r305_load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct{gh_game_services*s;int returned;gh_room_module_status result;} r305_load_context;
static void r305_load_task(void*p,int32_t arg){r305_load_context*c=p;C(!arg);c->result=gh_room_module_load_002be708(&c->s->module,0x305);c->returned=1;}
static void r305_visits(gh_game_services*s,unsigned n){for(unsigned i=0;i<n;++i)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);}
static unsigned r305_running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;++i)n+=s->scenario_records[i].running!=0;return n;}
typedef struct{gh_game_services*s;gh_om300_retire_bindings bindings;gh_om300_full_retirement*death;} r305_trans_case;
static gh_object_step_status r305_trans_resolve(void*p,uint32_t handle,gh_title_player_view*out,uint32_t*pc){r305_trans_case*c=p;*pc=0;return gh_om_factory_object_view(c->bindings.factory,handle,out)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static gh_object_step_status r305_trans_destroy(void*p,const gh_object_trans_request*q,const gh_boot_work*w,uint32_t*pc){r305_trans_case*c=p;(void)w;C(q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&!q->this_delta&&registered_machine_destroy_descriptor(c->s,q));gh_room_pool_status e=gh_om_destroy_detached_mode3(c->death,&c->bindings,q->handle,&q->actor,q->original_entry);*pc=c->death->frontier;return e?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static uint16_t r305_next_seed(uint16_t seed){
 const uint16_t n=(uint16_t)(seed*5u);
 return (uint16_t)((n<<8)|(n>>8));
}
static void check_r305(gh_disc*disc,const uint8_t*elf,size_t elf_size){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn,fn;uint8_t*raw=r305_load(disc,"st3/r305.dat",&rn),*file=r305_load(disc,"om/om71.dat",&fn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x305,&state)&&!gh_room_state_select_002bebc8(&prepare,0x305,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={0};work.room=0x305;gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);s->b.init=init;
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));s->b.motion_ik_globals=&ik;
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&s->scene_tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 C(!gh_game_objects_add_pinned_001fece0(local,0x371,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(local,0x371,file,fn));
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=NULL,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,64));
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);s->module.input=(gh_room_pack){0};s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 r305_load_context load={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,r305_load_task,&load,0,&slot));
 for(unsigned n=0;!load.returned&&n<8;++n){r305_visits(s,1);C(!gh_dvd_pump(&dvd));}C(load.returned&&!load.result&&s->module.bound&&s->module.room==0x305);
 C(!r305_running(s)&&!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x305,1));
 unsigned present=0;for(unsigned id=2;id<29;id++){gh_at_native_unit u;C(!gh_scene_at_find_id_002c3118(&s->scene_at,id,&u));present+=u.bytes!=NULL;}C(present==27);
 gh_frame_random rnd={.auxiliary_word=0x3124,.policy=GH_FRAME_CHOP_REFERENCE};
 s->b.frame_random=&rnd;
 const size_t before=gh_heap_used(heap);const gh_game_mt initial=init->random;work.room=0x304;C(room_r305_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r305_work.pointer&&gh_heap_used(heap)==before);work.room=0x305;
 gh_scene_status first=room_r305_init(s,&pc);C(first==GH_SCENE_CALLEE&&pc==0x1346f8&&s->r305_init_stage==1&&s->om_factory.count==1&&serial==1);
 C(rnd.auxiliary_word==0xc988);
 const gh_game_mt stopped=init->random;size_t paused_heap=gh_heap_used(heap);C(room_r305_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x1346f8&&!memcmp(&stopped,&init->random,sizeof(stopped))&&gh_heap_used(heap)==paused_heap&&serial==1);
 initializer.solids=&solids;C(!room_r305_init(s,&pc)&&!pc&&s->r305_init_stage==30&&s->om_factory.count==27&&serial==27&&solids.unit_count==27);
 gh_game_mt expected=initial;uint8_t random;
 uint16_t seed=0x3124;
 for(unsigned i=0;i<27;i++){
  seed=r305_next_seed(seed);const float scale=1.0f-(float)((seed&255u)%20u)*0.01f;
  seed=r305_next_seed(seed);
  C(s->r305_dogs[i].color==(seed&255u)%5u&&s->r305_dogs[i].scale==scale);
 }
 C(rnd.auxiliary_word==seed&&!memcmp(&expected,&init->random,sizeof(expected)));
 const size_t after=gh_heap_used(heap);C(!room_r305_init(s,&pc)&&gh_heap_used(heap)==after&&serial==27&&r305_running(s)==1);
 for(unsigned i=0;i<27;i++){gh_om_object*o=s->r305_dogs[i].actor;gh_om371_state*dog=(gh_om371_state*)o->initialization;uint8_t*p=(uint8_t*)s->r305_work.pointer+i*0x90;
  C(o&&gh_om371_registered_owner(&dog->common.model,NULL)==o&&u32(p)==o->handle&&o->view.size==0x610&&u32(o->view.bytes+0x600)==0x70&&dog->solid&&dog->sphere&&dog->solid->type==6&&dog->solid->bound_radius_bits==0x3dcccccd&&dog->sphere->radius_bits==0x3ecccccd&&!dog->common.hitarea_created&&!memcmp(p+0x70,s->r305_dogs[i].position,12));
 }
 /* ActualOM71 colors: zero leaves mapping unchanged,1..4 selectTXE0..3. */
 gh_om_object*dog0=s->r305_dogs[0].actor;gh_om371_state*owner=(gh_om371_state*)dog0->initialization;
 for(unsigned color=0;color<5;color++){uint8_t oldmap[16];memcpy(oldmap,dog0->view.bytes+0x2d4,16);C(!gh_om371_texture_001b2118(dog0,color,&pc));if(!color)C(!memcmp(oldmap,dog0->view.bytes+0x2d4,16));else C(dog0->view.bytes[0x2d4]==color);}
 uint8_t ignored_color[18];memcpy(ignored_color,dog0->view.bytes+0x2d4,16);memcpy(ignored_color+16,dog0->view.bytes+0x604,2);C(!gh_om371_texture_001b2118(dog0,UINT16_MAX,&pc)&&!memcmp(ignored_color,dog0->view.bytes+0x2d4,16)&&!memcmp(ignored_color+16,dog0->view.bytes+0x604,2));
 const gh_actor_motion_bindings motion={.model=&owner->common.model,.work=&work,.resource=file,.resource_bytes=fn,.ik_globals=&ik};
 C(gh_om371_wait_parameters(&motion,u32(file+0x10),SIZE_MAX,0,5,0));
 C(!gh_om371_wait_parameters(&motion,u32(file+0x14),SIZE_MAX,0,5,0)&&!gh_om371_wait_parameters(&motion,u32(file+0x10),SIZE_MAX,0,4,0)&&!gh_om371_wait_parameters(&motion,u32(file+0x10),SIZE_MAX,1,5,0)&&!gh_om371_wait_parameters(&motion,u32(file+0x10),SIZE_MAX,0,5,0x40));
 dog0->resource.source.generation++;C(!gh_om371_registered_owner(&owner->common.model,NULL));dog0->resource.source.generation--;
 uint8_t*player=calloc(1,GH_TITLE_PLAYER_BYTES);C(player&&!gh_title_player_construct_00107e40(player,GH_TITLE_PLAYER_BYTES,&s->title_player.view));const float player_pos[3]={1,0,2};memcpy(s->title_player.view.alias_f0,player_pos,12);
 /* Full original nativeMove including real27-sphere contacts andAKG queries. */
 float rate=1;gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables,.ik_globals=&ik};
 gh_om_frame_state frames[27]={0};
 for(unsigned i=0;i<27;i++){gh_om_object*o=s->r305_dogs[i].actor;const gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1b1c78};C(!gh_om_frame_bind_runtime(frames+i,&runtime));gh_object_step_status e=gh_om_frame_move(frames+i,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);if(e)fprintf(stderr,"coreMove i%u e%d pc%x phase%u special%u\n",i,e,pc,frames[i].phase,frames[i].special_phase);C(!e&&frames[i].complete&&o->view.bytes[0x2f4]==1);}
 C(!memcmp(&expected,&init->random,sizeof(expected)));
 s->b.motion_ik_globals=NULL;C(room_r305_move(s,&pc)==GH_SCENE_CALLEE&&pc==0x156d70&&s->r305_move_index==0&&!memcmp(&expected,&init->random,sizeof(expected)));s->b.motion_ik_globals=&ik;
 const int rounding=fegetround();C(!fesetround(FE_DOWNWARD));gh_scene_status move=room_r305_move(s,&pc);if(move)fprintf(stderr,"RELMove status%d pc%x index%u\n",move,pc,s->r305_move_index);C(!move&&!pc&&fegetround()==FE_DOWNWARD&&!fesetround(rounding));
 for(unsigned i=0;i<27;i++){seed=r305_next_seed(seed);random=(uint8_t)seed;uint8_t*p=(uint8_t*)s->r305_work.pointer+i*0x90;gh_om371_state*dog=(gh_om371_state*)s->r305_dogs[i].actor->initialization;
  C(u32(p+8)==1&&u32(p+0xc)==(random%3u+1u)*20u&&s->r305_dogs[i].wait.complete&&dog->motion.motion.offset==u32(file+0x10)&&!dog->motion.sequence_valid&&dog->motion.blend_frames==5);}
 C(rnd.auxiliary_word==seed&&!memcmp(&expected,&init->random,sizeof(expected))&&!room_r305_move(s,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 C(rnd.auxiliary_word==seed);
 for(unsigned tick=0;tick<2;tick++)for(unsigned i=0;i<27;i++){gh_om_object*o=s->r305_dogs[i].actor;const gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1b1c78};C(!gh_om_frame_next_call(frames+i));gh_object_step_status e=gh_om_frame_move(frames+i,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);if(e)fprintf(stderr,"laterCore tick%u i%u e%d pc%x\n",tick,i,e,pc);C(!e&&frames[i].complete);}
 C(!memcmp(&expected,&init->random,sizeof(expected)));
 /* 12F8 threshold equality and repeated calls cannot consume an extra draw. */
 for(unsigned i=0;i<36;i++){
  uint8_t scratch[0x90]={0};float distance=(float[]){2.99f,3,7.99f,8}[i%4];
  memcpy(scratch+0x60,&distance,4);w32(scratch+0x14,0x41);w32(scratch+8,2);
  uint32_t draw=0;
  if(distance<8)C(!gh_game_mt_next_0030f348(&expected,&draw));
  else{seed=r305_next_seed(seed);draw=seed&255u;}
  C(!room_r305_choose(s,scratch,&pc)&&!room_r305_choose(s,scratch,&pc));
  C(u32(scratch+0x14)==0x40&&!u32(scratch+8)&&u32(scratch+4)==
    (distance<3?((draw&1)?0:3):distance<8?((draw%3)?2:0):((draw%3)?3:5)));
  C(!memcmp(&expected,&init->random,sizeof(expected))&&rnd.auxiliary_word==seed);
 }
 /* Drive the same real dog through 998, C18 and F28 with known inputs.
  * One action call consumes one game tick. A chase turns before stopping. */
 {
  uint8_t row[0x90]={0};
  const uint16_t saved_seed=rnd.auxiliary_word;
  w32((uint8_t*)&work+0x55c,0x3f800000);
  w32(row+4,2);w32(row+0x64,0xbf800000);
  seed=r305_next_seed(seed);
  const float radius=1.0f+(float)((seed&255u)%6u)*0.1f;
  seed=r305_next_seed(seed);
  const unsigned duration=((seed&255u)%3u+3u)*30u;
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==1&&u32(row+12)==duration);
  C(!memcmp(row+16,&radius,4)&&owner->motion.motion.offset==u32(file+0x20)&&rnd.auxiliary_word==seed);
  dog0->view.bytes[0x601]&=0xfe;
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==1&&rnd.auxiliary_word==seed);
  dog0->view.bytes[0x601]|=1;
  /* Force a non-barking roll in this isolated fixture. */
  rnd.auxiliary_word=seed=0x3224;
  seed=r305_next_seed(seed);C((seed&255u)%7u);
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==2&&rnd.auxiliary_word==seed);
  C(owner->motion.motion.offset==u32(file+0x14));
  memcpy(row+0x20,dog0->view.alias_f0,12);
  float goal;memcpy(&goal,row+0x20,4);goal+=4;memcpy(row+0x20,&goal,4);
  w32(row+0x60,0x40800000);w32(dog0->view.bytes+0x104,0);
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==2&&u32(row+12)==duration-1);
  C((u32(dog0->view.bytes+0x104)&0x7fffffffu)==0x3ec90fdb);
  w32(row+0x60,0);s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==3);
  seed=r305_next_seed(seed);C(rnd.auxiliary_word==seed&&u32(row+12)==(seed&3u)*30u);
  w32(row+12,0);s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==4&&u32(row+0x14)==1);
  w32(row+4,3);w32(row+8,0);w32(row+0x14,0);
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==2&&rnd.auxiliary_word==seed);
  w32(row+4,5);w32(row+8,0);
  s->r305_dogs[0].main_phase=1;
  C(!room_r305_action(s,0,row,dog0,&pc)&&u32(row+8)==1&&owner->motion.motion.offset==u32(file+0x38));
  seed=r305_next_seed(seed);
  C(rnd.auxiliary_word==seed&&u32(row+12)==((seed&3u)+3u)*30u&&!memcmp(&expected,&init->random,sizeof(expected)));
  rnd.auxiliary_word=seed=saved_seed;s->r305_dogs[0].main_phase=0;
 }
 /* Strict actual actor/resource owner and authoredAT dispatch negatives. */
 for(unsigned bad=0;bad<6;bad++){
  const uint32_t rawvt=u32(dog0->view.bytes+0x214),kind=u32(dog0->view.bytes+0x2fc);const uint8_t acquired=dog0->acquired;const uint32_t resource_kind=dog0->resource.kind;const size_t extent=dog0->resource.file_extent;gh_actor_model*identity=owner->common.model.native_identity;
  if(!bad)w32(dog0->view.bytes+0x214,0x428b58);if(bad==1)w32(dog0->view.bytes+0x2fc,kind^0x10000u);if(bad==2)dog0->acquired=0;if(bad==3)dog0->resource.kind=0x370;if(bad==4)owner->common.model.native_identity=NULL;if(bad==5)dog0->resource.file_extent=dog0->resource.size+1;
  const uint16_t color=(uint16_t)u32(dog0->view.bytes+0x604);C(!gh_om371_registered_owner(&owner->common.model,NULL)&&gh_om371_texture_001b2118(dog0,1,&pc)==GH_PLACE_ARGUMENT&&(uint16_t)u32(dog0->view.bytes+0x604)==color);
  w32(dog0->view.bytes+0x214,rawvt);w32(dog0->view.bytes+0x2fc,kind);dog0->acquired=acquired;dog0->resource.kind=resource_kind;dog0->resource.file_extent=extent;owner->common.model.native_identity=identity;
 }
 /* JMP 1 is the ordinary exit to R302. Area 1 is a different unit. */
 gh_at_native_unit gate={0},resolved={0};
 C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&gate)&&gate.bytes);
 C(!room_action_jump_unit(s,gate.bytes,&resolved,&pc)&&!pc&&resolved.bytes==gate.bytes);
 gh_scene_at_task_request door_offer={gate,4,0x20,0x2c2078,0,2};
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
 C(!gh_game_services_stage2_action_offer(s,&door_offer,&pc)&&!pc);
 door_offer.unit.handle++;
 C(gh_game_services_stage2_action_offer(s,&door_offer,&pc)==GH_AT_UNSUPPORTED);
 gate.bytes[0x34]^=1;C(room_action_jump_unit(s,gate.bytes,&resolved,&pc)==GH_AT_UNSUPPORTED);gate.bytes[0x34]^=1;
 w32(gate.bytes+0x3c,0x508);C(room_action_jump_unit(s,gate.bytes,&resolved,&pc)==GH_AT_UNSUPPORTED);w32(gate.bytes+0x3c,0);
 gh_at_native_unit button;
 C(!gh_scene_at_find_id_002c3118(&s->scene_at,1,&button)&&button.bytes&&u32(button.bytes+0x3c)==0x508);
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
 gh_scene_at_task_request offer={button,4,14,0x2c2138,0,2};
 offer.unit.handle++;
 C(gh_game_services_stage2_action_offer(s,&offer,&pc)==GH_AT_UNSUPPORTED);
 offer.unit=button;
 C(!gh_game_services_stage2_action_offer(s,&offer,&pc)&&!pc&&r305_running(s)==1);
 C(gh_game_services_stage2_gate_action(s,0x2c2138,button.bytes+1,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 C(!gh_game_services_stage2_gate_action(s,0x2c2138,button.bytes,&pc)&&!pc&&r305_running(s)==2&&
    (u32(button.bytes+0x50)&0x02000000u));
 /* Monitor follows real missing-wrapper dead return and clears actualAT1. */
 r305_visits(s,1);C(!r305_running(s)&&!s->r305_task_frontier);gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,1,&area)&&area.bytes&&!u32(area.bytes+0x3c));
 C(gh_game_services_stage2_gate_action(s,0x2c2138,button.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_heap_release(heap,s->r305_work));s->r305_work=(gh_r207_allocation){0};C(!gh_room_module_release(&s->module)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc));free(player);
 gh_om300_retire_bindings rb={.factory=&s->om_factory,.tables=&s->scene_tables,.scroll=&s->r100.collision,.solids=&solids};
 for(unsigned i=0;i<27;i++){gh_om_object*o=s->r305_dogs[i].actor;w32(o->view.bytes+0x250,0xa0000002u);gh_om300_full_retirement death={0};if(!i){init->object_pool[0x4a]=1;C(gh_om_retire_0030f8b0(&death,&rb,o->handle)==GH_POOL_UNSUPPORTED&&death.prefix.frontier==0x1fe370&&death.prefix.stage==5&&solids.unit_count==26);init->object_pool[0x4a]=0;}
 gh_object_trans_request descriptor={.kind=GH_OBJECT_TRANS_DESTROY,.argument=3,.handle=o->handle,.actor=o->view,.original_entry=0x1b1b78,.original_vtable=0x4283d8};C(registered_machine_destroy_descriptor(s,&descriptor));descriptor.original_entry++;C(!registered_machine_destroy_descriptor(s,&descriptor));descriptor.original_entry--;
 gh_room_pool_status e=GH_POOL_OK;
 if(i==26){r305_trans_case c={s,rb,&death};gh_game_object_step step={0};C(!gh_game_object_step_construct_002c53a8(&step,init));step.live_objects=(gh_object_move_bindings){.resolve=r305_trans_resolve,.context=&c,.elf=elf,.elf_bytes=elf_size};step.live_bound=1;const gh_object_trans_bindings trans={.invoke=r305_trans_destroy,.context=&c};C(!gh_game_object_step_bind_trans(&step,&trans));int erased=0;C(!gh_object_live_trans_one_0030f650(&step,&s->pools,&work,o->handle,&erased,&pc)&&erased);}
 else e=gh_om_retire_0030f8b0(&death,&rb,o->handle);if(e)fprintf(stderr,"retire i%u e%d pc%x stage%u prefix%u\n",i,e,death.frontier,death.stage,death.prefix.stage);C(!e&&death.stage==5&&!o->registered);}
 C(gh_collision_solid_units_empty(&solids)&&!gh_om_factory_release_retired(&s->om_factory)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));free(init);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);free(s);
 printf("PASS R305: real REL/27 OM371 Init+solid retries/54+27 Rnd/12F8 MT and Rnd/5TXE colors/nativeMoveAKG/waitIK retry/wait/chase/return/010/monitor/mode3 heap0\n");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check_r305(d,elf,(size_t)n);free(elf);gh_disc_close(d);return 0;}
