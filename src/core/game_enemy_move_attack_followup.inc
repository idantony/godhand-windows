#include "game_actor_motion_r301_armed16.h"
static int r300_md3_combo_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) || !gh_r300_md3_attack_resource(&s->runtime.motion->b) ||
      s->pending_ai_pc != 0x21fd50)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r300_md3_combo_bound(m))
    return 1;
  if (half(p + 0x2f4) != 0x1600 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_stage == 200 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x11d0,
                                                      0x11d4, 0, 10, 0, 1) ||
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x11d0,
                                                      0x11d8, 0, 10, 0, 1);
  if (s->substate67_stage && s->substate67_stage != 200)
    return 0;
  if (gh_r300_md3_attack_bound(m))
    return 1;
  if (completed_registered_motion_call(s, 0, 5, 0))
    return bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4);
  return completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x10a8) || bound_recovery_row(s, 0x10b0) || bound_recovery_row(s, 0x10b8) ||
          bound_recovery_row(s, 0x10c0));
}

static int r804_combo16_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21fd50 || s->runtime.entry != &s->enemy->entry ||
      m != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r804_entry_binding(&m->b) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x2f7] || p[0x17c3] > 1 ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->enemy->timers.held ||
      (s->enemy->timers.loose && !gh_enemy_timers_loose_chain_is_registered(&s->enemy->timers)))
    return 0;
  if (half(p + 0x2f4) != 0x1600 || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return gh_r804_combo16_pair(m);
  if (s->substate67_stage == 200 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x2024,
                                                      0x2024 + (heat_category(s) == 5 ? 8u : 4u), 0, 10,
                                                      2u * p[0x17c3], 1);
  return (!s->substate67_stage || s->substate67_stage == 200) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8) || bound_recovery_row(s, 0x1fc8) ||
          bound_recovery_row(s, 0x1fc0) ||
          gh_em79_attack_pair(&m->b, m->motion.offset, m->sequence_offset)||
          r804_sidestep_native_call(s,p));
}
/*437750[260-204] ->21FDDC selects phase2 before the shared entry.
 *221A54 owns the EM60 DAT30E4 pair; its raw t1=0 releases C1. */
