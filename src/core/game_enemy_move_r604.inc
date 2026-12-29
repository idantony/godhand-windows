#include "game_actor_motion_r607_lighter.h"
/* REL4A0's inline Zippo holder retains its genuine EM42 MD0, while
 * runtime201 selects the original default C0,104,10C directory rows. */
static int r607_lighter_wall_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r607_lighter_resource(&s->runtime.motion->b) &&
         registered_stage6_owner(s, p) && registered_own_motion_resource(s) && positive_hp(p) &&
         !p[0x2f7] && !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->loose &&
         /* 24BB68 does not test the old supplied weapon. The same original
   * inline actor can reach its C0 wall ray after losing the Zippo. The
   * stage6 certificate above still rejects unresolved/foreign equipment. */
         (!gh_enemy_timers_weapon_kind(s->runtime.timers) ||
          gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x3b7);
}
/*219360..219394 first substitutes4B8 for an attached right hand,
 * then specifically selects4F4 for OM3B7. The native typed hand must
 * drive the same override; it cannot be reduced to a held boolean. */
static unsigned r607_lighter_goto_row(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r607_lighter_wall_owner(s, p))
    return 0;
  return gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x3b7 ? 0x4f4 : 0xc0;
}
static int r607_lighter_walk_wall_jump(const gh_enemy202_move *s, const uint8_t *p)
{
  /* A 213710 approach and a 218C48 scripted walk issue the same wall
   * query after the live 4F4/C0 sample. Only the latter owns a goto timer. */
  if (s->pending_ai_pc == 0x213710 && s->substate67_stage == 80 && word(p + 0x2f4) == 0x10600u)
    return r607_lighter_wall_owner(s, p) && completed_registered_motion_call(s, 0, 10, 0) &&
           bound_recovery_row(s, r607_lighter_goto_row(s, p));
  const float timer = number(word(p + 0x16c0));
  return s->pending_ai_pc == 0x218c48 && s->substate67_stage == 100 && word(p + 0x2f4) == 0x11300u &&
         word(p + 0x16c4) == 2 && isfinite(timer) && timer > 0 && timer <= number(0x497423feu) &&
         r607_lighter_wall_owner(s, p) && completed_registered_motion_call(s, 0, 10, 0) &&
         bound_recovery_row(s, r607_lighter_goto_row(s, p));
}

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
/* Original24BB68 and tables43C240/43C420 share 21A/21C's shield
 * jump rows. The caller must still own its actual native EMS and366. */
static int shield_wall_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_boot_work *w = e->b.work;
  const gh_enemy_timers *t = s->runtime.timers;
  if (!w || (w->room != 0x203 && w->room != 0x206 && w->room != 0x400) ||
      (e->request.dependency_kind != 0x21a && e->request.dependency_kind != 0x21c) ||
      word(p + 0x564) != e->request.dependency_kind || !positive_hp(p) || p[0x17c3] || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || t->loose || t->room_weapon_factory || t->room_weapon_handle ||
      t->room_weapon_stage || t->room_weapon_drop_stage)
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(t);
  gh_object_view resource;
  return gh_enemy_entry_model_requests_weapon(s->runtime.motion->b.model, 0x366) &&
         gh_registered_equipment_owner(e, held, 0x366) &&
         gh_registered_equipment_resource(held->weapon, &resource);
}
static int shield_walk_wall_jump(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->pending_ai_pc == 0x218c48 && s->substate67_stage == 100 && word(p + 0x2f4) == 0x11300 &&
         word(p + 0x16c4) == 2 && number(word(p + 0x16c0)) > 0 && shield_wall_owner(s, p) &&
         completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x10c0);
}
static unsigned r206_jump74_row(const gh_enemy202_move *, const uint8_t *);
static size_t airborne_wait_row(const gh_enemy202_move *, const uint8_t *);

/* 43C240 and 43C420 select the drop and landing pairs. Waiting
 * actors retain their last idle pair until the first drop bind. */
/* 43C240 / 43C420 both use the live dependency after TXE, with
 * consecutive takeoff and landing pairs in the EM42 directory. */
static unsigned em42_jump75_row(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!em42_walk_row(s, p)&&!gh_r600_reinforcement_binding(&s->runtime.motion->b)&&
      !r607_lighter_wall_owner(s,p))
    return 0;
  switch (word(p + 0x564)) {
  case 0x206:
    return 0x15bc;
  case 0x21a:
  case 0x22c:
  case 0x24d:
    return 0x110c;
  case 0x201:
  case 0x228:
  case 0x242:
  case 0x243:
    return 0x104;
  default:
    return 0;
  }
}

/* 24BB68 interrupts a live 218C48 call. Its original walk pair remains
 * bound until 240548 opens the fall, including the split sequence rows. */
