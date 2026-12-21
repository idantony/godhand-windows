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
#include "se_pitch.h"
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
static struct { unsigned plays, stops; size_t nonzero; uint64_t pcm_hash; int16_t *copy; size_t sample_count; int live; } voice_record;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 C(out==(gh_audio_output *)&voice_record&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
 C(left>=0&&right>=0&&!voice_record.plays);
 for(size_t i=0;i<pcm->frames;i++)voice_record.nonzero+=pcm->samples[i]!=0;
 voice_record.pcm_hash=hash((const uint8_t *)pcm->samples,pcm->frames*sizeof(*pcm->samples));
 voice_record.sample_count=pcm->frames;voice_record.copy=malloc(pcm->frames*sizeof(*pcm->samples));C(voice_record.copy);memcpy(voice_record.copy,pcm->samples,pcm->frames*sizeof(*pcm->samples));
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


typedef struct {gh_se_voice_engine *voices;gh_game_scene_tables tables;gh_game_mt *mt;unsigned draws,probes,callbacks;uint32_t surface;int16_t base;uint32_t handle;int blocked;} aa_bridge;
static gh_voice_status aa_random(void *context,uint32_t *word,uint32_t *pc)
{aa_bridge *b=context;b->draws++;*pc=0;return gh_game_mt_next_0030f348(b->mt,word)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}
static gh_voice_status aa_probe(void *context,const float position[4],int update,gh_se_attached_environment *env,uint32_t *pc)
{
 aa_bridge *b=context;b->probes++;
 if(b->blocked){b->blocked=0;*pc=0x375630;return GH_VOICE_UNSUPPORTED;}
 return recovery_probe(&b->tables,position,update,env,pc);
}
static gh_actor_motion_status aa_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 aa_bridge *b=context;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(request,&proof));
 C(proof.source_program==0xaa&&!proof.source_bank&&!proof.variations&&proof.surface==b->surface);
 C(gh_actor_sequence_core_footstep_base(&proof)==b->base&&request->program==b->base&&!request->bank);
 gh_sequence_sound_proof wrong=proof;wrong.program++;C(gh_actor_sequence_core_footstep_base(&wrong)==-1);
 wrong=proof;wrong.surface=b->surface==2?0:2;C(gh_actor_sequence_core_footstep_base(&wrong)==-1);
 b->callbacks++;
 gh_voice_status status=gh_se_voice_request_attached_sequence(b->voices,b,request,request->model,-1,request->bank,request->program,0,0,aa_probe,b,aa_random,b,&b->handle,request);
 *handle=b->handle;if(status){*pc=gh_se_voice_frontier(b->voices);return GH_ACTOR_MOTION_UNSUPPORTED;}
 return GH_ACTOR_MOTION_OK;
}
static void verify_aa(gh_disc *disc,const gh_enemy_actor_bindings *bindings,const gh_enemy_request *request,unsigned surface,unsigned seed)
{
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *actor=NULL;C(enemy);
 C(!gh_enemy_actor_enter_002905d0(enemy,bindings,request,0,0,&actor)&&actor&&enemy->stage==13);
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=actor->view.bytes;
 C(gh_enemy_entry_model_is_registered(model));put(raw+0x2f4,0x00014d00);put(raw+0x474,surface);
 memcpy(actor->view.alias_f0,(float[4]){0,0,1,1},16);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));memset(&voice_record,0,sizeof(voice_record));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 const int16_t base=surface==2?0xac:surface==4?0xb6:surface==6?0xb0:surface==3?0xb9:0xaa;
 aa_bridge bridge={.voices=voices,.mt=&bindings->entry.init->random,.surface=surface,.base=base,.blocked=1};
 C(!gh_scene_actors_reset_0012e800(&bridge.tables));
 gh_actor_motion *motion=&enemy->motion.motion;gh_actor_motion_bindings mb=motion->b;mb.sound=aa_sound;mb.sound_context=&bridge;
 gh_frame_random frame={.auxiliary_word=0x12345678,.policy=GH_FRAME_CHOP_REFERENCE},frame_before=frame;mb.sequence_random=&frame;
 gh_actor_motion_call bind={0};const uint8_t *resource=enemy->entry.resource.bytes;
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,word(resource+0x518),word(resource+0x51c),0,0,0,1));
 C(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 gh_game_mt_seed_0030f2b0(bridge.mt,seed);gh_game_mt seeded=*bridge.mt,expected=seeded;uint32_t draw;
 uint16_t sdk_before,sdk_after;C(!gh_se_voice_pitch_state(voices,&sdk_before));
 gh_se_pitch_reference pitch_expected={0};C(!gh_se_pitch_load_reference(&pitch_expected,disc));
 pitch_expected.random_state=sdk_before;int16_t chosen;C(!gh_se_pitch_choose_0037d760(&pitch_expected,base==0xb9?-30:-256,base==0xb9?30:256,&chosen));
 C(!gh_game_mt_next_0030f348(&expected,&draw));unsigned alternate=draw&1u;
 put(raw+0x430,0x42bc0000); /* Original row518 frame94 AA, unmodified resource. */
 uint32_t pc;gh_actor_motion_status result=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
 C(result==GH_ACTOR_MOTION_UNSUPPORTED&&bridge.callbacks==1&&!voice_record.plays);
 {
  C(pc==0x375630&&bridge.draws==1&&!bridge.handle&&!memcmp(&expected,bridge.mt,sizeof(expected)));
  C(!memcmp(&frame,&frame_before,sizeof(frame)));
  C(!gh_se_voice_pitch_state(voices,&sdk_after)&&sdk_after==sdk_before);
  put(raw+0x474,surface==2?0:2); /* Later surface cannot remap committed source. */
  result=gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  C(bridge.callbacks==2&&bridge.handle&&bridge.draws==1&&!memcmp(&expected,bridge.mt,sizeof(expected)));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,bridge.handle,&info)&&info.pending&&info.program==base+(int)alternate);
  unsigned slot=(base==0xaa?99:base==0xac?101:base==0xb0?105:base==0xb9?112:109)+alternate;
  C(info.sample_slot==slot&&info.rate==14000);
  if(surface==3){
   const uint64_t original=enemy->entry.resource.source.generation;
   enemy->entry.resource.source.generation++;
   C(gh_se_voice_update(voices)&&gh_se_voice_frontier(voices)==0x2ce588&&!voice_record.plays);
   enemy->entry.resource.source.generation=original;
  }
  put(raw+0x2f4,0x00016c00); /* Explicit later-state unit boundary, not a scene claim. */
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,bridge.handle,&info)&&!info.pending&&info.native_voice&&voice_record.plays==1&&voice_record.nonzero);
  uint64_t pcm=voice_record.pcm_hash;size_t frames=info.frames;
  int16_t *original_pcm=voice_record.copy;size_t original_count=voice_record.sample_count;
  C(!gh_se_voice_pitch_state(voices,&sdk_after)&&sdk_after==pitch_expected.random_state);
  printf("AA_RANDOM surface%u seed%u MTbefore%u MTafter%u SDKbefore%u SDKafter%u frame_same1\n",surface,seed,seeded.index,bridge.mt->index,sdk_before,sdk_after);
  printf("AA_SURFACE surface%u seed%u requested%X selected%X slot%u MTdraws%u frames%zu hash%016llX\n",surface,seed,base,info.program,slot,bridge.draws,frames,(unsigned long long)pcm);
  C(!memcmp(&frame,&frame_before,sizeof(frame))&&!memcmp(&expected,bridge.mt,sizeof(expected)));
  C(!gh_se_voice_abort_attached_owner(voices,&bridge)&&!model->sound_borrowers);
  if(surface==0||surface==2){
   /* Existing direct AA/AC support: same owner/sample/MT yields exact PCM. */
   /* Separate normal engine restores the same SDK initial state naturally;
    * reusing the first engine would correctly choose its next random pitch. */
   gh_se_voice_destroy(voices);C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));bridge.voices=voices;
   C(!gh_se_voice_pitch_state(voices,&sdk_after)&&sdk_after==sdk_before);
   memset(&voice_record,0,sizeof(voice_record));*bridge.mt=seeded;bridge.draws=0;bridge.handle=0;
   C(!gh_se_voice_request_attached(voices,&bridge,&bridge,model,-1,0,base,0,0,aa_probe,&bridge,aa_random,&bridge,&bridge.handle)&&bridge.handle);
   gh_voice_status updated=gh_se_voice_update(voices);C(!gh_se_voice_query(voices,bridge.handle,&info));
   fprintf(stderr,"AA_COMPARE surface%u seed%u status%u frontier%08X program%X slot%u frames%zu expected%zu hash%016llX expected%016llX draws%u MT_same%d pitch%u\n",surface,seed,updated,gh_se_voice_frontier(voices),info.program,info.sample_slot,(size_t)info.frames,frames,(unsigned long long)voice_record.pcm_hash,(unsigned long long)pcm,bridge.draws,!memcmp(&expected,bridge.mt,sizeof(expected)),info.pitch_q12);
   C(!updated&&info.frames==frames&&voice_record.pcm_hash==pcm&&bridge.draws==1&&!memcmp(&expected,bridge.mt,sizeof(expected)));
   C(!gh_se_voice_pitch_state(voices,&sdk_after)&&sdk_after==pitch_expected.random_state);
   C(voice_record.sample_count==original_count&&!memcmp(original_pcm,voice_record.copy,original_count*sizeof(*original_pcm)));
   printf("AA_LEGACY_EQ surface%u seed%u PCM_bytes_exact1 SDK_once1\n",surface,seed);
   free(voice_record.copy);voice_record.copy=NULL;
  }
  free(original_pcm);voice_record.copy=NULL;
 }
 C(!gh_se_voice_abort_attached_owner(voices,&bridge)&&!model->sound_borrowers);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 uint32_t frontier;C(!gh_collision_pairs_sweep_002ba250(bindings->shapes.pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(bindings->shapes.pairs,&frontier));
}
int main(int argc,char**argv){C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,"st1/r102.dat",&roomBytes),*emData=load(disc,"em/em02.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(init,&frontier));gh_boot_work work={0};work.room=0x102;work.phase569=2;uint32_t seDisabled=0x20000000;memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);uint8_t saveBytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={saveBytes,sizeof(saveBytes)};C(!gh_core_save_system_init(save));uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_cockpit*cockpit;C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&roomBundle));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};gh_game_objects *global,*objects;C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x202,emData,emBytes));
 gh_game_prepare prepare={0};uint8_t gameState=0;C(!gh_game_prepare_002a5d40(&prepare,save,0x102,&gameState));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,0x102,0,&room));gh_em_scene_placements em={0};int loaded;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 uint8_t scenario=0,serial=255;gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elfBytes;

 C(!fesetround(FE_TOWARDZERO));
 unsigned physical=0;while(physical<room.active[8]&&room.active[12+physical*24+0x13]!=16)physical++;C(physical<room.active[8]);
 uint8_t *row=room.active+12+physical*24;put(row+8,word(row+8)&0x7fffffffu);
 fprintf(stderr,"R102_ROW physical%u kind%u dep%u appearance%u dead%u\n",physical,row[0x12]+0x200,row[0x11]+0x200,row[0x10],row[0x14]);
 gh_enemy_request request;int spawn;int16_t savedHP;
 C(!gh_enemy_request_from_room_00294ca0(&room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier));
 C(spawn&&request.object_kind==0x202&&request.dependency_kind==0x200&&request.entry_number==16&&!request.appearance);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *actor=NULL;C(enemy);
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor);
 fprintf(stderr,"R102_HOLD_ENTRY status%d frontier%08X stage%u\n",entered,enemy->frontier,enemy->stage);
 C(!entered&&actor&&enemy->stage==13);
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=actor->view.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&word(raw+0x564)==0x200);

 C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 const unsigned surfaces[]={0,2,3,4,6};
 for(unsigned i=0;i<sizeof(surfaces)/sizeof(surfaces[0]);i++)for(unsigned seed=1;seed<=2;seed++)verify_aa(disc,&b,&request,surfaces[i],seed);
 C(!fesetround(FE_TONEAREST));C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);puts("PASS real registered EM00 row518/frame94 AA: original surface mapping and one MT draw across pause; shared existing sample families and exact legacy PCM");return 0;}