static gh_actor_motion_status grab_reach_00270db0(gh_enemy202_move *, uint8_t *, int *);
static gh_actor_motion_status advance_r504_em60_combo16(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 240, TURN, SAMPLE, ROTATE, TRANSLATE, GIVE, CHOOSE, GRAB };
  gh_actor_motion *m = s->runtime.motion;
  gh_enemy_actor *a = s->enemy;
  uint32_t pc = 0;
  if (!a || s->runtime.entry != &a->entry || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      s->runtime.entry->object.view.bytes != p || gh_em08_em60_melee_family(&m->b) != 0x260 ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x2f7] || p[0x17c3] || word(p + 0x6ec) || word(p + 0x6f0) || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle)
    return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x1600)
      return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    /* Original262A10 runs before the phase table. */
    for (unsigned i = 1; i < 5; i++) {
      const gh_hitarea_object *g = &a->hitareas.units[i];
      const gh_title_player_view *hit = NULL;
      if (!a->hitareas.created[i] || (!g->fallback && gh_hitarea_object_last_hit_actor(g, &hit)))
        return stop(s, 0x262a10, GH_ACTOR_MOTION_UNSUPPORTED);
      if (hit && hit->bytes && hit->size >= 0x300 && half(hit->bytes + 0x2fe) == 0x100) {
        p[0x1864] = 1;
        break;
      }
    }
    if (!p[0x2f6]) {
      if (!completed_registered_motion_call(s, 0, 10, 0) || !bound_recovery_row(s, 0x3050))
        return stop(s, 0x21fddc, GH_ACTOR_MOTION_UNSUPPORTED);
      p[0x2f6] = 2;
    }
    if (p[0x2f6] == 2) {
      p[0x1864] = 0;
      put(p + 0x604, 0);
      put(p + 0x5f4, 1);
      stamp19_attack_parameters(p, 30, 50, 0x3e);
      put(p + 0x604, 0x42340000u);
      put(p + 0x5fc, 0);
      s->substate67_stage = BIND;
    } else if (p[0x2f6] == 4 || p[0x2f6] == 6) {
      /* A phase transition retains the same own C1 until its next bind. */
      if (!((completed_registered_motion_call(s, 0, 5, 0) &&
             bound_attack_pair(s, (const uint16_t[]){0x30e4}, 1)) ||
            (completed_registered_motion_call(s, 0, 2, 0) &&
             bound_attack_pair(s, (const uint16_t[]){0x30f0}, 1))))
        return stop(s, 0x222038, GH_ACTOR_MOTION_UNSUPPORTED);
      s->substate67_stage = BIND;
    } else if (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) {
      const unsigned row = p[0x2f6] == 3 ? 0x30e4 : p[0x2f6] == 5 ? 0x30f0 : 0x30fc;
      if (!completed_registered_motion_call(s, 0, p[0x2f6] == 3 ? 5 : 2, 0) ||
          !bound_attack_pair(s, (const uint16_t[]){(uint16_t)row}, 1))
        return stop(s, 0x221f38, GH_ACTOR_MOTION_UNSUPPORTED);
      s->substate67_stage = TURN;
    } else
      return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    const unsigned phase = p[0x2f6];
    const unsigned row = phase == 2 ? 0x30e4 : phase == 4 ? 0x30f0 : phase == 6 ? 0x30fc : 0;
    if (!row)
      return stop(s, 0x221f18, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned blend = phase == 2 ? 5 : 2, seq = row + (phase != 6 && heat_category(s) == 5 ? 8 : 4);
    if (!c->active) {
      if (!heat_category(s))
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_actor_motion_status rc = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + row), word(m->b.resource + seq), 0, blend, 0, 1);
      if (rc)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    } else if (!c->complete &&
               !gh_actor_motion_matches_pending_enemy_call(&a->entry, c, m, row, seq, 0, blend, 0, 1))
      return stop(s, 0x221f18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status rc = gh_actor_motion_call_step_002a8578(c);
    if (rc)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    if (phase == 2)
      put(p + 0x600, word(p + 0x104));
    if (phase == 4) {
      unsigned count = 2;
      const unsigned heat = heat_category(s);
      uint32_t draw = 0;
      /*222464 precedes the260-specific2224F8 reset and second draw. */
      if (heat >= 3) {
        if (gh_game_mt_next_0030f348(&a->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (gh_game_mt_next_0030f348(&a->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          count = 3;
      }
      put_half(p + 0x568, (uint16_t)count);
    }
    if (phase == 6) {
      put(p + 0x5f0, 10);
      p[0x1864] = 0;
    }
    p[0x2f6] = (uint8_t)(phase + 1);
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    const unsigned phase = p[0x2f6];
    const int tracking = phase != 7 || word(p + 0x5f0) != 0;
    if (phase == 7 && tracking)
      put(p + 0x5f0, word(p + 0x5f0) - 1);
    if (tracking) {
      float from[3], to[3], turn;
      fenv_t env;
      const float rate = number(word(p + 0x5a8)), yaw = number(word(p + 0x600));
      if (!position(&a->entry.object.view, from) || !position(s->player, to) || !isfinite(rate) ||
          !isfinite(yaw) || !set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x221f5c, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_player_target_status ts = gh_player_target_angle_002da038(
          s->elf, s->elf_bytes, from, to, yaw, mul(rate, number(0x3dc90fdb)), &turn, &pc);
      float next = ts ? 0 : add(yaw, turn), actor = ts ? 0 : add(number(word(p + 0x104)), turn);
      if (fesetenv(&env) || ts || gh_id_angle_reference_001f7d48(next, &next) ||
          gh_id_angle_reference_001f7d48(actor, &actor))
        return stop(s, pc ? pc : 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x600, bits(next));
      put(p + 0x104, bits(actor));
    }
    const float rate = number(word(p + 0x5a8)), delay = number(word(p + 0x604));
    if (!isfinite(delay))
      return stop(s, 0x221f94, GH_ACTOR_MOTION_UNSUPPORTED);
    if (phase == 3 && delay > 0) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x221fc0, GH_ACTOR_MOTION_CALLEE);
      const float remain = sub(delay, rate);
      if (fesetenv(&env) || !isfinite(remain))
        return stop(s, 0x221fc0, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x604, bits(remain));
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status rc =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    /* Original293120/293100 are the canonical signed-byte grab/evade
   * predicates. They select the next real phase without consuming MT. */
    s->state71_exit = 0;
    if (ended) {
      const unsigned phase = p[0x2f6];
      if (phase == 3)
        p[0x2f6] = (a->entry.b.init->enemies[0x53d] || a->entry.b.init->enemies[0x53c]) ? 6 : 4;
      else if (phase == 5) {
        const uint16_t count = (uint16_t)(half(p + 0x568) - 1u);
        put_half(p + 0x568, count);
        if ((int16_t)count <= 0 || p[0x1864] || a->entry.b.init->enemies[0x53d] ||
            a->entry.b.init->enemies[0x53c])
          p[0x2f6] = 6;
      } else if (phase == 7)
        s->state71_exit = 1;
    }
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, a->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, a->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->state71_exit ? CHOOSE : GIVE;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status rc = choose_after_substate_002705d8(s, p);
    if (rc)
      return rc;
    s->substate67_stage = 5;
  }
  if (s->substate67_stage == GIVE) {
    if (p[0x2f6] == 5 && (half(p + 0x3ac) & 1u)) {
      int reached = 0;
      gh_actor_motion_status rc = grab_reach_00270db0(s, p, &reached);
      if (rc)
        return rc;
      if (reached)
        s->substate67_stage = GRAB;
    }
    if (s->substate67_stage == GIVE) {
      if (p[0x2f6] == 5)
        put_half(p + 0x3ac, (uint16_t)(half(p + 0x3ac) & ~1u));
      if (p[0x2f6] == 7 && p[0x1864])
        put(p + 0x5f4, 0);
      if (word(p + 0x5f4)) {
        gh_actor_motion_status rc = gh_enemy_attack_area_00260b30(s);
        if (rc)
          return rc;
      }
      s->substate67_stage = 5;
    }
  }
  if (s->substate67_stage == GRAB) {
    if (!s->player_grab)
      return stop(s, 0x129718, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status rc = s->player_grab(s->player_grab_context, a, 0xb, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x129718, rc);
    enemy_decision(p, 0, 0x5c, 0);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

static gh_actor_motion_status advance_unarmed16_0021fd50(gh_enemy202_move *s,uint8_t *p)
{
    enum { MOTION=200, TRACK, STEP, ROTATE, TRANSLATE, FINISH, FOLLOWUP };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    if(gh_r406_ranged_binding(&motion->b))return advance_r806_combo16_0021fd50(s,p);
    if(gh_em08_em60_melee_family(&motion->b)==0x260)return advance_r504_em60_combo16(s,p);
    const uint32_t dependency=word(p+0x564);
    const int r205_combo=r205_carrier_combo_owner(s,p);
    const int r300_combo=r300_md3_combo_owner(s,p);
    const int deck_combo=r501_deck_combo16_owner(s,p);
    const int em1f_combo=r703_em1f_combo_owner(s,p);
    const int em79_combo=r804_combo16_owner(s,p);
    const int native16=r700_native16_owner(s,p);
    const int west_em03=dependency==0x203&&work->room==0x100&&
        half(p+0x640)==19&&!p[0x1650];
    /* 437988 and 43798C -> 220408 both bind 6C4. At level five the
     * alternate SEQ is 6CC. Resume the issued pair even if Heat changed. */
    const int counter_combo=positive_hp(p)&&!p[0x2f7]&&p[0x17c3]<=1&&
        ((dependency==0x203&&(registered_md1_walk_owner(s,p,0)||arena_unarmed_pair_owner(s,p,1)))||
         unarmed_md4_counter_owner(s,p))&&
        (half(p+0x2f4)==0x1600||(s->substate67_stage>=ROTATE&&s->substate67_stage<=FOLLOWUP)||
         (s->substate67_stage>=5&&s->substate67_stage<=38));
    if(counter_combo&&!west_em03&&!(dependency==0x202&&r100_at3_enemy(work,p))){
        const gh_object_view *res=&enemy->entry.resource;
        const int binding=s->substate67_stage==MOTION&&s->substate67_motion.active;
        const int entering=word(p+0x2f4)==0x1600&&!s->substate67_stage;
        if(res->file_extent<0x6d0||(!binding&&(entering?!registered_em02_counter_exit(s,p):
           (!completed_registered_motion_call(s,0,10,2u*p[0x17c3])||
            motion->motion.offset!=word(res->bytes+0x6c4)||
            (motion->sequence_offset!=word(res->bytes+0x6c8)&&motion->sequence_offset!=word(res->bytes+0x6cc))))))
            return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const int west_6c4=deck_combo||(dependency==0x202&&r100_at3_enemy(work,p))||west_em03||counter_combo;
    /* 21FF10: dep214 takes 220388 (1B24, second hit F6). Its partner
     * dep215 falls through 21FF40 (138, default second hit at 220FF8). */
    const int twin=registered_arena_boss_owner(s,p)&&!p[0x2f7]&&p[0x17c3]<=1&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers);
    const int boss=twin&&dependency==0x214;
    const int shield_combo=r203_held_shield(s,p)&&positive_hp(p)&&!p[0x2f7]&&p[0x17c3]<=1;
    if(shield_combo&&p[0x2f6]&&!gh_r203_shield_combo_pair(motion))return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    const int north=r100_west_em00_patrol(work,p)&&!p[0x2f7];
    const int r104=(gh_enemy203_is_r104_entry(&enemy->entry.request,work->room)&&!p[0x2f7])||r202_melee_owner(s,p,0x16);
    const int registered_default=(registered_unarmed16_owner(s,p)&&
        (half(p+0x2f4)==0x1600||(s->substate67_stage>=5&&s->substate67_stage<=32)))||
        (dependency==0x200&&registered_em00_deflect_combo(s,p));
    if ((!r300_combo && !r205_combo && !native16 && !em79_combo && !em1f_combo && !registered_default && !r104 && !twin &&
         !r101_gate_exchanged_enemy(work, p) && !r105_exchanged_enemy(work, p) &&
         !r102_east_em27(work, p) && !west_6c4 && !north && !r101_arena_em27(work, p) && !shield_combo) ||
        word(p + 0x6ec) || (!r205_combo && !shield_combo && gh_enemy_timers_weapon_kind(&enemy->timers)) ||
        p[0x2f6] > 1)
      return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(p[0x2f6])s->substate67_stage=TRACK;
        else{
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            if (native16) {
              const unsigned heat = heat_category(s);
              if (!heat || heat > 5)
                return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
              const int single = (word(p + 0x16d4) & 0x80u) != 0;
              s->reaction_resource_offset = single ? 0x22ec : 0x2304;
              s->substate67_phase = single && heat == 5 ? 8 : 4;
              if (single)
                stamp19_attack_parameters(p, 50, 10, 0x3e);
              else
                put(p + 0x5f0, 55);
              put(p + 0x5f8, single ? 0 : 1);
              put(p + 0x604, 0x42200000u);
            } else {
              put(p + 0x5f0, em79_combo ? 100 : r104 ? 70 : 50);
              stamp19_attack_parameters(p, em79_combo ? 10 : r104 ? 30 : 5, 0, em79_combo ? 0x37 : 0x3d);
              put(p + 0x1888, r104 ? 40 : 10);
              put(p + 0x188c, (em79_combo || r104 || west_6c4 || (r205_combo&&dependency==0x229)) ? 0x3e : 0x37);
              if (r104) {
                const unsigned heat=heat_category(s);
                uint32_t draw=0;
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(heat>1&&gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original dep0250 selects 19C0 on bit one, otherwise 19C4. */
                s->substate67_phase=(draw&1u)?4:8;
                put(p+0x187c,1);
                put_half(p+0x1880,0x28);
                put(p+0x1890,1);
                put_half(p+0x1894,0x28);
              }
              if (r205_combo) {
                put(p + 0x5f0, dependency == 0x228 ? 90u : 50u);
                put(p + 0x1884, dependency == 0x228 ? 8u : 0u);
              }
              if (r300_combo) {
                const unsigned heat = heat_category(s);
                if (!heat || heat > 5)
                  return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
                s->reaction_resource_offset = 0x11d0;
                s->substate67_phase = heat == 5 ? 8 : 4;
                put(p + 0x5f0, 80);
                stamp19_attack_parameters(p, 10, 9, 0x37);
                put(p + 0x1884, 8);
              }
            if (em1f_combo) {
              uint32_t draw = 0;
              const unsigned heat = heat_category(s);
              if (!heat || heat > 5)
                return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
              if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              s->reaction_resource_offset = (draw & 1u) ? 0x3550 : 0x3570;
              s->substate67_phase = heat == 5 ? 8 : 4;
              put(p + 0x5f0, 90);
              put(p + 0x1870, (draw & 1u) ? 0x18 : 0x16);
              put(p + 0x1874, 20);
              put(p + 0x1878, 0x37);
              put(p + 0x187c, 0);
              put_half(p + 0x1880, 0xf0);
              put(p + 0x1884, (draw & 1u) ? 0x18 : 0x17);
              put(p + 0x1888, 30);
              put(p + 0x188c, 0x3e);
              put(p + 0x1890, 0);
              put_half(p + 0x1894, 0xf0);
            }
            if(boss){
                put(p+0x1890,0);
                put_half(p+0x1894,0xf6);
            }
            if (shield_combo) {
              const unsigned heat = heat_category(s);
              if (!heat)
                return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
              const float distance = number(word(p + 0x618));
              if (!isfinite(distance))
                return stop(s, 0x2206e4, GH_ACTOR_MOTION_UNSUPPORTED);
              s->reaction_resource_offset = (distance > 4.0f || heat >= 3) ? 0x117c : 0x1140;
              if (s->reaction_resource_offset == 0x117c) {
                const gh_enemy_weapon_init *left = gh_enemy_timers_held_weapon(&enemy->timers);
                if (!left || !left->weapon)
                  return stop(s, 0x1d0508, GH_ACTOR_MOTION_UNSUPPORTED);
                put(left->weapon->object.view.bytes + 0x2f4, 0x00040600u | (heat == 5 ? 0x01000000u : 0));
                stamp19_attack_parameters(p, 10, 0x14, 0x3d);
                put(p + 0x187c, 0);
                put_half(p + 0x1880, 0xf5);
                put(p + 0x1888, 20);
                put(p + 0x188c, 0x3e);
                put(p + 0x1890, 0);
                put_half(p + 0x1894, 0xf5);
              }
            }
            if (deck_combo) {
              const unsigned heat = heat_category(s);
              if (!heat || heat > 5)
                return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
              unsigned row = dependency == 0x24b ? 0x724 : 0x6c4;
              if (dependency == 0x22a) {
                uint32_t draw;
                if (gh_game_mt_next_0030f348(&enemy->b.entry.init->random, &draw))
                  return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
                if (!(draw & 1u))
                  row = 0x700;
              }
              s->reaction_resource_offset = row;
              s->substate67_phase = heat == 5 ? 8 : 4;
              put(p + 0x5f0, row == 0x700 ? 75 : 50);
              if (row == 0x700) {
                put(p + 0x1874, 10);
                put(p + 0x1878, 0x37);
              }
            }
            }
            put(p+0x5fc,0);
            s->substate67_stage=MOTION;
        }
    }
    if(s->substate67_stage==MOTION){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const size_t row = (r300_combo||deck_combo||native16) ? s->reaction_resource_offset
                               : em79_combo                   ? 0x2024
                               : (em1f_combo || shield_combo) ? s->reaction_resource_offset
                               : r104                         ? 0x19bc
                               : boss                         ? 0x1b24
                               : r205_combo                   ? (dependency==0x228?0x174:0x6c4)
                               : west_6c4                     ? 0x6c4
                                                              : 0x138;
            const size_t sequence =
                deck_combo ? (row == 0x700 && s->substate67_phase == 8 ? 0x6cc : row + s->substate67_phase)
                           : row + ((r300_combo || native16 || em1f_combo || r104) ? s->substate67_phase
                                    : heat == 5          ? 8
                                                         : 4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+12||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x21ff40,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                /* The shared221718 call's raw t1=0 requires C1. */
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if (em1f_combo)
          s->substate67_stage = 219;
        else {
          put(p + 0x600, word(p + 0x104));
          p[0x2f6] = 1;
          s->substate67_stage = TRACK;
        }
    }
    if (s->substate67_stage == 219) {
      if (!em1f_combo)
        return stop(s, 0x221720, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_actor_motion_status st = r703_em1f_combo_effect(s, p);
      if (st)
        return st;
      put(p + 0x600, word(p + 0x104));
      p[0x2f6] = 1;
      s->substate67_stage = TRACK;
    }
    if(s->substate67_stage==TRACK){
        const uint32_t remaining=word(p+0x5f0);
        const float turn_delay=number(word(p+0x604));
        const float rate=number(word(p+0x5a8));
        if(!isfinite(turn_delay)||!isfinite(rate))
            return stop(s,0x221758,GH_ACTOR_MOTION_UNSUPPORTED);
        if(remaining||turn_delay>0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x221758,GH_ACTOR_MOTION_CALLEE);
            if(turn_delay>0){
                put(p+0x16d0,word(p+0x16d0)|0x800000u);
                put(p+0x604,bits(sub(turn_delay,rate)));
            }
            if(remaining){
                float from[3],to[3],turn;
                const float tracking_yaw=number(word(p+0x600)),actor_yaw=number(word(p+0x104));
                put(p+0x5f0,remaining-1);
                if(!position(actor,from)||!position(s->player,to)||
                   gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,
                    tracking_yaw,mul(rate,number(0x3dc90fdb)),&turn,&pc)){
                    (void)fesetenv(&env);
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                }
                float next_tracking=add(tracking_yaw,turn),next_actor=add(actor_yaw,turn);
                if(gh_id_angle_reference_001f7d48(next_tracking,&next_tracking)||
                   gh_id_angle_reference_001f7d48(next_actor,&next_actor)){
                    (void)fesetenv(&env);
                    return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                }
                put(p+0x600,bits(next_tracking));
                put(p+0x104,bits(next_actor));
            }
            if(fesetenv(&env))return stop(s,0x221758,GH_ACTOR_MOTION_CALLEE);
        }
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        int ended=0;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(s->state71_exit){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
        }else{
          /* 223318..2233A0 writes both 2609A8 slots. The last
             * write wins when both fists are enabled. */
          if (native16 && word(p + 0x5f8) && (half(p + 0x3ac) & 3u)) {
            const unsigned hit = half(p + 0x3ac) & 3u;
            stamp19_attack_parameters(p, hit == 3 ? 50 : 30,
                                      hit == 3   ? 0x28
                                      : hit == 2 ? 0x26
                                                 : 0x27,
                                      0x38);
            for (unsigned at = 0x1870; at <= 0x1884; at += 0x14) {
              put(p + at + 12, 0);
              put_half(p + at + 16, 0xf5);
            }
          }
            if(word(p+0x5f4)){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            s->substate67_stage=FOLLOWUP;
        }
        if(s->state71_exit)s->substate67_stage=5;
    }
    if(s->substate67_stage==FOLLOWUP){
      const gh_actor_motion_status status = finish_attack_followup(
          s, p,
          r300_combo || r205_combo || native16 || deck_combo || em79_combo || em1f_combo || west_em03 ||
              counter_combo || r104 || north || twin || registered_default || shield_combo);
      if (status)
        return status;
    }
    return advance_state0_tail(s,p);
}

gh_actor_motion_status gh_enemy_boss_pair_thrust_0022fae0(gh_game_mt *mt,unsigned variant,int *thrust)
{
    if(!thrust||variant>1||(variant&&!mt))return GH_ACTOR_MOTION_ARGUMENT;
    int selected=1;
    if(variant){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(mt,&draw))return GH_ACTOR_MOTION_ARGUMENT;
        selected=number(gh_frame_unit_bits_0030f518_word(draw))>=0.75f;
    }
    *thrust=selected;
    return GH_ACTOR_MOTION_OK;
}

/* Original EM14/EM15 paired lunge, selected by rear evade at range. */
static gh_actor_motion_status advance_boss_paired_attack_0022fae0(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    gh_game_init_state *init=enemy->entry.b.init;
    uint32_t pc=0;
    const int native276=r700_native17_owner(s,p);
    const int em56=gh_r406_ranged_binding(&motion->b)&&registered_own_motion_resource(s)&&!invalid_registered_motion_witness(s);
    const int em79=gh_r804_entry_binding(&motion->b)&&registered_own_motion_resource(s)&&
      !invalid_registered_motion_witness(s)&&positive_hp(p)&&!word(p+0x6f0)&&!p[0x2f7]&&p[0x17c3]<=1;
    const int em65 = gh_enemy_r704_model(motion->b.model) && registered_own_motion_resource(s) &&
                     !invalid_registered_motion_witness(s) && positive_hp(p) &&
                     word(p + 0x2f4) == (0x1700u | ((uint32_t)p[0x2f6] << 16)) && !p[0x2f7] && !p[0x17c3] &&
                     !word(p + 0x6f0) && !enemy->timers.held && !enemy->timers.loose;
    if ((!native276 && !em56 && !em79 && !em65 && !r103_arena_boss(&enemy->entry)) || p[0x2f7] > 1 || p[0x2f6] > 1 ||
        word(p + 0x6ec))
      return stop(s, 0x22fae0, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||(!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(p[0x2f6])s->substate67_stage=TURN;
        else{
            const unsigned rank=heat_category(s);
            const gh_object_view *resource=&enemy->entry.resource;
            if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x1b4c||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x230ce0,GH_ACTOR_MOTION_BOUNDS);
            if (native276) {
              const int alternate = (word(p + 0x16d4) & 0x80u) != 0;
              s->reaction_resource_offset = alternate ? 0x22ec : 0x2324;
              s->substate67_phase = rank == 5 ? 8 : 4;
              stamp19_attack_parameters(p, alternate ? 40 : 60, alternate ? 3 : 10, 0x3e);
              for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
                put(p + off + 12, UINT32_MAX);
                put_half(p + off + 16, 0);
              }
              put(p + 0x5f0, alternate ? 15 : 27);
              put(p + 0x604, 0);
              p[0x1864] = 0;
              s->substate67_stage = BIND;
            } else if (em65) {
              /*438E90[265-209] ->230B90. Neither arm draws MT.
               * 744 is read only by the normal380C arm. */
              const int alternate = (word(p + 0x16d4) & 0x20000000u) != 0;
              if (!alternate && word(p + 0x744))
                return stop(s, 0x27ea50, GH_ACTOR_MOTION_UNSUPPORTED);
              s->reaction_resource_offset = alternate ? 0x3908 : 0x380c;
              s->substate67_phase = rank == 5 ? 8 : 4;
              stamp19_attack_parameters(p, 80, alternate ? 0x38 : 0x39, 0x3e);
              for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
                put(p + off + 12, 0);
                put_half(p + off + 16, (uint16_t)(alternate ? 0x123 : 0xf0));
              }
              put(p + 0x5f0, 30);
              put(p + 0x604, 0x41f00000u);
              p[0x1864] = 0;
              s->substate67_stage = BIND;
            } else if (em79) {
              /* 438E90[279-209] -> 22FEC0. Three MD0 pairs, each has
               * its own heat-5 track. All publish the F5 hit sound. */
              uint32_t draw;
              if (gh_game_mt_next_0030f348(&init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              const unsigned pick = draw % 3u;
              const uint16_t rows[] = {0x2054, 0x203c, 0x2048};
              s->reaction_resource_offset = rows[pick];
              s->substate67_phase = rank == 5 ? 8 : 4;
              put(p + 0x5f0, pick == 2 ? 15 : pick == 1 ? (rank == 5 ? 22 : 25) : (rank == 5 ? 12 : 15));
              stamp19_attack_parameters(p, 40, pick ? 10 : 27, pick == 1 ? 0x43 : 0x3e);
              for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
                put(p + off + 12, 0);
                put_half(p + off + 16, 0xf5);
              }
              put(p + 0x604, 0);
              p[0x1864] = 0;
              s->substate67_stage = BIND;
            } else if (em56) {
              /*438FC4 ->230104: one MT%3, not the EM14 thrust draw. */
              uint32_t draw;
              if (gh_game_mt_next_0030f348(&init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              const unsigned choice = draw % 3u;
              const size_t rows[] = {0x2a3c, 0x2a30, 0x2670};
              s->reaction_resource_offset = (uint16_t)rows[choice];
              s->substate67_phase = (uint8_t)(choice == 2 ? 4 : (word(p + 0x16d4) & 0x04000000u) ? 8 : 4);
              put(p + 0x5f0, choice == 0 ? 20 : choice == 1 ? 10 : 30);
              stamp19_attack_parameters(p,
                                        choice == 0   ? 40
                                        : choice == 1 ? 30
                                                      : 60,
                                        choice == 2 ? 10 : 0, 0x3e);
              put(p + 0x604, 0);
              p[0x1864] = 0;
              s->substate67_stage = BIND;
            } else {
              int thrust;
              if (gh_enemy_boss_pair_thrust_0022fae0(&init->random, p[0x2f7], &thrust))
                return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned row=thrust?0x1b40:rank==5?0x1b30:0x1b38;
            s->reaction_resource_offset=(uint16_t)row;
            s->substate67_phase=(uint8_t)(thrust&&rank==5?8:4);
            const unsigned wait=thrust?20:25;
            static const unsigned percent[]={0,75,80,90,90,100};
            put(p+0x5f0,wait*percent[rank]/100);
            stamp19_attack_parameters(p,20,thrust?12:2,0x3e);
            put(p+0x604,0);
            p[0x1864]=0;
            s->substate67_stage=BIND;
            }
        }
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=enemy->entry.resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+s->substate67_phase),0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5fc,0);
        put(p+0x600,word(p+0x104));
        if (em65 || native276) {
          static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
          const unsigned rank = heat_category(s);
          fenv_t env;
          if (!rank || rank > 5 || !set_round(&env, FE_TOWARDZERO))
            return stop(s, 0x230da8, GH_ACTOR_MOTION_UNSUPPORTED);
          const uint32_t ticks = (uint32_t)mul((float)word(p + 0x5f0), factors[rank]);
          if (fesetenv(&env))
            return stop(s, 0x230da8, GH_ACTOR_MOTION_CALLEE);
          put(p + 0x5f0, ticks);
        }
        if (em56||em79) {
          static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
          const unsigned rank = heat_category(s);
          volatile float value = (float)word(p + 0x5f0) * factors[rank];
          put(p + 0x5f0, (uint32_t)nearbyintf(value));
        }
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        const float delay=number(word(p+0x604)),rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(delay)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x230dcc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(delay>0){
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
            put(p+0x604,bits(sub(delay,rate)));
        }
        if(remaining){
            float a[3],b[3],turn;
            const float tracking=number(word(p+0x600)),yaw=number(word(p+0x104));
            if(!position(actor,a)||!position(s->player,b)||gh_player_target_angle_002da038(
               s->elf,s->elf_bytes,a,b,tracking,mul(rate,0.19634955f),&turn,&pc)){
                (void)fesetenv(&env);
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            float next_tracking,next_yaw;
            if(gh_id_angle_reference_001f7d48(add(tracking,turn),&next_tracking)||
               gh_id_angle_reference_001f7d48(add(yaw,turn),&next_yaw)){
                (void)fesetenv(&env);
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            put(p+0x600,bits(next_tracking));put(p+0x104,bits(next_yaw));
            put(p+0x5f0,remaining-1);
        }
        if(fesetenv(&env))return stop(s,0x230dcc,GH_ACTOR_MOTION_CALLEE);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        if(!p[0x1864]){
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_armed_attack(gh_enemy202_move *s,uint8_t *p)
{
    enum { ARMED_MOTION=180, ARMED_EFFECT, ARMED_TRACK, ARMED_STEP,
        ARMED_ROTATION, ARMED_TRANSLATION, ARMED_FINISH, ARMED_FOLLOWUP };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const int combination=s->pending_ai_pc==0x21fd50;
    const unsigned phase=p[0x2f6];
    /* 2337CC tests the attached object's kind. Both MD0 placements
     * reach 23387C for 363. Keep the completed, mirrored pair on resume. */
    const int exchanged=!combination&&s->pending_ai_pc==0x233738&&
        half(p+0x2f4)==0x4700&&r102_armed_em27(enemy,p)&&registered_motion(&s->runtime);
    if(exchanged&&phase==1&&(!completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)||
       (!bound_recovery_row(s,0x474)&&!bound_recovery_row(s,0x4a4))))
        return stop(s,0x233c90,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102=!combination&&(r102_armed_em00(enemy,p)||exchanged);
    /* 2337CC uses the kind of the live attachment. Bind the MD1 hand
     * through the same typed owner used when recovering from a drop. */
    const int held_md1=registered_armed_md1(s,p);
    /* The R204 EM05 group owns the original right-hand 3B7. Its
     * registration helper verifies the placement, MD occurrence and attachment. */
    const int r204_3b7 = gh_enemy_r204_3b7_group_model(motion->b.model) &&
                         ((combination && half(p + 0x2f4) == 0x1600) ||
                          (!combination && s->pending_ai_pc == 0x233738 && half(p + 0x2f4) == 0x4700));
    const unsigned equipped = r204_3b7
                                  ? 0x3b7
                                  : ((held_md1 || registered_em02_equipped_owner(s, p)) && equipped_resource_matches(s)
                                         ? gh_enemy_timers_weapon_kind(&enemy->timers)
                                         : 0);
    const gh_title_player_view *weapon=NULL;
    const gh_actor_model *weapon_model=NULL;
    if(r102){
        const gh_om_object *held=gh_enemy_timers_room_weapon(&enemy->timers);
        if(held&&held->runtime_kind==0x363){
            weapon=&held->view;
            weapon_model=&held->initialization->model;
        }
    }else if(equipped){
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
        if(held&&held->weapon&&held->weapon->kind==equipped){
            weapon=&held->weapon->object.view;
            weapon_model=&held->model;
        }
    }
    if(!weapon||word(p+0x6ec)||p[0x2f7]||(combination?(phase==1||phase>7):phase>1))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(combination&&!phase)p[0x2f6]=2;
        for(unsigned i=1;i<5;i++){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(combination&&p[0x2f6]==2){
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            /* 221D7C, 221E10, 221E94 select by the attached object's kind. */
            const uint16_t cue=equipped==0x362?0x112:
                (equipped==0x363||equipped==0x3b7)?0x11d:0x111;
            put(p+0x1870,0x13);put(p+0x1874,20);put(p+0x1878,0x3a);
            put(p+0x187c,0);put_half(p+0x1880,cue);
            put(p+0x1884,0x12);put(p+0x1888,40);put(p+0x188c,0x3b);
            put(p+0x1890,0);put_half(p+0x1894,cue);
            put(p+0x5fc,0);
            s->reaction_resource_offset=0x4c0;
            s->substate67_stage=ARMED_MOTION;
        }else if(combination&&p[0x2f6]==4){
            s->reaction_resource_offset=0x4cc;
            s->substate67_stage=ARMED_MOTION;
        }else if(combination&&p[0x2f6]==6){
            s->reaction_resource_offset=0x4e0;
            s->substate67_stage=ARMED_MOTION;
        }else if(p[0x2f6])s->substate67_stage=ARMED_TRACK;
        else if (equipped == 0x368 && gh_r301_cannon_armed_resource(&motion->b)) {
          /*2337CC..233824: real368 uses498 without an MT draw.*/
          p[0x1864] = 0;
          put(p + 0x5f0, 20);
          s->reaction_resource_offset = 0x498;
          s->substate67_stage = ARMED_MOTION;
        } else {
          p[0x1864] = 0;
          put(p + 0x5f0, 20);
          uint32_t draw;
          if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
          s->reaction_resource_offset = (draw & 1u) ? 0x4a4 : 0x474;
          s->substate67_stage = ARMED_MOTION;
        }
    }
    if(s->substate67_stage==ARMED_MOTION){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        const size_t row=s->reaction_resource_offset;
        if(!call->active){
            const unsigned heat=heat_category(s);
            if(combination&&!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 22276C/222814/22284C use 4E8 for 362 at both levels. */
            const size_t seq=row+(((row==0x4c0||row==0x498)&&heat==5)||(row==0x4e0&&equipped==0x362)?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<seq+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,combination?0x221f04:0x23380c,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+seq),
                /* 233824, 2338DC and 233A80 also pass t1=0. */
                0,(row==0x4cc||row==0x4e0)?2:combination?5:3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(row==0x4c0){
            put(p+0x600,word(p+0x104));
            p[0x2f6]=3;
            s->substate67_stage=ARMED_TRACK;
        }else if(row==0x4cc||row==0x4e0)s->substate67_stage=ARMED_EFFECT;
        else if (row == 0x498 && equipped == 0x368 && gh_r301_cannon_armed_resource(&motion->b)) {
          /*233830:2609A8(power60,shape19,effect3B,bank0,program111).*/
          put(p + 0x5f0, 20);
          for (unsigned offset = 0x1870; offset <= 0x1884; offset += 0x14) {
            put(p + offset, 0x13);
            put(p + offset + 4, 60);
            put(p + offset + 8, 0x3b);
            put(p + offset + 12, 0);
            put_half(p + offset + 16, 0x111);
          }
          s->substate67_stage = ARMED_EFFECT;
        } else {
          put(p + 0x5f0, 20);
          for (unsigned offset = 0x1870; offset <= 0x1884; offset += 0x14) {
            put(p + offset, 0x12);
            put(p + offset + 4, row == 0x474 ? 60 : 40);
            put(p + offset + 8, row == 0x474 ? 0x3b : 0x3a);
            put(p + offset + 12, 0);
            put_half(p + offset + 16, equipped == 0x361    ? 0x140
                                      : equipped == 0x362  ? 0x141
                                      : (equipped || r102) ? 0x142
                                                           : 0x140);
          }
          s->substate67_stage = ARMED_EFFECT;
        }
    }
    if(s->substate67_stage==ARMED_EFFECT){
        gh_effect_create_bindings bindings=s->impact_bindings;
        if(!bindings.storage.effects||bindings.work!=enemy->entry.b.work||
           bindings.random!=&enemy->entry.b.init->random)
            return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        bindings.model=weapon_model;
        gh_effect_create_call *effect=&s->death_effect_create;
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!effect->active){
            const int sweep=s->reaction_resource_offset==0x474;
            const uint32_t index=combination?
                (s->reaction_resource_offset==0x4e0?(heat==5?0x82:0x7d):(heat==5?0x81:0x7c)):
                s->reaction_resource_offset==0x498?(heat==5?0x7e:0x79):
                heat==5?(sweep?0x80:0x7f):(sweep?0x7b:0x7a);
            put(p+0x574,2);
            put_half(p+0x570,0);
            if ((s->reaction_resource_offset == 0x498 && gh_r301_armed47_bound(motion)) ||
                gh_r301_armed16_row(motion)) {
              const gh_effect_create_request request = {
                  .bank = 0x58, .index = index, .actor = weapon, .mode = 0, .selector = -1};
              if (gh_effect_create_begin(effect, &request))
                return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
              effect->attachment_selector = &enemy->entry.object.view;
              effect->configuration_nested_scale = word(p + 0x114);
            } else if (gh_effect_create_r101_weapon_002a8608(effect, weapon, &enemy->entry.object.view,
                                                             index, word(p + 0x114)))
              return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
            return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        if(combination&&s->reaction_resource_offset==0x4e0){
            put(p+0x5f0,10);
            p[0x1864]=0;
        }else if(combination){
            unsigned repetitions=1;
            if(heat>=3){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                repetitions+=draw&1u;
            }
            put_half(p+0x568,(uint16_t)repetitions);
        }else{
            static const uint8_t tracking_ticks[]={0,15,16,18,18,20};
            put(p+0x5f0,tracking_ticks[heat]);
            put(p+0x5fc,0);
        }
        ++p[0x2f6];
        s->substate67_stage=ARMED_TRACK;
    }
    if(s->substate67_stage==ARMED_TRACK){
        const uint32_t tracking=word(p+0x5f0);
        const int final_combination=combination&&p[0x2f6]==7;
        if(combination&&!final_combination&&word(p+0x604))
            return stop(s,0x221f9c,GH_ACTOR_MOTION_UNSUPPORTED);
        if((combination&&!final_combination)||tracking){
            float from[3],to[3],turn;
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float frame_rate=number(word((const uint8_t *)enemy->entry.b.work+0x55c));
            fenv_t env;
            if(!position(&enemy->entry.object.view,from)||!position(s->player,to)||
               !isfinite(rate)||!isfinite(frame_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float previous=combination?number(word(p+0x600)):yaw;
            const float cap=combination?mul(rate,number(0x3dc90fdb)):
                mul(mul(rate,number(0x3e490fdb)),frame_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,to,previous,cap,&turn,&pc);
            float next=status?0:add(yaw,turn),track=status?0:add(previous,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next)||
               (combination&&gh_id_angle_reference_001f7d48(track,&track)))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            if(combination)put(p+0x600,bits(track));
            if(!combination||final_combination)put(p+0x5f0,tracking-1);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=ARMED_STEP;
    }
    if(s->substate67_stage==ARMED_STEP){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        motion->sequence_held_weapon=weapon;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        motion->sequence_held_weapon=NULL;
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=ARMED_ROTATION;
    }
    if(s->substate67_stage==ARMED_ROTATION){
        if(combination&&p[0x2f6]!=7&&s->state71_exit){
            const uint8_t *manager=enemy->entry.b.init->enemies;
            const int no_followup=manager[0x53d]||manager[0x53c];
            if(p[0x2f6]==3)p[0x2f6]=(uint8_t)(no_followup?6:4);
            else{
                const uint16_t repetitions=(uint16_t)(half(p+0x568)-1u);
                put_half(p+0x568,repetitions);
                if((int16_t)repetitions<1||number(word(p+0x618))>16.0f||p[0x1864]||no_followup)
                    p[0x2f6]=6;
            }
            if(p[0x2f6]==6&&phase==3&&no_followup)s->substate67_stage=ARMED_FINISH;
        }
        if(s->substate67_stage==ARMED_ROTATION&&gh_player_root_rotation_0014f9f0(&enemy->entry.object.view,enemy->entry.b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(s->substate67_stage==ARMED_ROTATION)s->substate67_stage=ARMED_TRANSLATION;
    }
    if(s->substate67_stage==ARMED_TRANSLATION){
        if(gh_player_root_translation_0014f928(&enemy->entry.object.view,enemy->entry.b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ARMED_FINISH;
    }
    if(s->substate67_stage==ARMED_FINISH){
        if(s->state71_exit&&(!combination||p[0x2f6]==7)){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
            s->substate67_stage=5;
        }else{
            if(combination&&p[0x2f6]==7&&p[0x1864])put(p+0x5f4,0);
            if(!combination||word(p+0x5f4)){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            s->substate67_stage=ARMED_FOLLOWUP;
        }
    }
    if(s->substate67_stage==ARMED_FOLLOWUP){
        const gh_actor_motion_status status=finish_attack_followup(s,p,1);
        if(status)return status;
    }
    return advance_state0_tail(s,p);
}
