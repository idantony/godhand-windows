#include "game_actor_attached_sound.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "game_enemy_2a2.h"
#include "game_enemy_entry.h"
#include "game_actor_motion_call.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_ik.h"
#include "game_scene_tables.h"
#include "enemy_se_banks.h"
#include "game_ray_query.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *read_file(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {gh_sound_scene*s;gh_bundle*b;gh_boot_work*w;gh_dvd_jobs*d;gh_heap*h;gh_task_threads*t;int done;} loader;
static void load(void*p,int32_t unused){loader*l=p;(void)unused;C(!gh_sound_scene_initialize_002cabe8(l->s,l->b,l->w,l->d,l->h,l->t));l->done=1;}
static void store(void*p,float f){memcpy(p,&f,4);}
/* GNU link wrapping records calls from unchanged production se_voice.
 * No implementation here initializes a device or claims samples played. */
typedef struct {float left,right;size_t frames;int live;} recorded_voice;
static recorded_voice submitted[32];
static unsigned submissions,gain_updates,stops,pitch_updates;
static char command_order[256];
static unsigned command_count;
static uint16_t latest_target,latest_submitted;
static max_align_t transport;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 C(output==(gh_audio_output *)&transport&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
 C(submissions<32&&left>=0&&right>=0);
 size_t nonzero=0;
 for(size_t i=0;i<pcm->frames;++i)nonzero+=pcm->samples[i]!=0;
 C(nonzero>0);
 submitted[submissions]=(recorded_voice){left,right,pcm->frames,1};
 *handle=++submissions;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *output,uint32_t handle,
 int *active,uint64_t *played)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions);
 *active=submitted[handle-1].live;*played=0;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *output,uint32_t handle)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 submitted[handle-1].live=0;++stops;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *output,uint32_t handle,
 float left,float right)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 submitted[handle-1].left=left;submitted[handle-1].right=right;++gain_updates; C(command_count<sizeof(command_order)); command_order[command_count++]='G';
 return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *output,uint32_t handle,
 uint16_t target,uint16_t submitted_pitch)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 C(target&&submitted_pitch&&command_count<sizeof(command_order));
 command_order[command_count++]='P';
 ++pitch_updates;
 latest_target=target;
 latest_submitted=submitted_pitch;
 return GH_VOICE_OK;
}

static void check_program(gh_audio_registry *registry,int16_t bank,int16_t program,
 unsigned slot,unsigned rate,size_t frames)
{
 uint8_t row[48];
 gh_sound_span descriptor,tail;
 gh_adpcm_pcm pcm={0};
 C(!gh_audio_get_program(registry,bank,program,0,row)&&row[4]==slot&&!row[5]);
 C(!gh_audio_sample_at(registry,bank,slot,&descriptor,&tail)&&descriptor.size==16);
 uint32_t actual_rate;
 memcpy(&actual_rate,descriptor.data+4,4);
 C(actual_rate==rate&&descriptor.data[8]==0xff&&descriptor.data[9]==0x80&&
   descriptor.data[10]==0xc0&&descriptor.data[11]==0x5f);
 C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==frames);
 for(size_t block=0;block<pcm.source_bytes;block+=16)
  C(tail.data[block+1]==(block+16==pcm.source_bytes?1:0));
 gh_audio_pcm_release(&pcm);
}

static uint32_t landing_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
typedef struct {gh_actor_attached_sound *source;uint32_t handle;unsigned calls;} landing_sink;
static gh_actor_motion_status landing_consumer(void *opaque,const gh_motion_sound_request *r,uint32_t *h,uint32_t *pc)
{
 landing_sink *sink=opaque;++sink->calls;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->source,r,h,pc);
 if(!status)sink->handle=*h;return status;
}

