/* A new R101 group is set on the north approach. The leader is
 * EM00 -> EM27 with appearance zero. Its entry selector runs once,
 * after the 20FBB8 draw, before starting the normal idle C1. */
static void check_em27_default_entry(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes)
{
 unsigned index=0;
 while(index<room->active[8]&&room->active[12+index*24+0x13]!=21)++index;
 C(index<room->active[8]);
 uint8_t *row=room->active+12+index*24;const uint8_t check_flag=row[11];
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call spawn={0};uint32_t pc=0,handle=0;
 row[11]&=0x7f;
 C(!gh_enemy_ems_set_002952d0(owner,&spawn,21,&actor,&pc)&&actor);
 row[11]=check_flag;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);C(saved);
 memcpy(saved,p,actor->view.size);
 C(!entry->request.appearance&&entry->request.dependency_kind==0x200&&word(p+0x564)==0x227&&
   gh_enemy_entry_model_is_placed_em27(live.model));
 const gh_object_view r=entry->resource;
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x2f4,0x10b00);put(raw+0x548,11u<<16);
 memcpy(player.alias_f0,(float[]){0,0,7},12);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt expected=init->random;
 for(unsigned mirror=0;mirror<2;mirror++){
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  memcpy(p,saved,actor->view.size);
  put(p+0x2f4,0x100);p[0x17c3]=(uint8_t)mirror;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x98),word(r.bytes+0x9c),
    0,0,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x2f4,0x20100);put(p+0x16d0,0x04208600);put(p+0x16d4,0x08000000);
  put(p+0x16c0,0);put(p+0x1734,0);p[0x1864]=0;put(p+0x104,0);memset(actor->view.alias_f0,0,12);
  memcpy(p+0x16a0,player.alias_f0,12);
  m->sequence_time=57;put(p+0x41c,0x42640000);put(p+0x430,0x42680000);
  const gh_actor_motion active=*m;
  for(unsigned fault=1;fault<=5;fault++){
   *m=active;
   if(fault==1)m->original_call.candidate_offset+=4;
   if(fault==2)m->original_call.release_previous=0;
   if(fault==3)m->original_call.flags^=2;
   if(fault==4)put(p+0x708,1);
   if(fault==5)entry->request.appearance++;
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8,.substate67_stage=93};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2705d8&&
      move.substate67_stage==93&&word(p+0x2f4)==0x20100&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(fault==4)put(p+0x708,0);
   if(fault==5)entry->request.appearance--;
  }
  *m=active;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8,.substate67_stage=93};
  gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(move.frontier==0x2705d8||word(p+0x2f4))fprintf(stderr,"NORTH_ENTRY pc%X state%X hp%u mirror%u\n",
     move.frontier,word(p+0x2f4),word(p+0x548)>>16,mirror);
  C(move.frontier!=0x2705d8&&!word(p+0x2f4)&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Suspend just before advancing the new motion. The second call
   * must retain the same C1, rate, tracking duration and MT position. */
  const float *saved_rate=enemy->b.canonical_rate;
  enemy->b.canonical_rate=NULL;
  uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
  memcpy(score,&(uint16_t){mirror?4000:3000},2);
  gh_game_mt after=expected;
  for(unsigned k=0;k<3;k++){
   const unsigned state=k==0?0:k==1?0x600:0x4b00;
   const unsigned row_id=k==0?0x98:k==1?0xc0:0x50c;
   const unsigned seq=row_id+(k==2&&mirror?8:4);
   put(p+0x2f4,state);put(p+0x618,0x42600000);put(p+0x5a8,0x3f800000);
   p[0x17c3]=(uint8_t)mirror;
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=k==0?0x211c08:k==1?0x213710:0x234d30};
   uint32_t draw=0;
   if(k==1)C(!gh_game_mt_next_0030f348(&after,&draw));
   for(unsigned resume=0;resume<2;resume++){
    int status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
    if(move.frontier!=0x157c18||m->sequence_offset!=word(r.bytes+seq))
     fprintf(stderr,"NORTH_BIND mode%X phase%u pc%X seq%zX/%X mt%u/%u\n",
      state,move.substate67_stage,move.frontier,m->sequence_offset,word(r.bytes+seq),init->random.index,after.index);
    C(status&&move.frontier==0x157c18&&word(p+0x2f4)==(0x10000|state)&&
      m->motion.offset==word(r.bytes+row_id)&&m->sequence_offset==word(r.bytes+seq)&&
      m->original_call.complete&&m->original_call.blend_frames==10&&m->flags==2*mirror&&
      !memcmp(&init->random,&after,sizeof(after)));
    if(k==1)C(word(p+0x5f0)==90&&word(p+0x5f4)==120+draw%60u);
    /* 20 * 0.9f rounds toward zero before the integer conversion.
     * The first turn then consumes one of the 17 or 20 steps. */
    if(k==2){
     if(word(p+0x5f0)!=(mirror?19u:16u))
      fprintf(stderr,"NORTH_TRACK mirror%u count%u\n",mirror,word(p+0x5f0));
     C(word(p+0x5f0)==(mirror?19u:16u));
    }
   }
  }
  put(score,old_score);init->random=expected;enemy->b.canonical_rate=saved_rate;
  /* 214184 clears 0700 after the last B8 sample. 2141EC can
   * immediately ask again at distance > 3 using the same call. */
  put(p+0x2f4,0x01000700);put(p+0x618,0x4175facb);put(p+0x16c0,0);put(p+0x1734,0);
  put(p+0x104,0);memset(actor->view.alias_f0,0,12);p[0x1864]=0;
  put(p+0x16d0,0x04200602);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  bind=(gh_actor_motion_call){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0xb8),word(r.bytes+0xbc),
    0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0x428a0000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended&&
    m->sequence_time==69&&m->motion.frames==70&&p[0x436]);
  for(unsigned stage=203;stage<=207;stage+=4){
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x213ea8,.substate67_stage=stage};
   p[0x436]=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2705d8&&
     !memcmp(&init->random,&expected,sizeof(expected)));
   p[0x436]=1;
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   if(move.frontier==0x2705d8||word(p+0x2f4))fprintf(stderr,"NORTH_WRAP phase%u pc%X state%X\n",
     stage,move.frontier,word(p+0x2f4));
   C(move.frontier!=0x2705d8&&!word(p+0x2f4)&&!memcmp(&init->random,&expected,sizeof(expected)));
  }
 }
 memcpy(p,saved,actor->view.size);free(saved);*m=original;live.model->motion_owner=old_owner;
}

