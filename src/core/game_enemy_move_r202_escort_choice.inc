/* Original default unarmed205 leaf:444784->265808 and444BD0->2672B0.
 * The actual idle C1 authenticates this newly recovered caller. */
static int r202_escort_choice_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 return r202_escort_turn_choice(s,p)||r202_escort_locomotion_choice(s,p)||(r202_escort_owner(s,p)&&s->pending_ai_pc==0x211c08&&s->substate67_stage==46&&
  !half(p+0x2f4)&&!p[0x2f7]&&completed_registered_motion_call(s,0,10,0)&&
  (bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)));
}
static gh_actor_motion_status em05_attack_choice_00265808(gh_enemy202_move*s,uint8_t*p,
 float distance,float angle,unsigned heat,int*chosen)
{
 if(!r202_escort_choice_owner(s,p)||!isfinite(distance)||distance<0||!isfinite(angle)||heat<1||heat>5)
  return stop(s,0x265808,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_game_mt random=s->enemy->b.entry.init->random;uint32_t draw;
 if(distance<(heat<2?4.0f:6.25f)){
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!(draw&3u)){
   s->enemy->b.entry.init->random=random;enemy_decision(p,0,0xa,1);*chosen=1;return GH_ACTOR_MOTION_OK;
  }
  /* 2658C0's optional left object virtual remains an explicit dependency. */
  if(word(p+0x700))return stop(s,0x1d0b08,GH_ACTOR_MOTION_UNSUPPORTED);
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x2b:0x15,100,0,chosen);
 }
 if(word(p+0x16e0)||distance<=6.25f||distance>=225.0f)return GH_ACTOR_MOTION_OK;
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 const uint32_t route=word(p+0x16d4);
 if((draw&1u)&&!(route&0x800u)){
  s->enemy->b.entry.init->random=random;put(p+0x16e0,30);return GH_ACTOR_MOTION_OK;
 }
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 /* 294A78 returns whether signed manager541 is nonzero. */
 if((draw&3u)&&distance>16.0f&&!s->enemy->b.entry.init->enemies[0x541]&&angle<number(0x3f060a92)){
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d4,route&~0x800u);
  return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x11:0xc,100,0,chosen);
 }
 /* Original compares PL00+690 with this actor. A NULL target is known
  * unequal; a nonzero guest/token needs its typed relation, never a cast. */
 if(s->player->size<0x694||word(s->player->bytes+0x690))return stop(s,0x2673bc,GH_ACTOR_MOTION_UNSUPPORTED);
 s->enemy->b.entry.init->random=random;put(p+0x16d4,route&~0x800u);put(p+0x16e0,30);
 return GH_ACTOR_MOTION_OK;
}
