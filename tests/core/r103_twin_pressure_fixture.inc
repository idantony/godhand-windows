/* First and second Square can be published before the attacker enters
 * a sidestep. Replay the retained contact against the two actual C1s.
 * 16EC is already counting down. 173C controls the frontal recovery. */
static gh_actor_motion_status grab_sequence_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(cue->model==context&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x1b58&&proof.record_index==2&&!cue->bank&&cue->program==0xaa&&
  word(cue->sequence_record)==0x00aa0013u&&proof.sequence_offset==word(proof.resource+0x1b54));
 *handle=0;*pc=0;
 return GH_ACTOR_MOTION_OK;
}

/* A retained Give07 can hit a swinging twin and the other twin in
 * 257948 on consecutive frames. Check each actor's own damage and draws. */
static int check_twin_swing_square(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned stamp,unsigned trial)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view r=entry->resource;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes;
 const int rise=trial==4||trial==5||trial==9,late=trial==8,combo=trial==3;
 const int side=trial==6||trial==7;
 const unsigned row=(rise||late)?0x368:combo?0x1b24:(trial==2||side)?0x150:trial?0x12c:0x18c;
 const unsigned power=late?6:trial?4:3;
 const unsigned skill=late?13:side||trial==9||trial==2?10:rise?29:trial?4:0;
 const unsigned points=late?25:rise?20:combo?5:side?10:trial*5;
 const unsigned action=(rise||late)?0x10d01:combo?0x11600:0x11500;
 const float sample=late?34:rise?15:combo?2:(trial==2||side)?9:trial?2.5f:stamp?8.4f:9.6f;
 const unsigned flags=late?0:rise?0x208:(trial==2||side)?0x880:0x800;
 gh_actor_motion_call bind={0};
 memcpy(p+0x2f4,&(uint32_t){action&~0x10000u},4);p[0x17c3]=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+((rise||late)?4:8)),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x430,&sample,4);
 uint32_t pc=0;int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&word(p+0x2f4)==action&&(word(p+0x3ac)&0xffffu)==flags);
 memcpy(p+0x548,&(uint32_t){594u<<16|621},4);
 memcpy(p+0x5a8,&(float){1},4);memset(p+0x17cc,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){(rise||late)?0x08001000:0x08001400},4);
 memcpy(p+0x16e8,&points,4);memset(p+0x16ec,0,4);
 memcpy(p+0x17b8,&(uint32_t){0x01020101},4);p[0x17bf]=0;p[0x17c1]=0;
 memcpy(player->bytes+0x2f4,&(uint32_t){side?(trial==6?0x02010600:0x03010600):(trial==2||trial==9)?0xb00:0x10b00},4);
 memcpy(player->bytes+0x5e8,&skill,4);
 memcpy(packet+0x44,&(uint32_t){late?0x7000a:0x70064},4);memcpy(packet+0x4c,&power,4);
 /* 20CEE8 selects 0A00 on a low-five-bit 3. Grounded Give07 takes
  * the two earlier 20B630 rolls and skips that standing probe. */
 unsigned seed;
 gh_game_mt expected;
 const int restore=trial!=4;
 for(seed=1;seed<4096;seed++){
    uint32_t a,b;
    gh_game_mt_seed_0030f2b0(&expected,seed);
    CHECK(!gh_game_mt_next_0030f348(&expected,&a));
    if(!rise){if((a&31u)==3)break;}
    else{
      CHECK(!gh_game_mt_next_0030f348(&expected,&b));
      if((!(a&7u)||b%3u==0)==restore)break;
    }
 }
 CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
 const gh_game_mt before=init->random;
 const gh_actor_motion issued=*m;
 for(unsigned fault=0;fault<5;fault++){
    gh_enemy202_hit_call bad={0};
    if(fault==0)m->original_call.release_previous=0;
    if(fault==1)entry->resource.source.generation++;
    if(fault==2)m->sequence_time+=1;
    if(fault==3)packet[0x44]++;
    if(fault==4)p[0x17c3]^=1;
    CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,5,&pc)&&!bad.phase&&
       (word(p+0x548)>>16)==594&&word(p+0x16e8)==points&&
       !memcmp(&init->random,&before,sizeof(before)));
    *m=issued;entry->resource=r;packet[0x44]=late?10:100;p[0x17c3]=0;
 }
 gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc)&&!pc&&hit.phase==5);
 CHECK(word(p+0x2f4)==(rise?(restore?0x1401u:action):0xa00u)&&
    (word(p+0x548)>>16)==(restore?594u:590u)&&word(p+0x17ac)==594&&
    word(p+0x17b4)==power&&word(p+0x16e8)==points+5&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 if(!restore){
    CHECK(gh_twin_rise_damage(p,4)&&!gh_twin_rise_damage(p,5)&&gh_twin_getup_damage(p));
    p[0x17ac]^=1;CHECK(!gh_twin_getup_damage(p));p[0x17ac]^=1;
 }
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc)&&
    word(p+0x16e8)==points+5&&!memcmp(&expected,&init->random,sizeof(expected)));
 return 0;
}

