/* Exchange keeps EM04 MD0. Exercise Give07 on a front recoil and on
 * the next guard, and Give12 on both the guard and the high attack. */
/* Sample the original 144/148 or 6B8/6C0 attack on each deferred MD0.
 * Supply the resolved Give12 ledger at the boundary with Move. */
typedef struct {gh_enemy_entry *entry;unsigned releases,sounds;int resume;} reinforcement_rear_probe;
static gh_actor_motion_status reinforcement_rear_release(void *context,
 const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
 reinforcement_rear_probe *q=context;
 if(kind!=321)return r103_md2_release(q->entry->b.effects,actor,kind,mode,pc);
 CHECK(actor==&q->entry->initialize.model.model.root&&mode==2);
 q->releases++;
 if(!q->resume){*pc=0x306200;return GH_ACTOR_MOTION_CALLEE;}
 *pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status reinforcement_rear_sound(void *context,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 reinforcement_rear_probe *q=context;
 CHECK(request->model==&q->entry->initialize.model.model&&request->actor==&q->entry->object.view&&
   !request->sequence_owner&&request->bank==1&&!request->program);
 ++q->sounds;
 if(q->sounds==1){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *pc=0;*handle=1;return GH_ACTOR_MOTION_OK;
}
/* Actual24E9B4 local SoundNo0, normal and critical ledgers on the new
 * own540 C1. Birth authenticates the producer; queued PCM retains resource. */
static int check_reinforcement_rear_voice_pcm(gh_disc *disc,gh_enemy_actor *enemy)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 const gh_actor_motion bound=*m;const gh_object_view resource=e->resource;const gh_enemy_request request=e->request;
 const gh_model_view script=model->script;uint8_t *p=e->object.view.bytes,*saved=malloc(e->object.view.size);CHECK(saved);
 memcpy(saved,p,e->object.view.size);const int critical=word(p+0x17b4)==24;
 CHECK(gh_enemy_entry_model_is_r103_balcony(model)&&word(p+0x2f4)==0x20101u&&
  (word(p+0x17b4)==12||(critical&&(word(p+0x3ac)&0xffff)==0x940)));
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 gh_boot_work loading=*e->b.work;memset((uint8_t *)&loading+0x5e4,0,4);int32_t bank=-1;int ready=0;
 CHECK(!gh_enemy_se_request_002cb278(rig.banks,&loading,0x227,&bank)&&bank>3);
 for(unsigned i=0;i<32&&!ready;i++)CHECK(!gh_dvd_pump(&rig.jobs)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&
  !gh_enemy_se_ready_002cb778(rig.banks,bank,&ready));
 CHECK(ready);gh_enemy_se_banks *banks=e->b.banks;e->b.banks=rig.banks;
 linked_voice_environment env={0};gh_se_voice_info info;
 for(unsigned bad=0;bad<(critical?15u:14u);bad++){
  linked_voice_random draws={0};uint32_t key=0;
  if(bad==0)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)e->resource.source.generation++;if(bad==3)m->blend_frames++;
  if(bad==4)p[0x17b4]^=1;if(bad==5)p[0x17ac]^=1;
  if(bad==6)m->b.borrowed_resource_snapshot_known=1;if(bad==7)m->original_call.start_frame_bits=1;
  if(bad==8)m->original_call.flags^=2;if(bad==9)p[0x6ec]=1;
  if(bad==10)e->request.object_kind=0x202;if(bad==11)p[0x424]=1;
  if(bad==12)model->script.bytes++;if(bad==14)p[0x3ad]^=1;
  CHECK(gh_se_voice_request_attached(rig.voices,&rig,&key,model,bad==13?0:-1,bank,0,0,0,
   linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&!key&&!draws.calls);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers);
  *m=bound;e->resource=resource;e->request=request;model->script=script;memcpy(p,saved,e->object.view.size);
 }
 for(unsigned variation=0;variation<2;variation++){
  linked_voice_random draws={.selection=variation};uint32_t key=0;
  CHECK(!gh_se_voice_request_attached(rig.voices,&rig,&key,model,-1,bank,0,0,0,
   linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&key&&draws.calls==1&&
   !gh_se_voice_query(rig.voices,key,&info)&&info.pending&&info.program==(int)variation&&info.bank==bank&&info.frames);
  /* A descriptor with a pitch range withholds the final pitch until
   * 37C2E0. Submission consumes the PCM buffer in both cases. */
  const int16_t *pcm=NULL;size_t frames=0;
  gh_voice_status view=gh_se_voice_pcm_view(rig.voices,key,&pcm,&frames);
  CHECK(info.pitch_q12?(!view&&pcm&&frames==info.frames):(view==GH_VOICE_UNSUPPORTED&&!pcm&&!frames));
  /* The actor can finish this reaction before the PCM consumer runs. */
  memset(p+0x2f4,0,4);memset(p+0x17b4,0,4);
  e->resource.source.generation++;CHECK(gh_se_voice_update(rig.voices)&&gh_se_voice_frontier(rig.voices)==0x2cbf78);
  e->resource=resource;
  CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,key,&info)&&info.native_voice&&!info.pending&&draws.calls==1);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers);
  memcpy(p,saved,e->object.view.size);
 }
 CHECK(!r103_md2_voice_close(&rig));e->b.banks=banks;*m=bound;e->resource=resource;e->request=request;model->script=script;
 memcpy(p,saved,e->object.view.size);free(saved);return 0;
}
typedef struct {
 gh_enemy_entry *entry;r103_md2_voice_rig *rig;uint32_t key;
 unsigned calls,footsteps;int resume;
 linked_voice_environment environment;linked_voice_random draws;
} reinforcement_rear_stun_probe;
static gh_actor_motion_status reinforcement_rear_stun_sound(void *context,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 reinforcement_rear_stun_probe *q=context;gh_se_voice_info info;
 CHECK(request->model==&q->entry->initialize.model.model&&
  request->actor==(request->sequence_owner?&request->model->root:&q->entry->object.view));
 if(request->sequence_owner){
  gh_sequence_sound_proof proof;CHECK(gh_actor_motion_sequence_sound_proof(request,&proof)&&
    gh_actor_sequence_core_footstep_base(&proof)==0xaa&&q->footsteps<3&&
    proof.record_index==(q->footsteps==2?3:q->footsteps));
  ++q->footsteps;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
 }
 CHECK(!request->bank&&request->program==0x8c);
 ++q->calls;
 CHECK(!gh_se_voice_request_attached(q->rig->voices,q,&q->key,request->model,-1,0,0x8c,0,0,
  linked_voice_probe,&q->environment,linked_voice_draw,&q->draws,&q->key)&&q->key&&
  !gh_se_voice_query(q->rig->voices,q->key,&info)&&info.pending&&!info.bank&&info.program==0x8c&&
  info.frames&&info.rate==14000&&info.attached_model==request->model&&info.attached_part==-1&&!q->draws.calls);
 const int16_t *pcm=NULL;size_t frames=0;
 CHECK(!gh_se_voice_pcm_view(q->rig->voices,q->key,&pcm,&frames)&&pcm&&frames==info.frames);
 if(!q->resume){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=q->key;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* This component starts after the original critical24 Take,540 C1
 * and local0 PCM already exercised by the caller. Drive the public Move
 * controller from its parked32 boundary, then fresh Move ticks to010F
 * and the original2581FC5F0 bind. No direct recovery helper is called. */
static int check_reinforcement_rear_stun(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player)
{
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 const gh_actor_motion old_motion=*m;const gh_object_view resource=e->resource;
 const gh_game_mt original_random=init->random;const float *old_rate=enemy->b.canonical_rate;
 const size_t size=e->object.view.size,part_bytes=model->part_count*0x220u;
 uint8_t *p=e->object.view.bytes,*saved=malloc(size),*before=malloc(size),*parts=malloc(part_bytes);
 CHECK(saved&&before&&parts&&gh_enemy_entry_model_is_r103_balcony(model)&&
  word(p+0x2f4)==0x20101&&word(p+0x17b4)==24&&word(p+0x17ac)==56&&
  (word(p+0x548)>>16)==32&&m->motion.frames==39&&
  m->motion.offset==word(resource.bytes+0x540)&&m->sequence_offset==word(resource.bytes+0x544));
 memcpy(saved,p,size);for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const uint32_t old_score=word(e->b.save.bytes+0x1c),score=4452,pressure=200;
 memcpy(e->b.save.bytes+0x1c,&score,4);
 uint8_t old_heat[sizeof(init->heat)];memcpy(old_heat,init->heat,sizeof(old_heat));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[enemy->hitareas.units[0].index];
 gh_title_player_view *old_source=*source;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 const float one=1;
 for(unsigned ending=0;ending<2;ending++){
  memcpy(p,saved,size);*m=old_motion;e->resource=resource;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  memcpy(p+0x5b4,&(uint32_t){200},4);memcpy(p+0x16e8,&pressure,4);memset(p+0x17cc,0,4);memset(p+0x568,0,2);p[0x621]=0;
  memcpy(p+0x3a8,&one,4);memcpy(p+0x5a8,&one,4);memcpy(p+0x440,&one,4);
  memset(init->heat,0,sizeof(init->heat));enemy->b.canonical_rate=NULL;
  gh_game_mt_seed_0030f2b0(&init->random,7u+ending);const gh_game_mt initial=init->random;
  reinforcement_rear_stun_probe probe={.entry=e,.rig=&rig};
  m->b.sound=reinforcement_rear_stun_sound;m->b.sound_context=&probe;
  const gh_actor_motion bound=*m;
  for(unsigned bad=0;bad<11;bad++){
   if(!bad)m->original_call.candidate_offset++;if(bad==1)m->original_call.release_previous=0;
   if(bad==2)m->blend_frames++;if(bad==3)e->resource.source.generation++;
   if(bad==4)p[0x17b4]=25;if(bad==5)p[0x17ac]++;
   if(bad==6)m->b.borrowed_resource_snapshot_known=1;if(bad==7)p[0x2f7]=1;
   if(bad==8)p[0x3ac]^=1;if(bad==9)p[0x17c3]^=1;if(bad==10)p[0x6ec]=1;
   memcpy(before,p,size);
   gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=32};
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&denied,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    denied.frontier==0x24da80&&!denied.recovery.phase&&!probe.calls&&!memcmp(before,p,size)&&
    !memcmp(&initial,&init->random,sizeof(initial)));
   memcpy(p,saved,size);memcpy(p+0x5b4,&(uint32_t){200},4);memcpy(p+0x16e8,&pressure,4);memset(p+0x17cc,0,4);memset(p+0x568,0,2);p[0x621]=0;
   memcpy(p+0x3a8,&one,4);memcpy(p+0x5a8,&one,4);memcpy(p+0x440,&one,4);*m=bound;e->resource=resource;
  }
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=32};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x2cba48&&move.state1_phase==32&&move.recovery.phase==1&&
   !word(p+0x5b4)&&word(p+0x17cc)==0x43160000u&&probe.calls==retry+1&&probe.key&&
   !memcmp(&initial,&init->random,sizeof(initial))&&word(p+0x17ac)==56&&word(p+0x17b4)==24&&
   (word(p+0x548)>>16)==32&&word(p+0x16e8)==pressure&&word(e->b.save.bytes+0x1c)==score);
  const gh_actor_motion pcm_bound=*m;const gh_actor_motion_invocation receipt=m->original_call;
  for(unsigned bad=0;bad<10;bad++){
   uint32_t rejected=0;linked_voice_random draws={0};
   if(!bad)m->original_call.candidate_offset++;if(bad==1)m->original_call.release_previous=0;
   if(bad==2)e->resource.source.generation++;if(bad==3)p[0x17b4]=25;
   if(bad==4)p[0x5b4]=1;if(bad==5)memset(p+0x17cc,0,4);
   if(bad==6)m->b.borrowed_resource_snapshot_known=1;
   if(bad==7)m->original_call.flags^=0x40;
   if(bad==8)p[0x3ad]^=1;
   CHECK(gh_se_voice_request_attached(rig.voices,&rejected,&rejected,model,bad==9?0:-1,0,0x8c,0,0,
    linked_voice_probe,&probe.environment,linked_voice_draw,&draws,&rejected)&&!rejected&&!draws.calls);
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rejected));
   *m=pcm_bound;e->resource=resource;memcpy(p,saved,size);memset(p+0x5b4,0,4);
   memcpy(p+0x17cc,&(uint32_t){0x43160000u},4);memcpy(p+0x16e8,&pressure,4);p[0x621]=0;
   memcpy(p+0x3a8,&one,4);memcpy(p+0x5a8,&one,4);memcpy(p+0x440,&one,4);
  }
  /* A genuine completed530 C1, not just a swapped candidate number,
   * still cannot originate the540-only direct26F120 CORE8C. */
  uint8_t *paused=malloc(size);CHECK(paused);memcpy(paused,p,size);
  memcpy(p+0x2f4,&(uint32_t){0x01011d01},4);memcpy(p+0x568,&(uint16_t){1},2);
  gh_actor_motion_call counter={0};uint32_t rejected=0;linked_voice_random no_draw={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&counter,m,&m->b,
   word(resource.bytes+0x530),word(resource.bytes+0x534),0,0,0,1)&&
   !gh_actor_motion_call_step_002a8578(&counter)&&counter.complete&&m->motion.frames==96&&
   m->motion.offset==word(resource.bytes+0x530)&&m->sequence_offset==word(resource.bytes+0x534));
  CHECK(gh_se_voice_request_attached(rig.voices,&rejected,&rejected,model,-1,0,0x8c,0,0,
   linked_voice_probe,&probe.environment,linked_voice_draw,&no_draw,&rejected)&&!rejected&&!no_draw.calls);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rejected));
  memcpy(p,paused,size);free(paused);*m=pcm_bound;m->original_call=receipt;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  for(unsigned bad=0;bad<4;bad++){
   const gh_object_source_witness wait=move.wait_resource;
   if(!bad)m->original_call.candidate_offset++;if(bad==1)m->original_call.release_previous=0;
   if(bad==2)e->resource.source.generation++;if(bad==3)move.wait_resource.generation++;
   memcpy(before,p,size);
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    move.frontier==0x24da80&&move.state1_phase==32&&move.recovery.phase==1&&probe.calls==2&&
    !memcmp(before,p,size)&&!memcmp(&initial,&init->random,sizeof(initial)));
   *m=pcm_bound;m->original_call=receipt;e->resource=resource;move.wait_resource=wait;
  }
  gh_game_mt expected=initial;uint32_t selection,draw[3];
  CHECK(!gh_game_mt_next_0030f348(&expected,&selection));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,draw+i));
  probe.resume=1;
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x157c18&&move.state1_phase==33&&!move.recovery.phase&&
   probe.calls==3&&!word(p+0x5b4)&&word(p+0x17cc)==0x43160000u&&p[0x621]==(selection&1u)&&
   p[0x2f6]==3&&word(p+0x5f4)==(draw[1]%4?draw[0]%45+15:15)&&
   word(p+0x600)==0x41200000u&&word(p+0x604)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Force only the authentic timer input, not a chosen outcome: the
   * other arm lets the real39-frame540 end before600 reaches zero. */
  memcpy(p+0x600,&(float){ending?100.0f:.5f},4);memcpy(p+0x444,&one,4);enemy->b.canonical_rate=&one;*source=NULL;
  unsigned ticks=0;
  while(word(p+0x2f4)==0x30101u&&ticks++<50){
   if(ticks>1){move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));}
   int status=gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(ticks==1){
    /* This rig has no ESP pool. Verify the first 268508 suspension,
     * then supply its live marker for the remaining timer ticks. */
    CHECK(status==GH_ACTOR_MOTION_ARGUMENT&&move.frontier==0x268508&&move.substate67_stage==18&&
     !(word(p+0x16d0)&0x80u)&&!memcmp(&expected,&init->random,sizeof(expected)));
    memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x80u},4);
    status=gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes);
   }
   CHECK(!status&&move.original_returned&&
    (word(p+0x548)>>16)==32&&word(p+0x17ac)==56&&word(p+0x17b4)==24&&
    word(p+0x16e8)==pressure&&word(e->b.save.bytes+0x1c)==score&&probe.calls==3&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* Fast 540 publishes cues 10, 17 and 37. It skips cue 33 as the
   * authored speed returns to one, then reaches terminal 38 on tick 28. */
  CHECK(word(p+0x2f4)==0xf01&&ticks<50&&
   (ending?(p[0x436]==1&&m->sequence_time==38&&(word(p+0x3ac)&0xffffu)==0x10&&probe.footsteps==3&&ticks==28):
           (!p[0x436]&&m->sequence_time==0&&word(p+0x600)==0xbf000000u)));
  /* The already queued8C may outlive0101 and the rear invocation. */
  e->resource.source.generation++;CHECK(gh_se_voice_update(rig.voices)&&gh_se_voice_frontier(rig.voices)==0x2cbf78);
  e->resource=resource;
  CHECK(!gh_se_voice_update(rig.voices));gh_se_voice_info info;
  CHECK(!gh_se_voice_query(rig.voices,probe.key,&info)&&info.native_voice&&!info.pending&&!probe.draws.calls);
  gh_enemy202_move stun={.stage=8,.dispatch_pc=0x24c0f0};CHECK(!gh_enemy202_move_bind_opacity(&stun,&opacity));
  CHECK(!gh_enemy202_move_00208be0(&stun,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&stun.original_returned&&
   stun.pending_ai_pc==0x2580b8&&word(p+0x2f4)==0x10f01u&&
   m->motion.offset==word(resource.bytes+0x5f0)&&m->sequence_offset==word(resource.bytes+0x5f4)&&
   m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&m->flags==2u*p[0x17c3]&&
   (word(p+0x548)>>16)==32&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&probe)&&!model->sound_borrowers);
 }
 CHECK(!r103_md2_voice_close(&rig));e->resource=resource;*m=old_motion;memcpy(p,saved,size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 init->random=original_random;enemy->b.canonical_rate=old_rate;*source=old_source;
 memcpy(e->b.save.bytes+0x1c,&old_score,4);
 memcpy(init->heat,old_heat,sizeof(old_heat));init->camera=identity;init->active_camera=old_camera;
 free(parts);free(before);free(saved);
 puts("PASS R103 critical rear540: realCORE8C PCM/retry, one recoveryMT plus3 waitMT, strict530 isolation, timer/end010F and5F0 continuation");return 0;
}

