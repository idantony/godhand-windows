/* R206's genuine EM0C/EM1A placements own a left-hand366. The
 * original right-hand+6EC test remains empty in all recovered calls. */
static int r206_shield_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_entry*e=s->runtime.entry;const gh_enemy_timers*t=s->runtime.timers;
 if(!s->enemy||!e||!t||e->object.view.bytes!=p||e->object.view.size<0x1869||!e->b.work||e->b.work->room!=0x206||
  e->request.object_kind!=0x20c||e->request.dependency_kind!=0x21a||e->request.appearance||
  !gh_enemy_stage2_is_cem00_entry(&e->request,0x206)||word(p+0x564)!=0x21a||
  half(p+0x640)!=e->request.entry_number||p[0x1650]||p[0x17c3]||!positive_hp(p)||
  word(p+0x6ec)||word(p+0x6f0)||t->loose||t->room_weapon_handle||t->room_weapon_factory||
  t->room_weapon_stage||t->room_weapon_drop_stage||!registered_motion(&s->runtime)||!registered_own_motion_resource(s))return 0;
 const gh_enemy_weapon_init*held=gh_enemy_timers_held_weapon(t);gh_object_view resource;
 return gh_enemy_entry_model_requests_weapon(s->runtime.motion->b.model,0x366)&&
  gh_registered_equipment_owner(e,held,0x366)&&gh_registered_equipment_resource(held->weapon,&resource);
}
/* 433240->20FCE8 binds10A8/10AC;2109C8 consumes its one draw before
 * 210A48. 436740->218E00 binds10C0/10C4 for mode2, and219F2C returns
 * the moving/arrived call to the same chooser without another entry draw. */
static int registered_r206_entry_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r206_shield_owner(s,p))return 0;
 if(s->pending_ai_pc==0x20fbb8)return s->substate67_stage==93&&word(p+0x2f4)==0x20100&&
  registered_motion_invocation(s,0,0,0,1,1)&&bound_recovery_row(s,0x10a8);
 if(s->pending_ai_pc==0x214298)return s->substate67_stage==60&&
  (word(p+0x2f4)==0x10800||word(p+0x2f4)==0x1010800)&&
  registered_motion_invocation(s,0,5,0,1,1)&&(bound_recovery_row(s,0x85c)||bound_recovery_row(s,0x864));
 return s->pending_ai_pc==0x218c48&&(s->substate67_stage==102||s->substate67_stage==104)&&
  word(p+0x16c4)==2&&word(p+0x2f4)==0x11300&&
  registered_motion_invocation(s,0,10,0,1,1)&&bound_recovery_row(s,0x10c0);
}
static int registered_r206_walk_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r206_shield_owner(s,p)||word(p+0x16c4)!=2)return 0;
 if(s->substate67_stage>=95||p[0x2f6]==1)return
  registered_motion_invocation(s,0,10,0,1,1)&&bound_recovery_row(s,0x10c0);
 return word(p+0x2f4)==0x1300;
}
/* Mode2's95 turn issue uses the same unarmed21A table as R200. */
static int registered_r206_turn_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r206_shield_owner(s,p)||word(p+0x16c4)!=2)return 0;
 if(s->substate67_stage>=55||p[0x2f6]==1)return
  registered_motion_invocation(s,0,5,0,1,1)&&(bound_recovery_row(s,0x85c)||bound_recovery_row(s,0x864));
 return word(p+0x2f4)==0x1000800&&registered_motion_invocation(s,0,10,0,1,1)&&bound_recovery_row(s,0x10c0);
}
