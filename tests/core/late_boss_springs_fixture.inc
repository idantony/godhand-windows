#include "game_enemy_request.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_row2.h"
#include "game_cloth_runtime.h"
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static void late_boss_springs_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned row,unsigned kind,unsigned needed)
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
 /* Original202708 registers EM6A's embedded C2 before constructing MD. */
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
 const int id=kind==0x275?0xcd:kind==0x256?0xae:kind==0x260?0xa8:kind==0x264?0xaa:0xc2;
 C(entry->initialize.effect_bank.bytes&&effects->emd_tables[id].bytes);
 C(!!entry->initialize.second_effect_bank.bytes==(kind==0x264));
 if(kind==0x264)C(effects->emd_tables[0xbc].bytes);
 C(gh_game_effects_register_boss_00305758(effects,profile->dependency,2,entry->initialize.effect_bank)==GH_EFFECT_ARGUMENT);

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
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};gh_game_scene_tables actors={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_bytes)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&!gh_cloth_runtime_from_elf(&globals,elf,elf_bytes)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes)&&!gh_scene_actors_0012e670(&actors,&bundle));
 const gh_cloth_step_bindings binding={.templates=&templates,.globals=&globals,.random=&init->random,.actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 if(needed){
  C(tail->spring_profile.original_scratch==(kind==0x256?0x61ac10u:0x61a9a0u)&&tail->spring_profile.count==(kind==0x256?8u:4u));
  gh_cloth_frame paused={0};const gh_game_mt no_draw=init->random;C(gh_enemy_spring_frame_002714e8(tail,&paused,&binding,NULL,&pc)==GH_CLOTH_UNSUPPORTED&&pc==0x2714e8&&!memcmp(&no_draw,&init->random,sizeof(no_draw)));
 }
 for(unsigned bad=0;bad<(needed?4u:2u);bad++){
  const gh_game_mt unchanged=init->random;const uint64_t generation=entry->resource.source.generation;const uint32_t scratch=tail->spring_profile.original_scratch;void *heap_owner=tail->spring_records.owner;
  if(!bad)entry->resource.source.generation++;if(bad==1)late_put(entry->object.view.bytes+0x1860,1);
  if(bad==2)tail->spring_profile.original_scratch^=0x10;if(bad==3)tail->spring_records.owner=NULL;
  gh_cloth_frame denied={0};C(gh_enemy_spring_frame_002714e8(tail,&denied,&binding,&pivot,&pc)==GH_CLOTH_UNSUPPORTED&&!memcmp(&unchanged,&init->random,sizeof(unchanged))&&!denied.prefix.stage);
  entry->resource.source.generation=generation;late_put(entry->object.view.bytes+0x1860,0);tail->spring_profile.original_scratch=scratch;tail->spring_records.owner=heap_owner;
 }
 if(!needed)C(!gh_enemy_spring_frame_002714e8(tail,NULL,NULL,NULL,&pc)&&!pc);
 for(unsigned frame=0;frame<10;frame++){
  C(!gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE));gh_cloth_frame step={0};gh_game_mt expected=init->random;uint32_t draw;
  if(needed)C(!gh_game_mt_next_0030f348(&expected,&draw));
  const gh_cloth_status moved=gh_enemy_spring_frame_002714e8(tail,&step,&binding,&pivot,&pc);
  if(moved)fprintf(stderr,"LATE R%X spring frame%u status%u pc%X\n",room_id,frame,moved,pc);
  C(!moved&&!pc&&!memcmp(&expected,&init->random,sizeof(expected)));
  C(!gh_enemy_spring_frame_002714e8(tail,&step,&binding,&pivot,&pc)&&!pc&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(!gh_enemy_entry_tail_abort(tail)&&!tail->spring_records.pointer&&!tail->springs_ready);
 C(!gh_enemy_entry_abort_prefix(entry)&&!gh_scene_actors_reset_0012e800(&actors));
 C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R%X real EMS%u Entry/model/271410 spring%d 10shared frames/MT/retry/native heap0 cleanup\n",room_id,row,needed);
}
static void late_boss_springs(gh_disc *disc,const uint8_t *elf,size_t bytes)
{
 int result=9;C(!gh_actor_spring_allocation_00271410(0x275,NULL,0,&result)&&!result);
 result=9;C(gh_actor_spring_allocation_00271410(0x256,elf,32,&result)==GH_SPRINGS_BOUNDS&&result==9);
 gh_event_spring_profile event={0},native={0},alias={0};
 C(!gh_event_spring_profile_from_elf(&event,0x256,elf,bytes)&&event.count==8&&event.radius==.05f&&event.original_scratch==0x61acd0&&
  !gh_actor_spring_profile_from_elf(&native,0x256,0x256,elf,bytes)&&native.count==8&&native.radius==.1f&&native.original_scratch==0x61ac10&&memcmp(event.indices,native.indices,sizeof(native.indices)));
 for(unsigned kind=0;kind<2;kind++){alias=(gh_event_spring_profile){0};C(!gh_actor_spring_profile_from_elf(&alias,0x256,kind?0x2a6:0x258,elf,bytes)&&!memcmp(&native,&alias,sizeof(native)));}
 const unsigned rooms[]={0x401,0x406,0x504,0x602,0x801},rows[]={2,0,1,0,0},kinds[]={0x275,0x256,0x260,0x264,0x26a},needs[]={0,1,1,0,0};
 for(unsigned i=0;i<5;i++){int needed=-1;C(!gh_actor_spring_allocation_00271410(i==2?0x250:kinds[i],elf,bytes,&needed)&&needed==(int)needs[i]);late_boss_springs_case(disc,elf,bytes,rooms[i],rows[i],kinds[i],needs[i]);}
}
