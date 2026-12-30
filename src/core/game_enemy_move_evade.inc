static int registered_unarmed_evade(const gh_enemy202_move *s,const uint8_t *p,int binding,int returning)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    /* 214E80 subtracts 205. MD0 and MD1 both take EC/F0.
     * MD1 reaches variant one from deflection, not 24E524 recoil. */
    const int md1=word(p+0x564)==0x203;
    const int armed=gh_enemy_room363_attached(s->enemy)&&!s->enemy->timers.room_weapon_drop_stage;
    if(!s->enemy||m!=&s->enemy->motion.motion||s->runtime.entry!=&s->enemy->entry||
       s->runtime.timers!=&s->enemy->timers||s->enemy->timers.held||
       (room_pickup_pending(s->runtime.timers)&&!armed)||
       !positive_hp(p)||p[0x17c3]>1||!registered_default_reaction_owner(s,p)||
       m->b.model->motion_owner!=m||!own_motion_resource(&m->b)||m->b.resource_bytes<0xf4||
       m->b.resource_bytes!=s->runtime.entry->resource.file_extent||
       !gh_enemy_entry_model_has_registered_resource(m->b.model))return 0;
    if(md1&&(armed||!registered_md1_walk_owner(s,p,0)))return 0;
    if(returning)return completed_default_evade(s);
    if(md1&&p[0x2f7]!=1)return 0;
    if(half(p+0x2f4)!=0xa00||p[0x2f6]!=(binding?0:1)||p[0x2f7]>1)return 0;
    const uint32_t start=p[0x2f7]?0:0x40a00000u;
    const uint16_t flags=p[0x17c3]?0x42:0x40;
    if(!binding)return bound_recovery_row(s,0xec)&&completed_registered_motion_call(s,start,3,flags);
    if(!call->active)return (!armed||word(p+0x17b4)==12)&&
        (!md1||gh_actor_motion_bound_deflect(m,0x3bc))&&unarmed_evade_predecessor(s,p);
    /* Opening C1 clears the old receipt before releasing its effects. */
    return recovery_call_has_row(s,0xec)&&!call->complete&&call->release_previous&&
        call->next.model==m->b.model&&call->next.work==m->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==m->b.resource_bytes&&call->start_frame_bits==start&&
        call->blend_frames==3&&call->flags==flags;
}

/* 436310[3] reaches 215330. Both outcomes keep the issued EC/F0
 * invocation through the attack choice and the 2705D8 return. */
static int registered_md1_evade_exit(const gh_enemy202_move *s,const uint8_t *p)
{
    return word(p+0x564)==0x203&&registered_md1_walk_owner(s,p,0)&&
        !s->runtime.motion->original_call.start_frame_bits&&completed_default_evade(s)&&
        (p[0x436]||((half(p+0x3ac)&0x10u)&&number(word(p+0x17cc))<=0));
}

/* Original 214DE0 rear evade. EM00 and EM03 use EC/F0. R104 uses 194C/1950. */
static int r702_plain_evade_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || s->pending_ai_pc != 0x214de0 ||
      !gh_r702_plain_binding(&s->runtime.motion->b) || invalid_registered_motion_witness(s) ||
      !positive_hp(p) || p[0x17c3] > 1 || s->enemy->timers.held || s->enemy->timers.loose ||
      room_pickup_pending(&s->enemy->timers) || s->enemy->timers.room_weapon_handle || word(p + 0x6e4) ||
      word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704) ||
      word(p + 0x708))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage >= 243 && s->substate67_stage <= 247 && gh_r702_md0_evade_pair(m))
    return 1;
  if (half(p + 0x2f4) != 0xa00 || p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  if (p[0x2f6])
    return gh_r702_md0_evade_pair(m);
  if (gh_r702_md0_queued_pair(m, p))
    return 1;
  return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0xec, 0xf0,
                                                    p[0x2f7] ? 0u : 0x40a00000u, 3, 0x40u | 2u * p[0x17c3],
                                                    1);
}