int main(int argc,char **argv)
{
 C(argc==2);
 gh_disc *disc;
 gh_audio_registry *registry;
 C(!gh_disc_open(argv[1],&disc)&&!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 gh_sound_control control={0};
 gh_sound_scene scene={0};
 C(!gh_sound_control_from_startup(&control,disc,registry));
 C(!gh_sound_scene_from_startup(&scene,&control,registry));
 gh_heap *heap;
 C(!gh_heap_create(32*1024*1024,&heap));
 gh_dvd_jobs dvd;
 gh_dvd_jobs_init(&dvd,disc);
 gh_se_mix mix;
 gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
 C(!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_boot_work work={.room=0x100};
 check_program(registry,0,0x96,95,22050,7504);
 check_program(registry,0,0x97,96,22050,6944);
 check_program(registry,0,0x98,97,22050,7476);
 size_t room_bytes,em_bytes;
 uint8_t *room=read_file(disc,"st1/r100.dat",&room_bytes);
 uint8_t *resource_bytes=read_file(disc,"em/ema2.dat",&em_bytes);
 gh_bundle room_bundle;
 C(!gh_bundle_open(room,room_bytes,&room_bundle));
 gh_game_scene_tables tables={0};
 C(!gh_scene_actors_0012e670(&tables,&room_bundle));
 gh_room_pools pools={0};
 C(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_task_record32 records[4]={0};
 gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads;
 C(!gh_task_threads_create(&manager,&threads));
 loader scene_load={&scene,&room_bundle,&work,&dvd,heap,threads,0};
 int32_t slot;
 C(!gh_task_threads_start(threads,2,load,&scene_load,0,&slot));
 for(unsigned i=0;!scene_load.done&&i<16;++i)
  C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
 C(scene_load.done&&scene.ready&&!scene.seh.bytes&&!scene.seh.size);

 gh_stage_slots gs={0},rs={0};gh_game_objects *go,*ro;
 C(!gh_game_objects_create(&gs,0,&go)&&!gh_game_objects_create(&rs,1,&ro)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added;C(!gh_game_objects_add_pinned_001fece0(ro,0x2a2,resource_bytes,em_bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(ro,0x2a2,resource_bytes,em_bytes));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 uint8_t serial=0,scenario=0,save_bytes[GH_CORE_SAVE_BYTES]={0};uint32_t fog=0;int original;
 const uint32_t prepare_flags=landing_word((uint8_t *)&work+0x5e4);
 memcpy((uint8_t *)&work+0x5e4,&(uint32_t){prepare_flags|0x20000000u},4);
 gh_enemy_entry entry={0};gh_enemy_request req={.object_kind=0x2a2,.dependency_kind=0x2a2,.entry_number=6};
 gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.room_objects=ro,.global_objects=go,.work=&work,
   .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.scenario14=&scenario,.factory_serial=&serial,
   .policy=GH_STATIC_BINARY32_REFERENCE,.save={save_bytes,sizeof(save_bytes)}};
 C(!gh_enemy_entry_prepare_2a2_002905d0(&entry,&eb,&req,0,0,&original)&&original&&entry.published);
 memcpy((uint8_t *)&work+0x5e4,&prepare_flags,4);
 gh_game_title_player *enemy_ptr=&entry.object;
#define enemy (*enemy_ptr)
 memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
 gh_object_view resource={.bytes=resource_bytes,.kind=0x2a2,.size=em_bytes,.file_extent=em_bytes,.file_extent_known=1};
 gh_enemy_model model={0};
 C(!gh_enemy2a2_model_00288da8(&model,&enemy.view,&resource,&work,&pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 model.model.enemy_entry=&entry;entry.heavy_model=&model.model;
 C(gh_enemy_entry_model_is_registered_heavy(&model.model));
 store(enemy.view.bytes+0x5a8,1);
 gh_game_mt random;
 gh_game_mt_seed_0030f2b0(&random,1);
 gh_actor_attached_sound source={0};
 gh_actor_attached_sound_bindings binding={voices,&control,&scene,&work,&random};
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 gh_motion_sound_request request={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x96};
 float anchor[4];
 memcpy(anchor,enemy.view.alias_f0,sizeof(anchor));
 float listener[4]={anchor[0]-3,anchor[1]+1.3f,anchor[2],1};
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,-listener[0],-listener[1],-listener[2],1};
 memcpy(control.listener_position_c0,listener,sizeof(listener));
 memcpy(control.listener_matrix_d0,matrix,sizeof(matrix));
 control.listener_mode110=1;
 unsigned seen=0;
 for(unsigned i=0;i<16&&seen!=7;++i){
  gh_game_mt expected=random;
  uint32_t roll;
  C(!gh_game_mt_next_0030f348(&expected,&roll));
  unsigned variant=roll%3;
  uint32_t handle,frontier;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&request,&handle,&frontier);
  if(status)fprintf(stderr,"cEma2 request status %d frontier %08x detail %d\n",status,frontier,source.detail);
  C(!status&&handle&&!frontier&&!memcmp(&random,&expected,sizeof(random)));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
  C(info.bank==0&&info.program==(int)(0x96+variant)&&info.sample_slot==95+variant&&info.position_mode==2);
  gh_voice_status update=gh_se_voice_update(voices);
  if(update)fprintf(stderr,"cEma2 update %d frontier %08x\n",update,gh_se_voice_frontier(voices));
  C(!update&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending);
  unsigned gain=95*110/127;
  C(info.channel==6&&info.distance==3&&!info.azimuth&&!info.pan&&info.pitch_q12);
  C(info.left_q14==0x5a00*gain/127/2&&!info.right_q14);
  C(submitted[info.native_voice-1].left==(float)info.left_q14/16384&&
    !submitted[info.native_voice-1].right);
  uint32_t native=info.native_voice;
  uint16_t initial=info.pitch_q12,seed,after_seed;
  C(!gh_se_voice_pitch_state(voices,&seed));
  unsigned initial_submissions=submissions,initial_commands=command_count;
  store(enemy.view.bytes+0x5a8,.25f);
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info));
  C(info.native_voice==native&&info.pitch_q12==initial&&submissions==initial_submissions);
  C(command_count==initial_commands+1&&command_order[initial_commands]=='G');

  store(enemy.view.bytes+0x5a8,1);
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.pitch_q12==initial);
  C(info.native_voice==native&&!gh_se_voice_pitch_state(voices,&after_seed)&&seed==after_seed);
  C(!memcmp(&random,&expected,sizeof(random)));
  seen|=1u<<variant;
  C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers);
  C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 }
 C(seen==7&&submissions==stops&&!pitch_updates&&gain_updates>=6);

 /* Find an actual unlinked R100 face that occludes the original ray.
  * Both sides of the segment use the same canonical query owner. */
 gh_scene_ray_report reports[8];
 gh_scene_ray_request ray={.mask=7,.flags=0x12c,.report_limit=8,.native_reports=reports};
 int found=0;
 for(int x=-30;x<=30&&!found;x+=2)for(int z=-30;z<=30&&!found;z+=2){
  memset(reports,0,sizeof(reports));
  ray.from[0]=ray.to[0]=(float)x;ray.from[2]=ray.to[2]=(float)z;
  ray.from[1]=4;ray.to[1]=-4;ray.from[3]=ray.to[3]=1;
  int hit;
  uint32_t pc;
  gh_scene_ray_status result=gh_scene_ray_query_direct_0012ed60(&tables,&ray,0,&hit,&pc);
  if(!result&&hit){
   for(unsigned k=0;k<tables.ray.triangle17c;++k)
    if(reports[k].attributes&&reports[k].attribute_bytes>=12&&!reports[k].attributes[10])found=1;
  }
 }
 C(found);
 memcpy(enemy.view.alias_f0,ray.from,16);
 store(enemy.view.alias_f0+4,ray.from[1]-1.3f);
 memcpy(control.listener_position_c0,ray.to,16);
 uint32_t blocked,frontier;
 C(!gh_actor_attached_sound_motion(&source,&request,&blocked,&frontier)&&blocked);
 unsigned before=submissions;
 C(!gh_se_voice_update(voices)&&submissions==before&&!model.model.sound_borrowers);
 gh_se_voice_info missing;
 C(gh_se_voice_query(voices,blocked,&missing)==GH_VOICE_BOUNDS);

 C(!gh_actor_attached_sound_abort(&source));

 gh_enemy_se_banks *banks;
 gh_enemy_se_bindings bank_bind={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
     .default_heap=heap,.room_heap=heap,.voices=voices};
 int32_t bank;
 C(!gh_enemy_se_banks_from_startup(&bank_bind,&banks));
 C(!gh_enemy_se_request_002cb278(banks,&work,0x2a2,&bank)&&bank>=1);
 int ready=0;
 for(unsigned i=0;i<16&&!ready;++i){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 }
 C(ready);
 memcpy(enemy.view.alias_f0,anchor,16);
 memcpy(control.listener_position_c0,listener,16);
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 request.bank=1;
 request.program=0x5a;
 seen=0;
 for(unsigned i=0;i<8&&seen!=3;++i){
  gh_game_mt expected=random;
  uint32_t draw,handle;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&request,&handle,&frontier);
  if(status)fprintf(stderr,"cEma2 timer cue request %d frontier %08x\n",status,frontier);
  C(!status&&handle&&!frontier&&!memcmp(&expected,&random,sizeof(random)));
  const unsigned variant=draw%2;
  gh_voice_status update=gh_se_voice_update(voices);
  if(update)fprintf(stderr,"cEma2 timer cue update %d frontier %08x\n",update,gh_se_voice_frontier(voices));
  gh_se_voice_info info;
  C(!update&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice);
  C(info.bank==bank&&info.program==(int)(0x5a+variant)&&info.sample_slot==variant&&
    info.rate==11025&&info.adsr2==0x5fcb&&info.distance==3&&info.channel>=45&&info.channel<=47);
  seen|=1u<<variant;
  C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers);
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 }
 C(seen==3&&submissions==stops);
 /* 3C3080 shares EMA2.SES with the second registered model. Keep the
  * first actor alive so an owner swap cannot pass as the second one. */
 {
  gh_enemy_request other_req={.object_kind=0x2a2,.dependency_kind=0x2a3,.entry_number=14};
  gh_enemy_entry other={0};gh_enemy_model alt={0};
  int32_t key=-1,other_bank=-1;
  C(!gh_enemy_se_normalize_002cb3a8(banks,0x2a3,&key)&&key==0x2a2);
  C(!gh_enemy_se_resolve_002cb418(banks,0x2a3,&other_bank)&&other_bank==bank);
  memcpy((uint8_t *)&work+0x5e4,&(uint32_t){prepare_flags|0x20000000u},4);
  C(!gh_enemy_entry_prepare_2a2_002905d0(&other,&eb,&other_req,0,0,&original)&&original&&other.published);
  memcpy((uint8_t *)&work+0x5e4,&prepare_flags,4);
  gh_title_player_view *root=&other.object.view;
  memcpy(root->bytes+0x564,&other_req.dependency_kind,4);
  C(!gh_enemy2a2_model_00288da8(&alt,root,&resource,&work,&pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original&&alt.occurrence==1);
  alt.model.enemy_entry=&other;other.heavy_model=&alt.model;
  C(gh_enemy_entry_model_is_registered_heavy(&alt.model));
  store(root->bytes+0x5a8,1);memcpy(root->bytes+0x2f4,&(uint32_t){0x10200},4);
  memcpy(root->alias_f0,anchor,16);
  gh_motion_sound_request cue={.model=&alt.model,.actor=root,.bank=1,.program=0x5a};
  gh_game_mt local=random;gh_actor_attached_sound_bindings alt_bind=binding;
  alt_bind.random=&local;
  unsigned variants=0;
  for(unsigned i=0;i<16&&variants!=3;i++){
   gh_actor_attached_sound alt_source={0};
   C(!gh_actor_attached_sound_bind(&alt_source,&alt_bind));
   C(!gh_actor_attached_sound_bind_scene_tables(&alt_source,&tables));
   uint32_t handle=0,draw;gh_game_mt expected=local;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!i)other.heavy_model=&model.model;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&alt_source,&cue,&handle,&frontier);
   if(!i){
    /* The sample guard is after the variant draw and model borrow.
     * Resume this pending request; a retry must not enqueue twice. */
    C(status&&!handle&&frontier==0x35fc&&alt.model.sound_borrowers==1&&submissions==stops);
    C(!memcmp(&local,&expected,sizeof(local)));
    other.heavy_model=&alt.model;
    status=gh_actor_attached_sound_motion(&alt_source,&cue,&handle,&frontier);
   }
   C(!status&&handle&&!frontier&&!memcmp(&local,&expected,sizeof(local)));
   gh_se_voice_info info;
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice);
   C(info.bank==bank&&info.program==(int)(0x5a+draw%2)&&info.sample_slot==draw%2&&
     info.attached_model==&alt.model&&info.rate==11025&&info.frames&&info.adsr2==0x5fcb);
   variants|=1u<<(draw%2);
   C(!gh_actor_attached_sound_abort(&alt_source)&&!alt.model.sound_borrowers&&submissions==stops);
  }
  /* The non-randomized home step uses sample 2 on that same bank. */
  gh_actor_attached_sound home={0};
  C(!gh_actor_attached_sound_bind(&home,&alt_bind)&&!gh_actor_attached_sound_bind_scene_tables(&home,&tables));
  memcpy(root->bytes+0x2f4,&(uint32_t){0x20400},4);cue.program=0x5c;
  const gh_game_mt before_home=local;uint32_t home_handle=0;gh_se_voice_info home_info;
  other.heavy_model=&model.model;
  C(gh_actor_attached_sound_motion(&home,&cue,&home_handle,&frontier)&&frontier==0x35fc&&
    !home_handle&&alt.model.sound_borrowers==1&&submissions==stops);
  other.heavy_model=&alt.model;
  C(!gh_actor_attached_sound_motion(&home,&cue,&home_handle,&frontier)&&!frontier&&home_handle&&
    !gh_se_voice_update(voices)&&!gh_se_voice_query(voices,home_handle,&home_info)&&
    home_info.native_voice&&home_info.attached_model==&alt.model&&home_info.bank==bank&&
    home_info.program==0x5c&&home_info.sample_slot==2&&home_info.frames&&home_info.rate==11025&&
    home_info.adsr2==0x5fcb&&!memcmp(&local,&before_home,sizeof(local)));
  C(!gh_actor_attached_sound_abort(&home)&&!alt.model.sound_borrowers&&submissions==stops);
  /* The issued home SEQ owns both the frame13 impact and frame46 turn. */
  size_t elf_n=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_n);gh_motion_ik_globals ik={0};
  C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_n)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_n));free(elf);
  for(unsigned event=0;event<2;event++)for(unsigned trial=0;trial<6;trial++){
   gh_actor_attached_sound actual={0};landing_sink sink={.source=&actual};
   gh_frame_random frame={.auxiliary_word=31,.policy=GH_FRAME_CHOP_REFERENCE};
   gh_actor_motion motion={0};gh_actor_motion_call call={0};uint8_t *a=root->bytes;
   gh_actor_motion_bindings b={.model=&alt.model,.resource=resource_bytes,.resource_bytes=em_bytes,
    .work=&work,.sound=landing_consumer,.sound_context=&sink,.sequence_random=&frame,.ik_globals=&ik};
   alt.model.motion_owner=&motion;
   memcpy(a+0x570,&(uint16_t){0xffff},2);memcpy(a+0x574,&(uint32_t){2},4);
   memcpy(a+0x2f4,&(uint32_t){0x20400},4);
   C(!gh_actor_motion_begin_parameters_002a8578(&motion,&b,landing_word(resource_bytes+0x38),landing_word(resource_bytes+0x3c),0,0,0));
   C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,
     landing_word(resource_bytes+0x178),landing_word(resource_bytes+0x17c),0,10,0,1)&&
     !gh_actor_motion_call_step_002a8578(&call)&&motion.original_call.complete);
   memcpy(a+0x2f4,&(uint32_t){0x30400},4);
   store(a+0x430,event?46:13);store(a+0x41c,-1);store(a+0x444,1);store(a+0x3a8,1);store(a+0x440,1);
   if(trial==1)motion.original_call.complete=0;
   if(trial==2)motion.original_call.blend_frames=3;
   if(trial==3)motion.original_call.resource_bytes--;
   if(trial==4)motion.original_call.release_previous=0;
   if(trial==5)motion.original_call.candidate_offset++;
   C(!gh_actor_attached_sound_bind(&actual,&alt_bind)&&!gh_actor_attached_sound_bind_scene_tables(&actual,&tables));
   const unsigned prior=submissions;uint32_t pc=0;
   const gh_actor_motion_status result=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(trial)C(result&&!sink.handle&&submissions==prior);
   else{
    if(result)fprintf(stderr,"EMA2 home event%u result%u pc%08X calls%u\n",event,result,pc,sink.calls);
    C(!result&&sink.calls==1&&sink.handle);
    gh_se_voice_info info;
    C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&
      !info.bank&&info.program==(event?0x8d:0xb4)&&submissions==prior+1);
    C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==1);
   }
   C(!gh_actor_attached_sound_abort(&actual)&&!alt.model.sound_borrowers&&submissions==stops);
   alt.model.motion_owner=NULL;
  }
  C(variants==3&&!gh_enemy_model_release_prefix(&alt)&&!gh_enemy_entry_abort_prefix(&other));
 }
 /* 288B78's original zero-HP cry uses the loaded EMA2 bank, not CORE. */
 memcpy(enemy.view.bytes+0x2f4,&(uint32_t){0x102},4);
 memcpy(enemy.view.bytes+0x54a,&(uint16_t){0},2);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){6},2);
 request.program=0x5f;
 uint8_t death_row[48];gh_sound_span death_sample,death_tail;
 C(!gh_audio_get_program(registry,(int16_t)bank,0x5f,0,death_row)&&
   !gh_audio_sample_at(registry,(int16_t)bank,4,&death_sample,&death_tail));
 uint32_t sample_offset;memcpy(&sample_offset,death_sample.data,4);
 C(sample_offset==0x3570&&death_row[4]==4&&death_sample.data[10]==0xcb);
 uint32_t death_handle=0;
 gh_actor_motion_status death_status=gh_actor_attached_sound_motion(&source,&request,&death_handle,&frontier);
 if(death_status)fprintf(stderr,"death cue bank %d status %d frontier %08x detail %d\n",bank,death_status,frontier,source.detail);
 C(!death_status&&death_handle);
 gh_se_voice_info death_info;
 C(!gh_se_voice_query(voices,death_handle,&death_info)&&death_info.pending&&
   death_info.bank==bank&&death_info.program==0x5f&&death_info.sample_slot==4);
 C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,death_handle,&death_info)&&
   death_info.native_voice&&!death_info.pending&&death_info.frames&&death_info.rate==11025&&
   death_info.adsr1==0x80ff&&death_info.adsr2==0x5fcb&&death_info.attached_model==&model.model);
 C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers&&submissions==stops);

#include "ema2_poison_landing_voice_fixture.inc"
 C(!gh_actor_attached_sound_abort(&source)&&!gh_enemy_se_banks_destroy(banks));
 gh_se_voice_destroy(voices);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_enemy_entry_abort_prefix(&entry));
 gh_game_objects_destroy(ro);gh_game_objects_destroy(go);free(init);
#undef enemy
 C(!gh_game_room_pools_release(&pools)&&!gh_task_threads_destroy(threads)&&!gh_heap_destroy(heap));
 C(!gh_scene_actors_reset_0012e800(&tables));
 gh_audio_registry_destroy(registry);
 gh_disc_close(disc);
 free(resource_bytes);
 free(room);
 puts("PASS actual cEma2 model + CORE.SES 96/97/98, preset7 spatial gain, canonical clear and blocked rays, no false slow pitch and scoped stop (no device)");
 return 0;
}