static int check_reinforcement_triangle_rear(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,unsigned sample)
{
 const int flourish=sample!=0;
 const float sweep_sample=(float)sample;
 const unsigned sweep_mask=sample==107?0x4c0u:sample==120?0xc0u:0xd0u;
 const unsigned sweep_saved=sample==107?250u:322u;
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 const gh_actor_motion old_motion=*m;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t score=word(e->b.save.bytes+0x1c);
 const size_t size=e->object.view.size,part_bytes=model->part_count*0x220u;
 uint8_t *p=e->object.view.bytes,*saved=malloc(size),*snapshot=malloc(size),*parts=malloc(part_bytes),*old_player=malloc(player->size);
 CHECK(saved&&snapshot&&parts&&old_player);
 memcpy(saved,p,size);memcpy(old_player,player->bytes,player->size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 const float *rate=enemy->b.canonical_rate;const float one=1;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 const unsigned side=p[0x17c3];CHECK(side<=1&&gh_enemy_entry_model_is_r103_balcony(model));
 memcpy(p+0x2f4,&(uint32_t){0x1500u},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
 m->b.effect=r103_md2_release;m->b.context=e->b.effects;
 gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+(flourish?0x6b8:0x144)),
   word(resource.bytes+(flourish?0x6c0:0x148)),0,10,2u*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){flourish?sweep_sample:20},4);memcpy(p+0x444,&one,4);memcpy(p+0x3a8,&one,4);
 CHECK(!gh_actor_motion_step_00157c18(m,one,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   (word(p+0x3ac)&0xffffu)==(flourish?sweep_mask:0x940u)&&m->sequence_time==(flourish?sweep_sample:20)&&m->motion.frames==(flourish?176:43));
 /* Supply the post-Take mask after the cooldown at 20A178. */
 if(!flourish)p[0x3ad]&=(uint8_t)~1u;
 memcpy(p+0x17ca,&(uint16_t){10},2);
 memcpy(p+0x2f4,&(uint32_t){0x20101},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(p+0x548,&(uint32_t){((flourish?sweep_saved-12u:286u)<<16)|322u},4);
 memcpy(p+0x17ac,&(uint32_t){flourish?sweep_saved:298u},4);memcpy(p+0x17b4,&(uint32_t){12},4);
 memcpy(p+0x54c,&(float){3},4);memset(p+0x17cc,0,4);memset(p+0x5b4,0,4);
 memcpy(p+0x5a8,&one,4);memcpy(p+0x760,&(float){3.0f},4);
 p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 *source=player;
 CHECK(gh_enemy_balcony_strike_post(enemy,player));
 memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
 reinforcement_rear_probe probe={.entry=e};
 m->b.effect=reinforcement_rear_release;m->b.context=&probe;
 m->b.sound=reinforcement_rear_sound;m->b.sound_context=&probe;
 const gh_actor_motion active=*m;
 gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;
 memcpy(e->b.save.bytes+0x1c,&(uint32_t){3500},4);
 memcpy(snapshot,p,size);
 gh_title_player_view fake=*player;
 for(unsigned bad=0;bad<(flourish?16u:9u);bad++){
  gh_enemy202_move rejected={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=30};
  if(bad==0)m->original_call.release_previous=0;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)p[0x41c]^=1;
  if(bad==3)p[0x3ac]^=1;
  if(bad==4)e->resource.source.generation++;
  if(bad==5)*source=&fake;
  if(bad==6)p[0x17ac]++;
  if(bad==7)m->b.borrowed_resource_snapshot_known=1;
  if(bad==8)p[0x17b4]=11;
  if(bad==9)m->motion.frames=175;
  if(bad==10)memcpy(p+0x3ac,&(uint16_t){0xdc0},2);
  if(bad==11)memcpy(p+0x3ac,&(uint16_t){0xdc2},2);
  if(bad==12)memcpy(p+0x3ac,&(uint16_t){0x8c0},2);
  if(bad==13)m->sequence_window=-1;
  if(bad==14)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x6bc);
  if(bad==15){m->sequence_time=105;memcpy(p+0x41c,&(float){105},4);}
  if(bad>=10&&bad<=12)CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0x540),
    word(resource.bytes+0x544),0,2,0x40u|2u*side));
  CHECK(gh_enemy202_move_00208be0(&rejected,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    !rejected.substate67_motion.active&&!probe.releases&&!probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p,snapshot,size);*m=active;e->resource=resource;*source=player;
 }
 gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=30};
 gh_actor_motion_call *c=&move.substate67_motion;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x306200&&probe.releases==1&&move.reaction_resource_offset==0x540&&
   !m->original_call.complete&&c->active&&!c->complete&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_actor_motion_call pending=*c;
 CHECK(gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,0x544,0,2,0x40u|2u*side,1));
 const gh_actor_motion pending_motion=*m;const uint32_t pending_score=word(e->b.save.bytes+0x1c);
 uint8_t pending_heat[sizeof(init->heat)];memcpy(pending_heat,init->heat,sizeof(pending_heat));
 /* This pure property check never steps the call: the saved invocation
  * remains authoritative while the old bound/complete flags are clear. */
 m->bound=m->complete=0;c->stage=3;
 CHECK(gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,0x544,0,2,0x40u|2u*side,1));
 *m=pending_motion;*c=pending;
 CHECK(!gh_actor_motion_matches_pending_enemy_call(e,c,m,resource.file_extent,0x544,0,2,0x40u|2u*side,1)&&
       !gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,resource.file_extent-3,0,2,0x40u|2u*side,1));
 for(unsigned bad=0;bad<24;bad++){
  if(bad==0)c->candidate_offset+=4;
  if(bad==1)c->motion_offset+=4;
  if(bad==2)c->next.resource_bytes--;
  if(bad==3)c->flags^=2;
  if(bad==4)c->blend_frames++;
  if(bad==5)c->release_previous=0;
  if(bad==6)c->next.model=NULL;
  if(bad==7)c->next.work=NULL;
  if(bad==8)c->next.resource++;
  if(bad==9)move.wait_resource.generation++;
  if(bad==10)p[0x17b4]=24;
  if(bad==11)c->start_frame_bits=0x3f800000;
  if(bad==12)c->current=NULL;
  if(bad==13)c->next.borrowed_resource_snapshot_known=1;
  if(bad==14)c->next.borrowed_resource_handle=1;
  if(bad==15)c->complete=1;
  if(bad==16)c->active=0;
  if(bad==17)e->resource.source.generation++;
  if(bad==18)m->b.borrowed_resource_snapshot_known=1;
  if(bad==19)model->motion_owner=NULL;
  if(bad==20)m->original_call.complete=1;
  if(bad==21)c->stage=4;
  if(bad==22)c->next.ik_globals=NULL;
  if(bad==23)c->next.borrowed_resource_owner=model;
  if(bad!=9&&bad!=10)CHECK(!gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,0x544,0,2,0x40u|2u*side,1));
  uint8_t invalid_motion[sizeof(*m)],invalid_call[sizeof(*c)];memcpy(snapshot,p,size);
  memcpy(invalid_motion,m,sizeof(invalid_motion));memcpy(invalid_call,c,sizeof(invalid_call));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    move.frontier==0x24da80&&probe.releases==1&&!probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected))&&
    !memcmp(snapshot,p,size)&&!memcmp(pending_heat,init->heat,sizeof(pending_heat))&&word(e->b.save.bytes+0x1c)==pending_score&&
    !memcmp(invalid_motion,m,sizeof(invalid_motion))&&!memcmp(invalid_call,c,sizeof(invalid_call)));
  *c=pending;move.wait_resource=resource.source;p[0x17b4]=12;e->resource=resource;
  m->b.borrowed_resource_snapshot_known=0;model->motion_owner=m;m->original_call.complete=0;
 }
 CHECK(gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,0x544,0,2,0x40u|2u*side,1));
 probe.resume=1;enemy->b.canonical_rate=NULL;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x2cba48&&move.state1_phase==31&&probe.releases==2&&probe.sounds==1&&
   c->complete&&m->original_call.complete&&m->original_call.release_previous&&
   m->motion.offset==word(resource.bytes+0x540)&&m->sequence_offset==word(resource.bytes+0x544)&&
   m->flags==(0x40u|2u*side)&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_actor_motion bound=*m;
 for(unsigned bad=0;bad<5;bad++){
  if(bad==0)m->original_call.candidate_offset++;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)m->blend_frames++;
  if(bad==3)e->resource.source.generation++;
  if(bad==4)p[0x17b4]=24;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    move.frontier==0x24da80&&probe.releases==2&&probe.sounds==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  *m=bound;e->resource=resource;p[0x17b4]=12;
 }
 CHECK(!check_reinforcement_rear_voice_pcm(disc,enemy));
 /* The deterministic sound probe isolates the three wait/yaw draws. */
 uint32_t draw[3];for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,draw+i));
 float prior_yaw,jitter,expected_yaw;memcpy(&prior_yaw,p+0x104,4);
 const uint32_t jitter_bits=gh_frame_jitter_bits_0031d020_word(draw[2]);memcpy(&jitter,&jitter_bits,4);
 fenv_t rounding;CHECK(!feholdexcept(&rounding)&&!fesetround(FE_TOWARDZERO));
 volatile float turn=jitter*0.5235988f,added=prior_yaw+turn;
 CHECK(!fesetenv(&rounding)&&!gh_id_angle_reference_001f7d48(added,&expected_yaw));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x157c18&&move.state1_phase==33&&probe.releases==2&&probe.sounds==2&&
   p[0x2f6]==3&&word(p+0x5f4)==(draw[1]%4?draw[0]%45+30:15)&&
   word(p+0x604)==0x40000000u&&word(p+0x600)==0x41200000u&&word(p+0x104)==word((const uint8_t *)&expected_yaw)&&!memcmp(&expected,&init->random,sizeof(expected)));
 enemy->b.canonical_rate=&one;CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 *source=NULL; /* The new rear C1 owns continuation after the Take expires. */
 CHECK(!gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.original_returned&&!move.frontier&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_enemy202_move following={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=6};
 CHECK(!gh_enemy202_move_bind_opacity(&following,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&following,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   following.original_returned&&!following.frontier&&following.wait_resource.owner&&
   following.reaction_resource_offset==0x540&&probe.sounds==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 enemy->b.canonical_rate=rate;init->random=random;memcpy(e->b.save.bytes+0x1c,&score,4);
 init->camera=identity;init->active_camera=old_camera;*source=old_source;e->resource=resource;
 *m=old_motion;memcpy(p,saved,size);memcpy(player->bytes,old_player,player->size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(old_player);free(parts);free(snapshot);free(saved);
 puts("PASS deferred R103 normal12 rear144/20 or6B8/107,120,151 ->540: fresh/pending/bound ownership, local0 PCM, exact waitMT, expired Take continuation");return 0;
}

/* Fresh, paused C1, bound and subsequent Move use the real deferred EM04. */
static int check_reinforcement_square_front(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player)
{
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 const gh_object_view resource=e->resource;const gh_game_mt original=init->random;
 const float *old_rate=enemy->b.canonical_rate;const float one=1;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[enemy->hitareas.units[0].index];
 const uint32_t old_score=word(e->b.save.bytes+0x1c);memcpy(e->b.save.bytes+0x1c,&(uint32_t){4500},4);
 uint8_t *p=e->object.view.bytes;const unsigned side=p[0x17c3];
 CHECK(gh_enemy_r103_grab_square_post(enemy,player));
 memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
 reinforcement_rear_probe probe={.entry=e};
 m->b.effect=reinforcement_rear_release;m->b.context=&probe;
 m->b.sound=reinforcement_rear_sound;m->b.sound_context=&probe;
 gh_game_mt expected=init->random;uint32_t selection,delay,short_wait;
 CHECK(!gh_game_mt_next_0030f348(&expected,&selection));
 gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=6};
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
  move.frontier==0x306200&&move.state1_phase==7&&probe.releases==1&&!probe.sounds&&
  move.reaction_resource_offset==0x2e0u+(selection&1u)*8u&&!m->original_call.complete&&
  move.substate67_motion.active&&!move.substate67_motion.complete&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_actor_motion_call pending=move.substate67_motion;const gh_actor_motion pending_motion=*m;
 const size_t row=move.reaction_resource_offset;
 for(unsigned bad=0;bad<8;bad++){
  if(bad==0)move.substate67_motion.candidate_offset+=4;
  if(bad==1)move.substate67_motion.release_previous=0;
  if(bad==2)move.substate67_motion.blend_frames++;
  if(bad==3)move.substate67_motion.flags^=2;
  if(bad==4)e->resource.source.generation++;
  if(bad==5)move.substate67_motion.next.borrowed_resource_snapshot_known=1;
  if(bad==6)move.substate67_motion.next.resource_bytes--;
  if(bad==7)p[0x17b4]=5;
  int denied=gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(!denied||probe.releases!=1||probe.sounds||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"R103 square negative case=%u result=%d pc=%x releases=%u sounds=%u\n",bad,denied,move.frontier,probe.releases,probe.sounds);
  CHECK(denied&&probe.releases==1&&!probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected)));
  move.substate67_motion=pending;*m=pending_motion;e->resource=resource;p[0x17b4]=6;
 }
 probe.resume=1;enemy->b.canonical_rate=NULL;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
  move.frontier==0x2cba48&&move.state1_phase==8&&probe.releases==2&&probe.sounds==1&&
  m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==2&&m->flags==2u*side&&
  m->motion.offset==word(resource.bytes+row)&&m->sequence_offset==word(resource.bytes+row+4)&&
  !memcmp(&expected,&init->random,sizeof(expected)));
 /* The actual EM27 bank authenticates both local0 variations. */
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 gh_boot_work loading=*e->b.work;memset((uint8_t *)&loading+0x5e4,0,4);int32_t bank=-1;int ready=0;
 CHECK(!gh_enemy_se_request_002cb278(rig.banks,&loading,0x227,&bank)&&bank>3);
 for(unsigned i=0;i<32&&!ready;i++)CHECK(!gh_dvd_pump(&rig.jobs)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&
  !gh_enemy_se_ready_002cb778(rig.banks,bank,&ready));
 CHECK(ready);gh_enemy_se_banks *old_banks=e->b.banks;e->b.banks=rig.banks;
 const gh_actor_motion bound=*m;
 for(unsigned variation=0;variation<2;variation++){
  linked_voice_environment env={0};linked_voice_random draws={.selection=variation};uint32_t key=0;gh_se_voice_info info;
  m->original_call.release_previous=0;
  CHECK(gh_se_voice_request_attached(rig.voices,&rig,&key,model,-1,bank,0,0,0,
   linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&!key&&!draws.calls);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig));*m=bound;
  CHECK(!gh_se_voice_request_attached(rig.voices,&rig,&key,model,-1,bank,0,0,0,
   linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&key&&draws.calls==1&&
   !gh_se_voice_query(rig.voices,key,&info)&&info.pending&&info.program==(int)variation&&info.bank==bank&&info.frames);
  e->resource.source.generation++;CHECK(gh_se_voice_update(rig.voices));e->resource=resource;
  CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,key,&info)&&info.native_voice&&!info.pending&&draws.calls==1);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig));
 }
 CHECK(!r103_md2_voice_close(&rig));e->b.banks=old_banks;
 CHECK(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&short_wait));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
  move.frontier==0x157c18&&move.state1_phase==12&&probe.releases==2&&probe.sounds==2&&p[0x2f6]==1&&
  word(p+0x5f4)==(short_wait%3u==0?20u:delay%45u+15u)&&word(p+0x604)==0x40000000u&&
  word(p+0x600)==0x41700000u&&!memcmp(&expected,&init->random,sizeof(expected)));
 enemy->b.canonical_rate=&one;CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));*source=NULL;
 CHECK(!gh_enemy202_move_00208be0(&move,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
  move.original_returned&&!move.frontier&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_enemy202_move following={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=6};
 CHECK(!gh_enemy202_move_bind_opacity(&following,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&following,enemy,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
  following.original_returned&&!following.frontier&&probe.sounds==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 *source=player;enemy->b.canonical_rate=old_rate;init->random=original;
 memcpy(e->b.save.bytes+0x1c,&old_score,4);init->camera=identity;init->active_camera=old_camera;
 return 0;
}

static int balcony_contact_case(gh_disc *disc,gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
    unsigned mirror,unsigned row,unsigned variant,unsigned square,unsigned low_rank,int surviving_leap)
{
    gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
    const int critical_square=square==2;
    const unsigned guard=row==0x39c,recoil=row==0x2e0,grab=row==0x50c,swing=row==0x6b8;
    const int leap=row==0x1b8,finish=row==0x2e8,partner=row==0x1c0,short_hit=row==0x150;
    const int restore=leap&&entry->request.entry_number==8;
    const int rear=row==0x144;
    const int idle=row==0x98,step=row==0xd4,turn=row==0xdc;
    const int stunned=row==0x5f0,rising=row==0x358;
    const int stagger=stunned||rising;
    const int lethal_rise=rising&&!low_rank,lethal_stun=stunned&&!low_rank;
    const unsigned hp=critical_square?286:rear?56:lethal_stun?5:short_hit?10:surviving_leap?322:lethal_rise?10:stagger?310:low_rank&&!guard?322:grab&&variant?48:swing||leap?5:finish?12:22;
    const unsigned power=critical_square?3:square?(recoil?3:4):12,rank=critical_square?5:partner?3:low_rank?2:square||swing||lethal_rise||lethal_stun||surviving_leap?3:5;
    const gh_actor_motion previous=*m;
    const gh_actor_model model=*live.model;
    const gh_game_mt random=init->random;
    uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220*model.part_count);
    uint8_t packet[0x64],heat[sizeof(init->heat)],raw[GH_TITLE_PLAYER_BYTES]={0};
    gh_title_player_view player={0};
    CHECK(saved&&parts&&body->size>=sizeof(packet)&&m->b.model==live.model&&
        !gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
    for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){square?0xb00:0x00010b00},4);
    if(!square)memcpy(raw+0x5e8,&(uint32_t){29},4);
    arena_front_probe probe={.entry=entry};
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    m->b.sound=arena_front_sound;m->b.sound_context=&probe;
    const uint8_t *r=m->b.resource;
    p[0x17c3]=(uint8_t)mirror;
    memcpy(p+0x2f4,&(uint32_t){stunned?0xf01:rising?0xd01:idle?0:step?0x01000900:turn?0x01000800:
        recoil||finish?0x101:guard?0x01006900:
        partner?0x6500:leap?0x4200:grab?0x4b00:swing||short_hit||rear?0x1500:0x1600},4);
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
        word(r+row+4+4*variant),0,recoil||finish?2:leap||turn?5:guard||stunned?3:10,2*mirror,1)&&
        !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;
    memcpy(p+0x430,&(float){lethal_stun?29.0f:stagger?3.0f:guard&&low_rank?2.0f:idle&&low_rank<3?0.0f:idle||step||turn?2.0f:grab&&low_rank?42.0f:
        rear?21.24999f:short_hit?13.5f:partner?15.0f:swing&&low_rank?60.0f:low_rank==4?18.0f:low_rank&&!finish?76.0f:recoil?44.0f:guard?(square?14.0f:2.0f):
        finish?2.0f:surviving_leap?20.0f:leap?12.0f:grab?(critical_square?22.499996f:21.0f):swing?91.0f:32.4f},4);
    memcpy(p+0x444,&(float){critical_square?1.5f:1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
        (word(p+0x3ac)&0xffff)==(rear?0x940:rising?0x208:guard?0xc0:swing&&low_rank?0xcc0:low_rank==4?0x9c1:low_rank||stunned?0:recoil?0x10:finish?0:leap?0x820:short_hit?0x880:grab?0x900:swing?0xdc2:0x9c1));
    memcpy(p+0x548,&(uint32_t){(hp<<16)|322u},4);
    memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
    memcpy(p+0x16d0,&(uint32_t){guard?0x04202402:stagger?0x04200082:idle||step?0x04200402:(low_rank&&low_rank!=4)||recoil||grab||leap||finish||short_hit||rear?0x04200002:0x04300002},4);
    memcpy(p+0x16d4,&(uint32_t){turn?0x08000001:(grab||swing||short_hit||rear)&&!low_rank?0x08000400:0x08000000},4);
    p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;
    p[0x17bb]=1;p[0x17bf]=3;p[0x17c1]=0;
    memcpy(p+0x760,&(uint32_t){1026756608},4);memcpy(p+0x104,&(uint32_t){3222190866u},4);
    memcpy(actor->view.alias_f0,(uint32_t[]){1101486545,1023546272,3266915923u},12);
    memcpy(player.alias_f0,(uint32_t[]){1100972353,1023546272,3267006854u},12);
    memcpy(p+0x173c,&(float){8},4);
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){square?100:10},2);
    memcpy(body->bytes+0x46,&(uint16_t){square?7:0x12},2);memcpy(body->bytes+0x4c,&power,4);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
    init->heat[0x10]=0;
    if(critical_square||leap||finish||low_rank||stagger||rear){
        p[0x17b8]=2;
        memset(p+0x17ca,0,2);memset(p+0x16e8,0,4);memset(p+0x16ec,0,4);
    }
    gh_game_mt expected=init->random;
    gh_enemy202_hit_call hit={0};
    uint32_t delay=0,roll=0;
    if(recoil){
        /* Select the facing retry at 20D30C. The timer precedes the 7C cue. */
        uint32_t first,threshold,retry;
        for(unsigned seed=1;;seed++){
            CHECK(seed<1024);
            gh_game_mt_seed_0030f2b0(&init->random,seed);
            expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&first)&&
                !gh_game_mt_next_0030f348(&expected,&threshold)&&
                !gh_game_mt_next_0030f348(&expected,&retry));
            if((first&15)!=3&&(threshold&3)==1&&!(retry&3))break;
        }
        CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,rank,&expected,&delay,&pc));
    }
    if(leap){
        /* 20DB14 uses selector two with either a live or clamped HP value.
         * Only a zero low pair restores the saved HP and selects 0901. */
        for(unsigned seed=1;;seed++){
            CHECK(seed<256);
            gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if((!(roll&3u))==restore)break;
        }
    }
    if(idle&&low_rank<3)memcpy(p+0x2f4,&(uint32_t){low_rank==1?0x1500:0x1600},4);
    if(finish&&low_rank==3){
        p[0x16d1]|=8;memcpy(p+0x16ec,&(uint32_t){147},4);
    }
    if(stagger){
        memcpy(p+0x17cc,&(float){30},4);
        memcpy(p+0x17ac,&(uint32_t){hp+12},4);memcpy(p+0x17b4,&(uint32_t){12},4);
        /* 20B630 draws twice at rank three. Stun still blocks recovery. */
        if(rising)CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
        if(lethal_rise)CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
    }else if(low_rank&&!guard&&low_rank!=4){
        p[0x17bf]=0; /* isolate the two probes below the 20D140 threshold */
        memcpy(p+0x5a8,&(float){1},4);
        /* 20D398 -> refund, 20CEC4 -> dodge, or both decline and
         * 20D140 increments 17BF before the standing recoil. */
        for(unsigned seed=1;;seed++){
            CHECK(seed<1024);
            gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if(!(roll&3u)){if(low_rank==1)break;continue;}
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if((roll&15u)==3){if(low_rank==2)break;continue;}
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if(low_rank==3)break;
        }
    }
    uint8_t expected_square_heat[sizeof(init->heat)];
    if(critical_square){
        memcpy(actor->view.alias_f0,(uint32_t[]){1073669597,1023546272,3266285695u},12);
        memcpy(player.alias_f0,(uint32_t[]){1067723515,1023546272,3266186716u},12);
        memcpy(p+0x104,&(uint32_t){3208316513u},4);memcpy(p+0x760,&(uint32_t){1019089280},4);
        memset(p+0x173c,0,4);memset(p+0x17a4,0,8);memset(p+0x5b4,0,8);
        uint8_t *pre=malloc(actor->view.size);CHECK(pre);memcpy(pre,p,actor->view.size);
        const gh_actor_motion active=*m;const gh_object_view resource=entry->resource;
        uint8_t take[0x64],preheat[sizeof(init->heat)];memcpy(take,body->bytes,sizeof(take));memcpy(preheat,init->heat,sizeof(preheat));
        for(unsigned bad=0;bad<14;bad++){
            if(bad==0)m->original_call.release_previous=0;
            if(bad==1)m->original_call.candidate_offset++;
            if(bad==2)entry->resource.source.generation++;
            if(bad==3)m->sequence_time=19;
            if(bad==4)p[0x41c]^=1;
            if(bad==5)p[0x17ca]=1;
            if(bad==6)p[0x17bc]=1;
            if(bad==7)body->bytes[0x44]++;
            if(bad==8)body->bytes[0x4c]=4;
            if(bad==9)body->bytes[0x60]=1;
            if(bad==10)m->b.borrowed_resource_snapshot_known=1;
            if(bad==11)memcpy(p+0x16e8,&(uint32_t){196},4);
            if(bad==12)memcpy(p+0x54a,&(uint16_t){6},2);
            uint8_t *rejected=malloc(actor->view.size);CHECK(rejected);memcpy(rejected,p,actor->view.size);
            gh_enemy202_hit_call no={0};
            CHECK(gh_enemy202_hit_0020a178(&no,enemy,&player,bad==13?4:rank,&pc)&&!no.phase&&
                !memcmp(rejected,p,actor->view.size)&&!memcmp(preheat,init->heat,sizeof(preheat))&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            free(rejected);memcpy(p,pre,actor->view.size);*m=active;entry->resource=resource;memcpy(body->bytes,take,sizeof(take));
        }
        memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
        CHECK(!gh_game_heat_gain_002a9978(init,entry->b.work,entry->b.save,0.8f,&pc)&&
            !gh_game_heat_gain_002a9978(init,entry->b.work,entry->b.save,1,&pc));
        memcpy(expected_square_heat,init->heat,sizeof(expected_square_heat));
        memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
        gh_game_scene_tables *actors=enemy->b.actors;enemy->b.actors=NULL;
        CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x131e10&&hit.phase==4&&
            (word(p+0x548)>>16)==280&&word(p+0x17ac)==286&&word(p+0x17b4)==6&&word(p+0x16e8)==5&&
            !memcmp(expected_square_heat,init->heat,sizeof(expected_square_heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
        enemy->b.actors=actors;free(pre);
    }
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
    if(critical_square){
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&!hit.effect&&word(p+0x2f4)==0x101&&
            word(p+0x17ac)==286&&word(p+0x17b4)==6&&(word(p+0x548)>>16)==280&&word(p+0x16e8)==5&&
            word(body->bytes+0x4c)==3&&gh_enemy_r103_grab_square_post(enemy,&player)&&
            gh_enemy_em27_critical_post(live.model)&&!memcmp(expected_square_heat,init->heat,sizeof(expected_square_heat)));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(p+0x548)>>16)==280);
        CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==24&&word(p+0x5b8)==0x42b40000u&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
        hit.phase=9;
        CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
            hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
        CHECK(!check_reinforcement_square_front(disc,enemy,&player));
    }else if(stagger){
        if(status||pc||word(p+0x2f4)!=0x701||memcmp(&expected,&init->random,sizeof(expected)))
            fprintf(stderr,"stagger row%X pc%X phase%u state%X rng%u expected%u\n",
                row,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        const unsigned remaining=lethal_rise||lethal_stun?0:hp-12;
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==remaining);
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(p+0x548)>>16)==remaining);
        if(rising||lethal_stun){
            CHECK(gh_enemy_r105_kick_fall(enemy));
            m->original_call.candidate_offset++;
            CHECK(!gh_enemy_r105_kick_fall(enemy));
            m->original_call.candidate_offset--;
            p[0x3ac]^=1;
            CHECK(!gh_enemy_r105_kick_fall(enemy));
        }
    }else if(low_rank==4){
      /* 20BF08 sees bit 100 in 9C1. Give12 -> 20BFCC -> 20BFFC
         * starts 0701 because this hit interrupted 1600. */
      CHECK((word(p + 0x3ac) & 0xffffu) == 0x9c1 && !status && !pc && hit.phase == 5 && hit.reacted &&
            word(p + 0x2f4) == 0x701 && word(p + 0x17ac) == 322 && word(p + 0x17b4) == 24 &&
            (word(p + 0x548) >> 16) == 298 && word(p + 0x16e8) == 20);
    }else if(low_rank&&!guard){
        const uint32_t action=low_rank==1?0x7000u:low_rank==2?0xa00u:0x101u;
        if(status||word(p+0x2f4)!=action||memcmp(&expected,&init->random,sizeof(expected)))
            fprintf(stderr,"rank2 %X trial%u pc%X phase%u action%X rng%u expected%u\n",
                row,low_rank,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==(low_rank==3)&&word(p+0x2f4)==action&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==(low_rank==3?310:322)&&
            word(p+0x16e8)==(finish&&low_rank==3?0u:20u)&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&word(p+0x2f4)==action);
        if(swing||partner){
            CHECK(gh_enemy_em27_counter_sample(enemy,p));
            m->original_call.release_previous=0;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));m->original_call.release_previous=1;
            p[0x3ad]^=4;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));p[0x3ad]^=4;
            m->original_call.candidate_offset+=4;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));m->original_call.candidate_offset-=4;
            CHECK(gh_enemy_em27_counter_sample(enemy,p));
        }
    }else if(guard||recoil){
        uint32_t reset;
        if(guard&&low_rank)delay=0x41000000u;
        else if(!recoil){
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            delay=gh_frame_unit_bits_0030f518_word(roll)<=0x3f000000u?0:0x41000000u;
        }
        if(pc!=0x2cba48)fprintf(stderr,"contact row%X power%u pc%X phase%u state%X rng%u vs %u\n",
            row,power,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        CHECK(status&&pc==0x2cba48&&probe.calls==1&&word(p+0x17ac)==22&&word(p+0x17b4)==power&&
            (word(p+0x548)>>16)==22&&word(p+0x2f4)==0x01006900&&
            word(p+0x173c)==delay&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        const gh_enemy202_hit_call paused=hit;
        if(!recoil){
            m->original_call.release_previous=0;
            CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x274238&&probe.calls==1);
            m->original_call.release_previous=1;hit=paused;
        }
        CHECK(!gh_game_mt_next_0030f348(&expected,&reset)&&
            !gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.phase==5&&!pc&&
            probe.calls==2&&p[0x17bf]==reset%3&&(word(p+0x548)>>16)==22);
    }else if(leap||finish||short_hit){
        const unsigned remaining=restore?hp:surviving_leap?hp-12:0;
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==!restore&&
            word(p+0x2f4)==(restore?0x901:0x701)&&word(p+0x17ac)==hp&&
            word(p+0x17b4)==12&&(word(p+0x548)>>16)==remaining);
        CHECK(gh_enemy_em27_fall_recovery_post(enemy,&player)==restore&&
            gh_enemy_r105_kick_fall(enemy)==!restore);
        if(restore&&surviving_leap){
            /* 2740D8 chooses the mirror after Take. 255894 and 255CE0
             * must both retain the MD0 and reject swapped candidates. */
            for(unsigned side=0;side<2;side++)for(unsigned landing=0;landing<2;landing++){
                const unsigned at=landing?0x5d8:0x5d0,mix=landing?0:3;
                const unsigned mot=word(r+at),seq=word(r+at+4);
                p[0x2f6]=(uint8_t)(2*landing);p[0x17c3]=(uint8_t)side;
                CHECK(gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq+4,0,mix,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix+1,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix,2*(1-side)));
            }
            p[0x2f6]=p[0x17c3]=0;
        }
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&
            word(p+0x17ac)==hp&&(word(p+0x548)>>16)==remaining);
        m->original_call.candidate_offset++;
        CHECK(!gh_enemy_em27_fall_recovery_post(enemy,&player)&&!gh_enemy_r105_kick_fall(enemy));
        m->original_call.candidate_offset--;
        p[0x3ac]^=1;
        CHECK(!gh_enemy_em27_fall_recovery_post(enemy,&player)&&!gh_enemy_r105_kick_fall(enemy));
    }else if(rear){
        CHECK(!check_reinforcement_triangle_rear(disc,enemy,&player,0));
        CHECK(!check_reinforcement_triangle_rear(disc,enemy,&player,107));
        CHECK(!check_reinforcement_triangle_rear(disc,enemy,&player,120));
        CHECK(!check_reinforcement_triangle_rear(disc,enemy,&player,151));
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==56&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==32&&
            gh_enemy_em27_critical_post(live.model)&&!memcmp(&expected,&init->random,sizeof(expected)));
        /* Independent 24E980 rear-bind component. The critical Give12
         * selected 0701 above and does not itself enter this recoil. */
        memcpy(p + 0x2f4, &(uint32_t){0x101}, 4);
        CHECK(!gh_enemy_em27_critical_post(live.model));
        memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)&0xffb1dbbbu},4);
        CHECK(word(p+0x16d4)==0x08000000u&&word(p+0x16d0)==0x04200002u&&!p[0x622]&&p[0x17b8]==2);
        /* 24E980 binds the same 540 C1 on the following ordinary kick. */
        const unsigned flags=0x40u|2u*mirror;
        for(unsigned i=0;i<2;i++){
            p[0x2f6]=2;
            CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags^2u));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,3,flags));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x53c),0,2,flags));
            p[0x17ac]--;
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags));
            p[0x17ac]++;
            gh_actor_motion_call start={0};
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,m,&m->b,word(r+0x540),word(r+0x544),0,2,flags,1)&&
                !gh_actor_motion_call_step_002a8578(&start)&&start.complete);
            CHECK(!check_reinforcement_rear_voice_pcm(disc,enemy));
            if(!i)CHECK(!check_reinforcement_rear_stun(disc,enemy,&player));
            if(!i){
                memcpy(p+0x430,&(float){3},4);
                CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&!(word(p+0x3ac)&0xffff));
                memcpy(p+0x17ac,&(uint32_t){32},4);memcpy(p+0x17b4,&(uint32_t){12},4);
                memcpy(p+0x54a,&(uint16_t){20},2);
            }
        }
        /* Component inputs for the later 257D34 get-up after 5E0/5E8. */
        memcpy(p+0x2f4,&(uint32_t){0xd01},4);memcpy(p+0x3ac,&(uint16_t){0x218},2);
        memcpy(p+0x17cc,&(float){45},4);p[0x16d0]|=0x80;
        CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x368),word(r+0x36c),0,10,2*mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*(1-mirror)));
        p[0x17ac]--;
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*mirror));
    }else if(grab&&hp>24){
        /* Selector two bypasses CB18. SEQ100 precludes both later rolls. */
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==hp-24&&
            gh_enemy_em27_critical_post(live.model));
        m->original_call.candidate_offset++;
        CHECK(!gh_enemy_em27_critical_post(live.model));
        m->original_call.candidate_offset--;
        p[0x3ac]^=1;
        CHECK(!gh_enemy_em27_critical_post(live.model));
    }else{
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==24&&!(word(p+0x548)>>16)&&
            word(body->bytes+0x4c)==12&&!probe.calls);
        /* Move sets 17B0 after Take. Only 271CF8 sees both full timers. */
        p[0x17b0]=15;
        CHECK(gh_enemy_r105_kick_fall(enemy)&&gh_enemy_em27_critical_post(live.model));
        --p[0x17b0];--p[0x17ca];
        CHECK(gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        ++p[0x17b0];++p[0x17ca];
        p[0x17ac]=25;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        p[0x17ac]=(uint8_t)hp;p[0x3ac]^=1;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        p[0x3ac]^=1;m->sequence_time=33.6f;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
    }
    CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
    *source=old;init->random=random;*m=previous;*live.model=model;
    memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
    for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
    free(parts);free(saved);
    return 0;
}

