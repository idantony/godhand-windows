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
int main(int argc,char**argv){C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,"st1/r102.dat",&roomBytes),*emData=load(disc,"em/em00.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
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
 put(raw+0x2f4,0x00014d00);
 /* Explicit audibility fixture, distinct from the recorded CPU position. */
 memcpy(actor->view.alias_f0,(float[4]){0,0,1,1},16);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 /* Original-reset empty geometry owner is an explicit unit-provider boundary. */
 gh_game_scene_tables audio_tables={0};C(!gh_scene_actors_reset_0012e800(&audio_tables));
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 memset(&voice_record,0,sizeof(voice_record));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 uint8_t descriptor[48];gh_sound_span sample,tail;
 C(!gh_audio_get_program(registry,0,0xae,0,descriptor)&&descriptor[4]==103&&!descriptor[5]);
 C(!gh_audio_sample_at(registry,0,103,&sample,&tail)&&sample.size==16&&word(sample.data)==0x9a790&&word(sample.data+4)==14000&&word(sample.data+8)==0x5fc080ff);
 gh_game_mt before=init->random;uint32_t handle=0;
 const int slot=enemy->entry.slot;gh_game_title_player *published=init->enemy_actors[slot];
 gh_actor_model *identity=model->native_identity;
 for(unsigned wrong=0;wrong<8;wrong++){
  if(wrong==0)init->enemy_actors[slot]=NULL;
  if(wrong==1)enemy->entry.published=0;
  if(wrong==2)raw[0x2f6]=2;
  if(wrong==3)raw[0x2f7]=1;
  if(wrong==4)put(raw+0x6ec,1);
  if(wrong==5)model->external_borrowers=1;
  if(wrong==6)model->native_identity=NULL;
  if(wrong==7)put(raw+0x2f4,0x00010500);
  for(unsigned retry=0;retry<2;retry++){
   gh_voice_status rejected=gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,0xae,0,0,recovery_probe,&audio_tables,NULL,NULL,&handle);
   fprintf(stderr,"R102_HOLD_REJECT case%u retry%u status%u frontier%08X handle%u borrowers%u\n",wrong,retry,rejected,gh_se_voice_frontier(voices),handle,model->sound_borrowers);
   C(rejected==GH_VOICE_UNSUPPORTED||(wrong==6&&rejected==GH_VOICE_ARGUMENT));
   C(!handle&&!voice_record.plays&&model->sound_borrowers<=1&&!memcmp(&before,&init->random,sizeof(before)));
  }
  C(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
  init->enemy_actors[slot]=published;enemy->entry.published=1;put(raw+0x2f4,0x00014d00);put(raw+0x6ec,0);model->external_borrowers=0;model->native_identity=identity;
 }
 C(gh_enemy_entry_model_is_registered(model));
 C(!gh_se_voice_request_attached(voices,enemy,&handle,model,-1,0,0xae,0,0,recovery_probe,&audio_tables,NULL,NULL,&handle)&&handle);
 gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.sample_slot==103&&info.attached_model==model);
 gh_voice_status update=gh_se_voice_update(voices);C(!gh_se_voice_query(voices,handle,&info));
 fprintf(stderr,"R102_HOLD_UPDATE status%u frontier%08X pending%u native%u rate%u slot%u plays%u frames%zu nonzero%zu\n",update,gh_se_voice_frontier(voices),info.pending,info.native_voice,info.rate,info.sample_slot,voice_record.plays,(size_t)info.frames,voice_record.nonzero);
 C(!update&&!info.pending&&info.native_voice&&info.rate==14000&&info.sample_slot==103&&voice_record.plays==1&&voice_record.nonzero);
 C(!memcmp(&before,&init->random,sizeof(before)));
 printf("R102_HOLD_VOICE sample103 rate%u frames%zu nonzero%zu native_voice%u\n",info.rate,(size_t)info.frames,voice_record.nonzero,info.native_voice);
 C(!gh_se_voice_abort_attached_owner(voices,enemy)&&voice_record.stops==1&&!model->sound_borrowers);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 C(!fesetround(FE_TONEAREST));C(!gh_collision_scroll_mutation_release(&scroll));
 gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);
 puts("PASS actual R102 stamp16 registered EM00: CORE AE sample103 real PCM recording transport; manager/publication/state/weapon negatives, restored borrow and abort");return 0;}
