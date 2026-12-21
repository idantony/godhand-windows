#include "game_actor_attached_sound.h"
#include "game_actor_sequence.h"
#include "enemy_se_banks.h"
typedef struct{uint64_t hash;size_t frames,loop_first,loop_frames;uint16_t pitch;int live;} r202_pcm_record;
static r202_pcm_record r202_pcm[64];static unsigned r202_pcm_count;static max_align_t r202_audio_identity;
static gh_voice_status r202_record_pcm(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint16_t pitch,uint32_t *handle)
{
 C(out==(gh_audio_output*)&r202_audio_identity&&pcm&&pcm->samples&&pcm->frames&&r202_pcm_count<64);
 uint64_t digest=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<pcm->frames;++i){const uint16_t sample=(uint16_t)pcm->samples[i];nonzero+=sample!=0;
  digest=(digest^(sample&255u))*UINT64_C(1099511628211);digest=(digest^(sample>>8))*UINT64_C(1099511628211);}
 C(nonzero);r202_pcm[r202_pcm_count]=(r202_pcm_record){digest,pcm->frames,pcm->loop_first,pcm->loop_frames,pitch,1};*handle=++r202_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{C(rate&&left>=0&&right>=0);return r202_record_pcm(out,pcm,(uint16_t)((uint64_t)rate*4096/48000),handle);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{return __wrap_gh_audio_output_play(out,pcm,rate,left,right,handle);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint16_t pitch,float left,float right,uint32_t *handle)
{C(pitch&&left>=0&&right>=0);return r202_record_pcm(out,pcm,pitch,handle);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out,uint32_t handle,int *active,uint64_t *played)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);*active=r202_pcm[handle-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out,uint32_t handle)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);r202_pcm[handle-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *out,uint32_t handle,float left,float right)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&left>=0&&right>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *out,uint32_t handle,uint16_t target,uint16_t pitch)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&target&&pitch);return GH_VOICE_OK;}