/* Shared actual EM04/EM27 pressure transport. Gameplay callback probes
 * isolate receive ordering; this muted real PCM path separately proves the
 * original F7/no-variant and local14/one-variant draws and resource lifetime. */
static int check_r103_em27_pressure_pcm(gh_disc *disc,gh_enemy_actor *enemy,
 const gh_motion_sound_request *request,unsigned variation)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 gh_game_init_state *init=e->b.init;uint8_t *a=model->root.bytes;
 CHECK(request&&request->model==model&&request->actor==&e->object.view&&
  !request->sequence_owner&&request->bank>=0&&request->bank<=1&&
  request->program==(request->bank?0x14:0xf7)&&variation<=1);
 const int local=request->bank;const gh_object_view resource=e->resource;const gh_actor_motion active=*m;
 const gh_game_mt before=init->random;const size_t size=model->root.size;uint8_t *saved=malloc(size);CHECK(saved);memcpy(saved,a,size);
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 gh_boot_work loading=*e->b.work;memset((uint8_t *)&loading+0x5e4,0,4);int32_t bank=-1;int ready=0;
 CHECK(!gh_enemy_se_request_002cb278(rig.banks,&loading,0x227,&bank)&&bank>3);
 for(unsigned i=0;i<32&&!ready;i++)CHECK(!gh_dvd_pump(&rig.jobs)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&
  !gh_enemy_se_ready_002cb778(rig.banks,bank,&ready));
 CHECK(ready);gh_enemy_se_banks *old_banks=e->b.banks;e->b.banks=rig.banks;
 linked_voice_environment env={0};linked_voice_random draws={.selection=variation};uint32_t voice=0;gh_se_voice_info info;
 for(unsigned bad=0;bad<(local?9u:8u);bad++){
  if(bad==0)m->original_call.release_previous=0;
  if(bad==1)e->resource.source.generation++;
  if(bad==2)a[0x17b4]++;
  if(bad==3)memcpy(a+0x16e8,&(uint32_t){200},4);
  if(bad==4)a[0x17ac]++;
  if(bad==5)memset(a+0x54c,0,4);
  if(bad==6)a[0x41c]^=1;
  if(bad==7)a[0x17bc]=1;
  CHECK(gh_se_voice_request_attached(rig.voices,&rig,request,model,-1,local?(bad==8?bank+1:bank):0,
   local?0x14:0xf7,0,0,linked_voice_probe,&env,linked_voice_draw,&draws,&voice)&&!voice&&!draws.calls);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers);
  *m=active;e->resource=resource;memcpy(a,saved,size);
 }
 CHECK(!gh_se_voice_request_attached(rig.voices,&rig,request,model,-1,local?bank:0,
  local?0x14:0xf7,0,0,linked_voice_probe,&env,linked_voice_draw,&draws,&voice)&&voice&&
  !gh_se_voice_query(rig.voices,voice,&info)&&info.pending&&info.frames&&
  info.bank==(local?bank:0)&&info.program==(local?0x14+(int)variation:0xf7)&&
  info.rate==(local?11025u:16000u)&&draws.calls==(unsigned)local);
 /* Queued PCM keeps the original producer resource after pressure resets
  * and the victim changes reaction, but refuses a replaced generation. */
 memset(a+0x2f4,0,4);memset(a+0x16e8,0,4);e->resource.source.generation++;
 CHECK(gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,voice,&info)&&info.pending&&!info.native_voice);
 e->resource=resource;
 CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,voice,&info)&&!info.pending&&info.native_voice&&draws.calls==(unsigned)local);
 CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers&&!r103_md2_voice_close(&rig));
 e->b.banks=old_banks;*m=active;memcpy(a,saved,size);free(saved);
 CHECK(!memcmp(&before,&init->random,sizeof(before)));return 0;
}

