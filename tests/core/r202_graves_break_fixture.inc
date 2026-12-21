#include "game_om_fragments.h"
#include "audio_events.h"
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
/* Only record this fixture. OM309's separate item-benefit test uses
 * a real audio device and must continue through the platform backend. */
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_play(out,pcm,rate,left,right,handle);
 C(rate&&left>=0&&right>=0);return r202_record_pcm(out,pcm,(uint16_t)((uint64_t)rate*4096/48000),handle);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_play_stereo(out,pcm,rate,left,right,handle);
 return __wrap_gh_audio_output_play(out,pcm,rate,left,right,handle);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint16_t pitch,float left,float right,uint32_t *handle)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_play_q12(out,pcm,pitch,left,right,handle);
 C(pitch&&left>=0&&right>=0);return r202_record_pcm(out,pcm,pitch,handle);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out,uint32_t handle,int *active,uint64_t *played)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_active(out,handle,active,played);
 C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);*active=r202_pcm[handle-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out,uint32_t handle)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_stop(out,handle);
 C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);r202_pcm[handle-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *out,uint32_t handle,float left,float right)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_voice_gain(out,handle,left,right);
 C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&left>=0&&right>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *out,uint32_t handle,uint16_t target,uint16_t pitch)
{
 if(out!=(gh_audio_output*)&r202_audio_identity)return gh_audio_output_voice_pitch_ratio(out,handle,target,pitch);
 C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&target&&pitch);return GH_VOICE_OK;}


typedef struct{gh_audio_registry *registry;gh_sound_control control;gh_sound_scene scene;gh_se_voice_engine *voices;gh_actor_attached_sound adapter;gh_dvd_jobs dvd;gh_task_record32 records[4];gh_task_manager tasks;gh_task_threads *threads;const gh_bundle *room;gh_boot_work *work;gh_heap *heap;gh_effect_create_bindings effects;gh_effect_create_call effect;gh_game_scene_tables *tables;unsigned allow,effects_done,sounds;gh_game_mt after_sound;gh_game_mt *random;uint64_t collision_key;gh_collision_scroll_mutation scroll;}r202_grave_probe;
static void r202_grave_load(void *context,int32_t arg){r202_grave_probe *p=context;C(!arg&&!gh_sound_scene_initialize_002cabe8(&p->scene,p->room,p->work,&p->dvd,p->heap,p->threads));}
static gh_object_step_status r202_grave_effect(void *context,const gh_actor_model *model,const uint32_t position[3],uint32_t yaw,uint32_t *pc)
{r202_grave_probe *p=context;C(!yaw&&gh_om_fragment_break_factory(model)&&gh_om_is_grave_fragment(w(model->root.bytes+0x2fc)>>16));
 if(!p->effect.active||p->effect.complete)C(!gh_effect_create_om_grave_break_begin(&p->effect,model,position));
 gh_effect_create_bindings b=p->effects;b.model=model;if(!p->allow)b.storage.emitters=NULL;
 gh_effect_status e=gh_game_effect_create_00306528(&p->effect,&b);*pc=p->effect.frontier?p->effect.frontier:e?0x306528u:0;
 if(!e){C(p->effect.complete&&p->effect.count==5);++p->effects_done;}return !e?GH_OBJSTEP_OK:e==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;}
