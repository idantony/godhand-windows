#include "game_enemy_move.h"
#include "game_actor_motion_r401_wait.h"
#include "game_player_root_delta.h"
#include "r401_bar_fixture.inc"
/* The actual action body is tested through its enclosing Move return boundary.
 * This records a precise pause, never claims the unexecuted manager tail. */
static gh_actor_motion_status r401_wait_stop(gh_enemy202_move *s,uint32_t pc,gh_actor_motion_status x){s->frontier=pc;return x;}
static gh_actor_motion_status r401_wait_tail_boundary(gh_enemy202_move *s,uint8_t *p){(void)p;C(s->substate67_stage==5);return r401_wait_stop(s,0x2097e0,GH_ACTOR_MOTION_UNSUPPORTED);}
#define word late_word
#define put late_put
#define stop r401_wait_stop
#define advance_state0_tail r401_wait_tail_boundary
#include "game_enemy_move_r401_wait.inc"
#undef advance_state0_tail
#undef stop
#undef put
#undef word
static void r401_wait_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned row,unsigned kind,unsigned needed)
{
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 size_t core_bytes=0;uint8_t *core=NULL,*esp=NULL,*emit=NULL;gh_game_effects *effects=NULL;
 {core=load(disc,"etc/core.dat",&core_bytes);effects=calloc(1,sizeof(*effects));esp=calloc(1,0x100180);emit=calloc(1,0x26060);
  C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&bundle));}
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes,.effects=effects};
 gh_enemy_actor native_enemy={0};gh_enemy_entry *entry=&native_enemy.entry;int ready=0;gh_actor_model_status status=gh_enemy_entry_002905d0(entry,&b,&request,0,0,&ready);
 fprintf(stderr,"LATE R%X kind%X dep%X Entry %u pc%X stage%u modelstage%u parts%u\n",room_id,kind,request.dependency_kind,status,entry->frontier,entry->stage,entry->initialize.stage,entry->initialize.model.model.part_count);
 C(status==GH_ACTOR_MODEL_UNSUPPORTED&&entry->frontier==0x28ebf0&&entry->stage==8&&entry->initialize.stage==3&&entry->initialize.model.model.ready);
 gh_enemy_entry_tail *tail=&native_enemy.tail;status=gh_enemy_entry_continue_002022d0(tail,entry,cockpit);
 fprintf(stderr,"LATE R%X Tail %u pc%X count%u scratch%X ready%u\n",room_id,status,tail->frontier,tail->spring_profile.count,tail->spring_profile.original_scratch,tail->springs_ready);
 C(status==GH_ACTOR_MODEL_UNSUPPORTED&&tail->frontier==0x202b88&&tail->stage==3&&!!tail->spring_records.pointer==needed&&tail->springs_ready==needed);
 C(!late_word(entry->object.view.bytes+0x1860));const size_t allocated=gh_heap_used(heap);const gh_game_mt before=init->random;
 C(gh_enemy_entry_continue_002022d0(tail,entry,cockpit)==status&&gh_heap_used(heap)==allocated&&!memcmp(&before,&init->random,sizeof(before)));
 gh_actor_model *model=&entry->initialize.model.model;C(gh_enemy_entry_model_has_registered_resource(model));
 const gh_late_boss *profile=gh_late_boss_placement(&request,(uint16_t)room_id);
 C(profile&&profile->first+8u<=entry->resource.file_extent&&model->native_identity==model);
 C(late_word(model->root.bytes+0x118)==profile->scale);
 unsigned occurrence=99;
 C(!gh_enemy_model_occurrence_002ddea0(kind,request.dependency_kind,&occurrence)&&
    occurrence==(unsigned)(room_id==0x504)&&entry->initialize.model.occurrence==occurrence);
 for(unsigned bad=0;bad<6;bad++){
  gh_enemy_request reject=request;
  if(!bad)reject.entry_number++;if(bad==1)reject.appearance++;if(bad==2)reject.flags^=1;
  if(bad==3)reject.dependency_flags=1;if(bad==4)reject.object_kind++;if(bad==5)reject.dependency_kind++;
  C(!gh_late_boss_placement(&reject,(uint16_t)room_id));
 }
 C(!gh_late_boss_placement(&request,(uint16_t)(room_id+1)));
 gh_enemy_hp *health=&native_enemy.hp;
 C(gh_enemy_hp_initialize_00202b88(health,tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MODEL_UNSUPPORTED&&
    health->stage==1&&health->frontier==0x2036b0&&health->hp&&model->root.bytes[0x17c1]&&model->root.bytes[0x622]);
 C(late_word(model->root.bytes+0x548)==health->hp*0x10001u);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_enemy_motion *first=&native_enemy.motion;
 C(gh_enemy_motion_initialize_002036b0(first,health,&ik,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&
    first->stage==2&&first->frontier==(room_id==0x801?0x306528u:0x157c18u));
 C(model->root.bytes[0x2f5]==profile->state&&first->motion_offset==late_word(entry->resource.bytes+profile->first)&&
    first->sequence_offset==late_word(entry->resource.bytes+profile->first+4));
 native_enemy.b.entry=b;native_enemy.b.canonical_rate=&rate;
 gh_enemy202_move action={.enemy=&native_enemy,.runtime={.entry=entry,.motion=&first->motion}};
 uint8_t *p=model->root.bytes;gh_actor_motion *m=&first->motion;
 C(gh_r401_wait_binding(&m->b));
 for(unsigned mirror=0;mirror<2;mirror++){
  p[0x2f6]=0;p[0x17c3]=(uint8_t)mirror;action=(gh_enemy202_move){.enemy=&native_enemy,.runtime={.entry=entry,.motion=m}};
  const uint32_t mtb=late_word(entry->resource.bytes+0x23f8),seq=late_word(entry->resource.bytes+0x23fc);
  const gh_game_mt unchanged=init->random;
  for(unsigned bad=0;bad<7;bad++){
   const uint64_t gen=entry->resource.source.generation;gh_actor_motion_bindings wrong=m->b;
   if(bad==6)entry->resource.source.generation++;
   C(!gh_r401_wait_parameters(&wrong,mtb+(bad==0?4u:0u),seq+(bad==1?4u:0u),bad==2?0x3f800000u:0,bad==3?1u:0,(uint16_t)(2u*mirror+(bad==4?1u:bad==5?0x40u:0u))));
   entry->resource.source.generation=gen;
  }
  for(unsigned frame=0;frame<150;frame++){
   action.substate67_stage=0;action.frontier=0;
   gh_actor_motion_status moved=advance_r401_wait_002477f0(&action,p);
   if(moved!=GH_ACTOR_MOTION_UNSUPPORTED||action.frontier!=0x2097e0)fprintf(stderr,"R401 frame%u mirror%u status%u pc%X motionstage%u detail%X sample%g seqflags%X\n",frame,mirror,moved,action.frontier,m->stage,m->detail,m->sequence_time,late_word(p+0x3ac));
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x2097e0&&p[0x2f6]==1&&gh_actor_motion_bound_r401_wait(m));
   C(late_word(p+0x54c)==0x40400000&&(late_word(p+0x16d0)&0x20000)&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));
   C(!m->sequence_pending);
  }
  for(unsigned bad=0;bad<4;bad++){
   const uint64_t gen=entry->resource.source.generation;const gh_actor_motion_invocation issued=m->original_call;
   const uint16_t flags=m->flags;const float sample=m->sequence_time;gh_actor_motion wrong_motion={0};
   if(!bad)entry->resource.source.generation++;
   if(bad==1)m->original_call.resource_bytes--;
   if(bad==2)m->flags^=2;
   if(bad==3)action.runtime.motion=&wrong_motion;
   action.substate67_stage=0;
   C(advance_r401_wait_002477f0(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x2477f0&&m->sequence_time==sample&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));
   entry->resource.source.generation=gen;m->original_call=issued;m->flags=flags;action.runtime.motion=m;
  }
  const uint8_t phase=p[0x2f6];p[0x2f5]=0x99;C(!gh_actor_motion_bound_r401_wait(m));
  action.substate67_stage=0;C(advance_r401_wait_002477f0(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x2477f0&&p[0x2f6]==phase&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));p[0x2f5]=0x96;
 }
 check_r401_bar(disc,elf,elf_bytes,entry,cockpit,id_runtime,ids,&room,heap,save,&scenario);
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 C(!gh_enemy_entry_tail_abort(tail)&&!tail->spring_records.pointer&&!tail->springs_ready);
 C(!gh_enemy_entry_abort_prefix(entry)&&!gh_scene_actors_reset_0012e800(&actors));
 C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R401 actual EMS2/native EM75 C1 and 150 persistent96 frames on both mirror sides/noMT/heap0\n");
}
static void check_r401_96(gh_disc *disc,const uint8_t *elf,size_t bytes){r401_wait_case(disc,elf,bytes,0x401,2,0x275,0);}
