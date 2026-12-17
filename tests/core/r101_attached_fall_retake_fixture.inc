/* Feed a second real Give12 into the bound fall. Selector 1 rolls
 * modulo six, in contrast to selector 2's low two bits on the same clip. */
static int check_md1_retake(gh_enemy_actor *enemy,gh_title_player_view *player,gh_enemy_weapon_init *held)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;gh_actor_motion *m=&enemy->motion.motion,fall=*m;
 gh_game_mt input;
 uint8_t *e=entry->object.view.bytes,saved[0x1944],heat[sizeof(init->heat)];
 memcpy(saved,e,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 uint32_t draw,pc;
 gh_game_mt_seed_0030f2b0(&input,0xd8a9523du);
 for(unsigned i=0;i<10*624+358;i++)CHECK(!gh_game_mt_next_0030f348(&input,&draw));
 CHECK(input.index==358&&input.words[0]==909564390&&m->sequence_time==2);
 /* A second Give12 can be lethal during SEQ4. 20DA68 sees saved HP
  * even after clamping, so the selector must still consume its draw. */
 for(unsigned rank=3;rank<=5;rank++)for(unsigned hp=2;hp<=12;hp+=10){
  *m=fall;memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=input;
  e[0x16d1]|=2;memset(e+0x54c,0,4);memcpy(e+0x17ca,&(uint16_t){7},2);
  memcpy(e+0x54a,&hp,2);memcpy(e+0x17ac,&(uint32_t){hp+12},4);memcpy(e+0x17b4,&(uint32_t){12},4);
  gh_game_mt expected=input;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw%6==2);
  gh_enemy202_hit_call hit={0};
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.reacted&&hit.phase==5&&
     word(e+0x2f4)==0x10701&&!death_half(e+0x54a)&&word(e+0x17ac)==hp&&word(e+0x17b4)==12&&
     death_half(e+0x17ca)==10&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
  hit.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10);
 }
 /* Run the valid contact last and keep its real HP, heat and MT. */
 for(int rank=5;rank>=1;rank-=2)for(int fault=8;fault>=0;fault--){
  *m=fall;memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=input;
  memset(e+0x54c,0,4);memcpy(e+0x17ca,&(uint16_t){7},2);
  if(rank==3)e[0x16d1]|=2;
  if(fault==1)held->attach_stage=4;
  if(fault==2)e[0x17c3]^=1;
  if(fault==3)e[0x17b8]=2;
  if(fault==4)e[0x17ac]--;
  if(fault==5)m->original_call.release_previous=0;
  if(fault==6)m->sequence_time++;
  if(fault==7)e[0x3ac]^=8;
  if(fault==8)e[0x16d1]^=0x10;
  gh_enemy202_hit_call hit={0};pc=0;
  int status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
  held->attach_stage=5;
  if(fault){
   if(!status||hit.phase)fprintf(stderr,"MD1 retake bad%u phase%u pc%X\n",fault,hit.phase,pc);
   CHECK(status&&!hit.phase&&death_half(e+0x54a)==50&&!memcmp(&init->random,&input,sizeof(input)));
   continue;
  }
  gh_game_mt expected=input;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==2051535764u&&draw%6==2);
  if(status||word(e+0x2f4)!=0x10701||init->random.index!=expected.index)
    fprintf(stderr,"MD1 retake phase%u pc%X state%X hp%u index%u flag%X mode%X selector%u\n",
      hit.phase,pc,word(e+0x2f4),death_half(e+0x54a),init->random.index,word(e+0x3ac),word(e+0x16d0),e[0x17b8]);
  CHECK(!status&&hit.phase==5&&hit.reacted&&word(e+0x2f4)==0x10701&&death_half(e+0x54a)==38&&
     word(e+0x17ac)==50&&word(e+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
  hit.phase=9;
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  status=gh_enemy202_impact_00271810(&hit,enemy,player,&pc);
  if(status)fprintf(stderr,"MD1 retake impact pc%X phase%u\n",pc,hit.phase);
  CHECK(!status&&hit.phase==10&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 printf("PASS attached MD1 fall %X, selector 1, HP50->38, retained motion and eight negatives\n",fall.flags?0x5e8:0x5e0);
 return 0;
}
