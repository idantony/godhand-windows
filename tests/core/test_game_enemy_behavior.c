#include "game_enemy_behavior.h"
#include "game_enemy_request.h"
#include "game_prepare.h"
#include "game_camera_envelope.h"
#include "game_ray_static.h"
#include "game_actor_motion_ik.h"
#include <math.h>
#include <fenv.h>
#include "game_enemy_factory.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include "../../src/assets/elf_file_span.h"
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}

/* The dispatch keys are the runtime dependency and status. Exercise
 * both arms of the conditional selectors without changing placement,
 * model, spawn request or random stream. */
static void verify_behavior_tables(gh_enemy_entry *entry, gh_enemy_timers *timers)
{
  uint8_t *p = entry->object.view.bytes;
  gh_boot_work *work = entry->b.work;
  const int16_t room = work->room;
  const gh_game_mt rng = entry->b.init->random;
  const size_t size = entry->b.boot_elf_bytes;
  uint8_t *before = malloc(entry->object.view.size);
  C(before);
  memcpy(before, p, entry->object.view.size);
  memset(p + 0x17b8, 0xa5, 6);
  gh_enemy_behavior retry = {0};
  entry->b.boot_elf_bytes = 52;
  C(gh_enemy_behavior_initialize_002064fc(&retry, timers) == GH_ACTOR_MOTION_UNSUPPORTED && !retry.stage &&
    !retry.timers && retry.frontier == 0x2064fc &&
    !memcmp(p + 0x17b8, (const uint8_t[]){165, 165, 165, 165, 165, 165}, 6));
  entry->b.boot_elf_bytes = size;
  C(gh_enemy_behavior_initialize_002064fc(&retry, timers) == GH_ACTOR_MOTION_UNSUPPORTED &&
    retry.stage == 2 && !memcmp(p + 0x17b8, (const uint8_t[]){1, 0, 0, 1, 0, 1}, 6));

  const uint32_t clone = 0x21f;
  memcpy(p + 0x564, &clone, 4);
  for (unsigned action = 0; action <= 1; ++action) {
    gh_enemy_behavior s = {0};
    memcpy(p + 0x16d4, &(uint32_t){action << 20}, 4);
    p[0x186b] = 8;
    C(gh_enemy_behavior_initialize_002064fc(&s, timers) == GH_ACTOR_MOTION_UNSUPPORTED && s.stage == 2 &&
      s.frontier == 0x1fe218 &&
      !memcmp(p + 0x17b8,
              action ? (const uint8_t[]){0, 0, 0, 0, 0, 0} : (const uint8_t[]){2, 2, 2, 1, 0, 2}, 6) &&
      gh_elf_le32(p + 0x76c) == (action ? 0x3f800000u : 0x40000000u));
  }
  uint8_t result[6];
  memcpy(p + 0x564, &(uint32_t){0x218}, 4);
  work->room = 1;
  C(gh_enemy_behavior_selectors(entry, result) && !memcmp(result, (const uint8_t[]){0, 0, 0, 0, 0, 1}, 6));
  work->room = room;
  /* 206BDC bypasses all rank multipliers. 206A78 applies one
   * truncated product. Room 801 overrides both after the product. */
  for (unsigned fixed = 0; fixed <= 1; fixed++) {
    memcpy(p + 0x564, &(uint32_t){fixed ? 0x209 : 0x225}, 4);
    for (unsigned override = 0; override <= 1; override++) {
      gh_enemy_behavior s = {0};
      work->room = override ? 0x801 : room;
      p[0x186b] = 8;
      C(gh_enemy_behavior_initialize_002064fc(&s, timers) == GH_ACTOR_MOTION_UNSUPPORTED && s.stage == 2 &&
        gh_elf_le32(p + 0x76c) == (override ? 0x3f800000u
                                   : fixed  ? 0x3fc00000u
                                            : 0x4083ffffu));
    }
  }
  work->room = room;
  memcpy(p, before, entry->object.view.size);
  free(before);
  C(!memcmp(&rng, &entry->b.init->random, sizeof(rng)));
}

/* Bounded original operation fixture: real R200 EMS activation, acquired EM01
 * holder, published EntryEm and its actual exchanged model. Later ctor
 * providers below supply only the already-completed input to this operation. */