static gh_actor_motion_status r202_grave_sound(void *context,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{r202_grave_probe *p=context;C(q->bank==2&&q->program==0x2e&&gh_om_fragment_break_factory(q->model));
 uint8_t row[48]={0};C(!gh_audio_get_program(p->registry,2,0x2e,0,row));fprintf(stderr,"R202 grave2:2E descriptor");for(unsigned i=0;i<12;++i)fprintf(stderr," %08X",w(row+i*4));fputc('\n',stderr);gh_sound_span sample={0},tail={0};C(!gh_audio_sample_at(p->registry,2,(unsigned)(row[4]|row[5]<<8),&sample,&tail));fprintf(stderr,"R202 grave sample %08X %08X %08X %08X\n",w(sample.data),w(sample.data+4),w(sample.data+8),w(sample.data+12));
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;memcpy(p->control.listener_position_c0,listener,16);
 const gh_actor_motion_status status=gh_actor_attached_sound_motion(&p->adapter,q,handle,pc);if(status){fprintf(stderr,"R202 grave actual sound frontier%X e%u\n",*pc,status);return status;}
 C(*handle&&!gh_se_voice_update(p->voices));gh_se_voice_info info={0};C(!gh_se_voice_query(p->voices,*handle,&info)&&info.native_voice&&!info.pending);++p->sounds;p->after_sound=*p->random;return GH_ACTOR_MOTION_OK;}
static gh_object_step_status r202_grave_collision(void *context,uint64_t key,uint32_t *pc){r202_grave_probe *p=context;C(key==p->collision_key);uint32_t changed=0;gh_scene_table_status e=gh_collision_scroll_set_key_enabled_001331b8(p->tables,&p->scroll,key,0,&changed);*pc=e?0x1331b8:0;return e?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static gh_object_step_status r202_grave_remove(void *context,gh_actor_model *model,uint32_t *pc){r202_grave_probe *p=context;gh_voice_status e=gh_se_voice_detach_actor_002ce488(p->voices,model);*pc=e?0x2ce488:0;return e?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static uint32_t r202_grave_clock(void *context){return ++*(uint32_t*)context;}
static void check_r202_graves_break(gh_disc *disc,const uint8_t *elf,size_t elf_size,gh_om_factory *factory,
 const gh_bundle *room,gh_object_opacity_environment *env,gh_om_frame_runtime runtime,gh_effect_release_bindings storage,gh_game_scene_tables *tables,gh_game_pl_camera *camera)
{
 r202_pcm_count=0;memset(r202_pcm,0,sizeof(r202_pcm));r202_grave_probe p={.room=room,.work=(gh_boot_work*)factory->bindings.work,.heap=factory->bindings.initializer->packet_heap,.tables=tables};
 p.work->canonical_rate574=1;gh_dvd_jobs_init(&p.dvd,disc);C(!gh_audio_registry_create(&p.registry)&&!gh_audio_startup_load(p.registry,disc)&&!gh_sound_control_from_startup(&p.control,disc,p.registry)&&!gh_sound_scene_from_startup(&p.scene,&p.control,p.registry));
 p.tasks=(gh_task_manager){.records=p.records,.capacity=4,.count=4,.current_index=-1};C(!gh_task_threads_create(&p.tasks,&p.threads));int32_t slot=-1;C(!gh_task_threads_start(p.threads,2,r202_grave_load,&p,0,&slot));for(unsigned n=0;!p.scene.ready&&n<64;++n)C(!gh_tasks_run_matching_002d52a0(&p.tasks).status&&!gh_dvd_pump(&p.dvd));C(p.scene.ready);
 gh_se_mix mix={0};C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(p.registry,(gh_audio_output*)&r202_audio_identity,&mix,&p.voices)&&!gh_se_voice_bind_pitch_reference(p.voices,disc));
 const gh_actor_attached_sound_bindings sound={p.voices,&p.control,&p.scene,p.work,&runtime.init->random};C(!gh_actor_attached_sound_bind(&p.adapter,&sound)&&!gh_actor_attached_sound_bind_scene_tables(&p.adapter,tables));
 gh_camera_envelope envelope={0};uint32_t pc=0;C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));p.effects=(gh_effect_create_bindings){.storage=storage,.work=p.work,.random=&runtime.init->random,.atan_coeff=envelope.atan_coeff};gh_effects_frame_globals globals={0};uint32_t ratio=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_effects_frame_set_speed_00292f38(&globals,runtime.init,&ratio,0x3f800000));p.random=&runtime.init->random;runtime.fragment_atan_coeff=envelope.atan_coeff;runtime.context=&p;runtime.break_effect=r202_grave_effect;runtime.break_sound=r202_grave_sound;runtime.break_collision=r202_grave_collision;runtime.remove_sound=r202_grave_remove;
 for(unsigned i=0;i<factory->count;++i){gh_om_object *o=factory->objects+i;C(gh_om_is_grave_fragment(o->source.type));uint8_t *raw=o->view.bytes;raw[0x2f4]=2;p.collision_key=(uint64_t)w(raw+0x544)<<32|w(raw+0x540);p.allow=0;p.effect=(gh_effect_create_call){0};
  gh_om303_state *initial=(gh_om303_state*)o->initialization;gh_actor_model *model=&initial->common.model;
  gh_effect_create_call denied={0};uint32_t position[3];memcpy(position,o->view.alias_f0,12);gh_actor_model copied=*model;
  C(gh_effect_create_om_grave_break_begin(&denied,&copied,position)==GH_EFFECT_UNSUPPORTED&&!denied.active);
  position[0]^=1;C(gh_effect_create_om_grave_break_begin(&denied,model,position)==GH_EFFECT_UNSUPPORTED&&!denied.active);position[0]^=1;
  raw[0x2f4]=1;C(gh_effect_create_om_grave_break_begin(&denied,model,position)==GH_EFFECT_UNSUPPORTED&&!denied.active);raw[0x2f4]=2;
  raw[0x5ec]^=1;C(gh_effect_create_om_grave_break_begin(&denied,model,position)==GH_EFFECT_UNSUPPORTED&&!denied.active);raw[0x5ec]^=1;
  o->resource.source.generation++;C(gh_effect_create_om_grave_break_begin(&denied,model,position)==GH_EFFECT_UNSUPPORTED&&!denied.active);o->resource.source.generation--;
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,env));gh_object_move_request q={.handle=o->handle,.original_entry=gh_om_fragment_profile_for(o->source.type)->move,.actor=o->view};
  gh_object_step_status first=gh_om_frame_move(&frame,factory,&q,p.work,GH_STATIC_BINARY32_REFERENCE,&pc);fprintf(stderr,"R202 grave first kind%X e%u pc%X stage%u special%u effectpc%X estcount%u\n",o->source.type,first,pc,frame.phase,frame.special_phase,p.effect.frontier,p.effect.count);C(first!=GH_OBJSTEP_OK&&pc==0x306528&&!frame.special_phase);const gh_game_mt blocked=runtime.init->random;
  C(gh_om_frame_move(&frame,factory,&q,p.work,GH_STATIC_BINARY32_REFERENCE,&pc )==first&&pc==0x306528&&!memcmp(&blocked,&runtime.init->random,sizeof(blocked)));p.allow=1;
  gh_object_step_status status=gh_om_frame_move(&frame,factory,&q,p.work,GH_STATIC_BINARY32_REFERENCE,&pc);fprintf(stderr,"R202 grave%X resumed status%u pc%X phase%u special%u\n",o->source.type,status,pc,frame.phase,frame.special_phase);C(!status&&frame.complete&&raw[0x2f5]==1&&raw[0x60e]==29);
  gh_game_mt expected=p.after_sound;uint32_t draw=0;gh_om303_state *grave=(gh_om303_state*)o->initialization;
  const unsigned count=grave->common.model.part_count<raw[0x60c]?grave->common.model.part_count:raw[0x60c];
  for(unsigned n=0;n<count*6;n++)C(!gh_game_mt_next_0030f348(&expected,&draw));C(!memcmp(&expected,&runtime.init->random,sizeof(expected)));
  for(unsigned n=0;n<count;n++)C(grave->segments[n*0x60+0x54]==1);
  for(unsigned tick=1;tick<=46;tick++){C(!gh_om_frame_next_call(&frame));
   status=gh_om_frame_move(&frame,factory,&q,p.work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(status)fprintf(stderr,"R202 grave%X tick%u status%u pc%X phase%u special%u\n",o->source.type,tick,status,pc,frame.phase,frame.special_phase);
   C(!status&&frame.complete&&!gh_se_voice_update(p.voices));
  }
  C(raw[0x2f4]==3&&(w(raw+0x250)&0x80000002u)==0x80000002u&&p.sounds==i+1&&p.effects_done==i+1);
  fprintf(stderr,"R202 grave%X parts%u nativePCM%u complete break/fade/remove\n",o->source.type,count,r202_pcm_count);
 }
 gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame fx_frame={0};
 const gh_effects_frame_bindings fx={.storage=storage,.work=p.work,.init=runtime.init,.current_player=env->current_player,
  .globals=&globals,.profile=&profile,.clock=r202_grave_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,
  .policy=GH_STATIC_BINARY32_REFERENCE,.camera=camera,.actors=tables};
 fprintf(stderr,"R202 FX flags %X emittermask%X espMask%X\n",w((const uint8_t*)p.work+0x5d8),w(storage.emitters+0x26000),w(storage.esp+0x100000));
 gh_effect_status fx_status=GH_EFFECT_OK;unsigned fx_ticks=0;
 for(;fx_ticks<180;++fx_ticks){fx_status=gh_game_effects_frame_update_0030f228(&fx_frame,&fx);if(fx_status)break;}
 fprintf(stderr,"R202 CORE17 FXFrame tick%u status%u pc%X stage%u emitter%u esp%u\n",fx_ticks,fx_status,fx_frame.frontier,fx_frame.stage,fx_frame.emitter_index,fx_frame.esp_index);
 C(fx_status==GH_EFFECT_UNSUPPORTED&&fx_frame.frontier==0x2f1d58&&fx_ticks==0);
 const gh_game_mt paused=runtime.init->random;
 C(gh_game_effects_frame_update_0030f228(&fx_frame,&fx)==fx_status&&fx_frame.frontier==0x2f1d58&&!memcmp(&paused,&runtime.init->random,sizeof(paused)));
 C(!gh_actor_attached_sound_abort(&p.adapter)&&!gh_task_threads_destroy(p.threads));gh_se_voice_destroy(p.voices);gh_audio_registry_destroy(p.registry);C(!gh_collision_scroll_mutation_release(&p.scroll));
}
