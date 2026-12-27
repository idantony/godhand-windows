/*4362DC[274]->215070 and4364E0[274]->215780: the original
 * EL70-family D08 evade has a six-tick start and no exit MT draw. */
static int r603_d08_evade_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x214de0 || !gh_r603_attack_owner(&s->runtime.motion->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || p[0x17c3] ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x700) ||
      word(p + 0x704) || word(p + 0x708))
    return 0;
  const unsigned stage = s->substate67_stage;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const uint32_t start = p[0x2f7] ? 0 : 0x40c00000u;
  if (c->active && !c->complete)
    return half(p + 0x2f4) == 0xa00 && !p[0x2f6] && p[0x2f7] <= 1 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0xd08, 0xd0c,
                                                      start, 3, 0x40, 1);
  if ((!s->runtime.motion->start_frame_bits || s->runtime.motion->start_frame_bits == 0x40c00000u) &&
      completed_registered_motion_call(s, s->runtime.motion->start_frame_bits, 3, 0x40) &&
      bound_recovery_row(s, 0xd08))
    return (stage >= 240 && stage <= 247) || (stage >= 5 && stage <= 32) ||
           (half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
            s->runtime.motion->start_frame_bits == start);
  if ((stage && stage != 240) || half(p + 0x2f4) != 0xa00 || p[0x2f6] || p[0x2f7] > 1)
    return 0;
  return (completed_registered_motion_call(s, 0, 10, 0) &&
          (bound_recovery_row(s, 0xcf8) || bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20))) ||
         (completed_registered_motion_call(s, 0, 5, 0) &&
          (bound_recovery_row(s, 0xd40) || bound_recovery_row(s, 0xd48)));
}
/*436120[20F-205]->215070 and436310[20F-200]->215780. */
static int r700_em0f_d08_evade_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x214de0 || !s->runtime.motion ||
      (!gh_r700_wave_walk_binding(&s->runtime.motion->b)&&
       !gh_r201_solo_unarmed_resource(&s->runtime.motion->b))||
    (word(p+0x564)!=0x20f&&word(p+0x564)!=0x226)||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || !registered_own_motion_resource(s) || p[0x17c3] > 1 ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || word(p + 0x700) || word(p + 0x704) || !positive_hp(p))
    return 0;
  const unsigned stage = s->substate67_stage;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const uint32_t start = p[0x2f7] ? 0 : 0x40c00000u, flags = 0x40u | 2u * p[0x17c3];
  if (c->active && !c->complete)
    return half(p + 0x2f4) == 0xa00 && !p[0x2f6] && p[0x2f7] <= 1 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0xd08, 0xd0c,
                                                      start, 3, flags, 1);
  const uint32_t issued_start = s->runtime.motion->start_frame_bits;
  if ((!issued_start || issued_start == 0x40c00000u) &&
      completed_registered_motion_call(s, issued_start, 3, flags) && bound_recovery_row(s, 0xd08))
    return (stage >= 240 && stage <= 247) || (stage >= 5 && stage <= 32) ||
           (half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 && issued_start == start);
  if ((stage && stage != 240) || half(p + 0x2f4) != 0xa00 || p[0x2f6] || p[0x2f7] > 1)
    return 0;
  /* 2321D8 -> 2705D8 can select A while the completed 8FC still
   * owns C1. Keep its original terminal receipt until D08 is issued. */
  if (r700_wave_terminal_predecessor(s, p))
    return 1;
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) {
    const unsigned rows[] = {0xcf8, 0xd00, 0xd08, 0xd10, 0xd18, 0xd20, 0xdb0, 0xf94};
    /* EM26's original21CAD4 calls retain these four melee pairs. */
    if (word(p + 0x564) == 0x226 && !p[0x17c3] &&
        (bound_recovery_row(s, 0xe24) || bound_recovery_row(s, 0xe30) || bound_recovery_row(s, 0xe00) ||
         bound_recovery_row(s, 0xdf4)))
      return 1;
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (bound_recovery_row(s, rows[i]))
        return 1;
  }
  return !p[0x17c3] && completed_registered_motion_call(s, 0, 5, 0) &&
         (bound_recovery_row(s, 0xd28) || bound_recovery_row(s, 0xd40) || bound_recovery_row(s, 0xd48) ||
          bound_recovery_row(s, 0xd50));
}
/* 436120->215124 uses15A4/15A8, four ticks and unit root scale.
 * Keep the issued call when215460 changes the destination before2705D8. */