/* R101 return: the same registered EM00 actor counters after 24DA80
 * or while closing a 235338 grab. Keep the live EMS and real MD0. */
static void r101_md0_wave_counter(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes)
{
 unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=12)++physical;
 C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;
 const uint8_t enabled=row[11];row[11]&=0x7f;
 uint32_t pc=0,handle=0;gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&set,12,&actor,&pc)&&actor);
 row[11]=enabled;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 const gh_object_view r=entry->resource;
 uint8_t *p=actor->view.bytes;
 C(entry->initialize.model.occurrence==0&&gh_enemy_entry_model_is_default_counter(live.model)&&
   word(p+0x564)==0x200&&p[0x1650]==4&&r.file_extent>0x518);
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion original=*m;
 const gh_actor_motion *owner_motion=live.model->motion_owner;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x2f4,0x10b00);put(raw+0x5e8,29);put(raw+0x15f4,0x520);
 memcpy(player.alias_f0,(float[]){0,0,2},12);
 gh_game_camera *previous_camera=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera plcam={0};C(!gh_game_camera_construct_pl_00139bc8(&plcam,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=plcam.identity;memcpy(plcam.fields+0x200,(float[]){0,0,2},12);memcpy(plcam.fields+0x210,(float[]){0,2,-3},12);
 gh_object_opacity_environment opacity={.init=init,.camera=&plcam,.current_player=&player,.player_binding_known=1};
 const gh_game_mt saved_mt=init->random;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64],heat[sizeof(init->heat)];
 uint8_t *saved=malloc(actor->view.size);C(saved&&body->bytes&&body->size>=sizeof(packet));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
 uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
 for(unsigned test=0;test<8;test++){
  const unsigned approach=test>=6,grab=!approach&&(test&1),rank=test<2?2:test<4?3:5;
  memcpy(p,saved,actor->view.size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(score,&(uint16_t){rank==2?1000:rank==3?3000:4000},2);*source=&player;
  put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
  const unsigned hp=approach||grab?74:62;
  put(p+0x2f4,approach?0x6b00:grab?0x4b00:0x101);put(p+0x548,hp<<16|74);put(p+0x54c,0);
  put(p+0x16d0,approach?0x04008000:0x04200002);put(p+0x16d4,0x08000000);put(p+0x17cc,0);put(p+0x1740,0);put(p+0x1734,0);
  put(p+0x760,0x3f800000);put(p+0x5a8,0x3f800000);put(p+0x104,0);memset(actor->view.alias_f0,0,12);
  turn_release_probe release={0};
  const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  const unsigned clip=approach?(test==6?0x3c4:0x3ec):grab?0x50c:rank==2?0x2e0:0x2e8;
  p[0x17c3]=!approach&&rank==5;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+clip),word(r.bytes+clip+(grab&&rank==5?8:4)),
    0,grab||approach?10:2,2*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,approach?0x41700000:grab?0x41400000:0x40000000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==(approach?15:grab?12:2)&&(word(p+0x3ac)&65535)==(grab?0x800u:0));
  gh_game_mt expected;uint32_t draw;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);
  /* The two return contacts at 9841/9784 start two draws before
   * the reported stops (block 80, index 565 or 302). */
  for(unsigned i=0;i<80*624+((test&1)?300:563);++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  init->random=expected;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  C(!gh_enemy202_hit_0020a178(&move.damage,enemy,&player,2,&pc)&&
    move.damage.effect==0x12&&!move.damage.reacted&&move.damage.phase==5&&word(p+0x2f4)==0x7000&&
    word(p+0x17ac)==hp&&(word(p+0x548)>>16)==hp&&
    !gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&init->random,&expected,sizeof(expected)));
  release.pause=1;memcpy(p+0x570,&(uint16_t){321},2);put(p+0x574,2);
  const gh_actor_motion prior=*m;
  const uint32_t next=word(p+0x430);
  for(unsigned bad=0;bad<14;++bad){
   gh_enemy202_move attempt=move;
   if(bad==0)attempt.damage.reacted=1;
   if(bad==1)*source=NULL;
   if(bad==2)p[0x17ac]++;
   if(bad==3)p[0x640]++;
   if(bad==4)m->original_call.release_previous=0;
   if(bad==5)m->b.borrowed_resource_handle=1;
   if(bad==6)put(p+0x430,0);
   if(bad==7)p[0x436]=1;
   if(bad==8)m->sequence_time++;
   if(bad==9)p[0x3ad]^=8;
   if(bad==10)m->blend_frames=m->original_call.blend_frames=5;
   if(bad==11)m->sequence_offset=m->original_call.candidate_offset=
       word(r.bytes+(grab?(rank==5?0x510:0x514):clip==0x2e0?0x2ec:0x2e4));
   if(bad==12)body->bytes[0x4c]=11;
   if(bad==13)put(p+0x738,1);
   C(gh_enemy202_move_00208be0(&attempt,enemy,&player,elf,elf_bytes)&&attempt.frontier==0x23e6b0&&
    !release.sentinel_calls&&!memcmp(&expected,&init->random,sizeof(expected)));
   *m=prior;*source=&player;p[0x17ac]=(uint8_t)hp;p[0x640]=12;
   put(p+0x430,next);p[0x436]=0;p[0x3ad]=grab?8:0;body->bytes[0x4c]=12;put(p+0x738,0);
  }
  const int alternate=(test&1)&&rank>=3;
  const size_t counter=alternate?0x3b4:0x3ac;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x306200&&
    move.pending_ai_pc==0x23e6b0&&move.reaction_resource_offset==counter&&release.sentinel_calls==1&&
    word(p+0x54c)==(alternate?0x41200000u:0x40a00000u)&&
    !gh_game_mt_next_0030f348(&expected,&draw)&&draw==((test&1)?2313237688u:964030179u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_call pending=move.substate67_motion;
  C(pending.active&&!pending.complete&&pending.release_previous&&pending.flags==2*p[0x17c3]&&
    pending.blend_frames==2&&pending.start_frame_bits==0x40000000u&&
    pending.motion_offset==word(r.bytes+counter)&&pending.candidate_offset==word(r.bytes+counter+4));
  for(unsigned bad=0;bad<6;++bad){
   if(bad==0)move.substate67_motion.start_frame_bits=0;
   if(bad==1)move.substate67_motion.blend_frames++;
   if(bad==2)move.substate67_motion.flags^=2;
   if(bad==3)move.substate67_motion.candidate_offset++;
   if(bad==4)move.substate67_motion.release_previous=0;
   if(bad==5)put(p+0x54c,0);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x23eca4&&
     release.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion=pending;put(p+0x54c,alternate?0x41200000u:0x40a00000u);
  }
  release.pause=0;
  C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
    release.sentinel_calls==2&&word(p+0x2f4)==0x17000&&word(p+0x5f0)==9&&
    m->original_call.complete&&m->motion.offset==pending.motion_offset&&m->sequence_offset==pending.candidate_offset&&
    m->sequence_time==2&&word(p+0x430)==(alternate?0x40400000u:0x40800000u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  /* Sample the first SEQ10 gate. Rank five forces 1600 without a draw. */
  put(p+0x430,alternate?0x41f00000:0x41200000);
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  m->original_call.candidate_offset++;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x23e6b0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
    (word(p+0x3ac)&0x10)&&word(p+0x2f4)==(rank<5?0x1500u:0x1600u)&&
    (rank==5||!gh_game_mt_next_0030f348(&expected,&draw))&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(rank==5){
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
   C(!gh_enemy202_move_bind_opacity(&move,&opacity));
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x21fd50&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
   release.pause=1;memcpy(p+0x570,&(uint16_t){321},2);put(p+0x574,2);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x306200&&
      move.substate67_motion.active&&move.substate67_motion.candidate_offset==word(r.bytes+0x140)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.candidate_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x21fd50&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.candidate_offset--;release.pause=0;
   C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
      word(p+0x2f4)==0x11600&&m->motion.offset==word(r.bytes+0x138)&&m->sequence_offset==word(r.bytes+0x140)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 puts("PASS R101 MD0 20D398 from 2E0/2E8, 6B and 50C to 23E6B0, C1 retry, 3AC/3B4, 1500/1600 and rank-five 138/140");
 init->active_camera=previous_camera;init->camera=identity;
 put(score,old_score);*source=old;init->random=saved_mt;memcpy(init->heat,heat,sizeof(heat));memcpy(body->bytes,packet,sizeof(packet));
 memcpy(p,saved,actor->view.size);*m=original;live.model->motion_owner=owner_motion;free(saved);
}