/* Actual ac5888: genuine SetEm8/9, own1B8/C1, normal Triangle12.
 * Fresh Take and the retained phase2 frontier must produce the same24 debit. */
static int check_balcony_leap_critical(gh_disc *disc,gh_enemy_ems *owner,gh_game_init_state *init,
 gh_game_title_player *actor,const void *core,size_t core_size,const gh_bundle *room)
{
 gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=live.model;
 const gh_actor_motion original_motion=*m;const gh_actor_model original_model=*model;
 const gh_object_view resource=e->resource;const gh_game_mt random=init->random;
 const uint32_t score=word(e->b.save.bytes+0x1c);memcpy(e->b.save.bytes+0x1c,&(uint32_t){4188},4);
 const uint32_t manager=word(init->enemies+0x514);memset(init->enemies+0x514,0,4);
 const float *old_rate=enemy->b.canonical_rate;const float one=1;
 gh_game_effects *old_effects=e->b.effects,*old_binding_effects=enemy->b.entry.effects;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,NULL,1};
 const size_t size=actor->view.size,part_bytes=model->part_count*0x220u;
 uint8_t *p=actor->view.bytes,*saved=malloc(size),*bound=malloc(size),*rejected=malloc(size),*parts=malloc(part_bytes);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},packet[0x64],heat[sizeof(init->heat)];gh_title_player_view player={0};
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&bound&&rejected&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 memcpy(player.alias_f0,(uint32_t[]){3212417955u,1023546272,3266616849u},12);opacity.current_player=&player;
 memcpy(p+0x2f4,&(uint32_t){0x4200},4);p[0x17c3]=0;
 m->b.effect=r103_md2_release;m->b.context=e->b.effects;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x1b8),
  word(resource.bytes+0x1bc),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){24},4);memcpy(p+0x444,&one,4);memcpy(p+0x3a8,&one,4);
 int ended=0;CHECK(!gh_actor_motion_step_00157c18(m,one,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  (word(p+0x3ac)&0xffffu)==0x920&&m->sequence_time==24&&m->sequence_window==1&&m->motion.frames==61);
 memcpy(actor->view.alias_f0,(uint32_t[]){3205500640u,1023546272,3266457110u},12);
 memcpy(p+0x104,&(uint32_t){3224894324u},4);memcpy(p+0x760,&(uint32_t){1030954240},4);
 memcpy(p+0x548,&(uint32_t){(202u<<16)|322u},4);memcpy(p+0x17ac,&(uint32_t){226},4);memcpy(p+0x17b4,&(uint32_t){24},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memset(p+0x54c,0,4);memset(p+0x1734,0,4);memset(p+0x173c,0,8);memset(p+0x17cc,0,4);
 memset(p+0x17ca,0,2);memset(p+0x16e8,0,8);memset(p+0x17a4,0,8);memset(p+0x5b4,0,8);
 memcpy(p+0x5a8,&one,4);p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);memcpy(body->bytes+0x46,&(uint16_t){0x12},2);
 memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
 const gh_actor_motion active=*m;memcpy(bound,p,size);uint8_t take[0x64];memcpy(take,body->bytes,sizeof(take));
 for(unsigned bad=0;bad<16;bad++){
  memcpy(p,bound,size);*m=active;e->resource=resource;memcpy(body->bytes,take,sizeof(take));
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;init->random=random;
  if(bad==0)m->original_call.release_previous=0;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)e->resource.source.generation++;
  if(bad==3)m->sequence_time=21;
  if(bad==4)p[0x41c]^=1;
  if(bad==5)p[0x17ca]=1;
  if(bad==6)p[0x17bc]=1;
  if(bad==7)body->bytes[0x44]++;
  if(bad==8)body->bytes[0x4c]=24;
  if(bad==9)body->bytes[0x60]=1;
  if(bad==10)m->b.borrowed_resource_snapshot_known=1;
  if(bad==11)p[0x17b8]=1;
  if(bad==12)memcpy(p+0x54a,&(uint16_t){24},2);
  if(bad==13)p[0x3ad]^=1;
  if(bad==14)m->original_call.blend_frames=6;
  memcpy(rejected,p,size);uint8_t before_heat[sizeof(heat)];memcpy(before_heat,init->heat,sizeof(heat));
  gh_enemy202_hit_call denied={0};
  CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player,bad==15?3:5,&pc)&&!denied.phase&&
   !memcmp(rejected,p,size)&&!memcmp(before_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
 }
 /* Positive HP25 is the nonlethal boundary; HP24 above remains refused. */
 for(unsigned trial=0;trial<8;trial++){
  memcpy(p,bound,size);*m=active;e->resource=resource;memcpy(body->bytes,take,sizeof(take));init->random=random;
  const unsigned starting_pressure=trial==3?180u:trial==4?181u:trial>=5?200u:0u;
  const unsigned starting_hold=trial==6?1u:0u,next_pressure=starting_pressure+(starting_hold?0u:20u);
  const int crosses=next_pressure>200;
  memcpy(p+0x16e8,&starting_pressure,4);memcpy(p+0x16ec,&starting_hold,4);
  arena_front_probe pressure_probe={.entry=e};
  if(crosses){m->b.sound=arena_pressure_sound;m->b.sound_context=&pressure_probe;}
  const unsigned hp=trial==2?25u:202u;memcpy(p+0x54a,&(uint16_t){hp},2);
  memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);
  CHECK(!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,2,&pc)&&!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,1,&pc));
  uint8_t expected_heat[sizeof(heat)];memcpy(expected_heat,init->heat,sizeof(heat));
  memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);
  gh_enemy202_hit_call hit={0};
  if(trial==1||trial==7){
   CHECK(!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,2,&pc));
   memcpy(p+0x17ca,&(uint16_t){10},2);hit.phase=2;hit.effect=0x12;
  }
  if(crosses)for(unsigned pass=0;pass<2;pass++){
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&
    hit.phase==40+pass&&pressure_probe.calls==2*pass+1&&word(p+0x16e8)==next_pressure&&!word(p+0x16ec)&&
    (word(p+0x54a)&0xffffu)==hp-24u&&word(p+0x17ac)==hp&&word(p+0x17b4)==24&&
    word(p+0x2f4)==0x14200u&&word(p+0x54c)==0x40400000u&&gh_enemy_r103_leap_pressure_voice(model)&&
    !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
   if(trial==4||trial==5)CHECK(!check_r103_em27_pressure_pcm(disc,enemy,&hit.pressure_sound,trial&1u));
   const gh_enemy202_hit_call pending=hit;const gh_actor_motion pending_motion=*m;
   memcpy(rejected,p,size);uint8_t pending_heat[sizeof(heat)];memcpy(pending_heat,init->heat,sizeof(heat));
   for(unsigned bad=0;bad<9;bad++){
    if(bad==0)m->original_call.release_previous=0;
    if(bad==1)e->resource.source.generation++;
    if(bad==2)p[0x17ac]++;
    if(bad==3)p[0x17b4]++;
    if(bad==4)hit.effect=0;
    if(bad==5)memcpy(p+0x16e8,&(uint32_t){200},4);
    if(bad==6)hit.pressure_sound.program++;
    if(bad==7)hit.pressure_sound.actor=NULL;
    if(bad==8)m->sequence_window=-1;
    uint8_t *invalid=malloc(size);CHECK(invalid);memcpy(invalid,p,size);
    CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pressure_probe.calls==2*pass+1&&
     !memcmp(invalid,p,size)&&!memcmp(pending_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
    free(invalid);hit=pending;*m=pending_motion;e->resource=resource;memcpy(p,rejected,size);
   }
  }
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x12&&
   word(p+0x2f4)==0x701&&(word(p+0x54a)&0xffffu)==hp-24u&&word(p+0x17ac)==hp&&word(p+0x17b4)==24&&
   word(p+0x17a4)==24&&word(p+0x17a8)==24&&word(p+0x16e8)==(crosses?0u:next_pressure)&&
   word(p+0x16ec)==(crosses?300u:starting_hold)&&pressure_probe.calls==(crosses?4u:0u)&&
   (word(p+0x17ca)&0xffffu)==10&&
   !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random))&&
   gh_enemy_r103_leap_critical_post(model)&&gh_enemy_em27_critical_post(model));
  memcpy(rejected,p,size);
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(rejected,p,size)&&
   !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  gh_game_mt expected=random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(36u<<(draw&1u))&&
   word(p+0x5b8)==0x42b40000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));hit.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
   hit.impact.index==0x12&&hit.impact.heat_after_critical&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!arena_critical_voice(enemy,disc,e->b.boot_elf,e->b.boot_elf_bytes));
  if(trial&&trial!=5)continue;
  /* Retain complete native effects/camera dependencies beyond C1. */
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
  CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
  e->b.effects=enemy->b.entry.effects=effects;enemy->b.canonical_rate=&one;
  gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=e->b.work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  reinforcement_rear_probe probe={.entry=e};m->b.effect=reinforcement_rear_release;m->b.context=&probe;
  m->b.sound=reinforcement_rear_sound;m->b.sound_context=&probe;
  memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
  gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,.state1_phase=6,.wait_resource=resource.source};
  CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   fall.frontier==0x306200&&fall.state1_phase==7&&probe.releases==1&&!probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_call pending=fall.substate67_motion;const gh_actor_motion pending_motion=*m;
  fall.substate67_motion.release_previous=0;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&probe.releases==1&&!probe.sounds);
  fall.substate67_motion=pending;*m=pending_motion;probe.resume=1;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   fall.frontier==0x2a8608&&fall.state1_phase==8&&probe.releases==2&&!probe.sounds&&fall.substate67_motion.complete&&
   m->motion.offset==word(resource.bytes+0x5e0)&&m->sequence_offset==word(resource.bytes+0x5e4)&&
   m->original_call.release_previous&&m->blend_frames==5&&!m->flags&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_move_bind_impact(&fall,&fx));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   fall.frontier==0x2cba48&&fall.state1_phase==9&&probe.sounds==1&&fall.death_effect_create.complete&&
   fall.death_effect_create.count==6&&fall.death_effect_create.request.bank==0x58&&fall.death_effect_create.request.index==0x2f);
  gh_game_mt after_fx=init->random;
  /* Genuine local0 PCM captures the completed5E0 resource. */
  r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
  gh_boot_work loading=*e->b.work;memset((uint8_t *)&loading+0x5e4,0,4);int32_t bank=-1;int ready=0;
  CHECK(!gh_enemy_se_request_002cb278(rig.banks,&loading,0x227,&bank)&&bank>3);
  for(unsigned j=0;j<32&&!ready;j++)CHECK(!gh_dvd_pump(&rig.jobs)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&
   !gh_enemy_se_ready_002cb778(rig.banks,bank,&ready));
  CHECK(ready);gh_enemy_se_banks *banks=e->b.banks;e->b.banks=rig.banks;
  linked_voice_environment env={0};linked_voice_random draws={0};uint32_t key=0;gh_se_voice_info info;
  CHECK(!gh_se_voice_request_attached(rig.voices,&rig,&key,model,-1,bank,0,0,0,
   linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&key&&draws.calls==1);
  e->resource.source.generation++;CHECK(gh_se_voice_update(rig.voices));e->resource=resource;
  CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,key,&info)&&info.native_voice&&!info.pending&&draws.calls==1);
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!r103_md2_voice_close(&rig));e->b.banks=banks;
  /* Original 268788 consumes two seeds for 58:07 when the timer
   * first starts. The three additional 58:0F emitters have fixed seeds. */
  if(crosses)for(unsigned i=0;i<2;i++)CHECK(!gh_game_mt_next_0030f348(&after_fx,&draw));
  CHECK(!gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&fall.original_returned&&
   !!(word(p+0x16d0)&0x800u)==crosses&&(!crosses||(fall.timer_effect_create.complete&&
   fall.timer_effect_create.request.index==0xf&&fall.timer_effect_create.count==3))&&
   probe.releases==2&&probe.sounds==2&&word(p+0x2f4)==0x10701u&&!memcmp(&after_fx,&init->random,sizeof(after_fx)));
  *source=NULL;
  gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,.state1_phase=6,.wait_resource=resource.source};
  CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity)&&!gh_enemy202_move_bind_impact(&next,&fx));
  CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&next.original_returned&&
   probe.sounds==2&&!memcmp(&after_fx,&init->random,sizeof(after_fx)));*source=&player;
  gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
  e->b.effects=old_effects;enemy->b.entry.effects=old_binding_effects;
 }
 *source=previous;e->resource=resource;e->b.effects=old_effects;enemy->b.entry.effects=old_binding_effects;
 enemy->b.canonical_rate=old_rate;init->random=random;memcpy(init->heat,heat,sizeof(heat));
 memcpy(init->enemies+0x514,&manager,4);memcpy(e->b.save.bytes+0x1c,&score,4);
 init->camera=identity;init->active_camera=old_camera;memcpy(p,saved,size);memcpy(body->bytes,packet,sizeof(packet));
 *m=original_motion;*model=original_model;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(parts);free(rejected);free(bound);free(saved);
 puts("PASS R103 own1B8/24 SEQ920 Triangle12->24: fresh/phase2,202->178,25->1,no refund MT,critical PCM,5E0 C1/effects/full Move");return 0;
}

