#include "game_player_frame.h"
#include "game_hitarea_frame.h"
#include "enemy_se_banks.h"
#include "game_enemy_ems.h"
#include "game_enemy_retire.h"
#include "game_enemy_other_move.h"
#include "game_effect_release.h"
#include "game_room_death_dispatch.h"
#include "game_enemy_route_graph.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_actor_sequence.h"
#include "game_actor_attached_sound.h"
#include <time.h>
#include <math.h>
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static uint32_t word(const uint8_t *p)
{
 uint32_t result;memcpy(&result,p,4);return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);}

/* Device-free recording transport; original ISO banks and actual EMS owners. */
static struct { unsigned plays, stops; size_t nonzero; int live; } voice_record;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 C(out==(gh_audio_output *)&voice_record&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
 C(left>=0&&right>=0&&!voice_record.plays);
 for(size_t i=0;i<pcm->frames;i++)voice_record.nonzero+=pcm->samples[i]!=0;
 C(voice_record.nonzero);voice_record.plays++;voice_record.live=1;*handle=1;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out,uint32_t handle,int *active,uint64_t *played)
{C(out==(gh_audio_output *)&voice_record&&handle==1);*active=voice_record.live;*played=1;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out,uint32_t handle)
{C(out==(gh_audio_output *)&voice_record&&handle==1);voice_record.stops++;voice_record.live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *out,uint32_t handle,float left,float right)
{(void)out;(void)handle;(void)left;(void)right;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *out,uint32_t handle,uint16_t target,uint16_t submitted)
{(void)out;(void)handle;(void)target;(void)submitted;return GH_VOICE_UNSUPPORTED;}
static gh_voice_status recovery_probe(void *ctx,const float position[4],int update,
 gh_se_attached_environment *env,uint32_t *frontier)
{
 (void)ctx;(void)position;(void)update;*frontier=0;
 *env=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,.scene_tables=ctx,
  .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000}};
 return GH_VOICE_OK;
}

