#include "game_actor_motion_r602_em64_grab.h"
#include "game_actor_motion_r301_em71_grab.h"
/* Original 270DB0 reach test, including the registered EM20 size. The
 * short ray consults the canonical scene owner with the original mask. */
static gh_actor_motion_status grab_reach_00270db0(gh_enemy202_move *s,uint8_t *p,int *reached)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_title_player_view *player=s->player;
    const gh_boot_work *work=runtime->entry->b.work;
    *reached=0;
    if(!player||!player->bytes||player->size<0x15f8)
        return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cooldown=number(word(player->bytes+0x54c));
    if(!isfinite(cooldown))return stop(s,0x270db0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(cooldown>0||(work->system_flags&8u)||!positive_hp(player->bytes)||
       (word(player->bytes+0x15f4)&0x1000u))
        return GH_ACTOR_MOTION_OK;

    float origin[3],target[3],sn,cs,inverse[16],local[4];
    uint32_t pc=0;
    if(!position(actor,origin)||!position(player,target))
        return stop(s,0x147c40,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sn,&cs,
         GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float basis[16]={cs,0,-sn,0, 0,1,0,0, sn,0,cs,0,
         origin[0],origin[1],origin[2],1};
    if(gh_actor_matrix_inverse_00147568(basis,inverse,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147568,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_scene_at_apply_world_001508d8(inverse,target,local))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int own220=registered_devil_grab_motion(s);
    /*446058 ->270EEC uses the actual left-hand shield, not+6EC. */
    const int shield=r203_shield_grab_owner(s,p);
    const int em65=r704_em65_grab_owner(s,p);
    const int em64=gh_r602_em64_grab_row(s->runtime.motion)!=0;
    const float half_width=shield?1.5f:(own220||em65||em64)?1.0f:number(0x3f333333);
    const float depth=em64?4.0f:shield?2.5f:(own220||em65)?2.0f:
        (word(p+0x564)==0x20a||gh_r301_em71_grab_row(runtime->motion))?number(0x3fe66666):1.5f;
    if(local[0]<-half_width||local[0]>half_width||local[1]<-0.5f||local[1]>0.5f||
       local[2]<0||local[2]>depth)
        return GH_ACTOR_MOTION_OK;

    gh_scene_ray_request ray={.mask=1,.flags=0x10,.segmented=1};
    memcpy(ray.from,origin,12);
    memcpy(ray.to,target,12);
    ray.from[3]=ray.to[3]=1;
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2710b8,GH_ACTOR_MOTION_CALLEE);
    ray.from[1]=add(ray.from[1],0.5f);
    ray.to[1]=add(ray.to[1],0.5f);
    if(fesetenv(&env))return stop(s,0x2710b8,GH_ACTOR_MOTION_CALLEE);
    int hit;
    if(!runtime->bindings->actors||gh_scene_ray_query_00131e10(runtime->bindings->actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    *reached=!hit;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_player_grab(gh_enemy202_move *s,
    gh_enemy202_player_grab grab,void *context,gh_game_action_buttons *buttons)
{
    if(!s||!grab||!buttons)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->stage&&(s->player_grab!=grab||s->player_grab_context!=context||s->grab_buttons!=buttons))
        return GH_ACTOR_MOTION_ARGUMENT;
    s->player_grab=grab;
    s->player_grab_context=context;
    s->grab_buttons=buttons;
    return GH_ACTOR_MOTION_OK;
}

/*439DC0[265-202] ->2350F4: EM65 owns39D0 and its rank5 SEQ.
 *The catch publishes5E/arg17; it is independent of EM52's far grab. */
static int r704_em65_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->pending_ai_pc != 0x234d30 ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !gh_enemy_r704_model(s->runtime.motion->b.model) || !positive_hp(p) || p[0x17c3] || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage == 170 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, 0x39d0,
                                                      heat_category(s) == 5 ? 0x39d8 : 0x39d4, 0, 10, 0, 1);
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (m->motion.offset == word(e->resource.bytes + 0x39d0) &&
      (m->sequence_offset == word(e->resource.bytes + 0x39d4) ||
       m->sequence_offset == word(e->resource.bytes + 0x39d8)))
    return 1;
  return word(p + 0x2f4) == 0x4b00 && (!s->substate67_stage || s->substate67_stage == 170) &&
         bound_recovery_row(s, 0x3734);
}

/*439DC0[279-202] ->234F38. Three real own grab pairs; success
 *439FE0[279-202] ->235AFC uses54/arg12 or56/arg14 according to5F8. */
static int r804_em79_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  /*211C08's completed1D0818 leaves the broken362 in the timer owner
   * while its independent native fade runs. It is no longer +6EC/held. */
  const gh_enemy_weapon_init *loose =
      s && s->enemy ? gh_enemy_timers_loose_weapon_runtime(&s->enemy->timers) : NULL;
  const gh_enemy_weapon *broken = loose ? gh_r804_broken362_factory(&loose->model) : NULL;
  const int detached =
      broken && s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
      !loose->parent && !loose->parent_model && broken->r804_break_stage == 5 &&
      broken->loose_source_handle == s->enemy->entry.handle &&
      broken->bindings.work == s->enemy->entry.b.work && broken->bindings.pools == s->enemy->entry.b.pools;
  if (!s || !s->enemy || s->runtime.timers != &s->enemy->timers || s->pending_ai_pc != 0x234d30 ||
      !gh_r804_entry_binding(&s->runtime.motion->b) || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || !positive_hp(p) || p[0x17c3] || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->held ||
      (s->runtime.timers->loose && !detached) || s->runtime.timers->room_weapon_handle ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s))
    return 0;
  const unsigned row = s->reaction_resource_offset;
  if (s->substate67_motion.active && s->substate67_stage == 170)
    return (row == 0x20cc || row == 0x20f0 || row == 0x210c) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row,
                                                      row + (heat_category(s) == 5 ? 8u : 4u), 0, 10, 0, 1);
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (bound_attack_pair(s, (const uint16_t[]){0x20cc, 0x20f0, 0x210c}, 3))
    return 1;
  return word(p + 0x2f4) == 0x4b00 && (!s->substate67_stage || s->substate67_stage == 170) &&
         (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8) || bound_recovery_row(s,0x1fc0) || bound_recovery_row(s, 0x1fc8));
}

