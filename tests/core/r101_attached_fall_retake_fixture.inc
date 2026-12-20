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
 /* A second Give12 on the bound fall can select 0901 and restore 50 HP.
  * The attached OM361 blocks the mirror draw in 2740D8. */
 {
  CHECK(death_half(e+0x640)==13&&word(e+0x564)==0x203&&
    gh_enemy_timers_held_weapon(&enemy->timers)==held&&held->attach_stage==5);
  gh_game_mt selected=input,after;unsigned tries=0;
  for(;tries<624;tries++){
   after=selected;CHECK(!gh_game_mt_next_0030f348(&after,&draw));
   if(draw%6u==0)break;
   selected=after;
  }
  CHECK(tries<624);
  *m=fall;memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=selected;
  memset(e+0x54c,0,4);memcpy(e+0x17ca,&(uint16_t){7},2);
  gh_enemy202_hit_call recover={0};
  CHECK(!gh_enemy202_hit_0020a178(&recover,enemy,player,1,&pc)&&!pc&&recover.phase==5&&
    !recover.reacted&&word(e+0x2f4)==0x901&&death_half(e+0x54a)==50&&
    word(e+0x17ac)==50&&word(e+0x17b4)==12&&!memcmp(&after,&init->random,sizeof(after)));
  CHECK(!gh_enemy202_hit_0020a178(&recover,enemy,player,1,&pc)&&
    death_half(e+0x54a)==50&&!memcmp(&after,&init->random,sizeof(after)));
  uint8_t refunded[0x1944],gained[sizeof(init->heat)];memcpy(refunded,e,sizeof(refunded));
  memcpy(gained,init->heat,sizeof(gained));
  const gh_actor_motion issued=*m;const gh_object_view resource=entry->resource;
  gh_actor_model *model=m->b.model;const gh_actor_model model_before=*model;
  uint8_t *parts=malloc((size_t)model->part_count*0x220);CHECK(parts);
  for(unsigned j=0;j<model->part_count;j++)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
  for(int fault=8;fault>=0;fault--){
   memcpy(e,refunded,sizeof(refunded));*m=issued;entry->resource=resource;
   memcpy(init->heat,gained,sizeof(gained));init->random=after;
   for(unsigned j=0;j<model->part_count;j++)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
   /* A real missing release/cue dependency parks the original invocation;
    * it does not pretend that the air motion or audible cue completed. */
   m->b.effect=NULL;m->b.sound=NULL;
   if(fault==1)held->attach_stage=4;
   if(fault==2)m->original_call.release_previous=0;
   if(fault==3)++m->original_call.candidate_offset;
   if(fault==4)++m->sequence_time;
   if(fault==5)e[0x17ac]--;
   if(fault==6)e[0x17b4]--;
   if(fault==7)e[0x17c3]^=1;
   if(fault==8)++entry->resource.source.generation;
   gh_enemy202_move air={.stage=8};
   const int status=gh_enemy202_move_00208be0(&air,enemy,player,entry->b.boot_elf,entry->b.boot_elf_bytes);
   held->attach_stage=5;
   if(fault){
    CHECK(status&&air.frontier==0x24c0f0&&!air.state1_phase&&
      death_half(e+0x54a)==50&&!memcmp(&after,&init->random,sizeof(after)));
    continue;
   }
   CHECK(status&&air.pending_ai_pc==0x2557f8&&
     (air.frontier==0x306200||air.frontier==0x2cba48)&&
     air.substate67_motion.active&&air.substate67_motion.release_previous&&
     air.substate67_motion.motion_offset==word(resource.bytes+0x5d0)&&
     air.substate67_motion.candidate_offset==word(resource.bytes+0x5d4)&&
     air.substate67_motion.blend_frames==3&&air.substate67_motion.flags==2u*refunded[0x17c3]&&
     e[0x17c3]==refunded[0x17c3]&&death_half(e+0x54a)==50&&word(e+0x17ac)==50&&
     word(e+0x17b4)==12&&!memcmp(gained,init->heat,sizeof(gained))&&
     !memcmp(&after,&init->random,sizeof(after)));
   const uint32_t frontier=air.frontier;
   for(unsigned retry=0;retry<2;retry++)CHECK(
     gh_enemy202_move_00208be0(&air,enemy,player,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
     air.frontier==frontier&&e[0x17c3]==refunded[0x17c3]&&
     death_half(e+0x54a)==50&&word(e+0x17ac)==50&&word(e+0x17b4)==12&&
     !memcmp(gained,init->heat,sizeof(gained))&&!memcmp(&after,&init->random,sizeof(after)));
  }
  for(unsigned j=0;j<model->part_count;j++)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
  free(parts);*model=model_before;entry->resource=resource;*m=fall;memcpy(e,saved,sizeof(saved));
  memcpy(init->heat,heat,sizeof(heat));init->random=input;
 }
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
