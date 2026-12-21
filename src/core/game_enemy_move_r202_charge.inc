static int r202_ai_owner(const gh_enemy202_move*,const uint8_t*);
static int r202_ai_choice_owner(const gh_enemy202_move*,const uint8_t*);
static int r202_charge_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
  !r202_ai_owner(s,p)||!gh_r202_charge_model(s->runtime.motion->b.model,&s->runtime.entry->object.view)||
  !positive_hp(p)||p[0x17c3]||word(p+0x6e4)||word(p+0x6e8)||word(p+0x708)||s->pending_ai_pc!=0x224090)return 0;
 const gh_actor_motion*m=s->runtime.motion;const unsigned phase=p[0x2f6],stage=s->substate67_stage;
 const int tail=stage>=5&&stage<=38;
 const int after=half(p+0x2f4)!=0x1a00&&(stage==234||stage==235||stage==243);
 if(!tail&&!after&&(half(p+0x2f4)!=0x1a00||p[0x2f7]||phase>5))return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(c->active&&!c->complete){const size_t row=phase==0?0x950:phase==2?0x95c:0x96c;const size_t seq=phase==0?0x958:phase==2?0x968:0x970;
  return (phase==0||phase==2||phase==4)&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,m,row,seq,0,phase?3:10,0,1);}
 if(!phase&&(!stage||stage==230))return r202_ai_choice_owner(s,p)||gh_actor_motion_bound_r202_recovery(m)||gh_r202_em50_row(m,0x19ac);
 const size_t row=phase<=2?0x950:phase<=4?0x95c:0x96c,seq=phase<=2?0x958:phase<=4?0x968:0x970;
 if(tail||after||stage==247){return gh_r202_charge_row(m,0x96c,0x970,3);}
 return completed_registered_motion_call(s,0,phase<=2?10:3,0)&&
  m->motion.offset==word(m->b.resource+row)&&m->sequence_offset==word(m->b.resource+seq);
}
static int r202_charge_return(const gh_enemy202_move*s,const uint8_t*p)
{ return s->pending_ai_pc==0x224090&&s->substate67_stage==247&&r202_charge_owner(s,p); }