/* The original attack choice has published1600 before replacing2E0.
 * Component input is that observed handoff; original C1/48 samples/Take run. */
/* A new Give12 after the independently tested26F120 rear recovery.
 * Start from a genuine criticalTake/540 C1, supply that component's
 * recorded live-timer boundary, then exercise real Take, fresh Move,
 * native fall FX and muted local0 PCM. No current tr fixture is changed. */
static int check_r103_rear_retaken(gh_disc *disc,gh_enemy_ems *owner,gh_game_init_state *init,
 unsigned stamp,const void *core,size_t core_size,const gh_bundle *room)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_actor_model *model=live.model;const gh_actor_motion old_motion=*m;const gh_actor_model old_model=*model;
 const gh_object_view resource=e->resource;const gh_game_mt original_random=init->random;
 const float *old_rate=enemy->b.canonical_rate;const float one=1;
 gh_game_effects *old_effects=e->b.effects,*old_binding_effects=enemy->b.entry.effects;
 const size_t size=actor->view.size,part_bytes=model->part_count*0x220u;
 uint8_t *p=actor->view.bytes,*saved=malloc(size),*before=malloc(size),*carry=malloc(size),*parts=malloc(part_bytes);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64],heat[sizeof(init->heat)];
 CHECK(saved&&before&&carry&&parts);memcpy(saved,p,size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 const uint32_t old_score=word(e->b.save.bytes+0x1c),manager=word(init->enemies+0x514),suppress=word(init->enemies+0x538);
 memset(init->enemies+0x514,0,4);memset(init->enemies+0x538,0,4);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
 memcpy(player.alias_f0,(float[]){0,0,6},12);
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,size);*m=old_motion;*model=old_model;model->motion_owner=m;init->random=original_random;e->resource=resource;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
  CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
  e->b.effects=enemy->b.entry.effects=effects;enemy->b.canonical_rate=&one;
  gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=e->b.work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  reinforcement_rear_probe probe={.entry=e,.resume=1};m->b.effect=reinforcement_rear_release;m->b.context=&probe;
  m->b.sound=twin_attack_sample_sound;m->b.sound_context=model;
  memset(init->heat,0,sizeof(init->heat));memcpy(e->b.save.bytes+0x1c,&(uint32_t){4452},4);
  memcpy(p+0x2f4,&(uint32_t){0x1500},4);p[0x17c3]=(uint8_t)mirror;p[0x622]=0;
  memcpy(p+0x548,&(uint32_t){(56u<<16)|621u},4);memset(p+0x54c,0,4);
  memset(p+0x17ac,0,4);memset(p+0x17b4,0,4);memset(p+0x17ca,0,6);memset(p+0x16e8,0,8);
  memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);memset(p+0x568,0,2);
  memset(p+0x570,0,8);memset(p+0x3ae,0,2);memset(p+0x410,0,8);memset(p+0x424,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
  p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;p[0x17bf]=3;p[0x17c1]=0;
  memcpy(p+0x3a8,&one,4);memcpy(p+0x444,&one,4);memcpy(p+0x5a8,&one,4);
  memcpy(p+0x760,&(uint32_t){1026756608},4);memcpy(p+0x104,&(uint32_t){3222190866u},4);
  memcpy(actor->view.alias_f0,(uint32_t[]){1101486545,1023546272,3266915923u},12);
  memcpy(player.alias_f0,(uint32_t[]){1100972353,1023546272,3267006854u},12);
  memcpy(p+0x173c,&(float){8},4);
  memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
  gh_actor_motion_call attack={0};int ended;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&attack,m,&m->b,word(resource.bytes+0x144),word(resource.bytes+0x14c),
   0,10,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&attack)&&attack.complete);
  p[0x2f6]=1;memcpy(p+0x430,&(float){20},4);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&(word(p+0x3ac)&0xffffu)==0x940);
  gh_enemy202_hit_call critical={0};const gh_game_mt before_take=init->random;
  CHECK(!gh_enemy202_hit_0020a178(&critical,enemy,&player,5,&pc)&&critical.reacted&&critical.phase==5&&
   word(p+0x2f4)==0x701&&(word(p+0x548)>>16)==32&&word(p+0x17ac)==56&&word(p+0x17b4)==24&&
   !memcmp(&before_take,&init->random,sizeof(before_take)));
  /* Separate component input for a 540 rear bind, not a transition
   * from the 20BFFC knockdown just observed. */
  memcpy(p + 0x2f4, &(uint32_t){0x20101}, 4);
  memcpy(p + 0x16d4, &(uint32_t){word(p + 0x16d4) & 0xffb1dbbbu}, 4);
  gh_actor_motion_call rear={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&rear,m,&m->b,word(resource.bytes+0x540),word(resource.bytes+0x544),
   0,2,0x40u|2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&rear)&&rear.complete);
  /* Component boundary after26F120 and three ordinary timer ticks.
   * The parent fixture separately proves that recovery/cue/wait path. */
  memcpy(p+0x2f4,&(uint32_t){0x30101},4);memcpy(p+0x16d0,&(uint32_t){0x04200082},4);
  memcpy(p+0x16d4,&(uint32_t){0x08000000},4);memcpy(p+0x17cc,&(uint32_t){0x43130000},4);
  memset(p+0x173c,0,4);
  memcpy(p+0x600,&(float){7},4);memcpy(p+0x16e8,&(uint32_t){0},4);memcpy(p+0x16ec,&(uint32_t){300},4);
  /* The three elapsed timer ticks also expire the old Take cooldown. */
  CHECK(word(p+0x54c)==0x40400000u);memset(p+0x54c,0,4);
  memset(p+0x17ca,0,2);memset(p+0x430,0,4);
  /* Advance from 540's start. The first window inherits the old
   * attack speed. Subsequent windows use 540's own fast span. */
  for(unsigned i=0;i<2;i++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
   !ended&&word(p+0x3a8)==0x3fbffff9u);
  CHECK(word(p+0x430)==0x403ffff9u);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   word(p+0x41c)==0x403ffff9u&&word(p+0x430)==0x408ffffbu&&word(p+0x440)==0x3fbffff9u&&!(word(p+0x3ac)&0xffffu));
  gh_enemy202_hit_call hit={0};const gh_game_mt retained=init->random;
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.reacted&&hit.phase==5&&hit.effect==0x12&&
   word(p+0x2f4)==0x701&&(word(p+0x548)>>16)==20&&word(p+0x17ac)==32&&word(p+0x17b4)==12&&
   word(p+0x17cc)==0x43130000u&&!word(p+0x16e8)&&word(p+0x16ec)==300&&!memcmp(&retained,&init->random,sizeof(retained)));
  /* Resume the original Move after its caller prefix. */
  memcpy(p+0x17ca,&(uint16_t){9},2);memcpy(p+0x16ec,&(uint32_t){299},4);memcpy(e->b.save.bytes+0x1c,&(uint32_t){4460},4);
  probe=(reinforcement_rear_probe){.entry=e};m->b.context=&probe;m->b.sound=reinforcement_rear_sound;m->b.sound_context=&probe;
  memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
  const gh_actor_motion carried=*m;memcpy(carry,p,size);
  for(unsigned bad=0;bad<19;bad++){
   if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)e->resource.source.generation++;if(bad==3)p[0x17ac]^=1;if(bad==4)p[0x17b4]^=1;
   if(bad==5)p[0x17c3]^=1;if(bad==6)memset(p+0x17cc,0,4);if(bad==7)p[0x430]^=1;
   if(bad==8)m->step_dt=1;if(bad==9)p[0x41c]^=1;if(bad==10)p[0x3ac]^=1;
   if(bad==11)m->blend_frames++;if(bad==12)m->b.borrowed_resource_handle=1;
   if(bad==13)*source=NULL;if(bad==14)body->bytes[0x4c]=11;if(bad==15)p[0x436]=1;
   if(bad==16)p[0x16d4]^=4;
   if(bad==17)m->sequence_window=0;if(bad==18)m->sequence_pending=1;
   memcpy(before,p,size);gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    denied.frontier==0x24c0f0&&!denied.state1_phase&&!probe.releases&&!probe.sounds&&
    !memcmp(before,p,size)&&!memcmp(&retained,&init->random,sizeof(retained)));
   memcpy(p,carry,size);*m=carried;e->resource=resource;*source=&player;body->bytes[0x4c]=12;
  }
  gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&fall.frontier==0x306200&&
   fall.state1_phase==7&&fall.pending_ai_pc==0x253de8&&probe.releases==1&&!probe.sounds&&
   fall.reaction_resource_offset==(mirror?0x5e8u:0x5e0u)&&!memcmp(&retained,&init->random,sizeof(retained)));
  const gh_actor_motion_call pending=fall.substate67_motion;
  CHECK(pending.active&&!pending.complete&&pending.release_previous&&pending.blend_frames==5&&
   !pending.start_frame_bits&&pending.flags==2u*mirror);
  for(unsigned bad=0;bad<4;bad++){
   if(!bad)fall.substate67_motion.release_previous=0;if(bad==1)fall.substate67_motion.candidate_offset++;
   if(bad==2)fall.substate67_motion.flags^=2;if(bad==3)fall.wait_resource.generation++;
   CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    probe.releases==1&&!probe.sounds&&!memcmp(&retained,&init->random,sizeof(retained)));
   fall.substate67_motion=pending;fall.wait_resource=resource.source;
  }
  probe.resume=1;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   fall.frontier==0x2a8608&&fall.state1_phase==8&&probe.releases==2&&!probe.sounds&&
   m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&m->flags==2u*mirror&&
   m->motion.offset==word(resource.bytes+(mirror?0x5e8:0x5e0))&&!memcmp(&retained,&init->random,sizeof(retained)));
  CHECK(!gh_enemy202_move_bind_impact(&fall,&fx));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   fall.frontier==0x2cba48&&fall.state1_phase==9&&probe.sounds==1&&fall.death_effect_create.complete&&
   fall.death_effect_create.count==6&&fall.death_effect_create.request.bank==0x58&&
   fall.death_effect_create.request.index==(mirror?0x30u:0x2fu));
  const gh_game_mt after_fx=init->random;const gh_actor_motion new_fall=*m;
  r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
  gh_boot_work loading=*e->b.work;memset((uint8_t *)&loading+0x5e4,0,4);int32_t bank=-1;int ready=0;
  CHECK(!gh_enemy_se_request_002cb278(rig.banks,&loading,0x227,&bank)&&bank>3);
  for(unsigned j=0;j<32&&!ready;j++)CHECK(!gh_dvd_pump(&rig.jobs)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&
   !gh_enemy_se_ready_002cb778(rig.banks,bank,&ready));
  CHECK(ready);gh_enemy_se_banks *banks=e->b.banks;e->b.banks=rig.banks;
  memcpy(carry,p,size);linked_voice_environment env={0};
  for(unsigned bad=0;bad<11;bad++){
   if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)e->resource.source.generation++;if(bad==3)p[0x17ac]^=1;if(bad==4)p[0x17b4]^=1;
   if(bad==5)p[0x17c3]^=1;if(bad==6)memset(p+0x17cc,0,4);if(bad==7)p[0x424]=1;
   if(bad==8)m->b.borrowed_resource_handle=1;if(bad==9)m->blend_frames++;
   linked_voice_random draws={0};uint32_t key=0;
   CHECK(gh_se_voice_request_attached(rig.voices,&rig,&key,model,bad==10?0:-1,bank,0,0,0,
    linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&!key&&!draws.calls);
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig));
   *m=new_fall;e->resource=resource;memcpy(p,carry,size);
  }
  for(unsigned variation=0;variation<2;variation++){
   linked_voice_random draws={.selection=variation};uint32_t key=0;gh_se_voice_info info;
   CHECK(!gh_se_voice_request_attached(rig.voices,&rig,&key,model,-1,bank,0,0,0,
    linked_voice_probe,&env,linked_voice_draw,&draws,&key)&&key&&draws.calls==1&&
    !gh_se_voice_query(rig.voices,key,&info)&&info.pending&&info.program==(int)variation&&info.frames);
   memset(p+0x2f4,0,4);memset(p+0x17b4,0,4);e->resource.source.generation++;
   CHECK(gh_se_voice_update(rig.voices)&&gh_se_voice_frontier(rig.voices)==0x2cbf78);e->resource=resource;
   CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,key,&info)&&info.native_voice&&!info.pending&&draws.calls==1);
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig));memcpy(p,carry,size);
  }
  CHECK(!r103_md2_voice_close(&rig));e->b.banks=banks;
  CHECK(!memcmp(&after_fx,&init->random,sizeof(after_fx))&&(word(p+0x548)>>16)==20&&word(p+0x17ac)==32&&word(p+0x17b4)==12);
  gh_effect_create_forget_on_owner_destroy(effects);e->b.effects=old_effects;enemy->b.entry.effects=old_binding_effects;
  free(effects);free(emit);free(esp);
 }
 *source=old_source;memcpy(p,saved,size);memcpy(body->bytes,packet,sizeof(packet));e->resource=resource;
 *m=old_motion;*model=old_model;for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 init->random=original_random;memcpy(init->heat,heat,sizeof(heat));memcpy(e->b.save.bytes+0x1c,&old_score,4);
 memcpy(init->enemies+0x514,&manager,4);memcpy(init->enemies+0x538,&suppress,4);
 enemy->b.canonical_rate=old_rate;init->camera=identity;init->active_camera=old_camera;
 free(parts);free(carry);free(before);free(saved);
 puts("PASS R103 live-stun rear540 native3/4.499998 retake32->20,19 entry+4 bind rejects,5E0/5E8 C1,native58:2F/30 sixFX,11 local0PCM rejects+bothvariations");return 0;
}

