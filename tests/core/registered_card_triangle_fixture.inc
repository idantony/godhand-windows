#include "attack_interval_fixture.h"
static void check_r105_ground_retake(gh_enemy_actor *,gh_title_player_view *,unsigned,unsigned,
 unsigned,unsigned,unsigned,gh_game_mt *);
/* 253DE8 has issued 5E0 or 5E8. A new skill29 contact can land while the
 * same clip is falling. Check both real random positions and boundaries. */
static void check_card_falling_take(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 gh_actor_motion *m=&enemy->motion.motion,fall=*m;
 gh_game_init_state *init=enemy->entry.b.init;
 const gh_game_mt saved_mt=init->random;
 uint8_t *a=enemy->entry.object.view.bytes,saved[0x1944],old_heat[sizeof(init->heat)];
 memcpy(saved,a,sizeof(saved));memcpy(old_heat,init->heat,sizeof(old_heat));
 const unsigned prior_power=word(a+0x17b4);
 const int stunned=prior_power==12;
 C((prior_power==24||(stunned&&word(a+0x17cc)==0x42ea0000&&word(a+0x16d0)==0x04201082))&&m->blend_frames==5&&m->original_call.release_previous);
 gh_game_mt sequence,mt[2];uint32_t draw;
 gh_game_mt_seed_0030f2b0(&sequence,0xd8a9523d);
 for(unsigned j=0;j<84*624+64;++j){
  if(j==9*624+529)mt[0]=sequence;
  C(!gh_game_mt_next_0030f348(&sequence,&draw));
 }
 mt[1]=sequence;
 C(mt[0].words[0]==387749914u&&mt[1].words[0]==1272738663u);
 /* The travelling Give12 can exhaust the carrier's last ten HP.
  * Both outcomes at 20DA18 read the pre-debit value, including the
  * exact-zero boundary, and keep the same 5E0/5E8 invocation. */
 if(!stunned)for(unsigned rank=3;rank<=5;rank+=2)for(unsigned hp=10;hp<=12;hp+=2)
 for(unsigned index=0;index<2;index++){
  *m=fall;memcpy(a,saved,sizeof(saved));init->random=mt[index];
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  put(a+0x548,(hp<<16)|322);put(a+0x17ac,hp+24);put(a+0x2f4,0x10701);
  put(a+0x16d0,0x04201802);put(a+0x16d4,0x08000000);put(a+0x16ec,125);
  put(a+0x54c,0);put(a+0x16e8,0);put(a+0x17cc,0);put(a+0x3ac,4);
  memcpy(a+0x17ca,&(uint16_t){7},2);
  m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);
  gh_game_mt expected=init->random;
  uint32_t pc=0;gh_enemy202_hit_call kick={0};
  m->original_call.candidate_offset++;
  C(gh_enemy202_hit_0020a178(&kick,enemy,player,rank,&pc)&&!kick.phase&&
    word(a+0x548)>>16==hp&&!memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call=fall.original_call;
  /* This fixture also runs in R105. Its different item assignment
   * cannot qualify a placed recipient for the street exchange. */
  if(enemy->entry.b.work->room!=0x101){
   C(gh_enemy202_hit_0020a178(&kick,enemy,player,rank,&pc)&&!kick.phase&&
      word(a+0x548)>>16==hp&&!memcmp(&init->random,&expected,sizeof(expected)));
   continue;
  }
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  const int recover=!(draw&3u);
  C(recover==!index);
  int result=gh_enemy202_hit_0020a178(&kick,enemy,player,rank,&pc);
  if(result||kick.reacted!=!recover||kick.phase!=5||word(a+0x2f4)!=(recover?0x901u:0x10701u)||
     (word(a+0x548)>>16)!=(recover?hp:0)||memcmp(&init->random,&expected,sizeof(expected)))
   fprintf(stderr,"CARD_LAST hp%u rank%u pc%X phase%u state%X reacted%d recover%d ledger%u>%u power%u mt%u/%u timer%X\n",
    hp,rank,pc,kick.phase,word(a+0x2f4),kick.reacted,recover,word(a+0x17ac),word(a+0x548)>>16,
    word(a+0x17b4),init->random.index,expected.index,word(a+0x17cc));
  C(!result&&kick.reacted==!recover&&kick.phase==5&&word(a+0x2f4)==(recover?0x901u:0x10701u)&&
    word(a+0x17ac)==hp&&word(a+0x17b4)==12&&(word(a+0x548)>>16)==(recover?hp:0)&&
    !memcmp(&init->random,&expected,sizeof(expected)));
  C(gh_enemy_em27_fall_recovery_post(enemy,player)==recover);
  C(!gh_enemy202_hit_0020a178(&kick,enemy,player,rank,&pc)&&!memcmp(&init->random,&expected,sizeof(expected)));
  if(!recover){
   gh_enemy202_move step={.stage=8,.dispatch_pc=0x24c0f0};
   put(a+0x17ac,13);
   C(gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes)&&step.frontier==0x24c0f0);
   put(a+0x17ac,hp);step=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
   result=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
   if(step.frontier!=0x26ef60)fprintf(stderr,"CARD_DEAD pc%X phase%u sample%g\n",
      step.frontier,step.state1_phase,m->sequence_time);
   C(result&&step.frontier==0x26ef60&&m->sequence_time==3&&m->motion.offset==fall.motion.offset&&
     !memcmp(&init->random,&expected,sizeof(expected)));
   /* 20A524 saves zero on a repeated Take. While still airborne it
    * keeps the running fall. On the ground 20B630 draws twice and
    * 20B798 starts another fall with no HP restored. */
   put(a+0x16d0,0x04201002);put(a+0x16ec,0);put(a+0x16e8,0);
   put(a+0x54c,0); /* next contact after the three-update lockout */
   gh_enemy202_hit_call again={0};
   result=gh_enemy202_hit_0020a178(&again,enemy,player,rank,&pc);
   if(result)fprintf(stderr,"CARD_RETAKE pc%X phase%u rank%u hp%u state%X flags%X\n",
     pc,again.phase,rank,hp,word(a+0x2f4),word(a+0x3ac));
   C(!result&&again.reacted&&again.phase==5&&
     !word(a+0x17ac)&&!(word(a+0x548)>>16)&&word(a+0x2f4)==0x10701&&
     !memcmp(&init->random,&expected,sizeof(expected)));
   check_r105_ground_retake(enemy,player,rank,hp==10?0x380:0x388,15,a[0x17c3],hp==10?hp:0,&expected);
   C(gh_enemy_r105_kick_fall(enemy));
   put(a+0x17ac,1);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x17ac,0);
   step=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
   result=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
   C(result&&step.frontier==0x2a8608&&step.state1_phase==8&&
     step.reaction_resource_offset==(a[0x17c3]?0x5e8u:0x5e0u));
  }
 }
 for(unsigned rank=1;rank<=2;++rank)for(unsigned t=0;t<=12;t++){
  *m=fall;memcpy(a,saved,sizeof(saved));
  init->random=mt[rank-1];memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  const unsigned hp=stunned?207:rank==1?202:173;
  put(a+0x548,(hp<<16)|322);put(a+0x17ac,hp+prior_power);put(a+0x2f4,0x10701);
  put(a+0x16d0,stunned?0x04201082:0x04201002);put(a+0x16d4,0x08000000);
  put(a+0x54c,0);put(a+0x16e8,0);put(a+0x16ec,0);
  memcpy(a+0x17ca,&(uint16_t){7},2);
  const float sample=(float)t;memcpy(a+0x41c,&sample,4);m->sequence_time=sample;
  put(a+0x3ac,4);
  const int active=stunned&&rank==2&&t==2;
  if(active){put(a+0x16ec,147);put(a+0x16d0,0x04201882);}
  const unsigned tests=active?16:t==2?(stunned?14:12):1;
  for(unsigned bad=0;bad<tests;bad++){
   uint8_t before[0x1944];memcpy(before,a,sizeof(before));const gh_actor_motion live=*m;
   if(bad==1)m->original_call.release_previous=0;
   if(bad==2)m->original_call.candidate_offset+=4;
   if(bad==3)put(a+0x17ac,hp+23);
   if(bad==4)put(a+0x17b4,stunned?24:12);
   if(bad==5)put(a+0x3ac,8);
   if(bad==6)a[0x17b8]=1;
   if(bad==7)put(a+0x16d0,0x04200002);
   if(bad==8)m->sequence_time=13;
   if(bad==9)put(a+0x17ac,hp);
   if(bad==10)a[0x17c3]^=1;
   if(bad==11){a[0x17c3]^=1;m->flags=m->original_call.flags=2u*a[0x17c3];}
   if(bad==12)put(a+0x17cc,0);
   if(bad==13)put(a+0x17cc,0x7fc00000);
   if(bad==14)put(a+0x16ec,0);
   if(bad==15)put(a+0x16ec,301);
   gh_enemy202_hit_call hit={0};uint32_t pc=0;
   gh_game_mt expected=init->random;
   const int crossing=stunned&&rank==2&&t==3;
   stamp9_6b_sound_probe cue={.pause=1};
   if(crossing){
    put(a+0x16e8,190);m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
    C(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x2cba48&&
      cue.calls==1&&!cue.bank&&cue.program==0xf7&&word(a+0x16e8)==210&&
      !word(a+0x16ec)&&(word(a+0x548)>>16)==hp-12);
    hit.pressure_sound.program++;
    C(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x2cba48&&cue.calls==1);
    hit.pressure_sound.program--;cue.pause=2;
    C(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x2cba48&&
      cue.calls==3&&cue.bank==1&&cue.program==(int16_t)(word(a+0x424)+0x14)&&
      word(a+0x16e8)==210&&!word(a+0x16ec)&&!memcmp(&expected,&init->random,sizeof(expected)));
    cue.pause=0;
   }
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
   if(crossing)C(cue.calls==4&&word(a+0x16ec)==150&&!hit.pressure_sound.model);
   if(bad){
    C(status&&pc==0x20a178&&!hit.phase&&(word(a+0x548)>>16)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
   }else{
    if(!stunned)C(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==(rank==1?1126504572u:2703649265u));
    const int restored=!stunned&&!(draw&3u);
    if(status||hit.phase!=5)fprintf(stderr,"CARD_FALL rank%u t%u phase%u pc%X state%X hp%u rng%u/%u\n",
      rank,t,hit.phase,pc,word(a+0x2f4),word(a+0x548)>>16,init->random.index,expected.index);
    C(!status&&hit.phase==5&&hit.reacted==!restored&&word(a+0x2f4)==(restored?0x901:0x10701)&&
      (word(a+0x548)>>16)==(restored?hp:hp-12)&&word(a+0x17ac)==hp&&word(a+0x17b4)==12&&
      word(a+0x16e8)==(rank==2&&!active&&!crossing?20u:0u)&&!memcmp(&expected,&init->random,sizeof(expected)));
    C(gh_enemy_em27_fall_recovery_post(enemy,player)==restored);
    if(!restored&&t==2){
     const float next=sample+1;memcpy(a+0x430,&next,4);
     for(unsigned fault=0;fault<5;fault++){
      gh_enemy202_move step={.stage=8,.dispatch_pc=0x24c0f0};
      if(fault==0)put(a+0x17ac,hp+1);
      if(fault==1)m->original_call.release_previous=0;
      if(fault==2)++m->original_call.candidate_offset;
      if(fault==3)++enemy->entry.resource.source.generation;
      status=gh_enemy202_move_00208be0(&step,enemy,player,elf,elfBytes);
      if(fault!=4){
       C(status&&step.frontier==0x24c0f0&&!step.state1_phase);
       *m=live;put(a+0x17ac,hp);
       if(fault==3)--enemy->entry.resource.source.generation;
      }else{
       /* The isolated caller has no camera. 26EF60 follows motion and root movement. */
       if(step.frontier!=0x26ef60||m->sequence_time!=next)
        fprintf(stderr,"CARD_FALL motion pc%X phase%u status%u time%f\n",step.frontier,step.state1_phase,status,m->sequence_time);
       C(status&&step.frontier==0x26ef60&&step.state1_phase==14&&
          word(a+0x2f4)==0x10701&&m->sequence_time==next&&
          m->motion.offset==live.motion.offset&&!memcmp(&expected,&init->random,sizeof(expected)));
      }
     }
    }
    C(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
    /* The separate airborne voice fixture loads R101's room bundle. */
    if(restored&&t==2)check_card_air(disc,enemy,player,elf,elfBytes);
   }
   *m=live;memcpy(a,before,sizeof(before));init->random=mt[rank-1];
  }
 }
 *m=fall;memcpy(a,saved,sizeof(saved));init->random=saved_mt;memcpy(init->heat,old_heat,sizeof(old_heat));
 printf("PASS linked %X SEQ4 selector2, 26 samples, stun %d, %u negatives per rank\n",
    fall.flags?0x5e8:0x5e0,stunned,stunned?13u:11u);
}

/* R101 registered MD0/TXE0 actor. The script's item assignment and
 * sampled SEQ fields are explicit inputs. Publish Give12 through 1FDFD8. */
/* The EM04 exchange keeps its 358/368 get-up and 540 rear recoil.
 * Check every sample against an independent expansion of the SEQ. */
static void check_card_rise_contacts(gh_enemy_actor *enemy,gh_title_player_view *player)
{
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 gh_game_init_state *init=enemy->entry.b.init;
 const gh_object_view *r=&enemy->entry.resource;
 uint8_t *a=enemy->entry.object.view.bytes,saved[0x1980],heat[sizeof(init->heat)];
 memcpy(saved,a,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt before=init->random;
 const unsigned rows[]={0x358,0x368,0x540};
 for(unsigned i=0;i<3;i++)for(unsigned side=0;side<2;side++){
  const int rear=i==2;
  const unsigned row=rows[i],mode=rear?0x30101:0x10d01;
  uint16_t timeline[96];
  const unsigned frames=test_attack_intervals(r->bytes,r->file_extent,row,row+4,timeline,96);
  C(frames==(rear?39:row==0x358?71:46));
  *m=old;memcpy(a,saved,sizeof(saved));
  put(a+0x2f4,mode);a[0x17c3]=(uint8_t)side;m->sequence_valid=0;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r->bytes+row),
     word(r->bytes+row+4),0,rear?2:10,(rear?0x40:0)|2u*side,1)&&
     !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  const gh_actor_motion bound=*m;
  uint8_t ready[sizeof(saved)];memcpy(ready,a,sizeof(ready));
  for(unsigned tick=0;tick<frames;tick++){
   *m=bound;memcpy(a,ready,sizeof(ready));init->random=before;memcpy(init->heat,heat,sizeof(heat));
   const int ground=(timeline[tick]&8u)!=0;
   put(a+0x548,(130u<<16)|322u);put(a+0x17ac,142);put(a+0x17b4,12);
   put(a+0x16d0,ground?0x04200082:0x04200002);put(a+0x16d4,0x08000000);
   put(a+0x17cc,ground?0x42ea0000:0);put(a+0x760,996429952u);
   put(a+0x3ac,timeline[tick]);a[0x436]=0;
   m->sequence_time=(float)tick;memcpy(a+0x41c,&m->sequence_time,4);
   memcpy(a+0x430,&(float){tick+1.0f},4);
   uint32_t pc=0,draw=0;
   for(unsigned bad=0;bad<3;bad++){
    gh_enemy202_hit_call reject={0};
    if(!bad)m->original_call.release_previous=0;
    if(bad==1)m->original_call.flags^=0x40;
    if(bad==2)put(a+0x3ac,timeline[tick]^0x10);
    C(gh_enemy202_hit_0020a178(&reject,enemy,player,5,&pc)&&!reject.phase&&
       word(a+0x548)>>16==130&&!memcmp(&before,&init->random,sizeof(before)));
    m->original_call=bound.original_call;put(a+0x3ac,timeline[tick]);
   }
   gh_game_mt after=before;
   for(unsigned j=0;j<(ground?2u:3u);j++)C(!gh_game_mt_next_0030f348(&after,&draw));
   gh_enemy202_hit_call hit={0};
   int result=gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc);
   if(result||!hit.reacted||memcmp(&after,&init->random,sizeof(after)))
    fprintf(stderr,"CARD_RISE row%X frame%u side%u pc%X phase%u mt%u/%u state%X\n",
       row,tick,side,pc,hit.phase,init->random.index,after.index,word(a+0x2f4));
   C(!result&&hit.reacted&&(word(a+0x548)>>16)==118&&word(a+0x17ac)==130&&
     word(a+0x2f4)==(ground?0x701u:0x101u)&&!memcmp(&after,&init->random,sizeof(after)));
   if(ground)C(gh_enemy_em27_street_stun_sample(enemy,a,1));
  }
 }
 *m=old;memcpy(a,saved,sizeof(saved));init->random=before;memcpy(init->heat,heat,sizeof(heat));
}

