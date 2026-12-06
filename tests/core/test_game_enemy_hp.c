#include "game_enemy_hp.h"
#include "game_enemy_request.h"
#include "game_prepare.h"
#include <math.h>
#include <fenv.h>
#include "game_enemy_factory.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
#include "registered_transform_hp_fixture.inc"

/* Bounded original operation fixture: real R200 EMS activation, acquired EM01
 * holder, published EntryEm and its actual exchanged model. Later ctor
 * providers below supply only the already-completed input to this operation. */
static void verify_r200_alias_hp(gh_disc *disc)
{
 const unsigned stamps[]={0x0b,0x11,0x15};
 const uint32_t runtime_deps[]={0x228,0x229,0x227};
 const unsigned occurrences[]={1,4,0};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 size_t room_bytes,resource_bytes;
 uint8_t *room_data=load(disc,"st2/r200.dat",&room_bytes),*resource=load(disc,"em/em01.dat",&resource_bytes);
 gh_bundle bundle;C(!gh_bundle_open(room_data,room_bytes,&bundle));gh_bundle_entry ems;
 C(!gh_bundle_find(&bundle,"EMS",0,&ems));
 for(unsigned alias=0;alias<3;alias++){
  C(!fesetround(FE_TONEAREST));gh_heap *heap;C(!gh_heap_create(64*1024*1024,&heap));
  gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
  gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
  C(!gh_game_enemy_reset_00290230(init));gh_game_mt_seed_0030f2b0(&init->random,77);
  gh_boot_work work={.room=0x200};uint32_t disabled=0x20000000;memcpy((uint8_t *)&work+0x5e4,&disabled,4);
  uint8_t saved[GH_CORE_SAVE_BYTES];gh_core_save_view save={saved,sizeof(saved)};
  C(!gh_core_save_system_init(save));gh_game_prepare prepare={0};uint8_t game_state=0;
  C(!gh_game_prepare_002a5d40(&prepare,save,0x200,&game_state));gh_room_state room;
  C(!gh_room_state_select_002bebc8(&prepare,0x200,0,&room));gh_em_scene_placements placements={0};int loaded;
  C(!gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
  uint32_t flags;memcpy(&flags,room.active+12+(size_t)stamps[alias]*24+8,4);
  C(!gh_enemy_set_data_flags_00295498(&room,(uint16_t)stamps[alias],flags&0x7fffffffu));
  gh_enemy_request request;int spawn;int16_t vitality;uint32_t frontier;
  C(!gh_enemy_request_from_room_00294ca0(&room,stamps[alias],GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
    &request,&spawn,&vitality,&frontier)&&spawn&&request.dependency_flags==1);
  gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
  C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects));
  C(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));int added;
  C(!gh_game_objects_add_pinned_001fece0(objects,request.object_kind,resource,resource_bytes,&added)&&added);
  C(!gh_game_objects_set_file_extent(objects,request.object_kind,resource,resource_bytes));
  uint8_t scenario=0,serial=0;uint32_t fog=0;
  gh_enemy_entry_bindings bindings={.init=init,.pools=&pools,.room_objects=objects,.global_objects=global,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,
    .factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_enemy_entry *entry=calloc(1,sizeof(*entry));C(entry);int original;
  C(gh_enemy_entry_002905d0(entry,&bindings,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
    entry->frontier==0x28ebf0&&entry->published&&entry->initialize.model.model.ready&&
    entry->initialize.model.occurrence==occurrences[alias]);
  uint8_t *raw=entry->object.view.bytes;uint32_t dependency;memcpy(&dependency,raw+0x564,4);
  C(dependency==runtime_deps[alias]);
  gh_enemy_entry_tail tail={.entry=entry,.stage=3};
  static const uint16_t expected_hp[]={322,388,455,544,610,677,766,832};
  saved[0x156]=6;memset(saved+0xa8,1,6); /* R200 room-high byte2 is nonzero. */
  const uint32_t heat=0x44800000;memcpy(init->heat+4,&heat,4);
  for(unsigned mode=0;mode<4;mode++){
   C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
   for(unsigned level=1;level<=8;level++)for(unsigned difficulty=0;difficulty<3;difficulty++){
    raw[0x186b]=(uint8_t)level;saved[0x1f]=(uint8_t)difficulty;
    uint32_t expected=expected_hp[level-1];
    if(!difficulty)expected=(uint32_t)(((uint64_t)expected*UINT64_C(13421773))>>24);
    else if(difficulty==2)expected+=20;
    gh_enemy_hp state={0};gh_game_mt before=init->random;
    if(!difficulty)C(gh_enemy_hp_initialize_00202b88(&state,&tail,GH_EM_NUMERIC_EXACT)==
      GH_ACTOR_MODEL_UNSUPPORTED&&state.frontier==0x20367c&&!state.stage);
    C(gh_enemy_hp_initialize_00202b88(&state,&tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==
      GH_ACTOR_MODEL_UNSUPPORTED&&state.frontier==0x2036b0&&state.hp==expected&&state.equipped_count==6);
    uint16_t maximum,current;memcpy(&maximum,raw+0x548,2);memcpy(&current,raw+0x54a,2);
    C(maximum==expected&&current==expected&&raw[0x17c1]==1&&!raw[0x622]&&
      !memcmp(&before,&init->random,sizeof(before))&&fegetround()==modes[mode]&&
      fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
    /* A completed original invocation must not rerun after live fields change. */
    raw[0x17c1]=0x5a;raw[0x186b]=(uint8_t)(9-level);saved[0x1f]=(uint8_t)((difficulty+1)%3);
    C(gh_enemy_hp_initialize_00202b88(&state,&tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==
      GH_ACTOR_MODEL_UNSUPPORTED&&state.hp==expected&&raw[0x17c1]==0x5a&&
      !memcmp(&before,&init->random,sizeof(before))&&fegetround()==modes[mode]&&
      fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
    memcpy(&current,raw+0x54a,2);C(current==expected);
   }
  }

  C(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
  C(!gh_enemy_entry_abort_prefix(entry));free(entry);
  gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
  C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 free(resource);free(room_data);puts("genuine R200 EM01 exchanged227/228/229 hp originaltables all8ranks/4FEnv/retry/noextraRNG");
}

int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n,m;uint8_t*room=load(d,"st1/r100.dat",&n),*em=load(d,"em/em02.dat",&m);gh_bundle bundle;C(!gh_bundle_open(room,n,&bundle));
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 size_t core_n;uint8_t*core=load(d,"etc/core_usa.bin",&core_n);gh_bundle cb;gh_bundle_entry idd;C(!gh_bundle_open(core,core_n,&cb)&&!gh_id_find_language_data(&cb,&idd));gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects));C(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,m,&added)&&added==1);C(!gh_game_objects_set_file_extent(objects,0x202,em,m));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,7);C(!gh_game_enemy_reset_00290230(init));int foreign;uint32_t frontier;C(!gh_enemy_manager_insert_00290048(init,9,&foreign,-1,&frontier));
 gh_boot_work work={0};work.room=0x100;uint32_t disabledSE=0x20000000;memcpy((uint8_t*)&work+0x5e4,&disabledSE,4);uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=255;uint32_t fog=0;
 gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={saved,sizeof(saved)},.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_request request={.object_kind=0x202,.position_xyz={0x3f800000,0x40000000,0x40400000},.dependency_kind=0x20a,.entry_number=3};gh_enemy_entry entry={0};int original=9;
 uint32_t inhibit=0x100000;memcpy((uint8_t*)&work+0x594,&inhibit,4);
 C(!gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)&&!original&&!entry.object.allocation.pointer&&serial==255&&!pools.blocks[0].used_count);
 C(!gh_enemy_entry_abort_prefix(&entry));inhibit=0;memcpy((uint8_t*)&work+0x594,&inhibit,4);

 C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&!original&&entry.published&&entry.stage==8);
 C(serial==0&&entry.object.view.bytes[0x2fc]==255&&entry.object.view.bytes[0x640]==3&&entry.initialize.model.model.ready&&entry.initialize.model.model.part_count==31);
 C(entry.slot==0&&init->enemy_actors[0]==&entry.object&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemies&&init->enemy_next[9]==0&&init->enemy_prev[0]==9);
 const gh_room_vector*vector;C(!gh_room_registry_view(&pools,0x754c58,&vector)&&vector->count==1);
 gh_game_cockpit*c;C(!gh_game_cockpit_create(runtime,ids,&init->random,&c));C(!gh_core_save_system_init(b.save)&&!gh_game_cockpit_initialize_00140c88(c,b.save));gh_id_base*ui;C(!gh_game_cockpit_base(c,0xe00,&ui));
 uint32_t counter=UINT32_MAX;memcpy(init->enemies+0x55c,&counter,4);gh_enemy_entry_tail tail={0};C(gh_enemy_entry_continue_002022d0(&tail,&entry,NULL)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x2abbe8);
 C(gh_enemy_entry_continue_002022d0(&tail,&entry,c)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x202b88&&tail.stage==3&&tail.original_counter==UINT32_MAX&&ui->playing&&tail.base.cockpit_base==ui);
 memcpy(&counter,init->enemies+0x55c,4);C(counter==0&&entry.object.view.bytes[0x140]==4);uint32_t flags27;memcpy(&flags27,entry.initialize.model.model.parts[27].bytes+0x154,4);C(!(flags27&0x1100000));
 uint32_t mt_index=init->random.index;C(gh_enemy_entry_continue_002022d0(&tail,&entry,c)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x202b88&&init->random.index==mt_index);memcpy(&counter,init->enemies+0x55c,4);C(!counter);
 gh_enemy_hp hp={0};uint8_t*raw=entry.object.view.bytes;uint16_t hpword;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){C(!fesetround(modes[mode]));
 for(unsigned level=1;level<=8;level++)for(unsigned difficulty=0;difficulty<3;difficulty++){
  static const unsigned expected[]={148,192,236,296,340,399,444,488};raw[0x186b]=(uint8_t)level;saved[0x1f]=(uint8_t)difficulty;hp=(gh_enemy_hp){0};unsigned expect=expected[level-1];
  if(difficulty==0){C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.frontier==0x20367c&&!hp.stage);float factor;uint32_t factorbits=0x3f4ccccd;memcpy(&factor,&factorbits,4);expect=(unsigned)((double)expect*(double)factor);}else if(difficulty==2)expect+=20;
  C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.frontier==0x2036b0&&hp.hp==expect);memcpy(&hpword,raw+0x548,2);C(hpword==expect);memcpy(&hpword,raw+0x54a,2);C(hpword==expect);
 }
 C(fegetround()==modes[mode]);}C(!fesetround(FE_TONEAREST));
 raw[0x186b]=1;saved[0x1f]=0;uint32_t newgame=0x4000000;memcpy(saved+0x14,&newgame,4);hp=(gh_enemy_hp){0};C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.hp==148);newgame=0;memcpy(saved+0x14,&newgame,4);
 uint32_t parts=pools.blocks[0].used_count;C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&serial==0&&pools.blocks[0].used_count==parts);
 gh_enemy_request changed=request;changed.entry_number++;
 C(gh_enemy_entry_002905d0(&entry,&b,&changed,0,0,&original)==GH_ACTOR_MODEL_BUSY&&serial==0);
 init->enemy_actors[0]=&foreign;C(gh_enemy_entry_abort_prefix(&entry)==GH_ACTOR_MODEL_BUSY&&entry.initialize.model.model.ready&&pools.blocks[0].used_count==parts);init->enemy_actors[0]=&entry.object;
 C(!gh_enemy_entry_abort_prefix(&entry)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&vector->count==0&&init->enemy_actors[9]==&foreign&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemy_top&&init->enemy_next[9]==255);
 verify_registered_transform_hp(d,&b,c);
 C(!gh_game_cockpit_destroy(c));gh_id_runtime_destroy(runtime);free(ids);free(core);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!fesetround(FE_TONEAREST));C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(em);free(room);verify_r200_alias_hp(d);gh_disc_close(d);puts("PASS actualEntryEm202 realresource/serialwrap/registry/manager/model31/scopedforeign-preservingabort HP24level-difficulty/reference-policy/newgame-gate/frontier2036B0");return 0;
}
