/* Reuse the published PL00 shape17, Give2A/5. At Heat activation the
 * manager is active and PL00 is in 0800p1 instead of 0900p1. */
static void check_card_activation(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 const gh_object_view resource=enemy->entry.resource;
 uint8_t *p=enemy->entry.object.view.bytes,actor[0x1980];
 memcpy(actor,p,sizeof(actor));put(player->bytes+0x2f4,0x10800);
 uint16_t flags[128];
 const unsigned frames=test_attack_intervals(resource.bytes,resource.file_extent,0x138,0x13c,flags,128);
 C(frames==96&&flags[60]==0x1c0&&flags[61]==0xc0&&word(resource.bytes+0x138)==0x195ec0&&
   word(resource.bytes+0x13c)==0x198980);
 uint32_t draw,pc=0;
 gh_game_mt start;gh_game_mt_seed_0030f2b0(&start,0xd8a9523du);
 for(unsigned i=0;i<11*624+165;i++)C(!gh_game_mt_next_0030f348(&start,&draw));
 C(start.words[0]==3965952763u&&start.index==165);
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned tick=0;tick<=frames;tick++){
  const int stun=tick==frames;
  const unsigned row=stun?0x5f0:0x138;
  *m=old;memcpy(p,actor,sizeof(actor));m->sequence_valid=0;
  put(p+0x2f4,stun?0x10f01:0x11600);put(p+0x570,0xffff);p[0x17c3]=(uint8_t)mirror;put(p+0x5a8,0x3f800000u);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
    word(resource.bytes+row+4),0,stun?3:10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x560,0x3e3);put(p+0x548,(166u<<16)|322);put(p+0x54c,0);put(p+0x16d0,0x04200002);
  put(p+0x16d4,tick<18?0x08000400:0x08000000);put(p+0x6ec,0);put(p+0x760,1075966215u);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  put(p+0x17ac,178);put(p+0x17b4,12);put(p+0x5b4,0);memset(p+0x17ca,0,2);
  if(stun){
   put(p+0x16d0,0x4200082);put(p+0x17cc,0x42ac0000);
   put(p+0x17ac,172);put(p+0x17b4,6);
  }
  put(p+0x3ac,stun?0:flags[tick]);m->sequence_time=stun?49.0f:(float)tick;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  const gh_actor_motion bound=*m;uint8_t before[sizeof(actor)];memcpy(before,p,sizeof(actor));
  const int critical=!stun&&!!(flags[tick]&0x100);
  for(unsigned trial=0;trial<(stun?19u:tick==60?18u:2u);trial++){
   *m=bound;memcpy(p,before,sizeof(actor));init->random=start;enemy->entry.resource=resource;
   put(player->bytes+0x166c,5);player->bytes[0x1684]=1;init->heat[0x10]=1;
   const unsigned rank=stun?5:trial==1?2:1;
   switch(trial){
    case 1:if(stun)put(p+0x17ac,171);break;
    case 2:init->heat[0x10]=0;break;
    case 3:p[0x17c3]^=1;break;
    case 4:put(player->bytes+0x166c,10);break;
    case 5:player->bytes[0x1684]=0;break;
    case 6:put(p+0x16d4,0x08008000);break;
    case 7:enemy->entry.resource.source.generation++;break;
    case 8:m->original_call.release_previous=0;break;
    case 9:m->original_call.candidate_offset=m->sequence_offset=word(resource.bytes+0x140);break;
    case 10:p[0x3ad]^=1;break;
    case 11:m->sequence_time=stun?m->motion.frames:61;memcpy(p+0x41c,&m->sequence_time,4);break;
    case 12:if(stun)put(p+0x17b4,12);else p[0x17ca]=1;break;
    case 13:put(p+0x548,(5u<<16)|322);break;
    case 14:put(p+0x560,0);break;
    case 15:m->b.borrowed_resource_handle=1;break;
    case 16:put(p+0x2f4,0x11500);break;
    case 17:put(p+0x17cc,stun?0:0x3f800000);break;
    case 18:put(p+0x17ac,166);put(p+0x17ca,10);break;
   }
   gh_enemy202_hit_call hit={0};
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
   if(trial>=2||(stun&&trial)){
    if(!status||hit.phase)fprintf(stderr,"stun negative trial%u status%u phase%u\n",trial,status,hit.phase);
    C(status&&!hit.phase&&(word(p+0x548)>>16)==(trial==13?5:166)&&word(p+0x16e8)==100&&
      !memcmp(&start,&init->random,sizeof(start)));continue;
   }
   if(status)fprintf(stderr,"CARD_POWER tick%u rank%u pc%X phase%u\n",tick,rank,pc,hit.phase);
   C(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&gh_enemy_em27_activation_take(enemy,p,player)&&
     !gh_enemy_heat_exhaustion_post(enemy,p,player)&&gh_enemy_em27_critical_post(m->b.model)==critical);
   C(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&(word(p+0x548)>>16)==161&&
     word(p+0x17b4)==5&&word(p+0x16e8)==((stun||trial)?105:100)&&!memcmp(&start,&init->random,sizeof(start)));
   gh_game_mt expected=start;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==2375893700u);
   /* The draw at 208E84 precedes 208F44's positive-timer branch.
    * A running stun keeps both the original timer and its accumulator. */
   C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(stun?0:critical?36:12)&&
     word(p+0x17cc)==(stun?0x42ac0000u:0)&&!memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
   hit.phase=9;
   if(tick==60){
    m->original_call.release_previous=0;
    C(gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==9&&
      !gh_enemy_em27_activation_take(enemy,p,player)&&init->random.index==166);
    m->original_call.release_previous=1;
   }
   C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
     hit.impact.bank==(critical?0x58:0)&&hit.impact.index==(critical?0x12:0x40)&&
     hit.impact.heat_after_critical==critical&&!memcmp(&expected,&init->random,sizeof(expected)));
   C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(tick==60&&!trial){
    if(!mirror)C(!arena_critical_voice(enemy,disc,elf,elfBytes));
    put(p+0x104,0);stamp9_6b_sound_probe sounds={.pause=1};m->b.sound_context=&sounds;
    gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x2cba48);
    sounds.pause=0;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x26ef60&&
      word(p+0x2f4)==0x10101&&m->original_call.flags==2*mirror);
   }
  }
 }
 puts("PASS card Heat activation 138/13C and interrupted 5F0, SEQ100 at 60, ranks 1/2/5");
}
