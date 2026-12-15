/* Resume before 157C18. A rejected invocation must remain at its selector
 * and never sample the final frame twice. */
static void check_card_attack_return(gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes,int long_attack)
{
 gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=long_attack?0x11500:0x14200,choose=long_attack?166:233;
 const float last=long_attack?175:60,prior_sample=last-1;
 const uint8_t flags=long_attack?0xd0:0x10;
 const gh_actor_motion bound=*m;
 uint8_t *a=enemy->entry.object.view.bytes,baseline[0x1980];
 memcpy(baseline,a,sizeof(baseline));
 const gh_game_mt rng=enemy->entry.b.init->random;
 uint8_t *save=enemy->entry.b.save.bytes,heat[2];memcpy(heat,save+0x1c,2);
 const uint32_t prior=word(player->bytes+0x2f4),player_flags=word(player->bytes+0x15f4);
 put(player->bytes+0x15f4,player_flags&~0x1000u);
 save[0x1c]=save[0x1d]=0;put(player->bytes+0x2f4,0);
 for(unsigned trial=0;trial<4;trial++){
  *m=bound;memcpy(a,baseline,sizeof(baseline));
  memcpy(a+0x430,&last,4);memcpy(a+0x41c,&prior_sample,4);a[0x436]=0;
  if(long_attack)put(a+0x608,0x40000000);
  put(a+0x438,0);put(a+0x27c,0);put(a+0x440,0x3f800000);put(a+0x444,0x3f800000);
  put(a+0x738,0);put(a+0x16c0,0);put(a+0x1734,0);put(a+0x16ec,0);put(a+0x760,0);
  put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000400);put(a+0x104,0);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);
  target[0]+=1;target[2]+=trial==1?-1.0f:1.0f;memcpy(a+0x16a0,target,12);
  a[0x1864]=(uint8_t)(trial>=2);
  gh_enemy202_move move={.stage=10,.pending_ai_pc=long_attack?0x21a538:0x230f20,
    .substate67_stage=long_attack?163:232};
  if(trial==3)m->original_call.release_previous=0;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
  if(a[0x436]!=1||(move.frontier==0x2705d8u)!=(trial==3))
   fprintf(stderr,"CARD_TURN return%u status%u pc%08X stage%u frame%08X flags%X pending%u\n",
      trial,status,move.frontier,move.substate67_stage,word(a+0x430),word(a+0x3ac),a[0x1864]);
  C(a[0x436]==1&&m->sequence_time==last&&!memcmp(a+0x41c,&last,4)&&(word(a+0x3ac)&0xffff)==flags);
  if(trial==3){
   C(status&&move.frontier==0x2705d8&&move.substate67_stage==choose);
   m->original_call=bound.original_call;
   for(unsigned bad=0;bad<6;bad++){
    if(bad==0)a[0x1864]=2;
    if(bad==1)m->original_call.candidate_offset++;
    if(bad==2)m->original_call.blend_frames++;
    if(bad==3)a[0x436]=0;
    if(bad==4)memcpy(a+0x41c,&prior_sample,4);
    if(bad==5)a[0x3ac]^=1;
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
    C(status&&move.frontier==0x2705d8&&word(a+0x2f4)==state&&move.substate67_stage==choose&&
      a[0x1864]==(bad?1:2)&&!memcmp(&rng,&enemy->entry.b.init->random,sizeof(rng)));
    a[0x1864]=1;m->original_call=bound.original_call;a[0x436]=1;memcpy(a+0x41c,&last,4);a[0x3ac]=flags;
   }
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
  }
  C(move.frontier!=0x2705d8&&word(a+0x2f4)==(trial>=2?0x6c00u:trial?0x800u:0)&&
    !a[0x1864]&&a[0x436]==1&&!memcmp(&rng,&enemy->entry.b.init->random,sizeof(rng)));
 }
 put(player->bytes+0x2f4,prior);put(player->bytes+0x15f4,player_flags);memcpy(save+0x1c,heat,2);
 *m=bound;memcpy(a,baseline,sizeof(baseline));
 printf("PASS registered EM27 %X final sample -> 2705D8 idle, turn, 6C and rejected-call retry\n",
   long_attack?0x21a538:0x230f20);
}

/* The actual R101 factory and collision pair supply the owner and packet.
 * Vary only the sampled 1B8 turn and the independently seeded counter. */
