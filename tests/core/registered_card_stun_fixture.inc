/* 44D4B8 -> 2DD17C uses the side drawn by 26F120 for the visible prompt. */
static void check_card_stun_offer(gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 uint8_t *p=enemy->entry.object.view.bytes;
 gh_game_init_state *init=enemy->entry.b.init;
 const uint32_t yaw=word(player->bytes+0x104),lock=word(init->enemies+0x514);
 const uint8_t busy=init->enemies[0x53c],side=p[0x621];
 float before[3],from[3];memcpy(before,player->alias_f0,12);memcpy(from,enemy->entry.object.view.alias_f0,12);
 from[2]-=1;memcpy(player->alias_f0,from,12);put(player->bytes+0x104,0);
 init->enemies[0x53c]=0;put(init->enemies+0x514,0);
 for(unsigned alternate=0;alternate<2;alternate++){
  p[0x621]=(uint8_t)alternate;
  gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,
   .state1_phase=18,.substate67_stage=32,.player_aux_698_known=1,.grab_buttons=&buttons};
  C(!gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.original_returned&&
    buttons.entries[0].callback_id10==(alternate?0x2dd270u:0x2dd300u)&&
    buttons.entries[0].callback_argument==p&&buttons.entries[0].life==(alternate?0x12:0xd));
 }
 p[0x621]=side;memcpy(player->alias_f0,before,12);put(player->bytes+0x104,yaw);
 init->enemies[0x53c]=busy;put(init->enemies+0x514,lock);
}

/* Reuse both published hit ledgers. The 138/140 attack is interrupted
 * by Give07 and the 3E4 recovery by Give12. */
