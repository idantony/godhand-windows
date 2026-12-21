#include "game_actor_sequence.h"
/* The call comes from the real R604 Move's own pending_sound. Each
 * isolated engine borrows the actual loaded registry/model and decodes PCM;
 * its native submissions use the device-free recorder below. */
/* Existing device-free recorder ABI, selected by build-native only for
 * this fixture. No XAudio2 device or master-volume operation is involved. */
static struct{unsigned plays,stops;size_t frames;uint64_t digest;}r604_record;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output*out,const gh_adpcm_pcm*pcm,uint32_t rate,float left,float right,uint32_t*handle){C(out&&pcm&&pcm->samples&&pcm->frames&&rate==48000&&left>=0&&right>=0);r604_record.plays++;r604_record.frames=pcm->frames;r604_record.digest=hash(pcm->samples,pcm->frames*sizeof(*pcm->samples));C(r604_record.digest);*handle=r604_record.plays;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output*out,uint32_t handle,int*active,uint64_t*played){C(out&&handle);*active=1;*played=1;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output*out,uint32_t handle){C(out&&handle);r604_record.stops++;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output*out,uint32_t handle,float left,float right){C(out&&handle&&left>=0&&right>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output*out,uint32_t handle,uint16_t target,uint16_t submitted){C(out&&handle&&target&&submitted);return GH_VOICE_UNSUPPORTED;}
static unsigned r604_jump_sound_checked;
static int r604_jump_sound_enabled;
static gh_disc*r604_jump_sound_disc;
static uint64_t r604_pcm_hash(const int16_t*p,size_t n){return hash(p,n*sizeof(*p));}
static void r604_check_jump_sound(gh_actor_attached_sound*actual,const gh_motion_sound_request*q)
{
 if(!r604_jump_sound_enabled||q->bank!=1||q->program!=6||r604_jump_sound_checked)return;
 gh_sequence_sound_proof proof;C(gh_actor_motion_sequence_sound_proof(q,&proof)&&proof.source_bank==1&&proof.source_program==6&&!proof.record_index);
 gh_actor_model*model=q->model;gh_enemy_entry*e=(gh_enemy_entry*)model->enemy_entry;gh_actor_motion*m=(gh_actor_motion*)model->motion_owner;
 C(gh_enemy225_is_r604_entry(&e->request,model->work->room)&&u32(model->root.bytes+0x2f4)==0x17500&&m->original_call.release_previous&&m->blend_frames==3);
 const gh_game_mt global=*actual->b.random;gh_audio_registry*registry=actual->b.scene->registry;
 gh_sound_span programs,sys,data,afd;C(!gh_audio_bank_views(registry,1,&programs,&sys,&data,&afd));
 for(unsigned selected=0;selected<2;selected++)for(unsigned trial=0;trial<9;trial++){
  gh_game_mt local=global;for(unsigned k=0;k<16;k++){gh_game_mt peek=local;uint32_t draw;C(!gh_game_mt_next_0030f348(&peek,&draw));if(draw%2==selected)break;local=peek;C(k!=15);}
  gh_se_mix mix;gh_se_voice_engine*voice;max_align_t unused_output;gh_actor_attached_sound source={0};
  C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voice));
  C(!gh_se_voice_bind_pitch_reference(voice,r604_jump_sound_disc));
  gh_actor_attached_sound_bindings binding=actual->b;binding.voices=voice;binding.random=&local;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,actual->scene_tables));
  uint8_t*actor=model->root.bytes;const uint32_t state=u32(actor+0x2f4),mode=u32(actor+0x16c4);const uint8_t release=m->original_call.release_previous;const int blend=m->blend_frames,call_blend=m->original_call.blend_frames;
  uint8_t*descriptor=(uint8_t*)programs.data+u32(programs.data+4)+(6+selected)*48;uint8_t saved[48];memcpy(saved,descriptor,48);
  if(trial==1)m->original_call.release_previous=0;
  if(trial==2){m->blend_frames=2;m->original_call.blend_frames=2;}
  if(trial==3)actor[0x2f6]=2;
  if(trial==4)w32(actor+0x16c4,1);
  if(trial==5)e->resource.source.generation++;
  if(trial==6)descriptor[0x20]=0xa5;
  if(trial==7)descriptor[0x10]=126;
  uint32_t handle=0,pc=0;gh_actor_motion_status result;
  if(trial==8){gh_motion_sound_request copy=*q;result=gh_actor_attached_sound_motion(&source,&copy,&handle,&pc);}
  else result=gh_actor_attached_sound_motion(&source,q,&handle,&pc);
  if(trial){C(result&& !handle);const gh_game_mt pause=local;const uint64_t actorhash=hash(actor,model->root.size);
   if(trial==8){gh_motion_sound_request copy=*q;C(gh_actor_attached_sound_motion(&source,&copy,&handle,&pc)&&!handle);}
   else C(gh_actor_attached_sound_motion(&source,q,&handle,&pc)&&!handle);
   C(!memcmp(&pause,&local,sizeof(local))&&actorhash==hash(actor,model->root.size));
  }else{
   C(!result&&handle);gh_se_voice_info info;C(!gh_se_voice_query(voice,handle,&info)&&info.pending&&!info.native_voice&&info.bank==1&&info.program==(int)(6+selected)&&info.sample_slot==5+selected&&info.rate==11025);
   gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,1,5+selected,&sample,&tail));gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames&&!raw.loop_frames);
   const size_t rawframes=raw.frames;const uint64_t rawhash=r604_pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
   const unsigned plays=r604_record.plays;
   e->resource.source.generation++;C(gh_se_voice_update(voice)==GH_VOICE_UNSUPPORTED&&!gh_se_voice_query(voice,handle,&info)&&info.pending&&!info.native_voice&&r604_record.plays==plays);e->resource.source.generation--;
   gh_voice_status updated=gh_se_voice_update(voice);C(!gh_se_voice_query(voice,handle,&info));
   if(updated){uint8_t wet=0;gh_voice_status reverb_status=gh_actor_sound_reverb_002cae10(&actual->b.scene->seh,info.source_position,&wet);fprintf(stderr,"R604 SOUND UPDATE e%d pc%X reverb%d wet%u pending%u native%u plays%u/%u\n",updated,gh_se_voice_frontier(voice),reverb_status,wet,info.pending,info.native_voice,r604_record.plays,plays);C(updated==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voice)==0x2ce588&&!gh_actor_sound_reverb_002cae10(&actual->b.scene->seh,info.source_position,&wet)&&wet==1&&info.pending&&!info.native_voice&&r604_record.plays==plays);fprintf(stderr,"R604 SOUND selected%u raw%zu/%016llX true-wet-frontier2CE588\n",6+selected,rawframes,(unsigned long long)rawhash);}
   else{const int16_t*pcm=NULL;size_t frames=0;gh_voice_status view=gh_se_voice_pcm_view(voice,handle,&pcm,&frames);fprintf(stderr,"R604 SOUND success pending%u native%u plays%u/%u view%d frames%zu digest%llX\n",info.pending,info.native_voice,r604_record.plays,plays,view,frames,(unsigned long long)r604_record.digest);C(gh_se_voice_pcm_view(voice,handle,&pcm,&frames)==GH_VOICE_BOUNDS&&info.native_voice&&!info.pending&&r604_record.plays==plays+1&&r604_record.frames&&r604_record.digest);fprintf(stderr,"R604 SOUND selected%u raw%zu/%016llX submitted%zu/%016llX\n",6+selected,rawframes,(unsigned long long)rawhash,r604_record.frames,(unsigned long long)r604_record.digest);}

  }
  m->original_call.release_previous=release;m->blend_frames=blend;m->original_call.blend_frames=call_blend;w32(actor+0x2f4,state);w32(actor+0x16c4,mode);if(trial==5)e->resource.source.generation--;memcpy(descriptor,saved,48);
  C(!gh_actor_attached_sound_abort(&source));gh_se_voice_destroy(voice);C(!memcmp(&global,actual->b.random,sizeof(global)));
 }
 r604_jump_sound_checked++;
}
