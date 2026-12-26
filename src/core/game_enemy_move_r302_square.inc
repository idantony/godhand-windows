/* 43DC88 ->24C62C: one bit0 draw, EM52's own two MD0 rows, then
 * the common24CB40/24CD6C/2705D8 continuation. Never reuse251's +23 cue. */
static int r302_square_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 if(!s->enemy||e!=&s->enemy->entry||m!=&s->enemy->motion.motion||!registered_r302_em52_owner(&s->runtime)||
  !gh_r302_square_binding(&m->b)||m->b.model->root.bytes!=p||
  (s->pending_ai_pc&&s->pending_ai_pc!=0x24c3c8&&s->pending_ai_pc!=0x24da80))return 0;
 const unsigned mode=half(p+0x2f4),phase=p[0x2f6];
 const unsigned power=word(p+0x17b4),expected=power==6?0x101u:1u;
 if((mode!=expected||phase>1)&&!(mode==0&&s->state1_phase>=17))return 0;
 if(s->state1_phase==7&&s->substate67_motion.active&&!s->substate67_motion.complete){
  for(unsigned row=power==6?0x1248u:0x1238u;row<=(power==6?0x1250u:0x1240u);row+=8)
   if(gh_actor_motion_matches_pending_enemy_call(e,&s->substate67_motion,m,row,row+4,0,2,0,1))return 1;
  return 0;
 }
 if(phase||s->state1_phase>=8)return gh_actor_motion_bound_front_hit(m);
 return registered_motion(&s->runtime)&&!invalid_registered_motion_witness(s)&&m->bound&&m->complete&&m->sequence_valid&&
  completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x24f4)||registered_r302_em52_attack_pair(s,p));
}
int gh_enemy_r302_square_sound_request(const gh_actor_model *model,const gh_motion_sound_request *q)
{
 const gh_enemy_entry *e=model?model->enemy_entry:NULL;const gh_enemy202_move *s=e?e->reaction_move:NULL;
 if(!s||!q||!s->enemy||e!=&s->enemy->entry||model!=&e->initialize.model.model||s->runtime.motion!=model->motion_owner||
  q!=&s->reaction_sound||q->model!=model||q->actor!=&e->object.view||q->other_actor||q->part||q->bank!=1||
  q->program!=(int16_t)half(e->object.view.bytes+0x424)||q->argument7||q->argument8||q->sequence_owner||
  q->sequence_record_index||q->sequence_surface||memcmp(q->sequence_record,(uint8_t[12]){0},12))return 0;
 return s->dispatch_pc==0x24c0f0&&(s->pending_ai_pc==0x24c3c8||s->pending_ai_pc==0x24da80)&&s->state1_phase==8&&r302_square_reaction(s,e->object.view.bytes);
}
int gh_enemy_r400_square_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && q == &s->reaction_sound && m == &e->initialize.model.model &&
         s->runtime.motion == m->motion_owner && q->model == m && q->actor == &e->object.view &&
         !q->other_actor && !q->part && q->bank == 1 && !q->program && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (uint8_t[12]){0}, 12) && s->dispatch_pc == 0x24c0f0 &&
         (s->pending_ai_pc == 0x24c3c8 || s->pending_ai_pc == 0x24da80) && s->state1_phase == 8 &&
         r400_square_reaction(s, e->object.view.bytes);
}
static gh_actor_motion_status registered_front_hit_sound(gh_enemy202_move *s,
                                                         const gh_motion_sound_request *request,
                                                         uint32_t *handle, uint32_t *pc)
{
 gh_actor_motion *m=s->runtime.motion;
 if(!m||!m->b.sound||(!r302_square_reaction(s,m->b.model->root.bytes)&&!r400_square_reaction(s,m->b.model->root.bytes))||s->runtime.entry->reaction_move)
  return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
 s->reaction_sound=*request;s->runtime.entry->reaction_move=s;
 gh_actor_motion_status status=m->b.sound(m->b.sound_context,&s->reaction_sound,handle,pc);
 s->runtime.entry->reaction_move=NULL;return status;
}