static void check_card_stun(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const uint8_t *elf,size_t elfBytes)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_game_init_state *init=e->b.init;
 gh_actor_motion *m=&enemy->motion.motion,original=*m;
 const gh_object_view resource=e->resource;
 uint8_t *p=e->object.view.bytes,actor[0x1980],heat[sizeof(init->heat)];
 const unsigned square=word(enemy->hitareas.units[0].bytes+0x44)==0x70064;
 const unsigned mirror=square?1:p[0x17c3],power=square?6:12;
 const uint32_t player_flags=word(player->bytes+0x15f4);
 const uint32_t score=word(e->b.save.bytes+0x1c);
 const gh_game_mt prior=init->random;
 memcpy(actor,p,sizeof(actor));memcpy(heat,init->heat,sizeof(heat));
 size_t room_bytes,core_bytes;
 uint8_t *room_data=load(disc,"st1/r101.dat",&room_bytes),*core=load(disc,"etc/core.dat",&core_bytes);
 gh_bundle room;C(!gh_bundle_open(room_data,room_bytes,&room));
 for(unsigned odd=0;odd<2;odd++){
  gh_game_effects *fx=calloc(1,sizeof(*fx));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
  C(fx&&esp&&emit&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,&room));
  const gh_effect_create_bindings effects={.storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,
    .emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=fx},.work=e->b.work,
    .random=&init->random,.model=m->b.model,.atan_coeff=enemy->b.atan_coeff};
  stamp9_6b_sound_probe sounds={0};m->b.sound_context=&sounds;
  turn_release_probe release={0};m->b.context=&release;
  gh_game_mt_seed_0030f2b0(&init->random,0xd8a9523du);
  uint32_t draw,pc=0;
  for(unsigned i=0;i<85*624+85;i++)C(!gh_game_mt_next_0030f348(&init->random,&draw));
  if(square){
   memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
   memcpy(e->b.save.bytes+0x1c,&(uint16_t){1000},2);put(player->bytes+0x15f4,0x520);
   put(p+0x2f4,0x11600);p[0x17c3]=mirror;put(p+0x570,0xffff);put(p+0x5a8,0x3f800000u);
   m->sequence_valid=0;gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x138),
      word(resource.bytes+0x140),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x560,0x3e3);put(p+0x548,0x00a10142);put(p+0x54c,0);put(p+0x104,0);
   put(p+0x16d0,0x4200002);put(p+0x16d4,0x8000400);put(p+0x6ec,0);put(p+0x760,1001110528);
   put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
   put(p+0x17ac,161);put(p+0x17b4,12);put(p+0x5b4,0);memset(p+0x17ca,0,2);
   put(p+0x3ac,0x9c0);m->sequence_time=17.999996185302734375f;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){19.199996f},4);
  }
  gh_enemy202_hit_call hit={0};
  C(!gh_enemy202_hit_0020a178(&hit,enemy,player,square?5:2,&pc)&&hit.reacted&&word(p+0x2f4)==0x101&&
    word(p+0x17ac)==161&&(word(p+0x548)>>16)==161-power&&word(p+0x17b4)==power);
  put(p+0x5b4,square?199:190);
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)>=200);
  /* The recorded Move enters block 85 at 90, immediately before its
   * four draws. The adjacent start covers the other row independently. */
  /* The amplified Give07 skips the four ordinary counter draws. */
  C(init->random.index==(square?85u:89u));
  for(unsigned i=init->random.index;i<(odd?90u:91u);i++)C(!gh_game_mt_next_0030f348(&init->random,&draw));
  gh_game_mt expected=init->random;
  uint32_t side,delay;
  C(expected.words[0]==1066255869u&&!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==odd&&
    !gh_game_mt_next_0030f348(&expected,&side)&&!gh_game_mt_next_0030f348(&expected,&delay)&&
    !gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned row=odd?0x2e8:0x2e0;
  for(unsigned tick=0;tick<166;tick++){
   p[0x434]&=(uint8_t)~8u;
   put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
   /* Stage 8 begins after the ordinary timer sweep. */
   if(tick&&tick<=150)memcpy(p+0x17cc,&(float){150-tick},4);
   if(tick==165)memcpy(p+0x16a0,player->alias_f0,12);
   gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
   C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_impact(&move,&effects));
   if(tick==1||tick==15||tick==16||tick==151||tick==152){
    uint8_t before[sizeof(actor)];memcpy(before,p,sizeof(before));
    const gh_actor_motion issued=*m;
    for(unsigned bad=0;bad<10;bad++){
     gh_enemy202_move denied=move;
     if(!bad)m->original_call.release_previous=0;
     if(bad==1)m->original_call.blend_frames=m->blend_frames=4;
     if(bad==2)m->original_call.candidate_offset++;
     if(bad==3)e->resource.source.generation++;
     if(bad==4)p[0x17c3]^=1;
     if(bad==5)m->b.borrowed_resource_snapshot_known=1;
     if(bad==6)put(p+0x17ac,162);
     if(bad==7)put(p+0x6ec,1);
     if(bad==8)put(p+0x17b4,square?12:5);
     if(bad==9){if(tick==1||tick==15)p[0x568]=1;else p[0x2f7]=1;}
     const gh_actor_motion_status refused=gh_enemy202_move_00208be0(&denied,enemy,player,elf,elfBytes);
     if(!refused||(denied.frontier!=0x24c0f0&&denied.frontier!=0x24da80)||word(p+0x430)!=word(before+0x430))
      fprintf(stderr,"card stun denied tick%u fault%u pc%X status%u\n",tick,bad,denied.frontier,refused);
     C(refused&&
       (denied.frontier==0x24c0f0||denied.frontier==0x24da80)&&
       word(p+0x430)==word(before+0x430)&&word(p+0x5f0)==word(before+0x5f0)&&
       word(p+0x600)==word(before+0x600)&&!memcmp(&expected,&init->random,sizeof(expected)));
     *m=issued;e->resource=resource;memcpy(p,before,sizeof(actor));
    }
   }
   if(!tick||tick==15||tick==151){
    const unsigned guard=tick?0x2580b8:0x24da80;
    release=(turn_release_probe){.pause=1};memcpy(p+0x570,&(uint16_t){321},2);put(p+0x574,2);
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x306200&&release.sentinel_calls==1);
    move.wait_resource.generation++;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==guard&&release.sentinel_calls==1);
    move.wait_resource=resource.source;
    move.substate67_motion.flags^=2;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==guard&&release.sentinel_calls==1);
    move.substate67_motion.flags^=2;release.pause=0;
   }
   if(!tick){
    sounds.pause=1;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x2cba48&&
      move.state1_phase==8&&sounds.calls==1&&release.sentinel_calls==2);
    m->original_call.release_previous=0;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x24da80&&sounds.calls==1);
    m->original_call.release_previous=1;sounds.pause=0;
   }
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(status)fprintf(stderr,"card stun tick%u row%X mirror%u status%u pc%X phase%u sub%u state%X calls%u 17cc%X 600%X mt%u\n",
     tick,row,mirror,status,move.frontier,move.state1_phase,move.substate67_stage,word(p+0x2f4),sounds.calls,word(p+0x17cc),word(p+0x600),init->random.index);
   C(!status&&move.original_returned);
   const unsigned clip=tick<15?row:tick<151?0x5f0:0x98;
   C(m->original_call.complete&&m->original_call.release_previous&&m->flags==2*mirror&&
     m->motion.offset==word(resource.bytes+clip)&&m->sequence_offset==word(resource.bytes+clip+4)&&
     m->blend_frames==(tick<15?2:tick<151?3:10));
   C(word(p+0x2f4)==(tick<14?0x10101u:tick==14?0xf01u:tick<150?0x10f01u:tick==150?0x80f01u:tick<165?0x90f01u:0u));
   C(!!(word(p+0x16d0)&0x80u)==(tick<150));
   if(tick<15)C(word(p+0x5f4)==delay%45+44-tick&&!memcmp(p+0x600,&(float){14-tick},4));
   if(!tick||tick==15||tick==151)C(release.sentinel_calls==2);
   if(!tick){
    C(move.stun_effect_create.complete&&move.stun_effect_create.count==2&&p[0x621]==(side&1u)&&
      sounds.calls==3&&!sounds.bank&&sounds.program==0x8c&&word(p+0x17cc)==0x43160000u);
    check_card_stun_offer(enemy,player,elf,elfBytes);
    gh_effect_create_call denied={0};gh_title_player_view copy=e->object.view;
    C(gh_effect_create_registered_card_stun_part4_00306900(&denied,&copy,m->b.model)==GH_EFFECT_UNSUPPORTED&&!denied.active);
    C(!gh_effect_create_registered_card_stun_part4_00306900(&denied,&e->object.view,m->b.model));
    denied.request.mode=2;
    C(gh_game_effect_create_00306528(&denied,&effects)==GH_EFFECT_UNSUPPORTED&&denied.frontier==0x303a30);
    C(!gh_game_mt_next_0030f348(&expected,&draw));
   }
   if(!square&&tick==48){
    /* Interrupt the actual 2581FC loop, then restore it to exercise
     * natural expiry too. Neither a stale ledger nor a replaced 5F0
     * call may debit HP or advance the counter draw. */
    uint8_t saved[sizeof(actor)];memcpy(saved,p,sizeof(saved));
    uint8_t saved_heat[sizeof(heat)];memcpy(saved_heat,init->heat,sizeof(saved_heat));
    const gh_actor_motion issued=*m;
    const unsigned rank=odd?3u:5u;
    put(p+0x54c,0);put(p+0x16e8,0);
    m->sequence_time=33.f;memcpy(p+0x41c,&m->sequence_time,4);
    memcpy(p+0x430,&(float){34.f},4);
    for(unsigned bad=0;bad<4;bad++){
     gh_enemy202_hit_call denied={0};
     if(!bad)put(p+0x17ac,149);
     if(bad==1)put(p+0x17ac,173);
     if(bad==2)m->original_call.release_previous=0;
     if(bad==3)m->sequence_offset+=4;
     C(gh_enemy202_hit_0020a178(&denied,enemy,player,rank,&pc)&&!denied.phase&&
       (word(p+0x548)>>16)==149&&!memcmp(&expected,&init->random,sizeof(expected)));
     put(p+0x17ac,161);m->original_call=issued.original_call;m->sequence_offset=issued.sequence_offset;
    }
    /* With +17CC live, Take skips the counter draws. The
     * separate 208E48 manager update has not run here. */
    const gh_game_mt after=expected;
    gh_enemy202_hit_call kick={0};
    int result=gh_enemy202_hit_0020a178(&kick,enemy,player,rank,&pc);
    if(result||!kick.reacted||memcmp(&after,&init->random,sizeof(after)))
     fprintf(stderr,"CARD_STUN_KICK pc%X rank%u phase%u mt%u/%u state%X flags%X/%X saved%u hp%u\n",
      pc,rank,kick.phase,init->random.index,after.index,word(p+0x2f4),word(p+0x16d0),word(p+0x16d4),
      word(p+0x17ac),word(p+0x548)>>16);
    C(!result&&kick.reacted&&word(p+0x2f4)==0x701&&word(p+0x17ac)==149&&(word(p+0x548)>>16)==137&&
      word(p+0x17b4)==12&&gh_enemy_em27_street_stun_sample(enemy,p,1)&&!memcmp(&after,&init->random,sizeof(after)));
    *m=issued;memcpy(p,saved,sizeof(saved));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=expected;
   }
   if(tick==0||tick==149)for(unsigned i=0;i<2;i++){
    gh_effect_emitter_view view;
    C(!gh_effect_create_emitter_at(fx,i,&view)&&view.actor==&e->object.view&&view.initialized&&
      view.part==m->b.model->parts+4&&gh_effect_player_attachment_emitter_is_bound(&view));
    e->resource.source.generation++;
    C(!gh_effect_player_attachment_emitter_is_bound(&view));e->resource=resource;
   }
   C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
  C(!gh_effect_create_begin_native_shutdown(fx));free(fx);free(esp);free(emit);
  *m=original;memcpy(p,actor,sizeof(actor));memcpy(init->heat,heat,sizeof(heat));init->random=prior;
  put(e->b.save.bytes+0x1c,score);put(player->bytes+0x15f4,player_flags);
 }
 free(core);free(room_data);
 printf("PASS card stun Give%02X 24DA80 2E0/2E8, 270C78, 2581FC and 25886C\n",square?7:0x12);
}
