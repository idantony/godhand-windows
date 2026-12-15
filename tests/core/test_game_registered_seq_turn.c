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

/* Faults replace only copies returned to this test's voice object. The owned
 * registry and original disc bytes are never edited. */
static unsigned data_fault,decode_calls,seen_core;
static int wanted_program;static unsigned wanted_slot;
gh_audio_status __wrap_gh_audio_get_program(const gh_audio_registry *r,int16_t bank,
 int32_t index,int event_table,uint8_t descriptor[48])
{
 gh_audio_status status=gh_audio_get_program(r,bank,index,event_table,descriptor);
 if(!status&&data_fault==1&&!bank&&index==wanted_program)descriptor[0x10]^=1;
 return status;
}
gh_audio_status __wrap_gh_audio_sample_at(const gh_audio_registry *r,int16_t bank,
 uint32_t slot,gh_sound_span *descriptor,gh_sound_span *tail)
{
 gh_audio_status status=gh_audio_sample_at(r,bank,slot,descriptor,tail);
 static uint8_t bad_descriptor[16],bad_adpcm[16];
 if(!status&&!bank&&slot==wanted_slot&&data_fault==2){
  C(descriptor->size>=16);memcpy(bad_descriptor,descriptor->data,16);
  bad_descriptor[0]^=16;*descriptor=(gh_sound_span){bad_descriptor,16};
 }
 if(!status&&!bank&&slot==wanted_slot&&data_fault==3){
  C(tail->size>=16);memcpy(bad_adpcm,tail->data,16);bad_adpcm[0]=0xf0;
  *tail=(gh_sound_span){bad_adpcm,16};
 }
 return status;
}
gh_voice_status __wrap_gh_audio_decode_ps_adpcm(const void *data,size_t bytes,gh_adpcm_pcm *pcm)
{++decode_calls;return gh_audio_decode_ps_adpcm(data,bytes,pcm);}
gh_voice_status __wrap_gh_audio_decode_ps_adpcm_loop(const void *data,size_t bytes,gh_adpcm_pcm *pcm)
{++decode_calls;return gh_audio_decode_ps_adpcm_loop(data,bytes,pcm);}

/* Device-free recording transport; original ISO banks and actual EMS owners. */
static struct { unsigned plays, stops; size_t nonzero; int live; } voice_record;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 C(out==(gh_audio_output *)&voice_record&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
 C(left>=0&&right>=0);
 for(size_t i=0;i<pcm->frames;i++)voice_record.nonzero+=pcm->samples[i]!=0;
 const uint64_t consumed_hash=hash((const uint8_t *)pcm->samples,pcm->frames*sizeof(*pcm->samples));
 /* The fixture starts with a fresh voice engine. Its own pitch draw, not
  * a later live run's draw, determines the resampled frame count. */
 if(wanted_program==0x70)C(pcm->frames==15583&&consumed_hash==UINT64_C(0x2af2e04aa607b926));
 C(!seen_core);++seen_core;
 printf("SEQ_PCM_CAPTURE frames%zu hash%016llX\n",pcm->frames,(unsigned long long)consumed_hash);
 C(voice_record.nonzero);voice_record.plays++;voice_record.live=1;*handle=voice_record.plays;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out,uint32_t handle,int *active,uint64_t *played)
{C(out==(gh_audio_output *)&voice_record&&handle>=1);*active=voice_record.live;*played=1;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out,uint32_t handle)
{C(out==(gh_audio_output *)&voice_record&&handle>=1);voice_record.stops++;voice_record.live=0;return GH_VOICE_OK;}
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

