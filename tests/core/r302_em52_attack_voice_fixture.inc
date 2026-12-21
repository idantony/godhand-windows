#if defined(GH_TEST_R302_ATTACK_VOICE) || defined(GH_TEST_R302_DEATH_PCM)
#include "game_actor_attached_sound.h"
#include "game_actor_sequence.h"
#include "enemy_se_banks.h"
static struct {unsigned plays,live;uint64_t hash;size_t frames;} em52_pcm;
static max_align_t em52_audio_identity;
static gh_voice_status em52_record(const gh_adpcm_pcm *p,uint32_t *handle)
{
 C(p&&p->samples&&p->frames&&!p->loop_frames);uint64_t h=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<p->frames;i++){uint16_t n=(uint16_t)p->samples[i];nonzero+=n!=0;h=(h^(n&255))*UINT64_C(1099511628211);h=(h^(n>>8))*UINT64_C(1099511628211);}
 C(nonzero);em52_pcm.plays++;em52_pcm.live=1;em52_pcm.hash=h;em52_pcm.frames=p->frames;*handle=em52_pcm.plays;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,float l,float r,uint32_t *handle){C(o==(gh_audio_output*)&em52_audio_identity&&rate&&l>=0&&r>=0);return em52_record(p,handle);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,float l,float r,uint32_t *handle){return __wrap_gh_audio_output_play(o,p,rate,l,r,handle);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *o,const gh_adpcm_pcm *p,uint16_t pitch,float l,float r,uint32_t *handle){return __wrap_gh_audio_output_play(o,p,pitch,l,r,handle);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *o,uint32_t h,int *active,uint64_t *played){C(o==(gh_audio_output*)&em52_audio_identity&&h);*active=em52_pcm.live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *o,uint32_t h){C(o==(gh_audio_output*)&em52_audio_identity&&h);em52_pcm.live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&em52_audio_identity&&h&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *o,uint32_t h,uint16_t target,uint16_t submitted){C(o==(gh_audio_output*)&em52_audio_identity&&h&&target&&submitted);return GH_VOICE_OK;}
typedef struct {gh_audio_registry *registry;gh_se_voice_engine *voices;gh_sound_control control;gh_enemy_se_banks *banks;gh_game_scene_tables *tables;gh_game_mt *random;gh_dvd_jobs dvd;int32_t bank;unsigned calls,draws;uint32_t handle;} em52_voice_rig;
static gh_voice_status em52_probe(void *opaque,const float position[4],int update,gh_se_attached_environment *env,uint32_t *pc)
{
 em52_voice_rig *r=opaque;(void)position;(void)update;*pc=0;
 *env=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.gain68_bits=0x3f800000,.gain68_known=1,.se_level_q8=0x5a00,.scene_tables=r->tables,.sound_flags_ac=&r->control.flags_ac,.sound_flags_b0=&r->control.flags_b0,
 .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000}};
#ifdef GH_TEST_R302_DEATH_PCM
 float near_pos[4]={position[0],position[1]+0.5f,position[2],1};
 memcpy(env->listener_position_c0,near_pos,sizeof(near_pos));