static int check_balcony_finish_2e0(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_game_title_player *actor,unsigned mirror)
{
 gh_enemy_ems_live live={0};uint32_t handle,pc=0;CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 const gh_actor_motion original=*m;const gh_actor_model old_model=*model;const gh_object_view resource=e->resource;const gh_game_mt random=init->random;
 const uint32_t score=word(e->b.save.bytes+0x1c);const size_t size=actor->view.size;
 uint8_t *p=actor->view.bytes,*saved=malloc(size),*snapshot=malloc(size),*parts=malloc(model->part_count*0x220u),packet[0x64],heat[sizeof(init->heat)],raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view player={0};CHECK(saved&&snapshot&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 CHECK(gh_enemy_entry_model_is_r103_balcony(model));arena_front_probe sounds={.entry=e};
 m->b.effect=r103_md2_release;m->b.context=e->b.effects;m->b.sound=arena_front_sound;m->b.sound_context=&sounds;
 memcpy(e->b.save.bytes+0x1c,&(uint32_t){4500},4);init->heat[0x10]=0;
 memcpy(p+0x548,&(uint32_t){(8u<<16)|322u},4);memcpy(p+0x2f4,&(uint32_t){0x101},4);p[0x17c3]=(uint8_t)mirror;
 memcpy(p+0x17ac,&(uint32_t){20},4);memcpy(p+0x17b4,&(uint32_t){12},4);p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);memset(p+0x16c4,0,4);
 memset(p+0x6ec,0,4);memset(p+0x1734,0,4);memset(p+0x173c,0,4);memset(p+0x1740,0,4);memset(p+0x17cc,0,4);memset(p+0x54c,0,4);
 memset(p+0x16e8,0,8);memset(p+0x17ca,0,2);memset(p+0x5fc,0,4);p[0x622]=0;memcpy(p+0x5a8,&(float){1},4);
 gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
  word(resource.bytes+0x2e0),word(resource.bytes+0x2e4),0,2,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);int ended=0;
 for(unsigned sample=0;sample<=48;sample++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(m->sequence_time==48&&(word(p+0x3ac)&0xffffu)==0x10&&m->motion.frames==58&&!sounds.calls);
 memcpy(p+0x2f4,&(uint32_t){0x1600},4);memcpy(p+0x600,&(float){15},4);
 memset(actor->view.alias_f0,0,12);memcpy(player.alias_f0,(float[]){0,0,1},12);memset(p+0x104,0,4);memset(p+0x760,0,4);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x548,&(uint32_t){0x00010064},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
 uint8_t receipt[sizeof(m->original_call)];memcpy(receipt,&m->original_call,sizeof(receipt));
 gh_enemy202_hit_call take={0};
 CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player,5,&pc)&&take.phase==5&&take.reacted&&!pc&&word(p+0x2f4)==0x701u&&
  !(word(p+0x548)>>16)&&word(p+0x17ac)==8&&word(p+0x17b4)==12&&word(p+0x16e8)==20&&!word(p+0x16ec)&&
  word(p+0x600)==0x41700000u&&m->sequence_time==48&&!memcmp(receipt,&m->original_call,sizeof(receipt))&&
  !sounds.calls&&!memcmp(&random,&init->random,sizeof(random))&&gh_enemy_r105_kick_fall(enemy));
 uint8_t committed_heat[sizeof(init->heat)];memcpy(committed_heat,init->heat,sizeof(committed_heat));const uint32_t committed_score=word(e->b.save.bytes+0x1c);
 memcpy(snapshot,p,size);CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player,5,&pc)&&!memcmp(snapshot,p,size)&&!sounds.calls&&!memcmp(&random,&init->random,sizeof(random)));
 /* Recreate the actual phase3 frontier after the native debit, before
  * its final reaction commit, and mutate only its required certificate. */
 memcpy(p+0x2f4,&(uint32_t){0x1600},4);memcpy(snapshot,p,size);const gh_actor_motion sampled=*m;
 for(unsigned bad=0;bad<12;bad++){
  if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)e->resource.source.generation++;if(bad==3)m->b.borrowed_resource_snapshot_known=1;
  if(bad==4)m->original_call.blend_frames=10;if(bad==5)p[0x17c3]^=1;if(bad==6)p[0x17ac]=13;
  if(bad==7)p[0x17b4]=24;if(bad==8)body->bytes[0x44]=11;if(bad==9)body->bytes[0x4c]=11;
  if(bad==10)m->sequence_time++;if(bad==11){m->sequence_time=40;memcpy(p+0x41c,&m->sequence_time,4);}
  uint8_t *input=malloc(size);CHECK(input);memcpy(input,p,size);gh_enemy202_hit_call denied={.phase=3,.effect=0x12};
  CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player,5,&pc)&&!denied.reacted&&!memcmp(input,p,size)&&!sounds.calls&&
   !memcmp(committed_heat,init->heat,sizeof(committed_heat))&&word(e->b.save.bytes+0x1c)==committed_score&&!memcmp(&random,&init->random,sizeof(random)));free(input);
  memcpy(p,snapshot,size);*m=sampled;e->resource=resource;memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 }
 gh_enemy202_hit_call resumed={.phase=3,.effect=0x12};
 CHECK(!gh_enemy202_hit_0020a178(&resumed,enemy,&player,5,&pc)&&resumed.phase==5&&resumed.reacted&&word(p+0x2f4)==0x701u&&
  !(word(p+0x548)>>16)&&word(p+0x17ac)==8&&word(p+0x17b4)==12&&word(p+0x16e8)==20&&word(p+0x600)==0x41700000u&&
  !memcmp(receipt,&m->original_call,sizeof(receipt))&&!sounds.calls&&!memcmp(committed_heat,init->heat,sizeof(committed_heat))&&
  word(e->b.save.bytes+0x1c)==committed_score&&!memcmp(&random,&init->random,sizeof(random))&&gh_enemy_r105_kick_fall(enemy));
 *source=old_source;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));init->random=random;
 memcpy(e->b.save.bytes+0x1c,&score,4);memcpy(p,saved,size);*model=old_model;*m=original;e->resource=resource;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(parts);free(snapshot);free(saved);
 printf("PASS R103 stamp%u selected1600/2E0 sample48 mirror%u rank5 Give12 HP8->0 before counter timer, exactMT/ledger/C1,12 phase3 refusals\n",e->request.entry_number,mirror);return 0;
}

