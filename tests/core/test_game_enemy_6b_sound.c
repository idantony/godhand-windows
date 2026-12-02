#include "game_actor_attached_sound.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "enemy_se_banks.h"
#include "game_scene_placements.h"
#include "game_enemy_ems.h"
#include "game_scene_tables.h"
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
static recorded_voice submitted[48];
static unsigned submissions,gain_updates,stops,pitch_updates;
static char command_order[256];
static unsigned command_count;
static uint16_t latest_target,latest_submitted;
static max_align_t transport;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 C(output==(gh_audio_output *)&transport&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
 C(submissions<sizeof(submitted)/sizeof(submitted[0])&&left>=0&&right>=0);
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
   descriptor.data[10]==0xcb&&descriptor.data[11]==0x5f);
 C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==frames);
 for(size_t block=0;block<pcm.source_bytes;block+=16)
  C(tail.data[block+1]==(block+16==pcm.source_bytes?1:0));
 gh_audio_pcm_release(&pcm);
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
 gh_enemy_se_banks *banks;
 gh_enemy_se_bindings bank_bind={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
     .default_heap=heap,.room_heap=heap,.voices=voices};
 C(!gh_enemy_se_banks_from_startup(&bank_bind,&banks));
 size_t room_bytes,em_bytes;
 uint8_t *room=read_file(disc,"st1/r100.dat",&room_bytes);
 uint8_t *resource_bytes=read_file(disc,"em/em02.dat",&em_bytes);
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

 gh_bundle_entry ems;
 C(!gh_bundle_find(&room_bundle,"EMS",0,&ems));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0},game_state=0,stop=0;
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 gh_game_prepare prepare={0};
 gh_room_state selected_room;
 gh_em_scene_placements placement={.stop_flag=&stop};
 int loaded;
 C(!gh_core_save_system_init(save)&&!gh_game_prepare_002a5d40(&prepare,save,0x100,&game_state)&&
   !gh_room_state_select_002bebc8(&prepare,0x100,0,&selected_room)&&
   !gh_em_scene_load_native_00294b98(&placement,&selected_room,&ems,&work,0,
       GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);

 gh_enemy_request req;
 unsigned physical=0;
 for(;physical<64;++physical){
  int spawn;
  int16_t saved;
  uint32_t frontier;
  C(!gh_enemy_request_from_room_00294ca0(&selected_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier));
  if(spawn&&req.entry_number==20)break;
 }
 C(physical<64&&req.object_kind==0x202&&req.dependency_kind==0x200);
 fprintf(stdout,"EMS physical row %u, stamp %u, appearance %u, dependency %03X\n",
     physical,req.entry_number,req.appearance,req.dependency_kind);
 int32_t bank,resolved;
 C(!gh_enemy_se_request_002cb278(banks,&work,req.dependency_kind,&bank)&&bank>=1);
 int ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,req.dependency_kind,&resolved)&&resolved==bank);
 check_program(registry,(int16_t)bank,0x0a,9,11025,12628);
 check_program(registry,(int16_t)bank,0x0b,10,11025,9772);
 check_program(registry,(int16_t)bank,0x10,12,11025,24780);

 gh_game_title_player enemy={0};
 int original;
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&(uint16_t){0x202},2);
 uint32_t dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 gh_object_view resource={.bytes=resource_bytes,.kind=0x202,.size=em_bytes,
      .file_extent=em_bytes,.file_extent_known=1};
 gh_enemy_model model={0};
 uint32_t fog=0;
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 store(enemy.view.bytes+0x5a8,1);
 gh_game_mt random;
 gh_game_mt_seed_0030f2b0(&random,1);
 gh_game_mt expected=random;
 gh_actor_attached_sound source={0};
 gh_actor_attached_sound_bindings binding={voices,&control,&scene,&work,&random};
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 float anchor[4];
 memcpy(anchor,enemy.view.alias_f0,sizeof(anchor));
 float listener[4]={anchor[0]-3,anchor[1]+1.3f,anchor[2],1};
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,-listener[0],-listener[1],-listener[2],1};
 memcpy(control.listener_position_c0,listener,sizeof(listener));
 memcpy(control.listener_matrix_d0,matrix,sizeof(matrix));
 control.listener_mode110=1;
 const int16_t em00_programs[]={0x0a,0x0b,0x10};
 const unsigned em00_slots[]={9,10,12};
 const size_t em00_frames[]={12628,9772,24780};
 for(unsigned i=0;i<3;++i){
  gh_motion_sound_request request={.model=&model.model,.actor=&enemy.view,.bank=1,.program=em00_programs[i]};
  uint32_t handle=0,frontier=0,duplicate=99;
  C(!gh_actor_attached_sound_motion(&source,&request,&handle,&frontier)&&!frontier&&handle);
  C(!memcmp(&random,&expected,sizeof(random))); /* No MT variation in either row. */
  C(!gh_actor_attached_sound_motion(&source,&request,&duplicate,&frontier)&&!frontier&&!duplicate);
  C(!gh_se_voice_attached_reservations(voices)&&model.model.sound_borrowers==i+1);
  gh_voice_status status=gh_se_voice_update(voices);
  if(status)fprintf(stderr,"voice update %u frontier %08x\n",status,gh_se_voice_frontier(voices));
  C(!status);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.position_mode==2&&info.distance==3&&info.pitch_q12&&info.sample_slot==em00_slots[i]&&
    info.channel>=45&&info.channel<=47&&info.adsr2==0x5fcb);
  C(submissions==i+1&&submitted[i].frames>em00_frames[i]);
  C(info.left_q14||info.right_q14);
  fprintf(stdout,"EM00 cue %02X slot %u pitch %u channel %u PCM %zu\n",request.program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[i].frames);
 }
 C(!gh_actor_attached_sound_abort(&source)&&submissions==3&&stops==3);

 const size_t attack_frames[]={4312,3388,5684,9044};
 for(int16_t program=4;program<=6;program+=2){
  for(unsigned variant=0;variant<2;++variant){
   const int16_t actual=(int16_t)(program+variant);
   check_program(registry,(int16_t)bank,actual,actual-1,11025,attack_frames[actual-4]);
   gh_game_mt_seed_0030f2b0(&random,variant?1:2);
   expected=random;
   uint32_t roll;
   C(!gh_game_mt_next_0030f348(&expected,&roll)&&(roll&1u)==variant);
   C(!gh_actor_attached_sound_bind(&source,&binding));
   C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request attack={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
   uint32_t handle=0,frontier=0;
   C(!gh_actor_attached_sound_motion(&source,&attack,&handle,&frontier)&&handle&&!frontier);
   C(!memcmp(&random,&expected,sizeof(random)));
   const unsigned before=submissions;
   if(actual==6){
    control.listener_mode110=2;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058);
    gh_se_attached_failure failure;
    gh_se_voice_last_attached_failure(voices,&failure);
    C(failure.during_update&&failure.frontier==0x2cf058&&failure.actor_kind==0x202&&
      failure.actor_dependency==0x200&&failure.bank==bank&&failure.program==actual&&
      failure.position_mode==2&&failure.status==GH_VOICE_UNSUPPORTED&&submissions==before);
    C(failure.actor_state_known&&failure.actor_state==(uint16_t)(enemy.view.bytes[0x2f4]|
      (unsigned)enemy.view.bytes[0x2f5]<<8)&&failure.actor_phase==enemy.view.bytes[0x2f6]&&
      failure.actor_variant==enemy.view.bytes[0x2f7]);
    control.listener_mode110=1;
   }
   C(!gh_se_voice_update(voices));
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==bank&&info.program==actual&&info.sample_slot==(uint32_t)(actual-1)&&info.position_mode==2&&
     info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=42&&info.channel<=44);
   C(submissions==before+1&&submitted[before].frames);
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
  }
 }

 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 const gh_motion_sound_request hold_step={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0xae};
 uint32_t held_step_voice=0,held_step_frontier=0,held_step_duplicate=1;
 const unsigned before_hold=submissions;
 C(!gh_actor_attached_sound_motion(&source,&hold_step,&held_step_voice,&held_step_frontier)&&
   held_step_voice&&!held_step_frontier);
 C(!gh_actor_attached_sound_motion(&source,&hold_step,&held_step_duplicate,&held_step_frontier)&&
   !held_step_duplicate&&!held_step_frontier);
 C(!gh_se_voice_update(voices));
 gh_se_voice_info step_info;
 C(!gh_se_voice_query(voices,held_step_voice,&step_info)&&!step_info.pending&&step_info.native_voice&&
   step_info.bank==0&&step_info.program==0xae&&step_info.sample_slot==103&&step_info.position_mode==2&&
   step_info.rate==14000&&step_info.adsr2==0x5fc0&&step_info.channel>=28&&step_info.channel<=30);
 C(submissions==before_hold+1&&submitted[before_hold].frames>3920);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);

 const int16_t core_attack[]={0x83,0x84,0x85,0x87};
 for(unsigned i=0;i<sizeof(core_attack)/sizeof(core_attack[0]);++i){
  const int16_t program=core_attack[i];
  const unsigned before=submissions;
  expected=random;
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request attack={.model=&model.model,.actor=&enemy.view,.bank=0,.program=program};
  uint32_t handle=0,frontier=0;
  C(!gh_actor_attached_sound_motion(&source,&attack,&handle,&frontier)&&handle&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==0&&info.program==program&&info.sample_slot==(uint32_t)(program-0x2d)&&info.position_mode==2&&
    info.rate==16000&&info.adsr2==0x5fc0&&info.channel>=11&&info.channel<=13);
  C(submissions==before+1&&submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
 }

 int spawn;
 int16_t saved;
 uint32_t frontier=0;
 C(!gh_enemy_request_from_room_00294ca0(&selected_room,14,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==19&&req.dependency_kind==0x203);
 dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 int32_t em03_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&em03_bank)&&em03_bank>=1&&em03_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,em03_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==em03_bank);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 const int16_t em03_programs[]={0x0a,0x0b,0x10};
 const unsigned em03_slots[]={9,10,12};
 const size_t em03_frames[]={7028,9408,22064};
 for(unsigned i=0;i<3;++i){
  const int16_t program=em03_programs[i];
  check_program(registry,(int16_t)em03_bank,program,em03_slots[i],11025,em03_frames[i]);
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
  uint32_t original_handle=0,duplicate=99;
  expected=random;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&original_handle,&frontier)&&original_handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_attached_reservations(voices)&&
    model.model.sound_borrowers==1);
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,original_handle,&info)&&info.bank==em03_bank&&info.program==program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&
    info.sample_slot==em03_slots[i]&&info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=45&&info.channel<=47);
  C(submissions==before+1&&submitted[before].frames>em03_frames[i]&&(info.left_q14||info.right_q14));
  printf("EM03 cue %02X slot %u pitch %u channel %u PCM %zu\n",program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 C(!gh_enemy_request_from_room_00294ca0(&selected_room,3,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==4&&req.dependency_kind==0x202);
 dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 int32_t stamp4_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&stamp4_bank)&&stamp4_bank>=1&&stamp4_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,stamp4_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==stamp4_bank);
 const size_t stamp4_frames[]={11368,14224};
 for(unsigned i=0;i<2;++i){
  const int16_t program=(int16_t)(0x0a+i);
  check_program(registry,(int16_t)stamp4_bank,program,8+i,11025,stamp4_frames[i]);
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
  uint32_t original_handle=0,duplicate=99;
  expected=random;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&original_handle,&frontier)&&original_handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_attached_reservations(voices)&&
    model.model.sound_borrowers==1);
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,original_handle,&info)&&info.bank==stamp4_bank&&info.program==program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&
    info.sample_slot==8+i&&info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=45&&info.channel<=47);
  C(submissions==before+1&&submitted[before].frames>stamp4_frames[i]&&(info.left_q14||info.right_q14));
  printf("stamp4 EM02 cue %02X slot %u pitch %u channel %u PCM %zu\n",program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 dep=0x203;memcpy(enemy.view.bytes+0x564,&dep,4);
 gh_motion_sound_request shared_attack={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x83};
 uint32_t shared_handle=0;
 C(!gh_actor_attached_sound_motion(&source,&shared_attack,&shared_handle,&frontier)&&shared_handle&&!frontier);
 const unsigned before_shared=submissions;
 C(!gh_se_voice_update(voices)&&submissions==before_shared+1&&submitted[before_shared].frames);
 gh_se_voice_info shared_info;
 C(!gh_se_voice_query(voices,shared_handle,&shared_info)&&shared_info.program==0x83&&
   shared_info.sample_slot==86&&shared_info.native_voice&&shared_info.position_mode==2);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);

 const uint32_t turn_dependencies[]={0x203,0x202};
 for(unsigned i=0;i<2;i++){
  memcpy(enemy.view.bytes+0x564,turn_dependencies+i,4);
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 gh_motion_sound_request turn={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x8d};
 uint32_t handle=0,duplicate=99;
 const unsigned before_turn=submissions;
 C(!gh_actor_attached_sound_motion(&source,&turn,&handle,&frontier)&&handle&&!frontier);
 C(!gh_actor_attached_sound_motion(&source,&turn,&duplicate,&frontier)&&!duplicate&&!frontier);
 C(!gh_se_voice_update(voices));
 gh_se_voice_info voice;
 C(!gh_se_voice_query(voices,handle,&voice)&&voice.bank==0&&voice.program==0x8d&&
    voice.sample_slot==92&&voice.rate==16000&&voice.native_voice&&voice.adsr2==0x5fc0);
 C(submissions==before_turn+1&&submitted[before_turn].frames);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
 }
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));

 /* Actual R105 stamp2 is authored as EM00 and exchanges to EM27 at Init. */
 work.room=0x105;
 size_t r105_bytes;
 uint8_t *r105_data=read_file(disc,"st1/r105.dat",&r105_bytes);
 gh_bundle r105_bundle;
 gh_bundle_entry r105_ems;
 gh_game_prepare r105_prepare={0};
 gh_room_state r105_room;
 gh_game_scene_tables r105_tables={0};
 gh_room_pools r105_pools={0};
 uint8_t r105_stop=1;
 gh_em_scene_placements r105_placement={.stop_flag=&r105_stop};
 C(!gh_bundle_open(r105_data,r105_bytes,&r105_bundle)&&
   !gh_bundle_find(&r105_bundle,"EMS",0,&r105_ems)&&
   !gh_game_prepare_002a5d40(&r105_prepare,(gh_core_save_view){0},work.room,&game_state)&&
   !gh_room_state_select_002bebc8(&r105_prepare,work.room,0,&r105_room)&&
   !gh_em_scene_bind_native_00294c68(&r105_placement,&r105_room,&r105_ems,&work,0,
      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 for(physical=0;physical<64;physical++){
  C(!gh_enemy_request_from_room_00294ca0(&r105_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &req,&spawn,&saved,&frontier));
  if(spawn&&req.entry_number==2)break;
 }
 C(physical==2&&req.object_kind==0x202&&req.dependency_kind==0x200&&req.dependency_flags==1&&!req.appearance);
 C(!gh_scene_actors_0012e670(&r105_tables,&r105_bundle)&&
   !gh_game_room_pools_initialize_002a5d80(&r105_pools,&r105_bundle,heap)&&
   !gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
 memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x1648,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x164c,&req.dependency_flags,4);
 enemy.view.bytes[0x1651]=2; /* Original R105 room appearance exchange theme. */
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(&dep,enemy.view.bytes+0x564,4);
 C(dep==0x227);
 memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
 store(enemy.view.bytes+0x5a8,1);
 int32_t em27_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&em27_bank)&&em27_bank>=1&&em27_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,em27_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==em27_bank);

 /* A real EM27 descriptor with an unrelated stamp remains unsupported. */
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 gh_motion_sound_request em27_cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=0xa};
 uint32_t rejected=99;
 C(gh_actor_attached_sound_motion(&source,&em27_cue,&rejected,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
    !rejected&&frontier==0x2cbf78);
 C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);

 const struct {int16_t program;unsigned slot;size_t frames;} em27_turns[]={
  {0x0a,9,16408},{0x0b,10,7336},{0x10,12,25060}};
 for(unsigned i=0;i<sizeof(em27_turns)/sizeof(em27_turns[0]);++i){
  em27_cue.program=em27_turns[i].program;
  check_program(registry,(int16_t)em27_bank,em27_cue.program,em27_turns[i].slot,11025,em27_turns[i].frames);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  const unsigned before=submissions;
  expected=random;
  uint32_t handle=0,duplicate=99;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.bank==em27_bank&&info.program==em27_cue.program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&info.sample_slot==em27_turns[i].slot&&
    info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=43&&info.channel<=45);
  C(submissions==before+1&&submitted[before].frames>em27_turns[i].frames&&(info.left_q14||info.right_q14));
  printf("R105 stamp2 EM27 cue %02X slot %u channel %u PCM %zu\n",
      info.program,info.sample_slot,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.bank=0;
 em27_cue.program=0xaa;
 for(unsigned variant=0;variant<2;++variant){
  gh_game_mt_seed_0030f2b0(&random,variant?1:2);
  expected=random;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  const unsigned before=submissions;
  uint32_t handle=0;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    !info.bank&&info.program==(int16_t)(0xaa+variant)&&info.sample_slot==99+variant&&
    info.rate==14000&&info.adsr1==0x80ff&&info.adsr2==0x5fc0&&info.channel==28&&info.position_mode==2);
  C(submissions==before+1&&submitted[before].frames>(variant?1316u:2856u));
  printf("R105 stamp2 CORE footstep %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=0xae;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t em27_hold=0;
 const unsigned before_em27_hold=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&em27_hold,&frontier)&&
   em27_hold&&!frontier&&!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info em27_hold_info;
 C(!gh_se_voice_query(voices,em27_hold,&em27_hold_info)&&em27_hold_info.bank==0&&
   em27_hold_info.program==0xae&&em27_hold_info.sample_slot==103&&em27_hold_info.native_voice&&
   em27_hold_info.rate==14000&&em27_hold_info.adsr2==0x5fc0&&em27_hold_info.position_mode==2&&
   submissions==before_em27_hold+1&&submitted[before_em27_hold].frames>3920);
 printf("R105 stamp2 EM27 hold footstep %02X slot %u PCM %zu\n",em27_hold_info.program,
     em27_hold_info.sample_slot,submitted[before_em27_hold].frames);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 em27_cue.bank=1;
 const size_t em27_attack_frames[]={3668,3360,8316,9044};
 for(unsigned row=0;row<4;++row){
  const unsigned variant=row&1u;
  em27_cue.program=(int16_t)(4+(row&2u));
  check_program(registry,(int16_t)em27_bank,(int16_t)(4+row),
      3+row,11025,em27_attack_frames[row]);
  gh_game_mt_seed_0030f2b0(&random,variant?1:2);
  expected=random;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  uint32_t handle=0;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random)));
  if(variant)C(!gh_se_voice_detach_actor_002ce488(voices,&model.model)&&!model.model.sound_borrowers);
  const unsigned before=submissions;
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==em27_bank&&info.program==(int16_t)(4+row)&&info.sample_slot==3+row&&
    info.rate==11025&&info.adsr1==0x80ff&&info.adsr2==0x5fcb&&info.channel==42&&info.position_mode==2);
  C(submissions==before+1&&submitted[before].frames>em27_attack_frames[row]);
  printf("R105 stamp2 EM27 attack cue %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=5;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t fixed_attack=0;
 const unsigned before_fixed_attack=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&fixed_attack,&frontier)&&fixed_attack&&!frontier&&
   !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info fixed_attack_info;
 C(!gh_se_voice_query(voices,fixed_attack,&fixed_attack_info)&&!fixed_attack_info.pending&&
   fixed_attack_info.native_voice&&fixed_attack_info.bank==em27_bank&&fixed_attack_info.program==5&&
   fixed_attack_info.sample_slot==4&&fixed_attack_info.rate==11025&&fixed_attack_info.adsr2==0x5fcb&&
   submissions==before_fixed_attack+1&&submitted[before_fixed_attack].frames>em27_attack_frames[1]);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 em27_cue.bank=0;
 const int16_t em27_core_attack[]={0x83,0x84,0x85,0x87};
 for(unsigned cue=0;cue<sizeof(em27_core_attack)/sizeof(em27_core_attack[0]);cue++){
  em27_cue.program=em27_core_attack[cue];
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  expected=random;
  uint32_t handle=0;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier&&
    !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.bank==0&&info.program==em27_cue.program&&
    info.sample_slot==(uint32_t)(info.program-0x2d)&&info.native_voice&&info.rate==16000&&
    info.adsr2==0x5fc0&&info.position_mode==2&&submissions==before+1&&submitted[before].frames);
  printf("R105 stamp2 CORE attack %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=0x8d;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t em27_turn=0;
 const unsigned em27_turn_before=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&em27_turn,&frontier)&&em27_turn&&!frontier&&
   !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info em27_turn_voice;
 C(!gh_se_voice_query(voices,em27_turn,&em27_turn_voice)&&em27_turn_voice.bank==0&&
   em27_turn_voice.program==0x8d&&em27_turn_voice.sample_slot==92&&em27_turn_voice.native_voice&&
   em27_turn_voice.rate==16000&&em27_turn_voice.adsr2==0x5fc0&&
   submissions==em27_turn_before+1&&submitted[em27_turn_before].frames);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));

 /* The authored R105 EM00 uses its original finite recovery cue after Retry. */
 {
 C(!gh_enemy_request_from_room_00294ca0(&r105_room,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
    &req,&spawn,&saved,&frontier)&&spawn&&!req.entry_number&&!req.appearance&&
    req.object_kind==0x202&&req.dependency_kind==0x200);
 C(!gh_enemy_se_resolve_002cb418(banks,req.dependency_kind,&resolved)&&resolved==1&&resolved==bank);
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
 memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
 store(enemy.view.bytes+0x5a8,1);
 memcpy(enemy.view.bytes+0x2f4,&(uint32_t){0x00016c00},4);
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 const gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=0x10};
 const unsigned before=submissions;
 uint32_t handle=0;
 expected=random;
 C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier&&
    !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.attached&&
    info.attached_model==&model.model&&info.attached_part==-1&&info.bank==1&&info.program==0x10&&
    info.sample_slot==em00_slots[2]&&info.rate==11025&&info.adsr2==0x5fcb);
 C(submissions==before+1&&submitted[before].frames>em00_frames[2]);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));
 puts("PASS R105 stamp0 EM00 phase1 recovery uses attached local program 10 and original slot 12");
 }

 /* Both original gate enemies select CORE AC/AD. */
 C(r105_room.active[8]==9);
 for(unsigned stamp=7;stamp<=8;++stamp){
  physical=0;
  while(physical<r105_room.active[8]&&r105_room.active[12+physical*24+0x13]!=stamp)++physical;
  C(physical<r105_room.active[8]);
  uint8_t *row=r105_room.active+12+physical*24;
  /* SetEm 2952D0 enables the dormant original placement before decoding it. */
  C((row[11]&0x80)&&!row[0x14]);
  row[11]&=0x7f;
  C(!gh_enemy_request_from_room_00294ca0(&r105_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==stamp&&
     req.object_kind==0x202&&req.dependency_kind==(stamp==7?0x200u:0x202u)&&!req.appearance);
  C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
  memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
  memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
  memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
  C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&original)&&original);
  memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
  store(enemy.view.bytes+0x5a8,1);
  const gh_motion_sound_request battle_step={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0xac};
  for(unsigned variant=0;variant<2;++variant){
   const int16_t program=(int16_t)(0xac+variant);
   const unsigned slot=101+variant;
   gh_sound_span descriptor,tail;
   gh_adpcm_pcm pcm={0};
   C(!gh_audio_sample_at(registry,0,slot,&descriptor,&tail)&&descriptor.size==16&&
     !gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==2044);
   gh_audio_pcm_release(&pcm);
   gh_game_mt_seed_0030f2b0(&random,variant?1:2);
   expected=random;
   uint32_t draw,handle=0;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&
      !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
   const unsigned before=submissions;
   C(!gh_actor_attached_sound_motion(&source,&battle_step,&handle,&frontier)&&handle&&!frontier&&
     !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==0&&info.program==program&&info.sample_slot==slot&&info.position_mode==2&&
     info.rate==14000&&info.adsr1==0x80ff&&info.adsr2==0x5fc0);
   C(submissions==before+1&&submitted[before].frames>2044&&(info.left_q14||info.right_q14));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
   printf("R105 stamp%u CORE footstep %02X slot %u PCM %zu\n",stamp,program,slot,submitted[before].frames);
  }
  C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));
 }
 C(!gh_game_room_pools_release(&r105_pools)&&!gh_scene_actors_reset_0012e800(&r105_tables));
 free(r105_data);
 work.room=0x100;

 size_t player_bytes;
 uint8_t *player_data=read_file(disc,"pl/pl00.dat",&player_bytes);
 gh_bundle player_bundle;
 gh_bundle_entry player_md,player_tm3;
 C(!gh_bundle_open(player_data,player_bytes,&player_bundle)&&
    !gh_bundle_find(&player_bundle,"MD",0,&player_md)&&
    !gh_bundle_find(&player_bundle,"TM3",0,&player_tm3));
 uint8_t player_raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view player;
 gh_actor_model player_model={0};
 C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player));
 memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
 memcpy(player.bytes+0x2f4,&(uint16_t){0x0601},2);
 memcpy(player.alias_f0,anchor,sizeof(anchor));
 store(player.bytes+0x5a8,1);
 C(!gh_actor_model_bind_packet_inputs(&player_model,heap,&fog)&&
    !gh_actor_model_initialize_00149738(&player_model,&player,&work,&pools,&player_md,&player_tm3,
        0,1,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 gh_motion_sound_request footing={.model=&player_model,.actor=&player,.bank=0,.program=0x8c};
 const unsigned footing_rooms[]={0x100,0x105,0x200};
 for(unsigned i=0;i<sizeof(footing_rooms)/sizeof(footing_rooms[0]);i++){
  work.room=footing_rooms[i];
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
     !gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  uint32_t footing_handle=0;
  const unsigned before_footing=submissions;
  C(!gh_actor_attached_sound_motion(&source,&footing,&footing_handle,&frontier)&&footing_handle&&!frontier);
  gh_voice_status footing_status=gh_se_voice_update(voices);
  if(footing_status)fprintf(stderr,"footing update %u frontier%08x\n",footing_status,gh_se_voice_frontier(voices));
  C(!footing_status);
  gh_se_voice_info footing_voice;
  C(!gh_se_voice_query(voices,footing_handle,&footing_voice)&&footing_voice.bank==0&&
     footing_voice.program==0x8c&&footing_voice.sample_slot==91&&footing_voice.rate==14000&&
     footing_voice.position_mode==2&&footing_voice.distance==3&&footing_voice.native_voice&&
     footing_voice.adsr2==0x5fc0&&submissions==before_footing+1&&submitted[before_footing].frames>14728);
  printf("R%03X Gene recovery cue 8C slot 91 PCM %zu\n",work.room,submitted[before_footing].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
 }
 C(!gh_actor_model_release(&player_model));
 free(player_data);
 C(!gh_enemy_se_banks_destroy(banks));
 gh_se_voice_destroy(voices);
 C(!gh_game_room_pools_release(&pools)&&!gh_task_threads_destroy(threads)&&!gh_heap_destroy(heap));
 C(!gh_scene_actors_reset_0012e800(&tables));
 gh_audio_registry_destroy(registry);
 gh_disc_close(disc);
 free(resource_bytes);
 free(room);
 puts("PASS actual R100 EM00/EM02/EM03 and R105 EM27 selector6B, selector15 attached cues, MT, and PCM commands");
 return 0;
}
