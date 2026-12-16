/* R101 entry on the uninterrupted New Game route. Use the actual EM02
 * row, sampled SEQ, manager and contact published by the player spheres. */
static int check_r101_entry_take(gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_enemy_weapon_init *held,int punch)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 const gh_actor_motion original=*m;const gh_game_mt random=init->random;
 uint8_t *e=enemy->entry.object.view.bytes,*hit=enemy->hitareas.units[0].bytes;
 const uint8_t *r=m->b.resource;
 uint8_t before[0x1944],heat[sizeof(init->heat)];
 memcpy(before,e,sizeof(before));memcpy(heat,init->heat,sizeof(heat));
 const unsigned power=word(hit+0x4c);
 const struct {unsigned row,state,behavior,frame,blend,flags;} samples[]={
  {0x44c,0x500,0x04000402,0,10,0},
  {0x3e4,0x16b00,0x04008400,51,10,0},
  {0x784,0x10101,0x04000002,2,2,0},
  {0x474,0x14700,0x04200002,3,3,0},
  {0x4a4,0x14700,0x04200002,5,3,0x800}
 };
 for(unsigned i=punch?3:0;i<(punch?5:3);i++){
  *m=original;memcpy(e,before,sizeof(before));
  uint32_t pc=0,draw=0;const unsigned offset=samples[i].row;
  memcpy(e+0x2f4,&samples[i].state,4);memcpy(e+0x16d0,&samples[i].behavior,4);
  if(punch)memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  if(offset==0x784){
   memcpy(e+0x54a,&(uint16_t){62},2);memcpy(e+0x17ac,&(uint32_t){74},4);
   memcpy(e+0x17b4,&(uint32_t){12},4);
  }
  const unsigned hp=death_half(e+0x54a);
  gh_actor_motion_call bind={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+offset),word(r+offset+4),
        0,samples[i].blend,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  float sample=(float)samples[i].frame;
  memcpy(e+0x430,&sample,4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    death_half(e+0x3ac)==samples[i].flags);
  sample+=1;memcpy(e+0x430,&sample,4);
  const gh_actor_motion bound=*m;uint8_t current[0x1944];memcpy(current,e,sizeof(current));
  for(unsigned test=0;test<6;test++){
   if(punch&&test==2)continue;
   *m=bound;memcpy(e,current,sizeof(current));memcpy(init->heat,heat,sizeof(heat));
   const int invalid=test>=3;
   const uint32_t increase=power>=10?20:5,points=200-increase;
   memcpy(e+0x16e8,&points,4);memcpy(e+0x16ec,&(uint32_t){test==1},4);
   if(test==3)m->original_call.candidate_offset+=4;
   if(test==4)held->attach_stage=4;
   if(test==5)e[0x3ac]^=1;
   gh_game_mt expected;
   const int counter=!punch&&test==2;
   for(unsigned seed=0;;seed++){
    CHECK(seed<100);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(!punch){
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     if(((draw&3u)==0)!=counter)continue;
    }
    if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    break;
   }
   const gh_game_mt input=init->random;
   gh_enemy202_hit_call call={0};
   const int rc=gh_enemy202_hit_0020a178(&call,enemy,&player->view,3,&pc);
   held->attach_stage=5;
   if(invalid){
    CHECK(rc&&pc==0x20a178&&!call.phase&&death_half(e+0x54a)==hp&&
       word(e+0x16e8)==points&&!memcmp(&input,&init->random,sizeof(input)));continue;
   }
   if(rc||call.phase!=5||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"R101 entry row%X power%u test%u pc%X phase%u MT%u/%u\n",
       offset,power,test,pc,call.phase,init->random.index,expected.index);
   CHECK(!rc&&!pc&&call.phase==5&&call.reacted==!counter&&
     death_half(e+0x54a)==(counter?hp:hp-power)&&word(e+0x17ac)==hp&&word(e+0x17b4)==power&&
     word(e+0x16e8)==(test==1?points:200)&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,3,&pc)&&
     word(e+0x16e8)==(test==1?points:200)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 *m=original;memcpy(e,before,sizeof(before));init->random=random;memcpy(init->heat,heat,sizeof(heat));
 printf("PASS R101 attached rank-three contact power%u sampled pressure and counter order\n",power);
 return 0;
}