static int r501_deck_actor(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->enemy && s->runtime.motion == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x501 &&
         s->runtime.entry->object.view.bytes == p && gh_r501_deck_native_binding(&s->runtime.motion->b) &&
         registered_stage6_owner(s,p) && !gh_enemy_timers_room_weapon(s->runtime.timers);
}
static int r501_deck_walk_bound(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  unsigned seq = 0;
  const unsigned row=gh_r501_deck_native_binding(&m->b)&&registered_stage6_owner(s,p)?gh_r501_deck_walk_row(&m->b,&seq):0;
  return row && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         m->motion.offset == word(m->b.resource + row) && m->sequence_offset == word(m->b.resource + seq);
}
static int wall_jump75_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x240548 || half(p + 0x2f4) != 0x7500 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  /* The held OM3B7 does not change 240548's default dependency201
   * rows. Prove the incoming C0 call, both issued jump calls and each
   * completed phase against the same registered native resource. */
  if (gh_enemy_r204_3b7_movement_model(s->runtime.motion->b.model)) {
    if (!s->enemy || s->runtime.entry != &s->enemy->entry ||
        s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
        s->runtime.entry->object.view.bytes != p)
      return 0;
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active &&
        ((!p[0x2f6] && s->substate67_stage == 60) || (p[0x2f6] == 2 && s->substate67_stage == 67))) {
      const unsigned row = p[0x2f6] ? 0x10c : 0x104;
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row,
                                                        row + 4, 0, 3, 0, 1);
    }
    if (!p[0x2f6])
      return completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x4f4);
    return completed_registered_motion_call(s, 0, 3, 0) &&
           bound_recovery_row(s, p[0x2f6] == 3 ? 0x10c : 0x104);
  }
  if (r607_lighter_wall_owner(s, p)) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active &&
        ((!p[0x2f6] && s->substate67_stage == 60) || (p[0x2f6] == 2 && s->substate67_stage == 67))) {
      const unsigned row = p[0x2f6] ? 0x10c : 0x104;
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row,
                                                        row + 4, 0, 3, 0, 1);
    }
    if (!p[0x2f6])
      return word(p + 0x16c4) == 2 && completed_registered_motion_call(s, 0, 10, 0) &&
             bound_recovery_row(s, r607_lighter_goto_row(s, p));
    return completed_registered_motion_call(s, 0, 3, 0) &&
           bound_recovery_row(s, p[0x2f6] == 3 ? 0x10c : 0x104);
  }
  const unsigned deck = r501_deck_actor(s, p) ? gh_r501_deck_jump_row(&s->runtime.motion->b) : 0;
  if (deck) {
    const unsigned flip = 2u * p[0x17c3];
    const gh_actor_motion_call *jump = &s->substate67_motion;
    if (jump->active &&
        ((!p[0x2f6] && s->substate67_stage == 60) || (p[0x2f6] == 2 && s->substate67_stage == 67))) {
      const unsigned row = deck + (p[0x2f6] ? 8 : 0);
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, jump, s->runtime.motion, row,
                                                        row + 4, 0, 3, flip, 1);
    }
    if (!p[0x2f6])
      return r501_deck_walk_bound(s, p);
    return completed_registered_motion_call(s, 0, 3, flip) &&
           bound_recovery_row(s, deck + (p[0x2f6] == 3 ? 8 : 0));
  }
  const size_t idle = airborne_wait_row(s, p);
  const int em01=word(p+0x564)==0x201&&r206_initial_owner(s,p)&&positive_hp(p);
  const unsigned em42=em42_jump75_row(s,p);
  if (!em42 && !idle && !em01 && !shield_wall_owner(s, p))
    return 0;
  const unsigned dep = word(p + 0x564);
  const size_t base = em42?em42:dep == 0x205 ? 0x15bc : (em01||dep == 0x240) ? 0x104 : 0x110c;
  const unsigned flags = p[0x17c3] ? 2 : 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active &&
      ((!p[0x2f6] && s->substate67_stage == 60) || (p[0x2f6] == 2 && s->substate67_stage == 67))) {
    const size_t row = base + (p[0x2f6] ? 8 : 0);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 3, flags, 1);
  }
  /* R60024BB68 enters75 from the actual B0/C0 or10B0/10C0
   * locomotion call; no other old C1 is an entrance capability. */
  if (em42 && !p[0x2f6] && gh_r600_reinforcement_binding(&s->runtime.motion->b))
    return completed_registered_motion_call(s, 0, 10, 0) &&
           (bound_recovery_row(s, gh_enemy_stride_row(dep, 0x500)) ||
            bound_recovery_row(s, gh_enemy_stride_row(dep, 0x600)) ||
            /* The same real wall ray also interrupts211C08's home C1. */
            r600_idle_wall_motion(s,p));
  if(em42&&!p[0x2f6])
    return completed_registered_motion_call(s,0,10,0)&&
        (bound_recovery_row(s,em42_walk_row(s,p)+16)||
         (em42_walk_row(s,p)==0x10b0&&bound_recovery_row(s,0x10b0)));
  /* The same 24BB68 wall ray interrupts both 2130C8 (1568) and
   * 213710 (1578). 240548 still consumes the previous released C1. */
  if (!p[0x2f6] && dep == 0x205 && r206_landed_em05(s, p) &&
      completed_registered_motion_call(s, 0, 10, 0) &&
      (bound_recovery_row(s, 0x1568) || bound_recovery_row(s, 0x1578)))
    return 1;
  if (!p[0x2f6])
    return completed_registered_motion_call(s, 0, idle ? 0 : 10, flags) &&
           bound_recovery_row(s, idle ? idle : em01 ? 0xc0 : 0x10c0);
  return completed_registered_motion_call(s, 0, 3, flags) &&
         bound_recovery_row(s, base + (p[0x2f6] == 3 ? 8 : 0));
}

