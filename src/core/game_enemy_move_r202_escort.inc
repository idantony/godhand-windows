/* R202's two authored cEm00/MD2 EM05 attendants. The appearance-zero
 * entry table uses1560/1564, not the generic98/9C pair. */
/* R203's actual app12 EM08 keeps em06.dat MD1, not the R202 MD2
 * entrant. Only the explicitly shared native2B/08 consumers use this owner. */
static int r203_em08_shared_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  return a && m == &a->motion.motion && s->runtime.entry == &a->entry && s->runtime.timers == &a->timers &&
         a->entry.object.view.bytes == p && gh_actor_motion_r203_em08_owner(&m->b) &&
         registered_motion(&s->runtime) && registered_own_motion_resource(s) && !p[0x17c3] &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !a->timers.held && !a->timers.loose &&
         !a->timers.room_weapon_handle && !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage;
}
static int r202_escort_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_actor*a=s->enemy;const gh_enemy_entry*e=a?&a->entry:NULL;
 const gh_actor_motion*m=s->runtime.motion;const gh_enemy_timers*t=s->runtime.timers;
 /* EM0C's wall entrant uses the same MD2 dispatch and C1 rows after
  * landing. Only share the authenticated post-landing moves. */
 if (e && e->b.work && e->b.work->room == 0x206)
   return (s->pending_ai_pc == 0x216078 || s->pending_ai_pc == 0x217560 || s->pending_ai_pc == 0x21a538 ||
           s->pending_ai_pc == 0x2289b8 || s->pending_ai_pc == 0x214de0) &&
          m == &a->motion.motion && t == &a->timers && e == s->runtime.entry && e->object.view.bytes == p &&
          m->b.model == &e->initialize.model.model && m->b.model->motion_owner == m &&
          gh_r202_escort_model(m->b.model, &e->object.view) && registered_motion(&s->runtime) &&
          registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && !p[0x17c3] &&
          positive_hp(p) && !word(p + 0x6ec) && !word(p + 0x6f0) && !t->held && !t->loose &&
          !t->room_weapon_handle && !t->room_weapon_factory && !t->room_weapon_stage &&
          !t->room_weapon_drop_stage;
 return e&&m==&a->motion.motion&&t==&a->timers&&e==s->runtime.entry&&e->object.view.bytes==p&&e->object.view.size>=0x186c&&
  gh_enemy203_is_r202_entry(&e->request,e->b.work->room)&&e->request.entry_number&&
  half(p+0x640)==e->request.entry_number&&word(p+0x2fc)>>16==0x203&&word(p+0x564)==0x205&&
  word(p+0x1644)==0x04000000u&&word(p+0x214)==0x4479c8&&word(p+0x1648)==0x205&&!word(p+0x164c)&&!p[0x1650]&&!p[0x17c3]&&positive_hp(p)&&
  !word(p+0x6ec)&&!word(p+0x6f0)&&!t->held&&!t->loose&&!t->room_weapon_handle&&
  !t->room_weapon_factory&&!t->room_weapon_stage&&!t->room_weapon_drop_stage&&registered_motion(&s->runtime)&&
  m->b.model==&e->initialize.model.model&&m->b.model->motion_owner==m&&e->initialize.model.occurrence==2&&
  gh_enemy_entry_model_has_registered_resource(m->b.model)&&m->b.resource_bytes==e->resource.file_extent&&
  !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
  !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}
static int r202_escort_entry_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x20fbb8&&s->substate67_stage==93&&word(p+0x2f4)==0x20100&&
  !p[0x1864]&&r202_escort_owner(s,p)&&completed_registered_motion_call(s,0,0,0)&&bound_recovery_row(s,0x1560);
}
/* 43AC5C->23BE70 / 43AEEC->23CCD0 select the same fixed17F8 pair,
 * with no motion-selection MT draw. The common23C344/23D138 bind releases C1. */
static int r202_escort_wait(const gh_enemy202_move*s,const uint8_t*p)
{
 /* 43AEEC points to 23CCD0. Both waits select 17F8/17FC directly
  * for dependency 205 and reach the same turn, sample and cue path. */
 const int after_hit=s->pending_ai_pc==0x23c620;
 if((!after_hit&&s->pending_ai_pc!=0x23b968)||!r202_escort_owner(s,p))return 0;
 const unsigned mode=after_hit?0x6c00:0x6b00;
 if(s->substate67_phase==0x6b&&((s->substate67_stage>=106&&s->substate67_stage<=109)||
    (s->substate67_stage>=5&&s->substate67_stage<=32)))return 1;
 if(half(p+0x2f4)!=mode||p[0x2f6]>1||p[0x2f7])return 0;
 return !p[0x2f6]||(completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x17f8));
}
static int r202_escort_wait_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_actor_motion*m=s->runtime.motion;
 return r202_escort_wait(s,p)&&s->substate67_stage==105&&p[0x2f6]==1&&!p[0x1864]&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x17f8)&&m->motion.frames&&
  card_attack_ended(m,p,m->motion.frames,0)&&!m->step_stage&&!m->sequence_stage&&!m->sequence_pending;
}