typedef struct {gh_se_voice_engine *voices;gh_game_scene_tables *tables;gh_enemy_actor *enemy;unsigned calls;uint32_t handle;int turn,local_program;gh_actor_attached_sound *attached;gh_enemy_se_banks *banks;int32_t bank;} proof_bridge;
static gh_actor_motion_status proof_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 proof_bridge *b=context;gh_sequence_sound_proof proof;
 const gh_actor_motion *motion=request->sequence_owner;
 fprintf(stderr,"PROOF_CALL canonical%d bound%u complete%u valid%u stage%u pending%u actor%d reg%d bytes%zu size%zu extent%zu index%zu reqindex%zu program%d\n",motion==request->model->motion_owner,motion?motion->bound:0,motion?motion->complete:0,motion?motion->sequence_valid:0,motion?motion->sequence_stage:0,motion?motion->sequence_pending:0,request->actor==&request->model->root,gh_enemy_entry_model_is_registered(request->model),motion?motion->b.resource_bytes:0,b->enemy->entry.resource.size,b->enemy->entry.resource.file_extent,(size_t)(motion?motion->sequence_index:0),request->sequence_record_index,request->program);
 C(gh_actor_motion_sequence_sound_proof(request,&proof));
 if(b->local_program){
  C(proof.source_bank==1&&proof.source_program==b->local_program&&!proof.variations&&!proof.source_flags);
  if(!b->calls){
   uint32_t rejected=0;
   C(gh_se_voice_request_attached_sequence_resolved(b->voices,b,request,request->model,-1,
       (int16_t)(b->bank+1),request->program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,request,b->banks)==GH_VOICE_UNSUPPORTED&&
       !rejected&&gh_se_voice_frontier(b->voices)==0x2cb418);
   C(gh_se_voice_request_attached_sequence(b->voices,b,request,request->model,-1,
       (int16_t)b->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,request)==GH_VOICE_UNSUPPORTED&&!rejected);
   C(!gh_se_voice_abort_attached_owner(b->voices,b));
   gh_motion_sound_request copy=*request;
   C(gh_se_voice_request_attached_sequence_resolved(b->voices,b,&copy,request->model,-1,
       (int16_t)b->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,&copy,b->banks)==GH_VOICE_UNSUPPORTED&&!rejected);
   C(!gh_se_voice_abort_attached_owner(b->voices,b));
  }
  if(!b->calls&&(b->local_program==5||b->local_program==18)){
   gh_audio_registry *registry=b->attached->b.scene->registry;
   gh_sound_span programs,sys,samples,afd,adpcm,tail;
   C(!gh_audio_bank_views(registry,(int16_t)b->bank,&programs,&sys,&samples,&afd));
   uint8_t *row=(uint8_t *)programs.data+word(programs.data+4)+(size_t)request->program*48;
   uint8_t row_saved[48];memcpy(row_saved,row,48);
   C(!gh_audio_sample_at(registry,(int16_t)b->bank,b->local_program==18?13:4,&adpcm,&tail));
   uint8_t *sample=(uint8_t *)adpcm.data;uint8_t sample_saved[16];memcpy(sample_saved,sample,16);
   for(unsigned bad=0;bad<3;bad++){
    uint32_t rejected=0;
    if(bad==0)row[0x10]=126;
    if(bad==1){sample[10]=0x34;sample[11]=0x12;}
    if(bad==2)b->enemy->entry.b.init->enemy_actors[b->enemy->entry.slot]=NULL;
    C(gh_se_voice_request_attached_sequence_resolved(b->voices,b,request,request->model,-1,
       (int16_t)b->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,request,b->banks)!=GH_VOICE_OK&&
       !rejected&&!voice_record.plays);
    C(!gh_se_voice_abort_attached_owner(b->voices,b));
    memcpy(row,row_saved,48);memcpy(sample,sample_saved,16);
    b->enemy->entry.b.init->enemy_actors[b->enemy->entry.slot]=&b->enemy->entry.object;
   }
  }
  if(!b->calls&&b->local_program==18){
   uint8_t *raw=b->enemy->entry.object.view.bytes;
   const uint32_t state=word(raw+0x2f4),weapon=word(raw+0x6ec);
   const uint8_t mode=raw[0x17c3];
   for(unsigned bad=0;bad<4;bad++){
    if(bad==0)raw[0x2f6]=2;
    if(bad==1)raw[0x2f7]=1;
    if(bad==2)put(raw+0x6ec,1);
    if(bad==3)raw[0x17c3]=1;
    uint32_t rejected=0;gh_game_mt before=b->enemy->entry.b.init->random;
    C(gh_se_voice_request_attached_sequence_resolved(b->voices,b,request,request->model,-1,
        (int16_t)b->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,request,b->banks)!=GH_VOICE_OK&&
        !rejected&&!voice_record.plays&&!memcmp(&before,&b->enemy->entry.b.init->random,sizeof(before)));
    C(!gh_se_voice_abort_attached_owner(b->voices,b));
    put(raw+0x2f4,state);put(raw+0x6ec,weapon);raw[0x17c3]=mode;
   }
  }
  ++b->calls;if(b->calls==1){*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
  if(b->local_program==18){uint8_t descriptor[48];C(!gh_audio_get_program(b->attached->b.scene->registry,(int16_t)b->bank,18,0,descriptor));
   fprintf(stderr,"CHARGE_DESCRIPTOR state%08X weapon%08X mode%u seq%zu row%u:",word(b->enemy->entry.object.view.bytes+0x2f4),word(b->enemy->entry.object.view.bytes+0x6ec),b->enemy->entry.object.view.bytes[0x17c3],proof.sequence_offset,word(proof.resource+0x960));
   for(unsigned i=0;i<12;i++)fprintf(stderr," %08X",word(descriptor+4*i));fputc('\n',stderr);}
  gh_actor_motion_status status=gh_actor_attached_sound_motion(b->attached,request,&b->handle,pc);
  fprintf(stderr,"LOCAL source%d actualbank%d request%d status%d pc%08X handle%u\n",b->local_program,b->bank,request->program,status,*pc,b->handle);
  C(!status&&b->handle);*handle=b->handle;return GH_ACTOR_MOTION_OK;
 }
 C(proof.source_bank==0&&proof.source_program==(b->turn?0x8d:0xae)&&!proof.variations&&proof.program==(b->turn?0x8d:0xae));

 if(!b->calls&&b->turn){
  gh_enemy_entry *entry=&b->enemy->entry;uint8_t *raw=entry->object.view.bytes;
  uint32_t state=word(raw+0x2f4);gh_game_title_player *published=entry->b.init->enemy_actors[entry->slot];
  for(unsigned bad=0;bad<3;bad++){
   if(bad==0)raw[0x2f6]=0;
   if(bad==1)raw[0x2f7]=2;
   if(bad==2)entry->b.init->enemy_actors[entry->slot]=NULL;
   uint32_t rejected=0;
   /* Mutable state alone still cannot authorize this cue. A copied request
    * lacks the new canonical SEQ permission; the lost-publication case also
    * exercises a genuinely stale canonical request. */
   gh_motion_sound_request copied=*request;
   const gh_motion_sound_request *origin=bad<2?&copied:request;
   C(gh_se_voice_request_attached_sequence(b->voices,b,request,request->model,-1,0,0x8d,0,0,
       recovery_probe,b->tables,NULL,NULL,&rejected,origin)==GH_VOICE_UNSUPPORTED&&!rejected&&!voice_record.plays);
   C(!gh_se_voice_abort_attached_owner(b->voices,b)&&!request->model->sound_borrowers);
   put(raw+0x2f4,state);entry->b.init->enemy_actors[entry->slot]=published;
  }
 }
 if(!b->calls&&!b->turn){
  gh_actor_model *model=request->model;gh_actor_motion *current=&b->enemy->motion.motion;
  gh_motion_sound_request copy=*request;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  copy.sequence_owner=NULL;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  gh_actor_motion clone=*current;clone.pending_sound.sequence_owner=&clone;
  C(!gh_actor_motion_sequence_sound_proof(&clone.pending_sound,&proof));
  gh_enemy_entry *entry=&b->enemy->entry;int slot=entry->slot;
  gh_game_title_player *published=entry->b.init->enemy_actors[slot];entry->b.init->enemy_actors[slot]=NULL;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));entry->b.init->enemy_actors[slot]=published;
  size_t extent=entry->resource.file_extent;entry->resource.file_extent=current->sequence_offset+16;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));entry->resource.file_extent=extent;
  size_t bytes=current->b.resource_bytes;current->b.resource_bytes=extent+1;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->b.resource_bytes=bytes;
  const uint8_t *owned_resource=entry->resource.bytes,*model_resource=entry->initialize.model.resource;
  entry->resource.bytes=NULL;entry->initialize.model.resource=NULL;current->b.resource=NULL;
  C(gh_enemy_entry_model_is_registered(model)&&!gh_actor_motion_sequence_sound_proof(request,&proof));
  entry->resource.bytes=owned_resource;entry->initialize.model.resource=model_resource;current->b.resource=owned_resource;
  size_t allocated=entry->resource.size;entry->resource.size=allocated+64;
  C(gh_actor_motion_sequence_sound_proof(request,&proof));entry->resource.size=allocated;
  current->pending_sound.sequence_record[0]^=1;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->pending_sound.sequence_record[0]^=1;
  current->pending_sound.sequence_record_index++;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->pending_sound.sequence_record_index--;
  current->sequence_pending=3;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->sequence_pending=4;
  C(gh_actor_motion_sequence_sound_proof(request,&proof));
  uint32_t legacy=0;unsigned legacy_owner=0;
  /* Independent direct finite CORE requests need the real registered owner,
   * not a claimed SEQ; copied or stale SEQ claims above remain rejected. */
  C(!gh_se_voice_request_attached(b->voices,&legacy_owner,&legacy_owner,model,-1,0,0xae,0,0,recovery_probe,b->tables,NULL,NULL,&legacy)&&legacy&&!voice_record.plays);
  C(!gh_se_voice_abort_attached_owner(b->voices,&legacy_owner));
  clock_t begin=clock();volatile unsigned passed=0;
  for(unsigned i=0;i<100000;i++)passed+=(unsigned)gh_actor_motion_sequence_sound_proof(request,&proof);
  clock_t elapsed=clock()-begin;C(passed==100000);
  printf("PERF_SEQ_PROOF iterations100000 clock_ticks%lld seconds%.6f\n",(long long)elapsed,(double)elapsed/CLOCKS_PER_SEC);
 }
 b->calls++;
 if(b->calls==1){*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_voice_status status=gh_se_voice_request_attached_sequence(b->voices,b,request,request->model,-1,request->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&b->handle,request);
 C(!status&&b->handle);
 if(b->turn){
  uint32_t duplicate=0;unsigned key=0;
  C(!gh_se_voice_request_attached_sequence(b->voices,b,&key,request->model,-1,0,0x8d,0,0,
      recovery_probe,b->tables,NULL,NULL,&duplicate,request)&&!duplicate&&!voice_record.plays);
 }
 *handle=b->handle;return GH_ACTOR_MOTION_OK;
}
static int verify_case(const char *iso,int turn){const int charge=turn==5;const int local_program=charge?18:turn>=2?(turn==2?5:6):0;const int selected_program=local_program?(turn==4?7:local_program):0;gh_disc*disc;C(!gh_disc_open(iso,&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,charge?"st1/r100.dat":turn?"st1/r101.dat":"st1/r102.dat",&roomBytes),*emData=load(disc,"em/em02.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(init,&frontier));gh_boot_work work={0};work.room=charge?0x100:turn?0x101:0x102;work.phase569=2;uint32_t seDisabled=0x20000000;memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);uint8_t saveBytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={saveBytes,sizeof(saveBytes)};C(!gh_core_save_system_init(save));uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_cockpit*cockpit;C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&roomBundle));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};gh_game_objects *global,*objects;C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x202,emData,emBytes));
 gh_game_prepare prepare={0};uint8_t gameState=0;C(!gh_game_prepare_002a5d40(&prepare,save,work.room,&gameState));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,work.room,0,&room));gh_em_scene_placements em={0};int loaded;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 uint8_t scenario=0,serial=255;gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elfBytes;

 C(!fesetround(FE_TOWARDZERO));
 unsigned physical=0;while(physical<room.active[8]&&room.active[12+physical*24+0x13]!=(charge?0:turn?9:16))physical++;C(physical<room.active[8]);
 uint8_t *row=room.active+12+physical*24;put(row+8,word(row+8)&0x7fffffffu);
 fprintf(stderr,"R102_ROW physical%u kind%u dep%u appearance%u dead%u\n",physical,row[0x12]+0x200,row[0x11]+0x200,row[0x10],row[0x14]);
 gh_enemy_request request;int spawn;int16_t savedHP;
 C(!gh_enemy_request_from_room_00294ca0(&room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier));
 C(spawn&&request.object_kind==0x202&&request.dependency_kind==(charge?0x20a:0x200)&&request.entry_number==(charge?0:turn?9:16)&&request.appearance==(charge?3:turn?4:0));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *actor=NULL;C(enemy);
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor);
 fprintf(stderr,"R102_HOLD_ENTRY status%d frontier%08X stage%u\n",entered,enemy->frontier,enemy->stage);
 C(!entered&&actor&&enemy->stage==13);
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=actor->view.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&word(raw+0x564)==(charge?0x20a:turn?0x227:0x200));

 put(raw+0x2f4,charge?0x00031a00:local_program?0x00011600:turn?0x01010800:0x00014d00);memcpy(actor->view.alias_f0,(float[4]){0,0,1,1},16);
 gh_game_scene_tables audio_tables={0};C(!gh_scene_actors_reset_0012e800(&audio_tables));
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));memset(&voice_record,0,sizeof(voice_record));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_sound_control control={0};gh_sound_scene scene={0};gh_enemy_se_banks *banks=NULL;
 gh_actor_attached_sound attached={0};gh_dvd_jobs dvd;int32_t actual_bank=0,setup_banks[3]={0};
 if(local_program){
  put((uint8_t *)&work+0x5e4,0);
  C(!gh_sound_control_from_startup(&control,disc,registry)&&!gh_sound_scene_from_startup(&scene,&control,registry));
  gh_dvd_jobs_init(&dvd,disc);
  gh_enemy_se_bindings bb={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
      .default_heap=heap,.room_heap=heap,.voices=voices};
  C(!gh_enemy_se_banks_from_startup(&bb,&banks));
  for(unsigned resource=0;resource<(charge?0u:3u);resource++){
   C(!gh_enemy_se_request_002cb278(banks,&work,0x200+(int32_t)resource,&setup_banks[resource])&&setup_banks[resource]>0);
   int ready=0;
   for(unsigned n=0;n<32&&!ready;n++){C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));C(!gh_enemy_se_ready_002cb778(banks,setup_banks[resource],&ready));}C(ready);
  }
  int ready=0;
  C(!gh_enemy_se_request_002cb278(banks,&work,charge?0x20a:0x227,&actual_bank)&&actual_bank>0&&actual_bank==(charge?1:9));
  ready=0;for(unsigned n=0;n<32&&!ready;n++){C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));C(!gh_enemy_se_ready_002cb778(banks,actual_bank,&ready));}C(ready);
  gh_actor_attached_sound_bindings ab={.voices=voices,.control=&control,.scene=&scene,.work=&work,.random=&init->random};
  C(!gh_actor_attached_sound_bind(&attached,&ab)&&!gh_actor_attached_sound_bind_scene_tables(&attached,&audio_tables));
  gh_game_mt_seed_0030f2b0(&init->random,turn==4?1:2);
 }
 proof_bridge bridge={.voices=voices,.tables=&audio_tables,.enemy=enemy,.turn=turn,.local_program=local_program,.attached=&attached,.banks=banks,.bank=actual_bank};
 gh_actor_motion *motion=&enemy->motion.motion;gh_actor_motion_bindings mb=motion->b;mb.sound=proof_sound;mb.sound_context=&bridge;
 gh_actor_motion_call bind={0};const uint8_t *resource=enemy->entry.resource.bytes;
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,word(resource+(charge?0x95c:local_program?0x138:turn?0xdc:0x518)),word(resource+(charge?0x960:local_program?0x13c:turn?0xe0:0x51c)),0,local_program?10:turn?5:0,0,1));
 gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(&bind);fprintf(stderr,"PROOF_BIND status%u frontier%08X\n",bound,bind.frontier);C(!bound&&bind.complete);
 put(raw+0x430,0x42880000); /* Original frame68 source fixture. */
 if(turn){
  const uint8_t *seq=resource+motion->sequence_offset;size_t table=motion->sequence_offset+(seq[12]|(unsigned)seq[13]<<8);
  unsigned count=seq[14]|(unsigned)seq[15]<<8,found=0;
  for(unsigned i=0;i<count;i++){const uint8_t *record=resource+table+i*12;
   if((record[2]|(unsigned)record[3]<<8)==(unsigned)(local_program?local_program:0x8d)){float time=(float)(record[0]|(unsigned)record[1]<<8);
    memcpy(raw+0x430,&time,4);found++;printf("%s authored SEQ program%02X frame%.0f row%X\n",charge?"R100":"R101",local_program?local_program:0x8d,time,charge?0x95c:local_program?0x138:0xdc);break;}}
  C(found);
 }
 gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&bridge.calls==1&&frontier==0x2cbf78);
 status=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier);
 C(bridge.calls==2&&bridge.handle);
 gh_sequence_sound_proof proof;C(!gh_actor_motion_sequence_sound_proof(&motion->pending_sound,&proof));
 put(raw+0x2f4,0x00010500); /* queued source survives later action selection */
 C(!gh_se_voice_update(voices));gh_se_voice_info info;C(!gh_se_voice_query(voices,bridge.handle,&info)&&info.native_voice&&!info.pending&&info.sample_slot==(charge?13u:local_program?(unsigned)(selected_program-1):turn?92u:103u)&&voice_record.plays==1&&voice_record.nonzero);
 if(local_program){
  C(info.bank==actual_bank&&info.program==selected_program&&info.rate==(charge?16000u:11025u)&&info.adsr2==0x5fcb);
  printf("PASS registered local source%d actualbank%d selected%d slot%u nonzero%zu\n",local_program,actual_bank,info.program,info.sample_slot,voice_record.nonzero);
  C(!gh_actor_attached_sound_abort(&attached));
  C(!gh_enemy_se_release_002cf310(banks,actual_bank));
  for(unsigned i=0;i<(charge?0u:3u);i++)C(!gh_enemy_se_release_002cf310(banks,setup_banks[i]));
  C(!gh_enemy_se_banks_destroy(banks));
 }
 C(!gh_se_voice_abort_attached_owner(voices,&bridge)&&!model->sound_borrowers);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));C(!fesetround(FE_TONEAREST));C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);puts(charge?"PASS registered EM0A charge SEQ, actual bank1 and nonzero original PCM":local_program?"PASS registered logical-bank SEQ, actual bank9 and nonzero original PCM":turn?"PASS registered R101 stamp9 authored CORE8D: producer rejection, duplicate suppression, retry, and nonzero PCM after later state":"PASS original registered R102 EM00 row518 frame68 source proof and queued CORE AE PCM after later state");return 0;}

int main(int argc,char **argv){C(argc==2);C(!verify_case(argv[1],0));C(!verify_case(argv[1],1));C(!verify_case(argv[1],2));C(!verify_case(argv[1],3));C(!verify_case(argv[1],4));C(!verify_case(argv[1],5));return 0;}
