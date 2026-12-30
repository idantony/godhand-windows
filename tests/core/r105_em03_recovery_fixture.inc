/* The arriving R105 enemy uses the common 23B9EC selector. Exercise
 * its real EMS placement and check the caller again on the next tick. */
static void check_r105_em03_recovery(gh_enemy_actor_bindings *b,gh_room_state *room,
 const uint8_t *elf,size_t elfBytes)
{
 unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=6)++physical;
 C(physical<room->active[8]);
 room->active[8]=(uint8_t)(physical+1);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room->active,.spawn_cursor=physical};
 gh_enemy_ems_bindings eb={.actor=*b};
 gh_enemy_ems *owner=NULL;
 uint32_t pc=0,handle=0;
 int detail=0;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,room,&eb,&pc,&detail)&&owner&&prefix.stage==9);
 gh_game_title_player *actor=NULL;
 C(!gh_enemy_manager_get_00290868(b->entry.init,6,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle);
 gh_enemy_ems_live live;
 C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model&&live.physical_row==physical);
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *a=actor->view.bytes;
 C(gh_enemy_entry_model_has_registered_resource(live.model)&&word(a+0x564)==0x203&&
   enemy->entry.initialize.model.occurrence==1&&enemy->entry.request.appearance==1);
 gh_title_player_view player;
 uint8_t *pl=calloc(1,GH_TITLE_PLAYER_BYTES);
 C(pl&&!gh_title_player_construct_00107e40(pl,GH_TITLE_PLAYER_BYTES,&player));
 const float from[4]={1000,0,1000,1},to[4]={1000,0,1007,1};
 memcpy(actor->view.alias_f0,from,16);memcpy(player.alias_f0,to,16);
 put(pl+0x548,0x00640064);put(pl+0x2fc,0x01000000);
 put(a+0x2f4,0x6b00);put(a+0x16d0,0x04008000);put(a+0x16d4,0x08000000);
 put(a+0x618,0x42440000);put(a+0x5a8,0x3f800000);put(a+0x104,0);
 turn_release_probe release={0};
 stamp9_6b_sound_probe sound={0};
 m->b.effect=turn_release;m->b.context=&release;
 m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
 const gh_game_mt before=b->entry.init->random;
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)m->b.borrowed_resource_handle=1;
  if(bad==1)a[0x2f6]=1;
  if(bad==2)a[0x2f7]=1;
  if(bad==3)enemy->timers.room_weapon_handle=1;
  if(bad==4)put(a+0x6ec,1);
  gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23b968};
  C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&
    reject.frontier==0x23b968&&!reject.substate67_motion.active&&
    !memcmp(&before,&b->entry.init->random,sizeof(before)));
  m->b.borrowed_resource_handle=0;a[0x2f6]=a[0x2f7]=0;
  enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
 }
 static const unsigned rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
 for(unsigned i=0;i<5;i++){
  gh_game_mt expected;
  uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%5==i)break;
  }
  put(a+0x2f4,0x6b00);a[0x1864]=1;
  for(unsigned frame=0;frame<2;frame++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};
   int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit EM03 row%X frame%u result%d pc%X stage%u state%X\n",
     rows[i],frame,result,move.frontier,move.substate67_stage,word(a+0x2f4));
   C(result&&move.frontier==0x26ef60&&!a[0x1864]&&word(a+0x2f4)==0x16b00&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected))&&
     m->motion.offset==word(m->b.resource+rows[i])&&m->sequence_offset==word(m->b.resource+rows[i]+4)&&
     m->original_call.release_previous&&m->original_call.blend_frames==10&&
     (frame?!move.substate67_motion.active:move.substate67_motion.complete));
  }
 }
 puts("PASS R105 EM03 6B actual EMS, all five original rows, repeat, release and invalid owners");
 /* 21A538 uses the same MD1 selector on approach and return. */
 uint8_t old_heat[2];
 memcpy(old_heat,b->entry.save.bytes+0x1c,2);memset(b->entry.save.bytes+0x1c,0,2);
 put(a+0x16c4,0);put(a+0x760,0);
 /* The common 21FC4C window comes from the issued track, even
  * if the attack immediately chooses another 1500 on the next tick. */
 {
  const gh_actor_motion previous=*m;
  uint8_t *saved=malloc(actor->view.size);C(saved);memcpy(saved,a,actor->view.size);
  const gh_game_mt rng=b->entry.init->random;
  memcpy(b->entry.save.bytes+0x1c,&(uint16_t){4000},2);
  const unsigned rows[][3]={{0x69c,4,127},{0x6dc,8,54},{0x6f4,8,50},{0x6a4,8,56},{0x658,4,0}};
  for(unsigned k=0;k<5;k++){
   const int chase=k==4;
   const uint32_t state=chase?0x1010700u:0x11500u;
   const unsigned off=rows[k][0],seq=off+rows[k][1];
   memcpy(a,saved,actor->view.size);*m=previous;
   put(a+0x2f4,state);put(a+0x16c4,0);put(a+0x760,0);a[0x17c3]=a[0x1864]=0;
   put(a+0x16d0,0x04200002);put(a+0x16d4,chase?0x8000000:0x8000400);
   put(a+0x16c0,0x41200000);put(a+0x1734,0);put(a+0x5fc,0);
   gh_actor_motion_call call={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(m->b.resource+off),
     word(m->b.resource+seq),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
   memcpy(a+0x430,&(float){(float)rows[k][2]},4);
   put(a+0x444,0x3f800000);put(a+0x3a8,0x3f800000);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   C((word(a+0x3ac)&0x10u)==(chase?0:0x10u));
   gh_enemy202_move move={.stage=10,.pending_ai_pc=chase?0x213ea8:0x21a538,.substate67_stage=chase?209:169};
   m->original_call.candidate_offset+=4;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x262aa8&&
     word(a+0x2f4)==state&&!memcmp(&rng,&b->entry.init->random,sizeof(rng)));
   m->original_call.candidate_offset-=4;
   const unsigned observed=word(a+0x3ac);
   put(a+0x3ac,observed^0x80u);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x262aa8&&
     word(a+0x2f4)==state&&!memcmp(&rng,&b->entry.init->random,sizeof(rng)));
   put(a+0x3ac,observed);
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier==0x262aa8||word(a+0x2f4)!=0x1300)
    fprintf(stderr,"MD1 followup row%X pc%X state%X\n",off,move.frontier,word(a+0x2f4));
   C(move.frontier!=0x262aa8&&word(a+0x2f4)==0x1300&&!memcmp(&rng,&b->entry.init->random,sizeof(rng)));
   if(k==1){
    put(a+0x2f4,0x1500);put(a+0x16c0,0);put(a+0x618,0x3f800000);
    gh_enemy202_move again={.stage=10,.pending_ai_pc=0x21a538};
    put(a+0x3ac,0);
    C(gh_enemy202_move_00208be0(&again,enemy,&player,elf,elfBytes)&&again.frontier==0x21a538&&
      !again.substate67_stage&&!memcmp(&rng,&b->entry.init->random,sizeof(rng)));
    put(a+0x3ac,observed);
    gh_game_mt expected=rng;uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
    C(gh_enemy202_move_00208be0(&again,enemy,&player,elf,elfBytes)&&again.frontier==0x306200&&
      !again.substate67_motion.complete&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    release.pause=0;
    C(gh_enemy202_move_00208be0(&again,enemy,&player,elf,elfBytes)&&again.frontier==0x26ef60&&
      again.substate67_motion.complete&&word(a+0x2f4)==0x11500&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    b->entry.init->random=rng;
   }
  }
  *m=previous;memcpy(a,saved,actor->view.size);free(saved);
  memset(b->entry.save.bytes+0x1c,0,2);
 }
 static const unsigned attack[]={0x6a4,0x6a4,0x6b0,0x69c,0x69c,0x69c};
 /* The same authored guard, recoil and attack rows are valid in
  * approach and pursuit. Exercise both owners through the release. */
 for(unsigned mode=0;mode<=2;mode+=2)for(unsigned n=0;n<11;n++){
  const unsigned guard=n==8,rear=n>=9,i=(guard||rear)?1:n%6,front=n==6||n==7;
  put(a+0x16c4,mode);
  gh_actor_motion_call approach={0};
  static const unsigned incoming[]={0x660,0x648,0x674,0x658,0x660,0x650};
  if(rear){
   put(a+0x2f4,0x20001);a[0x17c3]=(uint8_t)(n==10);
   put(a+0x548,(61u<<16)|74);put(a+0x17ac,64);put(a+0x17b4,3);put(a+0x608,0);
  }
  const unsigned from=rear?0x540:guard?0x7c4:front?0x784+i*8:mode?0x660:incoming[i];
  C(!gh_actor_motion_call_open_parameters_002a8578(&approach,m,&m->b,word(m->b.resource+from),
     word(m->b.resource+from+4),n==9?0x41200000:0,guard?3:front||rear?2:10,rear?(n==9?0x40:0x42):0,1)&&!gh_actor_motion_call_step_002a8578(&approach)&&approach.complete);
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%3==i%3)break;
  }
  put(a+0x2f4,0x1500);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
  memcpy(a+0x618,&(float){i<3?2.6f:2.89f},4);
  if(guard){
   C(m->motion.frames==31&&(m->motion.flags&1));
   m->sequence_time=13;put(a+0x41c,0x41500000);put(a+0x430,0x41600000);put(a+0x3ac,0);a[0x436]=1;
   put(a+0x173c,0);put(a+0x600,0x3f800000);
   const gh_game_mt start=b->entry.init->random;
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x21a538&&
     !invalid.substate67_motion.active&&!memcmp(&start,&b->entry.init->random,sizeof(start)));
   put(a+0x600,0);
  }
  if(rear){
   a[0x17c3]=0;
   const gh_game_mt start=b->entry.init->random;
   put(a+0x17ac,63);
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x21a538&&
     !invalid.substate67_motion.active&&!memcmp(&start,&b->entry.init->random,sizeof(start)));
   put(a+0x17ac,64);
  }
  if(front||guard||rear){
   m->original_call.candidate_offset++;
   const gh_game_mt start=b->entry.init->random;
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x21a538&&
     !invalid.substate67_motion.active&&!memcmp(&start,&b->entry.init->random,sizeof(start)));
   m->original_call.candidate_offset--;
  }
  if(!i)for(unsigned bad=0;bad<5;bad++){
   if(!bad)m->b.borrowed_resource_handle=1;
   if(bad==1)a[0x2f6]=1;
   if(bad==2)a[0x2f7]=1;
   if(bad==3)enemy->timers.room_weapon_handle=1;
   if(bad==4)put(a+0x6ec,1);
   const gh_game_mt start=b->entry.init->random;
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x21a538&&
     !invalid.substate67_motion.active&&!memcmp(&start,&b->entry.init->random,sizeof(start)));
   m->b.borrowed_resource_handle=0;a[0x2f6]=a[0x2f7]=0;
   enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
  }
  for(unsigned step=0;step<2;step++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538};
   if((i==2||front||guard||rear)&&!step){
    release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x306200&&
      !move.substate67_motion.complete&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    /* Reject a mismatched pending release without another selection. */
    if (mode && (front || guard || rear)) {
      gh_melee_directory *issued = &move.substate67_motion.melee;
      C(issued->dependency == word(a + 0x564) && issued->motion_row == attack[i]);
      ++issued->sequence_row;
      C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elfBytes) && move.frontier == 0x21a538 &&
        !move.substate67_motion.complete && !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
      --issued->sequence_row;
    }
    release.pause=0;
   }
   const int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit EM03 row%X step%u result%d pc%X stage%u state%X\n",
     attack[i],step,result,move.frontier,move.substate67_stage,word(a+0x2f4));
   C(result&&move.frontier==0x26ef60&&word(a+0x2f4)==0x11500&&
     m->motion.offset==word(m->b.resource+attack[i])&&m->sequence_offset==word(m->b.resource+attack[i]+4)&&
     m->original_call.release_previous&&m->original_call.blend_frames==10&&
     (step?!move.substate67_motion.active:move.substate67_motion.complete)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  if(!mode&&(i==2||i==3||front)){
   uint8_t *old=malloc(actor->view.size);C(old);memcpy(old,a,actor->view.size);
   const gh_actor_motion previous=*m;
   put(a+0x2f4,0x7000);put(a+0x16d4,0x08000000);put(a+0x3ac,i==2?0x880:0x80);
   m->sequence_time=i==2?39:27;memcpy(a+0x41c,&m->sequence_time,4);
   a[0x17c3]=(uint8_t)(i&1);a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   if(front){
    gh_actor_motion_call recoil={0};
    a[0x17c3]=0;put(a+0x570,0xffff);
    C(!gh_actor_motion_call_open_parameters_002a8578(&recoil,m,&m->b,word(m->b.resource+from),
      word(m->b.resource+from+4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&recoil));
    m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);put(a+0x3ac,0);
    a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   }
   gh_enemy202_move counter={.stage=10,.pending_ai_pc=0x23e6b0};
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&counter,enemy,&player,elf,elfBytes)&&counter.frontier==0x23e6b0&&
     !counter.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.candidate_offset--;release.pause=1;
   int rc=gh_enemy202_move_00208be0(&counter,enemy,&player,elf,elfBytes);
   if(counter.frontier!=0x306200)fprintf(stderr,"MD1 counter release i%u pc%X stage%u\n",i,counter.frontier,counter.substate67_stage);
   C(rc&&counter.frontier==0x306200&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   release.pause=0;
   rc=gh_enemy202_move_00208be0(&counter,enemy,&player,elf,elfBytes);
   if(counter.frontier!=0x26ef60)fprintf(stderr,"MD1 counter i%u pc%X stage%u\n",i,counter.frontier,counter.substate67_stage);
   C(rc&&counter.frontier==0x26ef60&&word(a+0x2f4)==0x17000&&
     m->motion.offset==word(m->b.resource+0x3ac)&&m->sequence_offset==word(m->b.resource+0x3b0)&&
     m->original_call.flags==(front?0:2*(i&1))&&m->original_call.start_frame_bits==0x40000000u&&
     m->original_call.blend_frames==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   const unsigned combo=i==3;
   if(i==2){
    const gh_actor_motion issued=*m;
    uint8_t *after=malloc(actor->view.size);C(after);memcpy(after,a,actor->view.size);
    gh_actor_motion_call deflect={0};put(a+0x570,0xffff);put(a+0x2f4,0x6f00);
    C(!gh_actor_motion_call_open_parameters_002a8578(&deflect,m,&m->b,word(m->b.resource+0x3bc),
      word(m->b.resource+0x3c0),0,1,0,1)&&!gh_actor_motion_call_step_002a8578(&deflect)&&deflect.complete);
    put(a+0x2f4,0x1600);put(a+0x3ac,0x10);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
    m->sequence_time=10;put(a+0x41c,0x41200000);put(a+0x430,0x41300000);
    gh_enemy202_move chain={.stage=10,.pending_ai_pc=0x21fd50};
    for(unsigned bad=0;bad<3;bad++){
     if(!bad)m->original_call.candidate_offset++;
     if(bad==1)m->original_call.blend_frames=2;
     if(bad==2)put(a+0x3ac,0);
     C(gh_enemy202_move_00208be0(&chain,enemy,&player,elf,elfBytes)&&chain.frontier==0x21fd50&&
       !chain.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
     if(!bad)m->original_call.candidate_offset--;
     m->original_call.blend_frames=1;put(a+0x3ac,0x10);
    }
    release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
    C(gh_enemy202_move_00208be0(&chain,enemy,&player,elf,elfBytes)&&chain.frontier==0x306200&&
      !chain.substate67_motion.complete&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    release.pause=0;
    C(gh_enemy202_move_00208be0(&chain,enemy,&player,elf,elfBytes)&&chain.frontier==0x26ef60&&
      word(a+0x2f4)==0x11600u&&chain.substate67_motion.complete&&m->original_call.blend_frames==10&&
      m->motion.offset==word(m->b.resource+0x6c4)&&m->sequence_offset==word(m->b.resource+0x6c8)&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    *m=issued;memcpy(a,after,actor->view.size);free(after);
   }
   put(a+0x2f4,combo?0x1600:0x1500);put(a+0x3ac,0x10);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
   m->sequence_time=10;put(a+0x41c,0x41200000);put(a+0x430,0x41300000);
   const uint32_t next_pc=combo?0x21fd50:0x21a538;
   gh_enemy202_move next={.stage=10,.pending_ai_pc=next_pc};
   m->original_call.start_frame_bits=0;
   C(gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes)&&next.frontier==next_pc&&
     !next.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.start_frame_bits=0x40000000u;
   if(!combo)C(!gh_game_mt_next_0030f348(&expected,&draw));
   rc=gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes);
   if(next.frontier!=0x26ef60)fprintf(stderr,"MD1 exit i%u pc%X stage%u state%X\n",i,next.frontier,next.substate67_stage,word(a+0x2f4));
   C(rc&&next.frontier==0x26ef60&&word(a+0x2f4)==(combo?0x11600u:0x11500u)&&
     next.substate67_motion.complete&&m->original_call.blend_frames==10&&
     (!combo||(m->motion.offset==word(m->b.resource+0x6c4)&&m->sequence_offset==word(m->b.resource+0x6c8)))&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   *m=previous;memcpy(a,old,actor->view.size);free(old);
  }
  if(i==2){
   /* 6B0 holds SEQ100 for samples 47..52. The same swing overlaps
    * bit 1 at 48..49. Zero HP preserves the full doubled Give. */
   uint8_t *saved=malloc(actor->view.size);C(saved);memcpy(saved,a,actor->view.size);
   const gh_actor_motion previous=*m;
   put(a+0x548,74);put(a+0x17ac,20);put(a+0x17b4,24);
   put(a+0x2f4,0x701);put(a+0x16d4,0x08000400);put(a+0x16d0,0x04200002);
   m->original_call.release_previous=0;
   for(unsigned sample=46;sample<=53;sample++){
    m->sequence_time=(float)sample;memcpy(a+0x41c,&m->sequence_time,4);
    put(a+0x3ac,(sample==48||sample==49)?0x981:0x980);
    C(gh_enemy_em03_swing_critical_post(live.model)==(sample>=47&&sample<=52));
   }
   m->sequence_time=47;memcpy(a+0x41c,&m->sequence_time,4);
   put(a+0x17ac,25);C(!gh_enemy_em03_swing_critical_post(live.model));
   put(a+0x17ac,0);C(!gh_enemy_em03_swing_critical_post(live.model));
   put(a+0x17ac,20);put(a+0x3ac,0x981);C(!gh_enemy_em03_swing_critical_post(live.model));
   *m=previous;memcpy(a,saved,actor->view.size);free(saved);
  }
  if(i<2){
   /* 6A4: 29..31 overlap 100, C0 and 800. Cursor 32 is not the
    * previously sampled frame. The DAT and registered actor stay live. */
   uint8_t *old=malloc(actor->view.size);C(old);memcpy(old,a,actor->view.size);
   const gh_actor_motion saved=*m;
   put(a+0x548,(17u<<16)|74u);put(a+0x17ac,41);put(a+0x17b4,24);
   put(a+0x2f4,0x701);put(a+0x3ac,0x9c0);put(a+0x16d4,0x08000400);
   put(a+0x16d0,0x04200002);m->original_call.release_previous=i;
   m->sequence_time=i?31.f:29.f;memcpy(a+0x41c,&m->sequence_time,4);
   memcpy(a+0x430,&(float){m->sequence_time+1},4);
   C(gh_enemy_em03_swing_critical_post(live.model));
   m->original_call.candidate_offset++;C(!gh_enemy_em03_swing_critical_post(live.model));
   m->original_call.candidate_offset--;put(a+0x17ac,40);C(!gh_enemy_em03_swing_critical_post(live.model));
   put(a+0x17ac,41);m->sequence_time=32;memcpy(a+0x41c,&m->sequence_time,4);
   C(!gh_enemy_em03_swing_critical_post(live.model));
   *m=saved;memcpy(a,old,actor->view.size);free(old);
  }
 }
 memcpy(b->entry.save.bytes+0x1c,old_heat,2);
 put(a+0x16c4,0);
 puts("PASS registered MD1 modes 0 and 2 near and far attacks, release retry and repeat");
 /* A native idle hands the ordinary walk its 648/64C, followed by
  * a single timer draw. The old SEQ may suspend before the draw. */
 put(a+0x2f4,0x500);put(a+0x16c4,0);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
 put(a+0x16c0,0);put(a+0x618,0x418d0a51);put(a+0x16d8,0);put(a+0x16ec,0);put(a+0x17cc,0);
 put(a+0x17d0,word((const uint8_t *)b->entry.work+0x210)^1u);
 memcpy(a+0x16a0,to,16);memcpy(a+0x1660,from,16);put(a+0x16c8,0x41200000);
 const gh_game_mt prior=b->entry.init->random;
 gh_enemy202_move stale={.stage=10,.pending_ai_pc=0x2130c8};
 C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x2130c8&&
   !stale.substate67_stage&&!memcmp(&prior,&b->entry.init->random,sizeof(prior)));
 gh_actor_motion_call idle={0};
 /* The previous idle was issued before 2130C8 became active. */
 put(a+0x2f4,0);
 C(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&m->b,word(m->b.resource+0x648),
   word(m->b.resource+0x64c),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle)&&idle.complete);
 put(a+0x2f4,0x500);
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)m->b.borrowed_resource_handle=1;
  if(bad==1)a[0x2f6]=1;
  if(bad==2)a[0x2f7]=1;
  if(bad==3)enemy->timers.room_weapon_handle=1;
  if(bad==4)put(a+0x6ec,1);
  gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x2130c8};
  C(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elfBytes)&&denied.frontier==0x2130c8&&
    !denied.substate67_stage&&!memcmp(&prior,&b->entry.init->random,sizeof(prior)));
  m->b.borrowed_resource_handle=0;a[0x2f6]=a[0x2f7]=0;
  enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
 }
 gh_game_mt expected=prior;uint32_t tick;
 C(!gh_game_mt_next_0030f348(&expected,&tick));
 for(unsigned step=0;step<3;step++){
  const uint32_t state=step==2?0x1300u:0x10500u;
  if(step==2)put(a+0x16c8,0x3f800000);
  gh_enemy202_move walk={.stage=10,.pending_ai_pc=0x2130c8};
  if(!step){
   release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   C(gh_enemy202_move_00208be0(&walk,enemy,&player,elf,elfBytes)&&walk.frontier==0x306200&&
      !walk.substate67_motion.complete&&!memcmp(&prior,&b->entry.init->random,sizeof(prior)));
   release.pause=0;
  }
  const int result=gh_enemy202_move_00208be0(&walk,enemy,&player,elf,elfBytes);
  if(walk.frontier!=0x26ef60||word(a+0x2f4)!=state||memcmp(&expected,&b->entry.init->random,sizeof(expected)))
   fprintf(stderr,"R105 hit walk step%u result%d pc%X stage%u state%X timer%u rng%u/%u\n",step,result,
    walk.frontier,walk.substate67_stage,word(a+0x2f4),word(a+0x5f4),b->entry.init->random.index,expected.index);
  C(result&&walk.frontier==0x26ef60&&word(a+0x2f4)==state&&word(a+0x5f4)==120+tick%60&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected))&&
    m->motion.offset==word(m->b.resource+0x650)&&m->sequence_offset==word(m->b.resource+0x654)&&
    m->original_call.release_previous&&m->original_call.blend_frames==10&&
    (step?!walk.substate67_motion.active:walk.substate67_motion.complete));
  if(step==2){
   C(word(a+0x16c4)==6&&word(a+0x16c0)==0x43e10000&&!memcmp(a+0x16b0,from,12));
   C(gh_enemy202_move_00208be0(&walk,enemy,&player,elf,elfBytes)&&walk.frontier==0x26ef60&&
     word(a+0x2f4)==state&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
 }
 puts("PASS registered MD1 mode 0 idle to 650/654 walk, release before timer, retry and continuation");
 /* The player's squared separation has just passed the last 264204
  * band. 211C08 still owns the idle clip as 262AA8 runs. */
 put(a+0x2f4,0);put(a+0x16c4,0);put(a+0x16d0,0x04200402);put(a+0x16d4,0x08000000);
 put(a+0x16c0,0);put(a+0x618,0x4342ce8a);put(a+0x760,0);put(a+0x16d8,0);
 put(a+0x16ec,0);put(a+0x17cc,0);put(a+0x16c8,0x41a00000);
 memcpy(a+0x16a0,to,16);memcpy(a+0x1660,from,16);memcpy(a+0x1690,to,16);
 gh_enemy202_move far_idle={.stage=10,.pending_ai_pc=0x211c08};
 /* An orphaned scene handle cannot authorize a weapon override or a
  * fallback idle. Reject before replacing the current walk. */
 enemy->timers.room_weapon_handle=1;
 for (int retry = 0; retry < 2; ++retry)
   C(gh_enemy202_move_00208be0(&far_idle, enemy, &player, elf, elfBytes) && far_idle.frontier == 0x211c08 &&
     !far_idle.substate67_stage && !word(a + 0x2f4) && !far_idle.substate67_motion.active &&
     m->motion.offset == word(m->b.resource + 0x650) &&
     !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
 enemy->timers.room_weapon_handle = 0;
 /* Stop after the sample at the selector's own distance check. */
 put(a + 0x618, 0x7fc00000);
 C(gh_enemy202_move_00208be0(&far_idle,enemy,&player,elf,elfBytes)&&far_idle.frontier==0x262aa8&&
   far_idle.substate67_stage==46&&word(a+0x2f4)==0x10000&&far_idle.substate67_motion.complete);
 put(a+0x618,0x4342ce8a);
 /* At 262AA8 the completed idle C1 must retain its own issued pair.
  * A different valid SEQ in the same resource is not the idle receipt. */
 {
   const gh_actor_motion issued = *m;
   const gh_game_mt rng = b->entry.init->random;
   const uint32_t state = word(a + 0x2f4);
   const uint64_t generation = enemy->entry.resource.source.generation;
   for (unsigned bad = 0; bad < 4; bad++) {
     if (bad == 0) {
       size_t wrong = word(m->b.resource + 0x64c);
       if (wrong == m->sequence_offset)
         wrong = word(m->b.resource + 0x654);
       C(wrong != m->sequence_offset);
       m->sequence_offset = wrong;
       m->original_call.candidate_offset = wrong;
     }
     if (bad == 1)
       m->b.borrowed_resource_handle = 1;
     if (bad == 2)
       enemy->entry.resource.source.generation++;
     if (bad == 3)
       m->original_call.release_previous = 0;
     gh_enemy202_move rejected = far_idle;
     for (unsigned retry = 0; retry < 2; retry++)
       C(gh_enemy202_move_00208be0(&rejected, enemy, &player, elf, elfBytes) &&
         rejected.frontier == 0x262aa8 && rejected.substate67_stage == 46 && word(a + 0x2f4) == state &&
         !memcmp(&rng, &b->entry.init->random, sizeof(rng)));
     *m = issued;
     enemy->entry.resource.source.generation = generation;
   }
 }
 m->original_call.blend_frames=5;
 C(gh_enemy202_move_00208be0(&far_idle,enemy,&player,elf,elfBytes)&&far_idle.frontier==0x262aa8&&
   far_idle.substate67_stage==46&&word(a+0x2f4)==0x10000);
 m->original_call.blend_frames=10;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_enemy202_move_00208be0(&far_idle,enemy,&player,elf,elfBytes)&&far_idle.frontier==0x26ef60&&
    word(a+0x2f4)==0x600&&!word(a+0x16c4)&&m->motion.offset==word(m->b.resource+0x648)&&
    m->sequence_offset==word(m->b.resource+0x64c)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 }
 puts("PASS registered MD1 far idle to approach, stale call and timer rejection, retry");
 /* 26E588 may have started the home timer while 214298 was
  * turning. On return to 262AA8 the completed turn still owns C1. */
 for(unsigned side=0;side<2;side++){
  const unsigned row=side?0x684:0x67c;
  put(a+0x2f4,0x1010800);put(a+0x16c4,6);put(a+0x16d0,0x04200000);put(a+0x16d4,0x08000001);
  put(a+0x16c0,0x43db0000);put(a+0x618,side?0x41e8fc8a:0x4342ce8a);
  gh_actor_motion_call turn={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&turn,m,&m->b,word(m->b.resource+row),
     word(m->b.resource+row+4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&turn)&&turn.complete);
  gh_enemy202_move home={.stage=10,.pending_ai_pc=0x214298,.substate67_stage=56};
  m->original_call.blend_frames=10;
  C(gh_enemy202_move_00208be0(&home,enemy,&player,elf,elfBytes)&&home.frontier==0x262aa8&&
    home.substate67_stage==56&&word(a+0x2f4)==0x1010800);
  m->original_call.blend_frames=5;
  for(unsigned retry=0;retry<2;retry++){
   C(gh_enemy202_move_00208be0(&home,enemy,&player,elf,elfBytes)&&home.frontier==0x26ef60&&
     word(a+0x2f4)==0x1300&&word(a+0x16c4)==6&&word(a+0x16c0)==0x43db0000&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
 }
 puts("PASS registered MD1 turns into timed home walk, both ranges and retry");
 /* Publish an actual Give12 collision, then interrupt the unarmed 6A4.
  * 253E38 skips the random drop. Release can suspend before the EST. */
 put(pl+0x2f4,0x10b00);put(pl+0x5e8,29);put(pl+0x15f4,0x520);put(pl+0x5fc,0);
 put(pl+0x250,word(pl+0x250)&~0x8000u);put(a+0x250,word(a+0x250)&~0x8000u);put(a+0x54c,0);
 memcpy(actor->view.alias_f0,from,16);memcpy(player.alias_f0,to,16);
 gh_hitarea_object give[5],take,original_body=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings ledger;uint32_t pause[2];float matrices[2][16];
 publish_em27_strike(enemy,actor,NULL,&player,elf,elfBytes,12,give,&take,matrices,&ledger,pause);
 enemy->hitareas.units[0]=take;
 /* A simultaneous outgoing Give and amplified Take can straddle the
  * last active interval. Use the issued clip for audio and Move. */
 {
  const gh_actor_motion before=*m;
  const unsigned attacks[][3]={{0x69c,4,61},{0x6a4,4,32},{0x6a4,8,32},{0x6b0,4,48},
     {0x6dc,4,24},{0x6dc,8,24},{0x6f4,4,24},{0x6f4,8,24}};
  expected=b->entry.init->random;
  for(unsigned i=0;i<sizeof(attacks)/sizeof(attacks[0]);i++){
   const unsigned row=attacks[i][0],seq=row+attacks[i][1];
   gh_actor_motion_call attack={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&attack,m,&m->b,word(m->b.resource+row),
      word(m->b.resource+seq),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&attack)&&attack.complete);
   a[0x17c3]=0;put(a+0x548,(40u<<16)|74u);put(a+0x17ac,64);put(a+0x17b4,24);
   put(a+0x2f4,0x701);put(a+0x16d0,0x04300002);put(a+0x16d4,0x08000400);
   a[0x17b0]=15;a[0x17ca]=10;a[0x17cb]=0;
   const unsigned bits=row==0x6a4?0x1c3:row==0x6dc||row==0x6f4?0x901:0x981;
   m->sequence_time=(float)attacks[i][2];
   if(seq==0x6e4)memcpy(&m->sequence_time,&(uint32_t){0x41bffffe},4);
   memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x41cbfffe);put(a+0x3ac,bits);
   C(gh_enemy_em03_swing_critical_post(live.model)&&!gh_enemy_em03_unarmed_knockdown(enemy,&player));
   m->original_call.candidate_offset+=4;C(!gh_enemy_em03_swing_critical_post(live.model));
   m->original_call.candidate_offset-=4;
   put(a+0x3ac,bits^1);C(!gh_enemy_em03_swing_critical_post(live.model));put(a+0x3ac,bits);
   put(a+0x17ac,63);C(!gh_enemy_em03_swing_critical_post(live.model));put(a+0x17ac,64);
   if(seq==0x6e4){
    const float saved=m->sequence_time;
    m->sequence_time=25;memcpy(a+0x41c,&m->sequence_time,4);
    C(!gh_enemy_em03_swing_critical_post(live.model));
    put(a+0x3ac,0x100);C(!gh_enemy_em03_swing_critical_post(live.model));
    m->sequence_time=saved;memcpy(a+0x41c,&saved,4);put(a+0x3ac,bits);
   }
   put(a+0x16d4,0x08000000);a[0x17b0]=14;a[0x17ca]=9;
   C(gh_enemy_em03_unarmed_knockdown(enemy,&player)&&!gh_enemy_em03_swing_critical_post(live.model));
   C(gh_enemy_em03_unarmed_knockdown(enemy,&player)&&word(a+0x17ac)==64&&
     word(a+0x548)>>16==40&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   *m=before;
  }
 }
 gh_actor_motion_call swing={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&swing,m,&m->b,word(m->b.resource+0x6a4),
   word(m->b.resource+0x6a8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&swing)&&swing.complete);
 put(a+0x548,(17u<<16)|74u);put(a+0x17ac,41);put(a+0x17b4,24);put(a+0x2f4,0x701);
 put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);put(a+0x3ac,0x9c0);
 a[0x17c3]=0;a[0x17b0]=14;a[0x17ca]=9;a[0x17cb]=0;
 m->sequence_time=29;memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x41f00000);
 C(gh_enemy_em03_unarmed_knockdown(enemy,&player)&&!gh_enemy_em03_swing_critical_post(live.model));
 C(!gh_enemy_em03_unarmed_knockdown(enemy,&actor->view));
 expected=b->entry.init->random;
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)put(take.bytes+0x4c,11);
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)a[0x17ca]=10;
  if(bad==3)enemy->timers.room_weapon_handle=1;
  if(bad==4)put(a+0x6ec,1);
  gh_enemy202_move no={.stage=8,.dispatch_pc=0x24c0f0};
  C(gh_enemy202_move_00208be0(&no,enemy,&player,elf,elfBytes)&&no.frontier==0x24c0f0&&
    !no.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  put(take.bytes+0x4c,12);if(bad==1)m->original_call.candidate_offset--;
  a[0x17ca]=9;enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
 }
 release=(turn_release_probe){.pause=1};a[0x570]=65;a[0x571]=1;put(a+0x574,2);
 gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
 C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x306200&&
   fall.reaction_resource_offset==0x5e0&&fall.state1_phase==7&&release.sentinel_calls==1&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 release.pause=0;
 fall.substate67_motion.candidate_offset++;
 C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x253de8&&
   fall.state1_phase==7&&release.sentinel_calls==1&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 fall.substate67_motion.candidate_offset--;
 C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.state1_phase==8&&
   release.sentinel_calls==2&&m->motion.offset==word(m->b.resource+0x5e0)&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 /* A surviving amplified hit can flip directly from the first 5E0
  * landing. There is no further Give, HP refund or second mirror draw. */
 {
  const gh_actor_motion previous=*m;
  uint8_t *saved=malloc(actor->view.size);C(saved);memcpy(saved,a,actor->view.size);
  uint8_t score[2];memcpy(score,b->entry.save.bytes+0x1c,2);
  memcpy(b->entry.save.bytes+0x1c,&(uint16_t){4000},2);
  put(a+0x2f4,0x1401);put(a+0x548,(40u<<16)|74u);put(a+0x17ac,64);put(a+0x17b4,24);
  put(a+0x54c,0x40800000);put(a+0x5f0,0);put(a+0x3ac,0x20c);a[0x17c3]=0;a[0x17b8]=1;
  m->sequence_time=13;memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x41600000);
  for(unsigned bad=0;bad<5;bad++){
   if(!bad)m->original_call.candidate_offset++;
   if(bad==1)put(a+0x17ac,63);
   if(bad==2)put(a+0x54c,0);
   if(bad==3)a[0x17b8]=2;
   if(bad==4)a[0x41c]^=1;
   gh_enemy202_move no={.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&no,enemy,&player,elf,elfBytes)&&no.frontier==0x24c0f0&&
     !no.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   if(!bad)m->original_call.candidate_offset--;
   if(bad==4)a[0x41c]^=1;
   put(a+0x17ac,64);put(a+0x54c,0x40800000);a[0x17b8]=1;
  }
  const gh_actor_motion landed=*m;
  uint8_t *start=malloc(actor->view.size);C(start);memcpy(start,a,actor->view.size);
  for(unsigned side=0;side<2;side++){
   uint32_t draw;gh_game_mt after;
   memcpy(a,start,actor->view.size);*m=landed;
   for(unsigned seed=0;;seed++){
    C(seed<256);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
    after=b->entry.init->random;C(!gh_game_mt_next_0030f348(&after,&draw));
    if((draw&1u)==side)break;
   }
   for(unsigned step=0;step<2;step++){
   gh_enemy202_move flip={.stage=8,.dispatch_pc=0x24c0f0};
   int rc=gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elfBytes);
   if(flip.frontier!=0x26ef60)fprintf(stderr,"MD1 critical flip rc%d pc%X step%u\n",rc,flip.frontier,step);
   C(rc&&flip.frontier==0x26ef60&&word(a+0x2f4)==0x11401&&a[0x17c3]==(draw&1u)&&
     word(a+0x17ac)==64&&word(a+0x548)>>16==40&&m->motion.offset==word(m->b.resource+0x618)&&
     m->sequence_offset==word(m->b.resource+0x61c)&&m->original_call.blend_frames==3&&
     !memcmp(&after,&b->entry.init->random,sizeof(after)));
   }
  }
  free(start);
  memcpy(b->entry.save.bytes+0x1c,score,2);memcpy(a,saved,actor->view.size);free(saved);
  *m=previous;b->entry.init->random=expected;
 }
 /* At time 2 another Give12 reaches 20DA18. Check both exits on
  * the same issued clip, including that a declined roll retains C1. */
 put(a+0x2f4,0x10701);put(a+0x16d0,0x04201002);put(a+0x16d4,0x08000000);
 put(a+0x3ac,4);put(a+0x54c,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
 m->sequence_time=2;memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x40400000);
 for(unsigned refuse=0;refuse<2;refuse++){
  uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!!(draw%6u)==refuse)break;
  }
  put(a+0x2f4,0x10701);put(a+0x54c,0);put(a+0x548,(17u<<16)|74u);put(a+0x17ac,41);put(a+0x17b4,24);
  gh_enemy202_hit_call follow={0};
  const int rc=gh_enemy202_hit_0020a178(&follow,enemy,&player,1,&pc);
  if(rc||follow.reacted!=refuse)fprintf(stderr,"MD1 follow rc%d pc%X phase%u selector%u hp%u saved%u power%u state%X\n",
    rc,pc,follow.phase,a[0x17b8],word(a+0x548)>>16,word(a+0x17ac),word(a+0x17b4),word(a+0x2f4));
  C(!rc&&follow.phase==5&&follow.reacted==refuse&&word(a+0x2f4)==(refuse?0x10701u:0x901u)&&
    (word(a+0x548)>>16)==(refuse?5u:17u)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 }
 m->original_call.candidate_offset++;
 gh_enemy202_move stale_fall={.stage=8,.dispatch_pc=0x24c0f0};
 C(gh_enemy202_move_00208be0(&stale_fall,enemy,&player,elf,elfBytes)&&stale_fall.frontier==0x24c0f0&&
   m->sequence_time==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 m->original_call.candidate_offset--;
 gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
 C(gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes)&&next.frontier==0x26ef60&&
   m->sequence_time==3&&release.sentinel_calls==2);
 /* A completed 5E0 reaches 257D30 empty-handed. The ordinary 368
  * remains selected, never the held 7A4. A stale row must not advance. */
 put(a+0x2f4,0x0d01);put(a+0x16d0,0x04200002);put(a+0x3ac,0x218);
 m->sequence_time=47;memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x423c0000);
 a[0x436]=1;put(a+0x5b4,0);put(a+0x17cc,0);
 for(unsigned bad=0;bad<4;bad++){
  if(!bad)a[0x436]=0;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)a[0x17c3]=1;
  if(bad==3)enemy->timers.room_weapon_handle=1;
  gh_enemy202_move invalid={.stage=8,.dispatch_pc=0x24c0f0};
  C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x24c0f0&&
    !invalid.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  a[0x436]=1;if(bad==1)m->original_call.candidate_offset--;a[0x17c3]=0;
  enemy->timers.room_weapon_handle=0;
 }
 for(unsigned step=0;step<2;step++){
  gh_enemy202_move rise={.stage=8,.dispatch_pc=0x24c0f0};
  int ret=gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elfBytes);
  if(rise.frontier!=0x26ef60)fprintf(stderr,"MD1 rise rc%d pc%X phase%u stage%u state%X\n",ret,rise.frontier,rise.state1_phase,rise.substate67_stage,word(a+0x2f4));
  C(ret&&rise.frontier==0x26ef60&&word(a+0x2f4)==0x10d01&&
    m->motion.offset==word(m->b.resource+0x368)&&m->sequence_offset==word(m->b.resource+0x36c)&&
    m->original_call.release_previous&&m->original_call.blend_frames==10&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 }
 /* Actual Give12 on the rising 368 after the previous 17 -> 5.
  * Test both the restorative and the lethal 20B630 branch. */
 for(unsigned trial=0;trial<2;trial++){
  const unsigned decline=!trial;
  uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!!(draw&7u)==decline)break;
  }
  put(a+0x2f4,0x10d01);put(a+0x54c,0);put(a+0x548,(5u<<16)|74u);put(a+0x17ac,17);put(a+0x17b4,12);
  put(a+0x3ac,0x208);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
  m->sequence_time=decline?25.f:3.f;memcpy(a+0x41c,&m->sequence_time,4);
  memcpy(a+0x430,&(float){m->sequence_time+1},4);
  gh_enemy202_hit_call kick={0};
  const int rc=gh_enemy202_hit_0020a178(&kick,enemy,&player,1,&pc);
  if(rc||kick.reacted!=decline)fprintf(stderr,"MD1 rise kick pc%X phase%u hp%u status%u action%X\n",pc,
    kick.phase,word(a+0x548)>>16,rc,word(a+0x2f4));
  C(!rc&&kick.phase==5&&kick.reacted==decline&&word(a+0x2f4)==(decline?0x701u:0x1401u)&&
    (word(a+0x548)>>16)==(decline?0u:5u)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(!decline){
   for(unsigned bad=1;bad<=5;bad++){
    if(bad==1)m->original_call.candidate_offset++;
    if(bad==2)a[0x41c]^=1;
    if(bad==3)put(a+0x17ac,6);
    if(bad==4)enemy->timers.room_weapon_handle=1;
    if(bad==5)a[0x1866]=1;
    gh_enemy202_move invalid={.stage=8,.dispatch_pc=0x24c0f0};
    C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x24c0f0&&
      !invalid.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    if(bad==1)m->original_call.candidate_offset--;
    if(bad==2)a[0x41c]^=1;
    put(a+0x17ac,5);enemy->timers.room_weapon_handle=0;a[0x1866]=0;
   }
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned step=0;step<2;step++){
    gh_enemy202_move flip={.stage=8,.dispatch_pc=0x24c0f0};
    int ret=gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elfBytes);
    if(flip.frontier!=0x26ef60)fprintf(stderr,"MD1 flip rc%d pc%X phase%u stage%u state%X\n",ret,flip.frontier,flip.state1_phase,flip.substate67_stage,word(a+0x2f4));
    C(ret&&flip.frontier==0x26ef60&&word(a+0x2f4)==0x11401&&a[0x17c3]==(draw&1)&&
      m->motion.offset==word(m->b.resource+0x618)&&m->sequence_offset==word(m->b.resource+0x61c)&&
      m->original_call.release_previous&&m->original_call.blend_frames==3&&m->original_call.flags==2*(draw&1)&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   }
  }
 }
 put(a+0x548,(5u<<16)|74u);
 /* 24DA80 at zero wait already consumed its draw. A pending home
  * timer is checked before the range table on both unarmed rows. */
 for(unsigned i=0;i<2;i++){
  unsigned row=i?0x78c:0x784;
  gh_actor_motion_call front={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&front,m,&m->b,word(m->b.resource+row),
     word(m->b.resource+row+4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&front)&&front.complete);
  put(a+0x2f4,0x10101);put(a+0x16c4,0);put(a+0x16c0,0x3f800000);put(a+0x17cc,0);
  put(a+0x618,0x401c6000);put(a+0x17b4,6);put(a+0x17ac,11);put(a+0x5f4,0);
  gh_enemy202_move choose={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=22};
  m->original_call.candidate_offset++;
  int rc=gh_enemy202_move_00208be0(&choose,enemy,&player,elf,elfBytes);
  if(choose.frontier!=0x262aa8)fprintf(stderr,"MD1 bad front pc%X phase%u\n",choose.frontier,choose.state1_phase);
  C(rc&&choose.frontier==0x262aa8&&choose.state1_phase==22&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  rc=gh_enemy202_move_00208be0(&choose,enemy,&player,elf,elfBytes);
  if(choose.frontier!=0x26ef60)fprintf(stderr,"MD1 front pc%X phase%u state%X\n",choose.frontier,choose.state1_phase,word(a+0x2f4));
  C(rc&&choose.frontier==0x26ef60&&word(a+0x2f4)==0x1300&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 }
 puts("PASS unarmed MD1 fall to get-up and short front to attack choice");
 enemy->hitareas.units[0]=original_body;
 for(unsigned i=0;i<5;i++)
  C(!gh_hitarea_shapes_abort_object(&give[i],&pc)&&!gh_hitarea_object_release_empty_001fe278(&give[i],&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 puts("PASS unarmed MD1 Give12 critical fall, retained ledger, no drop draw and C1 retry");
 free(pl);
 C(!gh_enemy_ems_release_native(&owner,&pc));
}