static void verify_r200_alias_behavior(gh_disc *disc, const uint8_t *elf, size_t bytes)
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
  gh_enemy_entry_bindings bindings={.boot_elf=elf,.boot_elf_bytes=bytes,.init=init,.pools=&pools,.room_objects=objects,.global_objects=global,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,
    .factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_enemy_entry *entry=calloc(1,sizeof(*entry));C(entry);int original;
  C(gh_enemy_entry_002905d0(entry,&bindings,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
    entry->frontier==0x28ebf0&&entry->published&&entry->initialize.model.model.ready&&
    entry->initialize.model.occurrence==occurrences[alias]);
  uint8_t *raw=entry->object.view.bytes;uint32_t dependency;memcpy(&dependency,raw+0x564,4);
  C(dependency==runtime_deps[alias]);
  gh_enemy_entry_tail tail={.entry=entry,.stage=3};gh_enemy_hp hp={.tail=&tail,.stage=1};
  gh_enemy_motion motion={.hp=&hp};gh_enemy_pose pose={.motion=&motion};
  gh_enemy_shadow shadow={.pose=&pose};gh_enemy_solids solids={.shadow=&shadow};
  gh_enemy_node_cache nodes={.solids=&solids};gh_enemy_timers timers={.nodes=&nodes,.stage=2};
  /* Expected bits are fixed independently from the production multiply:
   * original1.5/rank contract with the project's explicit EE truncation
   * reference; level4 is40199999, not host-RNE4019999A. */
  static const uint32_t expected_speed[]={0x3fc00000,0x3fe66667,0x40066666,0x40199999,
    0x40366666,0x40499999,0x405ccccc,0x40700000};
  static const uint8_t expected_selectors[]={2,2,2,1,2,2};
  for(unsigned mode=0;mode<4;mode++){
   C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
   for(unsigned level=1;level<=8;level++){
    raw[0x186b]=(uint8_t)level;memset(raw+0x17b8,0xaa,6);gh_enemy_behavior state={0};
    gh_game_mt before=init->random;
    C(gh_enemy_behavior_initialize_002064fc(&state,&timers)==GH_ACTOR_MOTION_UNSUPPORTED&&
      state.frontier==0x1fe218&&state.stage==2&&!memcmp(raw+0x17b8,expected_selectors,6));
    uint32_t speed;memcpy(&speed,raw+0x76c,4);
    C(speed==expected_speed[level-1]&&!memcmp(&before,&init->random,sizeof(before))&&
      fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
    raw[0x17b8]=0x5a;raw[0x186b]=(uint8_t)(9-level);
    C(gh_enemy_behavior_initialize_002064fc(&state,&timers)==GH_ACTOR_MOTION_UNSUPPORTED&&
      state.frontier==0x1fe218&&raw[0x17b8]==0x5a);
    memcpy(&speed,raw+0x76c,4);C(speed==expected_speed[level-1]&&
      !memcmp(&before,&init->random,sizeof(before))&&fegetround()==modes[mode]&&
      fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
   }
   /* Both sources of the no-lost bit preserve unrelated flags. */
   work.room=0x803;raw[0x186b]=1;gh_enemy_behavior pending={0};
   C(gh_enemy_behavior_initialize_002064fc(&pending,&timers)==GH_ACTOR_MOTION_UNSUPPORTED&&
     pending.frontier==0x1fe218 && pending.stage==2 && (gh_elf_le32(raw+0x16d4)&0x1000u) &&
     !memcmp(raw+0x17b8,expected_selectors,6));
   work.room=0x200;raw[0x17b9]=0x5a;
   C(gh_enemy_behavior_initialize_002064fc(&pending,&timers)==GH_ACTOR_MOTION_UNSUPPORTED&&
     pending.frontier==0x1fe218&&raw[0x17b9]==0x5a&&fegetround()==modes[mode]&&
     fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  }

  C(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
  C(!gh_enemy_entry_abort_prefix(entry));free(entry);
  gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
  C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 free(resource);free(room_data);puts("genuine R200 EM01 exchanged227/228/229 behavior originaltables all8ranks/4FEnv/retry/noextraRNG");
}

int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n,m;uint8_t*room=load(d,"st1/r100.dat",&n),*em=load(d,"em/em02.dat",&m);gh_bundle bundle;C(!gh_bundle_open(room,n,&bundle));
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 size_t core_n;uint8_t*core=load(d,"etc/core_usa.bin",&core_n);gh_bundle cb;gh_bundle_entry idd;C(!gh_bundle_open(core,core_n,&cb)&&!gh_id_find_language_data(&cb,&idd));gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects));C(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,m,&added)&&added==1);C(!gh_game_objects_set_file_extent(objects,0x202,em,m));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,7);C(!gh_game_enemy_reset_00290230(init));int foreign;uint32_t frontier;C(!gh_enemy_manager_insert_00290048(init,9,&foreign,-1,&frontier));
 gh_boot_work work={0};work.room=0x100;uint32_t disabledSE=0x20000000;memcpy((uint8_t*)&work+0x5e4,&disabledSE,4);uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=255;uint32_t fog=0;
 FILE *ef = fopen(argv[2], "rb");
 C(ef && !fseek(ef, 0, SEEK_END));
 long en = ftell(ef);
 C(en > 0);
 rewind(ef);
 uint8_t *elf = malloc((size_t)en);
 C(elf && fread(elf, 1, (size_t)en, ef) == (size_t)en);
 fclose(ef);
 gh_enemy_entry_bindings b = {.boot_elf = elf,
                              .boot_elf_bytes = (size_t)en,
                              .init = init,
                              .pools = &pools,
                              .global_objects = global,
                              .room_objects = objects,
                              .work = &work,
                              .room_heap = heap,
                              .packet_heap = heap,
                              .fog_rgb = &fog,
                              .save = {saved, sizeof(saved)},
                              .scenario14 = &scenario,
                              .factory_serial = &serial,
                              .policy = GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_request request={.object_kind=0x202,.position_xyz={0x3f800000,0x40000000,0x40400000},.dependency_kind=0x20a,.flags=0x04000000,.appearance=3,.entry_number=3};gh_enemy_entry entry={0};int original=9;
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
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,(size_t)en));
 gh_enemy_motion motion={0};gh_actor_motion_status motionstatus=gh_enemy_motion_initialize_002036b0(&motion,&hp,&ik,NULL,NULL);printf("enemy motion status%d frontier%x stage%u beginstage%u\n",motionstatus,motion.frontier,motion.stage,motion.motion.stage);
 C(motionstatus==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x157c18&&motion.stage==2&&motion.motion.complete&&motion.motion.sequence_valid&&motion.motion_offset==3803136&&motion.sequence_offset==3816512&&raw[0x2f5]==0x67);
 C(gh_enemy_motion_initialize_002036b0(&motion,&hp,&ik,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x157c18);
 int ended=9;gh_actor_motion_status sampled=gh_enemy_motion_initial_step_00204abc(&motion,1.0f,GH_STATIC_BINARY32_REFERENCE,&ended);printf("enemy sampled%d frontier%x stage%u\n",sampled,motion.frontier,motion.stage); C(sampled==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x152a20&&motion.stage==4);
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));gh_camera_envelope envelope={0};uint32_t posefrontier=0;C(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)en,&posefrontier));
 gh_motion_solve_bindings solvebinding={.model=&entry.initialize.model.model,.work=&work,.actors=&actors,.ik_globals=&ik,.atan_coeff=envelope.atan_coeff};gh_enemy_pose pose={0};C(gh_enemy_pose_initialize_00204af8(&pose,&motion,NULL,GH_STATIC_BINARY32_REFERENCE)==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x152a20);
 gh_actor_motion_status posestatus=gh_enemy_pose_initialize_00204af8(&pose,&motion,&solvebinding,GH_STATIC_BINARY32_REFERENCE);printf("enemy pose%d frontier%x stage%u solveindex%u\n",posestatus,pose.frontier,pose.stage,pose.solve.index);
 C(posestatus==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x14ef50&&pose.stage==3&&pose.solve.index==0);
 C(actors.ray.native_queries==2);uint64_t queries=actors.ray.native_queries;C(gh_enemy_pose_initialize_00204af8(&pose,&motion,&solvebinding,GH_STATIC_BINARY32_REFERENCE)==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x14ef50&&actors.ray.native_queries==queries);
 uint8_t before_shadow[GH_EM202_BYTES];memcpy(before_shadow,raw,sizeof(before_shadow));gh_enemy_shadow shadow={0};C(gh_enemy_shadow_initialize_00204b10(&shadow,&pose)==GH_ACTOR_MOTION_UNSUPPORTED&&shadow.frontier==0x204b4c&&shadow.stage==1&&shadow.shadow.initialized&&shadow.shadow.packets[0]==raw+0x780&&shadow.shadow.packets[1]==raw+0xed0&&shadow.shadow.pattern_original==0x3c3f68);
 C(!memcmp(raw,before_shadow,0x780)&&!memcmp(raw+0x1620,before_shadow+0x1620,GH_EM202_BYTES-0x1620));uint64_t packetword;memcpy(&packetword,raw+0x780,8);C(packetword==0x10000074);memcpy(&packetword,raw+0x780+0x740,8);C(packetword==0x3a0000f8);C(!memcmp(raw+0x780,raw+0xed0,0x750));
 gh_player_shadow invalid={0};gh_title_player_view shortview=entry.object.view;shortview.size=0x161f;uint8_t after_shadow[GH_EM202_BYTES];memcpy(after_shadow,raw,sizeof(after_shadow));C(gh_game_actor_shadow_initialize_0014ef50(&invalid,&shortview,0x780,0x3c3f68)==GH_PLAYER_BOUNDS&&!memcmp(raw,after_shadow,sizeof(after_shadow))&&!invalid.initialized);
 C(gh_enemy_shadow_initialize_00204b10(&shadow,&pose)==GH_ACTOR_MOTION_UNSUPPORTED&&!memcmp(raw,after_shadow,sizeof(after_shadow)));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);uint8_t foreignbytes[0x5b0]={0};gh_title_player_view foreignview;C(!gh_game_object_construct_002a7338(foreignbytes,sizeof(foreignbytes),&foreignview));gh_collision_solid_unit*foreignunit;C(!gh_collision_solid_create_unit_001346f8(&solids,heap,&foreignview,1,0x3e99999a,&foreignunit,&frontier));
 gh_enemy_solids enemySolids={0};C(gh_enemy_solids_initialize_00204b4c(&enemySolids,&shadow,NULL,heap)==GH_ACTOR_MOTION_UNSUPPORTED&&enemySolids.frontier==0x1346f8&&!enemySolids.stage);
 C(gh_enemy_solids_initialize_00204b4c(&enemySolids,&shadow,&solids,heap)==GH_ACTOR_MOTION_UNSUPPORTED&&enemySolids.frontier==0x14b730&&enemySolids.stage==4&&solids.unit_count==2&&solids.global_00460d18==1);
 C(enemySolids.unit->type==5&&enemySolids.unit->bound_radius_bits==0x3e4ccccd&&enemySolids.sphere->radius_bits==0x3f333333&&enemySolids.sphere->matrix==raw+0x80&&raw[0x1868]==1);
 uint32_t rngflags;memcpy(&rngflags,raw+0x16d0,4);C(!(rngflags&0x200));
 uint32_t finalMT=init->random.index;C(gh_enemy_solids_initialize_00204b4c(&enemySolids,&shadow,&solids,heap)==GH_ACTOR_MOTION_UNSUPPORTED&&init->random.index==finalMT&&solids.unit_count==2);
 gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,(size_t)en));gh_enemy_node_cache nodes={0};C(gh_enemy_node_cache_initialize_002055b8(&nodes,&enemySolids,&names)==GH_PLAYER_NODES_UNSUPPORTED&&nodes.frontier==0x205ae4&&nodes.stage==2&&nodes.cursor==11);
 unsigned foundnames=0;for(unsigned ni=0;ni<11;ni++)if(nodes.nodes[ni].bytes){foundnames++;C(nodes.nodes[ni].owner==&entry.initialize.model.model);gh_model_mesh mesh;C(!gh_model_mesh_at(&entry.initialize.model.model.script,nodes.nodes[ni].mesh_index,&mesh)&&!memcmp(mesh.name,names.names[ni],8));if(ni>=8){uint32_t flags;memcpy(&flags,nodes.nodes[ni].bytes+0x380,4);C(flags&1);}}printf("actualEM202nodecache%uof11\n",foundnames);C(foundnames>0);
 C(gh_enemy_node_cache_initialize_002055b8(&nodes,&enemySolids,&names)==GH_PLAYER_NODES_UNSUPPORTED&&nodes.frontier==0x205ae4);
 uint32_t untouched=0xdeadbeef,cleared=0xfeedface;memcpy(raw+0x73c,&untouched,4);memcpy(raw+0x740,&cleared,4);gh_game_mt expectedMT=init->random;uint32_t expectedWords[3];for(unsigned ti=0;ti<3;ti++)C(!gh_game_mt_next_0030f348(&expectedMT,&expectedWords[ti]));
 gh_enemy_timers timers={0};C(gh_enemy_timers_initialize_00205ae4(&timers,&nodes,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MOTION_UNSUPPORTED&&timers.frontier==0x30f530&&timers.pending&&timers.cursor==0&&timers.pending_word==expectedWords[0]);
 C(gh_enemy_timers_initialize_00205ae4(&timers,&nodes,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MOTION_UNSUPPORTED&&timers.frontier==0x2064fc&&timers.stage==2&&timers.cursor==3&&!timers.pending&&!memcmp(&expectedMT,&init->random,sizeof(expectedMT))&&!memcmp(timers.words,expectedWords,sizeof(expectedWords)));
 memcpy(&untouched,raw+0x73c,4);memcpy(&cleared,raw+0x740,4);C(untouched==0xdeadbeef&&!cleared&&!raw[0x1869]);uint32_t timerIndex=init->random.index;C(gh_enemy_timers_initialize_00205ae4(&timers,&nodes,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MOTION_UNSUPPORTED&&init->random.index==timerIndex);
 verify_behavior_tables(&entry,&timers);
 static const uint32_t speeds[]={0x3f800000,0x3f99999a,0x3fb33333,0x3fcccccd,0x3ff33333,0x40066666,0x40133333,0x40200000};for(unsigned level=1;level<=8;level++){
 raw[0x186b]=(uint8_t)level;memset(raw+0x17b8,0xaa,6);gh_enemy_behavior behavior={0};C(gh_enemy_behavior_initialize_002064fc(&behavior,&timers)==GH_ACTOR_MOTION_UNSUPPORTED&&behavior.frontier==0x1fe218&&behavior.stage==2);uint32_t speed;memcpy(&speed,raw+0x76c,4);C(speed==speeds[level-1]&&raw[0x17b9]==0&&raw[0x17b8]==1&&raw[0x17ba]==0&&raw[0x17bd]==1&&raw[0x17bb]==1&&raw[0x17bc]==0);}
 gh_enemy_behavior special = {0};
 const uint32_t flags_before = gh_elf_le32(raw + 0x16d4);
 work.room = 0x803;
 C(gh_enemy_behavior_initialize_002064fc(&special, &timers) == GH_ACTOR_MOTION_UNSUPPORTED &&
   special.frontier == 0x1fe218 && special.stage == 2 &&
   gh_elf_le32(raw + 0x16d4) == (flags_before | 0x1000u));
 memcpy(raw + 0x16d4, &flags_before, 4);
 work.room = 0x801;
 special = (gh_enemy_behavior){0};
 C(gh_enemy_behavior_initialize_002064fc(&special, &timers) == GH_ACTOR_MOTION_UNSUPPORTED &&
   special.frontier == 0x1fe218 && gh_elf_le32(raw + 0x76c) == 0x3f800000);
 work.room = 0x100;
 C(!gh_enemy_solids_abort_prefix(&enemySolids)&&solids.unit_count==1&&!solids.global_00460d18&&solids.native_units==foreignunit&&foreignunit->object==&foreignview);C(!gh_collision_solid_release_unit_001347e8(&solids,&foreignview,&frontier)&&gh_collision_solid_units_empty(&solids));
 gh_scene_ray_triangle_state_release(&actors);
 uint32_t parts=pools.blocks[0].used_count;C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&serial==0&&pools.blocks[0].used_count==parts);
 gh_enemy_request changed=request;changed.entry_number++;
 C(gh_enemy_entry_002905d0(&entry,&b,&changed,0,0,&original)==GH_ACTOR_MODEL_BUSY&&serial==0);
 init->enemy_actors[0]=&foreign;C(gh_enemy_entry_abort_prefix(&entry)==GH_ACTOR_MODEL_BUSY&&entry.initialize.model.model.ready&&pools.blocks[0].used_count==parts);init->enemy_actors[0]=&entry.object;
 C(!gh_enemy_entry_abort_prefix(&entry)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&vector->count==0&&init->enemy_actors[9]==&foreign&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemy_top&&init->enemy_next[9]==255);
 C(!gh_game_cockpit_destroy(c));gh_id_runtime_destroy(runtime);free(ids);free(core);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!fesetround(FE_TONEAREST));
 C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
 free(em);
 free(room);
 verify_r200_alias_behavior(d, elf, (size_t)en);
 free(elf);
 gh_disc_close(d);
 puts(
     "PASS actualEntryEm202 realresource/serialwrap/registry/manager/model31/scopedforeign-preservingabort actualEMSappearance3/realMTB3+SEQ/IK+sample/realR100rays/IK31/finishmodel/actualrawbehavior0-1-0-1-1-0/8speedlevels/roomstrict/frontier1FE218");
 return 0;
}
