#include "attack_interval_fixture.h"
#include "r101_attached_combo_fall_fixture.inc"

/* Keep the issued 21FD50 motion while the real Give12 is processed.
 * The paired R101 contact uses the first row at t=17, after the other
 * receiver has been serviced. Test the entire interval including Give. */
static int check_r101_combo_take(gh_disc *disc,const gh_bundle *room_bundle,
    const gh_effect_create_bindings *effects,gh_enemy_actor *enemy,
    gh_game_title_player *player,gh_enemy_weapon_init *held)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,origin=*m;
 const gh_object_view resource=enemy->entry.resource;
 const uint8_t *r=resource.bytes;uint8_t *p=enemy->entry.object.view.bytes;
 uint8_t old[0x1944],heat[sizeof(init->heat)];
 memcpy(old,p,sizeof(old));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt random=init->random;
 gh_game_mt observed;uint32_t draw;
 gh_game_mt_seed_0030f2b0(&observed,0xd8a9523d);
 for(unsigned j=0;j<10*624+315;j++)CHECK(!gh_game_mt_next_0030f348(&observed,&draw));
 CHECK(observed.words[0]==909564390&&observed.index==315);
 unsigned tested=0;
 for(unsigned side=0;side<2;side++)for(unsigned second=0;second<2;second++){
  const unsigned row=second?0x4e0:0x4cc,state=second?0x71600:0x51600;
  uint16_t flags[128];
  const unsigned frames=test_attack_intervals(r,resource.file_extent,row,row+4,flags,128);
  CHECK(frames>17);
  *m=origin;memcpy(p,old,sizeof(old));m->sequence_valid=0;
  memcpy(p+0x2f4,&state,4);--p[0x2f6];p[0x17c3]=(uint8_t)side;
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  gh_actor_motion_call bind={0};
  gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),word(r+row+4),0,2,2*side,1);
  if(!opened)opened=gh_actor_motion_call_step_002a8578(&bind);
  if(opened)fprintf(stderr,"COMBO bind row%X side%u pc%X status%u\n",row,side,bind.frontier,opened);
  CHECK(!opened&&bind.complete);
  ++p[0x2f6];
  const gh_actor_motion issued=*m;uint8_t actor[sizeof(old)];memcpy(actor,p,sizeof(actor));
  for(unsigned t=0;t<frames;t++)for(unsigned pending=0;pending<=(!second&&flags[t]==0x900);pending++){
   const unsigned rank=pending?3:1;
   *m=issued;memcpy(p,actor,sizeof(actor));init->random=observed;memcpy(init->heat,heat,sizeof(heat));
   m->sequence_time=(float)t;memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){t+1.0f},4);
   memcpy(p+0x3ac,&flags[t],2);
   if(pending){
    memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
    memset(p+0x5fc,0,4);memset(p+0x16e8,0,8);
   }
   const int amplified=(flags[t]&0x100)!=0;
   const unsigned damage=amplified?24:12;
   const gh_actor_motion sampled=*m;uint8_t sample[sizeof(old)];memcpy(sample,p,sizeof(sample));
   for(unsigned bad=pending&&t==1?11u:t==17?8u:0u;;--bad){
    if(bad==1)held->attach_stage=4;
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)m->original_call.candidate_offset+=4;
    if(bad==4)p[0x17c3]^=1;
    if(bad==5)p[0x2f6]^=2;
    if(bad==6)p[0x3ac]^=1;
    if(bad==7)m->sequence_time++;
    if(bad==8)++enemy->entry.resource.source.generation;
    if(bad==9)p[0x5fc]=1;
    if(bad==10)p[0x17ca]=1;
    if(bad==11)p[0x16d4]^=2;
    gh_enemy202_hit_call call={0};uint32_t pc=0;
    int status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
    if(bad){
     if(!status||call.phase)fprintf(stderr,"COMBO neg %u row%X pc%X phase%u\n",bad,row,pc,call.phase);
     CHECK(status&&!call.phase&&death_half(p+0x54a)==74&&!memcmp(&init->random,&observed,sizeof(observed)));
     held->attach_stage=5;*m=sampled;memcpy(p,sample,sizeof(sample));enemy->entry.resource=resource;
     continue;
    }
    gh_game_mt expected=observed;
    /* 20CB18 consumes the selector-1 roll even when SEQ100 later
     * suppresses the 20D140 threshold draw. */
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==397981550u);
    if(!amplified)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(status||!call.reacted||word(p+0x2f4)!=(amplified?0x701u:0x101u)||init->random.index!=expected.index)
     fprintf(stderr,"COMBO hit row%X side%u t%u flags%X pc%X phase%u hp%u state%X mt%u\n",row,side,t,flags[t],pc,call.phase,
       death_half(p+0x54a),word(p+0x2f4),init->random.index);
    CHECK(!status&&call.phase==5&&call.reacted&&word(p+0x2f4)==(amplified?0x701u:0x101u)&&
       death_half(p+0x54a)==74-damage&&word(p+0x17ac)==74&&word(p+0x17b4)==damage&&
       !memcmp(&init->random,&expected,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!memcmp(&init->random,&expected,sizeof(expected)));
    if(pending)CHECK(word(p+0x16e8)==20&&death_half(p+0x17ca)==10);
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
    call.phase=9;
    for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    status=gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc);
    if(status)fprintf(stderr,"COMBO impact row%X t%u pc%X phase%u\n",row,t,pc,call.phase);
    CHECK(!status&&call.phase==10&&call.impact.bank==0x58&&call.impact.index==(amplified?0x12:0x10)&&
       !memcmp(&init->random,&expected,sizeof(expected)));
    if(!second&&!side&&((!pending&&t==17)||(pending&&t==1)))CHECK(!arena_critical_voice(enemy,disc,enemy->entry.b.boot_elf,enemy->entry.b.boot_elf_bytes));
    CHECK(!gh_enemy_em03_combo_knockdown(enemy,&player->view));
    p[0x17b0]=14;memcpy(p+0x17ca,&(uint16_t){9},2);
    if(pending){
     CHECK(!gh_enemy_em03_combo_knockdown(enemy,&player->view));
     memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
    }
    CHECK(gh_enemy_em03_combo_knockdown(enemy,&player->view)==amplified&&
       !gh_enemy_em03_combo_knockdown(enemy,&enemy->entry.object.view));
    if(!second&&!pending&&t==17){
     md1_combo_fall_snapshot post={.motion=*m,.mt=expected,.call=call};
     memcpy(post.actor,p,sizeof(post.actor));
     CHECK(!check_r101_combo_fall(disc,room_bundle,effects,enemy,player,held,&post,0));
    }
    tested++;break;
   }
  }
 }
 *m=origin;memcpy(p,old,sizeof(old));init->random=random;memcpy(init->heat,heat,sizeof(heat));
 printf("PASS %u attached MD1 4CC/4E0 Triangle samples, both mirrors, critical voice and impact\n",tested);
 return 0;
}