static int check_pressured_twin_square(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned rank,unsigned mirror,int guard,int timed)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes;
 const gh_object_view r=entry->resource;
 const unsigned row=guard?0x1b80:0x1b4c,step=guard||rank<5?4:8,power=guard?4:3;
 const uint32_t action=guard?0x01016900u:0x14b00u;
 uint32_t pc=0;
 memcpy(p+0x2f4,&(uint32_t){action&~0x10000u},4);p[0x17c3]=(uint8_t)mirror;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+step),0,guard?3:10,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 memcpy(p+0x430,&(float){guard?12.0f:rank==5?19.5f:20.0f},4);
 int ended=0;
 m->b.sound=grab_sequence_sound;m->b.sound_context=m->b.model;
 const gh_actor_motion_status step_status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
 if(step_status||ended||word(p+0x2f4)!=action||(word(p+0x3ac)&0xffffu))
  fprintf(stderr,"square setup rank%u row%x state%x step%d pc%08X flags%x\n",rank,row,word(p+0x2f4),step_status,pc,word(p+0x3ac));
 CHECK(!step_status&&!ended&&!(word(p+0x3ac)&0xffffu)&&word(p+0x2f4)==action);
 memcpy(p+0x548,&(uint32_t){523u<<16|621},4);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x600,&(float){guard?6:0},4);
 memcpy(p+0x16d0,&(uint32_t){guard?0x04202c02u:0x04200802u},4);
 memcpy(p+0x16d4,&(uint32_t){guard?0x08001000u:0x08001400u},4);
 memcpy(p+0x16ec,&(uint32_t){guard?92:105},4);memset(p+0x16e8,0,4);
 memcpy(p+0x173c,&(float){timed?8:0},4);
 memcpy(p+0x17b8,&(uint32_t){0x01020101},4);p[0x17bf]=3;p[0x17c1]=0;
 memcpy(player->bytes+0x2f4,&(uint32_t){guard?(mirror?0x03010600:0x10b00):0xb00},4);
 memcpy(player->bytes+0x5e8,&(uint32_t){guard?4:0},4);
 memcpy(packet+0x44,&(uint32_t){0x70064},4);memcpy(packet+0x4c,&power,4);
 arena_front_probe cue={entry,0};
 m->b.sound=arena_front_sound;m->b.sound_context=&cue;
 gh_game_mt expected;
 uint32_t draw=0;
 if(guard){
  expected=init->random;
  if(timed)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 }else{
  /* Decline 20CEE8, reach threshold at 20D140 and select 274238.
   * 274310 only consumes a jitter word below rank five. */
  unsigned seed;
  for(seed=1;seed<4096;seed++){
   uint32_t first,threshold;
   gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&threshold)&&
    !gh_game_mt_next_0030f348(&expected,&draw));
   if((first&31u)!=3&&(threshold&3u)==0&&!(draw&3u))break;
  }
  CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
  if(rank<5)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 }
 const gh_game_mt before=init->random;
 const gh_actor_motion issued=*m;
 for(unsigned fault=0;fault<9;fault++){
  gh_enemy202_hit_call bad={0};
  if(!fault)m->original_call.release_previous=0;
  if(fault==1)entry->resource.source.generation++;
  if(fault==2)p[0x17c3]^=1;
  if(fault==3)player->bytes[0x5e8]^=1;
  if(fault==4)p[0x16e8]=1;
  if(fault==5)m->sequence_time+=1;
  if(fault==6)m->b.borrowed_resource_handle=1;
  if(fault==7)packet[0x44]++;
  if(fault==8)p[0x640]^=1;
  CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&!bad.phase&&!cue.calls&&
   word(p+0x2f4)==action&&(word(p+0x548)>>16)==523&&!word(p+0x17a4)&&
   !memcmp(&init->random,&before,sizeof(before)));
  *m=issued;entry->resource=r;
  if(fault==2)p[0x17c3]^=1;
  if(fault==3)player->bytes[0x5e8]^=1;
  if(fault==4)p[0x16e8]=0;
  if(fault==7)packet[0x44]--;
  if(fault==8)p[0x640]^=1;
 }
 gh_enemy202_hit_call hit={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
 if(!guard||timed){
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&cue.calls==1&&word(p+0x2f4)==0x01006900u&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  if(guard)CHECK(word(p+0x173c)==(gh_frame_unit_bits_0030f518_word(draw)<=0x3f000000u?0:0x41000000u));
  gh_enemy202_hit_call bad=hit;bad.pressure_sound.program++;
  CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&pc==0x2cba48&&cue.calls==1&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&cue.calls==2&&p[0x17bf]==draw%3u);
 }else CHECK(!cue.calls&&hit.reacted&&word(p+0x2f4)==0x6f00&&word(p+0x600)==0x40c00000);
 CHECK(!status&&!pc&&hit.phase==5&&(word(p+0x548)>>16)==523&&word(p+0x17ac)==523&&
  word(p+0x17a4)==power&&word(p+0x17a8)==power&&word(p+0x17b4)==power&&
  !word(p+0x16e8)&&word(p+0x16ec)==(guard?92u:105u)&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&word(p+0x17a4)==power&&
  !memcmp(&init->random,&expected,sizeof(expected)));
 return 0;
}
