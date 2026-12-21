#ifdef GH_TEST_R202_RUN_PCM
static void verify_r202_boss_entry(gh_disc *,const gh_enemy_actor_bindings *);
#ifdef GH_TEST_R202_RUN_FX
static gh_effect_release_bindings r202_run_release_storage;
static gh_actor_motion_status r202_run_effect_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
 unsigned slot=0;gh_effect_status status=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);
 return !status?GH_ACTOR_MOTION_OK:status==GH_EFFECT_ARGUMENT?GH_ACTOR_MOTION_ARGUMENT:GH_ACTOR_MOTION_UNSUPPORTED;
}
#endif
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
#ifndef GH_TEST_R202_RUN_FX
 r202_opening_real_sound=NULL;
#endif
}
static void r202_run_continue(gh_enemy202_move *move,gh_enemy_actor *enemy,gh_game_title_player *player,const gh_bundle *room,gh_scene_at_manager *areas,
 const void *elf,size_t elf_bytes,const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,const gh_player_target_bindings *targets)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *p=enemy->entry.object.view.bytes;
 r202_jump_fx_globals=(gh_effects_frame_globals){0};r202_jump_fx_profile=(gh_game_scene_aux){0};r202_jump_fx_clock=0;
 C(!gh_effects_frame_globals_from_elf(&r202_jump_fx_globals,elf,elf_bytes));
