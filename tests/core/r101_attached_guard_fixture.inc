/* 23AFD8 opens the MD1 guard on 7C4. The next Triangle can land
 * before 173C expires, with the same attached OM361 and either variant. */
static int check_r101_attached_guard(gh_enemy_actor *enemy,gh_game_title_player *player,gh_enemy_weapon_init *held)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 const uint8_t *r=enemy->entry.resource.bytes;uint8_t *e=enemy->entry.object.view.bytes;
 const gh_actor_motion original=*m;const gh_game_mt saved_random=init->random;
 uint8_t saved[0x1944],actor_pos[12],player_pos[12];memcpy(saved,e,sizeof(saved));
 memcpy(actor_pos,enemy->entry.object.view.alias_f0,12);memcpy(player_pos,player->view.alias_f0,12);
 memcpy(enemy->entry.object.view.alias_f0,(uint32_t[]){3241844568,3204448256,3234202126},12);
 memcpy(player->view.alias_f0,(uint32_t[]){3242986326,3204448256,3234037942},12);
 memcpy(e+0x104,&(uint32_t){3216618120},4);memcpy(e+0x760,&(uint32_t){1027976096},4);
 memcpy(e+0x16d0,&(uint32_t){0x04202402},4);memcpy(e+0x54a,&(uint16_t){50},2);
 memcpy(e+0x17ac,&(uint32_t){62},4);memcpy(e+0x17b4,&(uint32_t){12},4);
 gh_actor_motion_call bind={0};uint32_t pc=0,draw=0;
 CHECK(word(r+0x7c4)==0x2d2000&&word(r+0x7c8)==0x2d3280&&
    !gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x7c4),word(r+0x7c8),0,3,0,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&m->motion.frames==31);
 memcpy(e+0x430,&(float){29},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    m->sequence_time==29&&!death_half(e+0x3ac));
 memcpy(e+0x430,&(float){30},4);
 CHECK(!check_guard_native_proof(enemy,0x7c4,0,0,0));
 const gh_actor_motion bound=*m;uint8_t current[0x1944];memcpy(current,e,sizeof(current));
 gh_game_mt observed;gh_game_mt_seed_0030f2b0(&observed,0xd8a9523du);
 for(unsigned i=0;i<8*624+455;i++)CHECK(!gh_game_mt_next_0030f348(&observed,&draw));
 CHECK(observed.index==455&&observed.words[0]==688584119);
 for(unsigned variant=0;variant<2;variant++)for(unsigned i=0;i<15;i++){
  *m=bound;memcpy(e,current,sizeof(current));held->attach_stage=5;
  memcpy(e+0x2f4,&(uint32_t){0x16900u|(variant<<24)},4);
  const uint32_t timer=i==1?0:i==2?0xbf800000:1096109564;memcpy(e+0x173c,&timer,4);
  switch(i){
   case 3:held->attach_stage=4;break;
   case 4:m->original_call.release_previous=0;break;
   case 5:m->original_call.blend_frames=m->blend_frames=2;break;
   case 6:m->sequence_time++;break;
   case 7:m->original_call.candidate_offset=m->sequence_offset=word(r+0x3e8);break;
   case 8:e[0x2f7]=2;break;
   case 9:e[0x3ac]=1;break;
   case 10:m->b.borrowed_resource_handle=1;break;
   case 11:memcpy(e+0x173c,&(uint32_t){0x7fc00000},4);break;
   case 12:e[0x2f6]=0;break;
   case 13:e[0x17bd]=2;break;
  }
  init->random=observed;gh_game_mt expected=observed;
  opening_counter_sound cue={.model=m->b.model,.actor=&enemy->entry.object.view};
  m->b.sound=opening_counter_cue;m->b.sound_context=&cue;
  gh_enemy202_hit_call call={0};
  const int status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,i==14?2:1,&pc);
  if(i>=3){
   if(!status||call.phase||pc!=0x20a178)fprintf(stderr,"row7C4 negative%u v%u pc%X phase%u\n",i,variant,pc,call.phase);
   CHECK(status&&pc==0x20a178&&!call.phase&&!cue.attempts&&death_half(e+0x54a)==50&&
     !memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  if(pc!=(i?0u:0x2cba48u))fprintf(stderr,"row7C4 timer%X v%u pc%X phase%u\n",timer,variant,pc,call.phase);
  CHECK(death_half(e+0x54a)==50&&word(e+0x17ac)==50&&word(e+0x17b4)==12&&word(e+0x173c)==timer);
  if(i){
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x6f00&&
     !cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
     word(e+0x5b4)==(15u<<(draw&1u)));
   call.phase=9;for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
      call.impact.bank==0x58&&call.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
   continue;
  }
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==1783120352u);
  CHECK(status&&pc==0x2cba48&&cue.attempts==1&&word(e+0x2f4)==0x01006900&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.release_previous=0;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&pc==0x274238&&cue.attempts==1&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.release_previous=1;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==2612788820u);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&call.phase==5&&
    !call.reacted&&cue.attempts==2&&death_half(e+0x54a)==50&&word(e+0x173c)==timer&&
    word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&e[0x17bf]==draw%3u&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&cue.attempts==2&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  call=(gh_enemy202_hit_call){0};
  /* A cooling hit is ignored. After cooldown, a phase-zero result
   * cannot be passed off as a new phase-one guard. */
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&!call.phase);
  memset(e+0x54c,0,4);
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&pc==0x20a178&&
    !call.phase&&cue.attempts==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 *m=original;memcpy(e,saved,sizeof(saved));init->random=saved_random;
 memcpy(enemy->entry.object.view.alias_f0,actor_pos,12);memcpy(player->view.alias_f0,player_pos,12);
 puts("PASS R101 OM361 7C4 guard 29->30 both variants Give12 50->38->50, retained 173C, paused cue 7C and 1+1 MT, expired 6F without MT");
 return 0;
}
