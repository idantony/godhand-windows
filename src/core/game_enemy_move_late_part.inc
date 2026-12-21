int gh_enemy_late_boss_part_source(const gh_actor_model*m,const gh_effect_create_call*c,
 const gh_effect_create_request*q,unsigned part)
{
 if(!m||!c||!q||!m->enemy_entry||!m->enemy_entry->reaction_move)return 0;
 const gh_enemy202_move*s=m->enemy_entry->reaction_move;const uint8_t*r=gh_late_boss_part_record(m);
 return r&&s->enemy&&s->runtime.entry==m->enemy_entry&&s->runtime.motion==m->motion_owner&&
  s->runtime.motion==&s->enemy->motion.motion&&s->runtime.entry==&s->enemy->entry&&
  c==&s->death_effect_create&&!s->death_effect_cursor&&q->actor==&s->runtime.entry->object.view&&
  q->bank==r[7]&&q->index==r[8]&&q->mode==(r[9]==255?(int32_t)word(r):-1)&&q->selector==-1&&part==r[9];
}
static gh_actor_motion_status advance_late_boss_part_effect(gh_enemy202_move*s)
{
 const gh_actor_model*m=s->runtime.motion->b.model;const uint8_t*r=gh_late_boss_part_record(m);
 if(!r||s->death_effect_cursor>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->death_effect_cursor==1)return GH_ACTOR_MOTION_OK;
 gh_enemy_entry*e=s->runtime.entry;gh_effect_create_call*c=&s->death_effect_create;
 if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x306900,GH_ACTOR_MOTION_BUSY);
 gh_effect_create_bindings b=s->impact_bindings;b.model=m;
 const gh_effect_create_request q={r[7],r[8],&e->object.view,(int32_t)word(r),-1};
 e->reaction_move=s;
 gh_effect_status result=GH_EFFECT_OK;
 if(!c->active||c->complete){
  if(r[9]!=255)result=gh_effect_create_late_boss_part_00306900(c,&q,m,r[9]);
  else{result=gh_effect_create_begin(c,&q);if(!result){c->configuration_model=m;c->configuration_nested_scale=word(e->object.view.bytes+0x114);}}
 }
 if(!result)result=gh_game_effect_create_00306528(c,&b);
 e->reaction_move=NULL;
 if(result||!c->complete)return stop(s,c->frontier?c->frontier:0x306900,
  result==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
 s->death_effect_cursor=1;return GH_ACTOR_MOTION_OK;
}
