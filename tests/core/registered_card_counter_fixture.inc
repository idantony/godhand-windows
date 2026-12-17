/* Keep the Give12 ledger published by check_registered_card_triangle.
 * The interrupted C1 and 20D398 roll, not an injected 7000, drive Move. */
#include "registered_card_stun_fixture.inc"
static void check_card_counter(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const uint8_t *elf,size_t elfBytes)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 const gh_object_view r=enemy->entry.resource;
 uint8_t *a=enemy->entry.object.view.bytes,*score=enemy->entry.b.save.bytes+0x1c;
 const uint32_t saved_score=word(score),player_flags=word(player->bytes+0x15f4);
 uint8_t actor[0x1980],heat[sizeof(init->heat)];
 memcpy(actor,a,sizeof(actor));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt saved_mt=init->random;
 gh_game_mt contact;uint32_t draw,pc=0;
 /* The recorded stop is block 84 index 239, one draw after Take. */
 gh_game_mt_seed_0030f2b0(&contact,0xd8a9523du);
 for(unsigned j=0;j<84*624+238;j++)C(!gh_game_mt_next_0030f348(&contact,&draw));
 C(contact.words[0]==1272738663u&&contact.index==238);
 static const struct {unsigned state,row,sample;} cases[]={
  {0x11500,0x144,7},{0x11500,0x12c,14},{0x11500,0x150,16},{0x11500,0x18c,28},
  {0x11500,0x19c,16},{0x11500,0x1ac,24},{0x11500,0x21c,40},{0x11500,0x6b8,62},
  {0x11600,0x138,61},{0x14200,0x1b8,33},{0x10101,0x2e0,41},{0x10101,0x2e8,32},
  {0x10500,0xb0,11},{0x10600,0xc0,12},{0x10700,0xb8,14},{0x10900,0xcc,10},{0x1010900,0xd4,9},
  {0x16c00,0x3c4,0},{0x16c00,0x3cc,1},{0x16c00,0x3d4,2},{0x16c00,0x3dc,3},
  {0x16c00,0x3e4,35},{0x16c00,0x3ec,5}};
 memcpy(score,&(uint16_t){1000},2);memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
 put(player->bytes+0x15f4,0x520);
 /* A 23E790 even draw chooses 3B4 for the two upper heat categories.
  * Exercise the actual selector-two refund and a paused release. */
 for(unsigned level=0;level<3;level++)for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  const unsigned row=cases[i].row;
  if(level&&row!=0x138&&row!=0x2e0&&row!=0xc0)continue;
  const unsigned rank=level==2?5:level?3:2;
  const unsigned counter_row=level?0x3b4:0x3ac;
  const unsigned seq=row+(row==0x6b8||(row==0x138&&level==2)?8:4);
  const unsigned sample=level&&row==0x138?2:cases[i].sample;
  memcpy(score,&(uint16_t){level==2?4000:level?3000:1000},2);
  const int recovery=cases[i].state==0x16c00;
  const int stride=row<0x100||recovery,recoil=cases[i].state==0x10101;
  uint16_t flags[256];
  C(test_attack_intervals(r.bytes,r.file_extent,row,seq,flags,256)>sample&&!(flags[sample]&0x12c));
  for(unsigned mirror=0;mirror<=(recovery||cases[i].state==0x11500||cases[i].state==0x11600);mirror++){
   *m=old;m->sequence_valid=0;memcpy(a,actor,sizeof(actor));
   turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
   put(a+0x2f4,cases[i].state);put(a+0x570,0xffff);a[0x17c3]=(uint8_t)mirror;
   put(a+0x5a8,0x3f800000);put(a+0x6ec,0);
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
     word(r.bytes+seq),0,recoil?2:row==0x1b8?5:10,2*mirror,1)&&
     !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(a+0x560,0x3e3);put(a+0x548,0x00a10142);put(a+0x54c,0);
   put(a+0x16d0,stride?0x04200402:0x04200002);put(a+0x16d4,0x08000000);
   if(level&&(stride||recoil)){put(a+0x16d0,stride?0x04000402:0x04000002);put(a+0x16d4,0);}
   if(i==1){put(a+0x16d0,0x04200802);put(a+0x16ec,100);}else put(a+0x16ec,0);
   put(a+0x17ac,recoil?173:161);put(a+0x17b4,recoil?12:0);put(a+0x760,996429952u);
   put(a+0x16e8,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
   put(a+0x17a4,0);put(a+0x17a8,0);a[0x17bf]=0;a[0x17c1]=0;memset(a+0x17ca,0,2);
   put(a+0x5b4,0);put(a+0x444,0x3f800000);put(a+0x3a8,0x3f800000);put(a+0x104,0);
   put(a+0x3ac,flags[sample]);m->sequence_time=(float)sample;
   memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){sample+1.0f},4);
   if(row==0x3e4)check_card_stun(disc,enemy,player,opacity,elf,elfBytes);
   init->random=contact;gh_game_mt expected=contact;
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
   C(!gh_enemy202_move_bind_opacity(&move,opacity));
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&move.damage,enemy,player,rank,&pc);
   if(status||word(a+0x2f4)!=0x7000)fprintf(stderr,"COUNTER hit rank%u row%X pc%X state%X\n",rank,row,pc,word(a+0x2f4));
   C(!status&&move.damage.phase==5&&!move.damage.reacted&&word(a+0x2f4)==0x7000&&
     word(a+0x17ac)==161&&(word(a+0x548)>>16)==161&&word(a+0x17b4)==12&&
     !gh_game_mt_next_0030f348(&expected,&draw)&&draw==1177193840u&&
     !memcmp(&expected,&init->random,sizeof(expected))&&gh_enemy_em27_counter_sample(enemy,a));
   release.pause=1;memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
   if(!i){
    uint8_t baseline[sizeof(actor)];memcpy(baseline,a,sizeof(actor));const gh_actor_motion prior=*m;
    for(unsigned bad=0;bad<12;bad++){
     gh_enemy202_move attempt=move;
     if(!bad)attempt.damage.reacted=1;
     if(bad==1)put(a+0x17ac,162);
     if(bad==2)m->original_call.release_previous=0;
     if(bad==3)m->original_call.candidate_offset++;
     if(bad==4)a[0x17c3]^=1;
     if(bad==5)a[0x3ac]^=1;
     if(bad==6)a[0x17b8]=1;
     if(bad==7)enemy->entry.resource.source.generation++;
     if(bad==8)put(a+0x17b4,24);
     if(bad==9)m->sequence_time++;
     if(bad==10)init->heat[0x10]=1;
     if(bad==11)put(a+0x6ec,1);
     C(gh_enemy202_move_00208be0(&attempt,enemy,player,elf,elfBytes)&&attempt.frontier==0x23e6b0&&
       !release.sentinel_calls&&!memcmp(&expected,&init->random,sizeof(expected)));
     *m=prior;memcpy(a,baseline,sizeof(actor));enemy->entry.resource=r;init->heat[0x10]=0;
    }
   }
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(move.frontier!=0x306200)fprintf(stderr,"COUNTER open row%X pc%X stage%u\n",row,move.frontier,move.substate67_stage);
   C(status&&move.frontier==0x306200&&move.reaction_resource_offset==counter_row&&release.sentinel_calls==1&&
     word(a+0x54c)==(level?0x41200000u:0x40a00000u)&&!gh_game_mt_next_0030f348(&expected,&draw)&&draw==3291328898u&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.flags^=2;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x23eca4&&
     release.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.flags^=2;release.pause=0;
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(status)fprintf(stderr,"COUNTER retry row%X pc%X stage%u\n",row,move.frontier,move.substate67_stage);
   C(!status&&move.original_returned&&release.sentinel_calls==2&&word(a+0x2f4)==0x17000&&
     m->original_call.complete&&m->motion.offset==word(r.bytes+counter_row)&&m->sequence_offset==word(r.bytes+counter_row+4)&&
     m->original_call.flags==2*mirror&&m->sequence_time==2&&word(a+0x430)==(level?0x40400000u:0x40800000u)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   /* 3B4 advances by one sample. Its first SEQ10 interval starts at 30. */
   put(a+0x430,level?0x41f00000:0x41200000);move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
   C(!gh_enemy202_move_bind_opacity(&move,opacity));
   C(!gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.original_returned&&
      (word(a+0x3ac)&0x10)&&word(a+0x2f4)==0x1600&&
      (rank==5||!gh_game_mt_next_0030f348(&expected,&draw))&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 *m=old;memcpy(a,actor,sizeof(actor));init->random=saved_mt;memcpy(init->heat,heat,sizeof(heat));
 put(score,saved_score);put(player->bytes+0x15f4,player_flags);
 puts("PASS EM27 23 interrupted rows, both attack and 6C mirrors, selector2 HP161, rank 2/3/5 retry, 3AC and 3B4 exits");
}