typedef struct {gh_se_voice_engine *voices;gh_game_scene_tables *tables;gh_enemy_actor *enemy;unsigned calls;uint32_t handle;} proof_bridge;
static gh_actor_motion_status proof_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 proof_bridge *b=context;gh_sequence_sound_proof proof;
 const gh_actor_motion *motion=request->sequence_owner;
 fprintf(stderr,"PROOF_CALL canonical%d bound%u complete%u valid%u stage%u pending%u actor%d reg%d bytes%zu size%zu extent%zu index%zu reqindex%zu program%d\n",motion==request->model->motion_owner,motion?motion->bound:0,motion?motion->complete:0,motion?motion->sequence_valid:0,motion?motion->sequence_stage:0,motion?motion->sequence_pending:0,request->actor==&request->model->root,gh_enemy_entry_model_is_registered(request->model),motion?motion->b.resource_bytes:0,b->enemy->entry.resource.size,b->enemy->entry.resource.file_extent,(size_t)(motion?motion->sequence_index:0),request->sequence_record_index,request->program);
 C(gh_actor_motion_sequence_sound_proof(request,&proof));
 C(!proof.source_bank&&proof.source_program==wanted_program&&!proof.variations&&proof.program==wanted_program);

 if(wanted_program==0x70&&!b->calls){
  C(motion&&motion==request->model->motion_owner&&proof.record_index==0&&
    proof.sequence_offset==word(proof.resource+0x1bc)&&motion->motion.offset==word(proof.resource+0x1b8));
  gh_motion_sound_request copy=*request;
  C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  copy.sequence_record[0]^=1;
  unsigned owner=0;uint32_t handle=0;
  C(gh_se_voice_request_attached_sequence(b->voices,&owner,&owner,request->model,-1,0,0x70,
    0,0,recovery_probe,b->tables,NULL,NULL,&handle,&copy)==GH_VOICE_UNSUPPORTED&&!handle&&
    !request->model->sound_borrowers&&!voice_record.plays);
 }else if(!b->calls){
  gh_actor_model *model=request->model;gh_actor_motion *current=&b->enemy->motion.motion;
  gh_motion_sound_request copy=*request;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  unsigned copied_owner=0;uint32_t copied=0;
  const unsigned borrowers=model->sound_borrowers;
  C(gh_se_voice_request_attached_sequence(b->voices,&copied_owner,&copied_owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&copied,&copy)==GH_VOICE_UNSUPPORTED&&!copied&&model->sound_borrowers==borrowers);
  copy.sequence_owner=NULL;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  C(gh_se_voice_request_attached_sequence(b->voices,&copied_owner,&copied_owner,request->model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&copied,&copy)==GH_VOICE_UNSUPPORTED&&!copied);
  C(!gh_se_voice_abort_attached_owner(b->voices,&copied_owner));
  gh_actor_motion clone=*current;clone.pending_sound.sequence_owner=&clone;
  C(!gh_actor_motion_sequence_sound_proof(&clone.pending_sound,&proof));
  gh_enemy_entry *entry=&b->enemy->entry;int slot=entry->slot;
  gh_game_title_player *published=entry->b.init->enemy_actors[slot];entry->b.init->enemy_actors[slot]=NULL;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));
  unsigned rejected_owner=0;uint32_t rejected=0;
  C(gh_se_voice_request_attached_sequence(b->voices,&rejected_owner,&rejected_owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected,request)==GH_VOICE_UNSUPPORTED&&!rejected);
  C(!gh_se_voice_abort_attached_owner(b->voices,&rejected_owner));
  entry->b.init->enemy_actors[slot]=published;
  size_t extent=entry->resource.file_extent;entry->resource.file_extent=current->sequence_offset+16;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));entry->resource.file_extent=extent;
  size_t bytes=current->b.resource_bytes;current->b.resource_bytes=extent+1;
  C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->b.resource_bytes=bytes;
  size_t allocated=entry->resource.size;entry->resource.size=allocated+64;
  C(gh_actor_motion_sequence_sound_proof(request,&proof));entry->resource.size=allocated;
  current->pending_sound.sequence_record[0]^=1;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->pending_sound.sequence_record[0]^=1;
  current->pending_sound.sequence_record_index++;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->pending_sound.sequence_record_index--;
  current->sequence_pending=3;C(!gh_actor_motion_sequence_sound_proof(request,&proof));current->sequence_pending=4;
  C(gh_actor_motion_sequence_sound_proof(request,&proof));
  if(word(model->root.bytes+0x564)==0x215){
   unsigned owner=0;uint32_t handle=0;
   const gh_voice_status status=gh_se_voice_request_attached_sequence(b->voices,&owner,&owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&handle,request);
   fprintf(stderr,"REGISTERED_EM04_CORE8D status%u handle%u frontier%08X\n",status,handle,gh_se_voice_frontier(b->voices));
   C(!status&&handle&&!voice_record.plays);
   C(!gh_se_voice_abort_attached_owner(b->voices,&owner)&&model->sound_borrowers==borrowers);
  }
  for(data_fault=1;data_fault<=3;++data_fault){
   unsigned fault_owner=0;uint32_t rejected_handle=0;const unsigned before_decode=decode_calls;
   gh_voice_status rejected=gh_se_voice_request_attached_sequence(b->voices,&fault_owner,&fault_owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&rejected_handle,request);
   C(rejected==GH_VOICE_UNSUPPORTED&&!rejected_handle&&!voice_record.plays);
   fprintf(stderr,"CORE_FAULT %u frontier%08X decode_delta%u\n",data_fault,gh_se_voice_frontier(b->voices),decode_calls-before_decode);
   C(gh_se_voice_frontier(b->voices)==(data_fault==1?0x2cbf78u:0x35fcu));
   C(decode_calls==before_decode+(data_fault==3));
   printf("TURN_DATA_REJECT fault%u status%u frontier%08X decode_delta%u transport_plays%u\n",data_fault,rejected,gh_se_voice_frontier(b->voices),decode_calls-before_decode,voice_record.plays);
   C(!gh_se_voice_abort_attached_owner(b->voices,&fault_owner));
  }
  data_fault=0;
  uint32_t legacy=0;unsigned legacy_owner=0;
  /* Genuine direct requests use the registered finite CORE descriptor.
   * Invalid claimed SEQ requests above cannot inherit that capability. */
  gh_voice_status direct_status=gh_se_voice_request_attached(b->voices,&legacy_owner,&legacy_owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&legacy);
  C(!direct_status&&legacy&&!voice_record.plays);
  C(!gh_se_voice_abort_attached_owner(b->voices,&legacy_owner));
  gh_motion_sound_request direct={.model=model,.actor=&model->root,.program=(int16_t)wanted_program};
  direct_status=gh_se_voice_request_attached_sequence(b->voices,&legacy_owner,&legacy_owner,model,-1,0,wanted_program,0,0,recovery_probe,b->tables,NULL,NULL,&legacy,&direct);
  C(!direct_status&&legacy&&!voice_record.plays);
  C(!gh_se_voice_abort_attached_owner(b->voices,&legacy_owner));
  C(model->sound_borrowers==borrowers&&!voice_record.plays);
  clock_t begin=clock();volatile unsigned passed=0;
  for(unsigned i=0;i<100000;i++)passed+=(unsigned)gh_actor_motion_sequence_sound_proof(request,&proof);
  clock_t elapsed=clock()-begin;C(passed==100000);
  printf("PERF_SEQ_PROOF iterations100000 clock_ticks%lld seconds%.6f\n",(long long)elapsed,(double)elapsed/CLOCKS_PER_SEC);
 }
 b->calls++;
 if(b->calls==1){*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_voice_status status=gh_se_voice_request_attached_sequence(b->voices,b,request,request->model,-1,request->bank,request->program,0,0,recovery_probe,b->tables,NULL,NULL,&b->handle,request);
 C(!status&&b->handle);*handle=b->handle;return GH_ACTOR_MOTION_OK;
}
/* Third case uses the real R103 EM04 factory row, original1B40/1B44 motion/SEQ
 * and fixed CORE8D record. Transport remains device-free. */
