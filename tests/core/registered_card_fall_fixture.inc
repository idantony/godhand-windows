/* On either get-up, start from the actual sample and retain a private
 * copy so the uninterrupted fixture can continue to the end. Unlike a
 * falling hit, rank one draws at 20B644 before the 26F1D8 check. */
static void check_rise_take(gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes,unsigned trial)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,issued=*m;
 uint8_t *p=enemy->entry.object.view.bytes,prior[0x1980],heat[sizeof(init->heat)];
 memcpy(prior,p,sizeof(prior));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt before=init->random;
 const unsigned hp=word(p+0x548)>>16;
 /* Restore the stage-two Take inputs from the live R105 trace. The
  * stage-eight loop skips the timer sweep and visibility update. */
 const int live=!trial,flip=trial==2;
 put(p+0x54c,0);put(p+0x16d0,live?0x04200082:0x04200002);put(p+0x16d4,0x08000000);
 if(!live)put(p+0x17cc,0);
 uint8_t published[sizeof(prior)];memcpy(published,p,sizeof(published));
 C(word(p+0x2f4)==0x10d01&&hp>12&&(word(p+0x3ac)&0xffff)==0x208&&
    gh_enemy_em27_triangle_take(enemy,p));
 uint32_t pc=0;
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)m->original_call.release_previous=0;
  if(bad==1)m->original_call.candidate_offset+=4;
  if(bad==2)put(p+0x17cc,live?0:0x42ea0000);
  if(bad==3)put(p+0x16d0,live?0x04200002:0x04200082);
  if(bad==4)put(p+0x3ac,0x218);
  gh_enemy202_hit_call rejected={0};
  const int failed=gh_enemy202_hit_0020a178(&rejected,enemy,player,1,&pc);
  if(!failed||rejected.phase)fprintf(stderr,"CARD_FALL negative %u result%d pc%X phase%u state%X HP%u\n",bad,
     failed,pc,rejected.phase,word(p+0x2f4),word(p+0x548)>>16);
  C(failed&&!rejected.phase&&
    (word(p+0x548)>>16)==hp&&word(p+0x2f4)==0x10d01&&!memcmp(&before,&init->random,sizeof(before)));
  *m=issued;memcpy(p,published,sizeof(published));
 }
 gh_game_mt expected=before;uint32_t draw;
 for(unsigned i=0;;i++){
  C(i<64);
  init->random=expected;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  if(live||(((draw&1u)==0)==flip&&(draw&7u)))break;
 }
 gh_enemy202_hit_call hit={0};
 const int result=gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc);
 if(result||word(p+0x2f4)!=(flip?0x1401u:0x701u))fprintf(stderr,"CARD_FALL rise result%d pc%X phase%u state%X flags%X behavior%X hp%u\n",
    result,pc,hit.phase,word(p+0x2f4),word(p+0x3ac),word(p+0x16d0),word(p+0x548)>>16);
 if(flip){
  C(!result&&hit.phase==5&&!hit.reacted&&word(p+0x2f4)==0x1401&&(word(p+0x548)>>16)==hp&&
    gh_enemy_r105_rise_flip(enemy,player)&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(p+0x17ac,hp+12);C(!gh_enemy_r105_rise_flip(enemy,player));put(p+0x17ac,hp);
  stamp9_6b_sound_probe cue={0};turn_release_probe released={.pause=1};
  p[0x570]=65;p[0x571]=1;put(p+0x574,2);
  m->b.effect=turn_release;m->b.context=&released;m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
  gh_enemy202_move jump={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(gh_enemy202_move_00208be0(&jump,enemy,player,elf,elfBytes)&&jump.frontier==0x306200&&
    released.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  jump.substate67_motion.flags^=2;released.pause=0;
  C(gh_enemy202_move_00208be0(&jump,enemy,player,elf,elfBytes)&&jump.frontier==0x259a88&&
    released.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  jump.substate67_motion.flags^=2;
  const int status=gh_enemy202_move_00208be0(&jump,enemy,player,elf,elfBytes);
  if(jump.frontier!=0x26ef60)fprintf(stderr,"CARD_FALL rise flip pc%X phase%u stage%u\n",
     jump.frontier,jump.state1_phase,jump.substate67_stage);
  C(status&&jump.frontier==0x26ef60&&released.sentinel_calls==2&&word(p+0x2f4)==0x11401&&
    m->motion.offset==word(enemy->entry.resource.bytes+0x618)&&m->original_call.flags==2u*(draw&1u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  goto restore;
 }
 C(!result&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&(word(p+0x548)>>16)==hp-12&&
   word(p+0x17ac)==hp&&word(p+0x17b4)==12&&gh_enemy_r105_kick_fall(enemy)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 C(!gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 put(p+0x5b4,0);
 C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
   word(p+0x5b4)==(live?0:(15u<<(draw&1u))));
 hit.phase=9;
 for(unsigned axis=0;axis<3;axis++)C(!gh_game_mt_next_0030f348(&expected,&draw));
 C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
   hit.impact.bank==0x58&&hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
 turn_release_probe release={.pause=1};
 p[0x570]=65;p[0x571]=1;put(p+0x574,2);
 m->b.effect=turn_release;m->b.context=&release;
 gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x306200&&
   move.reaction_resource_offset==(p[0x17c3]?0x5e8u:0x5e0u)&&move.state1_phase==7&&
   release.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
restore:
 *m=issued;memcpy(p,prior,sizeof(prior));memcpy(init->heat,heat,sizeof(heat));init->random=before;
}

/* Reuse the published Give12 ledger, interrupt a real strike or stun clip,
 * then stop both sides of 253DE8 at C1 release and at the direct voice. */
static void check_card_fall_path(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes,int flip,int stunned)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_game_init_state *init=e->b.init;const gh_game_mt saved=init->random;
 const gh_actor_motion old=*m;const gh_object_view resource=e->resource;
 const uint32_t player_flags=word(player->bytes+0x15f4);
 uint8_t *p=e->object.view.bytes,prior[0x1980],heat[sizeof(init->heat)];
 memcpy(prior,p,sizeof(prior));memcpy(heat,init->heat,sizeof(heat));
 put(player->bytes+0x15f4,0x520);
 size_t room_bytes,core_bytes;
 const int west=e->b.work->room==0x105;
 const int heated=stunned&&!west;
 const uint8_t busy=init->enemies[0x53c];
 C(west||e->b.work->room==0x101);
 uint8_t *room_data=load(disc,west?"st1/r105.dat":"st1/r101.dat",&room_bytes),*core=load(disc,"etc/core.dat",&core_bytes);
 gh_bundle room;C(!gh_bundle_open(room_data,room_bytes,&room));
 gh_game_effects *previous=e->b.effects,*fx=calloc(1,sizeof(*fx));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(fx&&esp&&emit&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,&room));
 e->b.effects=fx;
 const gh_effect_create_bindings effects={.storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,
   .emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=fx},.work=e->b.work,
   .random=&init->random,.model=m->b.model,.atan_coeff=enemy->b.atan_coeff};
 for(unsigned side=0;side<2;side++){
  const unsigned row=side?0x5e8:0x5e0,index=0x2f+side;
  *m=old;memcpy(p,prior,sizeof(prior));m->sequence_valid=0;
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  const unsigned prior_row=stunned?0x5f0:0x138;
  put(p+0x2f4,stunned?0x10f01:0x11600);put(p+0x570,0xffff);p[0x17c3]=(uint8_t)side;put(p+0x5a8,0x3f800000);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+prior_row),
    word(resource.bytes+prior_row+4),0,stunned?3:10,2*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  if(west)C(gh_enemy_entry_has_exchange_item(e)&&word(p+0x560)==word(prior+0x560));
  else put(p+0x560,0x3e3);
  put(p+0x548,0x01420142);put(p+0x54c,0);put(p+0x16d0,stunned?0x04200082:0x04200002);
  put(p+0x16d4,stunned?0x08000000:0x08000400);put(p+0x6ec,0);put(p+0x760,996429952u);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,stunned?0x42ea0000:0);
  put(p+0x17a4,0);put(p+0x17a8,0);p[0x17bf]=0;p[0x17c1]=0;
  put(p+0x5b4,0);memset(p+0x17ca,0,2);put(p+0x3ac,stunned?0:0x9c0);
  m->sequence_time=14;memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){15},4);
  gh_enemy202_hit_call hit={0};uint32_t pc=0;
  if(heated){
   init->heat[0x10]=1;put(player->bytes+0x15f4,0x510);
   put(p+0x548,(227u<<16)|322);put(p+0x17ac,232);put(p+0x17b4,5);
   for(unsigned bad=0;bad<4;bad++){
    const gh_actor_motion valid=*m;
    if(!bad)put(p+0x17ac,231);
    if(bad==1)put(p+0x17cc,0);
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)m->original_call.candidate_offset++;
    const gh_game_mt rng=init->random;
    C(gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc)&&!hit.phase&&
       (word(p+0x548)>>16)==227&&!memcmp(&rng,&init->random,sizeof(rng)));
    *m=valid;put(p+0x17ac,232);put(p+0x17cc,0x42ea0000);
   }
  }
  C(!gh_enemy202_hit_0020a178(&hit,enemy,player,heated?5:1,&pc)&&hit.reacted&&
    (heated?(gh_enemy_em27_triangle_take(enemy,p)&&word(p+0x17ac)==227&&word(p+0x17b4)==12):
     stunned?gh_enemy_r105_kick_fall(enemy):gh_enemy_em27_critical_post(m->b.model))&&
    (word(p+0x548)>>16)==(heated?203u:stunned?310u:298u));
  const gh_game_mt before=init->random;
  p[0x570]=65;p[0x571]=1;put(p+0x574,2);
  turn_release_probe release={.pause=1};stamp9_6b_sound_probe audio={.pause=1};
  m->b.effect=turn_release;m->b.context=&release;m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&audio;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  gh_effect_create_bindings paused=effects;paused.storage.emitter_bytes=0;
  C(!gh_enemy202_move_bind_impact(&move,&paused));
  p[0x17c3]^=1;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x24c0f0&&!release.sentinel_calls);
  p[0x17c3]^=1;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x306200&&
    move.reaction_resource_offset==row&&move.state1_phase==7&&release.sentinel_calls==1);
  release.pause=0;move.substate67_motion.flags^=2;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x253de8&&release.sentinel_calls==1);
  move.substate67_motion.flags^=2;
  gh_effect_create_call *effect=&move.death_effect_create;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.state1_phase==8&&
    effect->active&&!effect->complete&&release.sentinel_calls==2&&!audio.calls);
  C(!gh_enemy202_move_bind_impact(&move,&effects));
  effect->request.index=0x30-side;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x253de8&&!audio.calls);
  effect->request.index=index;
  C(!memcmp(&before,&init->random,sizeof(before)));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
  if(move.frontier!=0x2cba48)fprintf(stderr,"CARD_FALL_PAIR side%u status%u pc%X phase%u\n",side,status,move.frontier,move.state1_phase);
  C(status&&move.frontier==0x2cba48&&
    move.state1_phase==9&&release.sentinel_calls==2&&audio.calls==1&&audio.bank==1&&
    m->motion.offset==word(resource.bytes+row)&&m->sequence_offset==word(resource.bytes+row+4)&&
    m->motion.frames==48&&m->original_call.release_previous&&m->blend_frames==5&&m->flags==side*2);
  C(effect->complete&&effect->request.index==index&&effect->request.bank==0x58&&effect->count==6&&
    effect->configuration_nested_flags==side*0x80);
  const gh_game_mt after=init->random;const uint32_t serial=effect->serial;
  p[0x17c3]^=1;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x253de8&&audio.calls==1);
  p[0x17c3]^=1;audio.pause=0;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x26ef60&&
    word(p+0x2f4)==0x10701&&effect->serial==serial&&audio.calls==2&&release.sentinel_calls==2&&
    !memcmp(&after,&init->random,sizeof(after)));
  if(heated){
   C(word(p+0x17ac)==227&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==203);
   continue;
  }
  if(side||stunned)check_card_falling_take(disc,enemy,player,elf,elfBytes);
  for(unsigned frame=1;frame<=14;frame++){
   gh_enemy202_move step={.stage=8,.dispatch_pc=0x24c0f0};
   C(!gh_enemy202_move_bind_impact(&step,&effects));
   p[0x434]&=(uint8_t)~8u;put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
   status=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
   if(step.frontier!=0x26ef60||m->sequence_time!=frame)
    fprintf(stderr,"CARD_FALL_PAIR side%u frame%u pc%X phase%u sample%f flags%X\n",
       side,frame,step.frontier,step.state1_phase,m->sequence_time,word(p+0x3ac));
   C(status&&step.frontier==0x26ef60&&m->sequence_time==frame&&
     (word(p+0x3ac)&0xffff)==(frame<13?4u:frame==13?0x20cu:0x208u)&&audio.calls==(frame<13?2u:3u));
   if(frame==13){
    gh_effect_emitter_view dust;
    C(!audio.bank&&audio.program==0xb4&&word(p+0x3ac)>>16==1&&
      (p[0x410]&0x80)&&(word(p+0x3b0)&0xffffu)==0x0258u&&word(p+0x3b4)==UINT32_MAX&&
      step.death_effect_create.complete&&step.death_effect_cursor==1&&
      !gh_effect_create_emitter_at(fx,step.death_effect_create.slot,&dust)&&
      gh_effect_stamp19_death_part_is_bound(&dust));
   }
   else C(!(word(p+0x3ac)>>16));
  }
  if(west){
   const gh_game_mt landed=init->random;
   gh_game_mt expected=landed;uint32_t mirror=0;
   if(flip)C(!gh_game_mt_next_0030f348(&expected,&mirror));
   /* Give12 can leave a live stun, or reach the threshold as the
    * fall ends. Only the latter should select 368 and play 8C. */
   const int fresh=stunned&&!side;
   const unsigned rise=stunned&&!fresh?0x358:0x368;
   const unsigned last=stunned==2?(fresh?93u:118u):(fresh?83u:105u);
   if(stunned)init->enemies[0x53c]=stunned==2;
   uint32_t wake=0;
   for(unsigned frame=15;frame<=(flip?50u:stunned?last+1:77u);frame++){
    if(flip&&frame==47)put(p+0x1734,0x3f800000);
    gh_enemy202_move step={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
    C(!gh_enemy202_move_bind_impact(&step,&effects));
    p[0x434]&=(uint8_t)~8u;put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
    if(stunned&&frame==last+1){
     const gh_game_mt prior_rng=init->random;
     C(word(p+0x2f4)==0xf01&&p[0x436]==(stunned==2)&&(word(p+0x3ac)&0xffff)==0x10);
     for(unsigned bad=0;bad<2;bad++){
      gh_enemy202_move denied=step;
      if(bad)m->original_call.candidate_offset+=4;
      else put(p+0x3ac,0);
      C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elfBytes)&&denied.frontier==0x24c0f0&&
        word(p+0x2f4)==0xf01&&!memcmp(&prior_rng,&init->random,sizeof(prior_rng)));
      if(bad)m->original_call.candidate_offset-=4;
      else put(p+0x3ac,0x10);
     }
    }
    if(frame==48){
     C(word(p+0x2f4)==(flip?0x1401:0xd01)&&p[0x436]&&m->sequence_time==47);
     m->original_call.flags^=2;
     C(gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes)&&step.frontier==0x24c0f0);
     m->original_call.flags^=2;
     if(fresh){
      put(p+0x17cc,0);put(p+0x5b4,200);put(p+0x16d0,word(p+0x16d0)&~0x80u);
      audio.pause=1;const unsigned n=audio.calls;
      C(gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes)&&step.frontier==0x2cba48&&
        step.recovery.phase==1&&audio.calls==n+1&&!audio.bank&&audio.program==0x8c&&
        word(p+0x17cc)==0x43160000&&!word(p+0x5b4)&&!memcmp(&expected,&init->random,sizeof(expected)));
      m->original_call.flags^=2;
      C(gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes)&&audio.calls==n+1);
      m->original_call.flags^=2;audio.pause=0;
      C(!gh_game_mt_next_0030f348(&expected,&wake));
     }
    }
    status=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
    if(step.frontier!=0x26ef60)
     fprintf(stderr,"CARD_FALL_PAIR side%u frame%u pc%X phase%u sample%f flags%X state%X end%u\n",
      side,frame,step.frontier,step.state1_phase,m->sequence_time,word(p+0x3ac),word(p+0x2f4),p[0x436]);
    C(status&&step.frontier==0x26ef60);
    if(flip&&frame>=48){
     C(word(p+0x2f4)==0x11401&&m->motion.offset==word(resource.bytes+0x618)&&
       m->sequence_offset==word(resource.bytes+0x61c)&&m->original_call.blend_frames==3&&
       m->original_call.release_previous&&m->original_call.flags==(mirror&1u)*2&&
       !memcmp(&expected,&init->random,sizeof(expected)));
     if(frame==48){
      /* Resume the actual ground pitch consumer after the camera service
       * absent here. The authored opening interval requests two rays. */
      C(step.substate67_stage==8&&(word(p+0x3ac)&8u));
      step.substate67_stage=11;
      (void)gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
      if(step.death_ground_cursor!=2)fprintf(stderr,"R105 flip ground pc%X stage%u cursor%u\n",
          step.frontier,step.substate67_stage,step.death_ground_cursor);
      C(step.death_ground_cursor==2&&!memcmp(&expected,&init->random,sizeof(expected)));
     }
     continue;
    }
    if(stunned&&frame==last+1){
     C(word(p+0x2f4)==0x10f01&&m->motion.offset==word(resource.bytes+0x5f0)&&
       m->original_call.blend_frames==3&&m->sequence_time==0);
     continue;
    }
    if(frame>=48)C(word(p+0x2f4)==(stunned&&frame==last?0xf01u:0x10d01u)&&m->motion.offset==word(resource.bytes+rise)&&
      m->sequence_offset==word(resource.bytes+rise+4)&&m->original_call.blend_frames==10&&
      m->original_call.release_previous&&m->original_call.flags==side*2&&m->sequence_time==frame-48);
    /* Install the camera for the first wake-up to complete the original
     * stun emitter. At the dust cue resume the post-camera consumer. */
    if(fresh&&frame==48){
     C(!step.recovery.phase&&p[0x621]==(wake&1u)&&!memcmp(&expected,&init->random,sizeof(expected)));
     C(step.substate67_stage==8);
     gh_game_camera *previous_camera=init->active_camera;
     gh_game_pl_camera camera={0};
     C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
     init->active_camera=camera.identity;
     memcpy(camera.fields+0x200,e->object.view.alias_f0,12);
     const float eye[3]={1000,1,1005};memcpy(camera.fields+0x210,eye,12);
     gh_object_opacity_environment opacity={.init=init,.camera=&camera,.current_player=player,.player_binding_known=1};
     C(!gh_enemy202_move_bind_opacity(&step,&opacity));
     status=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
     init->active_camera=previous_camera;
     if(status||!step.stun_effect_create.complete)fprintf(stderr,"CARD_FALL wake pc%X stage%u sub%u active%u behavior%X power%u\n",
        step.frontier,step.stage,step.substate67_stage,step.stun_effect_create.active,word(p+0x16d0),word(p+0x17b4));
     C(!status&&step.original_returned&&step.stun_effect_create.complete&&(word(p+0x16d0)&0x80u));
    }
    if(frame==76&&rise==0x368){
     C(word(p+0x3ac)>>16==1&&step.substate67_stage==8);
     step.substate67_stage=9;
     (void)gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
     if(!step.death_effect_create.complete)fprintf(stderr,"CARD_FALL_PAIR dust pc%X\n",step.frontier);
     C(step.death_effect_create.complete&&step.death_effect_cursor==1&&
       step.death_effect_create.request.bank==0x58&&step.death_effect_create.request.index==2);
    }
    if(frame==49&&!fresh)C(!memcmp(&landed,&init->random,sizeof(landed)));
    if(stunned==1&&(frame==50||frame==51||frame==(fresh?73u:91u)))
       for(unsigned trial=0;trial<3;trial++)check_rise_take(enemy,player,elf,elfBytes,trial);
   }
  }
  init->enemies[0x53c]=busy;
  gh_effect_view est;C(!gh_effect_est_at_00306030(fx,0x58,index,&est));
  p[0x17c3]^=1; /* EST persists across the next decision. */
  for(unsigned i=0;i<6;i++){
   gh_effect_emitter_view v;
   C(effect->slot>=5&&!gh_effect_create_emitter_at(fx,effect->slot-5+i,&v)&&v.record.bytes==est.bytes+16+i*0x2f0&&
     v.model==m->b.model&&gh_effect_knockdown_emitter_is_bound(&v));
   v.part=v.model->parts;C(!gh_effect_knockdown_emitter_is_bound(&v));
   v.part=v.model->parts+v.record.bytes[0xbe];++e->resource.source.generation;
   C(!gh_effect_knockdown_emitter_is_bound(&v));e->resource=resource;
   put(v.payload+0x18c,((0x30-side)<<16)|0x58);
   C(!gh_effect_knockdown_emitter_is_bound(&v));put(v.payload+0x18c,(index<<16)|0x58);
  }
 }
 e->b.effects=previous;C(!gh_effect_create_begin_native_shutdown(fx));
 free(fx);free(esp);free(emit);free(core);free(room_data);
 *m=old;memcpy(p,prior,sizeof(prior));memcpy(init->heat,heat,sizeof(heat));init->random=saved;
 put(player->bytes+0x15f4,player_flags);
 printf("PASS R%03X 253DE8 paired 5E0/5E8 C1 retries, 58:2F/30 six registered rows each, flip %d stun %d\n",e->b.work->room,flip,stunned);
}

static void check_card_fall_pair(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 check_card_fall_path(disc,enemy,player,elf,elfBytes,0,0);
 if(enemy->entry.b.work->room==0x105)check_card_fall_path(disc,enemy,player,elf,elfBytes,1,0);
 else check_card_fall_path(disc,enemy,player,elf,elfBytes,0,1);
}
