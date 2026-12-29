/* Original default unarmed205 leaf:444784->265808 and444BD0->2672B0.
 * The actual idle C1 authenticates this newly recovered caller. */
/* Native EM24 shares both265808 and2672B0 with the escort. The
 * registered EM76/MD1 resource and issued own C1 survive the selector's
 * new action store; a new18 descriptor cannot authenticate itself. */
static int r700_em24_native_range_c1(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r700_em24_recovery_binding(&s->runtime.motion->b) || !positive_hp(p) || p[0x17c3] > 1 ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned side = 2u * p[0x17c3];
  if (!gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 0x42u, 1, 0) || m->step_stage ||
      m->sequence_stage || m->sequence_pending)
    return 0;
  /* The turn and sidestep paths both re-enter 262AA8 on their own
     * C1. A turn uses blend 5, not the idle blend 10. Keep the same
     * issued-row checks used by the caller, including the 2705D8 tail. */
  if (stage_turn_choice(s, p) || stage7_sidestep_choice_owner(s, p) || r202_escort_evade_choice(s, p) ||
      registered_walk_return_owner(s, p) ||
      (s->substate67_stage == MELEE_FOLLOWUP_STAGE && r702_em24_attack_pair(s, p)))
    return 1;
  if (completed_registered_motion_call(s, 0, 10, side) &&
      (bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568) || bound_recovery_row(s, 0x1578)) &&
      completed_interval_sample(m, p, 0))
    return 1;
  /* Both already restored paid front/get-up callers use this same
     * table, independently of their mutable next action byte. */
  if (gh_r700_em24_getup_row(m))
    return 1;
  return gh_r700_em0d_hurt_row(m) != 0;
}

static int r202_escort_choice_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  return r700_em24_native_range_c1(s,p) ||
         r202_escort_attack_choice(s, p) || r202_escort_evade_choice(s, p) ||
         r202_escort_turn_choice(s, p) || r202_escort_locomotion_choice(s, p) ||
         (em05_locomotion_owner(s, p) && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
          !half(p + 0x2f4) && !p[0x2f7] && completed_registered_motion_call(s, 0, 10, 0) &&
          (bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568)));
}
/* 12E568 publishes the canonical room handle in native PL00+690.
 * Resolve that current relation; never reinterpret its scalar as an address. */
static gh_actor_motion_status r202_escort_focus_002673bc(gh_enemy202_move*s,int*self)
{
 *self=0;if(s->player->size<0x694)return stop(s,0x2673bc,GH_ACTOR_MOTION_UNSUPPORTED);
 const uint32_t handle=word(s->player->bytes+0x690);if(!handle)return GH_ACTOR_MOTION_OK;
 const gh_enemy_entry*e=s->runtime.entry;const gh_player_target_bindings*b=&s->targets;
 if(b->pools!=e->b.pools||b->actors!=s->enemy->b.actors||b->player!=s->player||!b->resolve)
  return stop(s,0x2673bc,GH_ACTOR_MOTION_UNSUPPORTED);
 const gh_room_object_binding*binding=NULL;
 for(size_t i=0;i<b->pools->object_slots;i++)if(b->pools->objects[i].handle==handle){binding=b->pools->objects+i;break;}
 void*object=NULL;gh_title_player_view target={0};uint32_t pc=0;
 if(!binding||!binding->owner||!binding->object||gh_room_object_lookup(b->pools,handle,binding->kind,binding->owner,&object)||!object||object!=binding->object||
    b->resolve(b->context,handle,&target,&pc)||!target.bytes||target.size<0x300||
    half(target.bytes+0x2fe)<0x200||half(target.bytes+0x2fe)>=0x500||
    ((target.bytes==e->object.view.bytes)!=(handle==e->handle)))
  return stop(s,0x2673bc,GH_ACTOR_MOTION_UNSUPPORTED);
 if(handle==e->handle){
  if(binding->kind!=GH_ROOM_OBJECT_ENEMY||binding->owner!=e||object!=&e->object||target.size!=e->object.view.size||target.alias_f0!=e->object.view.alias_f0)
   return stop(s,0x2673bc,GH_ACTOR_MOTION_UNSUPPORTED);
  *self=1;
 }
 return GH_ACTOR_MOTION_OK;
}
/* REL0EC8 stamp4 is physical EM0B, runtime205. The original
 * 265808/2672B0 tables are shared with the escort; source admission
 * still requires its real unarmed own C1 and actual caller. */
static int r300_em05_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) || half(p + 0x640) != 4 || word(p + 0x564) != 0x205 ||
      !r300_home_equipment(s) || gh_enemy_timers_weapon_kind(&s->enemy->timers) || s->enemy->timers.loose ||
      word(p + 0x6ec) || word(p + 0x6f0) || p[0x2f7] || s->runtime.motion->step_stage ||
      s->runtime.motion->sequence_stage || s->runtime.motion->sequence_pending ||
      !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3)
    return bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568);
  if (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 188 && half(p + 0x2f4) == 0x500 &&
      p[0x2f6] == 1)
    return bound_recovery_row(s, 0x1568) && completed_interval_sample(s->runtime.motion, p, 0);
  if (s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 &&
      (half(p + 0x2f4) == 0x600 || !half(p + 0x2f4)))
    return bound_recovery_row(s, 0x1578) && completed_interval_sample(s->runtime.motion, p, 0);
  return 0;
}

static gh_actor_motion_status em05_attack_choice_00265808(gh_enemy202_move*s,uint8_t*p,
 float distance,float angle,unsigned heat,int*chosen)
{
 const int r300=r300_em05_choice_owner(s,p);
 if((!r202_escort_choice_owner(s,p)&&!r300)||!isfinite(distance)||distance<0||!isfinite(angle)||heat<1||heat>5)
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
  return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x2b:0x15,100,r300?30:0,chosen);
 }
 if(word(p+0x16e0)||distance<=6.25f||distance>=225.0f)return GH_ACTOR_MOTION_OK;
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 const uint32_t route=word(p+0x16d4);
 if((draw&1u)&&!(route&0x800u)){
  s->enemy->b.entry.init->random=random;put(p+0x16e0,30);return GH_ACTOR_MOTION_OK;
 }
 /* 267310 clears the route before the second far draw. Preserve
  * the already supported escort admission and its existing path. */
 if(r300)put(p+0x16d4,route&~0x800u);
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 /* 294A78 returns whether signed manager541 is nonzero. */
 if((draw&3u)&&distance>16.0f&&!s->enemy->b.entry.init->enemies[0x541]&&angle<number(0x3f060a92)){
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d4,route&~0x800u);
  return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x11:0xc,100,r300?30:0,chosen);
 }
 int self;gh_actor_motion_status status=r202_escort_focus_002673bc(s,&self);if(status)return status;
 if(self&&distance>16.0f&&distance<36.0f){
  if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d4,route&~0x800u);
  return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x29:0xd,100,r300?30:0,chosen);
 }
 s->enemy->b.entry.init->random=random;put(p+0x16d4,route&~0x800u);put(p+0x16e0,30);
 return GH_ACTOR_MOTION_OK;
}