static int r604_walk_wall_jump(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x218c48&&s->substate67_stage==100&&word(p+0x2f4)==0x11300u&&
  r604_mode2_walk_owner(s,p)&&number(word(p+0x16c0))>0&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
}
/* Original2405DC subtracts205;204 takes default240604:104/108,
 * then the default landing at240974:10C/110, both start0/mix3/flags0. */
static int r604_jump75_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x240548||half(p+0x2f4)!=0x7500||p[0x2f6]>3||p[0x2f7]||
    !r604_mode2_walk_owner(s,p))return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(c->active&&((!p[0x2f6]&&s->substate67_stage==60&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x104,0x108,0,3,0,1))||
    (p[0x2f6]==2&&s->substate67_stage==67&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x10c,0x110,0,3,0,1))))return 1;
 if(!p[0x2f6])return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
 return completed_registered_motion_call(s,0,3,0)&&
  bound_recovery_row(s,p[0x2f6]==3?0x10c:0x104);
}
/* Authenticate the landing dust against both the live C1 and its
 * authored queue record. The EM0C wall jump uses frame 5. */
static int r300_carrier_jump(const gh_enemy202_move *,const uint8_t *);
static int jump_landing_root(const gh_enemy202_move*s,const uint8_t*p)
{
  if (s->substate67_stage != 9 || half(p + 0x3ae) != 1)
    return 0;
  unsigned frame = 0;
  if (word(p + 0x2f4) == 0x57400u) {
    const unsigned row = r206_jump74_row(s, p);
    if (!row || !completed_registered_motion_call(s, 0, 3, 0) || !bound_recovery_row(s, row + 24))
      return 0;
    frame = row == 0x874 ? 5 : 0;
  } else {
    if (word(p + 0x2f4) != 0x37500u)
      return 0;
    if (s->pending_ai_pc==0x240548&&gh_r302_reinforcement_landing_record(s->runtime.motion))
      frame = 0;
    else if(gh_r403_em06_landing_record(s->runtime.motion))
      frame=word(p+0x564)==0x20b?5:0;
    else if (r202_jump75_owner(s, p))
      frame = 1;
    else if (gh_r301_em0c_jump_row(s->runtime.motion)==0xd68 && registered_stage6_owner(s,p))
      frame = 0; /* EM70 D68: authored58:2/part0/flags1 at frame zero. */
    else if (!r300_carrier_jump(s,p) && !wall_jump75_owner(s, p) && !r604_jump75_owner(s, p) && !r203_jump75_owner(s, p))
      return 0;
  }
 const gh_actor_motion*m=s->runtime.motion;const uint8_t*r=m->b.resource;
 const size_t seq=m->sequence_offset,n=m->b.resource_bytes;
 if(m->sequence_time!=frame||seq>n||n-seq<0x20||memcmp(r+seq,"SEQ",4)||
    r[seq+0x1c]!=1||half(r+seq+0x16)!=1)return 0;
 const size_t at=half(r+seq+0x14);if(at>n-seq||n-seq-at<12)return 0;
 const uint8_t*record=r+seq+at,*queued=p+0x3b0;
 return word(record)==UINT32_MAX&&half(record+4)==frame&&!record[6]&&record[7]==0x58&&
  record[8]==2&&!record[9]&&record[10]==1&&!record[11]&&
  queued[0]==0x58&&queued[1]==2&&word(queued+4)==UINT32_MAX&&!queued[8]&&queued[9]==1;
}
/* Original240A9C..240AD0 draws landing delay once before2705D8.
 * The still-positive scripted timer uses the same270668 state13 branch. */
