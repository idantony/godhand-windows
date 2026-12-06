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
 *env=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,
  .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000}};
 return GH_VOICE_OK;
}
typedef struct {
 int16_t bank, program;
 const char *asset;
 unsigned slot, sample_offset, rate;
} recovery_cue;

static void verify_recovery_voice(gh_enemy_ems_live *live,gh_disc *disc,const recovery_cue *cue,
 uint32_t motion_state)
{
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 if(cue->asset){
  size_t n;
  void *data=load(disc,cue->asset,&n);
  gh_audio_token token;
  C(!gh_audio_commit_se_with_external_index(registry,cue->bank,data,n,disc,&token));
  C(gh_audio_token_complete(registry,token));
  free(data);
 }
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 memset(&voice_record,0,sizeof(voice_record));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_model *model=live->model;uint8_t *p=model->root.bytes;
 uint32_t state=word(p+0x2f4);put(p+0x2f4,motion_state+0x10000);
 const int16_t bank=cue->bank,program=cue->program;uint32_t handle=0;
 uint8_t descriptor[48];gh_sound_span sample,tail;
 C(!gh_audio_get_program(registry,bank,program,0,descriptor));
 const unsigned slot=descriptor[4]|(unsigned)descriptor[5]<<8;
 C(slot==cue->slot&&!gh_audio_sample_at(registry,bank,slot,&sample,&tail)&&sample.size==16);
 C(word(sample.data)==cue->sample_offset&&word(sample.data+4)==cue->rate);
 /* Registered CORE descriptors do not depend on the caller's AI phase or
  * variant. Prepare then abort without transport submission. This fixture's
  * separate local-bank registry still exercises the older scoped path. */
 const uint32_t states[]={motion_state+0x10000,motion_state+0x1000000};
 for(unsigned i=0;i<2;i++){
  put(p+0x2f4,states[i]);
  gh_voice_status changed=gh_se_voice_request_attached(voices,live,&handle,model,-1,bank,program,0,0,
    recovery_probe,NULL,NULL,NULL,&handle);
  if(!bank){
   gh_se_voice_info prepared;
   C(!changed&&handle&&!gh_se_voice_query(voices,handle,&prepared)&&prepared.pending&&
     !prepared.native_voice&&prepared.attached_model==model&&prepared.bank==bank&&prepared.program==program);
   C(!gh_se_voice_abort_attached_owner(voices,live)&&!model->sound_borrowers);
   handle=0;
  }else C(changed==GH_VOICE_UNSUPPORTED&&!handle);
  C(!voice_record.plays&&!voice_record.stops);
 }
 /* An unpublished owner still cannot borrow its original resource. */
 put(p+0x2f4,motion_state);live->enemy202->entry.published=0;
 C(gh_se_voice_request_attached(voices,live,&handle,model,-1,bank,program,0,0,
   recovery_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!voice_record.plays);
 live->enemy202->entry.published=1;
 C(!gh_se_voice_request_attached(voices,live,&handle,model,-1,bank,program,0,0,
   recovery_probe,NULL,NULL,NULL,&handle)&&handle);
 gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&
   info.bank==bank&&info.program==program&&info.sample_slot==slot&&info.attached_model==model);
 C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&
   !info.pending&&info.native_voice&&voice_record.plays==1&&voice_record.nonzero);
 printf("RECOVERY_VOICE bank%d program%d slot%u rate%u frames%zu nonzero%zu\n",
   bank,program,info.sample_slot,info.rate,(size_t)info.frames,voice_record.nonzero);
 C(!gh_se_voice_abort_attached_owner(voices,live)&&voice_record.stops==1&&!model->sound_borrowers);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);put(p+0x2f4,state);
}