static int r202_melee_pcm_enabled;
static gh_actor_motion_status r202_melee_no_bank(void *,const gh_motion_sound_request *,uint32_t *,uint32_t *);
static gh_disc *r202_next_disc;static const gh_bundle *r202_next_bundle;
static gh_se_voice_engine *r202_next_voices;static gh_sound_scene r202_next_scene;
static gh_actor_attached_sound r202_next_adapter;static gh_task_record32 r202_next_records[4];
static gh_task_manager r202_next_manager;static gh_task_threads *r202_next_threads;
static gh_enemy_actor_bindings r202_next_bindings;
static void r202_next_load(void *unused,int32_t argument)
{(void)unused;C(!argument&&!gh_sound_scene_initialize_002cabe8(&r202_next_scene,r202_next_bundle,r202_next_bindings.entry.work,&r202_melee_dvd,r202_next_bindings.entry.room_heap,r202_next_threads));}
static void r202_next_audio(const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 C(!r202_next_voices);r202_next_bindings=*b;r202_pcm_count=0;memset(r202_pcm,0,sizeof(r202_pcm));r202_next_scene=(gh_sound_scene){0};r202_next_adapter=(gh_actor_attached_sound){0};memset(r202_next_records,0,sizeof(r202_next_records));
 C(!gh_sound_scene_from_startup(&r202_next_scene,&r202_melee_control,r202_melee_registry));
 r202_next_manager=(gh_task_manager){.records=r202_next_records,.capacity=4,.count=4,.current_index=-1};C(!gh_task_threads_create(&r202_next_manager,&r202_next_threads));int32_t slot=-1;
 C(!gh_task_threads_start(r202_next_threads,2,r202_next_load,NULL,0,&slot));
 for(unsigned n=0;!r202_next_scene.ready&&n<64;++n)C(!gh_tasks_run_matching_002d52a0(&r202_next_manager).status&&!gh_dvd_pump(&r202_melee_dvd));C(r202_next_scene.ready);
 gh_se_mix mix={0};C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(r202_melee_registry,(gh_audio_output*)&r202_audio_identity,&mix,&r202_next_voices)&&!gh_se_voice_bind_pitch_reference(r202_next_voices,r202_next_disc)&&!gh_se_voice_bind_external_adx(r202_next_voices,r202_next_disc,&r202_melee_control,elf,elf_size));
 const gh_actor_attached_sound_bindings sound={r202_next_voices,&r202_melee_control,&r202_next_scene,b->entry.work,&b->entry.init->random};C(!gh_actor_attached_sound_bind(&r202_next_adapter,&sound)&&!gh_actor_attached_sound_bind_scene_tables(&r202_next_adapter,b->actors));
}
static gh_actor_motion_status r202_next_core(const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(r202_melee_control.listener_position_c0,listener,16);
 const gh_game_mt before=r202_next_bindings.entry.init->random;gh_motion_sound_request copy=*q;uint32_t denied=0;
 C(gh_actor_attached_sound_motion(&r202_next_adapter,&copy,&denied,pc)&&!denied&&!memcmp(&before,&r202_next_bindings.entry.init->random,sizeof(before)));
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);
 fprintf(stderr,"R202 real CORE%X request status%u pc%X handle%u\n",(unsigned)(uint16_t)q->program,status,*pc,*handle);if(status)return status;
 const gh_voice_status update=gh_se_voice_update(r202_next_voices);fprintf(stderr,"R202 real CORE%X update%u pc%X PCM%u\n",(unsigned)(uint16_t)q->program,update,gh_se_voice_frontier(r202_next_voices),r202_pcm_count);C(!update);
 gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,*handle,&info)&&!info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count);
 C(q->program==0x85&&r202_pcm[info.native_voice-1].frames==16432&&r202_pcm[info.native_voice-1].hash==UINT64_C(0x7D55FE8CA8A2E89B));
 fprintf(stderr,"R202 real CORE%X frames%zu hash%016llX\n",(unsigned)(uint16_t)q->program,r202_pcm[info.native_voice-1].frames,(unsigned long long)r202_pcm[info.native_voice-1].hash);return GH_ACTOR_MOTION_OK;
}
static void r202_melee_next_audio_close(void)
{if(!r202_next_voices)return;C(!gh_actor_attached_sound_abort(&r202_next_adapter));gh_se_voice_destroy(r202_next_voices);r202_next_voices=NULL;C(!gh_task_threads_destroy(r202_next_threads));r202_next_threads=NULL;}
static gh_effect_release_bindings r202_next_release_storage;
static gh_actor_motion_status r202_melee_next_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{unsigned slot=0;gh_effect_status s=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);return !s?GH_ACTOR_MOTION_OK:GH_ACTOR_MOTION_UNSUPPORTED;}
static void r202_melee_tail_probe(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size,unsigned action,size_t row)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;float xyz[3];gh_enemy202_move move={0};
 /* Controlled inputs, not a continuous replay: each probe uses actual C1/
  * release, then supplies 430==41C as an already-sounded SEQ cursor. This
  * covers AT/finish only and makes no claim about prior audio or FX. */

 r202_next_release_storage=impact.storage;motion->b.effect=r202_melee_next_release;motion->b.context=&r202_next_release_storage;
 const size_t mo=motion->motion.offset,so=motion->sequence_offset;
 const uint8_t *seq=enemy->entry.resource.bytes+so;
 const unsigned intervals=r202_opening_half(seq+0x12);const size_t it=r202_opening_half(seq+0x10);
 unsigned sampled=0;
 for(unsigned n=0;n<=intervals;++n){
  unsigned at=motion->motion.frames-1,expect=0;
  if(n<intervals){const uint8_t *r=seq+it+n*8;expect=r202_opening_half(r+4);if(!(expect&3u))continue;
   const unsigned first=r202_opening_half(r),last=r202_opening_half(r+2);int found=0;
   for(unsigned tick=first;tick<last;++tick){int sound=0;for(unsigned j=0;j<r202_opening_half(seq+14);++j)
     sound|=r202_opening_half(seq+r202_opening_half(seq+12)+j*12)==tick;
    if(!sound){at=tick;found=1;break;}}
   if(!found)at=first; /* Supplied already-processed sound cursor below. */
  }
  put(raw+0x2f4,(action<<8)|0x10000);raw[0x17c3]=0;
  gh_actor_motion_call fresh={0};gh_actor_motion_status c1=gh_actor_motion_call_open_parameters_002a8578(&fresh,motion,&motion->b,mo,so,0,10,0,1);if(!c1)c1=gh_actor_motion_call_step_002a8578(&fresh);fprintf(stderr,"controlled C1 %u pc%X phase%u complete%u\n",c1,fresh.frontier,fresh.stage,fresh.complete);C(!c1&&fresh.complete);
  C(gh_actor_motion_bound_r202_melee(motion,action));
  const float time=(float)at,previous=time,one=1.0f;memcpy(raw+0x430,&time,4);memcpy(raw+0x41c,&previous,4);memcpy(raw+0x3a8,&one,4);memcpy(raw+0x440,&one,4);
  memcpy(xyz,enemy->entry.object.view.alias_f0,12);xyz[2]+=3;memcpy(player->alias_f0,xyz,12);memcpy(player->bytes+0x630,xyz,12);memcpy(raw+0x16a0,xyz,12);
  move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&impact));
  const gh_actor_motion_status tail=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  fprintf(stderr,"R202 controlled action%X row%zX at%u flags%X expected%X status%u pc%X stage%u mode%X\n",action,row,at,r202_opening_half(raw+0x3ac),expect,tail,move.frontier,move.substate67_stage,word(raw+0x2f4));
  C(!tail&&move.original_returned);
  if(n<intervals){C((r202_opening_half(raw+0x3ac)&3u)==(expect&3u));++sampled;const gh_hitarea_object *give=&enemy->hitareas.units[4];
   C(word(give->bytes+0x4c)==(action==0x15?60u:(expect&2u?40u:30u))&&r202_opening_half(give->bytes+0x46)==(action==0x15?0x3eu:(expect&2u?0x3eu:0x3du))&&word(give->bytes+0x40)==1&&r202_opening_half(give->bytes+0x44)==0x28);
   fprintf(stderr,"R202 controlled Give power%u kind%X target%u cue%X\n",word(give->bytes+0x4c),r202_opening_half(give->bytes+0x46),word(give->bytes+0x40),r202_opening_half(give->bytes+0x44));
  }else C(move.state71_exit&&word(raw+0x2f4)!=(action<<8|0x10000));
 }
 C(sampled);fprintf(stderr,"PASS controlled tail %u active authored intervals plus actual terminal sample\n",sampled);

}
static void verify_r202_melee_core85(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 r202_next_audio(b,elf,elf_size);
 static const unsigned seeds[]={0,1,3,5,0};const unsigned action=r202_melee_case==4?0x16:0x15;
 static const size_t expected_rows[]={0x1974,0x19d0,0x19e0,0x924,0x19bc};
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;put(raw+0x2f4,action<<8);raw[0x17c3]=0;
 float xyz[3];memcpy(xyz,enemy->entry.object.view.alias_f0,12);xyz[2]+=3;memcpy(player->alias_f0,xyz,12);memcpy(player->bytes+0x630,xyz,12);memcpy(raw+0x16a0,xyz,12);put(raw+0x104,0);
 gh_game_mt_seed_0030f2b0(&b->entry.init->random,seeds[r202_melee_case]);motion->b.sound=r202_melee_no_bank;motion->b.sound_context=NULL;
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;
 unsigned frames=0,active_at=0;gh_actor_motion_status status=0;gh_enemy202_move move={0};
 for(;frames<100;++frames){
  if(frames)move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&impact));
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if((word(raw+0x2f4)&0xffffu)!=(action<<8))break;
  C(gh_actor_motion_bound_r202_melee(motion,action)&&motion->motion.offset==word(enemy->entry.resource.bytes+expected_rows[r202_melee_case])&&
    motion->original_call.release_previous&&motion->original_call.blend_frames==10&&!motion->original_call.flags&&!motion->original_call.start_frame_bits);
  if(action==0x15)C(word(raw+0x1874)==60&&word(raw+0x1878)==(r202_melee_case==3?0x3c:0x3e)&&word(raw+0x187c)==1&&r202_opening_half(raw+0x1880)==0x28);
  else C(word(raw+0x1874)==30&&word(raw+0x1878)==0x3d&&word(raw+0x1888)==40&&word(raw+0x188c)==0x3e&&word(raw+0x5f0)<=70);
  if(status)break;C(move.original_returned);if(!word(raw+0x2f4))break;
  if(r202_opening_half(raw+0x3ac)&3u){const gh_hitarea_object *give=&enemy->hitareas.units[4];
   C(word(give->bytes+0x4c)==60&&r202_opening_half(give->bytes+0x46)==0x3c&&word(give->bytes+0x40)==1&&r202_opening_half(give->bytes+0x44)==0x28);++active_at;}
 }
 C(frames==70&&!status&&word(raw+0x2f4)==0x800&&move.original_returned&&move.state71_exit&&active_at==3&&r202_pcm_count==1);C(!gh_actor_attached_sound_abort(&r202_next_adapter));fprintf(stderr,"PASS continuous R202924 %uMoves AT%u CORE85 realPCM%u\n",frames+1,active_at,r202_pcm_count);return;
}