static void check_registered_card_turn(gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 gh_hitarea_object *take=&enemy->hitareas.units[0];
 const gh_object_view *resource=&enemy->entry.resource;
 uint8_t *a=enemy->entry.object.view.bytes;
 uint8_t actor[0x1980],packet[0x64],heat[sizeof(init->heat)];
 C(enemy->entry.object.view.size>=sizeof(actor)&&take->size>=sizeof(packet));
 memcpy(actor,a,sizeof(actor));memcpy(packet,take->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt saved_rng=init->random;
 C(word(packet+0x44)==0x70064&&word(packet+0x4c)==3&&word(packet+0x60)==3);
 C(enemy->hitareas.created[0]&&word(a+0x564)==0x227&&a[0x1650]==4&&enemy->entry.b.work->room==0x101);
 gh_title_player_view *owner=NULL;C(!gh_hitarea_object_actor(take,&owner)&&owner==&enemy->entry.object.view);
 C(player->size>=0x15f8);
 put(a+0x2f4,0x11500);put(a+0x570,0xffff);a[0x17c3]=0;
 put(a+0x5a8,0x3f800000u);m->sequence_valid=0;
 gh_actor_motion_call sweep={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&sweep,m,&m->b,
   word(resource->bytes+0x6b8),word(resource->bytes+0x6c0),0,10,0,1)&&
   !gh_actor_motion_call_step_002a8578(&sweep)&&sweep.complete);
 check_card_attack_return(enemy,player,elf,elfBytes,1);
 *m=old;memcpy(a,actor,sizeof(actor));
 put(a+0x2f4,0x14200);put(a+0x570,0xffff);a[0x17c3]=0;
 put(a+0x5a8,0x3f800000u);m->sequence_valid=0;
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
   word(resource->bytes+0x1b8),word(resource->bytes+0x1bc),0,5,0,1)&&
   !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 check_card_attack_return(enemy,player,elf,elfBytes,0);
 const gh_actor_motion bound=*m;
 uint8_t baseline[0x1980];memcpy(baseline,a,sizeof(baseline));
 uint32_t pc=0;unsigned mirrors=0,landings=0;
 /* The room script normally assigns the card after factory entry. Supply
  * that post-script item here, without running the room script in this test. */
 for(unsigned trial=0;trial<71;trial++){
  const unsigned frame=trial<61?trial:10;
  *m=bound;memcpy(a,baseline,sizeof(baseline));memcpy(take->bytes,packet,sizeof(packet));
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  put(a+0x560,0x3e3);put(a+0x548,0x01420142);put(a+0x54c,0);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
  put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
  put(a+0x17a4,0);put(a+0x17a8,0);a[0x17bf]=0;a[0x17c1]=0;
  memset(a+0x17ca,0,2);put(player->bytes+0x5fc,0);
  float time=(float)frame;memcpy(a+0x430,&time,4);
  /* Sample real metadata without emitting a second presentation event. */
  memcpy(a+0x41c,&time,4);m->sequence_time=time;
  uint16_t flags=(frame<=31?0x20:0)|(frame>=5&&frame<=6?2:0)|(frame>=10&&frame<=31?0x800:0)|
    (frame>=22&&frame<=32?0x100:0)|(frame>=25&&frame<=30?1:0)|(frame>=49?0x10:0);
  memcpy(a+0x3ac,&flags,2);
  time+=1;memcpy(a+0x430,&time,4);
  gh_game_mt_seed_0030f2b0(&init->random,frame+1);
  const gh_game_mt start=init->random;
  switch(trial){
   case 61:m->original_call.complete=0;break;
   case 62:m->original_call.release_previous=0;break;
   case 63:m->original_call.candidate_offset++;break;
   case 64:m->original_call.motion_offset++;break;
   case 65:m->original_call.blend_frames++;break;
   case 66:m->b.borrowed_resource_handle=7;break;
   case 67:a[0x3ac]^=1;break;
   case 68:m->sequence_time-=1;break;
   case 69:a[0x17b8]=1;break;
   case 70:put(a+0x16e8,196);break;
  }
  gh_enemy202_hit_call hit={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc);
  if(trial>=61&&trial<70){
   C(status&&pc==0x20a178&&!hit.phase&&word(a+0x548)==0x01420142&&!word(a+0x16e8)&&
     !memcmp(&start,&init->random,sizeof(start)));
   continue;
  }
  if(trial==70){
   C(status&&pc==0x26ecd0&&hit.phase==14&&word(a+0x16e8)==201&&(word(a+0x548)>>16)==319);
   C(gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&pc==0x26ecd0&&
     word(a+0x16e8)==201&&(word(a+0x548)>>16)==319&&!memcmp(&start,&init->random,sizeof(start)));
   continue;
  }
  if(status)fprintf(stderr,"CARD_TURN sample%u flags%X status%u pc%08X phase%u hp%u pressure%u model%X vtbl%X/%X selectors%u/%u\n",
    frame,flags,status,pc,hit.phase,word(a+0x548)>>16,word(a+0x16e8),word(a+0x560),
    player->original_vtable214,word(player->bytes+0x214),a[0x17b8],a[0x17bd]);
  C(!status&&hit.phase==5&&word(a+0x16e8)==5);
  if(frame<=31){
   gh_game_mt expected=start;uint32_t draw=1;
   if(frame<22)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!memcmp(&expected,&init->random,sizeof(expected)));
   C(word(a+0x2f4)==((draw&3)?0x01000801u:0x901u));
   C((word(a+0x548)>>16)==((draw&3)?(frame<22?319u:316u):322u));
  }
  gh_game_mt next=init->random;const uint32_t hp=word(a+0x548);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&word(a+0x548)==hp&&
    word(a+0x16e8)==5&&!memcmp(&next,&init->random,sizeof(next)));
  if(word(a+0x2f4)==0x01000801u){
   C(gh_enemy_em27_airborne_turn_post(enemy,player));
   const uint32_t power=word(a+0x17b4);
   put(a+0x17b4,power+1);C(!gh_enemy_em27_airborne_turn_post(enemy,player));put(a+0x17b4,power);
   m->original_call.release_previous=0;C(!gh_enemy_em27_airborne_turn_post(enemy,player));m->original_call.release_previous=1;
   gh_game_mt expected=next;uint32_t side,unused;
   C(!gh_game_mt_next_0030f348(&expected,&side)&&!gh_game_mt_next_0030f348(&expected,&unused));
   stamp9_6b_sound_probe sound={.pause=1};
   m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
   gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(!status||move.frontier!=0x2cba48)fprintf(stderr,"CARD_TURN air sample%u status%u pc%08X phase%u side%u flags%X power%u prior%u\n",
       frame,status,move.frontier,move.state1_phase,side&1,word(a+0x3ac)&0xffff,power,word(a+0x17ac));
   C(status&&move.frontier==0x2cba48&&sound.calls==1&&sound.bank==1);
   C(word(a+0x5c4)==0x3d1fbe77u&&a[0x17c3]==(side&1u)&&a[0x1867]==1);
   C(m->motion.offset==word(resource->bytes+0x5b8)&&m->sequence_offset==word(resource->bytes+0x5bc)&&
     m->original_call.blend_frames==3&&m->original_call.flags==(side&1u?2u:0u)&&m->original_call.release_previous);
   C(!memcmp(&expected,&init->random,sizeof(expected)));
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   C(status&&move.frontier==0x2cba48&&sound.calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
   mirrors|=1u<<(side&1u);
   /* Simulate only the result of the floor ray decision. The real Move
    * must carry its launch invocation into either floor dispatch. */
   const int recover=frame&1;
   a[0x2f6]=recover?4:2;
   sound.pause=0;
   uint32_t facing;
   C(!gh_game_mt_next_0030f348(&expected,&facing));
   if(!recover)C(!gh_game_mt_next_0030f348(&expected,&unused));
   move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   const size_t row=recover?0x5c8:0x5c0;
   if(a[0x2f6]!=(recover?5:3)||!status||move.frontier!=0x26ef60)fprintf(stderr,"CARD_TURN floor sample%u status%u pc%08X phase%u step%u bound%u mirror%u row%X\n",
       frame,status,move.frontier,move.state1_phase,a[0x2f6],m->sequence_valid,facing&1,move.reaction_resource_offset);
   /* Camera deliberately unbound. Stop after Move sampled the floor clip. */
   C(status&&move.frontier==0x26ef60);
   C(a[0x2f6]==(recover?5:3)&&m->motion.offset==word(resource->bytes+row)&&
     m->sequence_offset==word(resource->bytes+row+4)&&m->original_call.flags==(facing&1u?2u:0u));
   C(!memcmp(&expected,&init->random,sizeof(expected))&&word(a+(recover?0x54c:0x600))==(recover?0x41200000u:0x3f800000u));
   landings|=1u<<(2*recover+(facing&1u));
  }
 }
 C(mirrors==3&&landings==15);
 *m=old;memcpy(a,actor,sizeof(actor));memcpy(take->bytes,packet,sizeof(packet));
 memcpy(init->heat,heat,sizeof(heat));init->random=saved_rng;
 puts("PASS R101 linked turn, all 61 integer flag samples, published Square, pressure retry, 9 invalid samples, both air mirrors and floor choices");
}