enum { EM08_DRAW_ROUTE = 214, EM08_TEST_ROUTE, EM08_FAR_OBJECT, EM08_NEAR_OBJECT, EM08_DRAW_ATTACK, EM08_CHOOSE_ATTACK, EM08_OBJECT_PENDING };
static int r202_escort_evade_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if((!r202_escort_owner(s,p)&&!r203_em08_shared_owner(s,p))||s->pending_ai_pc!=0x214de0)return 0;
 const unsigned stage=s->substate67_stage;const gh_actor_motion_call*c=&s->substate67_motion;
 const int counter=half(p+0x2f4)==0xa00&&!p[0x2f7];
 if(c->active&&!c->complete)return half(p+0x2f4)==0xa00&&!p[0x2f6]&&p[0x2f7]<=1&&
  gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x15a4,0x15a8,counter?0x40800000u:0,3,0x40,1);
 /* 20CEE8 restores the saved HP and selects variant zero. 2151E8
  * enters the same clip at frame four. Keep that offset across exit. */
 const uint32_t start=s->runtime.motion->start_frame_bits;
 if((!start||start==0x40800000u)&&completed_registered_motion_call(s,start,3,0x40)&&bound_recovery_row(s,0x15a4))
   return (stage >= 5 && stage <= 32) || (stage >= 240 && stage <= 253) ||
          (stage >= EM08_DRAW_ROUTE && stage <= EM08_OBJECT_PENDING && r203_em08_shared_owner(s, p)) ||
          /*2156C4->21596C republishes A/variant1 after the old15A4 ends.
   * The next Move starts a fresh bind while its completed C1 still owns
   * frame22. This is an original predecessor, not a phase1 continuation. */
          ((!stage || stage == 240) && r203_em08_shared_owner(s, p) && half(p + 0x2f4) == 0xa00 &&
           !p[0x2f6] && p[0x2f7] == 1 && !start && card_attack_ended(s->runtime.motion, p, 23, 0) &&
           /* EM06 15A8 has one effect at +16, zero interval masks at +12. */
           completed_interval_sample(s->runtime.motion, p, 0)) ||
          (half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
           start == (counter ? 0x40800000u : 0u));
 if(counter)return (!stage||stage==240)&&!p[0x2f6]&&completed_registered_motion_call(s,0,10,0)&&
   bound_recovery_row(s,0x17f8)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==3;
 if((stage&&stage!=240)||half(p+0x2f4)!=0xa00||p[0x2f6]||p[0x2f7]!=1)return 0;
 return (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)||bound_recovery_row(s,0x1578)||r202_escort_turn_row(s,0x900)))||
  (completed_registered_motion_call(s,0,5,0)&&r202_escort_turn_row(s,0x800));
}
/* 436310, 444770 and 444BD0 give EM24 the same 215460, 265808
 * and 2672B0 exits as EM05. A changed state still owns the 15A4 call. */
static int r702_em24_evade_exit(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x214de0 ||
      (!gh_r702_em24_binding(&m->b)&&!gh_r700_em24_recovery_binding(&m->b)) ||
      s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      m->b.model->root.bytes != p || !positive_hp(p) || p[0x17c3] > 1 ||
      s->runtime.timers != &s->enemy->timers || s->runtime.timers->held || s->runtime.timers->loose ||
      room_pickup_pending(s->runtime.timers) || m->step_stage || m->sequence_stage || m->sequence_pending ||
      !m->motion.frames)
    return 0;
  const uint32_t start = m->original_call.start_frame_bits;
  return (!start || start == 0x40800000u) && bound_recovery_row(s, 0x15a4) &&
         completed_registered_motion_call(s, start, 3, 0x40u | 2u * p[0x17c3]) &&
         (card_attack_ended(m, p, m->motion.frames, 0) || m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}
static int r202_escort_evade_choice(const gh_enemy202_move*s,const uint8_t*p)
{ return (s->substate67_stage==252||s->substate67_stage==EM08_CHOOSE_ATTACK)&&(r202_escort_evade_owner(s,p)||r702_em24_evade_exit(s,p)); }
static int r202_escort_evade_end(const gh_enemy202_move*s,const uint8_t*p)
{ return (s->substate67_stage==245||s->substate67_stage==253)&&(r202_escort_evade_owner(s,p)||r702_em24_evade_exit(s,p)); }