/*273960: search the three original player-facing forward rays. Each
 * attempted segment starts at playerY+.5; the first unobstructed endpoint
 * becomes26E988's timed mode0E destination. No random draw occurs here. */
static gh_actor_motion_status evade_player_clear_00273960(gh_enemy202_move *s, uint8_t *p, int *chosen)
{
  *chosen = 0;
  float player[3], sine, cosine;
  uint32_t pc = 0;
  if (!s->player || !position(s->player, player) || !s->enemy->b.actors)
    return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;
  if (!set_round(&env, FE_TONEAREST))
    return stop(s, 0x147988, GH_ACTOR_MOTION_CALLEE);
  const int trig = gh_sdk_rotation_sincos_reference_0030a5d0(number(word(s->player->bytes + 0x104)), &sine,
                                                             &cosine, GH_STATIC_BINARY32_REFERENCE, &pc);
  if (fesetenv(&env) || trig)
    return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
  const float matrix[16] = {cosine, 0, -sine, 0, 0, 1, 0, 0, sine, 0, cosine, 0, 0, 0, 0, 1};
  static const float local_to[3][3] = {{0, .5f, 6.5f}, {6.5f, .5f, 6.5f}, {-6.5f, .5f, 6.5f}};
  for (unsigned i = 0; i < 3; i++) {
    gh_scene_ray_request ray = {.mask = 7, .segmented = 1};
    int hit = 0;
    if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){0, .5f, 0}, ray.from) ||
        gh_scene_at_apply_world_001508d8(matrix, local_to[i], ray.to))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TONEAREST))
      return stop(s, 0x273960, GH_ACTOR_MOTION_CALLEE);
    for (unsigned axis = 0; axis < 3; axis++) {
      ray.from[axis] = add(ray.from[axis], player[axis]);
      ray.to[axis] = add(ray.to[axis], player[axis]);
    }
    if (fesetenv(&env))
      return stop(s, 0x273960, GH_ACTOR_MOTION_CALLEE);
    if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
      return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!hit) {
      /* The existing effect/route task at738 must still retire through
    * its original1D0408; do not silently overwrite a live task. */
      if (word(p + 0x738))
        return stop(s, 0x1d0408, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x16e0, 0);
      put(p + 0x16d4, word(p + 0x16d4) | 0x800u);
      memcpy(p + 0x16b0, ray.to, 12);
      put(p + 0x16c0, 0x42f00000u);
      put(p + 0x16c4, 0xe);
      enemy_decision(p, 0, 0x13, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
  }
  return GH_ACTOR_MOTION_OK;
}

/* 215C60 can run after 215924 has already changed the action and variant.
 * Check the issued clip against 214E70. The live variant only describes
 * its seek while the original 0A action is still active. Ownership and
 * any held equipment have been checked by the producer on this entry. */
