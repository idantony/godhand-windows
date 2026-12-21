/* Actualqa9757/58/59 post-Take42, with both original MT variations.
 * This is a real EMS/resource/bank/audio component; it does not synthesize
 * the preceding punch or claim that native wet DSP has been recovered. */
static void verify_r203_take_voice(gh_enemy_actor*e,r203_tail_audio*audio,gh_sound_scene*scene)
{
 gh_actor_motion*m=&e->motion.motion;uint8_t*p=e->entry.object.view.bytes;
 gh_game_mt*mt=&e->entry.b.init->random;const gh_game_mt saved_mt=*mt;
 uint8_t*before=malloc(e->entry.object.view.size);C(before);memcpy(before,p,e->entry.object.view.size);
 const gh_bundle_entry original_seh=scene->seh;
 for(unsigned lethal=0;lethal<2;lethal++)for(unsigned alternate=0;alternate<2;alternate++){
  memcpy(p,before,e->entry.object.view.size);put(p+0x2f4,lethal?2:1);
  const uint16_t hp=lethal?0:858;memcpy(p+0x54a,&hp,2);put(p+0x17ac,lethal?1:861);
  put(p+0x17b4,3);put(p+0x17c4,1);const uint16_t program=42;memcpy(p+0x17c8,&program,2);
  C(gh_actor_motion_r203_em0b_binding(&m->b));
  gh_motion_sound_request request={.model=m->b.model,.actor=&e->entry.object.view,.bank=1,.program=42};
  unsigned seed=0;uint32_t draw=0;gh_game_mt expected;
  do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&1u)!=alternate);
  gh_game_mt_seed_0030f2b0(mt,seed);uint32_t handle=0,pc=0;
  put(p+0x17b4,4);
  C(gh_actor_attached_sound_motion(&audio->adapter,&request,&handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&
    !memcmp(mt,&expected,sizeof(expected)));
  C(!gh_actor_attached_sound_cancel_request(&audio->adapter,&request));put(p+0x17b4,3);
  gh_game_mt_seed_0030f2b0(mt,seed);
  const gh_actor_motion_status queued=gh_actor_attached_sound_motion(&audio->adapter,&request,&handle,&pc);
  if(queued)fprintf(stderr,"take birth lethal%u alt%u e%d pc%X detail%d\n",lethal,alternate,queued,pc,audio->adapter.detail);
  C(!queued&&handle&&!memcmp(mt,&expected,sizeof(expected)));
  gh_se_voice_info info;C(!gh_se_voice_query(audio->voices,handle,&info)&&info.pending&&!info.native_voice&&
    info.program==42+(int)alternate&&info.sample_slot==21+alternate&&info.rate==16000&&info.frames);
  const int16_t*pcm=NULL;size_t frames=0;C(gh_se_voice_pcm_view(audio->voices,handle,&pcm,&frames)==GH_VOICE_UNSUPPORTED);
  /* The birth's finite certificate outlives these AI/ledger writes. Its
   * original resource generation remains mandatory on pending update. */
  put(p+0x2f4,0x11b00);put(p+0x17b4,0);scene->seh=original_seh;
  uint8_t wet=0;C(!gh_actor_sound_reverb_002cae10(&scene->seh,info.source_position,&wet));
  if(wet){C(gh_se_voice_update(audio->voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(audio->voices)==0x2ce588&&
    !gh_se_voice_query(audio->voices,handle,&info)&&info.pending&&!info.native_voice&&!memcmp(mt,&expected,sizeof(expected)));
   C(gh_se_voice_update(audio->voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(audio->voices)==0x2ce588);
  }
  /* Independent dry-input platform submission, preserving the wet failure. */
  scene->seh=(gh_bundle_entry){0};const gh_voice_status updated=gh_se_voice_update(audio->voices);
  if(updated)fprintf(stderr,"take voice lethal%u alt%u update%d pc%X\n",lethal,alternate,updated,gh_se_voice_frontier(audio->voices));
  C(!updated&&!gh_se_voice_query(audio->voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.rate==16000&&info.program==42+(int)alternate&&!memcmp(mt,&expected,sizeof(expected)));
  C(!gh_se_voice_abort_attached_owner(audio->voices,&audio->adapter));
 }
 scene->seh=original_seh;memcpy(p,before,e->entry.object.view.size);free(before);*mt=saved_mt;
 puts("PASS R203 actual42/43 post-Take PCM: live/lethal, both one-MT variants, malformed power denied, pending after AI replacement, real wet refusal and independent dry submission");
}