static int verify_case(const char *iso,int test_case){
 const int linked=test_case==3,turn=linked?0:test_case,boss=turn==2;
 const unsigned resource_kind=boss?0x204:0x202;
 const unsigned stamp=linked?28:boss?1:turn?9:0;
 const unsigned motion_row=linked?0x1b8:boss?0x1b40:turn?0xdc:0xb94;
 wanted_program=linked?0x70:turn?0x8d:0x8e;
 wanted_slot=linked?74:turn?92:93;
 gh_disc*disc;C(!gh_disc_open(iso,&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,boss?"st1/r103.dat":turn?"st1/r101.dat":"st1/r100.dat",&roomBytes),*emData=load(disc,boss?"em/em04.dat":"em/em02.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(init,&frontier));gh_boot_work work={0};work.room=boss?0x103:turn?0x101:0x100;work.phase569=2;uint32_t seDisabled=0x20000000;memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);uint8_t saveBytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={saveBytes,sizeof(saveBytes)};C(!gh_core_save_system_init(save));uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_cockpit*cockpit;C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&roomBundle));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};gh_game_objects *global,*objects;C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,resource_kind,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,resource_kind,emData,emBytes));
 gh_game_prepare prepare={0};uint8_t gameState=0;C(!gh_game_prepare_002a5d40(&prepare,save,work.room,&gameState));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,work.room,0,&room));gh_em_scene_placements em={0};int loaded;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 uint8_t scenario=0,serial=255;gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 gh_game_effects *effects=NULL;uint8_t *effect_core=NULL,*esp=NULL,*emit=NULL;size_t effect_bytes=0;
 if(boss){effect_core=load(disc,"etc/core.dat",&effect_bytes);effects=calloc(1,sizeof(*effects));esp=calloc(1,0x100180);emit=calloc(1,0x26060);
  C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,effect_core,effect_bytes,&roomBundle));b.entry.effects=effects;}
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elfBytes;

 C(!fesetround(FE_TOWARDZERO));
 unsigned physical=0;while(physical<room.active[8]&&room.active[12+physical*24+0x13]!=stamp)physical++;C(physical<room.active[8]);
 uint8_t *row=room.active+12+physical*24;put(row+8,word(row+8)&0x7fffffffu);
 fprintf(stderr,"FACTORY_ROW physical%u kind%u dep%u appearance%u dead%u\n",physical,row[0x12]+0x200,row[0x11]+0x200,row[0x10],row[0x14]);
 gh_enemy_request request;int spawn;int16_t savedHP;
 C(!gh_enemy_request_from_room_00294ca0(&room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier));
 C(spawn&&request.object_kind==resource_kind&&request.dependency_kind==(boss?0x215:(linked||turn)?0x200:0x20a)&&
   request.entry_number==stamp&&request.appearance==(linked?0:boss?15:turn?4:3));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *actor=NULL;C(enemy);
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor);
 fprintf(stderr,"FACTORY_TURN_ENTRY status%d frontier%08X stage%u\n",entered,enemy->frontier,enemy->stage);
 C(!entered&&actor&&enemy->stage==13);
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=actor->view.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&word(raw+0x564)==(linked?0x200:boss?0x215:turn?0x227:0x20a));

 put(raw+0x2f4,linked?0x00014200:boss?0x00011700:0x00016c00);memcpy(actor->view.alias_f0,(float[4]){0,0,1,1},16);
 gh_game_scene_tables audio_tables={0};C(!gh_scene_actors_reset_0012e800(&audio_tables));
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));memset(&voice_record,0,sizeof(voice_record));seen_core=0;
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 proof_bridge bridge={.voices=voices,.tables=&audio_tables,.enemy=enemy};
 gh_actor_motion *motion=&enemy->motion.motion;gh_actor_motion_bindings mb=motion->b;mb.sound=proof_sound;mb.sound_context=&bridge;
 gh_actor_motion_call bind={0};const uint8_t *resource=enemy->entry.resource.bytes;
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,word(resource+motion_row),
   word(resource+motion_row+4),0,linked?5:10,0,1));
 gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(&bind);fprintf(stderr,"PROOF_BIND status%u frontier%08X\n",bound,bind.frontier);C(!bound&&bind.complete);
 const gh_game_mt mt_before=init->random;
 const uint8_t *seq=resource+motion->sequence_offset;
 size_t table=motion->sequence_offset+(seq[12]|(unsigned)seq[13]<<8);
 unsigned count=seq[14]|(unsigned)seq[15]<<8,found=0;
 for(unsigned i=0;i<count;i++){const uint8_t *record=resource+table+i*12;
  if((record[2]|(unsigned)record[3]<<8)==(unsigned)wanted_program&&!record[8]){
   float time=(float)(record[0]|(unsigned)record[1]<<8);memcpy(raw+0x430,&time,4);
   printf("AUTHORED_TURN room%03X dep%X row%X seq%zX frame%.0f index%u\n",work.room,word(raw+0x564),motion_row,motion->sequence_offset,time,i);found++;break;}}
 C(found);
 gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&bridge.calls==1&&frontier==0x2cbf78);
 status=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier);
 C(bridge.calls==2&&bridge.handle);
 gh_sequence_sound_proof proof;C(!gh_actor_motion_sequence_sound_proof(&motion->pending_sound,&proof));
 put(raw+0x2f4,0x00010500); /* queued source survives later action selection */
 C(!gh_se_voice_update(voices));gh_se_voice_info info;C(!gh_se_voice_query(voices,bridge.handle,&info)&&info.native_voice&&!info.pending&&info.sample_slot==wanted_slot&&voice_record.plays>=1&&voice_record.nonzero);
 C(seen_core==1);
 if(linked)C(info.program==0x70&&info.rate==22050&&info.frames==15583);
 C(!memcmp(&mt_before,&init->random,sizeof(mt_before)));
 printf("TURN_GAMEPLAY_MT_UNCHANGED source_variations0\n");
 printf("TURN_PCM requested%d selected%d slot%u frames%zu rate%u plays%u nonzero%zu\n",wanted_program,info.program,info.sample_slot,(size_t)info.frames,info.rate,voice_record.plays,voice_record.nonzero);
 C(!gh_se_voice_abort_attached_owner(voices,&bridge)&&!model->sound_borrowers);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);free(effects);free(esp);free(emit);free(effect_core);
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));C(!fesetround(FE_TONEAREST));C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);puts("PASS registered authored CORE8D_8E: retry, descriptor/sample/decode guards, PCM after later action, unchanged MT and release");return 0;}
int main(int argc,char **argv){C(argc==2);C(!verify_case(argv[1],0));C(!verify_case(argv[1],1));C(!verify_case(argv[1],2));C(!verify_case(argv[1],3));return 0;}
