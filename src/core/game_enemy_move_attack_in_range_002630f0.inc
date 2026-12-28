static gh_actor_motion_status attack_in_range_002630f0(gh_enemy202_move *s, uint8_t *p, float distance,
                                                       int *chosen)
{
  gh_enemy_actor *enemy = s->enemy;
  const uint8_t *work = (const uint8_t *)enemy->b.entry.work;
  float actor[3], player[3], target[3], turn;
  uint32_t pc = 0, draw;
  if (!position(&enemy->entry.object.view, actor) || !position(s->player, player))
    return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x2630f0, GH_ACTOR_MOTION_CALLEE);
  const float height = ordered_abs(sub(actor[1], player[1]));
  const float remaining = sub(number(word(p + 0x171c)), number(word(p + 0x5a8)));
  if (fesetenv(&env) || !isfinite(height) || !isfinite(remaining))
    return stop(s, 0x2630f0, GH_ACTOR_MOTION_CALLEE);
  if (height > 1.5f)
    return GH_ACTOR_MOTION_OK;
  memcpy(target, p + 0x1690, 12);
  if (gh_player_target_angle_002da038(s->elf, s->elf_bytes, actor, target, number(word(p + 0x104)),
                                      number(0x40490fdb), &turn, &pc))
    return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((r704_approach_choice_owner(s, p) || r704_float_choice_owner(s, p) ||
       r704_sidestep_choice_owner(s, p) || r704_turn_choice_owner(s, p)) &&
      number(word(p + 0x16e4)) <= 0 && ordered_abs(turn) > number(0x3f060a92) && distance < 25) {
    if (word(p + 0x16d4) & 0x20000000u) {
      if (distance < 12.25f) {
        put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
        enemy_decision(p, 0, 0x9e, 0);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
    } else {
      uint32_t rear_draw;
      if (gh_game_mt_next_0030f348(&enemy->b.entry.init->random, &rear_draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      enemy_decision(p, 0, (rear_draw & 3u) ? 0x44 : 0x2f, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
  }
  if (word(p + 0x564) == 0x20c &&
      (gh_enemy201_is_r200_entry(&enemy->entry.request, enemy->b.entry.work->room) ||
       r301_em0c_choice_owner(s, p))) {
    const gh_actor_motion_status status =
        gh_enemy_em0c_near_choice_00263214(&enemy->entry, distance, turn, chosen);
    if (status || *chosen)
      return status;
  }
  if (r804_turn_choice(s, p) || (em08_em60_attack_choice(s, p) && word(p + 0x564) == 0x260) ||
      r602_turn_choice(s, p) || r602_front_hurt_choice(s, p) || r602_hold5d_choice(s, p) ||
      r806_turn_choice(s, p) || late_boss_sidestep_choice(s, p) || late_boss_choice_owner(s, p) ||
      late_boss_approach_choice(s, p)) {
    const gh_actor_motion_status late_status = late_boss_rear_choice(s, p, distance, turn, chosen);
    if (late_status || *chosen)
      return late_status;
  }
  const unsigned heat = heat_category(s);
  if (!heat)
    return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
  const uint32_t route = word(p + 0x16d4);
  const float face = number(word(p + 0x760));
  if (!isfinite(face))
    return stop(s, 0x268068, GH_ACTOR_MOTION_BOUNDS);
  gh_game_mt random = enemy->b.entry.init->random;
  if (face >= number(0x3fa78d36) && (route & 0x08000000u)) {
    if (heat < 5 && face > number(0x3fa78d36)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw & 1u) {
        enemy->b.entry.init->random = random;
        put(p + 0x16d4, route | 1u);
        enemy_decision(p, 0, 8, 1);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
    }
    if (p[0x17b9] >= 2 && p[0x17b9] < 4 && distance < 6.25f) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if ((draw & 3u) == 1) {
        gh_scene_ray_request ray = {.mask = 1, .segmented = 1};
        float matrix[16];
        memcpy(matrix, p + 0x80, sizeof(matrix));
        if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){0, 0.5f, 0}, ray.from) ||
            gh_scene_at_apply_world_001508d8(matrix, (const float[3]){0, 0.5f, -6}, ray.to))
          return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
        int hit;
        if (gh_scene_ray_query_00131e10(enemy->b.actors, &ray, &hit, &pc))
          return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!hit) {
          enemy->b.entry.init->random = random;
          enemy_decision(p, 0, 10, 1);
          *chosen = 1;
          return GH_ACTOR_MOTION_OK;
        }
      }
    }
  }
  static const float actor_limit[] = {0, 0.5235988f, 1.0471976f, 1.2217305f, 1.5707964f, 2.3561945f};
  static const float player_limit[] = {0, 1.0471976f, 1.5707964f, 2.3561945f, 2.3561945f, 3.1415927f};
  if (ordered_abs(turn) > actor_limit[heat]) {
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if (r103_arena_boss(&enemy->entry))
    return boss_attack_range_00263ad0(s, p, distance, height, actor, player, heat, random, chosen);
  if (gh_player_target_angle_002da038(s->elf, s->elf_bytes, player, actor,
                                      number(word(s->player->bytes + 0x104)), number(0x40490fdb), &turn,
                                      &pc))
    return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
  /* Runtime20F/226 use444330[dep-208] ->263584, then
     *444770[dep-200] ->265AF4/265BE4 and the independent far table
     *444BD0[dep-205] ->266FFC/26711C. Their native selector already
     *exists; the common in-range caller must reach it before264130's
     *unrelated18 admission. Preserve prior actor-facing probe draws. */
  if (r700_wave_attack_owner(s, p)) {
    enemy->b.entry.init->random = random;
    return r700_wave_attack_choice(s, p, distance, ordered_abs(turn), heat, chosen);
  }
  if (r202_melee_owner(s, p, 0x16) || r202_ai_choice_owner(s, p))
    return r202_boss_attack(s, p, distance, turn, height, heat, random, chosen);
  if (gh_enemy203_is_r104_entry(&enemy->entry.request, enemy->b.entry.work->room))
    return r104_boss_attack(s, p, distance, turn, height, heat, random, chosen);
  if (r804_turn_choice(s, p) || (em08_em60_attack_choice(s, p) && word(p + 0x564) == 0x260) ||
      r602_turn_choice(s, p) || r602_front_hurt_choice(s, p) || r602_hold5d_choice(s, p) ||
      r806_turn_choice(s, p) || late_boss_sidestep_choice(s, p) || late_boss_choice_owner(s, p) ||
      late_boss_approach_choice(s, p))
    return late_boss_unarmed_choice(s, p, distance, height, heat, random, chosen);
  if (ordered_abs(turn) > player_limit[heat]) {
    enemy->b.entry.init->random = random;
    if (!word(work + 0x56c) && heat < 3)
      return GH_ACTOR_MOTION_OK;
    put(p + 0x171c, bits(remaining));
    if (remaining > 0)
      return GH_ACTOR_MOTION_OK;
  } else
    put(p + 0x171c, heat < 3 ? 0x44160000u : 0x43960000u);

  const uint32_t dependency = word(p + 0x564);
  const unsigned native_weapon_kind = gh_enemy_timers_weapon_kind(&enemy->timers);
  /* Original2630F0's armed arm tests right6EC. The DF1 MD2's
   *registered366 is the left6F0, retained separately for267AB4. */
  const int r302_left_shield =
      native_weapon_kind == 0x366 && dependency == 0x22f && r302_reinforcement_jump_equipment(s, p);
  const unsigned weapon_kind =
      (native_weapon_kind == 0x366 &&
       (r302_left_shield || r501_deck_idle_choice(s, p) || (r300_street_owner(s, p) && r300_home_equipment(s))))
          ? 0
          : native_weapon_kind;
  /*444770[224-200] ->265808, not264130. The physical EM76/MD1
     * has no6E8 capture directory: native EM24 never selects18 here.
     * Preserve the already consumed heading probes before the shared leaf. */
  if (dependency == 0x224 && gh_r700_em24_recovery_binding(&s->runtime.motion->b)) {
    if (!r700_em24_native_range_c1(s, p))
      return stop(s, 0x265808, GH_ACTOR_MOTION_UNSUPPORTED);
    enemy->b.entry.init->random = random;
    return em05_attack_choice_00265808(s, p, distance, ordered_abs(turn), heat, chosen);
  }
  /*444770[270..274-200] ->265C90 performs the original shared
     * 293C40/294488/2937C0 team selection. Do not substitute the
     * generic near-attack default while that native roster call is absent. */
  if ((enemy->entry.b.work->room == 0x603 || enemy->entry.b.work->room == 0x301) && dependency >= 0x270 &&
      dependency <= 0x274 &&
      gh_enemy_mixed_matches_runtime(&enemy->entry.request, enemy->entry.b.work->room, dependency) &&
      /*276468 may have retained mirror1 through the actual grab/release.
       * Keep the exact idle caller's certificate instead of default mirror0. */
      (registered_stage6_owner(s, p) || r301_em71_idle_choice(s, p)))
    return r603_original_team_choice_00265c90(s, p, distance, heat, random, chosen);
  /*444770[21F-200] ->265A48. Action-bit arm has no draw;
     * normal near arm draws exactly one low bit.16 returns through267F30
     * without26EE40, while15 commits100/30 at267C4C. */
  if (dependency == 0x21f) {
    if (!r703_em1f_choice_owner(s, p))
      return stop(s, 0x265a48, GH_ACTOR_MOTION_UNSUPPORTED);
    if (distance < (heat < 2 ? 16.0f : 20.25f)) {
      unsigned next = 0x15;
      if (!(route & 0x100000u)) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          next = 0x16;
      }
      if (next == 0x15)
        return commit_attack_0026ee40(s, p, random, heat, 0x15, 100, 0, chosen);
      enemy->b.entry.init->random = random;
      enemy_decision(p, 0, 0x16, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    enemy->b.entry.init->random = random;
    if (word(p + 0x16e0) || (route & 0x100000u))
      return GH_ACTOR_MOTION_OK;
    /*267EC4 ->2919C0 counts live dependency matches, including self.
       * Originala1(kind) is unused by2919C0. This arm advances no MT. */
    const float cooldown = number(word(p + 0x16e4)), heading = number(word(p + 0x768));
    if (!isfinite(cooldown) || !isfinite(heading))
      return stop(s, 0x267ec4, GH_ACTOR_MOTION_UNSUPPORTED);
    if (distance > 9.0f && cooldown <= 0) {
      uint32_t peers = 0;
      if (gh_enemy_manager_count_dependency_002919c0(enemy->b.entry.init, dependency, &peers))
        return stop(s, 0x2919c0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (peers < 2) {
        enemy_decision(p, 0, 0x8b, 0);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
    }
    /*444E00[Heat-1] ->267F7C/F90/FA4/FB8. Strict original ranges. */
    static const uint32_t limits[] = {0, 0x3f060a92u, 0x3f490fdbu, 0x3f860a92u, 0x3f860a92u, 0x3fc90fdbu};
    if (heading < number(limits[heat]) && distance > 12.25f && distance < 16.0f) {
      put(p + 0x16e0, 150);
      enemy_decision(p, 0, 0x17, 0);
      *chosen = 1;
    }
    return GH_ACTOR_MOTION_OK;
  }

  if (word(p + 0x6ec) || (weapon_kind && !r200_em1a_independent_shield(s, p))) {
    if (word(p + 0x6ec))
      return stop(s, 0x263560, GH_ACTOR_MOTION_UNSUPPORTED);
    const int stamp18 = weapon_kind == 0x363 && r100_armed_em02(enemy, p);
    const int r101 = weapon_kind == 0x361 && enemy->b.entry.work->room == 0x101 && dependency == 0x203 &&
                     half(p + 0x640) == 13 && !p[0x1650];
    /* Dependency 0200 underflows the armed table at 263698 and
         * selects the same default range at 2636FC. */
    const int r102 =
        weapon_kind == 0x363 && dependency == 0x200 && gh_enemy_timers_room_weapon(&enemy->timers);
    const int exchanged =
        weapon_kind == 0x363 && dependency == 0x227 && registered_exchanged_pickup_owner(s, p) &&
        r102_armed_em27(enemy, p) &&
        ((completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2u : 0u) &&
          (bound_recovery_row(s, 0x44c) || bound_recovery_row(s, 0x454) ||
           em27_equipped_approach_call(s, p))) ||
         /* Both the ended turn (2146F0) and the low-rank tail
              * (2147AC) re-enter the selector with the turn still bound. */
         (s->pending_ai_pc == 0x214298 && half(p + 0x2f4) == 0x0800 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
          completed_registered_motion_call(s, 0, 5, p[0x17c3] ? 2u : 0u) &&
          (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4))) ||
         ended_em27_turn(s, p) ||
         /* 2557F8 lets the landing turn ten times before 262AA8.
              * 5D8 still owns the completed sample during selection. */
         (s->pending_ai_pc == 0x2557f8 && word(p + 0x2f4) == 0x30901 && !word(p + 0x5f0) &&
          same_wait_resource(s, &enemy->entry) && gh_actor_motion_bound_card_air(s->runtime.motion) &&
          completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3])) ||
         /* 24DA80 can reselect at recovery with the issued 2E0/2E8
              * stun still bound. The attack motion was already replaced. */
         (s->pending_ai_pc == 0x24da80 && p[0x2f6] == 1 && registered_em27_strong_front(s, p)) ||
         /* 214DE0 starts the 20CD00 evade at five. The forced
              * variant starts at zero and reaches the same SEQ10. */
         (s->pending_ai_pc == 0x214de0 && half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
          p[0x17c3] <= 1 && bound_recovery_row(s, 0xec) &&
          completed_registered_motion_call(s, p[0x2f7] ? 0 : 0x40a00000u, 3, 0x40u | 2u * p[0x17c3]) &&
          half(p + 0x3ac) == 0x10 &&
          (p[0x2f7] ||
           (s->substate67_stage == 244 && word(p + 0x17b4) == 12 && word(p + 0x17ac) == half(p + 0x54a) &&
            completed_interval_sample(s->runtime.motion, p, 1)))) ||
         (s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 && half(p + 0x2f4) == 0x6900 &&
          p[0x2f6] == 1 && p[0x2f7] <= 1 && bound_recovery_row(s, 0x39c) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])) ||
         gh_registered_em27_room363_attack_motion(&enemy->entry.initialize.model.model));
    const int evade_armed = weapon_kind == 0x361 && dependency == 0x228 && s->substate67_stage == 244 &&
                            r702_armed_evade_call(s, p);
    if (!(weapon_kind == 0x368 && (r501_deck_idle_choice(s, p) || r200_em29_368_idle_choice(s, p) ||
                                   r205_carrier_choice_source(s, p) == 2)) &&
        !stamp18 && !r101 && !r102 && !exchanged && !evade_armed &&
        !(weapon_kind == 0x3b7 &&
          ((s->substate67_stage == 79 && r204_3b7_approach_owner(s, p, 1)) || r204_3b7_idle_choice(s, p) ||
           (dependency == 0x201 && gh_r607_lighter_resource(&s->runtime.motion->b) && positive_hp(p) &&
            registered_own_motion_resource(s) && !s->runtime.timers->loose &&
            ((half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1 && stage_turn_choice(s, p)) ||
             (s->substate67_stage == 46 && r702_idle_choice_owner(s, p)) ||
             (s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 && word(p + 0x2f4) == 0x10600 &&
              r607_lighter_wall_owner(s, p) && bound_recovery_row(s, 0x4f4) &&
              completed_registered_motion_call(s, 0, 10, 0)))))) &&
        !registered_em02_equipped_choice(s, p))
      return stop(s, 0x263560, GH_ACTOR_MOTION_UNSUPPORTED);
    /* 263698 unsigned underflow and out-of-range both use 2636FC.
         * Keep ownership independent from the original 52-way selector. */
    const uint32_t index = dependency - 0x227u;
    uint32_t branch = 0x2636fc;
    if (index < 0x34) {
      const uint8_t *entry = elf_span(s->elf, s->elf_bytes, 0x444530 + index * 4, 4);
      if (!entry || (word(entry) != 0x2636c0 && word(entry) != 0x2636fc) ||
          (exchanged && word(entry) != 0x2636c0))
        return stop(s, 0x263698, GH_ACTOR_MOTION_UNSUPPORTED);
      branch = word(entry);
    }
    /* 267C4C passes (100,30) to 26EE40. Unlike 267C78 it does
         * not additionally store a 30-tick timer at +16E0. */
    if (distance < 20.25f) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (branch == 0x2636c0 ? (draw & 1u) : !(draw & 7u))
        return commit_attack_0026ee40(s, p, random, heat, 0x16, 100, 0, chosen);
    }
    if (distance < 9.0f)
      return commit_attack_0026ee40(s, p, random, heat, 0x47, 100, 0, chosen);
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if (r301_em0c_choice_owner(s, p))
    return r301_em0c_range_choice(s, p, distance, height, turn, heat, random, chosen);
  if (r101_arena_em0f(enemy))
    return em0f_attack_choice(s, p, distance, height, ordered_abs(turn), heat, random, chosen);
  if (r704_approach_choice_owner(s, p) || r704_float_choice_owner(s, p) ||
      r704_sidestep_choice_owner(s, p) || r704_turn_choice_owner(s, p)) {
    /*444770[265-200]->264A5C;444BD0[265-205]->266A44.*/
    if (number(word(p + 0x16e4)) > 0) {
      enemy->b.entry.init->random = random;
      return GH_ACTOR_MOTION_OK;
    }
    if (word(p + 0x16d4) & 0x20000000u) {
      if (distance < 9) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!(draw & 3u) && fabsf(sub(player[1], actor[1])) <= number(0x3dcccccd)) {
          /*264ABC->267C4C calls26EE40(100,30); no16E0 write.*/
          return commit_attack_0026ee40(s, p, random, heat, 0x4b, 100, 0, chosen);
        }
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        enemy->b.entry.init->random = random;
        enemy_decision(p, 0, (draw & 3u) ? 0x15 : 0x23, 0);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
      if (!word(p + 0x16e0) && distance > 16 && distance < 144) {
        static const unsigned thresholds[5] = {4, 8, 12, 12, 16};
        if (!heat || heat > 5)
          return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if ((draw & 31u) >= thresholds[heat - 1]) {
          enemy->b.entry.init->random = random;
          put(p + 0x16e0, 30);
          return GH_ACTOR_MOTION_OK;
        }
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        enemy->b.entry.init->random = random;
        enemy_decision(p, 0, (draw & 1u) ? 0x17 : 0x31, 0);
        put(p + 0x16e0, 900);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
      enemy->b.entry.init->random = random;
      return GH_ACTOR_MOTION_OK;
    }
    if (distance < 9) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned state = 0x23;
      if (draw & 3u) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        state = draw % 5u == 3 ? 0x2f : 0x15;
      }
      enemy->b.entry.init->random = random;
      enemy_decision(p, 0, state, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    if (!word(p + 0x16e0) && distance > 25 && distance < 49) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw % 5u != 3) {
        put(p + 0x16e0, 30);
        enemy->b.entry.init->random = random;
        return GH_ACTOR_MOTION_OK;
      }
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      enemy->b.entry.init->random = random;
      enemy_decision(p, 0, (draw & 1u) ? 0x30 : 0x17, 0);
      put(p + 0x16e0, 300);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  /*444770[202/203/216 and TXE aliases] ->264130. Keep its
     * second parity draw and alias-only17 range, rather than EM0B's
     * unrelated265380 selector. The issued source C1 is authenticated. */
  if ((r501_deck_idle_choice(s, p) || r501_deck_approach_owner(s, p) || r501_deck_sidestep_owner(s, p)) &&
      (dependency == 0x202 || dependency == 0x203 || dependency == 0x216 || dependency == 0x229 ||
       dependency == 0x22a || dependency == 0x24b)) {
    if (heat > 1 && distance < 4 && !word(p + 0x16e0)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const uint32_t klass = word(p + 0x474);
      if (!(draw & 1u) && (klass == 1 || klass == 5 || klass == 8 || klass == 9))
        return commit_attack_0026ee40(s, p, random, heat, 0x18, 0, 300, chosen);
    }
    if (distance < (heat < 2 ? 4.0f : 9.0f)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned next = 0x15;
      if (!(draw & 7u) && height <= number(0x3dcccccd))
        next = 0x4b;
      else if (dependency == 0x229 || dependency == 0x22a || dependency == 0x24b) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          next = 0x16;
      }
      return commit_attack_0026ee40(s, p, random, heat, next, 100, 0, chosen);
    }
    /*2642DC/444AF0: only runtime aliases have the strict9..16
       * heading-conditioned17 arm; their444BD0 continuation is268034. */
    static const uint32_t limits[] = {0, 0x3f060a92u, 0x3f490fdbu, 0x3f860a92u, 0x3f860a92u, 0x3fc90fdbu};
    if (heat >= 2 && (dependency == 0x229 || dependency == 0x22a || dependency == 0x24b) &&
        number(word(p + 0x768)) < number(limits[heat]) && distance > 9 && distance < 16) {
      enemy->b.entry.init->random = random;
      enemy_decision(p, 0, 0x17, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  /* 444770[22F-200]=2653CC, not physical EM0B's265380.
     * Keep the parity draw before the common 15/4B draw and its
     * independent 444BD0 far continuation. */
  if (r300_street_owner(s, p) && dependency == 0x205) {
    enemy->b.entry.init->random = random;
    return em05_attack_choice_00265808(s, p, distance, ordered_abs(turn), heat, chosen);
  }
  if (r300_street_owner(s, p) && dependency == 0x245) {
    /* 444770[245-200]=264B34: unlike the adjacent MD2 leaf,
         * one draw only, with no second attack25 lottery. */
    if (distance < (heat < 2 ? 4.0f : 6.25f)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const unsigned next = !(draw & 7u) && height <= number(0x3dcccccdu) ? 0x4b : 0x15;
      return commit_attack_0026ee40(s, p, random, heat, next, 100, 30, chosen);
    }
    /* 444BD0[245-205]=2667C4, reached only with cooldown zero.
         * Its exact strict 36..100 squared-distance window and player
         * heading gate differ from the normal MD2 far selector. */
    if (!word(p + 0x16e0) && ordered_abs(turn) < number(0x3f060a92u) && distance > 36.0f &&
        distance < 100.0f) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!(draw % 3u) || (word(p + 0x16d4) & 0x800u)) {
        put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
        put(p + 0x16e0, 300);
        enemy_decision(p, 0, 0x1c, 0);
        *chosen = 1;
      } else
        put(p + 0x16e0, 30);
    }
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if ((r300_street_owner(s, p) || r302_reinforcement_jump_equipment(s,p)) && (dependency == 0x22f || dependency == 0x21e)) {
    if (distance < (heat < 2 ? 4.0f : 6.25f)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw & 1u)
        return commit_attack_0026ee40(s, p, random, heat, 0x16, 100, 30, chosen);
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const uint32_t player_state = word(s->player->bytes + 0x2f4) & 0xffffu;
      unsigned next = 0x15;
      if (!(draw & 7u) || player_state == 0x601 || player_state == 0x501) {
        if (height <= number(0x3dcccccdu))
          next = 0x4b;
      } else if (player_state == 0x700) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if ((draw & 1u) && height <= number(0x3dcccccdu))
          next = 0x4b;
      }
      return commit_attack_0026ee40(s, p, random, heat, next, 100, 30, chosen);
    }
    if (word(p + 0x16e0))
      return GH_ACTOR_MOTION_OK;
    /* 444BD0[21E-205] -> 267818. Only the registered left-hand
         * object selects 48 without an MT draw. */
    if (dependency == 0x21e) {
      if (native_weapon_kind == 0x366 && distance < 25)
        return commit_attack_0026ee40(s, p, random, heat, 0x48, 100, 30, chosen);
      if (!native_weapon_kind && p[0x186b] >= 4 && distance > 9 && distance < 25) {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!(draw & 3u))
          return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
        put(p + 0x16e0, 30);
      }
      enemy->b.entry.init->random = random;
      return GH_ACTOR_MOTION_OK;
    }
    /* Original267AB4 tests the actual left6F0 before its first MT.
     * R302's22F owns that real366, unlike the unarmed R300 caller. */
    if (r302_left_shield && distance < 25)
      return commit_attack_0026ee40(s, p, random, heat, 0x48, 100, 30, chosen);
    /* 267A94: this certified unarmed source has no room weapon. */
    if (distance > 6.25f && distance < number(0x43610000u)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if ((draw & 1u) && !(word(p + 0x16d4) & 0x800u)) {
        enemy->b.entry.init->random = random;
        put(p + 0x16e0, 30);
        return GH_ACTOR_MOTION_OK;
      }
      put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if ((draw & 3u) && distance > 16 && turn < number(0x3f060a92u) && word(p + 0x700))
        return stop(s, 0x1d0b08, GH_ACTOR_MOTION_UNSUPPORTED);
      enemy->b.entry.init->random = random;
      put(p + 0x16e0, 30);
    }
    return GH_ACTOR_MOTION_OK;
  }
  /*444770[240-200]=2638B4. 214/215-only probes and the
   *228/22B/23A/24A heading branches do not apply to the actual240.
   *263E2C uses4/6.25, one selector draw, then270D00 for4B;
   *4449B0[240-204] reaches263EC8 without an extra draw. */
  if (r408_bridge_combat_idle(s, p) ||
      (r408_bridge_follower_owner(s, p) && gh_r408_bridge_home_resource(&s->runtime.motion->b) &&
       !word(p+0x16c4) && (r402_md0_attack_owner(s,p)||r402_md0_chase_choice(s,p)||
                           stage4_md0_step(s,p)))) {
    if (distance < (heat < 2 ? 4.0f : 6.25f)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const unsigned next = !(draw & 7u) && height <= number(0x3dcccccdu) ? 0x4b : 0x15;
      return commit_attack_0026ee40(s, p, random, heat, next, 100, 0, chosen);
    }
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  const int em27 = dependency == 0x227;
  if (dependency == 0x200 || em27 || (dependency == 0x22b && (r300_street_owner(s,p)||r302_reinforcement_jump_equipment(s,p)))) {
    if (heat > 1 && distance > 9.0f && distance < 25.0f && !word(p + 0x16e0)) {
      fenv_t yaw_env;
      if (!set_round(&yaw_env, FE_TOWARDZERO))
        return stop(s, 0x263b24, GH_ACTOR_MOTION_CALLEE);
      const float dx = sub(player[0], actor[0]), dz = sub(player[2], actor[2]);
      if (fesetenv(&yaw_env))
        return stop(s, 0x263b24, GH_ACTOR_MOTION_CALLEE);
      float yaw;
      if (gh_game_angle_001f8180(dx, dz, &yaw, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x1f8180, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_player_target peer;
      gh_actor_motion_status status =
          enemy_peer_query(s, actor, yaw, number(0x3f060a92), &enemy->entry.object.view, &peer);
      if (status)
        return status;
      put(p + 0x17a0, peer.handle);
      if (same_class_attack_peer(p, &peer))
        return commit_attack_0026ee40(s, p, random, heat, 0x42, em27 ? 0 : 100, 300, chosen);
    }
    if (distance < (heat < 2 ? 4.0f : 6.25f)) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned substate = 0x15;
      if (!(draw & 7u) && height <= number(0x3dcccccdu))
        substate = 0x4b;
      else if (em27) {
        /* 263EC8's EM27 family draws again only after the 4B test fails. */
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          substate = 0x16;
      }
      return commit_attack_0026ee40(s, p, random, heat, substate, 100, 0, chosen);
    }
    enemy->b.entry.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if (heat > 1 && distance < 4 && !word(p + 0x16e0)) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t class_flags = word(p + 0x474);
    if (!(draw & 1u) && (class_flags == 1 || class_flags == 5 || class_flags == 8 || class_flags == 9))
      return commit_attack_0026ee40(s, p, random, heat, 0x18, 0, 300, chosen);
  }
  if (distance < (heat < 2 ? 4.0f : 9.0f)) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned substate = !(draw & 7u) && height <= .1f ? 0x4b : 0x15;
    return commit_attack_0026ee40(s, p, random, heat, substate, 100, 0, chosen);
  }
  enemy->b.entry.init->random = random;
  return GH_ACTOR_MOTION_OK;
}