#ifdef GH_TEST_R202_RUN_FX
 gh_effect_create_bindings impact=*enemy->b.spawn_effect;impact.model=motion->b.model;
 r202_run_release_storage=impact.storage;motion->b.effect=r202_run_effect_release;motion->b.context=&r202_run_release_storage;
 enemy->b.effect=r202_run_effect_release;enemy->b.effect_context=&r202_run_release_storage;
 gh_display_state display={0};uint32_t projection_pc=0;
 C(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&projection_pc));
 const gh_effects_frame_bindings fx={.storage=impact.storage,.work=enemy->b.entry.work,.init=enemy->b.entry.init,
  .globals=&r202_jump_fx_globals,.profile=&r202_jump_fx_profile,.clock=r202_jump_clock,.clock_context=&r202_jump_fx_clock,
  .atan_coeff=enemy->b.atan_coeff,.actors=enemy->b.actors,.current_player=&player->view,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
#endif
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
#ifdef GH_TEST_R202_RUN_FX
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&frames==22&&move->frontier==0x306528&&word(p+0x2f4)==0x30b00u&&r202_run_count==3);
 const uint8_t *record=gh_effect_registered_r202_run_record(motion->b.model,&enemy->entry.object.view);C(record);
 gh_effect_create_request request={.bank=0xa8,.index=0xb,.actor=&enemy->entry.object.view,.mode=0,.selector=-1};gh_effect_create_call denied={0};
 for(unsigned bad=0;bad<5;++bad){const gh_effect_create_request saved=request;const size_t pair=motion->original_call.candidate_offset;
  const uint64_t generation=enemy->entry.resource.source.generation;
  if(!bad)request.index=0x14;if(bad==1)request.mode=-1;if(bad==2)request.selector=0;
  if(bad==3)motion->original_call.candidate_offset+=4;if(bad==4)--enemy->entry.resource.source.generation;
  C(gh_effect_create_r202_run_0014fb48(&denied,&request,word(p+0x114),motion->b.model)==GH_EFFECT_UNSUPPORTED&&!denied.active);
  request=saved;motion->original_call.candidate_offset=pair;enemy->entry.resource.source.generation=generation;
 }
 const gh_game_mt missing=*r202_audio.random;uint8_t *raw=malloc(enemy->entry.object.view.size);C(raw);memcpy(raw,p,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes)==status&&move->frontier==0x306528&&
  !memcmp(&missing,r202_audio.random,sizeof(missing))&&!memcmp(raw,p,enemy->entry.object.view.size));free(raw);
 C(!word(player->view.bytes+0x698)&&!gh_enemy202_move_bind_impact(move,&impact));unsigned effects_seen=0,children_seen=0,negative_types=0;
 for(frames=0;frames<180;++frames){
  if(frames){*move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_player_aux_698(move,NULL)&&!gh_enemy202_move_bind_impact(move,&impact)&&!gh_enemy202_move_bind_scene_jump(move,areas,room)&&
   !gh_enemy202_move_bind_opacity(move,opacity)&&!gh_enemy204_move_bind_springs(move,cloth,pivot)&&!gh_enemy202_move_bind_targets(move,targets));}
  status=gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes);
  if(status)fprintf(stderr,"R202 true run frame%u e%u pc%X state%X row%zX sounds%u\n",frames,status,move->frontier,word(p+0x2f4),motion->motion.offset,r202_run_count);
  C(!status&&move->original_returned);r202_run_flush();
  for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(impact.storage.effects,slot,&v)||word(v.payload+0x18c)!=0xb00a8)continue;
   if(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&v)){gh_effect_view est={0};C(!gh_effect_est_at_00306030(impact.storage.effects,0xa8,0xb,&est));fprintf(stderr,"RUN E slot%u size%zu part%u init%u model%d actor%d tag%X mode%X ec%X owner%d\n",slot,est.size,v.record.bytes[0xbe],v.initialized,v.model==motion->b.model,v.actor==v.selector,word(v.payload+0x18c),word(v.payload+0x110),v.payload[0x1ec],gh_actor_motion_r202_entry_owner(&motion->b));}
   C(gh_effect_em03_emitter_is_bound(impact.storage.effects,&v)&&v.model==motion->b.model&&v.actor==v.selector);++effects_seen;
   if(!frames){gh_effect_emitter_view changed=v;changed.serial^=1;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&changed));
    changed=v;changed.actor=&player->view;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&changed));
    changed=v;changed.record.bytes+=0x2f0;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&changed));
    changed=v;changed.part=NULL;C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&changed));
    const uint64_t generation=enemy->entry.resource.source.generation;--enemy->entry.resource.source.generation;
    C(!gh_effect_em03_emitter_is_bound(impact.storage.effects,&v));enemy->entry.resource.source.generation=generation;
    C(gh_effect_em03_emitter_is_bound(impact.storage.effects,&v));}}
  gh_game_effects_frame frame={0};gh_effect_status updated=gh_game_effects_frame_update_0030f228(&frame,&fx);
  if(updated)fprintf(stderr,"R202 true FX frame%u e%u pc%X emitter%u esp%u\n",frames,updated,frame.frontier,frame.emitter_index,frame.esp_index);C(!updated);
  for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(impact.storage.effects,slot,&v)||word(v.payload+0x23a)!=0xb00a8)continue;
   C(gh_effect_em03_esp_is_bound(impact.storage.effects,&v)&&(v.type==0||v.type==7));++children_seen;
   if(!(negative_types&(1u<<v.type))){gh_effect_esp_view changed=v;changed.serial^=1;C(!gh_effect_em03_esp_is_bound(impact.storage.effects,&changed));
    changed=v;changed.actor=&player->view;C(!gh_effect_em03_esp_is_bound(impact.storage.effects,&changed));
    changed=v;changed.creator_identity^=1;C(!gh_effect_em03_esp_is_bound(impact.storage.effects,&changed));
    /* A queued sprite from another family can outlast the room's A8
     * mapping. Reject it from its identity before consulting that bank. */
    if(v.type==7){
     unsigned bank=0;while(bank<64&&impact.storage.effects->resources[bank].kind!=0xa8)++bank;C(bank<64);
     gh_effect_view *table=&impact.storage.effects->resources[bank].tbl1;
     const gh_effect_view saved=*table;C(saved.bytes&&saved.size>=4);
     uint8_t other[0x400]={0};other[0x10c]=1;changed=v;changed.payload=other;changed.actor=changed.selector=NULL;
     table->bytes=(const uint8_t *)(uintptr_t)1;
     C(!gh_effect_em03_esp_is_bound(impact.storage.effects,&changed));
     *table=saved;
    }
    const uint64_t generation=enemy->entry.resource.source.generation;--enemy->entry.resource.source.generation;
    C(!gh_effect_em03_esp_is_bound(impact.storage.effects,&v));enemy->entry.resource.source.generation=generation;
    C(gh_effect_em03_esp_is_bound(impact.storage.effects,&v));negative_types|=1u<<v.type;}}
  if(p[0x2f5]!=0xb)break;
 }
 fprintf(stderr,"R202 complete run frames%u state%X emitters%u children%u PCM%u\n",frames,word(p+0x2f4),effects_seen,children_seen,r202_run_count);
 C(frames<180&&effects_seen&&children_seen&&r202_run_count>=4&&negative_types==0x81);
 uint32_t pc=0;unsigned slot=0;C(!gh_game_effect_release_00306200(&impact.storage,&enemy->entry.object.view,0,2,&pc,&slot));
 unsigned drain=0;for(;drain<200;++drain){unsigned refs=0;
  for(unsigned at=0;at<256;++at){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(impact.storage.effects,at,&v)&&word(v.payload+0x18c)==0xb00a8)++refs;}
  for(unsigned at=0;at<1024;++at){gh_effect_esp_view v={0};if(!gh_effect_create_esp_at(impact.storage.effects,at,&v)&&word(v.payload+0x23a)==0xb00a8)++refs;}
  if(!refs)break;
  gh_game_effects_frame frame={0};gh_effect_status updated=gh_game_effects_frame_update_0030f228(&frame,&fx);if(updated)fprintf(stderr,"R202 run drain e%u pc%X\n",updated,frame.frontier);C(!updated);}
 C(drain<200);fprintf(stderr,"R202 run all FX native release/drain%u\n",drain);
#else
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&frames==22&&move->frontier==0x306528&&word(p+0x2f4)==0x30b00u&&r202_run_count==3);
 const gh_game_mt stopped=*r202_audio.random;uint8_t *snapshot=malloc(enemy->entry.object.view.size);C(snapshot);memcpy(snapshot,p,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(move,enemy,&player->view,elf,elf_bytes)==status&&move->frontier==0x306528&&
  !memcmp(&stopped,r202_audio.random,sizeof(stopped))&&!memcmp(snapshot,p,enemy->entry.object.view.size)&&r202_run_count==3);free(snapshot);
#endif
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