#endif
 return GH_VOICE_OK;
}
static gh_voice_status em52_random(void *opaque,uint32_t *out,uint32_t *pc)
{em52_voice_rig *r=opaque;*pc=0;r->draws++;return gh_game_mt_next_0030f348(r->random,out)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}
static void em52_rig_open(em52_voice_rig *rig,gh_disc *disc,gh_enemy_actor *enemy,gh_game_scene_tables *tables,gh_heap *heap)
{
 *rig=(em52_voice_rig){.tables=tables,.random=&enemy->entry.b.init->random};memset(&em52_pcm,0,sizeof(em52_pcm));gh_dvd_jobs_init(&rig->dvd,disc);
 C(!gh_audio_registry_create(&rig->registry)&&!gh_audio_startup_load(rig->registry,disc)&&!gh_sound_control_from_startup(&rig->control,disc,rig->registry));
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(rig->registry,(gh_audio_output*)&em52_audio_identity,&mix,&rig->voices)&&!gh_se_voice_bind_pitch_reference(rig->voices,disc));
 gh_enemy_se_bindings binding={.control=&rig->control,.registry=rig->registry,.disc=disc,.dvd=&rig->dvd,.default_heap=heap,.room_heap=heap,.voices=rig->voices};
 C(!gh_enemy_se_banks_from_startup(&binding,&rig->banks));gh_boot_work loading=*enemy->entry.b.work;put((uint8_t*)&loading+0x5e4,0);int ready=0;
 C(!gh_enemy_se_request_002cb278(rig->banks,&loading,0x252,&rig->bank)&&rig->bank>0);
 for(unsigned i=0;i<32&&!ready;i++)C(!gh_dvd_pump(&rig->dvd)&&!gh_enemy_se_banks_update_002cf440(rig->banks)&&!gh_enemy_se_ready_002cb778(rig->banks,rig->bank,&ready));C(ready&&rig->bank==1);
}
#endif
#ifdef GH_TEST_R302_ATTACK_VOICE
static gh_actor_motion_status em52_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 em52_voice_rig *r=opaque;gh_sequence_sound_proof proof;C(gh_actor_motion_sequence_sound_proof(q,&proof)&&proof.source_bank==1&&(q->program==4||q->program==6)&&!q->part);
 if(!r->calls){gh_motion_sound_request copy=*q;uint32_t refused=0;
  C(gh_se_voice_request_attached_sequence_resolved(r->voices,r,&copy,q->model,-1,(int16_t)r->bank,q->program,0,0,em52_probe,r,em52_random,r,&refused,&copy,r->banks)==GH_VOICE_UNSUPPORTED&&!refused);
  C(!gh_se_voice_abort_attached_owner(r->voices,r));
  gh_sound_span programs,sys,samples,afd;C(!gh_audio_bank_views(r->registry,(int16_t)r->bank,&programs,&sys,&samples,&afd));
  const uint32_t table=word(programs.data+4);gh_actor_motion *motion=(gh_actor_motion*)q->sequence_owner;
  for(unsigned bad=0;bad<4;bad++){
   const gh_game_mt mt=*r->random;uint32_t old_blend=motion->blend_frames;size_t old_offset=motion->motion.offset;
   uint8_t ages[3];uint32_t rates[3];for(unsigned i=0;i<3;i++){ages[i]=programs.data[table+(4+i)*48+34];rates[i]=word(sys.data+(4+i)*16+4);}
   if(bad==0){motion->blend_frames=9;motion->original_call.blend_frames=9;}
   if(bad==1){motion->motion.offset+=16;motion->original_call.motion_offset+=16;}
   if(bad==2)for(unsigned i=0;i<3;i++)((uint8_t*)programs.data)[table+(4+i)*48+34]=2;
   if(bad==3)for(unsigned i=0;i<3;i++)put((uint8_t*)sys.data+(4+i)*16+4,11026);
   C(gh_se_voice_request_attached_sequence_resolved(r->voices,r,q,q->model,-1,(int16_t)r->bank,q->program,0,0,em52_probe,r,em52_random,r,&refused,q,r->banks)!=GH_VOICE_OK&&!refused&&!em52_pcm.plays);
   C(!gh_se_voice_abort_attached_owner(r->voices,r));motion->blend_frames=old_blend;motion->original_call.blend_frames=old_blend;motion->motion.offset=old_offset;motion->original_call.motion_offset=old_offset;
   for(unsigned i=0;i<3;i++){((uint8_t*)programs.data)[table+(4+i)*48+34]=ages[i];put((uint8_t*)sys.data+(4+i)*16+4,rates[i]);}
   *r->random=mt;
  }
  r->draws=0;
 }
 gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(r->voices,r,q,q->model,-1,(int16_t)r->bank,q->program,0,0,em52_probe,r,em52_random,r,handle,q,r->banks);
 fprintf(stderr,"EM52_VOICE birth status%d pc%X requested%d handle%u draws%u\n",status,gh_se_voice_frontier(r->voices),q->program,*handle,r->draws);
 if(status){*pc=gh_se_voice_frontier(r->voices);return GH_ACTOR_MOTION_UNSUPPORTED;}r->handle=*handle;r->calls++;return GH_ACTOR_MOTION_OK;
}
static void em52_voice_resume(gh_disc *disc,gh_enemy202_move *move,gh_enemy_actor *enemy,const gh_title_player_view *player,const uint8_t *elf,size_t elf_bytes,gh_game_scene_tables *tables,gh_heap *heap)
{
 em52_voice_rig r;em52_rig_open(&r,disc,enemy,tables,heap);
 gh_enemy_se_banks *prior=enemy->entry.b.banks;enemy->entry.b.banks=r.banks;enemy->b.entry.banks=r.banks;
 gh_actor_motion *m=&enemy->motion.motion;m->b.sound=em52_sound;m->b.sound_context=&r;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(move,enemy,player,elf,elf_bytes);
 fprintf(stderr,"EM52_VOICE resume status%d pc%X calls%u state%X\n",status,move->frontier,r.calls,word(enemy->entry.object.view.bytes+0x2f4));
 C(!status&&move->original_returned&&r.calls==1&&r.handle&&!em52_pcm.plays);
 gh_se_voice_info info;C(!gh_se_voice_query(r.voices,r.handle,&info)&&info.pending&&info.bank==r.bank&&info.program>=4&&info.program<=6&&info.attached_model==&enemy->entry.initialize.model.model);
 const gh_game_mt mt=*r.random;enemy->entry.resource.source.generation++;
 C(gh_se_voice_update(r.voices)!=GH_VOICE_OK&&!em52_pcm.plays);enemy->entry.resource.source.generation--;
 C(!gh_se_voice_update(r.voices)&&em52_pcm.plays==1&&!memcmp(&mt,r.random,sizeof(mt)));
 static const size_t frames[]={13025,16040,24120};
 static const uint64_t hashes[]={UINT64_C(0x5B61C39EBBB25688),UINT64_C(0x05AEEFAC4BFC322F),UINT64_C(0x19C9EFDED4E64D13)};
 C(em52_pcm.frames==frames[info.program-4]&&em52_pcm.hash==hashes[info.program-4]);
 fprintf(stderr,"EM52_VOICE PCM program%d frames%zu hash%016llX\n",info.program,em52_pcm.frames,(unsigned long long)em52_pcm.hash);
 C(!gh_se_voice_abort_attached_owner(r.voices,&r)&&!enemy->entry.initialize.model.model.sound_borrowers);
 m->b.sound=NULL;m->b.sound_context=NULL;enemy->entry.b.banks=prior;enemy->b.entry.banks=prior;
 C(!gh_enemy_se_banks_destroy(r.banks));gh_se_voice_destroy(r.voices);gh_audio_registry_destroy(r.registry);
}
#endif
