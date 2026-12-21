#ifdef GH_TEST_R202_RUN_PCM
static void verify_r202_boss_entry(gh_disc *,const gh_enemy_actor_bindings *);
static int r202_run_enabled;static unsigned r202_run_count,r202_run_prepared;
static uint32_t r202_run_handles[16];
static gh_actor_motion_status r202_run_sound(void *context,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r202_opening_audio *audio=context;C(audio==&r202_audio&&q&&q->sequence_owner&&r202_run_count<16);
 if(!r202_run_enabled){*handle=0;*pc=0x2cb418;return GH_ACTOR_MOTION_UNSUPPORTED;}
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(audio->control.listener_position_c0,listener,16);
 const gh_game_mt before=*audio->random;gh_motion_sound_request copied=*q;uint32_t denied=0;
 C(gh_actor_attached_sound_motion(&audio->adapter,&copied,&denied,pc)&&!denied&&!memcmp(&before,audio->random,sizeof(before)));
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&audio->adapter,q,handle,pc);
 fprintf(stderr,"R202 run sound %u %d:%X status%u pc%X row%zX rec%zu\n",r202_run_count,q->bank,(unsigned)(uint16_t)q->program,status,*pc,q->sequence_owner->motion.offset,q->sequence_record_index);
 if(status)return status;C(*handle);r202_run_handles[r202_run_count++]=*handle;return GH_ACTOR_MOTION_OK;
}
static void r202_run_flush(void)
{
 r202_opening_audio *audio=&r202_audio;const gh_game_mt before=*audio->random;
 gh_voice_status status=gh_se_voice_update(audio->voices);
 if(status)fprintf(stderr,"R202 run PCM status%u pc%X count%u prepared%u\n",status,gh_se_voice_frontier(audio->voices),r202_run_count,r202_run_prepared);
 C(!status&&!memcmp(&before,audio->random,sizeof(before)));
 for(;r202_run_prepared<r202_run_count;++r202_run_prepared){gh_se_voice_info info={0};
  C(!gh_se_voice_query(audio->voices,r202_run_handles[r202_run_prepared],&info)&&!info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count);
  const r202_pcm_record *pcm=r202_pcm+info.native_voice-1;C(pcm->hash&&pcm->frames==info.frames&&!pcm->loop_frames&&!pcm->loop_first);
  if(!r202_run_prepared)C(info.bank==1&&info.program==6&&pcm->frames==30873&&pcm->hash==UINT64_C(0x7BCC16A4D49AACDB));
  fprintf(stderr,"R202 RUN PCM %u bank%d:%X sample%u frames%u pitch%u hash%016llX\n",r202_run_prepared,info.bank,(unsigned)(uint16_t)info.program,info.sample_slot,info.frames,info.pitch_q12,(unsigned long long)pcm->hash);
 }
}
static void r202_run_close(void)
{
 C(r202_run_count&&r202_run_prepared==r202_run_count&&r202_pcm_count==r202_run_count);
 C(!gh_actor_attached_sound_abort(&r202_audio.adapter));for(unsigned i=0;i<r202_pcm_count;++i)C(!r202_pcm[i].live);
 /* The fixture stops on the genuine missing FX producer: use native partial
  * abort here, leaving full completed-run mode3 to its later FX regression. */
 r202_opening_real_sound=NULL;
}
static void r202_run_continue(gh_enemy202_move *move,gh_enemy_actor *enemy,gh_game_title_player *player,const gh_bundle *room,gh_scene_at_manager *areas,
 const void *elf,size_t elf_bytes,const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,const gh_player_target_bindings *targets)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *p=enemy->entry.object.view.bytes;
 r202_jump_fx_globals=(gh_effects_frame_globals){0};r202_jump_fx_profile=(gh_game_scene_aux){0};r202_jump_fx_clock=0;
 C(!gh_effects_frame_globals_from_elf(&r202_jump_fx_globals,elf,elf_bytes));
 r202_run_enabled=1;r202_opening_real_sound=r202_run_sound;motion->b.sound=r202_run_sound;motion->b.sound_context=&r202_audio;
 /* Refuse altered original C1 before the same pending callback succeeds. */
 const uint32_t blend=motion->original_call.blend_frames;motion->original_call.blend_frames=3;
 C(gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes)&&!r202_run_count);
 motion->original_call.blend_frames=blend;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes);
 if(status)fprintf(stderr,"R202 run resume status%u pc%X\n",status,move->frontier);C(!status&&move->original_returned);r202_run_flush();
 unsigned frames=0;for(;frames<180&&p[0x2f5]==0xb;++frames){
  *move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_scene_jump(move,areas,room)&&!gh_enemy202_move_bind_opacity(move,opacity)&&
   !gh_enemy204_move_bind_springs(move,cloth,pivot)&&!gh_enemy202_move_bind_targets(move,targets));
  status=gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes);
  if(status){fprintf(stderr,"R202 full run boundary frame%u pc%X state%X row%zX\n",frames,move->frontier,word(p+0x2f4),motion->motion.offset);break;}
  C(move->original_returned);r202_run_flush();
 }
 fprintf(stderr,"R202 full run end frame%u status%u pc%X state%X sound%u\n",frames,status,move->frontier,word(p+0x2f4),r202_run_count);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&frames==22&&move->frontier==0x14fb48&&word(p+0x2f4)==0x30b00u&&r202_run_count==3);
 const gh_game_mt stopped=*r202_audio.random;uint8_t *snapshot=malloc(enemy->entry.object.view.size);C(snapshot);memcpy(snapshot,p,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes)==status&&move->frontier==0x14fb48&&
  !memcmp(&stopped,r202_audio.random,sizeof(stopped))&&!memcmp(snapshot,p,enemy->entry.object.view.size)&&r202_run_count==3);free(snapshot);
}
static void verify_r202_run_pcm(gh_disc *disc,const gh_enemy_actor_bindings *b)
{
 r202_ai_case=0;r202_run_enabled=0;r202_run_count=r202_run_prepared=0;
 r202_ai_after_run_pause=r202_run_continue;
 /* Entry setup loads the real room bank and binds the native sound adapter.
  * First four run frames retain the default missing-provider test; only the
  * pending request switches to the actual PCM consumer. */
 verify_r202_boss_entry(disc,b);r202_ai_after_run_pause=NULL;r202_ai_case=-1;
}
#endif
