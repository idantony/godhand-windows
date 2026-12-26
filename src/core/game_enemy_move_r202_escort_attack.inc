/* 43715C->21C124: fixed205 punch, no selection MT. */
static int r202_escort_attack_pair(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r202_escort_owner(s,p)||!completed_registered_motion_call(s,0,10,0)||!bound_recovery_row(s,0x15dc)||word(p+0x5f4))return 0;
 for(unsigned off=0x1870;off<=0x1884;off+=0x14)if(word(p+off)||word(p+off+4)!=20||word(p+off+8)!=0x37||word(p+off+12)||half(p+off+16)!=0xff)return 0;
 return 1;
}
static int r202_escort_attack_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x21a538||!r202_escort_owner(s,p))return 0;
 const unsigned stage=s->substate67_stage;const gh_actor_motion_call*c=&s->substate67_motion;
 if(c->active&&!c->complete)return half(p+0x2f4)==0x1500&&!p[0x2f6]&&!p[0x2f7]&&s->reaction_resource_offset==0x15dc&&
  gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x15dc,0x15e0,0,10,0,1);
 if(r202_escort_attack_pair(s,p))return
  (stage>=5&&stage<=38)||(stage>=160&&stage<=169)||(half(p+0x2f4)==0x1500&&p[0x2f6]==1&&!p[0x2f7]);
 if((stage&&stage!=160)||half(p+0x2f4)!=0x1500||p[0x2f6]||p[0x2f7])return 0;
 return (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)||bound_recovery_row(s,0x1578)||r202_escort_turn_row(s,0x900)))||
  (completed_registered_motion_call(s,0,5,0)&&r202_escort_turn_row(s,0x800));
}
static int r202_escort_attack_end(const gh_enemy202_move*s,const uint8_t*p)
{ return s->substate67_stage==166&&s->state71_exit&&r202_escort_attack_owner(s,p); }
static int r202_escort_attack_choice(const gh_enemy202_move*s,const uint8_t*p)
{ return s->substate67_stage==169&&r202_escort_attack_owner(s,p); }

static int escort_combo_clip(const gh_enemy202_move*s,const uint8_t*p,int second)
{
 return (r202_escort_owner(s,p)||r203_em08_shared_owner(s,p)||
    (s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
     s->runtime.entry->object.view.bytes==p&&gh_r700_em24_recovery_binding(&s->runtime.motion->b)))&&
   gh_r202_escort_combo(s->runtime.motion->b.model,&s->runtime.entry->object.view,second);
}