static int balcony_contact(gh_disc *disc,gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
    unsigned mirror,unsigned row,unsigned variant,unsigned square)
{
    if(row==0x2e0&&square==1)CHECK(!check_balcony_finish_2e0(owner,init,actor,mirror));
    if(row==0x50c&&!square)CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,row,variant,2,0,0));
    if(row==0x1b8)CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,row,variant,square,0,1));
    if(row==0x6b8){
        CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,0x5f0,0,0,0,0));
        for(unsigned track=0;track<2;++track)
            CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,0x150,track,0,0,0));
        CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,row,variant,square,1,0));
        CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,0x1c0,0,0,1,0));
    }
    if(!mirror&&!variant&&row==0x138){
        CHECK(!balcony_contact_case(disc,owner,init,actor,0,0x98,0,0,1,0));
        CHECK(!balcony_contact_case(disc,owner,init,actor,0,0x98,0,0,2,0));
        CHECK(!balcony_contact_case(disc,owner,init,actor,0,0x358,0,0,0,0));
        const unsigned rows[]={0x98,0xd4,0xdc,0x50c,0x39c,0x5f0,0x358};
        for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++)
            CHECK(!balcony_contact_case(disc,owner,init,actor,0,rows[i],0,0,3,0));
    }
    if((row==0x138&&!variant)||row==0x2e8)
        for(unsigned trial=1;trial<=(row==0x138?4u:3u);trial++)
            CHECK(!balcony_contact_case(disc,owner,init,actor,mirror,row,variant,square,trial,0));
    return balcony_contact_case(disc,owner,init,actor,mirror,row,variant,square,0,0);
}
