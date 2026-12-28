/* REL EC8 entries share the physical EM0B model. Match the active
 * dependency, appearance and registered pair before selecting its AI. */
static int r300_wave_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) ||
      (!r304_em05_owner(s,p) && half(p + 0x640) > 7 && half(p + 0x640) != 13) ||
      !r300_home_equipment(s) || s->enemy->timers.loose || word(p + 0x6ec) || p[0x2f7] ||
      s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  return s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 &&
         (bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 1, 0)) ||
          bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 1, 1, 0)));
}

/* REL0D88's two EM0B placements retain their own C1 after setGoto.
 * Authenticate the actual idle/turn/approach callers, not the physical
 * EM0B dependency: TXE selects different original attack tables. */
static int r300_area2_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_area2_owner(s, p) || s->enemy->timers.held || s->enemy->timers.loose || word(p + 0x6ec) ||
      word(p + 0x6f0) || p[0x2f7] || s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const int exchanged = word(p + 0x564) == 0x22f;
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) &&
      (p[0x2f6] == 1 || p[0x2f6] == 2))
    return bound_recovery_row(s, exchanged ? 0x10a8 : 0x98) &&
           s->runtime.motion->motion.frames == (exchanged ? 121u : 101u);
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) &&
      (p[0x2f6] == 3 || !p[0x2f6]))
    return bound_recovery_row(s, exchanged ? 0x10b0 : 0xb0);
  if (s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 && half(p + 0x2f4) == 0x600)
    return bound_recovery_row(s, exchanged ? 0x10c0 : 0xc0) && s->runtime.motion->motion.frames == 36;
  return 0;
}