static int issued_rear_evade_exit(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (s->pending_ai_pc != 0x214de0 || s->substate67_stage != 245 || !m || !m->motion.frames ||
      p[0x17c3] > 1 || p[0x1864] > 1 || !positive_hp(p) || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !registered_own_motion_resource(s) || invalid_registered_motion_witness(s))
    return 0;
  /* EC/F0 is also used by the default deflection and recoil owners.
   * Their original predecessor checks still run in RETURN_OTHER. */
  gh_enemy_evade_plan plan;
  if (gh_enemy_evade_plan_00214de0(s->elf, s->elf_bytes, word(p + 0x564), 0, 0, &plan) ||
      plan.service != GH_ENEMY_EVADE_DIRECT || plan.motion == 0xec || !bound_recovery_row(s, plan.motion))
    return 0;
  const uint32_t start = m->original_call.start_frame_bits;
  const unsigned mode = half(p + 0x2f4);
  if (mode == 0xa00 && p[0x2f6] == 1) {
    if (p[0x2f7] > 1 || start != (p[0x2f7] ? 0 : bits(plan.duration)))
      return 0;
  } else {
    /* 215800 may have published 16, 15 or a new 0A/variant one. */
    if (plan.motion != 0x10dc || (mode != 0xa00 && mode != 0x1600 && mode != 0x1500) ||
        (start && start != bits(plan.duration)))
      return 0;
  }
  if (!completed_registered_motion_call(s, start, 3, 0x40u | 2u * p[0x17c3]))
    return 0;
  /* Some sequences end with the time already past the last sample.
   * Otherwise validate the retained event interval before using bit 10. */
  if (m->sequence_time >= m->motion.frames)
    return isfinite(m->sequence_time) && word(p + 0x41c) == bits(m->sequence_time);
  return completed_interval_track(m, p, NULL, 0) &&
         (motion_at_last_frame(m, p) || ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}

static gh_actor_motion_status advance_rear_evade_00214de0(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=240, TURN, SAMPLE, CHOOSE, ATTACK, RESET, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned stamp=half(p+0x640);
    uint32_t pc=0;
    const int opening=work->room==0x100&&word(p+0x564)==0x200&&(stamp==8||stamp==20||r100_at2_formation(work,p)||r100_at3_enemy(work,p));
    const int arena=r103_arena_em00(&enemy->entry);
    const int boss=r103_arena_boss(&enemy->entry);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const unsigned variant=p[0x2f7];
    const int side_em00=work->room==0x101&&word(p+0x564)==0x200&&stamp==0x18&&p[0x1650]==6;
    /* 436120[211-205] uses 215070, D08 for six frames at unit speed.
     * 436310[211-200] goes straight to 215780. */
    const int em11_step =
        work->room == 0x605 && s->pending_ai_pc == 0x214de0 && gh_r605_em11_resource(&motion->b) &&
        motion == &enemy->motion.motion && registered_motion(&s->runtime) &&
        s->runtime.entry == &enemy->entry && s->runtime.timers == &enemy->timers && positive_hp(p) &&
        variant == 1 && half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 &&
        (!p[0x2f6] ? (s->substate67_motion.active ||
                      (completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0xd18)))
                   : (completed_registered_motion_call(s, 0, 3, 0x40u | 2u * p[0x17c3]) &&
                      bound_recovery_row(s, 0xd08)));
    const int side_em0f=r101_arena_em0f(enemy);
    const int r603_d08=r603_d08_evade_owner(s,p);
    const int step_d08=side_em0f || em11_step || r603_d08 || r700_em0f_d08_evade_owner(s,p);
    /* Dependency 0227 reaches 214EAC (row EC) and the ordinary 215374 exit. */
    const int side_em27=r101_arena_em27(work,p);
    const int registered_em27=word(p+0x564)==0x227&&registered_motion(&s->runtime)&&
        s->runtime.entry==&enemy->entry&&enemy->entry.object.view.bytes==p;
    /* 214DE0 default EC/F0, then 215374's ordinary 202 choice. */
    const int released_em02=variant==1&&word(p+0x564)==0x202&&
        enemy->entry.initialize.model.occurrence==4&&registered_em02_after_drop(s,p);
    const unsigned stage=s->substate67_stage;
    /*43619C->215124 and4363A0->215460: registered EM24/MD3
     *shares the escort's15A4, four-tick interval and original tail. */
    const int r702_em24 =
        (gh_r702_em24_binding(&motion->b)||gh_r700_em24_recovery_binding(&motion->b)) &&
        s->runtime.entry == &enemy->entry &&
        s->runtime.motion == motion && s->runtime.timers == &enemy->timers &&
        motion->b.model == &enemy->entry.initialize.model.model && motion->b.model->root.bytes == p &&
        registered_motion(&s->runtime) && positive_hp(p) && half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 &&
        variant <= 1 && p[0x17c3] <= 1 && !enemy->timers.held && !enemy->timers.loose &&
        !room_pickup_pending(&enemy->timers) && !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) &&
        !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) && !word(p + 0x708);
    const int r202_escort = r202_escort_evade_owner(s, p) || r702_em24;
    /*24F and20C both dispatch2150F8/215780:1EBC,7 ticks,scale1.5. */
    const int r805_em4f = gh_r805_em4f_attack_binding(&motion->b) && registered_stage6_owner(s, p) &&
                          s->runtime.motion == motion && s->runtime.timers == &enemy->timers &&
                          positive_hp(p) && half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 && variant <= 1 &&
                          p[0x17c3] <= 1 && !enemy->timers.held && !enemy->timers.loose &&
                          !room_pickup_pending(&enemy->timers) && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                          !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) &&
                          !word(p + 0x708);
    /*436120[21C-205] ->214F14,10DC,duration3,scale1. */
    const int r803_rear = work->room == 0x803 && word(p + 0x564) == 0x21c &&
                          gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, 0x803) &&
                          gh_enemy_mixed_matches_runtime(&enemy->entry.request, 0x803, 0x21c) &&
                          registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
                          registered_motion(&s->runtime) && positive_hp(p) && half(p + 0x2f4) == 0xa00 &&
                          p[0x2f6] <= 1 && variant <= 1 && p[0x17c3] <= 1 && r203_held_shield(s, p) &&
                          !room_pickup_pending(&enemy->timers) && !word(p + 0x6ec) && !word(p + 0x6f0);
    const int r702_md2=r702_md2_evade_owner(s,p)&&half(p+0x2f4)==0xa00&&p[0x2f6]<=1&&variant<=1;
    const int r702_armed=r702_armed_owner(s,p)&&half(p+0x2f4)==0xa00&&p[0x2f6]<=1&&variant==1;
    const int r702_plain_evade=r702_plain_evade_owner(s,p);
    const int em2a_evade =
        word(p + 0x564) == 0x22a && r701_em2a_evade_owner(s, p) &&
        ((half(p + 0x2f4) == 0xa00 && variant == 1 &&
          ((!p[0x2f6] && (s->substate67_motion.active ||
                          (completed_registered_motion_call(s, 0, 5, 0) && bound_recovery_row(s, 0x67c)) ||
                          /* The home walk can also hand 214DE0 a live 648.
              * Its EM1D SEQ has no interval records. */
                          (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                           bound_recovery_row(s, 0x648) && completed_interval_sample(motion, p, 0)))) ||
           (p[0x2f6] == 1 && completed_default_evade(s)))) ||
         r701_em2a_evade_call(s, p));
    const int unarmed_evade=(word(p+0x564)==0x200||word(p+0x564)==0x203)&&registered_unarmed_evade(s,p,
        stage==BIND||(!stage&&!p[0x2f6]),stage==RESET||(stage>=5&&stage<=38));
    /* A 20CEE8 refund cannot become 24E524's variant-one recoil by
     * changing the variant byte. Keep the original registered binding. */
    const int restored_approach=opening&&stamp==8&&word(p+0x16c4)==3&&
        !p[0x2f6]&&word(p+0x17ac)==half(p+0x54a)&&(word(p+0x16d0)&~0x400u)==0x24200202u;
    const int em25_rear =
        r702_em25_rear_owner(s, p) &&
        ((half(p + 0x2f4) == 0xa00 && variant <= 1 &&
          ((!p[0x2f6] && ((!s->substate67_motion.active && gh_r702_em25_navigation_call(motion)) ||
                          (stage == BIND && s->substate67_motion.active && !s->substate67_motion.complete &&
                           gh_actor_motion_matches_pending_enemy_call(
                               s->runtime.entry, &s->substate67_motion, motion, 0x10dc, 0x10e0,
                               variant ? 0 : 0x40400000u, 3, 0x40u | 2u * p[0x17c3], 1)))) ||
           (p[0x2f6] == 1 && bound_recovery_row(s, 0x10dc) &&
            completed_registered_motion_call(s, variant ? 0 : 0x40400000u, 3, 0x40u | 2u * p[0x17c3])))) ||
         r702_em25_rear_end(s, p));
    const int em76_rear = r700_em76_rear_owner(s,p);
    const int em56_rear = gh_r406_ranged_binding(&motion->b) && registered_own_motion_resource(s) &&
                          !invalid_registered_motion_witness(s) && s->runtime.entry == &enemy->entry &&
                          s->runtime.motion == motion && s->runtime.timers == &enemy->timers &&
                          positive_hp(p) && half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 && variant <= 1 &&
                          p[0x17c3] <= 1 && !enemy->timers.held && !enemy->timers.loose &&
                          !room_pickup_pending(&enemy->timers) && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                          !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x708);
    const int rear_step = r803_rear || em25_rear || em76_rear;
    if (!em56_rear && !em2a_evade && !rear_step && !r805_em4f && !r702_md2 && !r702_armed && !r702_plain_evade && !r202_escort &&
        !unarmed_evade &&
        (restored_approach ||
         (!opening && !arena && !boss && !r104 && !side_em00 && !step_d08 && !side_em27 &&
          !registered_em27 && !released_em02) ||
         (variant != 1 && !(variant == 0 && (r104 || boss || registered_em27)))))
      return stop(s, 0x214de0, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(em56_rear)s->reaction_resource_offset=0;
        if(p[0x2f6]>1)return advance_state0_tail(s,p);
        s->substate67_stage=p[0x2f6]?TURN:BIND;
    }
    if(s->substate67_stage==BIND){
        if(word(p+0x6e4)||word(p+0x6e8))return stop(s,0x26a938,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708)){uint32_t at=0;if(gh_enemy_r506_37a_idle_001d05c0(s->enemy,&at))return stop(s,at?at:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);}
        /* Matched214DE0 also passes276468's boolean mirror bit for214/215.
         * Reuse the existing boss motion path only on its registered model;
         * the authored EC/F0 pair and binding bounds are checked below. */
        const int registered_boss=boss&&motion->b.model==&enemy->entry.initialize.model.model&&
            gh_enemy_entry_model_is_registered(motion->b.model);
        if(boss&&!variant&&!registered_boss)
            return stop(s,0x214de0,GH_ACTOR_MOTION_UNSUPPORTED);
        if (p[0x17c3] && !step_d08 && !side_em27 && !r104 && !registered_boss && !registered_em27 &&
            !released_em02 && !em56_rear && !em2a_evade && !unarmed_evade && !r702_md2 && !r702_armed &&
            !r702_plain_evade && !r702_em24 && !r805_em4f && !rear_step)
          return stop(s, 0x276468, GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const unsigned dependency = word(p + 0x564);
            const unsigned hot = !!(word(p + 0x16d4) & 0x04000000u);
            gh_enemy_evade_plan plan;
            gh_actor_motion_status rc = gh_enemy_evade_plan_00214de0(
                s->elf, s->elf_bytes, dependency, s->reaction_resource_offset == 0x2b8c, hot, &plan);
            if (rc)
              return stop(s, 0x214ea0, rc);
            /* 214F88 issues the guard only on an odd draw. A failed bind
             * retries the saved row without consuming MT or issuing it again. */
            if ((plan.service == GH_ENEMY_EVADE_GUARD) != !!em56_rear ||
                plan.service == GH_ENEMY_EVADE_VARIANT || plan.service == GH_ENEMY_EVADE_LINKED)
              return stop(s, 0x214de0, GH_ACTOR_MOTION_UNSUPPORTED);
            if (plan.service == GH_ENEMY_EVADE_GUARD && !s->reaction_resource_offset) {
              uint32_t draw;
              if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              if (draw & 1u) {
                rc = gh_enemy_evade_plan_00214de0(s->elf, s->elf_bytes, dependency, 1, hot, &plan);
                if (rc)
                  return stop(s, 0x214ea0, rc);
                for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
                  put(p + off, 0);
                  put(p + off + 4, 50);
                  put(p + off + 8, 0x37);
                  put(p + off + 12, UINT32_MAX);
                  put_half(p + off + 16, 0);
                }
              }
              s->reaction_resource_offset = plan.motion;
            }
            if (!resource->bytes || !resource->file_extent_known ||
                resource->file_extent < plan.sequence + 4 || resource->file_extent > resource->size ||
                motion->b.resource != resource->bytes)
              return stop(s, 0x2151e4, GH_ACTOR_MOTION_BOUNDS);
            const uint32_t mtb = word(resource->bytes + plan.motion),
                           seq = word(resource->bytes + plan.sequence);
            if(r104&&(mtb!=0x2c8540||seq!=0x2c9900))
                return stop(s,0x2151e4,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint32_t duration = bits(plan.duration);
            /* 2151E8 makes variant zero seek to duration with immediate
             * cooldown. Variant one starts at zero and counts down duration. */
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,mtb,seq,variant?0:duration,3,0x40u|(p[0x17c3]?2u:0u),1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            put(p + 0x604, bits(plan.scale));
            put(p+0x600,variant?duration:0);
            if(!variant||!duration)put(p+0x54c,0x41700000);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x16e0,0);
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float from[3],to[3],delta;
        const float rate=number(word(p+0x5a8)),yaw=number(word(p+0x104));
        const float frame_rate=number(word((const uint8_t *)work+0x55c)),timer=number(word(p+0x600));
        fenv_t env;
        if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||!isfinite(frame_rate)||
           !isfinite(timer)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3e490fdb)),frame_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(
            s->elf,s->elf_bytes,from,to,yaw,cap,&delta,&pc);
        float next=status?yaw:add(yaw,delta);
        const float remaining=timer>0?sub(timer,rate):timer;
        if(fesetenv(&env)||status||!isfinite(remaining))
            return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        if(timer>0){
            put(p+0x600,bits(remaining));
            if(remaining<=0)put(p+0x54c,0x41700000);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        const float resistance=number(word(p+0x17cc));
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!isfinite(resistance))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended||(resistance<=0&&(half(p+0x3ac)&0x10u))?CHOOSE:ROTATE;
    }
    /* 215300 reads the live dependency again after sampling. Limit the
     * lookup to the choice and its interruptible ray/attack branches.
     * The guard's separate stage 248 is a translation continuation. */
    const unsigned phase = s->substate67_stage;
    gh_enemy_evade_exit tail = GH_EVADE_RESET;
    if (phase == CHOOSE || (phase >= EM08_DRAW_ROUTE && phase <= EM08_OBJECT_PENDING) ||
        (!em56_rear && phase >= 248 && phase <= 253)) {
      gh_actor_motion_status rc = gh_enemy_evade_exit_00215300(s->elf, s->elf_bytes, word(p + 0x564),
                                                               number(word(p + 0x618)), &tail);
      if (rc)
        return stop(s, 0x215324, rc);
      if ((phase != CHOOSE && tail != (phase < CHOOSE ? GH_EVADE_OBJECT : GH_EVADE_ESCORT)) ||
          (tail == GH_EVADE_ESCORT && !r202_escort) ||
          (tail == GH_EVADE_OBJECT && (!r202_escort || !r203_em08_shared_owner(s, p))))
        return stop(s, 0x215324, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const int em08_evade = tail == GH_EVADE_OBJECT;
    const int escort_evade = tail == GH_EVADE_ESCORT;
#include "game_enemy_move_r202_escort_evade_tail.inc"
    /*436330[208]->215564 differs from205's215460. Keep every
     * consumed low-bit decision in the continuation before a ray/chooser. */
    if (em08_evade && s->substate67_stage == CHOOSE) {
      const float distance = number(word(p + 0x618)), cooldown = number(word(p + 0x16e4));
      uint32_t draw;
      if (!isfinite(distance) || !isfinite(cooldown) || distance < 0)
        return stop(s, 0x215564, GH_ACTOR_MOTION_UNSUPPORTED);
      if (distance < 9 && cooldown <= 0) {
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!(draw & 3u)) {
          put(p + 0x16e4, 0x43960000u);
          enemy_decision(p, 0, 0x2d, 0);
          s->substate67_stage = 5;
          return advance_state0_tail(s, p);
        }
      }
      s->substate67_stage = EM08_DRAW_ROUTE;
    }
    if (em08_evade && s->substate67_stage == EM08_DRAW_ROUTE) {
      uint32_t draw;
      if (number(word(p + 0x618)) < 9) {
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage = (draw & 1u) ? EM08_TEST_ROUTE : EM08_FAR_OBJECT;
      } else
        s->substate67_stage = EM08_FAR_OBJECT;
    }
    if (em08_evade && s->substate67_stage == EM08_TEST_ROUTE) {
      int chosen;
      gh_actor_motion_status status = evade_player_clear_00273960(s, p, &chosen);
      if (status)
        return status;
      if (chosen) {
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = EM08_FAR_OBJECT;
    }
    if (em08_evade && s->substate67_stage == EM08_FAR_OBJECT) {
      if (number(word(p + 0x618)) > 9 && word(p + 0x700))
        return stop(s, 0x1d0b08, GH_ACTOR_MOTION_UNSUPPORTED);
      s->substate67_stage = EM08_NEAR_OBJECT;
    }
    if (em08_evade && s->substate67_stage == EM08_NEAR_OBJECT) {
      uint32_t draw;
      if (number(word(p + 0x618)) < 6.25f) {
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if ((draw & 1u) && word(p + 0x700)) {
          s->substate67_stage = EM08_OBJECT_PENDING;
          return stop(s, 0x1d0b08, GH_ACTOR_MOTION_UNSUPPORTED);
        }
      }
      s->substate67_stage = EM08_DRAW_ATTACK;
    }
    if (em08_evade && s->substate67_stage == EM08_DRAW_ATTACK) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (draw & 1u) {
        put(p + 0x16dc, 0);
        put(p + 0x16e0, 0);
        s->substate67_stage = EM08_CHOOSE_ATTACK;
      } else {
        enemy_decision(p, 0, 0xa, 1);
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
    }
    if (em08_evade && s->substate67_stage == EM08_CHOOSE_ATTACK) {
      int chosen;
      gh_actor_motion_status status = attack_choice_00262aa8(s, p, &chosen);
      if (status)
        return status;
      if (chosen) {
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = RESET;
    }
    if (em08_evade && s->substate67_stage == EM08_OBJECT_PENDING)
      return stop(s, 0x1d0b08, GH_ACTOR_MOTION_UNSUPPORTED);
    if (s->substate67_stage == CHOOSE && tail == GH_EVADE_DISTANCE) {
      /*436310[228-200] ->215330: beyond3.5 units choose0F/10
         * from raw bit8 without MT. Otherwise use the original parity
         * draw and262AA8 below. Do not replace this with MD2's no-draw. */
      const float distance = number(word(p + 0x618));
      if (!isfinite(distance))
        return stop(s, 0x21533c, GH_ACTOR_MOTION_BOUNDS);
      if (distance > 12.25f) {
        enemy_decision(p, 0, (word(p + 0x16d4) & 8u) ? 0x10 : 0xf, 0);
        s->substate67_stage = RESET;
      }
    }
    if (s->substate67_stage == CHOOSE && tail == GH_EVADE_DIRECT_DRAW) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      enemy_decision(p, 0, (draw & 1u) ? 0x20 : 0x19, 0);
      s->substate67_stage = 5;
      return advance_state0_tail(s, p);
    }
    if (tail == GH_EVADE_GUARD && s->substate67_stage == CHOOSE) {
      const float distance = number(word(p + 0x618));
      if (!isfinite(distance))
        return stop(s, 0x2159f8, GH_ACTOR_MOTION_BOUNDS);
      if (work->room == 0x406 && distance > 25.0f) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (!(draw & 3u)) {
          enemy_decision(p, 0, 0x6b, 0);
          s->substate67_stage = 5;
          return advance_state0_tail(s, p);
        }
      }
      if (distance < 25.0f) {
        enemy_decision(p, 0, distance < 4.0f ? 0x16 : 0x17, 0);
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = RESET;
    }
    /* 215390 can return directly, choose a close attack or fall through to 215374. */
    if (tail == GH_EVADE_ROUTE && s->substate67_stage == CHOOSE) {
      const uint32_t route = word(p + 0x16d4);
      const float distance = number(word(p + 0x618));
      uint32_t draw = 0;
      if (!isfinite(distance))
        return stop(s, 0x215390, GH_ACTOR_MOTION_BOUNDS);
      if (!(route & 0x10000u) && (route & 0x80u) &&
          gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      unsigned next = 0;
      if ((route & 0x10000u) || (draw & 1u))
        next = 0x8a;
      else if ((route & 0x100u) && (int8_t)p[0x1869] > 0 && distance > 9.0f)
        next = 0x39;
      else if (!(route & 0x380u) && distance > 9.0f && (int32_t)word(p + 0x17a8) >= 51)
        next = 0x3a;
      if (next) {
        enemy_decision(p, 0, (uint8_t)next, 0);
        s->substate67_stage = 5;
      } else if (route & 0x10380u)
        s->substate67_stage = ATTACK;
    }
    if (tail == GH_EVADE_SHIELD && s->substate67_stage == CHOOSE) {
      const float distance = number(word(p + 0x618));
      uint32_t draw;
      if (!isfinite(distance))
        return stop(s, 0x215800, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      if ((draw & 1u) && distance < 6.25f) {
        enemy_decision(p, 0, 0x16, 0);
        s->substate67_stage = RESET;
      } else if (distance < 6.25f) {
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u) {
          enemy_decision(p, 0, 0xa, 1);
          s->substate67_stage = RESET;
        } else
          s->substate67_stage = ATTACK;
      } else
        s->substate67_stage = ATTACK;
    }
    if (tail == GH_EVADE_RESET && s->substate67_stage == CHOOSE)
      s->substate67_stage = RESET;
    if(s->substate67_stage==CHOOSE){
      /* Only these tails can fall through to the parity draw at 215374. */
      if (tail != GH_EVADE_PARITY && tail != GH_EVADE_DISTANCE && tail != GH_EVADE_ROUTE &&
          tail != GH_EVADE_PAIRED)
        return stop(s, 0x215324, GH_ACTOR_MOTION_UNSUPPORTED);
      if (tail == GH_EVADE_PAIRED) {
        /* 294970 reads the native enemy manager's original pairing timer. */
        const float paired = number(word(enemy->entry.b.init->enemies + 0x544));
        const float distance = number(word(p + 0x618));
        if (!isfinite(paired) || !isfinite(distance))
          return stop(s, 0x294970, GH_ACTOR_MOTION_BOUNDS);
        if (paired > 0 && distance < 36.0f) {
          enemy_decision(p, 0, distance < 9.0f ? 0xa : 0x17, 1);
          s->substate67_stage = 5;
          return advance_state0_tail(s, p);
        }
      }
        uint32_t random;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(random&1u){
            enemy_decision(p,0,0x16,0);
            s->substate67_stage=RESET;
        }else s->substate67_stage=ATTACK;
    }
    if(s->substate67_stage==ATTACK){
        int chosen;
        gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=RESET;
    }
    if(s->substate67_stage==RESET){
        /* Use the producer's validated return across ordinary direct rows. */
        const enemy_choice_source source = issued_rear_evade_exit(s, p) ? RETURN_ENDED : RETURN_OTHER;
        gh_actor_motion_status status = choose_after_motion_002705d8(s, p, source);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(side_em0f&&number(word(p+0x1714))<=0&&(half(p+0x3ac)&1u)&&word(p+0x6e4))
            return stop(s,0x26a638,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_player_root_translation_scaled_0014f928(actor,work,number(word(p+0x604)),
              GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage = em56_rear ? 248 : 5;
    }
    if (em56_rear && s->substate67_stage == 248) {
      gh_actor_motion_status status = gh_enemy_attack_area_00260b30(s);
      if (status)
        return status;
      s->substate67_stage = 5;
    }
    return advance_state0_tail(s,p);
}
