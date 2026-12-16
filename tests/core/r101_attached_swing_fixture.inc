#include "r101_attached_recoil_fixture.inc"

/* Published skill37/29 Take during 233738. Test the last sample of
 * each windup interval, including +430 already inside the next one. */
static int check_r101_attached_swings(gh_disc *disc,const gh_bundle *room_bundle,const gh_effect_create_bindings *effects,
 gh_enemy_actor *enemy,gh_game_title_player *player,gh_enemy_weapon_init *held,gh_enemy_actor *receiver)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 const uint8_t *r=enemy->entry.resource.bytes;uint8_t *e=enemy->entry.object.view.bytes;
 const int combo=word(player->view.bytes+0x5e8)==37;
 const unsigned hp=combo?74:68;
 CHECK(word(r+0x474)==0x228400&&word(r+0x478)==0x22b140&&
       word(r+0x4a4)==0x230140&&word(r+0x4a8)==0x232040);
 const gh_actor_motion prior=*m;uint8_t saved[0x1944],heat[sizeof(init->heat)];
 memcpy(saved,e,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 memset(heat+4,0,4);
 static const struct {unsigned row,frame,flags;} cases[]={
  {0x474,7,0},{0x4a4,17,0x900},{0x474,3,0},{0x474,14,0},{0x474,15,0x800},
  {0x474,29,0x800},{0x474,7,0},{0x474,33,0x900},{0x4a4,2,0},
  {0x4a4,3,0x800},{0x4a4,12,0x800},{0x4a4,13,0x900},{0x474,30,0x900}
 };
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  const unsigned row=cases[i].row,flags=cases[i].flags;
  const int amplified=!!(flags&0x100);
  /* One later cursor also takes D398's 7000 counter. */
  const int counter=i==6;
  if(!combo&&counter)continue;
  const unsigned rank=combo?2:amplified?3:1;
  const unsigned damage=(combo?10:12)*(amplified?2:1);
  *m=prior;memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));
  memcpy(e+0x548,&(uint32_t){(hp<<16)|74u},4);memcpy(e+0x2f4,&(uint32_t){0x14700},4);
  memcpy(e+0x16d0,&(uint32_t){(combo||amplified)?0x04200202:0x04200002},4);
  memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  if(!combo){memcpy(e+0x17ac,&(uint32_t){71},4);memcpy(e+0x17b4,&(uint32_t){3},4);}
  /* Use the real producer through its bind. Stop before the unprovided EST. */
  uint32_t pc=0,draw=0;gh_game_mt_seed_0030f2b0(&init->random,0xd8a9523du);
  for(unsigned j=0;j<3*624+(row==0x474?497u:498u);j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&draw));
  e[0x2f6]=0;gh_enemy202_move move={.stage=10,.pending_ai_pc=0x233738};
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,enemy->entry.b.boot_elf,enemy->entry.b.boot_elf_bytes)&&
        move.frontier==0x2a8608&&move.substate67_motion.complete&&move.substate67_motion.release_previous&&
        move.reaction_resource_offset==row&&m->motion.offset==word(r+row)&&m->sequence_offset==word(r+row+4)&&
        m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3);
  e[0x2f6]=1;memset(e+0x5fc,0,4);
  float frame=(float)cases[i].frame;memcpy(e+0x430,&frame,4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        death_half(e+0x3ac)==flags&&m->sequence_time==frame);
  frame++;memcpy(e+0x430,&frame,4);
  gh_game_mt observed;gh_game_mt_seed_0030f2b0(&observed,0xd8a9523du);
  const unsigned draws=combo?3*624+(amplified?529:counter?498:497):11*624+464;
  for(unsigned j=0;j<draws;j++)CHECK(!gh_game_mt_next_0030f348(&observed,&draw));
  const gh_actor_motion sampled=*m;uint8_t current[0x1944];memcpy(current,e,sizeof(current));
  for(unsigned bad=(!combo&&amplified)?13:12;;bad--){
   *m=sampled;memcpy(e,current,sizeof(current));held->attach_stage=5;
   switch(bad){
    case 1:held->attach_stage=4;break;
    case 2:m->original_call.release_previous=0;break;
    case 3:m->blend_frames=m->original_call.blend_frames=2;break;
    case 4:m->sequence_time++;break;
    case 5:m->sequence_offset=m->original_call.candidate_offset=word(r+row+8);break;
    case 6:e[0x3ad]^=1;break;
    case 7:e[0x2f7]=1;break;
    case 8:e[0x2f6]=0;break;
    case 9:m->b.borrowed_resource_handle=1;break;
    case 10:memcpy(e+0x54a,&damage,2);break;
    case 11:e[0x17c3]=1;break;
    case 13:e[0x17ca]=1;break;
   }
   init->random=observed;gh_game_mt expected=observed;
   gh_enemy202_hit_call call={0};
   const int status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,bad==12?(combo?3:4):rank,&pc);
   if(bad){
    CHECK(status&&pc==0x20a178&&!call.phase&&!call.reacted&&death_half(e+0x54a)==(bad==10?damage:hp)&&
          !memcmp(&observed,&init->random,sizeof(observed))&&!memcmp(heat,init->heat,sizeof(heat)));
    continue;
   }
   if(status)fprintf(stderr,"swing row%X frame%u rank%u pc%X phase%u\n",row,cases[i].frame,rank,pc,call.phase);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==(combo?(amplified?2571250134u:counter?2971906405u:3378366248u):1733876018u));
   if(counter){
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!(draw&3u));
    CHECK(!status&&!pc&&!call.reacted&&call.phase==5&&word(e+0x2f4)==0x7000&&
       death_half(e+0x54a)==hp&&word(e+0x17ac)==hp&&word(e+0x17b4)==10&&
       !gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
       !memcmp(&expected,&init->random,sizeof(expected)));
    break;
   }
   if(!amplified){
    if(combo)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&3u));
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   }
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==(amplified?(combo?0x301u:0x701u):0x101u)&&
     death_half(e+0x54a)==hp-damage&&word(e+0x17ac)==hp&&word(e+0x17b4)==damage&&word(init->heat+4)==(amplified?0x40c00000u:0x40000000u)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
     word(e+0x5b4)==(15u<<(draw&1u))*(amplified?3u:1u));
   call.phase=9;for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
     call.impact.bank==0x58&&call.impact.index==(amplified?0x12:0x10)&&!memcmp(&expected,&init->random,sizeof(expected)));
   /* 271D5C arrives before Move's timers. Exercise both interrupted rows
    * at the final SEQ900 sample, including 4A4 frame 17 (+430 is 18). */
   if(amplified&&cases[i].frame==(row==0x474?33u:17u)){
    CHECK(!arena_critical_voice(enemy,disc,enemy->entry.b.boot_elf,enemy->entry.b.boot_elf_bytes)&&
          !memcmp(&expected,&init->random,sizeof(expected)));
   }
   if(amplified&&!combo){
    CHECK(!gh_enemy_em03_combo_knockdown(enemy,&player->view));
    e[0x17b0]=14;memcpy(e+0x17ca,&(uint16_t){9},2);
    memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
    CHECK(gh_enemy_em03_combo_knockdown(enemy,&player->view)&&
          !gh_enemy_em03_combo_knockdown(enemy,&enemy->entry.object.view));
    --e[0x17b4];CHECK(!gh_enemy_em03_combo_knockdown(enemy,&player->view));
   }
   if(amplified&&combo)CHECK(!check_r101_attached_recoil(disc,room_bundle,effects,enemy,player,held,call,receiver));
   break;
  }
 }
 *m=prior;memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));
 printf("PASS R101 OM361 4700 sweep and swing Give%X, SEQ boundaries, MT and impact\n",combo?0x19:0x12);
 return 0;
}