/*439DC0[226-202] ->23513C selects FEC/FF0, tracking50.
 *439FE0[226-202] ->2359EC publishes4F and player_grab(4), exactly
 *the existing EM0F backend. Only its genuine EM1D MD2 owner is new. */
static int r701_em26_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !(gh_r701_em26_resource(&s->runtime.motion->b) ||
        gh_r700_wave_walk_binding(&s->runtime.motion->b) || gh_r605_em11_binding(&s->runtime.motion->b)) || !registered_stage6_owner(s, p) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x2f7] || p[0x17c3] || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned state = word(p + 0x2f4);
  if (state == 0x4b00u && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0xfec,
                                                      0xff0, 0, 10, 0, 1);
  if(state==0x4b00u&&gh_r700_wave_walk_binding(&m->b)&&
     (!s->substate67_stage||s->substate67_stage==170)&&completed_registered_motion_call(s,0,5,0)&&
     (bound_recovery_row(s,0xd48)||bound_recovery_row(s,0xd50)))return 1;
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const int grab = bound_recovery_row(s, 0xfec);
  if (state == 0x4b00u)
    return bound_recovery_row(s, 0xcf8) || bound_recovery_row(s, 0xd00) || bound_recovery_row(s, 0xd08) ||
           bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20) || bound_recovery_row(s, 0xd38) ||
           /* The original MD2 walkback213974 D10 can publish4B
            * before23513C binds its own FEC. Keep that issued call. */
           (gh_r700_wave_walk_binding(&m->b)&&word(p+0x564)==0x20f&&bound_recovery_row(s,0xd10)) ||
           bound_recovery_row(s, 0xf94) || gh_r701_em26_attack_pair(m) || gh_r605_em11_attack_pair(m) ||
           (gh_r700_wave_walk_binding(&m->b) && word(p + 0x564) == 0x20f &&
            m->motion.offset == word(m->b.resource + 0xdb0) &&
            (m->sequence_offset == word(m->b.resource + 0xdb4) ||
             m->sequence_offset == word(m->b.resource + 0xdb8))) ||
           grab;
  if (state == 0x14b00u)
    return grab;
  return s->pending_ai_pc == 0x234d30 && grab &&
         ((state == 0x4f00u && s->substate67_stage == 179) ||
          (!state && s->substate67_stage == GRAB_FOLLOWUP_STAGE && p[0x436]));
}

/*439DC0[24F-202] ->234EF0 and439FE0 ->23593C, same C5C/arg0
 * leaf as EM0A, with the own registered EM4F MD1 resource. */
