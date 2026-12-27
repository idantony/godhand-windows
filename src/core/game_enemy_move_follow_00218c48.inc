/* 436660[10/11],436DF8->219BC4: after mode4 arrival, restore the
 * real idle98 C1, turn toward PL, and spend the original signed568 counter. */
static gh_actor_motion_status r408_bridge_arrival_wait(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if ((!r408_bridge_follower_owner(s, p) && !r507_em42_owner(s,p)) || half(p + 0x2f4) != 0x1300 || p[0x2f7] ||
      (p[0x2f6] != 10 && p[0x2f6] != 11))
    return stop(s, 0x219b74, GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned idle_row=r507_em42_owner(s,p)?0x35ccu:0x98u;
  if (!s->substate67_stage)
    s->substate67_stage = p[0x2f6] == 10 ? 110 : 111;
  if (s->substate67_stage == 110) {
    put(p + 0x16d0, (word(p + 0x16d0) | 2u) & ~0x8000u);
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(m->b.resource + idle_row), word(m->b.resource + idle_row+4), 0, 10, 0, 1);
      if (z)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(call);
    if (z)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, z);
    put_half(p + 0x568, 150);
    p[0x2f6] = 11;
    s->substate67_stage = 111;
  }
  if (s->substate67_stage == 111) {
    if (!completed_registered_motion_call(s, 0, 10, 0) || !bound_recovery_row(s, idle_row))
      return stop(s, 0x219d9c, GH_ACTOR_MOTION_UNSUPPORTED);
    float from[3], to[3], turn;
    fenv_t env;
    const float rate = number(word(p + 0x5a8)), wr = number(word((const uint8_t *)e->b.entry.work + 0x55c));
    if (!position(&e->entry.object.view, from) || !position(s->player, to) || !isfinite(rate) ||
        !isfinite(wr) || !set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target_status z =
        gh_player_target_angle_002da038(s->elf, s->elf_bytes, from, to, number(word(p + 0x104)),
                                        mul(mul(rate, number(0x3dc90fdb)), wr), &turn, &pc);
    float yaw = z ? 0 : add(number(word(p + 0x104)), turn);
    if (fesetenv(&env) || z || gh_id_angle_reference_001f7d48(yaw, &yaw))
      return stop(s, pc ? pc : 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x104, bits(yaw));
    put(p + 0x16d0, word(p + 0x16d0) | 0x400u);
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->substate67_stage = 112;
  }
  if (s->substate67_stage == 112) {
    if (gh_player_root_rotation_0014f9f0(&e->entry.object.view, e->b.entry.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 113;
  }
  if (s->substate67_stage == 113) {
    if (gh_player_root_translation_0014f928(&e->entry.object.view, e->b.entry.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    const uint16_t tick = (uint16_t)(half(p + 0x568) - 1u);
    put_half(p + 0x568, tick);
    if ((int16_t)tick < 0)
      s->substate67_stage = 114;
    else {
      if (number(word(p + 0x16c0)) > 0)
        p[0x2f6] = 0;
      s->substate67_stage = 5;
    }
  }
  if (s->substate67_stage == 114) {
    gh_actor_motion_status z = choose_after_substate_002705d8(s, p);
    if (z)
      return z;
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
static int r403_em06_follow_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      p != s->enemy->entry.object.view.bytes || s->pending_ai_pc != 0x218c48 || word(p + 0x16c4) != 3 ||
      !positive_hp(p) || !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !gh_r403_em06_resource(&s->runtime.motion->b, 0) ||
      word(p + 0x6ec) || s->enemy->timers.loose || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_handle)
    return 0;
  const gh_enemy_timers *t = &s->enemy->timers;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(t);
  if (word(p + 0x564) == 0x21c) {
    if (!held || !held->weapon || held->weapon->kind != 0x366 || held->attach_stage != 5 ||
        held != gh_enemy_timers_held_weapon_runtime_at(t, held->weapon->handle) ||
        held->parent != &s->enemy->entry.object.view ||
        held->parent_model != &s->enemy->entry.initialize.model.model ||
        !gh_enemy_entry_model_requests_weapon(held->parent_model, 0x366))
      return 0;
  } else if (held || t->held || word(p + 0x6f0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r403_em06_follow_directory(&m->b);
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  if (gh_r403_em06_follow_row(m))
    return 1;
  if (half(p + 0x2f4) != 0x1300 || p[0x2f6] || p[0x2f7])
    return 0;
  const unsigned landing = gh_r403_em06_jump_base(&m->b) + 8;
  return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, landing) &&
         m->motion.frames && card_attack_ended(m, p, m->motion.frames, half(p + 0x3ac));
}
static gh_actor_motion_status advance_substate13_00218c48(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    /*436660 dispatches phase10/11 before436690 reads home mode.
     * Scripted0/4 handoff retains this real98 wait; no rebind or timer reset. */
    if((r408_bridge_follower_owner(s,p)||r507_em42_owner(s,p))&&(p[0x2f6]==10||p[0x2f6]==11))
      return r408_bridge_arrival_wait(s,p);
    const unsigned stamp=half(p+0x640);
    const uint32_t mode=word(p+0x16c4);
    /* A damaged exchanged identity must not fall back to the legacy200 gate. */
    if(mode==8&&enemy->entry.request.dependency_kind==0x200&&
       (enemy->entry.request.dependency_flags&1u)&&!registered_exchanged_pickup_owner(s,p))
        return stop(s,0x218c48,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 436690[0] -> 218D04: unarmed EM00 uses C0/C4, EM02 and EM03
     * variant zero use 4366E0 -> 218DA4 -> 660/664. Keep this pair
     * when checking a resumed call after 219434 changed the state. */
    /* 436690[6] -> 218D04. The 200 default uses C0/C4; 202/203
     * variant 0 use 660/664. 219364 then tests the native +6EC.
     * 436F00[6] -> 219EE0 clears bit 1 and returns to 2112F0. */
    /* 436690[2] shares the walk setup. Its 436F00[2] tail is 219F20
     * (choice) and the moving branch additionally tests the player ray. */
    /* 436690[2,6] -> 218D04, 4366E0[20A - 202] -> 218E68.
     * Only mode 14 takes the alternate SEQ at 848. */
    const int md2_walk=(mode==2||mode==6)&&registered_em0a_locomotion_owner(s,p)&&
        !enemy->timers.room_weapon_factory&&registered_own_motion_resource(s);
    /* The exchanged EM27 walker below uses C0/C8, never 660/664. */
    const int r604_walk=r604_mode2_walk_owner(s,p);
    /* 436690[2] -> 218D04, then 4366E0[205-202] -> 218F0C.
     * The airborne EM05 uses 1578/157C after its 15C4 landing. */
    const int em05_walk = mode == 2 && dependency == 0x205 && r206_landed_em05(s, p) &&
                          (word(p + 0x2f4) != 0x1300 || s->substate67_stage >= 95 ||
                           (completed_registered_motion_call(s, 0, 3, 0) && bound_recovery_row(s, 0x15c4)));
    const int r206_walk=registered_r206_walk_owner(s,p);
    unsigned deck_seq = 0;
    const unsigned deck_row =
        mode == 2 && work->room == 0x501 && registered_motion(&s->runtime) &&
                registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
                registered_stage6_owner(s,p) && !gh_enemy_timers_room_weapon(&enemy->timers)
            ? gh_r501_deck_walk_row(&motion->b, &deck_seq)
            : 0;
    const unsigned at07_goto_row = mode == 2 && s->runtime.entry == &enemy->entry &&
                                           s->runtime.motion == motion && registered_motion(&s->runtime) &&
                                           registered_own_motion_resource(s) && !enemy->timers.held &&
                                           !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
                                           !enemy->timers.room_weapon_factory
                                       ? gh_r200_at07_goto_row(&motion->b)
                                       : 0;
    /* R402 EMS0's original mode6 home walk: 4366E0[240-202]
     * is218D30 (C0/C4), followed by436F00[6]->219EE0. */
    const int r402_home_walk = mode == 6 && r402_md0_default_grab_owner(s, p) &&
                               !enemy->timers.room_weapon_factory && !enemy->timers.room_weapon_stage &&
                               !enemy->timers.room_weapon_drop_stage;
    const int r408_follower = r408_bridge_follower_owner(s, p) && (mode == 0 || mode == 4 || mode == 15);
    const int r406_home = mode == 6 && work->room == 0x406 && gh_r406_ranged_binding(&motion->b) &&
                          s->runtime.entry == &enemy->entry && s->runtime.motion == motion &&
                          s->runtime.timers == &enemy->timers && actor->bytes == p &&
                          registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
                          !invalid_registered_motion_witness(s) && positive_hp(p) && !enemy->timers.held &&
                          !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
                          !enemy->timers.room_weapon_factory && !word(p + 0x6ec) && !word(p + 0x6f0);
    const int r507_walk=r507_em42_owner(s,p)&&(mode==0||mode==2||mode==4||mode==6);
    const int r301_em70_walk=(mode==0||mode==2||mode==6)&&
        gh_r301_em70_home_resource(&motion->b)&&registered_home_owner(s,p);
    const int walk_owner =
        r301_em70_walk || r507_walk || r408_follower || r406_home || r402_home_walk || at07_goto_row || deck_row ||
        ((mode == 2 || mode == 6) && gh_r501_em17_binding(&motion->b) && registered_stage6_owner(s, p)) ||
        em05_walk || r206_walk || r604_walk || md2_walk ||
        (dependency != 0x227 && (mode == 6 || mode == 2) && registered_home_owner(s, p));
    /* 436690[3] -> 218FC4, 4368E0[244-202] -> 219010. */
    const int r403_pursuit=r403_em06_follow_owner(s,p);
    const int mixed_pursuit = work->room == 0x803 && mode == 3 && dependency == 0x244 && !stamp &&
                              p[0x1650] == 35 && !p[0x17c3] && !word(p + 0x6ec) && !word(p + 0x6f0) &&
                              gh_enemy_mixed_matches_runtime(&enemy->entry.request, 0x803, dependency) &&
                              registered_stage6_owner(s, p);
    const int em1f_clone_home =
        mode == 6 && walk_owner && gh_enemy_entry_model_is_em1f_clone(motion->b.model);
    /*436690[6]->218D04,4366E0[21F-202]->218F48.
     * The original home walk is3430/3434, never default660/664. */
    /*436690[2/6]->218D04; initial201 is below4366E0's202 lower
     * bound and takes218D30 C0/C4.219434 may already write0800v1
     * before436F00[2]->219F20 invokes the same arrival chooser. */
    const unsigned r600_walk_row =
        ((mode == 2 || mode == 6) && gh_r600_initial_resource_state(&motion->b, 0) &&
         registered_stage6_owner(s, p))
            ? 0xc0
        : ((mode == 2 || mode == 6) && gh_r501_em17_binding(&motion->b) && registered_stage6_owner(s, p))
            ? 0x660
            : r600_reinforcement_walk_row(s, p);
    const unsigned r607_goto_row=(mode==2||mode==6)?r607_lighter_goto_row(s,p):0;
    /*4366E0[224-202] ->218F0C: mode2/6 uses1578/157C,
     * rather than the generic MD4 660 fallback. */
    const unsigned md4_goto =
        (mode == 2 || mode == 6) && (gh_r700_em24_recovery_binding(&motion->b) ||
                                     (dependency == 0x206 && gh_r201_wave456_resource(&motion->b)))
            ? 0x1578u
            : 0;
    /* REL0E44/0E68 use mode 0. 4366E0 sends the exchanged EM1E
     * to 218E00 and the MD0 recipient to 218D30. */
    const unsigned street = (mode == 0 || mode == 2 || mode == 6) && r300_street_owner(s, p) &&
                                    r300_home_equipment(s) && !enemy->timers.loose && !word(p + 0x6ec)
                                ? r300_destination_row(dependency)
                                : 0;
    const size_t destination_row = r301_em70_walk ? 0x2154u : r507_walk ? 0x35e4u : r403_pursuit ? gh_r403_em06_follow_directory(&motion->b)
                                   : r408_follower                                       ? 0xc0u
                                   : r406_home                                         ? 0x25ecu
                                   : r402_home_walk                                    ? 0xc0u
                                   : street                                            ? street
                                   : at07_goto_row                                     ? at07_goto_row
                                   : (walk_owner && gh_r201_solo_resource(&motion->b)) ? 0xd10
                                   : md4_goto                                          ? md4_goto
                                   : deck_row                                          ? deck_row
                                   : r607_goto_row                                     ? r607_goto_row
                                   : r600_walk_row                                     ? r600_walk_row
                                   : em1f_clone_home                                   ? 0x3430
                                   : mixed_pursuit                                     ? 0x35d4
                                   : em05_walk                                         ? 0x1578
                                   : r206_walk                                         ? 0x10c0
                                   : r604_walk                                         ? 0xc0
                                   : md2_walk                                          ? 0x840
                                   : walk_owner && enemy->timers.held                  ? 0x4b8
                                   : (mode == 0 || walk_owner) ? (dependency == 0x200 ? 0xc0 : 0x660)
                                                               : (dependency == 0x200 ? 0xb0 : 0x650);
    const size_t destination_seq=street && dependency==0x22b ? 0xc8 : at07_goto_row?
        destination_row+gh_r200_at07_goto_sequence_word(&motion->b):deck_row?deck_seq:destination_row+4;
    const gh_actor_motion_call *destination_call=&s->substate67_motion;
    const int destination_resume=s->substate67_stage>=95&&s->substate67_stage<=104&&
        destination_call->active&&destination_call->complete&&destination_call->current==motion&&
        destination_call->next.resource==enemy->entry.resource.bytes&&
        enemy->entry.resource.bytes&&enemy->entry.resource.file_extent_known&&
        enemy->entry.resource.file_extent<=enemy->entry.resource.size&&
        enemy->entry.resource.file_extent>=destination_row+8&&
        destination_call->motion_offset==word(enemy->entry.resource.bytes+destination_row)&&
        destination_call->candidate_offset==word(enemy->entry.resource.bytes+destination_seq);
    /* Original mode1 (the deferred 295F80 destination) shares this handler
     * across registered unarmed defaults. 436690 selects 218FC4, whose
     * dependency table selects B0/B4 or 650/654, not the mode0 walk rows. */
    const int registered_destination =
        ((mode <= 1 && registered_unarmed_destination_kind(s, p, mode)) ||
         (street && mode == 0 &&
          (destination_resume ||
           /* 240A9C resumes the interrupted mode-zero destination through
            * 2705D8. The carrier still owns the ended landing, not idle. */
           (!p[0x2f6] && dependency == 0x22b && !stamp && p[0x436] &&
            completed_registered_motion_call(s, 0, 3, 0) && bound_recovery_row(s, 0x10c)) ||
           (!p[0x2f6] && bound_recovery_row(s, gh_enemy_home_row(dependency, 0, 1, 0)) &&
            completed_registered_motion_call(s, 0, 0, 0)) ||
           (p[0x2f6] == 1 && r300_destination_bound(s, dependency))))) &&
        ((half(p + 0x2f4) == 0x1300 && p[0x2f6] <= 1 && !p[0x2f7]) || destination_resume);
    const int street_walk =
        street && mode != 0 &&
        (destination_resume || (half(p + 0x2f4) == 0x1300 && !p[0x2f7] &&
                                (!p[0x2f6] || (p[0x2f6] == 1 && r300_destination_bound(s, dependency)))));
    const int registered_walk =
        street_walk ||
        (walk_owner &&
         (destination_resume ||
          (half(p + 0x2f4) == 0x1300 && !p[0x2f7] &&
           (!p[0x2f6] || (p[0x2f6] == 1 && !(motion->original_call.flags & ~2u) &&
                          completed_registered_motion_call(s, 0, 10, motion->original_call.flags) &&
                          (deck_row ? motion->motion.offset == word(motion->b.resource + deck_row) &&
                                          motion->sequence_offset == word(motion->b.resource + deck_seq)
                           : at07_goto_row ? gh_r200_at07_walk_bound(motion)
                                           : bound_recovery_row(s, destination_row)))))));
    /* Original436690 mode3 shares mode1's 218FC4 dependency row table.
     * Its tail additionally performs the original near-player ray/choice. */
    const int registered_pursuit=(r403_pursuit||mixed_pursuit||(dependency==0x200&&
        registered_unarmed_destination_kind(s,p,3)))&&
        ((half(p+0x2f4)==0x1300&&p[0x2f6]<=1&&!p[0x2f7])||destination_resume);
    const int r202_escape=r202_escort_escape_owner(s,p);
    const int explosive_escape=mode==7&&p[0x2f7]<=1&&
        (r202_escape||r700_warning_owner(s,p)||r101_arena_em0f(enemy)||wave4_explosive_owner(s,p));
    const int r105=mode==2&&r105_battle_enemy(work,p);
    const int area11=work->room==0x102&&mode==2&&
        ((stamp==0x17&&dependency==0x202)||(stamp==7&&dependency==0x200));
    const int gate=r102_gate_reinforcement(work,p);
    const int arena=gh_enemy204_is_r103_entry(&enemy->entry.request,work->room);
    const int arena_boss=arena&&stamp<2&&mode==3;
    const int arena_reinforcement=arena&&stamp>=2&&mode==2;
    /* AT02 uses its original approach and both west waves can walk to their camera destination. */
    const int at2=r100_at2_enemy(work,p);
    const int camera_walk=registered_destination||((at2||r100_at3_enemy(work,p))&&mode==0);
    const int approach=(registered_walk&&mode==2)||registered_pursuit||r105||area11||gate||arena_boss||arena_reinforcement||(at2&&mode==2);
    const int r102=r102_route_runner(work,p)&&(mode==0||mode==10||mode==11||mode==12);
    if(r102&&(s->substate67_stage>=110||(s->substate67_stage==0&&(p[0x2f6]==10||p[0x2f6]==11))))
        return advance_r102_route_wait(s,p,1);
    const int em00=dependency==0x200&&((stamp==10&&p[0x1650]==5)||
        (stamp==3&&p[0x1650]==2)||(stamp==20&&!p[0x1650]));
    const int em02_home=dependency==0x202&&((stamp==4&&p[0x1650]==2)||at2);
    const int em0a=dependency==0x20a&&stamp==0&&p[0x1650]==3;
    const int em0a_formation=em0a&&mode==9;
    const int r102_em00=work->room==0x102&&dependency==0x200;
    const int east_em27_home=mode==6&&r102_east_em27(work,p);
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    const gh_om_object *return_object=east_em27_home&&!held?gh_enemy_timers_room_weapon(&enemy->timers):NULL;
    const int returning_attached=return_object&&gh_registered_em27_home363(
        &enemy->entry.initialize.model.model,&return_object->view)==return_object;
    const int r101_armed=mode==6&&r101_em03_stamp13(work->room,p)&&
        held&&held->weapon&&held->weapon->kind==0x361;
    const int r101_home=mode==6&&(r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||r101_em02_stamp5(work->room,p)||r101_armed);
    const int r102_home=mode==6&&(r102_em00||east_em27_home||r102_gate_actor(work,p)||r102_at0b_em02(work,p));
    /* 436690 sends modes 6 and 8 through 218D04. The exchanged
     * dependency uses 436774 -> 218D5C for both, but only mode 8 picks up. */
    const int r105_return=mode==6&&work->room==0x105&&s->runtime.entry==&enemy->entry&&
        s->runtime.motion==motion&&registered_motion(&s->runtime)&&
        gh_enemy_entry_model_is_r105_em27(motion->b.model);
    /* The two unarmed gate guards also retain their own assigned
     * drop when 2705D8 sends them back through the EM27 walk. */
    const int street_return=mode==6&&(registered_north_exchange(s,p)||registered_gate_unarmed(s,p));
    const int exchanged_owner=(street_return||r105_return||registered_exchanged_pickup_owner(s,p))&&!word(p+0x6ec)&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers);
    const int exchanged_walk=exchanged_owner&&completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
        motion->motion.offset==word(enemy->entry.resource.bytes+0xc0)&&
        motion->sequence_offset==word(enemy->entry.resource.bytes+0xc8);
    const int exchanged_resume=exchanged_owner&&s->substate67_stage>=95&&s->substate67_stage<=104&&
        s->substate67_motion.complete&&s->substate67_motion.current==motion&&
        exchanged_walk;
    const int exchanged_route=exchanged_owner&&
        ((half(p+0x2f4)==0x1300&&!p[0x2f7]&&
          (!p[0x2f6]||(p[0x2f6]==1&&exchanged_walk)))||exchanged_resume);
    /* The placed MD0 retains its assigned drop while turning back.
     * 218C48 uses C0/C8 here, even when C0/C4 was active in pursuit. */
    const int placed_home=exchanged_route&&(street_return||r105_return);
    /* 436690[8] -> 218D04 -> 218D30. The ordinary MD0 walk
     * reads C0/C4. Its exchanged counterpart above takes C0/C8. */
    const int pickup_owner=mode==8&&registered_unarmed_em00_choice_owner(s,p)&&
        registered_own_motion_resource(s)&&!enemy->timers.held&&!enemy->timers.room_weapon_factory;
    const int pickup_walk=pickup_owner&&completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
        bound_recovery_row(s,0xc0);
    const int ordinary_pickup=pickup_owner&&
        ((half(p+0x2f4)==0x1300&&!p[0x2f7]&&(!p[0x2f6]||(p[0x2f6]==1&&pickup_walk)))||
         (s->substate67_stage>=95&&s->substate67_stage<=104&&s->substate67_motion.complete&&
          s->substate67_motion.current==motion&&pickup_walk));
    /* Actual ELF436690[8]=218D04,4366E0[243-202]=218DF0:
     * lw v1,35E4(v0); lw a0,35E8(v0). The genuine mode8 pickup
     * destination and 436F00 tail remain in the shared implementation. */
    const int r802_pickup = mode == 8 && s->runtime.entry == &enemy->entry && s->runtime.motion == motion &&
                            actor->bytes == p && gh_r802_take19_binding(&motion->b) &&
                            (dependency == 0x242 || dependency == 0x243) &&
                            registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
                            positive_hp(p) && p[0x17c3] <= 1 && !p[0x2f7] && !word(p + 0x6ec) &&
                            !word(p + 0x6f0) && !enemy->timers.held && !enemy->timers.loose &&
                            ((!s->substate67_stage && half(p + 0x2f4) == 0x1300 && p[0x2f6] <= 1 &&
                              (!p[0x2f6] || (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                                             bound_recovery_row(s, 0x35e4)))) ||
                             (s->substate67_stage >= 94 && s->substate67_stage <= 104));
    /*4366E0[225-202]->218E2C supplies the native EM25 walk3CA0.
     * Mode8 keeps the original destination/arrival/pickup tail. */
    const int em25_pickup = mode == 8 && gh_r702_em25_binding(&motion->b) &&
                            registered_own_motion_resource(s) && registered_stage6_owner(s, p) &&
                            positive_hp(p) && s->runtime.entry == &enemy->entry &&
                            s->runtime.motion == motion && actor->bytes == p && !enemy->timers.held &&
                            !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
                            !enemy->timers.room_weapon_factory && p[0x17c3] <= 1 && !p[0x2f7] &&
                            ((!s->substate67_stage && half(p + 0x2f4) == 0x1300 && p[0x2f6] <= 1 &&
                              (!p[0x2f6] || (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                                             bound_recovery_row(s, 0x3ca0)))) ||
                             (s->substate67_stage >= 94 && s->substate67_stage <= 104));
    const int pickup_route =
        em25_pickup || r802_pickup || ordinary_pickup || ((r102_em00 || exchanged_route) && mode == 8);
    /* The R200 opening actors use mode 6 and their original home-walk clip pairs. */
    const int r200_em1a_home=dependency==0x21a&&!stamp&&!p[0x1650];
    const int r200_home=work->room==0x200&&mode==6&&
        ((dependency==0x201&&stamp==0x0d)||(dependency==0x20c&&stamp==0x0c)||
         gh_r200_square_resource(&s->runtime.motion->b)||r200_em1a_home||
         (dependency==0x200&&gh_r200_creep05_resource(&s->runtime.motion->b)&&half(p+0x2f4)==0x1300&&
          p[0x2f6]<=1&&!p[0x2f7]&&gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)));
    if(!registered_walk&&!r102&&!approach&&!camera_walk&&!explosive_escape&&!r101_home&&!r102_home&&!placed_home&&!pickup_route&&!r200_home&&(work->room!=0x100||
       (!em0a_formation&&(mode!=6||(dependency!=0x203&&!em00&&!em02_home&&!em0a)))))
        return stop(s,0x218c48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|0x400u);
        if(p[0x2f6]>1||(p[0x2f7]&&!explosive_escape))
            return stop(s,0x218ca8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]?95:94;
    }
    if(s->substate67_stage==94){
      if (!r102 &&
          (word(p + 0x6ec) || (!registered_walk && !r403_pursuit && !r200_home && !r101_armed &&
                               !returning_attached && gh_enemy_timers_weapon_kind(&enemy->timers))))
        return stop(s, 0x219364, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_object_view *resource = &enemy->entry.resource;
      gh_actor_motion_call *call = &s->substate67_motion;
      if (!call->active) {
        /* Modes 0, 2, 6 and 8 use the same dependency table. Mode 3
             * uses 10B0/10B4 for the EM14 and EM15 walking animation. */
        size_t row = dependency == 0x200                                      ? 0xc0
                     : (em0a || (arena_reinforcement && dependency == 0x20a)) ? 0x840
                                                                              : 0x660;
        if (registered_destination || registered_pursuit || registered_walk)
          row = destination_row;
        if (r802_pickup)
          row = 0x35e4;
        if (em25_pickup)
          row = 0x3ca0;
        if (r200_home)
          row = dependency == 0x20c ? 0x1ec4 : r200_em1a_home ? 0x10c0 : dependency == 0x202 ? 0x660 : 0xc0;
        /* Mode 7 uses 436AE0, not the pursuit table at 4366E0. */
        if (explosive_escape)
          row = r700_warning_owner(s, p) ? gh_r700_warning_row(&motion->b)
                : r202_escape            ? 0x1578
                : dependency == 0x227    ? 0x114
                                         : 0xd10;
        if (arena_boss)
          row = 0x10b0;
        if (r101_armed)
          row = 0x4b8;
        if (r102)
          row = held ? (held->weapon->kind == 0x3b7 ? 0x4f4 : 0x4b8) : word(p + 0x6ec) ? 0x4b8 : 0xd10;
        /* 436774 dispatches EM27 to 218D5C and its C0/C8 pair. */
        if (east_em27_home || exchanged_route)
          row = 0xc0;
        /* 219360 overrides the dependency row after dispatch. A live
             * attached OM363 follows 21936C..219384, selecting 4B8/4BC. */
        if (returning_attached)
          row = 0x4b8;
        const size_t candidate =
            (street || at07_goto_row) ? destination_seq
            : deck_row ? deck_seq
                       : row + (((east_em27_home && !returning_attached) || exchanged_route) ? 8 : 4);
        if (!resource->bytes || !resource->file_extent_known || resource->file_extent < candidate + 4 ||
            resource->file_extent > resource->size || motion->b.resource != resource->bytes)
          return stop(s, 0x219358, GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
            call, motion, &motion->b, word(resource->bytes + row), word(resource->bytes + candidate),
            /* 2193B4 sets t1=0 for both arena escape rows. */
            0, 10, p[0x17c3] ? 2 : 0,
            (r200_home && dependency == 0x202) || r202_escape ||
                (explosive_escape && (work->room == 0x101 || r700_warning_owner(s, p))) ||
                (!r101_home && !r200_home && !explosive_escape));
        if (status)
          return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
      }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,90);
        p[0x2f6]=1;
        s->substate67_stage=95;
    }
    if(s->substate67_stage==95){
        float origin[3],target[3],angle;
        memcpy(target,p+(mode==12?0x16b0:0x16a0),12);
        const float yaw=number(word(p+0x104));
        if(!position(actor,origin)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(angle)>number(0x3fc90fdb)){
            enemy_decision(p,0,8,1);
            put(p+0x16d4,word(p+0x16d4)|1u);
        }else{
            const float rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!isfinite(rate)||!isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3ec90fdb)),work_rate);
            gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&angle,&pc);
            float next=status?0:add(yaw,angle);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=96;
    }
    if(s->substate67_stage==96){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=97;
    }
    if(s->substate67_stage==97){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=98;
    }
    if(s->substate67_stage==98){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=99;
    }
    if(s->substate67_stage==99){
        float origin[3],home[3];
        memcpy(home,p+0x16b0,12);
        const float timer=number(word(p+0x16c0));
        if(!position(actor,origin)||!isfinite(home[0])||!isfinite(home[1])||
            !isfinite(home[2])||!isfinite(timer))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        const int arrived=distance_xz(home,origin)<1.0f&&ordered_abs(sub(home[1],origin[1]))<1.0f;
        if(fesetenv(&env))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer<=0||arrived){
            put(p+0x16c0,0);
            if(pickup_route&&timer>0){
                enemy_decision(p,0,0x73,0);
                s->substate67_stage=5;
            } else if ((r408_follower || r507_walk) && mode == 4) {
              p[0x2f4] = 0;
              p[0x2f5] = 0x13;
              p[0x2f6] = 10;
              s->substate67_stage = 5;
            } else if (r408_follower && mode == 15) {
              put(p + 0x16d0, word(p + 0x16d0) & ~0x20000000u);
              const gh_game_title_player *near = NULL;
              gh_actor_motion_status z = gh_enemy_find_ema2_near_00292dc8(enemy->b.entry.init, actor, 3,
                                                                          s->elf, s->elf_bytes, &near, &pc);
              if (z)
                return stop(s, pc ? pc : 0x292dc8, z);
              if (near) {
                enemy_decision(p, 0, 0x71, 1);
                s->substate67_stage = 5;
              } else {
                put(p + 0x16d4, word(p + 0x16d4) | 1u);
                s->substate67_stage = 104;
              }
            } else if ((r301_em70_walk && (mode == 0 || mode == 2)) ||
                       ((r408_follower || r507_walk) && mode == 0) || approach || camera_walk || explosive_escape ||
                       pickup_route || (r102 && mode == 0)) {
              put(p + 0x16d4, word(p + 0x16d4) | 1u);
              s->substate67_stage = 104;
            } else if (r102) {
              if (mode == 12) {
                p[0x2f4] = 0;
                p[0x2f5] = 0x13;
                p[0x2f6] = 10;
              } else {
                put(p + 0x16d0, word(p + 0x16d0) & ~0x20000000u);
                if (mode == 10)
                  p[0x1650] = 4;
                enemy_decision(p, 0, mode == 10 ? 1 : 0x14, 0);
              }
              s->substate67_stage = 5;
            } else {
              if (em0a_formation)
                enemy_decision(p, 0, 0x66, 2);
              else {
                enemy_decision(p, 0, 3, 0);
                put(p + 0x16d0, word(p + 0x16d0) & ~2u);
              }
              s->substate67_stage = 5;
            }
        }else s->substate67_stage=approach?101:100;
    }
    if(s->substate67_stage==101){
        const float distance=number(word(p+0x618));
        if(!isfinite(distance)||distance<0)return stop(s,0x219eac,GH_ACTOR_MOTION_UNSUPPORTED);
        if(distance<25){
            gh_scene_ray_request ray={.mask=7,.segmented=1};
            if(!position(actor,ray.from)||!position(s->player,ray.to))
                return stop(s,0x219ed0,GH_ACTOR_MOTION_UNSUPPORTED);
            ray.from[3]=ray.to[3]=1;
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
            ray.from[1]=add(ray.from[1],0.5f);
            ray.to[1]=add(ray.to[1],0.5f);
            if(fesetenv(&env))return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
            int hit;
            if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))
                return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!hit){
                put(p+0x16c0,0);
                put(p+0x16d0,word(p+0x16d0)|2u);
                put(p+0x16d4,word(p+0x16d4)|1u);
                s->substate67_stage=102;
            }
        }
        if(s->substate67_stage==101)s->substate67_stage=100;
    }
    if(s->substate67_stage==102||s->substate67_stage==104){
        const int arrived=s->substate67_stage==104;
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=arrived?5:100;
    }
    if(s->substate67_stage==100){
        int selected;
        gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=!selected&&(registered_walk||r102_home||placed_home||pickup_route||approach||camera_walk||r102||r200_home||explosive_escape)?103:5;
    }
    if(s->substate67_stage==103){
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