static gh_actor_motion_status attack_choice_00262aa8(gh_enemy202_move *s,uint8_t *p,int *chosen)
{
    if(invalid_registered_motion_witness(s))return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
        r302_reinforcement_attack_owner(s, p)) {
      const unsigned row = gh_r302_reinforcement_attack_row(s->runtime.motion);
      const unsigned n = (row == 0x18c || row == 0x1ac || row == 0x1134) ? 4 : 5;
      if (row && completed_interval_sample(s->runtime.motion, p, n)) {
        *chosen = 0;
        const float distance = number(word(p + 0x618));
        if (!isfinite(distance) || distance < 0)
          return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
        return attack_choice_common(s, p, distance, chosen);
      }
    }
    gh_enemy_actor *enemy=s->enemy;
    gh_game_init_state *init=enemy->b.entry.init;
    const uint8_t *work=(const uint8_t*)enemy->b.entry.work,*manager=init->enemies;
    const float distance=number(word(p+0x618)),face=number(word(p+0x760));
    const uint32_t route=word(p+0x16d4);
    *chosen=0;
    if (s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 187 &&
        gh_r301_armed16_row(s->runtime.motion) && half(p + 0x2f4) == 0x1600 &&
        (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) && !p[0x2f7] && !s->runtime.motion->step_stage &&
        !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending)
      return attack_choice_common(s, p, distance, chosen);
    /*2146F0's ended turn uses stage56, not only the lower-rank61 tail.
     * All five native20C callers retain their own sampled C1 here. */
    if (r301_em0c_choice_owner(s, p)) {
      if (!isfinite(distance) || distance < 0 || !isfinite(face))
        return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
      return attack_choice_common(s, p, distance, chosen);
    }
    if (r302_reinforcement_home_choice(s, p) || r302_reinforcement_approach_choice(s, p) ||
        r302_reinforcement_creep_choice(s, p) || r302_reinforcement_step_choice(s, p)) {
      if (!isfinite(distance) || distance < 0 || !isfinite(face))
        return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
      return attack_choice_common(s, p, distance, chosen);
    }
    if (r408_bridge_approach_choice(s, p)) {
      if (!isfinite(distance) || distance < 0 || !isfinite(face))
        return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
      return attack_choice_common(s, p, distance, chosen);
    }
    if (r403_em06_home_choice(s, p)) {
      if (!isfinite(distance) || distance < 0 || !isfinite(face))
        return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
      return attack_choice_common(s, p, distance, chosen);
    }
    const unsigned room=enemy->b.entry.work->room;
    const int side_arena=r101_arena_airborne(enemy);
    const int canonical_em00=registered_unarmed_em00_choice_owner(s,p);
    const int em00=word(p+0x564)==0x200&&(canonical_em00||room==0x100||room==0x102||r101_em00_stamp12(room,p)||
        r101_em00_stamp15(room,p)||r103_arena_em00(&enemy->entry)||side_arena);
    /* 211CBC and 211CFC issue different idle pairs. Keep the actual
     * registered pair when the shared idle loop asks for an attack. */
    const int r600_initial_idle = room == 0x600 && (word(p + 0x564) == 0x201 || word(p + 0x564) == 0x21a) &&
                                  s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
                                  !half(p + 0x2f4) && !p[0x2f7] && positive_hp(p) &&
                                  !s->runtime.timers->held && !s->runtime.timers->loose &&
                                  gh_r600_initial_resource_state(&s->runtime.motion->b, 0) &&
                                  completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                                  /* The idle step may request turning before this call. Its turn
         * counterpart may reset the state while still owning the turn C1. */
                                  (((p[0x2f6] == 1 || p[0x2f6] == 2) &&
                                    bound_recovery_row(s, word(p + 0x564) == 0x21a ? 0x10a8 : 0x98)) ||
                                   ((!p[0x2f6] || p[0x2f6] == 3) &&
                                    bound_recovery_row(s, word(p + 0x564) == 0x21a ? 0x10b0 : 0xb0))) &&
                                  !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
                                  !s->runtime.motion->sequence_pending;
    const int r607_approach_choice =
        room == 0x607 && word(p + 0x564) == 0x201 && s->pending_ai_pc == 0x213710 &&
        s->substate67_stage == 79 && gh_r607_lighter_resource(&s->runtime.motion->b) &&
        registered_stage6_owner(s, p) && positive_hp(p) && !p[0x17c3] && !p[0x2f7] &&
        half(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && completed_registered_motion_call(s, 0, 10, 0) &&
        bound_recovery_row(s, gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x3b7 ? 0x4f4 : 0xc0) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending;
    const int r600_em01_approach_choice =
        room == 0x600 && word(p + 0x564) == 0x201 && s->pending_ai_pc == 0x213710 &&
        s->substate67_stage == 79 && r600_reinforcement_owner(s, p) &&
        gh_r600_reinforcement_binding(&s->runtime.motion->b) && positive_hp(p) && !p[0x17c3] && !p[0x2f7] &&
        (half(p + 0x2f4) == 0x600 || half(p + 0x2f4) == 0x800 || !word(p + 0x2f4)) &&
        completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0xc0) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending;
    const int ordinary=em00&&
        (distance<=144.0f||!(word(p+0x16d0)&0x200000u));
    const int r101_box=r101_scenery_enemy(enemy->b.entry.work,p);
    const int r101_gate=r101_gate_exchanged_enemy(enemy->b.entry.work,p);
    /* 2146F0 calls on the last sample. 2147AC also calls while
     * turning, or after 2705D8 has cleared the finished action. */
    const int north_turn=s->pending_ai_pc==0x214298&&(registered_north_exchange(s,p)||r204_far_exchange(s,p))&&
        (ended_em27_turn(s,p)||
         ((word(p+0x2f4)==0x10800||
           (word(p+0x2f4)==0x1010800&&s->substate67_stage==56&&word(p+0x16c4)==6))&&
          completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&
          (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4))&&
          s->runtime.motion->motion.frames==11&&completed_interval_sample(s->runtime.motion,p,0)&&
          (s->substate67_stage==59||(s->substate67_stage==56&&card_attack_ended(s->runtime.motion,p,11,0)))));
    const int balcony_tail=r103_balcony_actor(&enemy->entry,p)&&ended_em27_turn(s,p);
    /* DECIDE in 23AFD8 also calls 262AA8 after its looping 39C
     * sample. Keep the issued MD0 call, including variant-one impulse. */
    const int balcony_guard=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
        (registered_balcony_unarmed(s,p)||registered_north_exchange(s,p))&&bound_recovery_row(s,0x39c)&&
        completed_registered_motion_call(s,0,3,2u*p[0x17c3]);
    const int balcony_retry=exchanged_stride_return(s,p)||
        (s->pending_ai_pc==0x214de0&&s->substate67_stage==244&&half(p+0x2f4)==0xa00&&
         p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
         (registered_balcony_unarmed(s,p)||registered_north_exchange(s,p))&&completed_default_evade(s));
    /* 24E498 may run during recoil, or after 2705D8 cleared the
     * action. In the latter case require the corresponding last frame. */
    const int ended_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        !word(p+0x2f4)&&registered_balcony_unarmed(s,p)&&
        ((bound_recovery_row(s,0x2e0)&&card_attack_ended(s->runtime.motion,p,58,0x10))||
         (bound_recovery_row(s,0x2e8)&&card_attack_ended(s->runtime.motion,p,81,0x10)));
    const int exchanged_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        (word(p+0x2f4)==0x10101||ended_front)&&p[0x17c3]<=1&&
        (registered_balcony_unarmed(s,p)||(registered_north_exchange(s,p)))&&
        (word(p+0x17b4)==5||word(p+0x17b4)==12||word(p+0x17b4)==24||
         (word(p+0x17b4)==6&&registered_balcony_unarmed(s,p)&&word(p+0x17ac)<=half(p+0x548)))&&positive_hp(p)&&
        (word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)||
         heated_kick_loss(p))&&
        (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
        completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(s->runtime.motion,p,1);
    const int balcony_rear=s->state1_phase==37&&(word(p+0x2f4)==0x30101||
        (!word(p+0x2f4)&&card_attack_ended(s->runtime.motion,p,39,0x10)))&&
        registered_balcony_unarmed(s,p)&&positive_hp(p)&&
        (word(p+0x17b4)==12||word(p+0x17b4)==24||
         (word(p+0x17b4)==5&&enemy->entry.b.init->heat[0x10]&&word(p+0x17ac)<=half(p+0x548)))&&
        word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&registered_em27_triangle_rear_call(s,p);
    /* 257E64 calls 262AA8 on SEQ bit 10 of the same issued get-up.
     * The exchanged MD0 still carries the Take that knocked it down. */
    const int balcony_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        registered_balcony_unarmed(s,p)&&registered_em00_getup_motion(s)&&
        p[0x17c3]<=1&&(half(p+0x3ac)&0x10u)&&
        (word(p+0x2f4)==0x10d01||((!word(p+0x2f4)||word(p+0x2f4)==0x800)&&
         card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0x10)))&&
        positive_hp(p)&&((word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u)||
         /* 25BCC0 separately applies 50, leaving the earlier Take intact. */
         (bound_recovery_row(s,0x368)&&completed_interval_sample(s->runtime.motion,p,2)&&
          s->runtime.motion->motion.frames==46&&!word(p+0x5f4)&&!half(p+0x568)&&
          word(p+0x17ac)<=half(p+0x548)&&
          ((word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+62u)||
           (!word(p+0x17b4)&&!word(p+0x17ac)&&half(p+0x548)==half(p+0x54a)+50u))))&&
        s->runtime.motion->flags==2u*p[0x17c3];
    /* 257E64 also runs in the 360 window after the 2508D8 wall
     * recovery. +17AC still includes the pulse and 28FB88 losses. */
    const int north_wall_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        registered_north_exchange(s,p)&&same_wait_resource(s,s->runtime.entry)&&
        word(p+0x17b4)==5&&word(p+0x17ac)==half(p+0x54a)+15u&&word(p+0x17ac)<=half(p+0x548)&&
        ((const uint8_t *)enemy->entry.b.work)[0x5b1]<=1&&
        completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_recovery_row(s,0x360)&&
        completed_interval_sample(s->runtime.motion,p,2)&&half(p+0x3ac)==0x10&&
        (word(p+0x2f4)==0x10d01||((!word(p+0x2f4)||word(p+0x2f4)==0x800)&&
         card_attack_ended(s->runtime.motion,p,59,0x10)));
    const int arena_em27=r101_arena_em27(enemy->b.entry.work,p)||r103_balcony_movement(s,p)||
        balcony_rise||north_wall_rise||
        (word(p+0x564)==0x227&&registered_em27_default_idle(s,p))||
        balcony_retry||exchanged_front||balcony_rear||
        balcony_guard||balcony_tail||north_turn||(s->substate67_stage==MELEE_FOLLOWUP_STAGE&&registered_em27_attack_sample(s,p));
    /* The gate actors keep their approach route after the override timer
     * expires. 262AA8 then proceeds to the ordinary attack checks. */
    const uint32_t home_mode=word(p+0x16c4);
    const int area11_em02=(home_mode==2||home_mode==6)&&r102_at0b_em02(enemy->b.entry.work,p);
    const int east_em27=r102_east_em27(enemy->b.entry.work,p);
    const int gate_reinforcement=(home_mode==2||home_mode==6)&&r102_gate_actor(enemy->b.entry.work,p);
    /* The free AT02/AT03 actors share the ordinary 264204 selector. */
    const uint32_t dependency=word(p+0x564);
    const int side_em02_em03=side_arena&&
        (dependency==0x203||(dependency==0x202&&half(p+0x640)==0x27));
    const gh_boot_work *room_work=enemy->b.entry.work;
    const int free_r100_enemy=r100_at2_enemy(room_work,p)||r100_at3_enemy(room_work,p);
    const int r100_formation=distance<=144.0f&&(r100_at2_formation(room_work,p)||free_r100_enemy);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,room);
    const int stage2=gh_enemy_stage2_is_cem00_entry(&enemy->entry.request,room);
    /* AT06 EMS 6 and 7 use the generic near checks before the
     * dependency switch at 2631E8, including the height test. */
    const unsigned stamp=half(p+0x640);
    const int r200_carrier =
        room == 0x200 && stamp == 0xb && dependency == 0x228 &&
        enemy->entry.request.entry_number == stamp && enemy->entry.request.dependency_kind == 0x201 &&
        enemy->entry.request.dependency_flags == 1 && s->runtime.entry == &enemy->entry &&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
    const int r200_at06=dependency==0x201&&((stamp==6||stamp==7)||registered_r200_em01_approach(s,p));
    /* 44414C -> 263214 tests the near rear-reaction before the shared
     * 268068/ordinary selector. Both outcomes belong to this same call. */
    const int r200_em0c=dependency==0x20c&&stamp==12;
    const int r200_em00=dependency==0x200&&gh_r200_creep05_resource(&s->runtime.motion->b);
    if(stage2&&(distance>144.0f||r200_em00||dependency==0x202||dependency==0x21a||
       r200_at06||r200_em0c||r200_carrier||r205_carrier_choice_source(s,p)||r200_em29_368_idle_choice(s,p)||r200_at07_goto_choice(s,p))){
        if(number(word(p+0x16c0))<=0){
            float duration=number(word(p+0x1734));
            if(!isfinite(duration))return stop(s,0x262b20,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=r200_enemy_hazard_00274150(s,p,&duration);
            if(status)return status;
        }
        if(distance>144.0f)return attack_choice_ordinary_far(s,p,distance,face,chosen);
        return attack_choice_common(s,p,distance,chosen);
    }
    /* Beyond the last 264204 band, 262AA8 still runs the common timers,
     * home-range and facing checks. Validate the issued unarmed pair
     * before using this path, even if the chooser has changed +2F4. */
    const float home_timer=number(word(p+0x16c0));
    /* 262AF8 tests the pending return before the distance selector.
     * 26E588 may already have changed the mode during a turn. */
    /* 24E4A8 can decline recovery while the 784/78C front reaction
     * is still bound. 262AA8 then uses the ordinary distance checks. */
    const int md1_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        word(p+0x2f4)==0x10101u&&registered_md1_front_pair(s,p);
    /* 213EA8 also calls 262AA8 as its 658 chase enters the near bands. */
    const int chase_choice=s->pending_ai_pc==0x213ea8&&(word(p+0x2f4)==0x10700u||
        (s->substate67_stage==209&&word(p+0x2f4)==0x1010700u&&
         s->runtime.motion->motion.frames==75&&completed_interval_sample(s->runtime.motion,p,0)));
    /* 24D604 reaches 262AA8 after the delay roll. The MD1 rear
     * Square keeps the 540/544 pair and its 40 playback flag. */
    const int rear_square=s->pending_ai_pc==0x24c3c8&&s->state1_phase==40&&
        word(p+0x2f4)==0x30001u&&registered_md1_rear_square(s,p);
    const int md1_evade=s->pending_ai_pc==0x214de0&&s->substate67_stage==244&&
        word(p+0x2f4)==0x01010a00u&&registered_md1_evade_exit(s,p);
    const int md1_choice=md1_evade||md1_front||rear_square||registered_md1_melee_followup(s,p)||((((distance>144.0f||chase_choice)&&registered_md1_walk_owner(s,p,0))||
        (home_mode==6&&isfinite(home_timer)&&home_timer>0&&registered_md1_walk_owner(s,p,6)))&&
        em02_locomotion_call(s,0));
    /* Once outside twelve units the same idle enters the far path. */
    const int home_idle_far=distance>144.0f&&dependency==0x203&&home_mode==6&&
        registered_em02_destination_idle(s,p);
    const int r702_step_choice =
        s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109 && s->enemy &&
        /*214D10 calls262AA8 during the original R80322C10E4/10EC
         *sidestep too. The existing family proof authenticates real21A/TXE,
         *and the direction-specific pair preserves selector/mirror ownership. */
        (room == 0x701 || room == 0x702 ||
         ((room == 0x501 || room == 0x506 || (room == 0x603 || room == 0x301)) &&
          /* 2147D0 clears direction at the end of the step before
           * 214D10 asks for another choice. The registered actor
           * and the completed pair below still own that sample. */
          (mixed_sidestep_bound(s, p, dependency) ||
           (!word(p + 0x2f4) && p[0x436] && completed_interval_sample(s->runtime.motion, p, 0)))) ||
         ((room == 0x805 || (room == 0x803 && dependency == 0x22c)) &&
          mixed_sidestep_bound(s, p, dependency))) &&
        mixed_step_family(s, room, dependency) && registered_stage6_owner(s, p) &&
        ((half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2) || !word(p + 0x2f4) ||
         (room == 0x701 && word(p + 0x2f4) == 0x800 &&
          completed_interval_sample(s->runtime.motion, p, 0))) &&
        !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, gh_enemy_sidestep_row(dependency, 0, 0)) ||
         bound_recovery_row(s, gh_enemy_sidestep_row(dependency, 1, 0))) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending;
    const int locomotion=md1_choice||home_idle_far||registered_em02_equipped_choice(s,p)||registered_em02_pursuit_choice(s,p);
    if((canonical_em00||locomotion)&&number(word(p+0x16c0))<=0){
        /*274150 is originally a no-op outside200/204. Reuse its existing
         * scene-region consumer there before reading override1734. */
        if(room==0x200||room==0x204){
            float duration=number(word(p+0x1734));
            gh_actor_motion_status status=r200_enemy_hazard_00274150(s,p,&duration);
            if(status)return status;
        }
    }
    /*21FCB4 reuses262AA8 after the registered MD0 attack's Give.
     * Keep the exact issued normal/Heat C1 and its completed interval;
     * live rank does not reselect the old sequence at this continuation. */
    int r702_plain_melee_followup = 0;
    if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
        gh_r702_plain_binding(&s->runtime.motion->b) && registered_unarmed_em00_attack(s, p) &&
        positive_hp(p) && !p[0x1864] && p[0x2f6] == 1 && !p[0x2f7] && (half(p + 0x3ac) & 0x10u) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending &&
        completed_registered_motion_call(s, 0, 10, s->runtime.motion->original_call.flags)) {
      uint16_t intervals, sampled;
      if (gh_twin_sample_intervals(s->runtime.motion, p, 1, &intervals, &sampled) && (sampled & 0x10u) &&
          completed_interval_sample(s->runtime.motion, p, intervals))
        r702_plain_melee_followup = 1;
    }
    /*214D10 calls262AA8 after2705D8 has cleared the action, for
     * both live and dead PL00. Authenticate the retained CC/D4 C1 and
     * EMS generation here; the original common selector owns the HP
     * check at262BAC and the live player's later attack decisions. */
    const int r702_retained_sidestep =
        s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109 && !word(p + 0x2f4) && s->player &&
        s->player->bytes && s->player->size >= 0x54c && positive_hp(p) &&
        gh_r702_plain_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
        registered_own_motion_resource(s) && !s->runtime.timers->held && !s->runtime.timers->loose &&
        !s->runtime.timers->room_weapon_handle && !s->runtime.timers->room_weapon_stage &&
        !word(p + 0x6ec) && !word(p + 0x6f0) && p[0x17c3] <= 1 &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, 0xcc) || bound_recovery_row(s, 0xd4)) &&
        completed_interval_sample(s->runtime.motion, p, 0);
    /*211C08 re-enters262AA8 after sampling the real1EB4 idle turn. */
    const int r805_idle_choice = s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
                                 !word(p + 0x2f4) && gh_r805_em4f_attack_binding(&s->runtime.motion->b) &&
                                 registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
                                 positive_hp(p) && !s->runtime.timers->held && !s->runtime.timers->loose &&
                                 !p[0x2f7] && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                                 bound_recovery_row(s, 0x1eb4) && !s->runtime.motion->step_stage &&
                                 !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
    const int r805_chase_choice =
        s->pending_ai_pc == 0x213ea8 && s->substate67_stage == 209 &&
        gh_r805_em4f_attack_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
        ((half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
         (!word(p + 0x2f4) &&
          (stride_wrapped(s->runtime.motion, p, s->runtime.motion->motion.frames) ||
           ((s->runtime.motion->motion.flags & 1u) && s->runtime.motion->motion.frames == 31 &&
            p[0x436] == 1 && !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
            !s->runtime.motion->sequence_pending && s->runtime.motion->sequence_time <= 30.0f &&
            s->runtime.motion->sequence_time > 30.0f - s->runtime.motion->step_dt &&
            number(word(p + 0x430)) > 0 && number(word(p + 0x430)) <= s->runtime.motion->step_dt &&
            word(p + 0x41c) == bits(s->runtime.motion->sequence_time) && half(p + 0x3ac) == 0x10 &&
            completed_interval_sample(s->runtime.motion, p, 1))))) &&
        !s->runtime.timers->held && !s->runtime.timers->loose &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1ebc) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending;
    /*2147D0 publishes idle before262AA8; retain the issued EM4F sidestep. */
    const int r805_retained_sidestep =
        s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109 && !word(p + 0x2f4) && s->player &&
        s->player->bytes && s->player->size >= 0x54c && positive_hp(p) &&
        gh_r805_em4f_attack_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
        registered_own_motion_resource(s) && !s->runtime.timers->held && !s->runtime.timers->loose &&
        !s->runtime.timers->room_weapon_handle && !s->runtime.timers->room_weapon_stage &&
        !word(p + 0x6ec) && !word(p + 0x6f0) && p[0x17c3] <= 1 &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, gh_enemy_sidestep_row(dependency, 0, 0)) ||
         bound_recovery_row(s, gh_enemy_sidestep_row(dependency, 1, 0))) &&
        completed_interval_sample(s->runtime.motion, p, 0);
    const int r803_rear_choice =
        s->pending_ai_pc == 0x214de0 && s->substate67_stage == 244 && room == 0x803 &&
        dependency == 0x21c && gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, room) &&
        gh_enemy_mixed_matches_runtime(&enemy->entry.request, room, dependency) &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) && positive_hp(p) &&
        half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        r203_held_shield(s, p) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
        completed_registered_motion_call(s, p[0x2f7] ? 0u : 0x40400000u, 3, 0x40u | 2u * p[0x17c3]) &&
        bound_recovery_row(s, 0x10dc) && !s->runtime.motion->step_stage &&
        !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
    const int r803_shield_chase_choice =
        s->pending_ai_pc == 0x213ea8 && s->substate67_stage == 209 && room == 0x803 &&
        ((dependency == 0x21c && r203_held_shield(s, p)) ||
         (dependency == 0x22c && gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, room) &&
          gh_enemy_mixed_matches_runtime(&enemy->entry.request, room, dependency) &&
          registered_stage6_owner(s, p) && !s->runtime.timers->held && !s->runtime.timers->loose &&
          !s->runtime.timers->room_weapon_handle && p[0x17c3] <= 1)) &&
        positive_hp(p) && registered_own_motion_resource(s) && half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 &&
        p[0x2f7] <= 1 && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, 0x10b8) && !s->runtime.motion->step_stage &&
        !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
    /*255E64 calls262AA8 after the ten real ECC landing turns,
     * while the same zero-blend landing C1 is still current. */
    if ((s->pending_ai_pc == 0x2557f8 && s->state1_phase == 29 && word(p + 0x2f4) == 0x30901u &&
         !word(p + 0x5f0) && positive_hp(p) && gh_r605_em11_bound_air(s->runtime.motion) &&
         bound_recovery_row(s, 0xecc) && same_wait_resource(s, s->runtime.entry) &&
         registered_own_motion_resource(s) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending) ||
        (s->substate67_stage == MELEE_FOLLOWUP_STAGE && r605_em11_attack_owner(s, p, 1)) ||
        r702_em25_rear_end(s, p) || r803_shield_chase_choice || r803_rear_choice ||
        r805_retained_sidestep || r805_chase_choice || r805_idle_choice || r702_retained_sidestep ||
        r702_plain_melee_followup ||
        (s->substate67_stage == MELEE_FOLLOWUP_STAGE && r702_em24_attack_pair(s, p) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending) ||
        (s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 206 &&
         gh_r804_combo16_pair(s->runtime.motion)) ||
        (s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 206 && r702_plain_combo16_owner(s, p) &&
         completed_interval_sample(s->runtime.motion, p, 0x10)) ||
        (s->pending_ai_pc == 0x2349f8 && s->substate67_stage == 220 &&
         gh_r804_side4a_pair(s->runtime.motion)) ||
        /*211C08 keeps idle at phases1/2 and turn at0/3. R802's two
         * native MD pages share this cycle with their own98/B0 or35CC/35D4. */
        (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 &&
         !p[0x2f7] && gh_r802_take19_binding(&s->runtime.motion->b) && positive_hp(p) &&
         registered_own_motion_resource(s) && p[0x17c3] <= 1 &&
         (s->runtime.motion->blend_frames == 10 ||
          ((p[0x2f6] == 1 || p[0x2f6] == 2) && !s->runtime.motion->blend_frames)) &&
         completed_registered_motion_call(s, 0, s->runtime.motion->blend_frames, 2u * p[0x17c3]) &&
         bound_recovery_row(s, (word(p + 0x564) == 0x23a ? 0x98u : 0x35ccu) +
                                   ((p[0x2f6] == 1 || p[0x2f6] == 2) ? 0u
                                    : word(p + 0x564) == 0x23a       ? 0x18u
                                                                     : 8u)) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending) ||
        (r501_deck_idle_choice(s, p) &&
         (gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x368 || word(p + 0x564) == 0x202 ||
          word(p + 0x564) == 0x203 || word(p + 0x564) == 0x216 || word(p + 0x564) == 0x229 ||
          word(p + 0x564) == 0x22a || word(p + 0x564) == 0x24b)) ||
        (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 188 && r201_solo_creep_owner(s, p)) ||
        r501_deck_approach_owner(s, p) || r704_em65_grab_owner(s, p) || r701_walk_return_owner(s, p) ||
        /*The original EM24 returns through262AA8 from all three
         *shared recovery callers. Keep each actual issued C1/SEQ sample;
         *runtime224 must never fall into EM0B's265380 selector. */
        (gh_r700_em24_recovery_binding(&s->runtime.motion->b) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
         ((s->pending_ai_pc == 0x257948 && s->substate67_stage == 236 && r700_em24_getup_owner(s, p) &&
           gh_r700_em24_getup_row(s->runtime.motion) && (half(p + 0x3ac) & 0x10u) &&
           completed_interval_sample(s->runtime.motion, p, 2)) ||
          (s->pending_ai_pc == 0x24da80 && (s->state1_phase == 22 || s->state1_phase == 37) &&
           registered_r700_em0d_hurt_call(s) && !word(p + 0x5f4) &&
           completed_interval_sample(s->runtime.motion, p, 1)) ||
          (s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 && p[0x2f6] == 1 &&
           registered_r700_em0d_counter_call(s) && number(word(p + 0x173c)) <= 0 &&
           number(word(p + 0x600)) <= 0 && completed_interval_sample(s->runtime.motion, p, 1)))) ||
        stage7_sidestep_choice_owner(s, p) ||
        (s->pending_ai_pc == 0x229268 && s->substate67_stage == 216 && r203_em08_guard_clip(s, p) &&
         (half(p + 0x3ac) & 0x10u) && completed_interval_sample(s->runtime.motion, p, 1)) ||
        r704_ranged_choice_owner(s, p) || r704_retreat9e_choice_owner(s, p) ||
        r205_em1a_choice_owner(s, p) || r205_carrier_combo_followup(s, p) ||
        r205_carrier_attack_followup(s, p) || r201_guard_attack_followup(s, p) ||
        r303_em78_attack_owner(s, p, 1) || r602_em64_attack_owner(s, p, 1) ||
        original_em65_attack_owner(s, p, 1) ||
        (s->substate67_stage == 79 &&
         (r303_em78_approach_owner(s, p, 1) || r301_em0c_approach_owner(s, p, 1))) ||
        (s->substate67_stage == 109 && r301_em0c_step_owner(s, p, 1)) || r703_em1f_choice_owner(s, p) ||
        (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 188 &&
         r301_em0c_creep_turn_owner(s, p, 0x500, 1)) ||
        (s->pending_ai_pc == 0x214298 && (s->substate67_stage == 59 || s->substate67_stage == 61) &&
         r301_em0c_creep_turn_owner(s, p, 0x800, 1)) ||
        r704_approach_choice_owner(s, p) || r704_float_choice_owner(s, p) ||
        r704_sidestep_choice_owner(s, p) || r704_turn_choice_owner(s, p) || r804_turn_choice(s, p) ||
        (em08_em60_attack_choice(s, p) && word(p + 0x564) == 0x260) || r602_turn_choice(s, p) ||
        r602_front_hurt_choice(s, p) || r602_hold5d_choice(s, p) || r806_turn_choice(s, p) ||
        r806_guard_choice(s, p) ||
        (s->pending_ai_pc == 0x24c3c8 && s->state1_phase == 40 && !word(p + 0x5f4) &&
         em56_short_rear_reaction(s, p) && gh_em56_short_rear_call(s->runtime.motion) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending) ||
        (s->pending_ai_pc == 0x24da80 && (s->state1_phase == 22 || s->state1_phase == 26) &&
         word(p + 0x2f4) == 0x10101u && em56_front_reaction(s, p)) ||
        late_boss_sidestep_choice(s, p) || late_boss_choice_owner(s, p) ||
        late_boss_approach_choice(s, p) || r202_melee_owner(s, p, 0x16) || r202_ai_choice_owner(s, p) ||
        r604_idle_owner(s, p) || r604_creep_owner(s, p) || r604_turn_owner(s, p) || r104 ||
        (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         gh_r300_245_attack_bound(s->runtime.motion) && completed_md2_melee_sample(s, p)) ||
        (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         gh_r300_md3_attack_bound(s->runtime.motion) &&
         completed_interval_sample(
             s->runtime.motion, p,
             s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0x1134) ? 4
                                                                                                 : 5)) ||
        (s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 206 &&
         gh_r300_md3_combo_bound(s->runtime.motion) &&
         completed_interval_sample(s->runtime.motion, p, 6)) ||
        /* 214C6C keeps its own CC/D4 while the original rank check may
         * ask262AA8 both before and after the terminal2705D8. */
        (s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109 && p[0x2f6] <= 1 &&
         (half(p + 0x2f4) == 0x900 || !half(p + 0x2f4)) && r300_street_owner(s, p) &&
         gh_r300_md4_sidestep_bound(s->runtime.motion) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
         completed_interval_sample(s->runtime.motion, p, 0)) ||
        (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         gh_r300_carrier_attack_bound(s->runtime.motion) &&
         completed_interval_sample(s->runtime.motion, p,
                                   (gh_r300_carrier_attack_row(s->runtime.motion) == 0x18c ||
                                    gh_r300_carrier_attack_row(s->runtime.motion) == 0x1ac)
                                       ? 4
                                       : 5)) ||
        /* R301 stamp2: original common262AA8, then4444D4->26368C.
         * This is not EM0B's265380 near selector. */
        r301_em71_idle_choice(s, p) ||
        r300_wave_choice(s, p) || r300_area2_choice(s, p) || r300_default_turn_call(s, p) ||
        r303_em78_idle_choice(s, p) || registered_r302_em52_owner(&s->runtime) ||
        r103_arena_boss(&enemy->entry) ||
        (word(p + 0x564) != 0x21c &&
         ((s->substate67_stage == 79 && (r206_approach_sample(s, p) || r204_3b7_approach_owner(s, p, 1))) ||
          registered_creep_attack(s, p))) ||
        r204_3b7_idle_choice(s, p) || (word(p + 0x564) == 0x200 && r204_rest_choice(s, p)) ||
        r206_initial_idle(s, p) || (s->substate67_stage == 109 && r206_initial_step(s, p)) ||
        (s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         (registered_wide_002326a0(s, p) || mixed_attack_owner(s, p) || em42_attack_owner(s, p) ||
          r402_md0_attack_owner(s, p))) ||
        (s->pending_ai_pc == 0x21a538 && registered_md1_melee_window(s, p) &&
         gh_r500_em0e_attack_row(s->runtime.motion)) ||
        r500_em0e_idle_choice(s, p) || (s->substate67_stage == 79 && r500_em0e_approach_owner(s, p)) ||
        r408_bridge_combat_idle(s, p) || r402_md0_chase_choice(s, p) || stage4_md0_idle_choice(s, p) ||
        (s->substate67_stage == 109 && stage4_md0_step(s, p)) || r702_step_choice ||
        r701_em2a_evade_call(s, p) || r702_armed_evade_call(s, p) || r702_plain_evade_call(s, p) ||
        (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         gh_r702_em25_pair(s->runtime.motion)) ||
        (word(p + 0x564) != 0x21c && r702_idle_choice_owner(s, p)) ||
        (word(p + 0x564) != 0x21c && stage_turn_choice(s, p)) || ordinary_approach_range(s, p, distance) ||
        (s->pending_ai_pc == 0x234d30 && s->substate67_stage == GRAB_FOLLOWUP_STAGE &&
         gh_r602_em64_grab_row(s->runtime.motion) && completed_interval_sample(s->runtime.motion, p, 2)) ||
        r607_approach_choice || r600_initial_idle || r600_em01_approach_choice || ordinary ||
        r101_em02_stamp5(room, p) || r101_em03_stamp0(room, p) || r101_box || r101_arena_em0f(enemy) ||
        r100_formation ||
        ((area11_em02 || gate_reinforcement || east_em27 || r101_gate || side_em02_em03 || arena_em27) &&
         distance <= 144.0f) ||
        ((locomotion || r100_armed_em02(enemy, p)) && distance <= 144.0f) ||
        r100_stamp18_armed_approach(enemy, p) || r105_opening_enemy(enemy->b.entry.work, p) ||
        r105_gate_approach(enemy->b.entry.work, p)) {
      if (!isfinite(distance) || distance < 0 || !isfinite(face))
        return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
      return attack_choice_common(s, p, distance, chosen);
    }
    /* The real R100 EM02 flank uses the common home-range path. Its
     * attack bit is clear at 26314C, before the dependency dispatch. */
    const int far_em02=dependency==0x202&&half(p+0x640)==4&&p[0x1650]==2&&
        distance>144.0f&&(!(word(p+0x16d0)&0x200000u)||
        r100_at2_released_em02(&enemy->entry,p));
    if((area11_em02||gate_reinforcement)&&number(word(p+0x16c0))>0.0f){
        /* The original 262AF8 timer decision returns before the dependency selector. */
        enemy_decision(p,0,0x13,0);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    /* Original EM02 and EM03 share the 264204 range selector, which
     * returns without an attack outside the highest measured range. */
    const int r102_far=(area11_em02||gate_reinforcement||east_em27||
        r102_route_runner(enemy->b.entry.work,p))&&distance>144.0f;
    const int arena_em03_far=distance>144.0f&&(r103_arena_em03(&enemy->entry)||side_em02_em03);
    if(locomotion||em00||r102_far||r100_far_stamp18(enemy,p,distance)||arena_em03_far||((r101_gate||arena_em27)&&distance>144.0f)||
       r101_em03_stamp13(room,p)||
       (room==0x100&&(dependency==0x203||far_em02||(free_r100_enemy&&distance>144.0f))))
        return attack_choice_ordinary_far(s,p,distance,face,chosen);
    const int gate_em0a=r102_gate_em0a(enemy->b.entry.work,p);
    const int arena_em0a=r103_arena_em0a(&enemy->entry);
    /* 24DA80 also calls 262AA8 before the two-frame front reaction ends.
     * Its 9D0/9D8 pair still owns the actor when the selector runs. */
    const int md2_square=s->pending_ai_pc==0x24c3c8&&word(p+0x2f4)==0x10001&&
        registered_em0a_locomotion_owner(s,p)&&completed_registered_motion_call(s,0,2,0)&&
        (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0));
    /* 23B39C..23B3D0 tests 173C, then decrements 600. B74 can
     * still be playing when the second timer expires. */
    const int md2_counter=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
        registered_em0a_locomotion_owner(s,p)&&bound_recovery_row(s,0xb74)&&
        number(word(p+0x173c))<=0&&number(word(p+0x600))<=0&&
        completed_registered_motion_call(s,0,3,2u*p[0x17c3]);
    /* 257948 calls the same selector from the SEQ 10 window before
     * replacing its get-up. The prior Take and the issued C1 still own it. */
    const int md2_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        p[0x2f6]==1&&!p[0x2f7]&&(half(p+0x3ac)&0x10u)&&registered_em0a_getup(s,p)&&
        p[0x17c3]<=1&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
        completed_interval_sample(s->runtime.motion,p,2);
    /* 2705D8 can select 0800 or leave the upstairs slider idle before
     * 257948 runs 262AA8. The completed get-up still owns SEQ 10. */
    const int md2_after_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        (word(p+0x2f4)==0x800||(!word(p+0x2f4)&&bound_recovery_row(s,0xb0c)&&
         gh_enemy_entry_model_has_r101_md2_recovery(s->runtime.motion->b.model)))&&
        p[0x436]&&half(p+0x3ac)==0x10&&
        registered_em0a_recovery_tail(s,p)&&completed_interval_sample(s->runtime.motion,p,2)&&
        completed_registered_motion_call(s,0,10,s->runtime.motion->flags)&&
        (s->runtime.motion->flags&~2u)==0;
    const int r204_rest =
        room == 0x204 && dependency == 0x20a && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
        word(p + 0x2f4) == 0x10000 && enemy->entry.request.entry_number == 5 &&
        gh_enemy205_is_r204_entry(&enemy->entry.request, room) && !enemy->timers.held &&
        !enemy->timers.loose && !word(p + 0x6ec) && !gh_enemy_timers_room_weapon(&enemy->timers) &&
        registered_motion(&s->runtime) && s->runtime.entry == &enemy->entry &&
        s->runtime.motion == &enemy->motion.motion && bound_recovery_row(s, 0x828) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        completed_interval_sample(s->runtime.motion, p, 0);
    const int md2_owner =
        r204_rest || md2_rise || md2_after_rise || md2_square || md2_counter ||
        registered_md2_followup_sample(s, p) || registered_em0a_locomotion_choice(s, p) ||
        (s->pending_ai_pc == 0x24da80 && p[0x2f6] == 1 && registered_em0a_locomotion_owner(s, p) &&
         registered_em0a_front_reaction(s, p) && completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]));
    /* 262AA8 also runs after 213710 enters the near bands. Only a
     * completed 435500[6,26] walk can reach them from the balcony. */
    const int partner_walk=s->pending_ai_pc==0x213710&&s->substate67_stage==79&&
        word(p+0x2f4)==0x10600&&r203_arrival_owner(s,p)&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&
        bound_recovery_row(s,dependency==0x208?0x1578:0x10c0);
    const int partner_chase=s->pending_ai_pc==0x213ea8&&s->substate67_stage==209&&
        half(p+0x2f4)==0x700&&p[0x2f6]==1&&p[0x2f7]<=1&&r203_arrival_owner(s,p)&&
        completed_registered_motion_call(s,0,10,2*p[0x17c3])&&
        bound_recovery_row(s,gh_enemy_chase_motion_row_00213ea8(dependency));
    const int r702_chase_choice =
        s->pending_ai_pc == 0x213ea8 && s->substate67_stage == 209 &&
        /* 2141C0 can run after 2705D8 returned the actor to idle at the wrap. */
        ((half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
         (!word(p + 0x2f4) &&
          (gh_r701_walk_binding(&s->runtime.motion->b) ||
           /*214184 may clear the selector for every registered R702
            *chase family before2141C0 reaches262AA8 in the same Move.
            *The unchanged own row/C1 and actual wrap prove the caller. */
           gh_r702_native_binding(&s->runtime.motion->b)) &&
          stride_wrapped(s->runtime.motion, p, s->runtime.motion->motion.frames))) &&
        p[0x17c3] <= 1 &&
        (gh_r702_native_binding(&s->runtime.motion->b) || gh_r701_walk_binding(&s->runtime.motion->b)) &&
        registered_stage6_owner(s, p) && !(enemy->entry.request.flags & 1u) && !s->runtime.timers->held &&
        !s->runtime.timers->loose && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, gh_enemy_chase_motion_row_00213ea8(dependency)) &&
        !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending;
    const int em0b = (s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 && p[0x2f6] == 1 &&
                      registered_r700_em0d_counter_call(s)) ||
                     (s->pending_ai_pc == 0x24da80 && (s->state1_phase == 22 || s->state1_phase == 37) &&
                      registered_r700_em0d_hurt_call(s)) ||
                     r700_em0d_getup_attack_call(s,p) ||
                     r700_wave_attack_owner(s, p) || registered_r400_choice(s, p) ||
                     (dependency == 0x21c && (stage_turn_choice(s, p) ||
                                              (r702_idle_choice_owner(s, p) && r203_held_shield(s, p)))) ||
                     (em08_em60_attack_choice(s, p) && word(p + 0x564) == 0x208) ||
                     r202_escort_choice_owner(s, p) || registered_r203_attack_choice(s, p) ||
                     (dependency == 0x21c && r203_held_shield(s, p) && registered_creep_attack(s, p)) ||
                     (s->substate67_stage == 79 && r203_shield_approach_return(s, p)) || partner_walk ||
                     partner_chase || r702_chase_choice;
    if(!em0b&&((dependency!=0x20a&&!gh_r702_md2_binding(&s->runtime.motion->b))||(room!=0x100&&!gate_em0a&&!arena_em0a&&!md2_owner)))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->substate67_stage==52||s->substate67_stage==61)return stop(s,0x273c38,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!isfinite(distance)||!isfinite(face))return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(number(word(p+0x16c0))>0||number(word(p+0x1734))>0){
        enemy_decision(p,0,number(word(p+0x16c0))>0?0x13:0x89,0);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    if((int32_t)word(manager+0x530)>0){
        if(!r202_escort_choice_owner(s,p)&&!r700_warning_owner(s,p))return stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status warning=arena_explosive_escape_0026e258(s,p,chosen);
        if(warning||*chosen)return warning;
    }
    if(distance>=16&&!(word(p+0x1644)&0x40000000u)&&(int32_t)word(p+0x16ec)<1){
        if((half(p+0x640)||p[0x1650]!=3)&&!gate_em0a&&!arena_em0a&&!md2_owner&&!em0b)
            return stop(s,0x26e588,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=enemy_home_range_0026e588(s,p,distance,chosen);
        if(status||*chosen)return status;
    }
    if(number(word(p+0x770))>0)enemy_decision(p,0,0x36,0);
    else{
        if((int16_t)half(s->player->bytes+0x54a)<=0||(word(work+0x5e4)&0x01000000u)||manager[0x5b5])
            return GH_ACTOR_MOTION_OK;
        if(manager[0x53d])enemy_decision(p,0,distance<2.25f?7:0x6c,distance<2.25f?1:0);
        else{
            if(distance<16&&!(route&0x40000000u)){
                if(s->player->size<0x69c||!s->player_aux_698_known||word(s->player->bytes+0x698))
                    return stop(s,0x262cdc,GH_ACTOR_MOTION_UNSUPPORTED);
                if(s->player_aux_698&&half(s->player_aux_698->bytes+0x2fe)==0x380){
                    put(p+0x16d4,route|0x40000000u);
                    enemy_decision(p,0,0x6c,1);
                    *chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
            }
            if(manager[0x53c])return GH_ACTOR_MOTION_OK;
            if(number(word(p+0x17cc))>0)enemy_decision(p,1,0x0f,0);
            else if((word(p+0x16d0)&2u)&&distance<49&&manager[0x53b])enemy_decision(p,0,0x6c,0);
            else{
                if(p[0x1864]||word(p+0x16dc)||(int32_t)word(manager+0x514)>0||
                   (!word(p+0x16ec)&&(int32_t)word(manager+0x510)>0)||
                   !(word(p+0x16d0)&0x200000u))return GH_ACTOR_MOTION_OK;
                float actor[3],target[3],turn;
                uint32_t pc=0;
                if(!position(&enemy->entry.object.view,actor)||!position(s->player,target))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                float height=fabsf(sub(actor[1],target[1]));
                if(fesetenv(&env))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                if(height>1.5f)return GH_ACTOR_MOTION_OK;
                memcpy(target,p+0x1690,12);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                    number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                const unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(fabsf(turn)>2.3561945f&&distance<6.25f){
                    enemy_decision(p,0,0x44,0);
                    *chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
                if(face>=1.3089969f&&(route&0x08000000u)){
                    uint32_t draw=0;
                    if(!s->selector_rear_pending&&heat<5&&face>1.3089969f){
                        if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                        if(draw&1u){
                            put(p+0x16d4,route|1u);
                            enemy_decision(p,0,8,1);
                            *chosen=1;
                            return GH_ACTOR_MOTION_OK;
                        }
                    }
                    if (s->selector_rear_pending || (p[0x17b9] >= 2 && p[0x17b9] < 4 && distance < 6.25f)) {
                      if (!s->selector_rear_pending) {
                        if (gh_game_mt_next_0030f348(&init->random, &draw))
                          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
                        s->selector_rear_pending = (draw & 3u) == 1;
                      }
                      if (s->selector_rear_pending) {
                        int clear;
                        const gh_actor_motion_status status = triangle_rear_clear_00273c38(s, p, &clear);
                        if (status)
                          return status;
                        s->selector_rear_pending = 0;
                        if (clear) {
                          enemy_decision(p, 0, 10, 1);
                          *chosen = 1;
                          return GH_ACTOR_MOTION_OK;
                        }
                      }
                    }
                    if(distance<=4&&!(route&0x10380u)){
                        enemy_decision(p,0,0x45,0);
                        *chosen=1;
                        return GH_ACTOR_MOTION_OK;
                    }
                    /* EM0A's jump-table slot enters 263214. When 268068
                     * returns zero, the original continues at 263464. */
                }
                static const float angular_limits[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
                if(fabsf(turn)>angular_limits[heat])return GH_ACTOR_MOTION_OK;
                return unarmed_attack_choice_00263514(s,p,distance,heat,chosen,md2_owner,em0b);
            }
        }
    }
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}
