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

/* Device-free downstream proof for109AB0 CORE6E and109AA0 CORE F0.
 * Real PL00 model, original SES/sample bytes and existing native transport. */
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{
 (void)output;(void)pcm;(void)rate;(void)left;(void)right;(void)handle;
 return GH_VOICE_UNSUPPORTED; /* These original single-sample cues are mono. */
}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint16_t pitch,float left,float right,uint32_t *handle)
{C(pitch&&!pcm->loop_frames);return __wrap_gh_audio_output_play(output,pcm,48000,left,right,handle);}
typedef struct {gh_game_mt mt;unsigned calls;} r200_hit_random;
static gh_voice_status r200_hit_draw(void *opaque,uint32_t *word,uint32_t *frontier)
{
 r200_hit_random *r=opaque;++r->calls;*frontier=0;
 return gh_game_mt_next_0030f348(&r->mt,word)?GH_VOICE_UNSUPPORTED:GH_VOICE_OK;
}
static gh_voice_status r200_hit_environment(void *opaque,const float position[4],int check,
 gh_se_attached_environment *env,uint32_t *frontier)
{
 const gh_enemy_actor_bindings *b=opaque;
 gh_voice_status status=recovery_probe(NULL,position,check,env,frontier);
 if(status)return status;
 env->scene_tables=b->actors;env->gain68_known=1;env->gain68_bits=0x3f800000;
 float listener[4]={position[0]+2,position[1]+1,position[2],1};
 memcpy(env->listener_position_c0,listener,sizeof(listener));
 return GH_VOICE_OK;
}
static void verify_r200_player_hit_pcm(gh_disc *disc,const gh_enemy_actor_bindings *b)
{
 size_t bytes;uint8_t *data=load(disc,"pl/pl00.dat",&bytes);
 gh_bundle bundle;gh_bundle_entry md,tm3;
 C(!gh_bundle_open(data,bytes,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&
   !gh_bundle_find(&bundle,"TM3",0,&tm3));
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 gh_actor_model model={0};int original;
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 put(raw+0x2f4,0x10000);put(raw+0x5a8,0x3f800000);
 C(!gh_actor_model_bind_packet_inputs(&model,b->entry.packet_heap,b->entry.fog_rgb)&&
   !gh_actor_model_initialize_00149738(&model,&player,b->entry.work,b->entry.pools,
      &md,&tm3,0,1,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 /* Actual qa6709 receiver position; the component listener is a nearby
  * explicit point. Pending CORE6E uses the real loaded R200 ray manager. */
 memcpy(player.alias_f0,(uint32_t[]){3236285007u,3246915278u,1120968110u,0x3f800000u},16);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&voice_record,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 for(unsigned family=0;family<2;++family)for(unsigned variant=0;variant<(family?2u:9u);++variant){
  const unsigned variants=family?2u:9u;const int16_t request=family?0xf0:0x6e;
  unsigned seed;uint32_t draw=0;
  for(seed=1;seed<1000;++seed){gh_game_mt probe;gh_game_mt_seed_0030f2b0(&probe,seed);
   C(!gh_game_mt_next_0030f348(&probe,&draw));if(draw%variants==variant)break;}
  C(seed<1000);r200_hit_random random={0};gh_game_mt_seed_0030f2b0(&random.mt,seed);
  gh_game_mt expected=random.mt;C(!gh_game_mt_next_0030f348(&expected,&draw));
  memset(&voice_record,0,sizeof(voice_record));uint32_t handle=0,key=variant+family*16;
  const unsigned slot=family?117u+variant:72u+variant;
  gh_sound_span sample,tail;
  C(!gh_audio_sample_at(registry,0,slot,&sample,&tail)&&sample.size==16);
  static const uint32_t hurt_offsets[]={0x54300,0x56490,0x78450,0x82bc0,0x841f0,0x854b0,0x86830,0x878b0,0x88600};
  C(word(sample.data)==(family?(variant?0x60810u:0x5e830u):hurt_offsets[variant])&&
    word(sample.data+4)==(family?18000u:22050u)&&word(sample.data+8)==0x5fc080ffu&&!word(sample.data+12));
  /* A corrupted sample must fail before transport; repair/retry retains
   * the chosen descriptor and its one original shared-MT variation draw. */
  const unsigned mutation=family?0:8;const uint32_t original_sample=word(sample.data+mutation);
  put((uint8_t *)sample.data+mutation,family?original_sample+16:0x5fc080feu);
  C(gh_se_voice_request_attached(voices,&model,&key,&model,-1,0,request,0,0,
    r200_hit_environment,(void *)b,r200_hit_draw,&random,&handle)==GH_VOICE_UNSUPPORTED&&
    !handle&&!voice_record.plays&&random.calls==1&&!memcmp(&expected,&random.mt,sizeof(expected)));
  put((uint8_t *)sample.data+mutation,original_sample);
  C(!gh_se_voice_request_attached(voices,&model,&key,&model,-1,0,request,0,0,
    r200_hit_environment,(void *)b,r200_hit_draw,&random,&handle)&&handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
    !info.bank&&info.program==request+(int16_t)variant&&random.calls==1&&
    !memcmp(&expected,&random.mt,sizeof(expected))&&!voice_record.plays);
  const gh_voice_status updated=gh_se_voice_update(voices);
  C(!gh_se_voice_query(voices,handle,&info));
  if(updated||!info.native_voice||info.pending||voice_record.plays!=1)
   fprintf(stderr,"R200_HIT_PCM request%X variant%u status%d pc%08X native%u pending%u slot%u rate%u plays%u random%u\\n",
    request,variant,updated,gh_se_voice_frontier(voices),info.native_voice,info.pending,info.sample_slot,info.rate,voice_record.plays,random.calls);
  C(!updated&&
    info.native_voice&&!info.pending&&info.sample_slot==slot&&info.rate==(family?18000u:22050u)&&
    voice_record.plays==1&&voice_record.nonzero&&random.calls==1&&
    !memcmp(&expected,&random.mt,sizeof(expected)));
  C(!gh_se_voice_abort_attached_owner(voices,&model)&&voice_record.stops==1&&!model.sound_borrowers);
 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 C(!gh_actor_model_release(&model));free(data);
 puts("PASS real R200 PL00 CORE6E nine variants/F0 two variants, exact SES+sample, oneMT draw, failed-preparation retry, native PCM through device-free transport");
}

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