static int r604_jump_goto_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_actor_motion*m=s->runtime.motion;const float timer=number(word(p+0x16c0));
 const float delay=number(word(p+0x16e4));
 return s->substate67_stage==70&&word(p+0x2f4)==0x37500u&&r604_jump75_owner(s,p)&&
  bound_recovery_row(s,0x10c)&&m->motion.frames&&card_attack_ended(m,p,m->motion.frames,0)&&
  isfinite(timer)&&timer>0&&timer<=number(0x497423feu)&&isfinite(delay)&&delay>=150&&delay<300;
}

/*219EC0..219F30: the real near-player mask7 ray cleared16C0 before
 * reaching2705D8. Retain the issued ownC0/C4, not a generic state permit. */
static int r604_near_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const float distance=number(word(p+0x618));
 return s->pending_ai_pc==0x218c48&&s->substate67_stage==102&&word(p+0x2f4)==0x11300u&&
  r604_mode2_walk_owner(s,p)&&!word(p+0x16c0)&&(word(p+0x16d0)&2u)&&
  (word(p+0x16d4)&1u)&&isfinite(distance)&&distance>=0&&distance<25&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
}
/*434C78/434E78/435078 select98/9C andB0/B4 for204. Validate
 * both complete and paused C1 operations on the canonical resource. */
static int r604_idle_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x211c08||!r604_mode2_walk_owner(s,p)||word(p+0x16c0))return 0;
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0));
 if(half(p+0x2f4)||p[0x2f6]>3||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 const size_t row=p[0x2f6]>=2?0xb0:0x98;
 if(c->active&&((p[0x2f6]==0&&s->substate67_stage==40)||(p[0x2f6]==2&&s->substate67_stage==47))&&
    gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,row,row+4,0,10,0,1))return 1;
 if(!p[0x2f6]&&completed_registered_motion_call(s,0,5,0)&&
    (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4))&&s->runtime.motion->motion.frames&&
    card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0))return 1;
 if(!completed_registered_motion_call(s,0,10,0))return 0;
 if(p[0x2f6]&1)return bound_recovery_row(s,row);
 return bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0)||(!p[0x2f6]&&bound_recovery_row(s,0xc0));
}
/*213198 selectsB0/B4 for204's slow approach. Reuse the existing
 * unarmed bind/timer/turn/root/near-range implementation. */
static int r604_creep_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x2130c8||!r604_mode2_walk_owner(s,p)||word(p+0x16c0))return 0;
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xb0);
 if(half(p+0x2f4)!=0x500||p[0x2f6]>1||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(!p[0x2f6]){
  if(s->substate67_stage==180&&c->active&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xb0,0xb4,0,10,0,1))return 1;
  return completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0));
 }
 return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xb0);
}

/*435950/435B50 selectE4/E8 orDC/E0 for204;2146C0 issues
 * start0/blend5/flags0/release1. Keep the real chooser and ended return. */
static int r604_turn_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x214298||!r604_mode2_walk_owner(s,p)||word(p+0x16c0)||p[0x2f7]>1)return 0;
 const int turn=bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4);
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,5,0)&&turn;
 if(half(p+0x2f4)==0x800&&!p[0x2f6]){
  const gh_actor_motion_call*c=&s->substate67_motion;
  if(s->substate67_stage==54&&c->active&&
     (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xdc,0xe0,0,5,0,1)||
      gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xe4,0xe8,0,5,0,1)))return 1;
  return (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0)))||
   (completed_registered_motion_call(s,0,5,0)&&turn);
 }
 return ((half(p+0x2f4)==0x800&&p[0x2f6]==1)||
  (!word(p+0x2f4)&&s->substate67_stage>=57&&s->substate67_stage<=59))&&
  completed_registered_motion_call(s,0,5,0)&&turn;
}
static int r604_turn_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->substate67_stage==60&&half(p+0x2f4)==0x800&&p[0x2f6]==1&&
  r604_turn_owner(s,p)&&s->runtime.motion->motion.frames&&
  card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0);
}

/* Original219E94..219F30 reaches2705D8 after the actual scripted
 * destination is within1unit inXZ andY. The real C0/C4 remains bound. */
static int r604_arrival_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x218c48||s->substate67_stage!=104||word(p+0x2f4)!=0x11300u||
    !r604_mode2_walk_owner(s,p)||word(p+0x16c0)||!(word(p+0x16d4)&1u)||
    !completed_registered_motion_call(s,0,10,0)||!bound_recovery_row(s,0xc0))return 0;
 float actor[3],home[3];if(!position(&s->runtime.entry->object.view,actor))return 0;
 memcpy(home,p+0x16b0,12);for(unsigned i=0;i<3;i++)if(!isfinite(home[i]))return 0;
 fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return 0;
 const int arrived=distance_xz(home,actor)<1.0f&&ordered_abs(sub(home[1],actor[1]))<1.0f;
 if(fesetenv(&env))return 0;return arrived;
}