static void check_registered_card_triangle(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_hitarea_object *give,const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elfBytes)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 gh_hitarea_object *take=&enemy->hitareas.units[0];
 const gh_object_view resource=enemy->entry.resource;
 uint8_t *a=enemy->entry.object.view.bytes;
 uint8_t actor[0x1980],heat[sizeof(init->heat)];
 C(enemy->entry.object.view.size>=sizeof(actor)&&take->size>=0x64);
 memcpy(actor,a,sizeof(actor));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt saved_rng=init->random;const uint32_t player_flags=word(player->bytes+0x15f4);
 uint32_t pc=0;
 C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
 put(give->bytes+0x44,0x12000a);put(give->bytes+0x4c,12);
 put(a+0x54c,0);put(player->bytes+0x5fc,0);
 C(!gh_hitarea_object_set_active_001fd668(give,1,&pc)&&!gh_hitarea_object_set_active_001fd668(take,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_hitarea_frame ledger={0};
 C(!gh_frame_counter_advance(enemy->entry.b.work)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,lb,&pc));
 const gh_title_player_view *source=NULL;
 C(!gh_hitarea_object_last_hit_actor(take,&source)&&source==player&&word(take->bytes+0x44)==0x12000a&&
   word(take->bytes+0x4c)==12&&!word(take->bytes+0x40)&&word(take->bytes+0x60)==3);
 typedef struct {unsigned action,row,sample,flags;} contact;
 const contact cases[]={
   {0x11500,0x1ac,19,0x800},{0x11500,0x6b8,42,0xc0},{0x11500,0x1ac,25,0x900},
   {0x11500,0x144,18,0x940},{0x11500,0x150,17,0x980},{0x11500,0x18c,16,0x901},
   {0x11500,0x19c,17,0x902},{0x11600,0x138,18,0x9c1},{0x11600,0x138,14,0x9c0},{0x11500,0x6b8,68,0xdc2},
   {0x14200,0x1b8,32,0x100},{0x14200,0x1b8,33,0},{0x14200,0x1b8,10,0x820},{0x14200,0x1b8,25,0x921},
   {0x10500,0xb0,11,0},{0x10600,0xc0,12,0},{0x10700,0xb8,14,0},{0x01010700,0xb8,15,0},
   {0x10900,0xcc,10,0},{0x01010900,0xd4,9,0},{0x02010900,0xcc,11,0},{0x02010900,0xd4,12,0},
   {0x10101,0x2e0,44,0x10},{0x10101,0x2e8,2,0},
   {0x10101,0x2e0,40,0},{0x10101,0x2e0,41,0x10},
   {0x10101,0x2e8,32,0},{0x10101,0x2e8,33,0x10}};
 /* The full-HP walk and Heat re-hit retain the same seed, at different
  * block/index pairs. The first two draws belong to CD00 and D140 only
  * on the cold contact. Heat keeps the next draw for stun. */
 gh_game_mt direct,heat_start={0},walk={0},pickup_start={0};
 gh_game_mt_seed_0030f2b0(&direct,0xd8a9523du);
 for(unsigned j=0;j<82*624+208;j++){
  uint32_t draw;
  if(j==8*624+98)walk=direct;
  if(j==10*624+382)pickup_start=direct;
  if(j==81*624+359)heat_start=direct;
  C(!gh_game_mt_next_0030f348(&direct,&draw));
 }
 gh_game_mt retake=direct;
 for(unsigned j=208;j<217;j++){uint32_t draw;C(!gh_game_mt_next_0030f348(&retake,&draw));}
 gh_game_mt ordinary=retake;
 for(unsigned j=217;j<254;j++){uint32_t draw;C(!gh_game_mt_next_0030f348(&ordinary,&draw));}
 C(walk.words[0]==688584119u&&retake.words[0]==2889251562u&&ordinary.index==254);
 C(pickup_start.words[0]==909564390u&&pickup_start.index==382);
 /* Independently expand the original inclusive intervals into a flag
  * timeline. Exercise every integer sample, not just the stops that
  * happened to occur on a recorded controller tape. */
 static const unsigned rows[]={0x12c,0x144,0x150,0x18c,0x19c,0x1ac,0x21c,0x6b8,0x138};
 const unsigned fixed=sizeof(cases)/sizeof(*cases);
 unsigned covered=0,expanded=0,pickup_samples=0;
 /* Exercise the second C1 on all seven ordinary 21A538 choices. */
 const unsigned row_count=sizeof(rows)/sizeof(*rows);
 const unsigned pickup_group=1+row_count+7;
 for(unsigned group=0;group<=pickup_group;group++){
  const int pickup=group==pickup_group;
  const int alternate=group>row_count&&!pickup;
  const unsigned attack=pickup?0xc0:group?rows[(group-1)%row_count]:0;
  const unsigned sequence=attack+(alternate||pickup||attack==0x6b8?8:4);
  uint16_t timeline[256]={0};unsigned frames=fixed;
  if(group){
   frames=test_attack_intervals(resource.bytes,resource.file_extent,attack,sequence,
    timeline,sizeof(timeline)/sizeof(*timeline));
   C(frames);
   if(pickup)C(frames==36&&word(resource.bytes+0xc0)==0x183240&&
      word(resource.bytes+0xc8)==0x184800&&word(resource.bytes+0xc4)!=0x184800);
  }
  for(unsigned variant=0;variant<(pickup||!group?2u:4u);variant++)for(unsigned tick=0;tick<frames+pickup;tick++){
   const unsigned i=group?fixed:tick,mirror=variant&1,dim=variant>>1;
   if(!group&&mirror&&cases[i].action!=0x10101u)continue;
   const int fractional=pickup&&tick==frames;
   const unsigned frame=fractional?11:tick;
   const contact binding=group?(contact){pickup?0x11300:attack==0x138?0x11600:0x11500,
     attack,frame,timeline[frame]}:cases[i];
   const unsigned row=binding.row,sample=binding.sample,flags=binding.flags;
   const int stride=row<0x100,recoil=binding.action==0x10101;
   if(pickup)pickup_samples++;else expanded+=group!=0;
   const int amplified=(flags&0x100)!=0,air=(flags&0x20)!=0;
   *m=old;memcpy(a,actor,sizeof(actor));m->sequence_valid=0;
   put(a+0x2f4,binding.action);
   if(pickup)put(a+0x16c4,8);
   put(a+0x570,0xffff);a[0x17c3]=(uint8_t)mirror;put(a+0x5a8,0x3f800000u);
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
     word(resource.bytes+row+(alternate||pickup||row==0x6b8?8:4)),0,recoil?2:row==0x1b8?5:10,2*mirror,1)&&
     !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(a+0x560,0x3e3);put(a+0x548,0x01420142);put(a+0x54c,0);put(a+0x16d0,stride?0x04200402:0x04200002);
   put(a+0x16d4,stride||recoil||row==0x1b8?0x08000000:0x08000400);put(a+0x6ec,0);
   put(a+0x760,stride?1027094912u:996429952u);
   if(stride){put(a+0x17ac,322);put(a+0x17b4,0);}
   if(pickup){put(a+0x17ac,0);put(a+0x760,1061194782u);}
   put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
   if(dim){put(a+0x16ec,100);put(a+0x16d0,0x04200802);}
   put(a+0x17a4,0);put(a+0x17a8,0);a[0x17bf]=0;a[0x17c1]=0;
   put(a+0x5b4,0);memset(a+0x17ca,0,2);put(a+0x3ac,flags);
   m->sequence_time=(float)sample;memcpy(a+0x41c,&m->sequence_time,4);
   memcpy(a+0x430,&(float){sample+1.0f},4);
   if(fractional){
    /* 2094: sample 11.9999876, next 13.1999865. */
    put(a+0x41c,1094713331u);memcpy(&m->sequence_time,a+0x41c,4);put(a+0x430,1095971621u);
   }
   uint8_t baseline[sizeof(actor)];memcpy(baseline,a,sizeof(actor));const gh_actor_motion bound=*m;

   /* Rank five can interrupt the last Give in 21FD50 or the grab
    * before its counter. Verify retained SEQ instead of the next frame. */
   if(group&&row==0x138&&sample==55){
    for(unsigned grab=0;grab<2;grab++){
     *m=bound;memcpy(a,baseline,sizeof(actor));m->sequence_valid=0;
     put(a+0x2f4,grab?0x14b00:0x11600);const unsigned base=grab?0x50c:0x138;
     gh_actor_motion_call next={0};
     C(!gh_actor_motion_call_open_parameters_002a8578(&next,m,&m->b,word(resource.bytes+base),
       word(resource.bytes+base+(grab&&!mirror?4:8)),0,10,2*mirror,1)&&
       !gh_actor_motion_call_step_002a8578(&next)&&next.complete);
     put(a+0x548,(274u<<16)|322u);put(a+0x17ac,298);put(a+0x17b4,24);
     put(a+0x16d0,(grab?0x4200002u:0x4300002u)|(dim?0x800u:0));
     put(a+0x16d4,grab?0x08000400u:0x08000000u);
     put(a+0x3ac,grab?0x900u:0x9c2u);m->sequence_time=grab?22.5f:55.20002f;
     memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){grab?24.0f:56.40002f},4);
     memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);put(player->bytes+0x15f4,0x520);
     init->random=direct;
     const gh_game_mt prior=init->random;
     for(unsigned bad=0;bad<4;bad++){
      const gh_actor_motion keep=*m;const uint32_t flags0=word(a+0x3ac);
      if(!bad)m->original_call.release_previous=0;
      if(bad==1)put(a+0x3ac,flags0^2);
      if(bad==2)m->original_call.candidate_offset+=4;
      gh_enemy202_hit_call hit={0};
      const int result=gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc);
      if(bad<3)C(result&&!hit.phase&&(word(a+0x548)>>16)==274);
      else{
       if(result)fprintf(stderr,"STREET_INTERRUPT grab%u dim%u side%u pc%X stage%u\n",grab,dim,mirror,pc,hit.phase);
       C(!result&&hit.reacted&&(word(a+0x548)>>16)==250&&word(a+0x2f4)==0x701);
       C(gh_enemy_em27_critical_post(m->b.model));
       put(a+0x16d4,0x08000000);C(gh_enemy_em27_critical_post(m->b.model));
       put(a+0x17ac,273);C(!gh_enemy_em27_critical_post(m->b.model));
      }
      C(!memcmp(&prior,&init->random,sizeof(prior)));
      *m=keep;put(a+0x3ac,flags0);
     }
    }
    *m=bound;memcpy(a,baseline,sizeof(actor));
   }
   if(group&&row==0x150&&sample==20){
    for(unsigned fault=0;fault<(dim?5u:3u);fault++){
     if(!fault)a[0x17c3]^=1;
     if(fault==1)m->original_call.flags^=2;
     if(fault==2)put(a+0x16d0,word(a+0x16d0)|0x4000);
     if(fault==3)put(a+0x16ec,0);
     if(fault==4)put(a+0x16ec,301);
     gh_enemy202_hit_call rejected={0};const gh_game_mt prior=init->random;
     C(gh_enemy202_hit_0020a178(&rejected,enemy,player,1,&pc)&&!rejected.phase&&
        word(a+0x548)==0x01420142&&!memcmp(&prior,&init->random,sizeof(prior)));
     *m=bound;memcpy(a,baseline,sizeof(actor));
    }
   }
   const unsigned trials=fractional?27u:recoil?22u:row==0xb0?21u:!i?17u:3u;
   for(unsigned trial=0;trial<trials;trial++){
    if(recoil&&(trial==1||trial==3||trial==4))continue;
    if((stride||recoil)&&trial==16)continue;
    *m=bound;memcpy(a,baseline,sizeof(actor));enemy->entry.resource=resource;
    memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
    const unsigned rank=trial==1?1:2;uint32_t draw=0;
    const int active=trial==2||trial==14||trial==15;init->heat[0x10]=(uint8_t)active;
    const unsigned initial=recoil?(active?274:310):322;
    if(recoil){
     put(a+0x548,(initial<<16)|322);put(a+0x760,active?1032904264u:1007530478u);
     put(a+0x17ac,active?298:322);put(a+0x17b4,12);
    }
    put(player->bytes+0x15f4,active?0x510:0x520);
    init->random=recoil?(active?retake:ordinary):stride&&rank==1?walk:active?heat_start:direct;
    /* Seed 2 chooses 20D9A8. Seed 18 misses it and reaches 20CED8
     * with low five bits 19, distinguishing the rank-two four-bit test. */
    if(trial==3||trial==4)gh_game_mt_seed_0030f2b0(&init->random,trial==3?2:18);
    /* Both draws have low five bits 19. Rank one retains the frontal
     * hit, while rank two reaches the four-bit dodge after CD00. */
    if(pickup&&(rank==1||trial==4))init->random=pickup_start;
    gh_game_mt expected=init->random;const gh_game_mt before=expected;
    if(trial>=5)switch(trial){
     case 5:m->original_call.release_previous=0;break;
     case 6:m->original_call.candidate_offset+=4;break;
     case 7:m->original_call.blend_frames++;break;
     case 8:a[0x3ac]^=1;break;
     case 9:m->sequence_time++;break;
     case 10:enemy->entry.resource.source.generation++;break;
     case 11:put(a+0x560,0);break;
     case 12:a[0x17bd]=1;break;
     case 13:m->b.borrowed_resource_handle=1;break;
     case 14:put(player->bytes+0x15f4,0x500);break;
     case 15:put(a+0x548,0x00180142);break;
     case 16:put(a+0x16e8,181);break;
     case 17:put(a+0x2f4,0x10600);break;
     case 18:if(recoil)put(a+0x17ac,297);else put(a+0x16d0,0x04200002);break;
     case 19:if(recoil)put(a+0x17b4,24);else put(a+0x6ec,1);break;
     case 20:if(recoil){put(a+0x17ac,initial);a[0x17ca]=10;}else put(a+0x16d4,0x08000400);break;
     case 21:a[0x3ac]^=0x10;break;
     case 22:m->original_call.candidate_offset=m->sequence_offset=word(resource.bytes+0xc4);break;
     case 23:put(a+0x16c4,6);break;
     case 24:a[0x17c3]^=1;break;
     case 25:m->sequence_time=(float)frames;memcpy(a+0x41c,&m->sequence_time,4);break;
     case 26:a[0x2f7]=1;break;
    }
    if(!group&&!i&&!trial)check_card_rise_contacts(enemy,player);
    if(recoil&&!trial&&sample==2){
     /* A second ordinary kick lands before 24E330 can enter stun.
      * The following kick reaches the last frame of 253DE8. */
     static const unsigned samples[]={2,47,47,2,13,22,34},intervals[]={0,0x218,0x218,4,0x20c,0x208,0x218};
     for(unsigned landed=0;landed<sizeof(samples)/sizeof(*samples);landed++){
      const unsigned hp0=landed?154:166;
      *m=bound;memcpy(a,baseline,sizeof(actor));init->random=before;
      put(a+0x548,(hp0<<16)|322u);put(a+0x17ac,hp0+12);put(a+0x17b4,12);
      put(a+0x16d0,landed?0x04201082:0x04200082);put(a+0x17cc,0x42ea0000);
      const unsigned clip=mirror?0x5e8:0x5e0;
      if(landed){
       put(a+0x2f4,landed==2?0xd01:0x10701);m->sequence_valid=0;
       gh_actor_motion_call fall={0};
       C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource.bytes+clip),
         word(resource.bytes+clip+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
       const float last=(float)samples[landed];int ended=0;
       memcpy(a+0x430,&last,4);
       C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended==(last==47)&&
         (word(a+0x3ac)&0xffff)==intervals[landed]);
      }
      const gh_actor_motion retained=*m;
      for(unsigned bad=0;bad<4;bad++){
       gh_enemy202_hit_call rejected={0};
       if(!bad)put(a+0x17cc,0);
       if(bad==1)put(a+0x17ac,hp0+11);
       if(bad==2)m->original_call.candidate_offset+=4;
       if(bad==3)m->original_call.release_previous=0;
       C(gh_enemy202_hit_0020a178(&rejected,enemy,player,5,&pc)&&!rejected.phase&&
         (word(a+0x548)>>16)==hp0&&!memcmp(&before,&init->random,sizeof(before)));
       *m=retained;put(a+0x17ac,hp0+12);put(a+0x17cc,0x42ea0000);
      }
      gh_enemy202_hit_call kick={0};gh_game_mt end=before;
      if(intervals[landed]&8u)for(unsigned j=0;j<2;j++)C(!gh_game_mt_next_0030f348(&end,&draw));
      int result=gh_enemy202_hit_0020a178(&kick,enemy,player,5,&pc);
      if(result||memcmp(&end,&init->random,sizeof(end)))
       fprintf(stderr,"CARD_STUN landed%u mirror%u pc%X phase%u mt%u/%u state%X\n",landed,mirror,
         pc,kick.phase,init->random.index,end.index,word(a+0x2f4));
      C(!result&&kick.reacted&&word(a+0x2f4)==((intervals[landed]&4u)?0x10701u:0x701u)&&(word(a+0x548)>>16)==hp0-12&&
         word(a+0x17ac)==hp0&&word(a+0x17b4)==12&&!memcmp(&end,&init->random,sizeof(end)));
      C(gh_enemy_em27_street_stun_sample(enemy,a,1));
      if (intervals[landed] & 4u) {
        /* 20DA18 skips the draw for air. A grounded overlap takes the
        * two rank draws above, but 20B798 still retains the same C1. */
        C(m->sequence_time == retained.sequence_time && m->motion.offset == retained.motion.offset &&
          m->sequence_offset == retained.sequence_offset && m->original_call.complete);
        continue;
      }
      gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
      result=gh_enemy202_move_00208be0(&next,enemy,player,elf,elfBytes);
      if(next.frontier!=0x2a8608)fprintf(stderr,"CARD_STUN_FALL landed%u mirror%u pc%X phase%u row%X\n",
       landed,mirror,next.frontier,next.state1_phase,(unsigned)next.reaction_resource_offset);
      C(result&&next.frontier==0x2a8608&&next.state1_phase==8&&next.reaction_resource_offset==clip&&
        m->original_call.complete&&m->motion.offset==word(resource.bytes+clip));
     }
     *m=bound;memcpy(a,baseline,sizeof(actor));init->random=before;
     put(a+0x548,(initial<<16)|322);put(a+0x760,1007530478u);put(a+0x17ac,322);put(a+0x17b4,12);
     memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
    }
    if(group&&row==0x6b8&&sample==18&&!trial&&!dim){
     /* Rank three interrupts 6B8 at SEQ C0. Check the exact threshold
      * and both suspended calls against the same uninterrupted draw order. */
     for(unsigned above=0;above<2;above++){
      gh_enemy202_hit_call charged={0};stamp9_6b_sound_probe cue={.pause=1};
      m->b.sound_context=&cue;put(a+0x16e8,180+above);
      gh_game_mt after=before;uint32_t roll=0;
      for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&after,&roll));
      if(above){
       C(gh_enemy202_hit_0020a178(&charged,enemy,player,3,&pc)&&pc==0x2cba48&&charged.phase==40&&
         cue.calls==1&&!cue.bank&&cue.program==0xf7&&word(a+0x16e8)==201&&(word(a+0x548)>>16)==310);
       put(a+0x17ac,321);
       C(gh_enemy202_hit_0020a178(&charged,enemy,player,3,&pc)&&cue.calls==1&&charged.phase==40&&
         (word(a+0x548)>>16)==310&&!memcmp(&before,&init->random,sizeof(before)));
       put(a+0x17ac,322);cue.pause=2;
       C(gh_enemy202_hit_0020a178(&charged,enemy,player,3,&pc)&&pc==0x2cba48&&charged.phase==41&&
         cue.calls==3&&cue.bank==1&&cue.program==(int16_t)(word(a+0x424)+0x14)&&
         !memcmp(&before,&init->random,sizeof(before)));
       cue.pause=0;
      }
      int result=gh_enemy202_hit_0020a178(&charged,enemy,player,3,&pc);
      if(result||memcmp(&after,&init->random,sizeof(after)))
       fprintf(stderr,"CARD_LIMIT plus%u pc%X phase%u calls%u mt%u/%u state%X\n",above,pc,
         charged.phase,cue.calls,init->random.index,after.index,word(a+0x2f4));
      C(!result&&charged.phase==5&&cue.calls==(above?4u:0u)&&word(a+0x16e8)==(above?0u:200u)&&
        word(a+0x16ec)==(above?300u:0u)&&(word(a+0x548)>>16)==310&&word(a+0x17b4)==12&&
        word(a+0x17ac)==322&&!memcmp(&after,&init->random,sizeof(after)));
      C(!gh_enemy202_hit_0020a178(&charged,enemy,player,3,&pc)&&cue.calls==(above?4u:0u)&&
        (word(a+0x548)>>16)==310&&!memcmp(&after,&init->random,sizeof(after)));
      *m=bound;memcpy(a,baseline,sizeof(actor));init->random=before;
      memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
     }
    }
    if(recoil&&trial==2&&sample==33){
     /* Hold both sounds at the 201 crossing. No damage, pressure or
      * counter draw may recur when either sound resumes. */
     gh_enemy202_hit_call charged={0};
     stamp9_6b_sound_probe cue={.pause=1};m->b.sound_context=&cue;
     put(a+0x16e8,181);
     C(gh_enemy202_hit_0020a178(&charged,enemy,player,5,&pc)&&pc==0x2cba48&&charged.phase==40&&
       cue.calls==1&&!cue.bank&&cue.program==0xf7&&word(a+0x16e8)==201&&(word(a+0x548)>>16)==250);
     cue.pause=2;
     C(gh_enemy202_hit_0020a178(&charged,enemy,player,5,&pc)&&pc==0x2cba48&&charged.phase==41&&
       cue.calls==3&&cue.bank==1&&cue.program==(int16_t)(word(a+0x424)+0x14));
     cue.pause=0;
     C(!gh_enemy202_hit_0020a178(&charged,enemy,player,5,&pc)&&charged.phase==5&&cue.calls==4&&
       !word(a+0x16e8)&&word(a+0x16ec)==300&&(word(a+0x548)>>16)==250&&
       word(a+0x17b4)==12&&word(a+0x17ac)==274&&!memcmp(&init->random,&before,sizeof(before)));
     *m=bound;memcpy(a,baseline,sizeof(actor));
     put(a+0x548,(initial<<16)|322);put(a+0x760,1032904264u);put(a+0x17ac,298);put(a+0x17b4,12);
    }
    gh_enemy202_hit_call hit={0};
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
    if(trial>=5&&trial!=16){
     C(status&&!hit.phase&&(word(a+0x548)>>16)==(trial==15?24:initial)&&!word(a+0x16e8)&&!word(init->heat+4)&&
       !memcmp(&before,&init->random,sizeof(before)));continue;
    }
    if(trial==16){
     C(status&&pc==0x26ecd0&&hit.phase==14&&(word(a+0x548)>>16)==310&&word(a+0x16e8)==201);
     C(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x26ecd0&&
       word(a+0x16e8)==201&&!memcmp(&before,&init->random,sizeof(before)));continue;
    }
    uint32_t state=amplified||air?0x701:0x101;
    if(!amplified&&!active){
     if(air||rank==2){
      C(!gh_game_mt_next_0030f348(&expected,&draw));
      if(!trial)C(draw==(recoil?864697374u:1343832029u));
      if(!(draw&3u))state=air?0x901:0x7000;
     }
     if(state==0x101){
      C(!gh_game_mt_next_0030f348(&expected,&draw));
      if((draw&(rank==2?15:31))==3){state=0xa00;if((draw&31)==19)covered|=1;}
      else C(!gh_game_mt_next_0030f348(&expected,&draw));
     }
    }
    if(state==0x7000)covered|=2;
    const int reacted=state==0x101||state==0x701;
    const unsigned hp=reacted?initial-(amplified?24:12)*(active?2:1):initial;
    if(status||word(a+0x2f4)!=state||memcmp(&expected,&init->random,sizeof(before)))
     fprintf(stderr,"CARD_TRI row%X trial%u pc%X phase%u hp%u pressure%u mt%u/%u state%X/%X\n",
      row,trial,pc,hit.phase,word(a+0x548)>>16,word(a+0x16e8),init->random.index,expected.index,word(a+0x2f4),state);
    C(!status&&hit.phase==5&&hit.reacted==reacted&&word(a+0x2f4)==state&&(word(a+0x548)>>16)==hp&&
      word(a+0x16e8)==(rank==2&&!dim?20:0)&&!memcmp(&expected,&init->random,sizeof(before)));
    C(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&(word(a+0x548)>>16)==hp&&
      word(a+0x16e8)==(rank==2&&!dim?20:0)&&!memcmp(&expected,&init->random,sizeof(before)));
    if(pickup&&trial==3)C(state==0x7000&&gh_enemy_em27_counter_sample(enemy,a));
    if(pickup&&trial==4)C(state==0xa00&&hp==322);
    if(amplified){
     C(gh_enemy_em27_critical_post(m->b.model));
     const gh_actor_motion committed=*m;
     m->original_call.release_previous=0;C(!gh_enemy_em27_critical_post(m->b.model));*m=committed;
     m->original_call.candidate_offset+=4;C(!gh_enemy_em27_critical_post(m->b.model));*m=committed;
     m->sequence_time+=1;C(!gh_enemy_em27_critical_post(m->b.model));*m=committed;
     if(!group&&row==0x138&&sample==14&&!trial)
       C(!arena_critical_voice(enemy,disc,elf,elfBytes));
    }else C(!gh_enemy_em27_critical_post(m->b.model));
    if(reacted){
     C(!gh_game_mt_next_0030f348(&expected,&draw));
     if(active)C(draw==(recoil?211259843u:4065897754u));
     if(stride&&rank==1)C(draw==(pickup?1735039578u:3352957812u)&&hp==310);
     if(recoil)C(hp==(active?250:298)&&word(a+0x17ac)==initial&&word(a+0x17b4)==12&&
       (active||draw==3662084139u));
     C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(12u<<(draw&1u))*(amplified?3u:1u)&&
       !memcmp(&expected,&init->random,sizeof(before)));
     hit.phase=9;status=gh_enemy202_impact_00271810(&hit,enemy,player,&pc);
     if(status)fprintf(stderr,"CARD_IMPACT row%X trial%u pc%X phase%u\n",row,trial,pc,hit.phase);
     C(!status&&hit.phase==10);
     if(active&&!amplified)C(!hit.impact.bank&&hit.impact.index==0x40);
     if(amplified)C(hit.impact.bank==0x58&&hit.impact.index==(init->enemies[0x538]?0:0x12));
     if(!group&&amplified&&row==0x138&&sample==14){
      const gh_game_mt prior=init->random;
      const gh_actor_motion retained=*m;
      const uint32_t hp0=word(a+0x17ac);
      for(unsigned bad=0;bad<6;++bad){
       gh_enemy202_move rejected={.stage=8,.dispatch_pc=0x24c0f0};
       if(bad==0)put(a+0x17ac,hp0+1);
       if(bad==1)put(a+0x17b4,12);
       if(bad==2)m->original_call.release_previous=0;
       if(bad==3)++m->original_call.candidate_offset;
       if(bad==4)++enemy->entry.resource.source.generation;
       if(bad==5)put(a+0x6ec,1);
       C(gh_enemy202_move_00208be0(&rejected,enemy,player,elf,elfBytes)&&
          rejected.frontier==0x24c0f0&&!rejected.state1_phase&&!memcmp(&prior,&init->random,sizeof(prior)));
       *m=retained;put(a+0x17ac,hp0);put(a+0x17b4,24);put(a+0x6ec,0);enemy->entry.resource=resource;
      }
      gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
      status=gh_enemy202_move_00208be0(&fall,enemy,player,elf,elfBytes);
      fprintf(stderr,"CARD_5E0 row%X trial%u status%u pc%X phase%u state%X mt%u/%u\n",
        row,trial,status,fall.frontier,fall.state1_phase,word(a+0x2f4),init->random.index,prior.index);
      C(status&&fall.frontier==0x2a8608&&fall.state1_phase==8&&fall.reaction_resource_offset==0x5e0&&
        m->motion.offset==word(resource.bytes+0x5e0)&&m->sequence_offset==word(resource.bytes+0x5e4)&&
        m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==5&&
        !memcmp(&prior,&init->random,sizeof(prior)));
      ++enemy->entry.resource.source.generation;
      C(gh_enemy202_move_00208be0(&fall,enemy,player,elf,elfBytes)&&fall.frontier==0x253de8);
      enemy->entry.resource=resource;
      C(gh_enemy202_move_00208be0(&fall,enemy,player,elf,elfBytes)&&fall.frontier==0x2a8608&&
        fall.state1_phase==8&&!memcmp(&prior,&init->random,sizeof(prior)));
      if(!trial)check_card_falling_take(disc,enemy,player,elf,elfBytes);
     }
     if((!i&&!trial)||(i==1&&active)||(row==0xb0&&rank==1)||recoil||(fractional&&rank==1)){
      put(a+0x104,0);
      stamp9_6b_sound_probe sounds={.pause=1};m->b.sound_context=&sounds;
      gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24da80,.state1_phase=6};
      status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
      C(status&&move.frontier==0x2cba48&&move.substate67_motion.complete&&move.substate67_motion.release_previous);
      const size_t pair=m->motion.offset==word(resource.bytes+0x2e0)?0x2e0:0x2e8;
      C(m->motion.offset==word(resource.bytes+pair)&&m->sequence_offset==word(resource.bytes+pair+4));
      sounds.pause=0;
      status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
      if(!status||move.frontier!=0x26ef60)fprintf(stderr,"CARD_MOVE row%X status%u pc%X sub%u phase%u step%u\n",row,status,move.frontier,move.substate67_stage,move.state1_phase,a[0x2f6]);
      C(status&&move.frontier==0x26ef60&&word(a+0x2f4)==0x10101&&word(a+0x17b4)==12);
      /* The 24E330 countdown tail still requires the completed C1. */
      init->heat[0x10]=0;put(a+0x5f4,0);put(a+0x604,0x40000000u);
      const uint32_t previous=word(a+0x17ac);
      for(unsigned trial_wait=0;trial_wait<3;trial_wait++){
       const int bad=trial_wait<2;
       m->original_call.release_previous=(uint8_t)(trial_wait!=0);
       put(a+0x17ac,previous+(trial_wait==1));
       move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24da80,.state1_phase=16};
       status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
       if(!status||move.frontier!=(bad?0x24e334u:0x26ef60u))fprintf(stderr,"CARD_WAIT row%X bad%u status%u pc%X phase%u\n",row,bad,status,move.frontier,move.state1_phase);
       C(status&&move.frontier==(bad?0x24e334u:0x26ef60u));
      }
     }
    }
   }
  }
 }
 C(covered==3);
 C(pickup_samples==74);
 puts("PASS R101 Give12 C0/C8 pickup interruption, 36 frames and fractional sample on both mirrors");
 printf("PASS %u registered attack samples across nine rows, mirrors and pressure states, three contact trials each\n",expanded);
 *m=old;memcpy(a,actor,sizeof(actor));enemy->entry.resource=resource;
 memcpy(init->heat,heat,sizeof(heat));init->random=saved_rng;put(player->bytes+0x15f4,player_flags);
 puts("PASS R101 registered card Give12 attack/turn, Heat on/off, amplified and air, both selector-2 probes and pressure");
 puts("PASS R101 Give12 walk 322->310, approach, chase, sidestep and Heat front recoil 274->250");
 puts("PASS R101 Give12 front recoil 310->298, both sides of SEQ10 on 2E0/2E8 with and without Heat");
}
