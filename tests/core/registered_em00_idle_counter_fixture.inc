/* Reuse the actual Square ledger for all three powers, including the
 * second contact at 71 HP. The caller restores actors, model, Take and MT. */
static int check_em00_idle_counter(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned power)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *e=entry->object.view.bytes,*p=player->view.bytes;
 const uint8_t *row=entry->resource.bytes+0x98;
 CHECK(word(row)==0x1792c0&&word(row+4)==0x17bd00);
 entry->b.work->room=0x101;entry->request.entry_number=12;entry->request.appearance=e[0x1650]=4;
 memcpy(e+0x640,&(uint16_t){12},2);memset(e+0x2f4,0,4);e[0x17c3]=0;
 gh_actor_motion_call bind={0};uint32_t pc=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(row),word(row+4),0,10,0,1)&&
       !gh_actor_motion_call_step_002a8578(&bind)&&m->motion.frames==101);
 e[0x2f6]=1;memcpy(e+0x548,&(uint32_t){(71u<<16)|74u},4);
 memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x04200402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x17b9,1,5);e[0x17bf]=1;e[0x17c1]=0;
 memcpy(e+0x760,&(uint32_t){1036773600},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memset(p+0x5fc,0,4);init->heat[0x10]=0;
 uint8_t *saved=malloc(entry->object.view.size);CHECK(saved);
 memcpy(saved,e,entry->object.view.size);
 const gh_actor_motion bound=*m;const gh_object_view resource=entry->resource;
 for(unsigned trial=0;trial<40;++trial){
  memcpy(e,saved,entry->object.view.size);*m=bound;
  const int turning=trial>=12&&trial<16,swing=trial>=16&&trial<20,grab=trial>=20;
  if(turning||swing||grab){
   const uint8_t *clip=entry->resource.bytes+(turning?0xb0:grab?0x50c:0x144);
   bind=(gh_actor_motion_call){0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(clip),word(clip+4),0,10,0,1)&&
         !gh_actor_motion_call_step_002a8578(&bind));
   if(grab)CHECK(m->motion.frames==61&&m->motion.offset==word(clip)&&m->sequence_offset==word(clip+4));
   else CHECK(m->motion.offset==(turning?0x17f340:0x198c00)&&m->sequence_offset==(turning?0x1810c0:0x19a380));
   memcpy(e+0x2f4,&(uint32_t){turning?0x30000:grab?0x14b00:0x11500},4);
   if(swing||grab){
    memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   }
  }
  /* Both counter outcomes at the start, observed frame7 and both sides
   * of SEQ800, including its last noncritical sample. */
  static const float grab_samples[]={0,7,9,10,19};
  float sample=grab?(trial<30?grab_samples[(trial-20)/2]:7):swing?38:trial==2?0:trial==3?99:4;
  memcpy(e+0x430,&sample,4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        death_half(e+0x3ac)==(grab&&sample>=10?0x800:swing?0x50:0));
  sample+=1;memcpy(e+0x430,&sample,4);
  switch(trial){
  case 4:m->original_call.release_previous=0;break;
  case 5:m->original_call.candidate_offset+=4;break;
  case 6:m->original_call.blend_frames=m->blend_frames=5;break;
  case 7:m->sequence_time+=1;break;
  case 8:m->sequence_time=101;memcpy(e+0x41c,&m->sequence_time,4);break;
  case 9:m->b.borrowed_resource_handle=1;break;
  case 10:entry->resource.source.owner=NULL;break;
  case 11:m->motion.offset=m->original_call.motion_offset=word(entry->resource.bytes+0xb0);break;
  case 14:case 18:m->original_call.candidate_offset+=4;break;
  case 15:case 19:case 34:case 35:m->sequence_time+=1;break;
  case 30:case 31:m->original_call.candidate_offset+=4;break;
  case 32:case 33:m->original_call.release_previous=0;break;
  case 36:case 37:m->b.borrowed_resource_handle=1;break;
  case 38:case 39:e[0x17c3]=1;break;
  }
  const unsigned counter=trial&1u;
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;++seed){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   if(((draw&31u)==3u)==counter)break;
  }
  const gh_game_mt initial=init->random;
  gh_enemy202_hit_call call={0};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
  if((trial>=4&&trial<12)||(trial>=12&&trial<20&&(trial&2u))||trial>=30){
   CHECK(status&&pc==0x20cd00&&call.phase==3&&death_half(e+0x54a)==71u-power&&
     !memcmp(&initial,&init->random,sizeof(initial)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&pc==0x20cd00&&
         death_half(e+0x54a)==71u-power&&!memcmp(&initial,&init->random,sizeof(initial)));
   entry->resource=resource;
   continue;
  }
  if(status)fprintf(stderr,"idle Square power%u trial%u pc%08X phase%u hp%u\n",power,trial,pc,call.phase,death_half(e+0x54a));
  if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!status&&!pc&&call.phase==5&&word(e+0x2f4)==(counter?0xa00u:1u)&&
    death_half(e+0x54a)==(counter?71u:71u-power)&&e[0x17bf]==(counter?1:2)&&
    word(e+0x17ac)==71&&word(e+0x17b4)==power&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&
    death_half(e+0x54a)==(counter?71u:71u-power)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* 211F1C idle, Heat active. Use a seed whose second roll would
  * counter an ordinary punch. Neither hit may take that roll. */
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t hit[0x64];memcpy(hit,body->bytes,sizeof(hit));
 const uint32_t old_flags=word(p+0x15f4);
 entry->b.work->room=0x102;init->heat[0x10]=1;
 for(unsigned pose=0;pose<14;++pose)for(unsigned fault=0;fault<4;++fault){
  const int triangle=pose==1,r105=pose>=8,grab=pose==10,attack=pose>=4&&pose<=10;
  memcpy(e,saved,entry->object.view.size);*m=bound;
  if(pose>=2){
   static const unsigned rows[]={0x2d0,0x2d8,0x12c,0x1ac,0x150,0x19c,0x12c,0x19c,0x50c,0x98,0x2d0,0x2d8};
   if(r105){
    entry->b.work->room=0x105;entry->request.entry_number=e[0x640]=0;
    entry->request.appearance=e[0x1650]=0;
    memcpy(e+0x17ac,&(uint32_t){79},4);memcpy(e+0x17b4,&(uint32_t){5},4);
   }
   const uint8_t *front=entry->resource.bytes+rows[pose-2];
   bind=(gh_actor_motion_call){0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(front),word(front+4),0,(attack||pose==11)?10:2,0,1)&&
         !gh_actor_motion_call_step_002a8578(&bind));
   memcpy(e+0x2f4,&(uint32_t){0x10001},4);memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
  }
  memcpy(body->bytes,hit,sizeof(hit));memcpy(p+0x15f4,&(uint32_t){fault==1?0:16},4);
  memcpy(e+0x548,&(uint32_t){0x004a004a},4);e[0x622]=0;e[0x17bf]=0;
  if(pose==11){
   memcpy(e+0x2f4,&(uint32_t){0x10000},4);
   memcpy(e+0x16d0,&(uint32_t){0x04200402},4);
  }
  if(attack){
   memcpy(e+0x2f4,&(uint32_t){grab?0x14b00:0x11500},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   static const unsigned motion[]={0x194b40,0x1a98c0,0x19a500,0x1a8280,0x194b40,0x1a8280,0x23edc0};
   static const unsigned seq[]={0x195dc0,0x1ab340,0x19bcc0,0x1a9680,0x195dc0,0x1a9680,0x240c40};
   CHECK(m->motion.offset==motion[pose-4]&&m->sequence_offset==seq[pose-4]);
  }
  float frame=grab?5:pose==9?13:pose==8?2:pose==7?15:attack?0:pose>=12?9:4;
  memcpy(e+0x430,&frame,4);
  const unsigned expected_flags=pose==6?0x880:pose==4||(attack&&pose>=7&&!grab)?0x800:0;
  /* 19C frame 15 publishes CORE131 before the SEQ intervals. */
  close_sample_cue cue={.actor=m->b.model};
  const gh_motion_sound_consumer sound=m->b.sound;void *context=m->b.sound_context;
  m->b.sound=close_sample_sound;m->b.sound_context=&cue;
  const gh_actor_motion_status sampled=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  m->b.sound=sound;m->b.sound_context=context;
  CHECK(pose==7?(cue.calls==1&&!cue.bank&&cue.program==131):!cue.calls);
  if(sampled||death_half(e+0x3ac)!=expected_flags)
   fprintf(stderr,"Heat pose%u frame%.1f pc%X status%d flags%X expected%X\n",pose,frame,pc,sampled,death_half(e+0x3ac),expected_flags);
  CHECK(!sampled&&death_half(e+0x3ac)==expected_flags);
  frame+=1;memcpy(e+0x430,&frame,4);
  if(triangle){
   memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
  }
  if(fault==2)m->original_call.candidate_offset+=4;
  if(fault==3)m->b.borrowed_resource_handle=1;
  if(pose==7&&!fault){
   /* The same completed 19C makes the second roll eligible without
    * Heat. Use the same seed with both contacts and check the refund. */
   const gh_actor_motion clip=*m;const gh_game_mt old=init->random;
   uint8_t *before=malloc(entry->object.view.size);CHECK(before);
   memcpy(before,e,entry->object.view.size);init->heat[0x10]=0;
   memcpy(p+0x15f4,&(uint32_t){0},4);
   gh_game_mt mt;uint32_t x;
   for(unsigned seed=1;;++seed){
    CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);mt=init->random;
    CHECK(!gh_game_mt_next_0030f348(&mt,&x)&&!gh_game_mt_next_0030f348(&mt,&x));if((x&31u)==3u)break;
   }
   gh_enemy202_hit_call press={0};
   CHECK(!gh_enemy202_hit_0020a178(&press,enemy,&player->view,2,&pc)&&press.phase==5&&!press.reacted&&
         word(e+0x2f4)==0xa00&&death_half(e+0x54a)==74&&!memcmp(&init->random,&mt,sizeof(mt)));
   memcpy(e,before,entry->object.view.size);free(before);*m=clip;init->random=old;
   init->heat[0x10]=1;memcpy(p+0x15f4,&(uint32_t){16},4);
  }
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;++seed){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));gh_game_mt second=expected;
   CHECK(!gh_game_mt_next_0030f348(&second,&draw));if((draw&31u)==3u)break;
  }
  const gh_game_mt initial=init->random;
  const unsigned raw=triangle?12:power,hp=74-raw*2;
  gh_enemy202_hit_call call={0};
  for(unsigned attempt=0;attempt<2;++attempt){
   const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
   if(!fault&&status)fprintf(stderr,"idle Heat raw%u attempt%u pc%08X phase%u hp%u\n",raw,attempt,pc,call.phase,death_half(e+0x54a));
   if(fault){
    CHECK(status&&pc==((triangle||r105)?0x20a178:0x20cd00)&&death_half(e+0x54a)==((triangle||r105)?74:hp)&&
          !memcmp(&initial,&init->random,sizeof(initial)));
   }else{
    CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==(triangle?0x101u:1u)&&
          death_half(e+0x54a)==hp&&word(e+0x17ac)==74&&word(e+0x17b4)==raw&&
          !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  if(r105&&!fault){
   memset(e+0x5b4,0,4);
   m->original_call.candidate_offset+=4;
   CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(e+0x5b4));
   m->original_call.candidate_offset-=4;
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==10&&
         !memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   call.phase=9;
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
         !call.impact.bank&&call.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 entry->b.work->room=0x102;
 /* A final Square on either short recoil clamps HP before 271810.
  * Validate power, reaction and the three impact draws on replay. */
 for(unsigned side=0;side<5;++side){
  const int r105=side>=2,swing=side==4;
  memcpy(e,saved,entry->object.view.size);*m=bound;
  entry->b.work->room=r105?0x105:0x102;
  entry->request.entry_number=e[0x640]=r105?0:11;entry->request.appearance=e[0x1650]=r105?0:5;
  memcpy(body->bytes,hit,sizeof(hit));memcpy(p+0x15f4,&(uint32_t){16},4);
  const uint8_t *front=entry->resource.bytes+(swing?0x12c:0x2d0+(side&1u)*8);
  bind=(gh_actor_motion_call){0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(front),word(front+4),0,swing?10:2,0,1)&&
        !gh_actor_motion_call_step_002a8578(&bind));
  if(swing)memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memcpy(e+0x2f4,&(uint32_t){swing?0x11500:0x10001},4);memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
  const unsigned prior=swing?5:side==2?1:side?2:2*power;
  memcpy(e+0x548,&(uint32_t){(prior<<16)|74},4);e[0x622]=0;e[0x17bf]=0;
  memcpy(e+0x430,&(float){swing?4:9},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(e+0x3ac)==(swing?0x800:0));
  memcpy(e+0x430,&(float){swing?5:10},4);
  gh_game_mt expected=init->random;gh_enemy202_hit_call call={0};
  const gh_actor_motion_status finish=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
  if(finish)fprintf(stderr,"Heat finish power%u side%u pc%X hp%u phase%u\n",power,side,pc,death_half(e+0x54a),call.phase);
  CHECK(!finish&&call.phase==5&&call.reacted&&
        word(e+0x2f4)==2&&!death_half(e+0x54a)&&word(e+0x17ac)==prior&&word(e+0x17b4)==power&&
        !memcmp(&expected,&init->random,sizeof(expected)));
  if(r105){
   memset(e+0x5b4,0,4);
   m->original_call.candidate_offset+=4;
   CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(e+0x5b4));
   m->original_call.candidate_offset-=4;
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==10&&
         !memcmp(&expected,&init->random,sizeof(expected)));
  }
  call.phase=9;uint32_t draw;
  for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
        !call.impact.bank&&call.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(body->bytes,hit,sizeof(hit));memcpy(p+0x15f4,&old_flags,4);init->heat[0x10]=0;
 entry->b.work->room=0x101;entry->request.entry_number=12;entry->request.appearance=4;
 free(saved);
 printf("PASS EM00 idle 20CD00 Square power%u: rank2 probe, MT, retry, stale bindings\n",power);
 return 0;
}
