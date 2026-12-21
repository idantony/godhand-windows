/* R604225/204: real registered unarmed owner and its own file/epoch.
 * Original204 uses the common positive16C0 branch270668 and C0/C4 walk.
 * No combat, borrowed weapon or generic room admission is inferred. */
static int r604_active_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_entry*e=s->runtime.entry;const gh_actor_motion*m=s->runtime.motion;
 return e&&m&&s->enemy&&e==&s->enemy->entry&&m==&s->enemy->motion.motion&&
  gh_enemy225_is_r604_entry(&e->request,e->b.work->room)&&
  e->object.view.bytes==p&&word(p+0x564)==0x204&&!p[0x1650]&&!p[0x17c3]&&positive_hp(p)&&
  registered_motion(&s->runtime)&&m->b.model==&e->initialize.model.model&&
  gh_enemy_entry_model_has_registered_resource(m->b.model)&&
  m->b.resource==e->resource.bytes&&m->b.resource_bytes==e->resource.file_extent&&
  !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_snapshot_known&&
  !gh_enemy_timers_weapon_kind(&s->enemy->timers)&&!s->enemy->timers.held&&
  !s->enemy->timers.room_weapon_factory&&!s->enemy->timers.room_weapon_handle&&
  !s->enemy->timers.room_weapon_stage&&!word(p+0x6ec);
}
/* 210998..210A48 already consumed the single entry irand. Its old98/9C
 * invocation remains current when270668 selects13 for a positive timer. */
static int r604_entry_goto_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const float timer=number(word(p+0x16c0));
 return s->pending_ai_pc==0x20fbb8&&s->substate67_stage==93&&word(p+0x2f4)==0x20100u&&
  word(p+0x16c4)==2&&isfinite(timer)&&timer>0&&timer<=number(0x497423feu)&&
  (word(p+0x16d4)&0x1000u)&&r604_active_owner(s,p)&&
  completed_registered_motion_call(s,0,0,0)&&bound_recovery_row(s,0x98);
}
/* Original436690[2]->218D04,4366E0[204-202]->218D30: C0/C4.
 * The shared walk gate below retains phase and issued-call validation. */
static int r604_mode2_walk_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 return word(p+0x16c4)==2&&(word(p+0x16d4)&0x1000u)&&r604_active_owner(s,p);
}
/* 24BB68 has no archetype exclusion after the true attr20 hit. Recover
 * its shared75 choice only from this issued C0/C4 R604 mode2 walk. */
static int r604_walk_wall_jump(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x218c48&&s->substate67_stage==100&&word(p+0x2f4)==0x11300u&&
  r604_mode2_walk_owner(s,p)&&number(word(p+0x16c0))>0&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
}
