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
static void verify_recovery_voice(gh_enemy_ems_live *live,gh_disc *disc,int local)
{
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 if(local){
  size_t n;void *data=load(disc,"se/em1a.ses",&n);gh_audio_token token;
  C(!gh_audio_commit_se(registry,1,data,n,&token));free(data);
 }
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 memset(&voice_record,0,sizeof(voice_record));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_model *model=live->model;uint8_t *p=model->root.bytes;
 uint32_t state=word(p+0x2f4);put(p+0x2f4,0x00026c00);
 const int16_t bank=local?1:0,program=local?0x0b:0x8d;uint32_t handle=0;
 uint8_t descriptor[48];gh_sound_span sample,tail;
 C(!gh_audio_get_program(registry,bank,program,0,descriptor));
 const unsigned slot=descriptor[4]|(unsigned)descriptor[5]<<8;
 C(slot==(local?9u:92u)&&!gh_audio_sample_at(registry,bank,slot,&sample,&tail)&&sample.size==16);
 C(word(sample.data)==(local?0x12830u:0x95340u)&&
   word(sample.data+4)==(local?11025u:16000u));
 /* Same pending request retries: phase2, variant1 and unpublished owner
  * cannot be used as substitutes for the observed registered phase1 owner. */
 C(gh_se_voice_request_attached(voices,live,&handle,model,-1,bank,program,0,0,
   recovery_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&
   gh_se_voice_frontier(voices)==0x2cbf78&&!voice_record.plays);
 put(p+0x2f4,0x01016c00);
 C(gh_se_voice_request_attached(voices,live,&handle,model,-1,bank,program,0,0,
   recovery_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!voice_record.plays);
 put(p+0x2f4,0x00016c00);live->enemy202->entry.published=0;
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
