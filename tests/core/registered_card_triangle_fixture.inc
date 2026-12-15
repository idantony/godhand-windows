/* R101 registered MD0/TXE0 actor. The script's item assignment and
 * sampled SEQ fields are explicit inputs. Publish Give12 through 1FDFD8. */
static void check_registered_card_triangle(gh_enemy_actor *enemy,gh_title_player_view *player,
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
 const struct {unsigned row,sample,flags;} cases[]={
   {0x1ac,19,0x800},{0x6b8,42,0xc0},{0x1ac,25,0x900},{0x144,18,0x940},{0x150,17,0x980},
   {0x18c,16,0x901},{0x19c,17,0x902},{0x138,18,0x9c1},{0x6b8,68,0xdc2},
   {0x1b8,32,0x100},{0x1b8,33,0},{0x1b8,10,0x820},{0x1b8,25,0x921}};
 /* Both terminal MT snapshots lie in consecutive blocks of the same seed. */
 gh_game_mt direct,heat_start={0};
 gh_game_mt_seed_0030f2b0(&direct,0xd8a9523du);
 for(unsigned j=0;j<82*624+208;j++){
  uint32_t draw;
  if(j==81*624+359)heat_start=direct;
  C(!gh_game_mt_next_0030f348(&direct,&draw));
 }
 unsigned covered=0;
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  const unsigned row=cases[i].row,sample=cases[i].sample,flags=cases[i].flags;
  const int amplified=(flags&0x100)!=0,air=(flags&0x20)!=0;
  *m=old;memcpy(a,actor,sizeof(actor));m->sequence_valid=0;
  put(a+0x2f4,row==0x138?0x11600:row==0x1b8?0x14200:0x11500);
  put(a+0x570,0xffff);a[0x17c3]=0;put(a+0x5a8,0x3f800000u);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
    word(resource.bytes+row+(row==0x6b8?8:4)),0,row==0x1b8?5:10,0,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(a+0x560,0x3e3);put(a+0x548,0x01420142);put(a+0x54c,0);put(a+0x16d0,0x04200002);
  put(a+0x16d4,row==0x1b8?0x08000000:0x08000400);put(a+0x6ec,0);put(a+0x760,996429952u);
  put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
  put(a+0x17a4,0);put(a+0x17a8,0);a[0x17bf]=0;a[0x17c1]=0;
  put(a+0x5b4,0);memset(a+0x17ca,0,2);put(a+0x3ac,flags);
  m->sequence_time=(float)sample;memcpy(a+0x41c,&m->sequence_time,4);
  memcpy(a+0x430,&(float){sample+1.0f},4);
  uint8_t baseline[sizeof(actor)];memcpy(baseline,a,sizeof(actor));const gh_actor_motion bound=*m;

  for(unsigned trial=0;trial<(i?3u:17u);trial++){
   *m=bound;memcpy(a,baseline,sizeof(actor));enemy->entry.resource=resource;
   memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
   const unsigned rank=trial==1?1:2;uint32_t draw=0;
   const int active=trial==2||trial==14||trial==15;init->heat[0x10]=(uint8_t)active;
   put(player->bytes+0x15f4,active?0x510:0x520);
   init->random=active?heat_start:direct;
   /* Seed 2 chooses 20D9A8. Seed 18 misses it and reaches 20CED8
    * with low five bits 19, distinguishing the rank-two four-bit test. */
   if(trial==3||trial==4)gh_game_mt_seed_0030f2b0(&init->random,trial==3?2:18);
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
   }
   gh_enemy202_hit_call hit={0};
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
   if(trial>=5&&trial<16){
    C(status&&!hit.phase&&(word(a+0x548)>>16)==(trial==15?24:322)&&!word(a+0x16e8)&&!word(init->heat+4)&&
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
     if(!trial)C(draw==1343832029u);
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
   const unsigned hp=reacted?322-(amplified?24:12)*(active?2:1):322;
   if(status||word(a+0x2f4)!=state||memcmp(&expected,&init->random,sizeof(before)))
    fprintf(stderr,"CARD_TRI row%X trial%u pc%X phase%u hp%u pressure%u mt%u/%u state%X/%X\n",
     row,trial,pc,hit.phase,word(a+0x548)>>16,word(a+0x16e8),init->random.index,expected.index,word(a+0x2f4),state);
   C(!status&&hit.phase==5&&hit.reacted==reacted&&word(a+0x2f4)==state&&(word(a+0x548)>>16)==hp&&
     word(a+0x16e8)==(rank==2?20:0)&&!memcmp(&expected,&init->random,sizeof(before)));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&(word(a+0x548)>>16)==hp&&
     word(a+0x16e8)==(rank==2?20:0)&&!memcmp(&expected,&init->random,sizeof(before)));
   if(reacted){
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    if(active)C(draw==4065897754u);
    C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(15u<<(draw&1u))*(amplified?3u:1u)&&
      !memcmp(&expected,&init->random,sizeof(before)));
    hit.phase=9;status=gh_enemy202_impact_00271810(&hit,enemy,player,&pc);
    if(status)fprintf(stderr,"CARD_IMPACT row%X trial%u pc%X phase%u\n",row,trial,pc,hit.phase);
    C(!status&&hit.phase==10);
    if(active&&!amplified)C(!hit.impact.bank&&hit.impact.index==0x40);
    if(amplified)C(hit.impact.bank==0x58&&hit.impact.index==(init->enemies[0x538]?0:0x12));
    if((!i&&!trial)||(i==1&&active)){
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
 C(covered==3);
 *m=old;memcpy(a,actor,sizeof(actor));enemy->entry.resource=resource;
 memcpy(init->heat,heat,sizeof(heat));init->random=saved_rng;put(player->bytes+0x15f4,player_flags);
 puts("PASS R101 registered card Give12 attack/turn, Heat on/off, amplified and air, both selector-2 probes and pressure");
}