#include "game_actor_motion_r301_em0c_grab.h"
static int r805_em4f_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  /*439DC0 maps both20C and24F to234EF0; the binding below certifies
   * either registered EM4F occurrence and its own resource. */
  if (!s->enemy || s->pending_ai_pc != 0x234d30 ||
      (!gh_r805_em4f_attack_binding(&s->runtime.motion->b) &&
       !gh_r301_em0c_grab_resource(&s->runtime.motion->b) &&
       !gh_r506_md2_grab_resource(&s->runtime.motion->b)) ||
      (!registered_stage6_owner(s, p) && !gh_r301_em0c_grab_resource(&s->runtime.motion->b) &&
       !gh_r506_md2_grab_resource(&s->runtime.motion->b)) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      s->runtime.timers->held || s->runtime.timers->loose || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  if (s->substate67_stage == 170 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(
        s->runtime.entry, &s->substate67_motion, s->runtime.motion, 0xc5c,
        heat_category(s) == 5 ? 0xc64 : 0xc60, 0, 10, 2u * p[0x17c3], 1);
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      bound_attack_pair(s, (const uint16_t[]){0xc5c}, 1))
    return 1;
  if (word(p + 0x2f4) != 0x4b00 || (s->substate67_stage && s->substate67_stage != 170))
    return 0;
  if (gh_r506_md2_grab_resource(&s->runtime.motion->b))
    return s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
           s->runtime.timers == &s->enemy->timers && s->runtime.entry->object.view.bytes == p &&
           !invalid_registered_motion_witness(s) && gh_r506_combat_pair(s->runtime.motion, NULL);
  if (gh_r301_em0c_grab_resource(&s->runtime.motion->b)) {
    const gh_actor_motion *m = s->runtime.motion;
    if (s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
        s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
        invalid_registered_motion_witness(s) || m->step_stage || m->sequence_stage || m->sequence_pending)
      return 0;
    if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
      return (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864)) &&
             completed_interval_sample(m, p, 0);
    if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
      return 0;
    const unsigned prior[] = {0x1eac, 0x1eb4, 0x1ec4, 0x1ed0, 0x1ed8};
    for (unsigned i = 0; i < sizeof(prior) / sizeof(*prior); i++)
      if (bound_recovery_row(s, prior[i]) && completed_interval_sample(m, p, 0))
        return 1;
    return 0;
  }
  /* 214298 can hand off directly from a completed MD2 turn. */
  if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864)))
    return 1;
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         /* The state06 approach can publish4B00 before replacing its
          * original1EC4 C1. Preserve that completed owned call at entry. */
         (bound_recovery_row(s, 0x1ed0) || bound_recovery_row(s, 0x1eb4) || bound_recovery_row(s, 0x1ec4));
}
static int r700_native_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || s->pending_ai_pc != 0x234d30 ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x2f7] || p[0x17c3] || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_late_boss *profile = gh_late_take_profile(m->b.model);
  if (!profile || profile->dependency != 0x276)
    return 0;
  const unsigned mode = word(p + 0x2f4);
  if (mode != 0x4b00 && mode != 0x14b00 && mode != 0x5300)
    return 0;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    return (gh_actor_motion_matches_pending_enemy_call(
                s->runtime.entry, c, m, 0x2400, heat_category(s) == 5 ? 0x2408 : 0x2404, 0, 10, 0, 1) ||
            gh_actor_motion_matches_pending_enemy_call(
                s->runtime.entry, c, m, 0x2414, heat_category(s) == 5 ? 0x241c : 0x2418, 0, 10, 0, 1));
  }
  if (completed_registered_motion_call(s, 0, 10, 0) &&
      gh_r700_native_grab_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 10, 0))
    return 1;
  return mode==0x4b00&&!p[0x2f6]&&(!s->substate67_stage||s->substate67_stage==170)&&
    r700_native_handoff_call(s,p);
}
static int r602_em64_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x234d30 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r602_em64_attack_resource(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] || p[0x2f7] || word(p + 0x6ec) || word(p + 0x6f0) || s->enemy->timers.held ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage == 170 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x33c0,
                                                      heat_category(s) == 5 ? 0x33c8 : 0x33c4, 0, 10, 0, 1);
  if (gh_r602_em64_grab_row(m))
    return 1;
  return word(p + 0x2f4) == 0x4b00 && !p[0x2f6] && (!s->substate67_stage || s->substate67_stage == 170) &&
         (gh_r602_em64_wait_row(m) || gh_r602_em64_turn_row(m) || gh_r602_em64_reverse_row(m) ||
          gh_r602_em64_attack_row(m) ||
          ((bound_recovery_row(s, 0x326c) || bound_recovery_row(s, 0x3274)) &&
           (completed_registered_motion_call(s, 0, 0, 0) ||
            completed_registered_motion_call(s, 0, 10, 0))));
}
static int r301_em71_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x234d30 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r301_em71_turn_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) ||
      (word(p + 0x2f4) != (p[0x2f6] ? 0x14b00u : 0x4b00u) &&
       !(s->substate67_stage == 179 && word(p + 0x2f4) == 0x4f00u)) ||
      p[0x2f6] > 1 || p[0x2f7] || !heat_category(s) || heat_category(s) > 5 || s->runtime.timers->held ||
      s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  /*129718 may suspend after the original4F00 write. Only its exact
   *179 continuation retains this already published five-interval catch. */
  if (s->substate67_stage == 179)
    return word(p + 0x2f4) == 0x4f00u && gh_r301_em71_grab_row(m) && (half(p + 0x3ac) & 3u) &&
           completed_interval_sample(m, p, 5);
  if (s->substate67_stage == 170 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0xfec,
                                                      0xff0, 0, 10, 2u * p[0x17c3], 1);
  if (gh_r301_em71_grab_row(m))
    return 1;
  return !p[0x2f6] && (!s->substate67_stage || s->substate67_stage == 170) && gh_r301_em71_turn_row(m) &&
         p[0x436] && completed_interval_sample(m, p, 0);
}
static gh_actor_motion_status advance_substate4b_00234d30(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN_MOTION=170, ADVANCE_OFFSET, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, FINISH, GRAB_SOLID, GRAB_PLAYER, TAIL=GRAB_FOLLOWUP_STAGE };
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_boot_work *work=runtime->entry->b.work;
    gh_title_player_view *actor=&runtime->entry->object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const int own=registered_devil_resource(s);
    const int em71_grab=r301_em71_grab_owner(s,p);
    /* A missing owner on a registered child must not select the R100
     * opening path. The latter is the separate 00400000 request. */
    const int declared=runtime->entry->transform_owner||runtime->entry->request.flags==0x02000000u||
        (!enemy&&runtime->entry->request.flags!=0x00400000u&&
         gh_enemy_entry_model_is_registered(&runtime->entry->initialize.model.model));
    if(declared&&!own)return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 439DC0, 446010 and 43A058 route both registered EM20 variants
     * to 235160, the same 1 x 2 reach test and 235A18 respectively. */
    const int street=own&&dependency==0x221&&gh_enemy_entry_devil_hold_source(runtime->entry);
    const int devil=!enemy&&((dependency==0x220&&(work->room==0x100||own))||street)&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&!p[0x1650]&&!word(p+0x16c4)&&!p[0x2f7];
    if(!enemy&&!devil)return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    if(own){
        if(!positive_hp(p)||!runtime->timers||word(p+0x6ec)||runtime->timers->held||runtime->timers->room_weapon_handle||
           runtime->timers->room_weapon_stage||
           ((!s->substate67_stage||s->substate67_stage<CHOOSE)&&
            (half(p+0x2f4)!=0x4b00||p[0x2f6]>1||
             (p[0x2f6]&&!registered_devil_grab_motion(s)))))
            return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    }
    if(invalid_registered_motion_witness(s))return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r105=r105_opening_enemy(work,p);
    const int r101_key_carrier=(r101_scenery_enemy(work,p)||r101_arena_em27(work,p))&&!p[0x2f7];
    const unsigned stamp=half(p+0x640);
    /* 234DBC takes the original unarmed underflow row for dep0201. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7)&&!p[0x2f7]&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room);
    /*439DC0[224-202] ->234DE0: R701 EM24 uses the same50C grab. */
    const int em00 = gh_r201_wave_grab_resource(&motion->b)==1u || r600_em01_grab_source(s, p) || gh_r702_em24_binding(&motion->b) ||
                     gh_r701_melee_resource(&motion->b, 0x224) || r402_md0_default_grab_owner(s, p) ||
                     dependency == 0x200 || r105_exchanged_enemy(work, p) || r101_key_carrier ||
                     r200_wave || registered_exchanged_grab_owner(s, p);
    const int east_unarmed=stamp==3&&p[0x1650]==1&&
        !gh_enemy_timers_room_weapon(runtime->timers)&&!word(p+0x6ec);
    const int r102_em00=work->room==0x102&&dependency==0x200&&!p[0x2f7]&&
        ((stamp==11&&p[0x1650]==5)||east_unarmed);
    /* The AT0B EM00 dispatches to the unarmed 234DE0 resource rows. */
    const int area11_em00=r102_area11_obstacle(work,p)&&word(p+0x16c4)==2&&!p[0x2f7];
    /* The AT0F gate guard also takes the original 234DE0 unarmed rows. */
    const int gate_guard=work->room==0x102&&dependency==0x200&&half(p+0x640)==0x10&&
        !p[0x1650]&&!word(p+0x16c4)&&!p[0x2f7];
    const int md2_grab=registered_unarmed_em0a_grab(s,p);
    const int shield_grab=r203_shield_grab_owner(s,p);
    if(dependency==0x21c&&!shield_grab)return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 439DC0 selects 234EAC for 242/243. The approach starts on
     * the issued walk, then keeps the exact 36C4 pair across samples. */
    int em42_grab = 0;
    if (s->pending_ai_pc == 0x234d30 && (dependency == 0x242 || dependency == 0x243) &&
        em42_walk_row(s, p) && !p[0x2f7] && p[0x17c3] <= 1) {
      const unsigned flip = 2u * p[0x17c3];
      const int pair = completed_registered_motion_call(s, 0, 10, flip) &&
                       bound_attack_pair(s, (const uint16_t[]){0x36c4}, 1);
      if (word(p + 0x2f4) == 0x4b00 && (!s->substate67_stage || s->substate67_stage == OPEN_MOTION)) {
        if (s->substate67_motion.active)
          em42_grab = gh_actor_motion_matches_pending_enemy_call(
              runtime->entry, &s->substate67_motion, motion, 0x36c4,
              heat_category(s) == 5 ? 0x36cc : 0x36c8, 0, 10, flip, 1);
        else
          em42_grab = completed_registered_motion_call(s, 0, 10, 0) &&
                      (bound_recovery_row(s, 0x35d4) || bound_recovery_row(s, 0x35e4));
      } else if (word(p + 0x2f4) == 0x14b00 || s->substate67_stage == TAIL ||
                 (s->substate67_stage == GRAB_PLAYER && word(p + 0x2f4) == 0x5b00))
        em42_grab = pair;
    }
    const int em79_grab=r804_em79_grab_owner(s,p);
    const int r805_grab=r805_em4f_grab_owner(s,p);
    const int em65_grab=r704_em65_grab_owner(s,p);
    const int em13_grab=r506_em13_grab_owner(s,p);
    const int native276_grab = r700_native_grab_owner(s, p);
    const int registered_grab = native276_grab || em65_grab || r805_grab || em79_grab || em42_grab ||
                                shield_grab || md2_grab || registered_default_grab_owner(s, p);
    const int wave_em02=dependency==0x202&&(r100_at2_enemy(work,p)||r100_at3_enemy(work,p))&&!p[0x2f7];
    const int gate_em0a=r102_gate_em0a(work,p)&&!p[0x2f7];
    const int arena_em0a=r103_arena_em0a(runtime->entry)&&!p[0x2f7];
    const int em0a=r805_grab||md2_grab||arena_em0a||(dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||gate_em0a;
    const int arena=r103_arena_jumper(runtime->entry)&&!p[0x2f7];
    /* Both original table rows take 235338; only EM15's success goes to 235A9C. */
    const int boss_grab=r103_arena_boss(runtime->entry)&&!p[0x2f7];
    const int boss_em15=boss_grab&&dependency==0x215;
    /* 439F00 ->23547C. EM52's own MD0 near/far grab, not EM50. */
    const int em2c_grab=r803_em2c_grab_owner(s,p);
    const int em25_grab=r702_em25_grab_owner(s,p);
    const int r200_em1a_grab = r200_em1a_combat_owner(s, p);
    const unsigned paired_flags = em2c_grab ? 2u : r200_em1a_grab ? 2u * p[0x17c3] : 0u;
    const int paired_grab =
        enemy &&
        ((dependency == 0x252 && registered_r302_em52_owner(runtime)) || r400_grab_owner(s, p) ||
         em2c_grab || em25_grab || r200_em1a_grab) &&
        registered_own_motion_resource(s) && positive_hp(p) && p[0x2f7] <= 1 &&
        runtime->entry == &enemy->entry && runtime->timers == &enemy->timers && !word(p + 0x6ec) &&
        !word(p + 0x6f0) &&
        ((!p[0x2f6] && half(p + 0x2f4) == 0x4b00) ||
         (completed_registered_motion_call(s, 0, 10, paired_flags) &&
          (bound_paired_grab_row(s, 0x1460) || bound_paired_grab_row(s, 0x1494)) &&
          ((half(p + 0x2f4) == 0x4b00 && p[0x2f6] == 1) ||
           (s->substate67_stage == GRAB_PLAYER &&
            (half(p + 0x2f4) == (em2c_grab ? 0x6100u : 0x5800u) || half(p + 0x2f4) == 0x5900)))));
    /* 234E68 uses the same EM56 grab row in R406 and R806. */
    const int em64_grab=r602_em64_grab_owner(s,p);
    const int em56_grab=enemy&&dependency==0x256&&p[0x2f7]<=1&&
        gh_r406_ranged_binding(&motion->b)&&registered_own_motion_resource(s)&&
        !invalid_registered_motion_witness(s)&&positive_hp(p)&&
        runtime->entry==&enemy->entry&&runtime->timers==&enemy->timers;

    const int em0f=(r101_arena_em0f(enemy)||r701_em26_grab_owner(s,p))&&!p[0x2f7];
    const int side_em00=r101_arena_airborne(enemy)&&
        ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
         (dependency==0x202&&stamp==0x27)||(dependency==0x203&&(stamp==0x20||stamp==0x28)));
    const int r101=(r101_em00_stamp12(work->room,p)||r101_key_carrier||side_em00)&&!p[0x2f7];
    /* 439EF8/FC select 235044, and 43A118/1C select 235968 with argument 1. */
    const int em50=!p[0x2f7]&&(gh_enemy203_is_r104_entry(&runtime->entry->request,work->room)||
        (r202_ai_owner(s,p)&&runtime->entry->resource.file_extent>=0x1a64&&
         ((!p[0x2f6]&&half(p+0x2f4)==0x4b00)||
          ((word(p+0x2f4)==0x14b00||(s->substate67_stage==GRAB_PLAYER&&word(p+0x2f4)==0x4c00))&&
           gh_actor_motion_bound_r202_grab(motion)))));
    if (!em71_grab && !em64_grab && !paired_grab && !em56_grab && !registered_grab && !devil && !r101 && !em0f && !em50 && !r102_em00 &&
        !area11_em00 && !gate_guard && !gate_em0a && !r102_area11_em02(work, p) &&
        !r102_gate_reinforcement(work, p) && !r105 && !arena && !arena_em0a && !boss_grab && !wave_em02 &&
        !r200_wave &&
        (work->room != 0x100 || (!em00 && !em0a && (dependency != 0x203 || half(p + 0x640) != 19))))
      return stop(s, 0x234d30, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(p[0x2f6]>1)return stop(s,0x235850,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]?ADVANCE_OFFSET:OPEN_MOTION;
    }
    if(s->substate67_stage==OPEN_MOTION){
        const gh_object_view *resource=&runtime->entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned rank=heat_category(s);
            /* 439E08/0C dispatch the two bosses to the same rank-dependent motion. */
            if (paired_grab) {
              const float distance = number(word(p + 0x618));
              if (!isfinite(distance))
                return stop(s, 0x23547c, GH_ACTOR_MOTION_UNSUPPORTED);
              p[0x2f7] = em25_grab?1u:(uint8_t)(distance >= 9.0f && (dependency==0x252 || p[0x186b]>=4));
            }
            unsigned em79_row = 0, em79_ticks = 0;
            if (em79_grab) {
              const float distance = number(word(p + 0x618));
              uint32_t draw = 0;
              if (!isfinite(distance))
                return stop(s, 0x234f38, GH_ACTOR_MOTION_UNSUPPORTED);
              if (distance > 9.0f) {
                em79_row = 0x210c;
                em79_ticks = 20;
                put(p + 0x5f8, 1);
              } else {
                if (gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &draw))
                  return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
                em79_row = (draw & 1u) ? 0x20cc : 0x20f0;
                em79_ticks = 40;
                put(p + 0x5f8, (draw & 1u) ? 0 : 1);
              }
              s->reaction_resource_offset = (uint16_t)em79_row;
            }
            unsigned native276_row = 0;
            if (native276_grab) {
              const float distance = number(word(p + 0x618));
              if (!isfinite(distance))
                return stop(s, 0x2352a0, GH_ACTOR_MOTION_UNSUPPORTED);
              native276_row = distance < 4.0f ? 0x2400 : 0x2414;
              s->reaction_resource_offset = (uint16_t)native276_row;
            }
            const size_t row = native276_grab ? native276_row
                               : em65_grab    ? 0x39d0
                               : em79_grab    ? em79_row
                               : em42_grab    ? 0x36c4
                               : paired_grab  ? (p[0x2f7] ? 0x1494 : 0x1460)
                               : em64_grab    ? 0x33c0
                               : em56_grab    ? 0x2bd8
                               : shield_grab  ? 0x1544
                               : devil        ? 0x1d90
                               : em50         ? 0x1a58
                               : boss_grab    ? 0x1b4c
                               : em0a         ? 0xc5c
                               : (em0f||em71_grab) ? 0xfec
                               : em00         ? 0x50c
                                              : 0x7cc;
            const size_t sequence=row+(rank==5&&!em0f&&!em71_grab&&!devil?8:4);
            if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x234e24,GH_ACTOR_MOTION_BOUNDS);
            static const float factor[]={0,.75f,.8f,.9f,.9f,1};
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x235648,GH_ACTOR_MOTION_CALLEE);
            const uint32_t tracking = (uint32_t)mul(native276_grab ? 15.0f : em79_grab                     ? (float)em79_ticks
                                                    : devil                       ? 25.0f
                                                    : (em64_grab || em65_grab || em50 || em0a) ? 40.0f
                                                    : boss_grab                   ? 30.0f
                                                    : (em0f||em71_grab)             ? 50.0f
                                                                                  : 20.0f,
                                                    factor[rank]);
            if(fesetenv(&env))return stop(s,0x235648,GH_ACTOR_MOTION_CALLEE);
            p[0x1864]=0;
            /* 235040 preserves the chosen EM79 catch until 235AFC. */
            if(!em79_grab)put(p+0x5f8,0);
            put(p+0x5f0,tracking);
            put(p+0x5f4,em64_grab||em65_grab||em79_grab||em50||em0a?30:0);
            memset(p+0x580,0,12);
            if(devil){
                /* 235160 transforms PL00's local (0,0,-1), then retains the
                 * horizontal delta only inside the original 1.5 distance. */
                float origin[3],target[4],offset[3];const float local[3]={0,0,-1};
                if(!s->player||!s->player->bytes||s->player->size<0xc0||!position(actor,origin)||
                   gh_scene_at_apply_world_001508d8((const float *)(const void *)(s->player->bytes+0x80),local,target))
                    return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x235160,GH_ACTOR_MOTION_CALLEE);
                for(unsigned i=0;i<3;++i)offset[i]=sub(target[i],origin[i]);
                offset[1]=0;
                const float distance=sqrtf(add(mul(offset[0],offset[0]),mul(offset[2],offset[2])));
                if(fesetenv(&env)||!isfinite(distance))return stop(s,0x1f7e28,GH_ACTOR_MOTION_UNSUPPORTED);
                if(distance<1.5f)memcpy(p+0x580,offset,12);
                s->reaction_resource_offset=(uint16_t)row;
            }
            if(shield_grab){
                /*2353D0..2353F4 ->1D0560 changes only the real366 state. */
                const gh_enemy_weapon_init *shield=gh_enemy_timers_held_weapon(&enemy->timers);
                uint8_t *left=shield->weapon->object.view.bytes;
                left[0x2f4]=0;left[0x2f5]=6;left[0x2f6]=8;left[0x2f7]=(uint8_t)(rank==5);
            }
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                /* 235670 raw t1=0 executes 2A84A8: C release_previous=1. */
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(own&&!registered_devil_grab_motion(s))return stop(s,0x23566c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x60c,0);
        put(p+0x5fc,0);
        p[0x2f6]=1;
        s->substate67_stage=ADVANCE_OFFSET;
    }
    if(s->substate67_stage==ADVANCE_OFFSET){
        float origin[3],offset[3];
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x23568c,GH_ACTOR_MOTION_UNSUPPORTED);
        for(unsigned i=0;i<3;++i){
            const float old=number(word(p+0x580+4*i));
            const float delta=mul(mul(old,rate),0.1f);
            origin[i]=add(origin[i],delta);
            offset[i]=sub(old,delta);
        }
        if(fesetenv(&env)||!isfinite(origin[0])||!isfinite(origin[1])||!isfinite(origin[2])||
           !isfinite(offset[0])||!isfinite(offset[1])||!isfinite(offset[2]))
            return stop(s,0x235718,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,origin,12);
        memcpy(p+0x580,offset,12);
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            float origin[3],target[3],angle;
            const float rate=number(word(p+0x5a8));
            const float game_rate=number(word((const uint8_t *)work+0x55c));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||
                !isfinite(game_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3e860a92)),game_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,origin,target,yaw,cap,&angle,&pc);
            const float turned=status?yaw:add(yaw,angle);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(turned,&angle))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(angle));
            put(p+0x5f0,tracking-1);
        }
        const uint32_t timed=word(p+0x5f4);
        if(timed){
            put(p+0x5f4,timed-1);
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        if(s->state71_exit){
          /* The real missed EM71 catch returns through274FE8. Its
           *next recovery is not part of this startup admission. */
          if(em71_grab)return stop(s,0x274fe8,GH_ACTOR_MOTION_UNSUPPORTED);
          /*235794..2357E8 dispatches by the original dependency, not room:
             * EM0F..11, EM26 and EM70..74 use274FE8 after the ended4B. */
          const int knockdown_return = dependency == 0x226 || (dependency >= 0x20f && dependency < 0x212) ||
                                       (dependency >= 0x270 && dependency < 0x275);
          const gh_actor_motion_status status = devil              ? choose_devil_002705d8(s, p)
                                                : knockdown_return ? choose_after_knockdown_00274fe8(s, p)
                                                                   : choose_after_substate_002705d8(s, p);
          if (status)
            return status;
        }
        const float distance=number(word(p+0x618));
        if(!isfinite(distance))return stop(s,0x2357f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(distance<number(0x3fd851ea)){
            const float speed=number(word(p+0x338));
            fenv_t env;
            if(!isfinite(speed)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x235824,GH_ACTOR_MOTION_UNSUPPORTED);
            const float slowed=mul(speed,0.2f);
            if(fesetenv(&env))return stop(s,0x235824,GH_ACTOR_MOTION_CALLEE);
            put(p+0x338,bits(slowed));
        }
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
        const unsigned flags=half(p+0x3ac);
        if(flags&3u){
            put(p+0x5f4,0);
            int reached;
            gh_actor_motion_status status=grab_reach_00270db0(s,p,&reached);
            if(status)return status;
            /* 235900..23592C: exactly one byte-stream draw before arg19.
             * The private stage commits it across a suspended player abort. */
            /*43A19C->2359EC: native bytes02F4/6/7 become zero,
             *02F5 becomes4F, then129718 receives this enemy and arg4.
             *There is no solid-disable prelude, variant draw or forced player pose. */
            if (reached && em71_grab) {
              enemy_decision(p, 0, 0x4f, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && em65_grab) {
              enemy_decision(p, 0, 0x5e, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && gh_r201_wave_grab_resource(&motion->b) == 1u) {
              /*2358A8 publishes4D/arg2 directly; it does not run the
               * unrelated shield/devil solid-disable prelude. */
              enemy_decision(p, 0, 0x4d, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached &&
                       (em13_grab || gh_r200_grab_resource(&motion->b) ||
                        gh_r501_em17_binding(&motion->b) || gh_r301_cannon_grab_resource(&motion->b))) {
              /*2358D4 calls PL00 directly;2363E8 disables the solid.*/
              enemy_decision(p, 0, 0x4e, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && em56_grab) {
              uint8_t variant;
              if (!s->grab_frame_random)
                return stop(s, 0x31cef8, GH_ACTOR_MOTION_UNSUPPORTED);
              enemy_decision(p, 0, 0x5a, 0);
              if (gh_frame_random_byte_0031cef8(s->grab_frame_random, &variant))
                return stop(s, 0x31cef8, GH_ACTOR_MOTION_ARGUMENT);
              p[0x2f7] = variant & 1u;
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && em79_grab) {
              enemy_decision(p,0,word(p+0x5f8)?0x56:0x54,0);
              s->substate67_stage=GRAB_PLAYER;
            } else if (reached && em42_grab) {
              /* 43A0E0 -> 235B5C clears the variant before arg20. */
              enemy_decision(p, 0, 0x5b, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && paired_grab) {
              /* 43A120 ->235B88 clears variant while publishing58/59. */
              /* 22C near235BF4 uses61/arg26; far235BCC retains59/arg17. */
              enemy_decision(p, 0, p[0x2f7] ? 0x59 : em2c_grab?0x61:0x58, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && devil) {
              /* 43A058 -> 235A18 keeps the real EM20 owner and arg5. */
              if (own) {
                /* 271110/271114 precede the EM20 dispatch too. */
                put(p + 0x54c, 0x41f00000);
                s->substate67_stage = GRAB_SOLID;
              } else {
                enemy_decision(p, 0, 0x50, 0);
                s->substate67_stage = GRAB_PLAYER;
              }
            } else if (reached && boss_em15) {
              /* 43A02C selects 235A9C, which starts the original paired throw. */
              enemy_decision(p, 0, 0x52, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && boss_grab) {
              /* EM14's 43A028 dispatches to 2358D4 and the standard player hold. */
              enemy_decision(p, 0, 0x4e, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && native276_grab) {
              /*439FE0[276-202] ->235A70: retain this frame's motion tail.*/
              enemy_decision(p, 0, 0x53, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && em64_grab) {
              /*439FE0[264-202] ->235994: native5D, player argument21.*/
              enemy_decision(p, 0, 0x5d, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && em0f) {
              enemy_decision(p, 0, 0x4f, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached && (em0a || em50)) {
              enemy_decision(p, 0, 0x4c, 0);
              s->substate67_stage = GRAB_PLAYER;
            } else if (reached) {
              put(p + 0x54c, 0x41f00000);
              s->substate67_stage = GRAB_SOLID;
            }
        }
        if(s->substate67_stage==FINISH)s->substate67_stage=TAIL;
    }
    if(s->substate67_stage==GRAB_SOLID){
        gh_game_collision_solids *solids=own?runtime->bindings->solids:enemy->b.solids;
        if(!solids||gh_collision_solid_set_enabled_001351d8(solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        enemy_decision(p,0,shield_grab?0x57:own?0x50:em00?0x4d:0x4e,0);
        s->substate67_stage=GRAB_PLAYER;
    }
    if(s->substate67_stage==GRAB_PLAYER){
        if(devil?!s->devil_player_grab:!s->player_grab)return stop(s,0x129718,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status =
            devil ? s->devil_player_grab(s->devil_grab_context, runtime->entry, 5, &pc)
                  : s->player_grab(s->player_grab_context, enemy,
                                   em71_grab ? 4u : em64_grab ? 21u : native276_grab ? 8u
                                   : paired_grab     ? (p[0x2f5] == 0x59 ? 17u : em2c_grab?26u:16u)
                                   : em65_grab   ? 0x17u
                                   : em79_grab   ? (word(p+0x5f8)?14u:12u)
                                   : em42_grab   ? 20u
                                   : em56_grab   ? 19u
                                   : shield_grab ? 15u
                                   : boss_em15   ? 7u
                                   : em50        ? 1u
                                   : em0a        ? 0u
                                   : em0f        ? 4u
                                   : em00        ? 2u
                                                 : 3u,
                                   &pc);
        if(status)return stop(s,pc?pc:0x129718,status);
        /*235930/38 copies the selected EM56 variant after129718 returns. */
        if (em56_grab) {
          if (!s->player || !s->player->bytes || s->player->size <= 0x2f7)
            return stop(s, 0x235930, GH_ACTOR_MOTION_ARGUMENT);
          s->player->bytes[0x2f7] = p[0x2f7];
        }
        s->substate67_stage=(native276_grab||devil||boss_em15)?TAIL:5;
    }
    if(s->substate67_stage==TAIL){
        const unsigned flags=half(p+0x3ac);
        const int at3_em00=dependency==0x200&&r100_at3_enemy(work,p);
        const unsigned tail_stamp=half(p+0x640);
        const int opening=work->room==0x100&&!p[0x1650]&&
            ((dependency==0x203&&tail_stamp==19)||(dependency==0x200&&tail_stamp==20));
        const int west_em0a=work->room==0x100&&dependency==0x20a&&tail_stamp==0&&
            p[0x1650]==3&&!p[0x2f7];
        /* 235338 binds one of the two 1B4C sequences. Keep the
         * actual invocation through 235D04 even after a rank change. */
        const int twin_grab=boss_grab&&registered_arena_boss_owner(s,p)&&
            (word(p+0x2f4)==0x14b00||(boss_em15&&word(p+0x2f4)==0x5200&&(flags&1))||
             (!word(p+0x2f4)&&p[0x436]&&(flags&0x10)))&&
            arena_rank_grab_sample(s,p,0x1b4c,66);
        const int arena_grab=arena&&arena_unarmed_pair_owner(s,p,1)&&positive_hp(p)&&
            (word(p+0x2f4)==0x14b00||(word(p+0x2f4)==0x4e00&&(flags&1))||
             (!word(p+0x2f4)&&p[0x436]&&(flags&0x10)))&&
            arena_rank_grab_sample(s,p,0x7cc,61);
        const int side_grab=em0f&&p[0x17c3]<=1&&positive_hp(p)&&
            (word(p+0x2f4)==0x14b00||(!word(p+0x2f4)&&p[0x436]&&flags==8))&&
            gh_enemy_entry_model_has_registered_resource(motion->b.model)&&!invalid_registered_motion_witness(s)&&
            bound_recovery_row(s,0xfec)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
            motion->motion.frames==102&&completed_interval_sample(motion,p,5);
        /* The exchanged MD0 still uses 234DE0's 50C pair. Both
         * candidates keep four intervals, unlike the MD1 grab. */
        const int wave4_grab=gh_enemy_entry_model_is_r101_wave4(motion->b.model)&&
            registered_unarmed16_owner(s,p)&&positive_hp(p)&&p[0x17c3]<=1&&
            (word(p+0x2f4)==0x14b00||(!word(p+0x2f4)&&p[0x436]&&(flags&0x10)))&&
            bound_attack_pair(s,(const uint16_t[]){0x50c},1)&&motion->motion.frames==61&&
            completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&completed_interval_sample(motion,p,4);
        const int em52_tail =
            paired_grab && completed_registered_motion_call(s, 0, 10, paired_flags) &&
            ((bound_paired_grab_row(s, 0x1460) && completed_interval_sample(motion, p, 4)) ||
             (bound_paired_grab_row(s, 0x1494) && completed_interval_sample(motion, p, 5)));
        const int followup = (em64_grab&&gh_r602_em64_grab_row(motion)&&
                                  completed_interval_sample(motion,p,2)) || em52_tail || wave4_grab || side_grab || registered_grab || twin_grab ||
                             arena_grab || at3_em00 || opening || west_em0a;
        const unsigned heat=heat_category(s);
        const int choose=heat>=3&&!(number(word(p+0x17cc))>0)&&(flags&0x10u);
        if(!devil&&heat>=3&&!followup&&(!wave_em02||choose))
            return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        int chosen=0;
        if(devil){
            const gh_actor_motion_status status=em0f_lunge_offer_00271148(s,p);
            if(status)return status;
        }else if(followup&&choose){
            /* Original 235D04 compares the guard timer before the
             * authored SEQ bit gates 262AA8's follow-up selection. */
            const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
        }
        if(!chosen){
            if(flags&3u)put(p+0x5fc,1);
            if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
