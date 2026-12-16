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
