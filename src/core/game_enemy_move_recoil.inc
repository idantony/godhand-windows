#include "game_actor_motion_r702_lethal19.h"
#include "game_enemy_em26_recoil03.h"
#include "game_actor_motion_r702_take19_wall.h"
#include "game_enemy_r700_wall_debit.h"
/* 20C2D4's paid Give19 survives the next body-Take clear. Before
 * release retain the sampled attacking C1; after release accept only the
 * issued 24FFAC/2505C8 call on the same registered EM03 resource. */
static int registered_r104_critical19_recoil(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *e = s ? s->enemy : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || s->runtime.entry != &e->entry || m != &e->motion.motion ||
      s->runtime.hitareas != &e->hitareas || s->runtime.timers != &e->timers ||
      e->entry.object.view.bytes != p || !s->runtime.bindings || !s->runtime.bindings->canonical_rate ||
      !gh_actor_motion_r104_wall_resource(&m->b) || invalid_registered_motion_witness(s) ||
      half(p + 0x2f4) != 0x301 || p[0x2f6] > 3 || p[0x2f7] || !positive_hp(p) ||
      (word(p + 0x17b4) != 20 && word(p + 0x17b4) != 10) ||
      word(p + 0x17ac) != half(p + 0x54a) + word(p + 0x17b4) || word(p + 0x17ac) > half(p + 0x548) || !e->entry.b.init ||
      e->entry.b.init->heat[0x10])
    return 0;
  if (!s->state1_phase && !p[0x2f6])
    return gh_r104_skill37_critical_post(e, s->player);
  if (s->wait_resource.owner && !same_wait_resource(s, &e->entry))
    return 0;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (s->pending_ai_pc == 0x24f638 && s->state1_phase == 13 && call->active && !call->complete) {
    const size_t row = s->reaction_resource_offset;
    return row >= (p[0x2f6] ? 0xa10u : 0x9f8u) && row <= (p[0x2f6] ? 0xa20u : 0xa08u) &&
           !((row - (p[0x2f6] ? 0xa10u : 0x9f8u)) % 8u) &&
           gh_actor_motion_matches_pending_enemy_call(&e->entry, call, m, row, row + 4, 0, p[0x2f6] ? 5 : 2,
                                                      2u * p[0x17c3], 1);
  }
  if (p[0x2f6] != 3 && (p[0x2f6] || s->state1_phase >= 14) && gh_r104_critical_recoil(m))
    return 1;
  if (p[0x2f6] == 3 && gh_actor_motion_r104_wall_call(m, 5)) {
    const size_t base = 0xa10u;
    if ((gh_actor_motion_r104_wall_row(m, base) || gh_actor_motion_r104_wall_row(m, base + 8) ||
         gh_actor_motion_r104_wall_row(m, base + 16)))
      return 1;
  }
  return s->wait_resource.owner && !p[0x2f6] && gh_r104_skill37_critical_sample(e);
}

/* MD0 and MD1 consume the same completed player hit. A later Move
 * authenticates the actor's own issued flight, after the Give expires. */
static int registered_unarmed_launch(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      invalid_registered_motion_witness(s))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int md1 = !half(p + 0x54a) && gh_opening_recoil_resource(&m->b);
  /* The shared wall binding verifies the issued flight until phase 3,
   * then the primary or recovery pair selected by the collision side. */
  if (md1 && half(p + 0x2f4) == 0x401)
    return gh_actor_motion_bound_md1_wall(m);
  if (md1 && p[0x2f6])
    return gh_actor_motion_bound_md1_recoil(m);
  if (p[0x2f6] && half(p + 0x2f4) == 0x301 && gh_enemy_unarmed_launch_paid(p) &&
      (gh_actor_motion_bound_md2_recoil(m) || (word(p + 0x17b4) == 25 && gh_actor_motion_bound_em00_recoil(m))))
    return 1;
  if (s->damage.phase != 12 || !s->damage.reacted)
    return 0;
  const int md2 = word(p + 0x564) == 0x20a &&
                           gh_enemy_unarmed_launch_paid(p) && gh_actor_motion_registered_em0a_resource(&m->b);
  if ((s->damage.effect == 0x0f || ((md1 || md2) && word(p + 0x17ac) && s->damage.effect == 0x19)) &&
      s->runtime.hitareas == &s->enemy->hitareas && s->runtime.timers == &s->enemy->timers)
    return gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x301);
  if (s->damage.effect != 0x19)
    return 0;
  if (!md1)
    return gh_enemy_md0_combo19_recoil(s->enemy, s->player);
  const gh_hitarea_object *box = &s->enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  gh_title_player_view *target = NULL;
  return s->player && s->runtime.hitareas == &s->enemy->hitareas && s->enemy->hitareas.created[0] &&
         box->bytes && box->size >= 0x64 && !box->fallback && box->group == 2 &&
         box->state == s->runtime.entry->b.init && !gh_hitarea_object_actor(box, &target) &&
         target == &s->enemy->entry.object.view && !gh_hitarea_object_last_hit_actor(box, &source) &&
         source == s->player && !word(box->bytes + 0x40) && word(box->bytes + 0x44) == 0x0019000au &&
         word(box->bytes + 0x4c) == 10 && word(box->bytes + 0x60) == 3 &&
         gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) && half(p + 0x3ac) == 4;
}

static int registered_r702_lethal19_recoil(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_stage7_take19_owner(&s->runtime.motion->b) ||
      half(p + 0x2f4) != 0x301 ||
      (p[0x2f6]>3&&!(gh_r600_reinforcement_resource(&s->runtime.motion->b)&&p[0x2f6]<=5)) || p[0x2f7] ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) || invalid_registered_motion_witness(s))
    return 0;
  /* The EM1C shield stays attached through 24C0F0. The separate
   * 26A938 hand slots must still be empty for this recoil. */
  if (gh_r803_em1c_take19_binding(&s->runtime.motion->b)) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&s->enemy->timers);
    if (!held || !gh_registered_equipment_owner(s->runtime.entry, held, 0x366) || s->enemy->timers.loose ||
        word(p + 0x6e4) || word(p + 0x6e8))
      return 0;
  } else if (gh_r702_armed_binding(&s->runtime.motion->b)) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&s->enemy->timers);
    gh_object_view resource;
    if (!held || !gh_registered_equipment_owner(s->runtime.entry, held, 0x361) ||
        !gh_registered_equipment_resource(held->weapon, &resource))
      return 0;
  } else if (s->enemy->timers.held)
    return 0;
  if (s->wait_resource.owner)
    return same_wait_resource(s, s->runtime.entry);
  if (p[0x2f6])
    return gh_r702_19_bound_recoil(s->runtime.motion);
  return !s->state1_phase && s->damage.phase == 12 && s->damage.reacted &&
         (s->damage.effect == 0x19 ||
          (s->damage.effect == 0x2a && gh_enemy_r702_wake2a_recoil_entry(s->enemy, s->player)));
}

static gh_actor_motion_status enemy_recoil_screen_00292e80(gh_enemy202_move *s)
{
    gh_game_init_state *init=s->runtime.entry->b.init;
    const gh_boot_work *work=s->runtime.entry->b.work;
    gh_effect_create_call *effect=&s->blowaway_effect;
    if((word((const uint8_t *)work+0x590)&0x800u)||init->enemies[0x538])
        return GH_ACTOR_MOTION_OK;
    const gh_effect_create_request request={.bank=0,.index=0xf,.mode=-1,.selector=-1};
    if(!effect->active&&gh_effect_create_begin(effect,&request))
        return stop(s,0x306528,GH_ACTOR_MOTION_ARGUMENT);
    gh_effect_status result=gh_game_effect_create_00306528(effect,&s->impact_bindings);
    if(result||!effect->complete)
        return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
    init->enemies[0x538]=2;
    *effect=(gh_effect_create_call){0};
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enemy_recoil_impact_002717d0(gh_enemy202_move *s)
{
    gh_effect_create_call *effect=&s->blowaway_effect;
    if(!effect->active){
        uint32_t pc=0,position_bits[3];
        float xyz[4];
        gh_actor_motion_status result=gh_enemy_entry_impact_position_00271518(
            s->runtime.entry,&s->runtime.hitareas->units[0],xyz,&pc);
        if(result)return stop(s,pc?pc:0x271518,result);
        memcpy(position_bits,xyz,sizeof(position_bits));
        if(gh_effect_create_enemy_blowaway_begin_00306838(effect,position_bits))
            return stop(s,0x306838,GH_ACTOR_MOTION_ARGUMENT);
    }
    gh_effect_status result=gh_game_effect_create_00306528(effect,&s->impact_bindings);
    return result||!effect->complete?
        stop(s,effect->frontier?effect->frontier:0x306838,GH_ACTOR_MOTION_UNSUPPORTED):
        GH_ACTOR_MOTION_OK;
}

static int r101_grenade_knockdown(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r101_arena_em0f(enemy)&&actor[0x2f5]==8&&actor[0x2f7]==2&&
        word(actor+0x17b4)==50&&!positive_hp(actor);
}

/* 254450 variant 1 takes the default 2547B0, 254D1C and 254FEC
 * rows for 227. The interruption belongs to the old Take only at entry.
 * Once airborne the player may have gone on to a different attack. */
static int registered_em27_airborne(const gh_enemy202_move *s,const uint8_t *p)
{
 const int blast=p[0x2f7]==2&&wave4_explosive_owner(s,p)&&
    word(p+0x17b4)==50&&word(p+0x17ac)==half(p+0x54a)+50u&&word(p+0x17ac)<=half(p+0x548);
 if(half(p+0x2f4)!=0x0801||(!blast&&p[0x2f7]!=1)||p[0x2f6]>5||!positive_hp(p)||
    !registered_em27_resource_owner(s,p)||s->runtime.motion!=&s->enemy->motion.motion||
    gh_enemy_timers_held_weapon(&s->enemy->timers)||word(p+0x6ec)||word(p+0x6f0)||
    word(p+0x700)||word(p+0x704)||invalid_registered_motion_witness(s))return 0;
 if(!p[0x2f6])return blast?gh_enemy_wave4_grenade_post(s->enemy):
    gh_enemy_em27_airborne_turn_post(s->enemy,s->player);
 const size_t row=p[0x2f6]==3?0x5c0:p[0x2f6]==5?0x5c8:0x5b8;
 return p[0x17c3]<=1&&bound_recovery_row(s,row)&&
    completed_registered_motion_call(s,0,3,p[0x17c3]?2:0);
}

/* 214 and 215 share the 2547B0, 254D1C and 254FEC draws with 227,
 * but follow 254574 for variant 2 and skip the 20A speed scale. */
static int registered_twin_radial_air(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x0801||p[0x2f7]!=2||p[0x2f6]>5||
    !positive_hp(p)||!registered_arena_boss_owner(s,p)||
    gh_enemy_timers_held_weapon(&s->enemy->timers)||word(p+0x6ec)||word(p+0x6f0)||
    word(p+0x700)||word(p+0x704)||invalid_registered_motion_witness(s))return 0;
 if(!p[0x2f6])return gh_enemy_twin_radial_post(s->enemy,s->player);
 return gh_actor_motion_bound_twin_radial(s->runtime.motion);
}

#include "game_enemy_r700_body_air.h"
/* 20B960 -> 20B9F0: a Give 2E caught during SEQ 20 issues
 * 0801, variant one. Runtime 20F and 226 use the same flight rows. */
static int r700_body_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && p == s->runtime.entry->object.view.bytes &&
      half(p + 0x2f4) == 0x801 && p[0x2f7] == 1 && p[0x2f6] <= 3 &&
      gh_r301_em70_square_air_resource(&s->runtime.motion->b) && !invalid_registered_motion_witness(s)) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return gh_actor_motion_matches_pending_enemy_call(
          s->runtime.entry, c, s->runtime.motion, p[0x2f6] == 2 ? 0xebc : 0xeb4,
          p[0x2f6] == 2 ? 0xec0 : 0xeb8, 0, 3, 2u * p[0x17c3], 1);
    if (!p[0x2f6])
      return gh_r301_em70_square_air_predecessor(s->runtime.motion) ||
             (s->state1_phase >= 10 && gh_r301_em70_square_air_row(s->runtime.motion) == 0xeb4);
    return gh_r301_em70_square_air_row(s->runtime.motion) == (p[0x2f6] == 3 ? 0xebc : 0xeb4);
  }
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && p == s->runtime.entry->object.view.bytes &&
      half(p + 0x2f4) == 0x801 && p[0x2f7] == 1 && p[0x2f6] <= 3 &&
      gh_r101_md3_square_air_resource(&s->runtime.motion->b) && !invalid_registered_motion_witness(s)) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return gh_actor_motion_matches_pending_enemy_call(
          s->runtime.entry, c, s->runtime.motion, p[0x2f6] == 2 ? 0xebc : 0xeb4,
          p[0x2f6] == 2 ? 0xec0 : 0xeb8, 0, 3, 2u * p[0x17c3], 1);
    if (!p[0x2f6])
      return gh_r101_md3_square_air_predecessor(s->runtime.motion) ||
             (s->state1_phase >= 10 && gh_r101_md3_square_air_row(s->runtime.motion) == 0xeb4);
    return gh_r101_md3_square_air_row(s->runtime.motion) == (p[0x2f6] == 3 ? 0xebc : 0xeb4);
  }
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->runtime.entry->object.view.bytes ||
      half(p + 0x2f4) != 0x801 || p[0x2f7] != 1 || p[0x2f6] > 3 || p[0x17c3] > 1 || !positive_hp(p) ||
      !gh_r700_wave_walk_binding(&s->runtime.motion->b) || !gh_enemy_r700_wave_body_retained(s->enemy) ||
      invalid_registered_motion_witness(s))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = p[0x2f6] == 2 ? 0xebc : 0xeb4;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 3, 2u * p[0x17c3], 1);
  }
  if (!p[0x2f6])
    return 1;
  return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
         bound_recovery_row(s, p[0x2f6] == 3 ? 0xebc : 0xeb4);
}
/* 4408C0,440CE0,440EC0 select the EM24 1710/1718/1720 rows.
 * 440700 skips the velocity multiplier, with no second motion draw.
 * Raw t1=0 at 254924,254E50 and2550BC calls 2A84A8 (release previous).
 * Keep the retained Give30 independent of a later retired grenade. */
static int r700_grenade_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->runtime.entry->object.view.bytes ||
      half(p + 0x2f4) != 0x801 || p[0x2f7] != 2 || p[0x2f6] > 5 || p[0x17c3] > 1 ||
      !gh_r700_em24_recovery_binding(&s->runtime.motion->b) ||
      !gh_enemy_r700_grenade_retained(s->enemy) || invalid_registered_motion_witness(s))
    return 0;
  const unsigned phase = p[0x2f6], row = 0x1710u + (phase / 2u) * 8;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return !(phase & 1u) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 3, 2u * p[0x17c3], 1);
  if (!phase)
    return 1;
  return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
         bound_recovery_row(s, (phase & 1u) ? row : 0x1710u);
}

/* OM364 Give30/50 is variant2. The original20F table does not use
 *EM24's1710 nor the ten-point airborne body's variant1 EB4. */
static int r700_em0f_grenade_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->runtime.entry->object.view.bytes ||
      half(p + 0x2f4) != 0x801 || p[0x2f7] != 2 || p[0x2f6] > 5 || p[0x17c3] > 1 ||
      !gh_r700_em0f_grenade_resource(&s->runtime.motion->b, 0) ||
      !gh_r700_wave_walk_binding(&s->runtime.motion->b) || !gh_enemy_r700_grenade_retained(s->enemy) ||
      invalid_registered_motion_witness(s))
    return 0;
  const unsigned phase = p[0x2f6], rows[3] = {0xeac, 0xebc, 0xa78};
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return !(phase & 1u) && gh_actor_motion_matches_pending_enemy_call(
                                s->runtime.entry, c, s->runtime.motion, rows[phase / 2],
                                rows[phase / 2] + 4, 0, 3, 2u * p[0x17c3], 1);
  if (!phase)
    return 1;
  const unsigned row = gh_r700_em0f_grenade_air_row(s->runtime.motion);
  return phase & 1u ? row == rows[phase / 2] : phase == 2 ? row == 0xeac : (row == 0xeac || row == 0xebc);
}
int gh_r700_wave_body_air_sound(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const uint8_t *p = model ? model->root.bytes : NULL;
  return s && q && p && q == &s->reaction_sound && s->pending_ai_pc == 0x254450 && s->state1_phase == 10 &&
         s->runtime.entry == e && s->runtime.motion == model->motion_owner && !p[0x2f6] &&
         ((r700_em0f_grenade_air_owner(s,p)&&bound_recovery_row(s,0xeac)&&
           completed_registered_motion_call(s,0,3,2u*p[0x17c3])) ||
          (r700_body_air_owner(s, p) && bound_recovery_row(s, 0xeb4) &&
           completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])) ||
          (r700_grenade_air_owner(s, p) && bound_recovery_row(s, 0x1710) &&
           completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))) &&
         q->model == model && q->actor == &e->object.view && q->bank == 1 && !q->program &&
         !half(p + 0x424) && !q->part && !q->other_actor && !q->argument7 && !q->argument8 &&
         !q->sequence_owner;
}
/* 4408C0/440CE0/440EC0: native208 owns1710/1718/1720;
 * native21C owns12D8/12E0/12E8. Both are variant1, raw t1=0. */
static int r203_partner_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->runtime.entry->object.view.bytes ||
      !gh_r203_partner_air_resource(&s->runtime.motion->b) || half(p + 0x2f4) != 0x801 || p[0x2f7] != 1 ||
      p[0x2f6] > 5 || invalid_registered_motion_witness(s))
    return 0;
  const int shield = gh_actor_motion_r203_em1c_binding(&s->runtime.motion->b);
  if (shield && (!gh_registered_equipment_owner(s->runtime.entry,
                                                gh_enemy_timers_held_weapon(&s->enemy->timers), 0x366) ||
                 s->enemy->timers.loose || s->enemy->timers.room_weapon_handle))
    return 0;
  const unsigned phase = p[0x2f6], base = shield ? 0x12d8 : 0x1710;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return !(phase & 1u) && gh_actor_motion_matches_pending_enemy_call(
                                s->runtime.entry, c, s->runtime.motion, base + 8 * (phase / 2),
                                base + 8 * (phase / 2) + 4, 0, 3, 2u * p[0x17c3], 1);
  if (!phase && (s->runtime.motion->flags == 0 || s->runtime.motion->flags == 2) &&
      completed_registered_motion_call(s, 0, 3, s->runtime.motion->flags)) {
    const unsigned jump = shield ? 0x110c : 0x15bc;
    if (bound_recovery_row(s, jump) || bound_recovery_row(s, jump + 8))
      return 1;
  }
  const unsigned row = gh_r203_partner_air_row(s->runtime.motion);
  return phase & 1u   ? row == base + 8 * (phase / 2)
         : phase == 2 ? row == base
                      : row == base || row == base + 8;
}
int gh_enemy_r203_partner_air_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->pending_ai_pc == 0x254450 && s->state1_phase == 10 &&
         r203_partner_air_owner(s, model->root.bytes) && !model->root.bytes[0x2f6] &&
         gh_r203_partner_air_row(s->runtime.motion) ==
             (gh_actor_motion_r203_em1c_binding(&s->runtime.motion->b) ? 0x12d8u : 0x1710u) &&
         q == &s->reaction_sound && q->model == model && q->actor == &e->object.view && q->bank == 1 &&
         q->program == (int16_t)half(model->root.bytes + 0x424) && !q->part && !q->other_actor &&
         !q->argument7 && !q->argument8 && !q->sequence_owner;
}

static int em56_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->runtime.entry->object.view.bytes ||
      half(p + 0x2f4) != 0x801 || p[0x2f7] != 1 || p[0x2f6] > 5 ||
      !gh_em56_air_paid(&s->runtime.motion->b) || invalid_registered_motion_witness(s))
    return 0;
  if (!p[0x2f6] && !s->state1_phase)
    return gh_late_square_post(s->runtime.motion);
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = p[0x2f6] == 4 ? 0x5c8 : p[0x2f6] == 2 ? 0x5c0 : 0x5b8;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 3, 2u * p[0x17c3], 1);
  }
  if (!p[0x2f6])
    return gh_late_square_post(s->runtime.motion) ||
           (bound_recovery_row(s, 0x5b8) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]));
  const unsigned row = p[0x2f6] == 5 ? 0x5c8 : p[0x2f6] == 3 ? 0x5c0 : 0x5b8;
  return bound_recovery_row(s, row) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
}
#include "game_actor_motion_r301_em71_square4.h"
static int r301_em71_square4_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r301_em71_square4_resource(&s->runtime.motion->b) || invalid_registered_motion_witness(s))
    return 0;
  /* Take runs on entry. Later updates still own the paid attack and the original
  * EB4/EBC sequence but no longer own that update's damage call. */
  /* The ordinary Give07 branch records zero in the move call.
  * The body hit and DB0 predecessor carry the original contact. */
  if (!p[0x2f6] && s->state1_phase < 10 &&
      (s->damage.phase != 12 || !s->damage.reacted || s->damage.effect))
    return 0;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const unsigned row = p[0x2f6] >= 2 ? 0xebc : 0xeb4;
    return gh_actor_motion_matches_pending_enemy_call(
        s->runtime.entry, &s->substate67_motion, s->runtime.motion, row, row + 4, 0, 3, 2u * p[0x17c3], 1);
  }
  return !p[0x2f6] ? (gh_r301_em71_square4_predecessor(s->runtime.motion) ||
                      (s->state1_phase >= 10 && gh_r301_em71_square4_row(s->runtime.motion) == 0xeb4))
                   : gh_r301_em71_square4_row(s->runtime.motion) == (p[0x2f6] == 3 ? 0xebc : 0xeb4);
}
static gh_actor_motion_status advance_em0a_blowaway_00254450(gh_enemy202_move *s,uint8_t *p)
{
    enum { START=6, SCREEN_EFFECT, IMPACT, OPEN_MOTION, VOICE, LAUNCH,
           AIRBORNE, SAMPLE_AIRBORNE, ROTATE_AIRBORNE, TRANSLATE_AIRBORNE, FINISH_AIRBORNE,
           FLOOR_SELECT, FLOOR_BIND, FLOOR_SAMPLE, FLOOR_ENDED, FLOOR_ROTATE, FLOOR_TRANSLATE, FLOOR_DEATH, FLOOR_DONE,
           FLOOR_DEFAULT_DRAW, AIR_DEFAULT_DRAW };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=s->runtime.motion;
    const gh_boot_work *work=enemy->entry.b.work;
    gh_game_init_state *init=enemy->entry.b.init;
    uint32_t pc=0;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const int em0f_blast=r700_em0f_grenade_air_owner(s,p);
    const int grenade=r101_grenade_knockdown(enemy,p)||em0f_blast;
    const int west_scope=work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==19;
    const int registered_landing=registered_em0a_landing(s,p);
    const int west_landing=(west_scope&&r100_om307_landing_owner(s,p))||
        (default_breakup_reaction(s,p)&&half(p+0x2f4)==0x801);
    const int em71_air=r301_em71_square4_owner(s,p);
    const int body_air=r700_body_air_owner(s,p);
    const int em24_air=r700_grenade_air_owner(s,p);
    const int partner_air=r203_partner_air_owner(s,p);
    const int partner208=partner_air&&word(p+0x564)==0x208;
    const int partner21c=partner_air&&word(p+0x564)==0x21c;
    const int em27_air=word(p+0x564)==0x227&&p[0x2f7]==1;
    const int twin_air=r103_arena_boss(&enemy->entry)&&p[0x2f7]==2;
    /* Variant 2 uses 254574's speed. 440774 skips the multiplier,
     * 440948 selects the same 2547B0 draw and rows as variant 1. */
    const int blast_air=word(p+0x564)==0x227&&p[0x2f7]==2&&wave4_explosive_owner(s,p);
    const int em56_air=em56_air_owner(s,p);
    const int md2_jump_air=gh_enemy_r103_md2_jump_square(enemy,s->player,1);
    /* 254668 and 25478C select the default air and floor rows for EM02. */
    const int catapult_air = gh_r200_square_resource(&motion->b) && half(p + 0x2f4) == 0x801 &&
                             p[0x2f7] == 2 && p[0x2f6] <= 5 && word(p + 0x17b4) == 20 &&
                             word(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u;
    const int opening_air=west_scope&&gh_opening_recoil_resource(&motion->b)&&half(p+0x2f4)==0x801;
    const int default_air = opening_air || em27_air || blast_air || twin_air || em56_air || catapult_air;
    if(west_scope&&!west_landing&&!opening_air)return stop(s,0x254ca8,GH_ACTOR_MOTION_UNSUPPORTED);
    /* FLOOR_BIND and FLOOR_DEATH use the same directory selection.
     * The latter sees a completed actor-owned C1, often a frame after
     * the launch packet was released. */
    const int room_air = work->room == 0x200 && word(p + 0x564) == 0x21a;
    const int family_12d8 = partner21c || room_air;
    const unsigned floor_row = (west_landing || default_air)       ? 0x5c0
                               : (em24_air || partner208)          ? 0x1718
                               : family_12d8                       ? 0x12e0
                               : (grenade || body_air || em71_air) ? 0xebc
                                                                   : 0xa70;
    const int release_floor = registered_landing || catapult_air || work->room != 0x200;
    if(s->state1_phase==START){
        if(west_landing||registered_landing){
            if(half(p+0x2f4)!=0x0801||p[0x2f7]||p[0x2f6]<2||p[0x2f6]>(registered_landing?5:3))
                return stop(s,0x254ca8,GH_ACTOR_MOTION_UNSUPPORTED);
        }else if(default_air){
            if(!(opening_air||catapult_air||em56_air||(twin_air?registered_twin_radial_air(s,p):registered_em27_airborne(s,p))))
                return stop(s,0x254450,GH_ACTOR_MOTION_UNSUPPORTED);
        }else if(!em71_air&&!body_air&&!md2_jump_air&&!partner_air&&(p[0x2f7]!=2||p[0x2f6]>5))return stop(s,0x254ca8,GH_ACTOR_MOTION_UNSUPPORTED);
        switch(p[0x2f6]){
        case 1: s->state1_phase=AIRBORNE; break;
        case 2: case 4: s->state1_phase=FLOOR_SELECT; break;
        case 3: case 5: s->state1_phase=FLOOR_SAMPLE; break;
        }
    }
    if(s->state1_phase==START){
        put(p+0x1710,0);
        /* 254540 uses the active Heat byte, not the level. Only variants
         * 3 and 4 dispatch 292E80 / 2717D0. */
        put(p+0x5c4,(em27_air||body_air||em56_air||md2_jump_air||partner_air)?(init->heat[0x10]?0x3cd4fdf4u:0x3d1fbe77u):0x3e6f9db2u);
        if(em71_air)put(p+0x5c4,0x3dba5e36u);
        /* 4406E0[0] -> 25452C. The unarmed launch uses speed 0.13. */
        if(opening_air)put(p+0x5c4,0x3e051eb8u);
        s->state1_phase=(grenade||body_air||em24_air||default_air||md2_jump_air||partner_air)?IMPACT:SCREEN_EFFECT;
    }
    if(s->state1_phase==SCREEN_EFFECT){
        const gh_actor_motion_status result=enemy_recoil_screen_00292e80(s);
        if(result)return result;
        s->state1_phase=IMPACT;
    }
    if(s->state1_phase==IMPACT){
        if(!grenade&&!body_air&&!em24_air&&!default_air&&!md2_jump_air&&!partner_air){
            const gh_actor_motion_status result=enemy_recoil_impact_002717d0(s);
            if(result)return result;
        }
        if(!em71_air&&p[0x1867]<4)p[0x1867]++;
        if(em71_air)put(p+0x5c4,bits(mul(number(word(p+0x5c4)),1.1f)));
        if (!em71_air && !em24_air && (!default_air||opening_air) && !partner_air && (grenade || body_air || !init->heat[0x10]))
          put(p + 0x5c4, bits(mul(number(word(p + 0x5c4)), (grenade || body_air) ? 1.1f : .7f)));
        if(!word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x700)&&!word(p+0x704)){
            uint32_t random;
            if(gh_game_mt_next_0030f348(&init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(random&1u);
        }
        put(p+0x5f4,grenade?1:0);
        s->state1_phase=default_air?AIR_DEFAULT_DRAW:OPEN_MOTION;
    }
    if(s->state1_phase==AIR_DEFAULT_DRAW){
        /* 2547B0 draws even though both outcomes bind 5B8/5BC. */
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=OPEN_MOTION;
    }
    if(s->state1_phase==OPEN_MOTION){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        const int r200=room_air;
        const unsigned offset=(em24_air||partner208)?0x1710:partner21c?0x12d8:default_air?0x5b8:(body_air||em71_air)?0xeb4:grenade?0xeac:r200?0x12d8:0xa68;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,r200?0x2548e4:0x25482c,GH_ACTOR_MOTION_BOUNDS);
        if(!call->active){
            const uint8_t *row=resource->bytes+offset;
            gh_actor_motion_status result=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+4),0,3,p[0x17c3]?2:0,!r200);
            if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        }
        gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(call);
        if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        s->state1_phase=VOICE;
    }
    if(s->state1_phase==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=&enemy->entry.object.view,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        gh_actor_motion_status result;
        if (body_air||em24_air||em0f_blast||md2_jump_air||partner_air) {
          if (enemy->entry.reaction_move)
            return stop(s, 0x254958, GH_ACTOR_MOTION_BUSY);
          s->reaction_sound = cue;
          enemy->entry.reaction_move = s;
          result = motion->b.sound(motion->b.sound_context, &s->reaction_sound, &handle, &pc);
          enemy->entry.reaction_move = NULL;
        } else
          result = motion->b.sound(motion->b.sound_context, &cue, &handle, &pc);
        if(result)return stop(s,pc?pc:0x2cba48,result);
        s->state1_phase=LAUNCH;
    }
    if(s->state1_phase==LAUNCH){
        const gh_title_player_view *source=NULL;
        const gh_hitarea_object *body=&enemy->hitareas.units[0];
        float target[3];
        if(gh_hitarea_object_last_hit_actor(body,&source)||
           (source&&!position(source,target)))return stop(s,0x254964,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,source?10u:0u);
        if(source)memcpy(p+0x5d0,target,sizeof(target));
        if((int32_t)word(p+0x5b4)>199)return stop(s,0x26f120,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x2f6]=1;
        s->state1_phase=AIRBORNE;
    }
    if(s->state1_phase==AIRBORNE){
        float from[3],target[3],turn,point[4]={0};
        const float old_speed=number(word(p+0x5c4)),actor_rate=number(word(p+0x5a8));
        const float turn_rate=number(word((const uint8_t *)work+0x55c));
        if(!position(actor,from)||!isfinite(old_speed)||!isfinite(actor_rate)||!isfinite(turn_rate))
            return stop(s,0x2549b8,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2549b8,GH_ACTOR_MOTION_CALLEE);
        const uint32_t turn_frames=word(p+0x5f0);
        float yaw=number(word(p+0x104));
        if(turn_frames){
            memcpy(target,p+0x5d0,12);
            gh_player_target_status result=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,target,yaw,mul(mul(actor_rate,0.3926991f),turn_rate),&turn,&pc);
            if(result){(void)fesetenv(&env);return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);}
            yaw=add(yaw,turn);
        }
        const float speed=sub(old_speed,mul(actor_rate,old_speed<=0?0.0078f:0.013f));
        float y=add(from[1],mul(old_speed,actor_rate));
        const int down=speed<=0;
        gh_scene_ray_request ray={
            .from={from[0],down?add(from[1],.5f):from[1],from[2],1},
            .to={from[0],add(y,down?-10.0f:10.0f),from[2],1},
            .mask=down?2u:7u,.segmented=1,.hit_position=point};
        if(fesetenv(&env))return stop(s,0x2549b8,GH_ACTOR_MOTION_CALLEE);
        int hit=0;
        if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(turn_frames&&gh_id_angle_reference_001f7d48(yaw,&yaw))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x254c70,GH_ACTOR_MOTION_CALLEE);
        const int landed=hit==1&&down&&y<=add(point[1],.01f);
        const int ceiling=hit==1&&!down&&sub(point[1],1.5f)<y;
        if(landed)y=point[1];
        if(ceiling)y=sub(point[1],1.5f);
        if(fesetenv(&env))return stop(s,0x254c70,GH_ACTOR_MOTION_CALLEE);
        unsigned next=landed?2u:1u;
        /* Dependencies 20F, 226 and 271 jump to 254C78 via 440AC0.
         * Their landings skip the rank query and recovery draw. */
        if(landed&&!body_air&&!em71_air&&!em0f_blast&&positive_hp(p)&&number(word(p+0x17cc))<=0){
            const unsigned rank=heat_category(s);
            if(rank>=2){
                uint32_t random;
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(random&(rank==2?7u:rank==5?1u:3u)))next=4;
            }
        }
        put(p+0x16d0,word(p+0x16d0)|0x10000u);
        if(turn_frames){put(p+0x104,bits(yaw));put(p+0x5f0,turn_frames-1);}
        memcpy(actor->alias_f0+4,&y,4);
        put(p+0x5c4,ceiling?0:bits(speed));
        p[0x2f6]=(uint8_t)next;
        if(!word(p+0x5f4))put_half(p+0x434,half(p+0x434)|8u);
        s->state1_phase=SAMPLE_AIRBORNE;
    }
    if(s->state1_phase==SAMPLE_AIRBORNE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        gh_actor_motion_status result=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(result)return stop(s,pc?pc:0x157c18,result);
        s->state1_phase=ROTATE_AIRBORNE;
    }
    if(s->state1_phase==ROTATE_AIRBORNE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE_AIRBORNE;
    }
    if(s->state1_phase==TRANSLATE_AIRBORNE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
        s->state1_phase=FINISH_AIRBORNE;
    }
    if(s->state1_phase==FLOOR_SELECT){
        if(west_landing&&gh_enemy_timers_weapon_kind(&enemy->timers))
            return stop(s,0x2740d8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x700)&&!word(p+0x704)){
            uint32_t random;
            if(gh_game_mt_next_0030f348(&init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(random&1u);
        }
        if(west_landing||(default_air&&p[0x2f6]==2)){
            /* 254CFC stores one before the default branch's second draw. */
            put(p+0x600,0x3f800000u);
            s->state1_phase=FLOOR_DEFAULT_DRAW;
        }else{
            s->reaction_resource_offset = p[0x2f6] == 2 ? floor_row
                : (em24_air || partner208) ? 0x1720
                : partner21c ? 0x12e8 : default_air ? 0x5c8 : family_12d8 ? 0x12e8 : 0xa78;
            if (p[0x2f6] == 2)
              put(p + 0x600, (em24_air || room_air || grenade || body_air || em71_air || partner_air) ? 0x3f800000u : 0x3fc00000u);
            s->state1_phase=FLOOR_BIND;
        }
    }
    if(s->state1_phase==FLOOR_DEFAULT_DRAW){
        uint32_t draw;
        /* 254D1C consumes irand even though both outcomes bind 5C0/5C4. */
        if(!west_landing&&!default_air)return stop(s,0x254d1c,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->reaction_resource_offset=floor_row;
        s->state1_phase=FLOOR_BIND;
    }
    if(s->state1_phase==FLOOR_BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        const size_t row=s->reaction_resource_offset;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x254e34,GH_ACTOR_MOTION_BOUNDS);
        if(!call->active){
            const int release_previous=release_floor;
            gh_actor_motion_status result=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),0,3,p[0x17c3]?2:0,release_previous);
#ifdef GH_NATIVE_STARTUP_QA
            if(result&&west_landing){
                fprintf(stderr,"QA_R100_LANDING_MOTION {\"clock\":%u,\"stamp\":%u,"
                    "\"state\":%u,\"phase\":%u,\"hp\":%u,\"row\":%zu,"
                    "\"motion_offset\":%u,\"sequence_offset\":%u,\"start_bits\":%u,"
                    "\"blend_frames\":%u,\"flags\":%u,\"mirror17c3\":%u,"
                    "\"release_previous_sequence\":%u,\"canonical_md1\":%u,"
                    "\"mt_index\":%u,\"pc\":\"%08X\",\"status\":%u}\n",
                    word((const uint8_t *)work+0x210),enemy->entry.request.entry_number,half(p+0x2f4),p[0x2f6],half(p+0x54a),row,
                    word(resource->bytes+row),word(resource->bytes+row+4),0u,3u,p[0x17c3]?2u:0u,
                    p[0x17c3],(unsigned)release_previous,(unsigned)west_landing,init->random.index,
                    call->frontier,(unsigned)result);
            }
#endif
            if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        }
        gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(call);
        if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
#ifdef GH_NATIVE_STARTUP_QA
        if(registered_landing)fprintf(stderr,"QA_REGISTERED_EM0A_RECOVERY_BIND {\"tick\":%u,\"call\":%u,\"motion\":%zu,\"sequence\":%zu,\"blend\":%u,\"flags\":%u,\"release\":%u,\"hp\":%u,\"mt_index\":%u}\n",
            word((const uint8_t*)work+0x210),0x254450u,call->motion_offset,call->candidate_offset,
            call->blend_frames,call->flags,call->release_previous,half(p+0x54a),init->random.index);
#endif
        if(p[0x2f6]==4)put(p+0x54c,0x41200000u);
        p[0x2f6]++;
        s->state1_phase=FLOOR_SAMPLE;
    }
    if(s->state1_phase==FLOOR_SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        gh_actor_motion_status result=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(result)return stop(s,pc?pc:0x157c18,result);
        s->state1_phase=ended?FLOOR_ENDED:FLOOR_ROTATE;
    }
    if(s->state1_phase==FLOOR_ENDED){
        if(p[0x2f6]==3&&!positive_hp(p))s->state1_phase=FLOOR_DEATH;
        else if(p[0x2f6]==3){
            const float armor=number(word(p+0x1734)),resistance=number(word(p+0x17cc)),dist=number(word(p+0x618));
            if(!isfinite(armor)||!isfinite(resistance)||!isfinite(dist))return stop(s,0x274fe8,GH_ACTOR_MOTION_UNSUPPORTED);
            int counter=armor>0;
            if(!counter&&p[0x17c1]&&resistance<=0&&dist<6.25f){
                uint32_t random;
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                counter=(random&3u)!=0;
            }
            enemy_decision(p,1,counter?0x14:0xd,0);
            if(counter)put(p+0x54c,0x40a00000u);
            s->substate67_stage=5;
            s->state1_phase=FLOOR_DONE;
        }else{
            const gh_actor_motion_status result=choose_after_substate_002705d8(s,p);
            if(result)return result;
            s->state1_phase=FLOOR_ROTATE;
        }
    }
    if(s->state1_phase==FLOOR_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=FLOOR_TRANSLATE;
    }
    if(s->state1_phase==FLOOR_TRANSLATE){
        const float scale=p[0x2f6]==3?number(word(p+0x600)):1.0f;
        if(gh_player_root_translation_scaled_0014f928(actor,work,scale,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=p[0x2f6]==3&&!positive_hp(p)&&(half(p+0x3ac)&0x10)?FLOOR_DEATH:FLOOR_DONE;
        s->substate67_stage=5;
    }
    if(s->state1_phase==FLOOR_DEATH){
      /* 254EB0 follows animation end, 254F48 follows the SEQ landing
         * marker. A floor C1 on its own is not a completed landing. */
      const int issued = (p[0x436] || (half(p + 0x3ac) & 0x10u)) && half(p + 0x2f4) == 0x801 &&
                         p[0x2f6] == 3 && !half(p + 0x54a) && p[0x17c3] <= 1 &&
                         !invalid_registered_motion_witness(s) && bound_recovery_row(s, floor_row) &&
                         registered_motion_invocation(s, 0, 3, 2u * p[0x17c3], 1, release_floor) &&
                         completed_interval_track(motion, p, NULL, 0);
      const gh_actor_motion_status result = finish_lethal_landing(s, p, issued);
      if (result)
        return result;
      s->substate67_stage = 5;
      s->state1_phase = FLOOR_DONE;
    }
    return advance_state0_tail(s,p);
}

/* The ordinary 271EB0 rays share a single damage and facing decision
 * across all supported recoil sources. */
static int registered_md1_swing_recoil(const gh_enemy202_move *,const uint8_t *);
static int r200_shockwave_recoil_actor(const gh_enemy_entry *,const uint8_t *);

static int registered_em0a_heavy_recoil(const gh_enemy202_move *s,const uint8_t *p);
static int registered_r104_wall_motion(const gh_enemy202_move *,const uint8_t *);

#include "game_actor_motion_r102_take19_wall.h"
static gh_actor_motion_status enemy_recoil_clear_wall_00271eb0(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    float current[3],previous[3],yaw,sine,cosine;
    uint32_t pc=0;
    if(!s->runtime.bindings->actors||!position(&s->runtime.entry->object.view,current))
        return stop(s,0x271eb0,GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(previous,p+0x490,12);
    if(gh_game_angle_001f8180(sub(current[0],previous[0]),sub(current[2],previous[2]),
          &yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)||
       gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x271eb0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float reach=mul(.7f,number(word(p+0x118)));
    gh_scene_ray_report report={0};
    gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,.report_limit=1,.native_reports=&report};
    memcpy(ray.from,previous,12);
    ray.from[1]=add(previous[1],.8f);ray.from[3]=ray.to[3]=1;
    ray.to[1]=add(current[1],.8f);
    for(unsigned i=0;i<2;++i){
        const float side=i?-.3f:.3f;
        ray.to[0]=add(current[0],add(mul(side,cosine),mul(reach,sine)));
        ray.to[2]=add(current[2],sub(mul(reach,cosine),mul(side,sine)));
        int hit;
        if(gh_scene_ray_query_00131e10(s->runtime.bindings->actors,&ray,&hit,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(hit){
            /* 272134/272344 skip the room 409 exception. Both ordinary
             * contacts dispatch VT+AC(10,NULL,1,0) on the actual receiver. */
            const int transform=!enemy&&registered_devil_recoil_motion(s)&&
                gh_actor_motion_bound_transform_recoil(s->runtime.motion,0)&&
                half(p+0x2f4)==0x0301&&s->runtime.entry->b.work->room!=0x409;
            if(!enemy&&!transform)return stop(s,0x2722a0,GH_ACTOR_MOTION_UNSUPPORTED);
            const int r104=enemy&&s->runtime.entry==&enemy->entry&&
                s->runtime.motion==&enemy->motion.motion&&enemy->entry.object.view.bytes==p&&
                gh_actor_motion_r104_wave_wall_contact(s->runtime.motion);
            const int west=enemy&&r100_west_em00_patrol(enemy->entry.b.work,p)&&
                half(p+0x2f4)==0x0301&&!positive_hp(p)&&word(p+0x17b4)==80;
            const int em0a =
                enemy &&
                (enemy->entry.b.work->room == 0x100 ||
                 ((p[0x2f6] == 1 || p[0x2f6] == 2) && gh_actor_motion_bound_md2_recoil(s->runtime.motion) &&
                  (gh_enemy_unarmed_launch_paid(p) ||
                   (word(p + 0x17b4) == 5 && enemy->entry.b.work->room == 0x101)))) &&
                registered_em0a_heavy_recoil(s, p);
            const int live_default=enemy&&(positive_hp(p)||(word(p+0x17b4)==5&&
                gh_actor_motion_bound_em00_recoil(s->runtime.motion)))&&s->runtime.entry==&enemy->entry&&
                s->runtime.motion==&enemy->motion.motion&&enemy->entry.object.view.bytes==p&&
                (gh_actor_motion_bound_em00_recoil(s->runtime.motion)||
                 (enemy->entry.b.work->room==0x101&&(p[0x2f6]==1||p[0x2f6]==2)&&
                  (registered_md1_swing_recoil(s,p)||gh_actor_motion_bound_em27_recoil(s->runtime.motion))));
            const int arena=enemy&&s->runtime.entry==&enemy->entry&&enemy->entry.object.view.bytes==p&&
                s->runtime.motion==&enemy->motion.motion&&gh_actor_motion_bound_arena_recoil(s->runtime.motion);
            /* Original2721C4..21E0 calls4479C8+AC(10,NULL,1,0)
             * even for the spent R103 MD1 body. Its own issued flight
             * remains the owner; do not borrow a surviving actor's HP. */
            const int opening_md1 = enemy&&s->pending_ai_pc==0x24f638&&s->runtime.entry==&enemy->entry&&
                s->runtime.motion==&enemy->motion.motion&&enemy->entry.object.view.bytes==p&&
                gh_opening_recoil_resource(&s->runtime.motion->b)&&gh_actor_motion_bound_md1_recoil(s->runtime.motion);
            const int wake_md1 = enemy && s->pending_ai_pc == 0x24f638 &&
                                 s->runtime.entry == &enemy->entry && enemy->entry.object.view.bytes == p &&
                                 s->runtime.motion == &enemy->motion.motion &&
                                 gh_actor_motion_r103_wake_recoil_resource(&s->runtime.motion->b) &&
                                 gh_actor_motion_bound_md1_recoil(s->runtime.motion);
            /* 272134 also dispatches wall contact after a lethal Take19.
             * The consumed hit is retained by the owning enemy, never by the current Give. */
            const int r102_wall =
                enemy && s->pending_ai_pc == 0x24f638 && s->runtime.entry == &enemy->entry &&
                s->runtime.motion == &enemy->motion.motion && enemy->entry.object.view.bytes == p &&
                enemy->r102_wall19.source == s->player && gh_r102_take19_wall_birth(s->runtime.motion);
            const int wave =
                enemy && s->pending_ai_pc == 0x24f638 && s->runtime.entry == &enemy->entry &&
                s->runtime.motion == &enemy->motion.motion && enemy->entry.object.view.bytes == p &&
                gh_r700_live_recoil19(&s->runtime.motion->b) && half(p + 0x2f4) == 0x301 &&
                (p[0x2f6] == 1 || p[0x2f6] == 2) && gh_r702_19_bound_recoil(s->runtime.motion) &&
                gh_enemy_late_boss_19_retained(enemy, s->player) && !enemy->wall_hit.valid;
            const int late = enemy && s->pending_ai_pc == 0x24f638 && s->runtime.entry == &enemy->entry &&
                             s->runtime.motion == &enemy->motion.motion &&
                             enemy->entry.object.view.bytes == p && half(p + 0x2f4) == 0x301 &&
                             !positive_hp(p) && (gh_late19_bound_recoil(s->runtime.motion)||gh_r702_19_bound_recoil(s->runtime.motion)) &&
                             gh_enemy_late_boss_19_retained(enemy, s->player);
            if ((!transform && !r103_arena_boss(&enemy->entry) &&
                 !r200_shockwave_recoil_actor(&enemy->entry, p) && !west && !em0a && !live_default &&
                 !arena && !r104 && !late && !wave && !r102_wall && !wake_md1 && !opening_md1) ||
                !report.attributes || report.attribute_bytes < 8 || (word(report.attributes + 4) & 2u))
              return stop(s, 0x2722a0, GH_ACTOR_MOTION_UNSUPPORTED);
            float facing;
            if(gh_id_angle_reference_001f7d48(sub(yaw,number(word(p+0x104))),&facing))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned wall_before=half(p+0x54a);
            if(transform||em0a||live_default||r104||wave||r102_wall||wake_md1||opening_md1){
                const gh_actor_motion_status status=direct_damage_0028fb88(s,p,10,0);
                if(status)return status;
            }else{
                const unsigned hp=half(p+0x54a);
                put_half(p+0x54a,(uint16_t)(hp>10?hp-10:0));
            }
            if (r102_wall || wave || em0a || opening_md1 || live_default) {
              const unsigned st = ((const uint8_t *)enemy->entry.b.work)[0x5b1];
              const unsigned debit = gh_enemy_wall_debit(st);
              const unsigned after = half(p + 0x54a);
              if (!debit || after != (wall_before > debit ? wall_before - debit : 0))
                return stop(s, 0x28fb88, GH_ACTOR_MOTION_UNSUPPORTED);
              if (r102_wall) {
                /* Preserve the original Take19 issuer through the second hit. */
                enemy->r102_wall19.after = after;
                enemy->r102_wall19.debit = debit;
                enemy->r102_wall19.stage = (uint8_t)st;
                enemy->r102_wall19.valid = 1;
              }
              if (wave || em0a || opening_md1 || live_default) {
                enemy->wall_hit.before = wall_before;
                enemy->wall_hit.after = after;
                enemy->wall_hit.debit = debit;
                enemy->wall_hit.stage = (uint8_t)st;
                enemy->wall_hit.valid = 1;
              }
            }
            p[0x2f4]=1;
            p[0x2f5]=4;
            p[0x2f6]=2;
            p[0x2f7]=(uint8_t)(fabsf(facing)<1.5707964f);
            return GH_ACTOR_MOTION_OK;
        }
    }
    return GH_ACTOR_MOTION_OK;
}

static int r200_shockwave_recoil_actor(const gh_enemy_entry *entry,const uint8_t *p)
{
    return gh_enemy201_is_r200_entry(&entry->request,entry->b.work->room)&&
        entry->request.dependency_kind==0x21a&&!half(p+0x640)&&!p[0x1650]&&
        !positive_hp(p)&&word(p+0x17b4)==80;
}

/* Actual 24C2E8 selector03 and 24F92C/43E8B4 reach 24FF2C for the
 * surviving R200 entry too. Keep the separate dead-actor predicate above. */
static int r200_live_shockwave_recoil_actor(const gh_enemy_entry *entry,const uint8_t *p)
{
    return entry->object.view.size>=0x17b8&&
        gh_enemy201_is_r200_entry(&entry->request,entry->b.work->room)&&
        entry->request.dependency_kind==0x21a&&word(p+0x564)==0x21a&&
        !half(p+0x640)&&!p[0x1650]&&positive_hp(p)&&word(p+0x17b4)==80;
}

/* Original dependency20A selects the already implemented 9F8/A10 row
 * families. Authenticate Take on entry and bound rows after it expires. */
static int registered_em0a_heavy_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
    s->runtime.motion!=&s->enemy->motion.motion||
    !gh_actor_motion_registered_em0a_recoil(&s->runtime.motion->b))return 0;
 const uint8_t *initial=elf_span(s->elf,s->elf_bytes,0x43e874,4);
 const uint8_t *land=elf_span(s->elf,s->elf_bytes,0x43ea60,4);
 if(!initial||word(initial)!=0x24fa18||!land||word(land)!=0x2502a8)return 0;
 if(word(p+0x17b4)==5){
    if(p[0x2f6])return gh_actor_motion_bound_md2_exhaustion(s->runtime.motion);
    if(s->damage.phase!=12||!s->damage.reacted||s->damage.effect!=0x2a)return 0;
    /* The first call authenticates the contact before 24F638 changes
     * the mirror. Any release retry keeps the original resource owner. */
    if(!s->state1_phase)return gh_enemy_md2_exhaustion_launch(s->enemy,s->player)||
        gh_enemy_md2_activation_reaction(s->enemy,s->player);
    return s->wait_resource.owner&&same_wait_resource(s,&s->enemy->entry)&&
        (!s->pending_ai_pc||s->pending_ai_pc==0x24f638);
 }
 if (!p[0x2f6] && s->damage.effect == 0x2f && word(p + 0x17b4) == 20)
   return gh_enemy_registered_charge_body_take(s->enemy);
 if (gh_enemy_unarmed_launch_paid(p) && gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b))
   return p[0x2f6] ? gh_actor_motion_bound_md2_recoil(s->runtime.motion) : registered_unarmed_launch(s, p);
 if(!p[0x2f6])return word(p+0x17b4)!=20 && gh_enemy_registered_roulette_shockwave_take(s->enemy);
 const gh_actor_motion *m=s->runtime.motion;const gh_object_view *r=&s->runtime.entry->resource;
 if(!m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent)return 0;
 for(size_t row=0x9f8;row<=0xa20;row+=8)
  if(m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4))return 1;
 return 0;
}

/* Dependency 200 takes the default resource rows at 24F958. Entry uses the
 * published projectile contact. Later frames retain the selected local clip. */
static int registered_em00_shockwave_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
       s->runtime.motion!=&s->enemy->motion.motion)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!p||entry->object.view.size<0x2f8||entry->object.view.bytes!=p||
       half(p+0x2f4)!=0x0301||motion->b.model!=&entry->initialize.model.model)return 0;
    if(!p[0x2f6])return (gh_actor_motion_registered_em00_recoil(&motion->b)||
        gh_actor_motion_registered_arena_recoil(&motion->b))&&
        (gh_enemy_registered_roulette_shockwave_take(s->enemy)||
         (s->damage.effect==0x2a&&s->damage.reacted&&gh_enemy_md0_exhaustion_reaction(s->enemy,s->player)));
    return gh_actor_motion_bound_em00_recoil(motion)||gh_actor_motion_bound_arena_recoil(motion);
}

/* 24C2E8 selector 3 shares the EM00 direction/impact entry with Give27.
 * Verify the live Take before its publication is cleared on the next tick. */
static int registered_charge_recoil_entry(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.entry->object.view.bytes==p&&
        s->runtime.motion==&s->enemy->motion.motion&&word(p+0x2f4)==0x00000301u&&
        positive_hp(p)&&word(p+0x17b4)==20&&s->damage.effect==0x2f&&
        gh_enemy_registered_charge_body_take(s->enemy);
}

/* 43E8E8 and 43EAC8 select the MD0 24F958 and 250210 draws.
 * 20BAD4 can launch a living actor out of its interrupted fall. */
static int north_exhaustion_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x301||p[0x2f7]||p[0x2f6]>3||word(p+0x17b4)!=5||
    word(p+0x17ac)!=half(p+0x54a)+5u||word(p+0x17ac)>half(p+0x548)||
    !registered_north_exchange(s,p)||invalid_registered_motion_witness(s))return 0;
 if(!p[0x2f6])return s->damage.effect==0x2a&&s->damage.reacted&&
    gh_enemy_heat_exhaustion_post(s->enemy,p,s->player);
 return gh_actor_motion_bound_em27_recoil(s->runtime.motion);
}

/* The OM361 represented by the native attachment corresponds to +6EC.
 * After 24FFAC only the selected C1 survives, not the old Take. */
static int md1_recoil_equipment(const gh_enemy202_move *s)
{
 const gh_enemy_timers *t=s->runtime.timers;
 const gh_enemy_entry *e=s->runtime.entry;
 if(t!=&s->enemy->timers||t->room_weapon_factory||t->room_weapon_handle||t->room_weapon_stage||
    t->room_weapon_drop_stage)return 0;
 return t->held?(!t->loose&&!e->object.view.bytes[0x17c3]&&
    gh_registered_equipment_owner(e,gh_enemy_timers_held_weapon(t),0x361)):
    gh_registered_em03_loose361(e,gh_enemy_timers_loose_weapon_runtime(t));
}

/* 20BC2C has already installed0301 and271810 completed the real
 * wake Take. Retain its resource epoch before24C0F0 changes the C1. */
static int registered_r103_wake_recoil(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.entry->object.view.bytes != p ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.hitareas != &s->enemy->hitareas || !s->runtime.entry->b.init ||
      !gh_actor_motion_r103_wake_recoil_resource(&s->runtime.motion->b) || s->enemy->timers.held ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_stage ||
      s->enemy->timers.room_weapon_drop_stage)
    return 0;
  if (s->wait_resource.owner && !same_wait_resource(s, s->runtime.entry))
    return 0;
  /* A new Move frame has no suspended call. Its issued C1 still belongs
  * to this published actor, MD1 resource and exact recoil row. */
  if ((p[0x2f6] || s->wait_resource.owner) && gh_actor_motion_bound_md1_recoil(s->runtime.motion))
    return 1;
  if (s->wait_resource.owner) {
    /* Release may have suspended before the new original C1 commits. */
    if (s->substate67_motion.active && s->state1_phase == 13)
      return s->substate67_motion.current == s->runtime.motion &&
             (s->reaction_resource_offset == 0x548 || s->reaction_resource_offset == 0x550 ||
              s->reaction_resource_offset == 0x558 || s->reaction_resource_offset == 0x560 ||
              s->reaction_resource_offset == 0x568);
  }
  if (p[0x2f6] || s->damage.phase != 12 || !s->damage.reacted || s->damage.effect != 0x2a || !s->player ||
      !s->player->bytes || s->player->size <= 0x1684 || word(s->player->bytes + 0x2f4) != 0x01010401u ||
      word(s->player->bytes + 0x15f4) != 0x20u || s->player->bytes[0x1684] ||
      word(s->player->bytes + 0x5fc) || s->runtime.entry->b.init->heat[0x10] ||
      invalid_registered_motion_witness(s) || !completed_registered_motion_call(s, 0, 10, 0) ||
      !bound_recovery_row(s, 0x6b0) || !completed_interval_sample(s->runtime.motion, p, 6) ||
      half(p + 0x3ac) != 0x80)
    return 0;
  const gh_hitarea_object *body = &s->runtime.hitareas->units[0];
  const gh_title_player_view *source = NULL;
  gh_title_player_view *receiver = NULL;
  if (!s->enemy->hitareas.created[0] || body->fallback || !body->bytes || body->size < 0x64 ||
      body->group != 2 || body->state != s->runtime.entry->b.init ||
      gh_hitarea_object_actor(body, &receiver) || receiver != &s->runtime.entry->object.view ||
      gh_hitarea_object_last_hit_actor(body, &source) || source != s->player || word(body->bytes + 0x40) ||
      half(body->bytes + 0x46) != 0x2a || half(body->bytes + 0x44) != 10 ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x60) != 3)
    return 0;
  for (unsigned i = 0; i < 2; i++)
    if (word(source->bytes + 0x1660 + 4 * i) != 0x17 || word(source->bytes + 0x1668 + 4 * i) != 10 ||
        word(source->bytes + 0x1670 + 4 * i) != 0x2a || word(source->bytes + 0x1678 + 4 * i) ||
        half(source->bytes + 0x1680 + 2 * i) != 10)
      return 0;
  return 1;
}

static int registered_md1_swing_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_actor *enemy=s->enemy;
 if(!enemy||s->runtime.entry!=&enemy->entry||s->runtime.motion!=&enemy->motion.motion||
    enemy->entry.object.view.bytes!=p||word(p+0x564)!=0x203||half(p+0x2f4)!=0x0301||
    invalid_registered_motion_witness(s)||!md1_recoil_equipment(s))return 0;
 if(p[0x2f6])return gh_actor_motion_bound_md1_recoil(s->runtime.motion);
 return s->damage.phase==12&&s->damage.reacted&&s->damage.effect==0x19&&
    gh_enemy_em03_swing_recoil_entry(enemy,s->player);
}

static int registered_devil_recoil_motion(const gh_enemy202_move *s)
{
    if(s->pending_ai_pc==0x253de8)
        return registered_devil_resource(s)&&gh_actor_motion_bound_transform_fall(s->runtime.motion);
    if(s->pending_ai_pc==0x2508d8)
        return registered_devil_resource(s)&&
            (gh_actor_motion_bound_transform_wall(s->runtime.motion,0)||
             gh_actor_motion_bound_transform_wall(s->runtime.motion,1));
    return s->pending_ai_pc==0x24f638&&registered_devil_resource(s)&&
        (gh_actor_motion_bound_transform_recoil(s->runtime.motion,0)||
         gh_actor_motion_bound_transform_recoil(s->runtime.motion,1));
}

/* Initial entry authenticates the OM ledger, not a packed state alone.
 * Later samples use the issued C1 after the producer retires. */
static int transform_wave_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!registered_devil_resource(s)||entry->object.view.bytes!=p||
       !s->runtime.bindings->canonical_rate||!positive_hp(p)||word(p+0x17b4)!=80||
       (s->state1_phase&&(!s->wait_resource.owner||
          (s->state1_phase>=6&&s->pending_ai_pc!=0x24f638)))||
       (s->substate67_motion.active&&s->substate67_motion.current!=motion))return 0;
    if(s->state1_phase>=6&&s->pending_ai_pc==0x24f638&&s->substate67_stage>=5)
        return registered_devil_recoil_motion(s);
    if(half(p+0x2f4)!=0x0301||p[0x2f7]||p[0x2f6]>3)return 0;
    const uint8_t *flight=elf_span(s->elf,s->elf_bytes,0x43e8cc,4);
    const uint8_t *landing=elf_span(s->elf,s->elf_bytes,0x43eaac,4);
    const uint8_t *mirror=elf_span(s->elf,s->elf_bytes,0x446fac,4);
    if(!flight||word(flight)!=0x24fe6c||!landing||word(landing)!=0x250498||
       !mirror||word(mirror)!=0x274138)return 0;
    if(!p[0x2f6]){
        if(!s->runtime.hitareas->created[0]||s->damage.effect!=0x27||!s->damage.reacted||
           !gh_enemy_transform_shockwave_take(entry,&s->runtime.hitareas->units[0],s->player))return 0;
        return !s->pending_ai_pc||s->state1_phase<14||gh_actor_motion_bound_transform_recoil(motion,0);
    }
    if(p[0x2f6]==2&&s->substate67_motion.active)
        return (s->reaction_resource_offset==0x560||s->reaction_resource_offset==0x568)&&
            recovery_call_has_row(s,s->reaction_resource_offset);
    return gh_actor_motion_bound_transform_recoil(motion,p[0x2f6]==3);
}

static gh_actor_motion_status state1_recoil_tail(gh_enemy202_move *s,uint8_t *p)
{
    /* 24C0F0 returns via the state-one fade and opacity path, without
     * the state-zero stun decay or any repeat of the motion sample. */
    if(!s->substate67_stage)s->substate67_stage=5;
    const gh_actor_motion_status status=advance_fade_opacity(s,p,0);
    return status?status:advance_after_mode_handler(s,p);
}

#include "game_actor_motion_r703_recoil.h"
#include "game_enemy_move_r804_lethal19.inc"

/* The three original direct calls use a stack request. reaction_move
 * exists only for the duration of the genuine synchronous callback. */
int gh_enemy_em26_recoil03_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->pending_ai_pc != 0x24f638 || s->runtime.entry != e ||
      s->runtime.motion != m->motion_owner ||
      (!gh_r700_em26_take19_resource(&s->runtime.motion->b)&&
       !gh_r700_em24_recovery_binding(&s->runtime.motion->b)) ||
      !registered_r702_lethal19_recoil(s, m->root.bytes) || q->model != m || q->actor != &e->object.view ||
      q->other_actor || q->part || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); i++)
    if (q->sequence_record[i])
      return 0;
  if (s->state1_phase == 9 || s->state1_phase == 10)
    return !q->bank && q->program == (s->state1_phase == 9 ? 0x2b : 0x2e);
  return s->state1_phase == 14 && q->bank == 1 &&
         q->program == (int16_t)(word(m->root.bytes + 0x424) + 0x0c) &&
         gh_r702_19_bound_recoil(s->runtime.motion);
}
static gh_actor_motion_status advance_boss_heavy_recoil_0024f638(gh_enemy202_move *s,uint8_t *p)
{
    enum { START=6, SCREEN_EFFECT, IMPACT, CORE_SWING, CORE_RECOIL,
           CHOOSE_MOTION, PRE_BIND_VOICE, BIND_MOTION, VOICE, ATTACH_DUST, ATTACH_TRAIL, ADVANCE,
           ROOT_ROTATE, ROOT_TRANSLATE, BODY_GIVE, WALL_CHECK, TAIL, DROP_361,
           AIR_BEGIN, AIR_ADVANCE, AIR_ROTATE, AIR_TRANSLATE, AIR_GIVE, AIR_WALL, AIR_TIMER };
    const gh_enemy_entry *entry=s->runtime.entry;
    gh_actor_motion *motion=s->runtime.motion;
    const gh_title_player_view *actor=&entry->object.view;
    uint32_t pc=0;
    const int r104 = s->enemy && gh_enemy203_is_r104_entry(&entry->request, entry->b.work->room);
    const int r10419 = r104 && (word(p + 0x17b4) == 20 || word(p + 0x17b4) == 10);
    if (r10419 && !registered_r104_critical19_recoil(s, p))
      return stop(s, 0x24f638, GH_ACTOR_MOTION_UNSUPPORTED);
    const int em03 = r104 && (word(p + 0x17b4) == 80 || r10419);
    const int wake=registered_r103_wake_recoil(s,p);
    const int registered_em0a=registered_em0a_heavy_recoil(s,p);
    const int r70219=registered_r702_lethal19_recoil(s,p);
    const int late19=registered_r804_lethal19_recoil(s,p)||r70219;
    const int exhausted=word(p+0x17b4)==5&&(registered_em0a||registered_em00_shockwave_recoil(s,p));
    const int unarmed_launch=registered_unarmed_launch(s,p);
    /* IMPACT_PEER selects 0301 variant 1 when the partner leaves 3B.
     * The flank is recoiling from the broken pair, without a new Take. */
    const int flank=half(p+0x2f4)==0x0301&&p[0x2f7]==1&&registered_arena_boss_owner(s,p)&&
        positive_hp(p)&&!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&s->enemy->timers);
    const int attached=s->enemy&&word(p+0x564)==0x203&&half(p+0x2fe)==0x202&&word(p+0x17b4)==20;
    if(s->state1_phase==DROP_361&&(!attached||p[0x2f6]||s->runtime.timers!=&s->enemy->timers||
       s->damage.phase!=12||!s->damage.reacted||s->damage.effect!=0x19||
       half(p+0x17ca)!=9||p[0x17b0]!=14||half(p+0x3ac)!=0x900||
       word(p+0x17ac)!=half(p+0x54a)+20u||word(p+0x17ac)>half(p+0x548)))
        return stop(s,0x24f638,GH_ACTOR_MOTION_UNSUPPORTED);
    if(attached){
        /* During 1CF4A8 the helper validates the partial detach. Other
         * phases require either the attached OM or the same released OM. */
        if(!s->wait_resource.owner||!same_wait_resource(s,entry)||
           (s->state1_phase==START?!registered_md1_swing_recoil(s,p):
              (invalid_registered_motion_witness(s)||(s->state1_phase!=DROP_361&&!md1_recoil_equipment(s))))||
           (s->state1_phase>=VOICE&&s->state1_phase<=ADVANCE&&!gh_actor_motion_bound_md1_recoil(motion)))
            return stop(s,0x24f638,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const int r200=s->enemy&&(r200_shockwave_recoil_actor(entry,p)||
        r200_live_shockwave_recoil_actor(entry,p));
    const int west=(r100_west_em00_patrol(entry->b.work,p)&&
        !positive_hp(p)&&word(p+0x17b4)==80)||(!positive_hp(p)&&registered_em00_shockwave_recoil(s,p));
    put(p+0x16d0,word(p+0x16d0)|0x1000u);
    /* 24F664..24F6F4 tests ground before opening the landing clip.
     * The flight and landing samples keep their current C1 off ground. */
    if (s->state1_phase == START && r70219 && gh_r600_reinforcement_resource(&motion->b)) {
      /* Original normalization is a real4/5 dispatch, not a rejected
         * landing or a fabricated ground contact. */
      if (p[0x2f6] == 2 && !(word(p + 0x16d0) & 0x04000000u))
        p[0x2f6] = 4;
      if (p[0x2f6] >= 4 && (word(p + 0x16d0) & 0x04000000u))
        p[0x2f6] = 2;
      if (p[0x2f6] == 4)
        s->state1_phase = AIR_BEGIN;
      else if (p[0x2f6] == 5)
        s->state1_phase = AIR_ADVANCE;
    }
    if (s->state1_phase == AIR_BEGIN) {
      put(p + 0x600, 0);
      p[0x2f6] = 5;
      s->state1_phase = AIR_ADVANCE;
    }
    if (s->state1_phase == AIR_ADVANCE) {
      put_half(p + 0x434, half(p + 0x434) | 8u);
      int ended = 0;
      const gh_actor_motion_status st = gh_actor_motion_step_00157c18(
          motion, *s->runtime.bindings->canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
      if (st)
        return stop(s, pc ? pc : 0x157c18, st);
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x2507b4, GH_ACTOR_MOTION_CALLEE);
      const float speed = number(word(p + 0x5a8));
      for (unsigned i = 0; i < 3; i++)
        put(p + 0x330 + i * 4, bits(mul(number(word(p + 0x5c0 + i * 4)), speed)));
      if (fesetenv(&env))
        return stop(s, 0x2507b4, GH_ACTOR_MOTION_CALLEE);
      s->state1_phase = AIR_ROTATE;
    }
    if (s->state1_phase == AIR_ROTATE) {
      if (gh_player_root_rotation_0014f9f0(actor, entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
      s->state1_phase = AIR_TRANSLATE;
    }
    if (s->state1_phase == AIR_TRANSLATE) {
      if (gh_player_root_translation_0014f928(actor, entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
      s->state1_phase = AIR_GIVE;
    }
    if (s->state1_phase == AIR_GIVE) {
      put(p + 0x54c, 0x40400000u);
      const gh_actor_motion_status st = body_give_00262750(s, p, 0);
      if (st)
        return st;
      s->state1_phase = AIR_WALL;
    }
    if (s->state1_phase == AIR_WALL) {
      const gh_actor_motion_status st = enemy_recoil_clear_wall_00271eb0(s, p);
      if (st)
        return st;
      /*271EB0 return1/2 already published the original wall reaction. */
      if (half(p + 0x2f4) != 0x301) {
        s->state1_phase = TAIL;
        return state1_recoil_tail(s, p);
      }
      s->state1_phase = AIR_TIMER;
    }
    if (s->state1_phase == AIR_TIMER) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x250870, GH_ACTOR_MOTION_CALLEE);
      const float timer = add(number(word(p + 0x600)), number(word(p + 0x5a8)));
      if (fesetenv(&env) || !isfinite(timer))
        return stop(s, 0x250870, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x600, bits(timer));
      /*250894..2508A8 publishes the actual knocked-down death variant. */
      if (timer > 60.0f) {
        p[0x2f4] = 2;
        p[0x2f5] = 2;
        p[0x2f6] = 0;
        p[0x2f7] = 1;
      }
      s->state1_phase = TAIL;
      return state1_recoil_tail(s, p);
    }
    if(s->state1_phase==START&&p[0x2f6]){
        if((p[0x2f7]&&!flank)||p[0x2f6]>3||(!wake&&!em03&&!r200&&!west&&!exhausted&&!late19&&!unarmed_launch&&!positive_hp(p))||
           (p[0x2f6]==2&&!(word(p+0x16d0)&0x4000000u)))return stop(s,0x24f638,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=p[0x2f6]==2?CHOOSE_MOTION:ADVANCE;
    }
    if(flank&&s->state1_phase==START){
        if(!registered_motion_invocation(s,0,0,0,1,0)||!gh_twin_pincer_sample(motion,p,0))
            return stop(s,0x24f750,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 24F774 sets -0.15. 24F7B0 goes straight to 24F8F0. */
        put(p+0x1710,0);put(p+0x5c0,0);put(p+0x5c4,0);
        put(p+0x5c8,0xbe19999au);put(p+0x5cc,0x3f800000u);
        s->state1_phase=CHOOSE_MOTION;
    }
    if(s->state1_phase==START||s->state1_phase==DROP_361){
        if(p[0x2f7]||(!wake&&!em03&&!r200&&!west&&!exhausted&&!late19&&!unarmed_launch&&!positive_hp(p))||word(p+0x6ec))
            return stop(s,0x24f638,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_hitarea_object *body=&s->runtime.hitareas->units[0];
        const gh_title_player_view *source=NULL;
        if(!body->bytes||body->size<0x50||
           (half(body->bytes+0x46)!=0x0f&&
            !(half(body->bytes+0x46)==0x27&&s->damage.effect==0x27)&&
            !attached&&!late19&&!unarmed_launch&&!exhausted&&!wake&&!r10419&&
            !north_exhaustion_recoil(s,p)&&!registered_charge_recoil_entry(s,p))||
           gh_hitarea_object_last_hit_actor(body,&source)||!source||!source->bytes)
            return stop(s,0x24f788,GH_ACTOR_MOTION_UNSUPPORTED);
        if(exhausted&&(source!=s->player||half(body->bytes+0x46)!=0x2a))
            return stop(s,0x24f788,GH_ACTOR_MOTION_UNSUPPORTED);
        if(attached&&s->state1_phase==START){
            /* 24F6F8..24F744 probes the equipped slot before direction,
             * screen and impact. Do not redraw on a suspended detach. */
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!(draw&3u))s->state1_phase=DROP_361;
        }
        if(s->state1_phase==DROP_361){
            if(source!=s->player)return stop(s,0x24f788,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_actor_motion_status status=gh_enemy_timers_drop_equipped_0026b1e8(
                &s->enemy->timers,&s->enemy->entry,s->enemy->b.actors,&pc);
            if(status)return stop(s,pc?pc:0x26b1e8,status);
        }
        float direction[3],yaw;
        memcpy(direction,body->bytes+0x10,sizeof(direction));
        if(gh_game_angle_001f8180(direction[0],direction[2],&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(add(yaw,3.1415927f),&yaw))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(yaw));
        put(p+0x1710,0);
        put(p+0x5c0,0);
        put(p+0x5c4,0);
        put(p+0x5c8,0xbf000000u);
        put(p+0x5cc,0x3f800000u);
        s->state1_phase=SCREEN_EFFECT;
    }
    if(s->state1_phase==SCREEN_EFFECT){
        const gh_actor_motion_status status=enemy_recoil_screen_00292e80(s);
        if(status)return status;
        s->state1_phase=IMPACT;
    }
    if(s->state1_phase==IMPACT){
        const gh_actor_motion_status status=enemy_recoil_impact_002717d0(s);
        if(status)return status;
        s->state1_phase=CORE_SWING;
    }
    while(s->state1_phase==CORE_SWING||s->state1_phase==CORE_RECOIL){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const int16_t program=s->state1_phase==CORE_SWING?0x2b:0x2e;
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=0,.program=program};
        uint32_t handle;
        const gh_enemy202_move *previous=entry->reaction_move;
        s->runtime.entry->reaction_move=s;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        s->runtime.entry->reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++s->state1_phase;
    }
    if(s->state1_phase==CHOOSE_MOTION){
        uint32_t draw;
        /* A retained +6EC makes 2740D8 return zero. 24F8F8
         * preserves the existing mirror without consuming an MT draw. */
        if(!p[0x2f6]&&(!attached||!s->enemy->timers.held)&&!(r70219&&s->enemy->timers.held)&&!(late19&&word(p+0x564)==0x21f)){
            if(word(p+0x6f0)||word(p+0x700)||word(p+0x704))
                return stop(s,0x2740d8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(draw&1);
        }
        if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r70219&&(gh_r605_em11_resource(&motion->b)||gh_r700_em26_take19_resource(&motion->b)))
            s->reaction_resource_offset=p[0x2f6]?0xe54u+8u*(draw&1u):0xe3cu+8u*(draw%3u);
        else if(r70219&&gh_stage7_take19_md2(&motion->b))
            s->reaction_resource_offset=(p[0x2f6]?0xa10u:0x9f8u)+8u*(draw%3u);
        else if(r70219&&(gh_stage7_take19_em24(&motion->b)||gh_r702_em09_binding(&motion->b)))
            s->reaction_resource_offset=(p[0x2f6]?0x16c0u:0x16b0u)+8u*(draw&1u);
        else if(r70219&&(gh_stage7_take19_em25(&motion->b)||gh_r600_md4_take19(&motion->b)))
            s->reaction_resource_offset=p[0x2f6]?(draw%3u==1?0x1290:0x1288):0x1270+8u*(draw%3u);
        else if(late19&&word(p+0x564)==0x21f)
            s->reaction_resource_offset=(p[0x2f6]?0x16c0:0x16b0)+8u*(draw&1u);
        else if(em03||registered_em0a||(late19&&!r70219))
            s->reaction_resource_offset=(p[0x2f6]?0xa10:0x9f8)+8u*(draw%3u);
        else if(r200&&!half(p+0x640)&&!p[0x2f6])
            /* Dependency 021A at 43E8B4 selects 24FF2C. */
            s->reaction_resource_offset=0x1270+8u*(draw%3u);
        else s->reaction_resource_offset=p[0x2f6]?(draw%3u==2?0x568:0x560):0x548+8u*(draw%3u);
        s->state1_phase=em03&&!p[0x2f6]?PRE_BIND_VOICE:BIND_MOTION;
    }
    if(s->state1_phase==PRE_BIND_VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(word(p+0x424)+0x23)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=BIND_MOTION;
    }
    if(s->state1_phase==BIND_MOTION){
        const gh_object_view *resource=&entry->resource;
        const size_t offset=s->reaction_resource_offset;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x24f638,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=resource->bytes+offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,motion,
                &motion->b,word(row),word(row+4),0,p[0x2f6]?5:2,p[0x17c3]?2:0,
                /* Both original24FFAC/2505C8 calls use raw t1=0: C1. */
                1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(p[0x2f6]){
            p[0x2f6]=3;
            s->state1_phase=ADVANCE;
        }else s->state1_phase=VOICE;
    }
    if(s->state1_phase==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(word(p+0x424)+0x0c)};
        uint32_t handle;
        const gh_enemy202_move *previous=entry->reaction_move;
        s->runtime.entry->reaction_move=s;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        s->runtime.entry->reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->blowaway_effect=(gh_effect_create_call){0};
        s->state1_phase=ATTACH_DUST;
    }
    while(s->state1_phase==ATTACH_DUST||s->state1_phase==ATTACH_TRAIL){
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=motion->b.model;
        gh_effect_create_call *effect=&s->blowaway_effect;
        if(!effect->active){
            put(p+0x574,2);
            put_half(p+0x570,0);
            if(gh_effect_create_enemy_knockdown_model_002a8608(effect,actor,s->state1_phase==ATTACH_DUST?4:8,motion->b.model))
                return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        const gh_effect_status result=gh_game_effect_create_00306528(effect,&bindings);
        if(result||!effect->complete)
            return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        *effect=(gh_effect_create_call){0};
        ++s->state1_phase;
    }
    if(s->state1_phase==ADVANCE){
        if(!p[0x2f6])p[0x2f6]=1;
        if(p[0x2f6]==1)put_half(p+0x434,half(p+0x434)|8u);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(p[0x2f6]==3&&ended){
          /* 2505EC reads signed HP for every admitted landing. Only a
             * survivor goes to 274E98/274FE8. 220..223 bypass 25FE30. */
          if (!positive_hp(p) && word(p + 0x564) - 0x220u < 4u) {
            enemy_decision(p, 2, 2, 0);
            s->state1_phase = TAIL;
            return state1_recoil_tail(s, p);
          }
          const gh_actor_motion_status recovery =
              positive_hp(p) ? choose_after_knockdown_00274fe8(s, p) : select_death_after_landing(s, p);
          if (recovery)
            return recovery;
          s->state1_phase = TAIL;
          return state1_recoil_tail(s, p);
        }
        if(p[0x2f6]==1&&ended)p[0x2f6]=2;
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x25002c,GH_ACTOR_MOTION_CALLEE);
        if(p[0x2f6]==3){
            put(p+0x5c8,bits(mul(number(word(p+0x5c8)),.92f)));
            memcpy(p+0x330,p+0x5c0,12);
        }else{
            const float speed=number(word(p+0x5a8));
            for(unsigned i=0;i<3;i++)
                put(p+0x330+i*4,bits(mul(number(word(p+0x5c0+i*4)),speed)));
        }
        if(fesetenv(&env))return stop(s,0x25002c,GH_ACTOR_MOTION_CALLEE);
        s->state1_phase=ROOT_ROTATE;
    }
    if(s->state1_phase==ROOT_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=ROOT_TRANSLATE;
    }
    if(s->state1_phase==ROOT_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 24F638 also selects death when the phase-three ground marker
         * opens before the motion completes. */
        if (p[0x2f6] == 3 && !positive_hp(p) && (half(p + 0x3ac) & 0x10u)) {
            const gh_actor_motion_status status=select_death_after_landing(s,p);
            if(status)return status;
            s->state1_phase=TAIL;
        /* 220 follows 250174 -> 2501AC, bypassing 264/265's marker gate. */
        }else s->state1_phase=p[0x2f6]==3?TAIL:flank?WALL_CHECK:BODY_GIVE; /* 25083C */
    }
    if(s->state1_phase==BODY_GIVE){
        put(p+0x54c,0x40400000u);
        const gh_actor_motion_status status=body_give_00262750(s,p,0);
        if(status)return status;
        s->state1_phase=WALL_CHECK;
    }
    if(s->state1_phase==WALL_CHECK){
        const gh_actor_motion_status status=enemy_recoil_clear_wall_00271eb0(s,p);
        if(status)return status;
        s->state1_phase=TAIL;
    }
    return state1_recoil_tail(s,p);
}

/* The two facing variants and their recovery use the same four resource
 * rows as the existing unarmed wall-motion path. The original jump tables
 * index by dependency minus 0x202. EM0A has index eight. */
/* The entry frame still owns the flight. Phase four still owns
 * the impact clip until 2A8578 has bound the recovery. */
static int registered_md2_wall_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || e != &s->enemy->entry || e->object.view.bytes != p || m != &s->enemy->motion.motion ||
      !gh_actor_motion_registered_em0a_wall_resource(&m->b) || invalid_registered_motion_witness(s))
    return 0;
  /* Saturation hides the second debit in HP. Require the actual wall
   * contact, including its stage, before transferring a spent launch. */
  if ((word(p + 0x17b4) == 10 || word(p + 0x17b4) == 20 ||
       (!half(p + 0x54a) && gh_enemy_unarmed_launch_paid(p))) &&
      (s->enemy->wall_hit.stage != ((const uint8_t *)e->b.work)[0x5b1] ||
       !gh_enemy_committed_wall_hit(s->enemy, p, word(p + 0x17b4))))
    return 0;
  const unsigned phase = p[0x2f6], flags = 2u * p[0x17c3];
  const unsigned row = gh_enemy_wall_row(s->elf, s->elf_bytes, p, e->b.work->room, phase >= 4);
  if (!row)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return (phase == 2 || phase == 4) && s->pending_ai_pc == 0x2508d8 && same_wait_resource(s, e) &&
           gh_actor_motion_matches_pending_enemy_call(e, c, m, row, row + 4, 0, 3, flags, 1);
  if (phase == 2)
    return completed_registered_motion_call(s, 0, 2, flags) &&
           (bound_recovery_row(s, 0x9f8) || bound_recovery_row(s, 0xa00) || bound_recovery_row(s, 0xa08));
  if (phase == 4) {
    const unsigned primary = gh_enemy_wall_row(s->elf, s->elf_bytes, p, e->b.work->room, 0);
    return primary && completed_registered_motion_call(s, 0, 3, flags) && bound_recovery_row(s, primary);
  }
  return gh_actor_motion_bound_md2_wall(m) && bound_recovery_row(s, row);
}

/* 43F248/448/648/848 select250's own A30/A50/A38/A58 pairs.
 * A suspended306200 has already released C1; authenticate the pending
 * original2A8578 arguments and captured resource before resuming it. */
static int registered_r104_wall_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.entry->object.view.bytes!=p||!gh_actor_motion_r104_wall_ledger(&s->runtime.motion->b,10)||
    half(p+0x2f4)!=0x0401||p[0x2f6]<2||p[0x2f6]>5||p[0x2f7]>1||invalid_registered_motion_witness(s))return 0;
 const size_t row = gh_enemy_wall_row(s->elf, s->elf_bytes, p, s->runtime.entry->b.work->room, p[0x2f6] >= 4);
 if (!row) return 0;
 const gh_actor_motion_call *c=&s->substate67_motion;
 if(c->active&&!c->complete){
    return s->pending_ai_pc==0x2508d8&&(p[0x2f6]==2||p[0x2f6]==4)&&
       s->wait_resource.owner&&same_wait_resource(s,s->runtime.entry)&&c->current==s->runtime.motion&&
       gh_actor_motion_r104_wall_resource(&c->next)&&c->next.model==s->runtime.motion->b.model&&
       c->release_previous&&!c->start_frame_bits&&c->blend_frames==3&&c->flags==2u*p[0x17c3]&&
       recovery_call_has_row(s,row);
 }
 return gh_actor_motion_bound_r104_wall(s->runtime.motion);
}

static int registered_arena_wall_motion(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.entry->object.view.bytes==p&&
        s->runtime.motion==&s->enemy->motion.motion&&
        s->runtime.motion->b.model==&s->enemy->entry.initialize.model.model&&
        gh_actor_motion_bound_arena_wall(s->runtime.motion);
}

/* 2511D4, 2513CC, 2516F0 and 251870 subtract 202 from dependency.
 * Own220 uses index 1E. The 801/806 alternate candidate is not covered. */
static int transform_wall_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!registered_devil_resource(s)||entry->object.view.bytes!=p||!entry->b.work||
       !s->runtime.bindings->canonical_rate||!positive_hp(p)||word(p+0x17b4)!=80||
       (s->state1_phase&&(!s->wait_resource.owner||
         (s->state1_phase>=6&&s->pending_ai_pc!=0x2508d8))))return 0;
    if(s->substate67_stage>=5&&s->pending_ai_pc==0x2508d8)
        return registered_devil_recoil_motion(s);
    const unsigned step=p[0x2f6],face=p[0x2f7];
    if(half(p+0x2f4)!=0x401||step<2||step>5||face>1||entry->resource.file_extent<0x5b0)return 0;
    const unsigned room=(uint16_t)entry->b.work->room;
    if(step==2&&(room==0x801||room==0x806))return 0;
    static const uint32_t targets[2][2]={{0x251370,0x251510},{0x25183c,0x251990}};
    const uint32_t slot=0x43f188+(step>=4?0x400:0)+face*0x200;
    const uint8_t *dispatch=elf_span(s->elf,s->elf_bytes,slot,4);
    if(!dispatch||word(dispatch)!=targets[step>=4][face])return 0;
    const size_t row=face?0x59c:0x578;
    if(s->substate67_motion.active)
        return (step==2||step==4)&&recovery_call_has_row(s,row+(step==4?12:0));
    if(step==2)return gh_actor_motion_bound_transform_recoil(motion,0);
    return gh_actor_motion_bound_transform_wall(motion,step==5)&&
        bound_recovery_row(s,row+(step==5?12:0));
}

static int registered_north_wall_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.entry->object.view.bytes!=p||half(p+0x2f4)!=0x0401||p[0x2f7]>1||
    invalid_registered_motion_witness(s)||!same_wait_resource(s,s->runtime.entry))return 0;
 const int exchanged=word(p+0x564)==0x227;
 if(exchanged){
    if(!registered_em27_resource_owner(s,p)||word(p+0x6f0)||word(p+0x708)||
       gh_enemy_timers_held_weapon(&s->enemy->timers)||gh_enemy_timers_room_weapon(&s->enemy->timers))return 0;
 }else if(word(p+0x564)!=0x203||!md1_recoil_equipment(s))return 0;
 const gh_actor_motion_call *call=&s->substate67_motion;
 if(call->active&&!call->complete){
    /* 2A8578 clears the old C1 before its 306200 release can suspend. */
    const size_t row=(p[0x2f7]?0x59c:0x578)+(p[0x2f6]==4?12:0);
    if(s->pending_ai_pc!=0x2508d8||(p[0x2f6]!=2&&p[0x2f6]!=4)||
       !(exchanged?gh_actor_motion_em27_wall_resource(&call->next):gh_actor_motion_md1_wall_resource(&call->next))||
       s->runtime.entry->resource.file_extent<row+8||!recovery_call_has_row(s,row)||
       call->next.model!=s->runtime.motion->b.model||call->next.work!=s->runtime.motion->b.work||
       call->next.resource_bytes!=s->runtime.motion->b.resource_bytes||call->release_previous!=1||
       !gh_actor_motion_parameters_supported(&call->next,call->motion_offset,call->candidate_offset,
           call->start_frame_bits,call->blend_frames,call->flags))return 0;
 }else if(!(exchanged?gh_actor_motion_bound_em27_wall(s->runtime.motion):
             gh_actor_motion_bound_md1_wall(s->runtime.motion)))return 0;
 /* 2511D4, 2513CC, 2516F0 and 251870 index the four tables by
  * +564 minus 202. In room 101 the default 227 entries select the
  * normal candidate at +4. Rooms 801 and 806 use +8 instead. */
 static const uint32_t targets[2][2][2]={
    {{0x2512a8,0x25142c},{0x25174c,0x2518a8}},
    {{0x2511fc,0x2513f4},{0x251718,0x251898}}};
 const unsigned recovery=p[0x2f6]>=4,face=p[0x2f7];
 const uint32_t table=0x43f110+recovery*0x400+face*0x200;
 const uint8_t *slot=elf_span(s->elf,s->elf_bytes,table+4*(word(p+0x564)-0x202),4);
 return slot&&word(slot)==targets[exchanged][recovery][face];
}

static int registered_r102_wall_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r102_wall_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = gh_r102_wall_row(&s->runtime.motion->b, p[0x2f6] >= 4);
    return s->pending_ai_pc == 0x2508d8 && (p[0x2f6] == 2 || p[0x2f6] == 4) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 3, 2u * p[0x17c3], 1);
  }
  return gh_r102_wall_bound(s->runtime.motion);
}
static int registered_em00_wall_motion(const gh_enemy202_move *s,const uint8_t *p)
{
    if(registered_r102_wall_motion(s,p))return 1;
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.entry->object.view.bytes==p&&
        s->runtime.motion==&s->enemy->motion.motion&&
        s->runtime.motion->b.model==&s->enemy->entry.initialize.model.model&&
        gh_actor_motion_bound_em00_wall(s->runtime.motion);
}

static int registered_r702_take19_wall(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.entry->object.view.bytes != p || !gh_r702_19_wall_row(&s->runtime.motion->b, 0) ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) || invalid_registered_motion_witness(s))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = gh_r702_19_wall_row(&m->b, p[0x2f6] >= 4);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4, 0, 3,
                                                      2u * p[0x17c3], 1);
  }
  if (p[0x2f6] == 2) {
    if(gh_r700_live_recoil19(&m->b)&&!s->enemy->wall_hit.valid)return 0;
    if(gh_r700_em26_take19_resource(&m->b))
      return  completed_registered_motion_call(s,0,2,2u*p[0x17c3]) &&
             (bound_recovery_row(s,0xe3c)||bound_recovery_row(s,0xe44)||bound_recovery_row(s,0xe4c));
    const unsigned base = gh_r702_md2_binding(&m->b) ? 0x9f8
                          : gh_stage7_take19_em24(&m->b) ? 0x16b0
                          : (gh_stage7_take19_em25(&m->b)||gh_r600_md4_take19(&m->b)) ? 0x1270
                                                        : 0x548;
    return completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, base) || bound_recovery_row(s, base + 8) ||
            (!gh_stage7_take19_em24(&m->b) && bound_recovery_row(s, base + 16)));
  }
  return gh_r702_19_bound_wall(m);
}

static int registered_late19_wall(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || half(p + 0x2f4) != 0x401 ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) || !gh_late19_wall_row(&s->runtime.motion->b, 0))
    return 0;
  if (p[0x2f6] == 2) {
    const int primary = word(p + 0x564) == 0x21f;
    const unsigned base = primary ? 0x16b0 : 0x9f8;
    if (!completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]))
      return 0;
    return bound_recovery_row(s, base) || bound_recovery_row(s, base + 8) ||
           (!primary && bound_recovery_row(s, base + 16));
  }
  return gh_late19_bound_wall(s->runtime.motion);
}
/* 2508D8 selector04 phase 2 binds the wall recoil clip; 251614
 * advances it until both the original motion and ground tests allow recovery. */
static gh_actor_motion_status advance_wall_recoil_002508d8(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=6, BIND, SAMPLE, ROTATE, TRANSLATE, GIVE, TAIL,
           RECOVER_BIND, RECOVER_SAMPLE, RECOVER_ROTATE, RECOVER_TRANSLATE, RECOVER_FINISH };
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=s->runtime.motion;
    uint32_t pc=0;
    const int transform=!enemy;
    const int r200=enemy&&r200_shockwave_recoil_actor(entry,p)&&!half(p+0x640);
    const int r104=registered_r104_wall_motion(s,p);
    if(gh_enemy203_is_r104_entry(&entry->request,entry->b.work->room)&&half(p+0x2f4)==0x0401&&!r104)
        return stop(s,0x2508d8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r702_wall=registered_r702_take19_wall(s,p);
    const int late_wall=registered_late19_wall(s,p)||r702_wall;
    const int r102_wall=registered_r102_wall_motion(s,p);
    const int opening_wall =
        enemy && gh_actor_motion_md1_wall_resource(&motion->b) && gh_opening_recoil_resource(&motion->b);
    const int spent_wall = opening_wall && !half(p + 0x54a);
    const int em0a = registered_md2_wall_motion(s, p);
    const int default_lethal = spent_wall || r102_wall || late_wall || registered_arena_wall_motion(s, p) ||
                               (em0a && !positive_hp(p)) ||
                               (enemy && r100_west_em00_patrol(entry->b.work, p) && !positive_hp(p) &&
                                word(p + 0x17b4) == 80 && p[0x2f7] < 2);
    const int north=enemy&&entry->b.work->room==0x101&&
        (entry->request.dependency_kind==0x203||word(p+0x564)==0x227);
    if(north&&(!s->wait_resource.owner||!registered_north_wall_motion(s,p)||
       ((s->state1_phase==BIND||s->state1_phase==RECOVER_BIND)&&s->substate67_motion.complete)))
        return stop(s,0x2508d8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int both_faces=default_lethal||em0a||transform||north||r104||opening_wall;
    if(s->state1_phase==ENTER){
        const int em00=registered_em00_wall_motion(s,p);
        if((!transform&&!r103_arena_boss(entry)&&!r200&&!both_faces&&!em00)||
           p[0x2f7]>(unsigned)(r200||both_faces)||
           (!r200&&!default_lethal&&!r104&&!positive_hp(p))||p[0x2f6]<2||p[0x2f6]>5)
            return stop(s,0x2508d8,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 250914 restores the per-frame protection before dispatching. */
        if(em00||em0a||transform||north||opening_wall||r104||late_wall||r103_arena_boss(entry))put(p+0x16d0,word(p+0x16d0)|0x1000u);
        switch(p[0x2f6]){
            case 2:s->state1_phase=BIND;break;
            case 3:s->state1_phase=SAMPLE;break;
            case 4:s->state1_phase=RECOVER_BIND;break;
            case 5:s->state1_phase=RECOVER_SAMPLE;break;
        }
    }
    if(s->state1_phase==BIND){
        const gh_object_view *resource=&entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(word(p+0x6f4))return stop(s,0x251570,GH_ACTOR_MOTION_UNSUPPORTED);
        const size_t row = gh_enemy_wall_row(s->elf, s->elf_bytes, p, entry->b.work->room, 0);
        if (!row)
            return stop(s, 0x2511d4, GH_ACTOR_MOTION_UNSUPPORTED);
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x251564,GH_ACTOR_MOTION_BOUNDS);
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                /* 2515DC raw t1=0. */
                0,3,p[0x17c3]?2:0,default_lethal?1:!r200);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(number(word(p+0x54c))<8.0f)put(p+0x54c,0x41000000u);
        put(p+0x600,0);
        put(p+0x5fc,0);
        p[0x2f6]=3;
        s->state1_phase=SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        int ended;
        put_half(p+0x434,half(p+0x434)|8u);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended||(half(p+0x3ac)&0x10u))put(p+0x5fc,1);
        if(word(p+0x5fc)&&(word(p+0x16d0)&0x4000000u))p[0x2f6]=4;
        s->state1_phase=ROTATE;
    }
    if(s->state1_phase==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE;
    }
    if(s->state1_phase==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x251614,GH_ACTOR_MOTION_CALLEE);
        const float elapsed=add(number(word(p+0x600)),number(word(p+0x5a8)));
        if(fesetenv(&env))return stop(s,0x251614,GH_ACTOR_MOTION_CALLEE);
        put(p+0x600,bits(elapsed));
        if(elapsed>60.0f){
          if (s->enemy && r702_wall && gh_r600_reinforcement_resource(&motion->b) && !positive_hp(p) &&
              gh_enemy_late_boss_19_retained(s->enemy, s->player)) {
            s->enemy->r600_wall_timeout_death.resource = entry->resource.source;
            s->enemy->r600_wall_timeout_death.motion = motion->motion.offset;
            s->enemy->r600_wall_timeout_death.sequence = motion->sequence_offset;
            s->enemy->r600_wall_timeout_death.start = motion->start_frame_bits;
            s->enemy->r600_wall_timeout_death.blend = motion->blend_frames;
            s->enemy->r600_wall_timeout_death.flags = motion->flags;
            s->enemy->r600_wall_timeout_death.from_state = word(p + 0x2f4);
            s->enemy->r600_wall_timeout_death.elapsed = bits(elapsed);
            s->enemy->r600_wall_timeout_death.before = s->enemy->late19.before;
            s->enemy->r600_wall_timeout_death.power = s->enemy->late19.power;
            s->enemy->r600_wall_timeout_death.valid = 1;
          }
            p[0x2f4]=2;
            p[0x2f5]=2;
            p[0x2f6]=0;
            p[0x2f7]=1;
        }
        s->state1_phase=GIVE;
    }
    if(s->state1_phase==GIVE){
        const gh_actor_motion_status status=body_give_00262750(s,p,4);
        if(status)return status;
        s->state1_phase=TAIL;
    }
    if(s->state1_phase==RECOVER_BIND){
        const gh_object_view *resource=&entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        const size_t row = gh_enemy_wall_row(s->elf, s->elf_bytes, p, entry->b.work->room, 1);
        if (!row)
            return stop(s, 0x2516f0, GH_ACTOR_MOTION_UNSUPPORTED);
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2519bc,GH_ACTOR_MOTION_BOUNDS);
        if ((em0a || r102_wall || spent_wall) && call->active && call->complete &&
            (call->motion_offset != word(resource->bytes + row) ||
             call->candidate_offset != word(resource->bytes + row + 4))) {
          const int primary = em0a ? registered_md2_wall_motion(s, p) :
              spent_wall ? gh_actor_motion_bound_md1_wall(motion) :
              gh_r102_wall_bound(motion) && gh_r102_wall_pair(motion, gh_r102_wall_row(&motion->b, 0), 3);
          if (p[0x2f6] != 4 || call->current != motion || !primary ||
              call->next.model != motion->b.model || call->next.resource != resource->bytes ||
              call->next.resource_bytes != resource->file_extent ||
              call->motion_offset != motion->motion.offset ||
              call->candidate_offset != motion->sequence_offset || call->start_frame_bits ||
              call->blend_frames != 3 || call->flags != 2u * p[0x17c3] || !call->release_previous)
            return stop(s, 0x2519bc, GH_ACTOR_MOTION_UNSUPPORTED);
          *call = (gh_actor_motion_call){0};
        }
        /* R803's phase4 follows the completed primary wall call in this
         * same native continuation. 2519DC issues a NEW recovery C1.
         * A completed primary call is a receipt, not the next invocation:
         * discard only that completed cursor before the genuine release/
         * bind. Keep suspended recovery calls and completed retries intact. */
        if (r702_wall &&
            (gh_r700_em26_take19_resource(&motion->b) || gh_r702_md2_binding(&motion->b) || gh_r803_native_take19_binding(&motion->b) ||
             gh_r803_em1c_take19_binding(&motion->b)) &&
            call->active && call->complete &&
            (call->motion_offset != word(resource->bytes + row) ||
             call->candidate_offset != word(resource->bytes + row + 4))) {
          const size_t prior = gh_r702_19_wall_row(&motion->b, 0);
          if (!prior || p[0x2f6] != 4 || call->current != motion ||
              !completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) ||
              !gh_r702_pair(&motion->b, motion->motion.offset, motion->sequence_offset, prior) ||
              call->next.model != motion->b.model || call->next.resource != resource->bytes ||
              call->next.resource_bytes != resource->file_extent ||
              call->motion_offset != motion->motion.offset ||
              call->candidate_offset != motion->sequence_offset || call->start_frame_bits ||
              call->blend_frames != 3 || call->flags != 2u * p[0x17c3] || !call->release_previous)
            return stop(s, 0x2519bc, GH_ACTOR_MOTION_UNSUPPORTED);
          *call = (gh_actor_motion_call){0};
        }
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                /* 2519DC raw t1=0. */
                0,3,p[0x17c3]?2:0,default_lethal?1:!r200);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put_half(p+0x56e,1);
        p[0x2f6]=5;
        s->state1_phase=RECOVER_SAMPLE;
    }
    if(s->state1_phase==RECOVER_SAMPLE){
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=ended?RECOVER_FINISH:RECOVER_ROTATE;
    }
    if(s->state1_phase==RECOVER_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=RECOVER_TRANSLATE;
    }
    if(s->state1_phase==RECOVER_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        if((r200||r104||late_wall)&&!positive_hp(p)&&(half(p+0x3ac)&0x10u)){
            const gh_actor_motion_status status=select_death_after_landing(s,p);
            if(status)return status;
            s->state1_phase=TAIL;
            return state1_recoil_tail(s,p);
        }
        /* 251BC4 returns for 220..223 without consulting 17C1 or consuming MT. */
        if(!transform&&(half(p+0x3ac)&0x10u)&&p[0x17c1]&&half(p+0x56e)&&number(word(p+0x17cc))<=0){
            /* 251C34 clears the one-shot latch even on a distant miss.
             * Up close, 31CFE0 supplies one draw. Only low bits 00
             * consult 1FA010, and only ranks below three then stay down. */
            const float distance2=number(word(p+0x618));
            if(!isfinite(distance2)||distance2<0)
                return stop(s,0x251c1c,GH_ACTOR_MOTION_UNSUPPORTED);
            if(distance2<4.0f){
                if((!r104&&!(r702_wall&&gh_r700_live_recoil19(&motion->b))&&(!registered_arena_boss_owner(s,p)||!gh_twin_wall_damage(p)||
                    !bound_recovery_row(s,0x584)))||half(p+0x2f4)!=0x0401||p[0x2f6]!=5||
                   !completed_registered_motion_call(s,0,3,p[0x17c3]?2:0))
                    return stop(s,0x251bf8,GH_ACTOR_MOTION_UNSUPPORTED);
                uint32_t draw;
                gh_game_mt next=entry->b.init->random;
                if(gh_game_mt_next_0030f348(&next,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                const unsigned rank=(draw&3u)?0:heat_category(s);
                if(!(draw&3u)&&!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                entry->b.init->random=next;
                if((draw&3u)||rank>=3){
                    enemy_decision(p,1,0x14,0);
                    put(p+0x54c,0x40a00000u);
                }
            }
            put_half(p+0x56e,0);
        }
        s->state1_phase=TAIL;
    }
    if(s->state1_phase==RECOVER_FINISH){
        /* 251A40 checks zero HP before dispatching live recovery. */
        const gh_actor_motion_status status=(r200||default_lethal||r104)&&!positive_hp(p)?
            select_death_after_landing(s,p):choose_after_knockdown_00274fe8(s,p);
        if(status)return status;
        s->state1_phase=TAIL;
    }
    return state1_recoil_tail(s,p);
}

static int md1_breakup_reaction(const gh_enemy_entry *entry,const uint8_t *p)
{
  return entry && entry->b.work && entry->request.dependency_kind == 0x203 &&
         !entry->request.dependency_flags && entry->object.view.bytes == p &&
         gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model) &&
         entry->request.object_kind == 0x202 && entry->initialize.model.occurrence == 1 &&
         !word(p + 0x16c4) && (positive_hp(p) || !half(p + 0x54a)) && word(p + 0x17b4) == 10;
}

/* Both initial model occurrences use the same out-of-range leaves.
 * An issued Take is independent of the previous room and clip. */
static int default_breakup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !p || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_object_view *r = &e->resource;
  if (!e->b.work || e->object.view.bytes!=p || e->object.view.size<0x1944 ||
      e->request.object_kind!=0x202 || e->request.dependency_flags ||
      e->request.dependency_kind!=word(p+0x564) || word(p+0x564)>=0x205 ||
      !gh_enemy_entry_model_is_default_counter(model) ||
      !gh_enemy_entry_model_has_registered_resource(model) || !e->published || m->b.model != model ||
      m->b.resource != r->bytes || m->b.resource_bytes != r->file_extent ||
      invalid_registered_motion_witness(s) || !r->file_extent_known || r->file_extent > r->size ||
      !(s->enemy->take_debit.effect ? gh_enemy_retains_take(s->enemy,p,0x53,10) :
        (!e->initialize.model.occurrence && e->request.dependency_kind==0x200 && gh_enemy_paid_hit(p,10))) ||
      word(p + 0x17a4) < 10 || word(p + 0x17a8) < 10 ||
      p[0x17c3] > 1 || p[0x2f7] || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704))
    return 0;
  return 1;
}

static int default_breakup_reaction(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!default_breakup_owner(s, p))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned state = half(p + 0x2f4), phase = p[0x2f6];
  if (state == 0xa01) {
    if (!phase && !s->substate67_motion.active)
      return gh_enemy_retains_take(s->enemy,p,0x53,10) || gh_enemy_registered_om307_take(s->enemy);
    if (phase > 3)
      return 0;
    if (s->substate67_motion.active && !s->substate67_motion.complete) {
      const unsigned row = phase == 2 ? 0x630u : 0x628u;
      return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, row, row + 4, 0,
                                                        phase == 2 ? 0 : 3, 2u * p[0x17c3], 1);
    }
    return completed_registered_motion_call(s, 0, phase >= 3 ? 0 : 3, 2u * p[0x17c3]) &&
           bound_recovery_row(s, phase >= 3 ? 0x630 : 0x628);
  }
  if (state == 0x801 && (phase == 2 || phase == 3)) {
    if (phase == 2)
      return completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) && bound_recovery_row(s, 0x630);
    return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, 0x5c0);
  }
  return 0;
}
/* 255EB0, the state dispatcher and the root effect must agree on
 * the same pair. Validate the actor separately from the four original
 * decisions. A table value alone never authenticates a receiver. */
static int prop_fall_binding(const gh_enemy202_move *s, const uint8_t *p, gh_enemy_prop_fall *out)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !p || p != s->runtime.entry->object.view.bytes ||
      s->runtime.entry->object.view.size < 0x1944)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const uint32_t dep = word(p + 0x564);
  gh_enemy_prop_fall plan;
  if (dep != e->request.dependency_kind || !gh_enemy_prop_fall_plan(s->elf, s->elf_bytes, dep, &plan))
    return 0;
  if (gh_enemy_retains_take(s->enemy, p, 0x53, 10)) {
    const gh_actor_model *model = &e->initialize.model.model;
    const gh_object_view *resource = &e->resource;
    const unsigned phase = p[0x2f6];
    /* A fresh unissued Take cannot enter in active Heat. Once the
     * first clip is issued the original speed branch reads current Heat. */
    if (!e->published || !e->b.init || !e->b.work || m->b.model != model || model->motion_owner != m ||
        (!phase && !s->substate67_motion.active && e->b.init->heat[0x10]) ||
        !gh_enemy_entry_model_has_registered_resource(model) || invalid_registered_motion_witness(s) ||
        m->b.resource != resource->bytes || m->b.resource_bytes != resource->file_extent ||
        plan.first + 8 > m->b.resource_bytes || plan.second + 8 > m->b.resource_bytes || p[0x17c3] > 1 ||
        p[0x2f7] || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704))
      return 0;
    /* Before issuing the second motion, the first is still bound.
    * An interrupted Open must continue the exact issued C1. */
    if (s->substate67_motion.active && !s->substate67_motion.complete) {
      const unsigned row = phase == 2 ? plan.second : plan.first;
      if (!gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, row, row + 4, 0,
                                                      phase == 2 ? 0 : 3, 2u * p[0x17c3], 1))
        return 0;
    } else if (phase) {
      const int second = phase >= 3 || half(p + 0x2f4) == 0x801;
      if (!completed_registered_motion_call(s, 0, second ? 0 : 3, 2u * p[0x17c3]) ||
          !bound_recovery_row(s, second ? plan.second : plan.first))
        return 0;
    }
  } else if (plan.first_pc == 0x256010 && plan.second_pc == 0x25648c && plan.speed_pc == 0x256454 &&
             plan.landing_pc == 0x256838) {
    if (!default_breakup_reaction(s, p) && (s->enemy->take_debit.effect || !md1_breakup_reaction(e, p)))
      return 0;
  } else {
    /* A standalone motion request has no preceding Take cursor. Keep
    * the existing producer and live-row checks on that entry point. */
    if (plan.first_pc != 0x256038 || plan.second_pc != 0x2564ac || plan.speed_pc != 0x256428 ||
        plan.landing_pc != 0x256708 || !gh_actor_motion_registered_em0a_fall(&m->b) ||
        !gh_enemy_entry_model_has_registered_resource(m->b.model) || invalid_registered_motion_witness(s) ||
        m->b.model->motion_owner != m || (!positive_hp(p) && half(p + 0x54a)) || !e->b.init ||
        e->b.init->heat[0x10] || heat_category(s) != 1)
      return 0;
    if (!p[0x2f6]) {
      if (!gh_enemy_retains_take(s->enemy, p, 0x53, 10) && !gh_enemy_registered_om307_take(s->enemy))
        return 0;
    } else if (!bound_recovery_row(s, plan.first) && !bound_recovery_row(s, plan.second))
      return 0;
  }
  if (out)
    *out = plan;
  return 1;
}

/* Shared segmented rays for 2557F8 and 255EB0. Use pre-step endpoints
 * and the caller's own landing tolerance. A retry repeats only the ray. */
static gh_actor_motion_status enemy_vertical_ray(gh_enemy202_move *s,uint8_t *p,
    int floor,float tolerance,uint32_t site,int *landed)
{
    gh_title_player_view *actor=&s->runtime.entry->object.view;
    uint32_t pc=0;
    float now[3],point[4]={0,0,0,1};
    if(!position(actor,now)||!s->runtime.bindings->actors)
        return stop(s,0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
    gh_scene_ray_request ray={.mask=floor?2u:7u,.flags=floor?0x400u:0u,
        .segmented=1,.hit_position=point};
    memcpy(ray.from,s->reaction_ray_from,sizeof(ray.from));
    memcpy(ray.to,s->reaction_ray_to,sizeof(ray.to));
    if(floor)ray.from[1]=add(ray.from[1],.5f);
    ray.to[1]=add(now[1],floor?-10.0f:10.0f);
    if(fesetenv(&env))return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
    int hit=0;
    if(gh_scene_ray_query_00131e10(s->runtime.bindings->actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,site,GH_ACTOR_MOTION_CALLEE);
    *landed=hit==1&&floor&&now[1]<=add(point[1],tolerance);
    const float ceiling=sub(point[1],1.5f);
    const int capped=hit==1&&!floor&&ceiling<now[1];
    if(fesetenv(&env))return stop(s,site,GH_ACTOR_MOTION_CALLEE);
    if(*landed){
        put(actor->alias_f0+4,bits(point[1]));
    }else if(capped){put(actor->alias_f0+4,bits(ceiling));put(p+0x5c4,0);}
    return GH_ACTOR_MOTION_OK;
}

/* 20DA18 restores HP while the airborne ABC call is still bound. 2557F8
 * indexes 441390/441580 with dependency minus 205 for lift and landing. */
static int arena_md2_air_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    const uint8_t *lift=elf_span(s->elf,s->elf_bytes,0x4413a4,4);
    const uint8_t *land=elf_span(s->elf,s->elf_bytes,0x441594,4);
    return word(p + 0x564) == 0x20a && lift && word(lift) == 0x255914 && land && word(land) == 0x255d10 &&
           (arena_md2_recovery_actor(s, p, 0xac4) || gate_md2_recovery(s, p) ||
            (s->enemy && s->runtime.entry == &s->enemy->entry && m == &s->enemy->motion.motion &&
             m->b.model == &s->enemy->entry.initialize.model.model && m->b.model->motion_owner == m &&
             m->b.model->root.bytes == p && gh_actor_motion_opening_md2_air(&m->b))) &&
           !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry &&
           !m->b.borrowed_resource_handle && !m->b.borrowed_resource_pools &&
           !m->b.borrowed_resource_snapshot_known && !word(p + 0x6e4) && !word(p + 0x6e8) &&
           !word(p + 0x70c) && !word(p + 0x730) && !word(p + 0x738);
}

/* Both twins take the ordinary 5D0/5D8 pair. 2740D8 permits its mirror
 * draw only with the four attachment slots empty on these two leaves. */
static int arena_twin_air_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640);
    if(stamp>1||!registered_arena_boss_owner(s,p)||invalid_registered_motion_witness(s)||
       !same_wait_resource(s,s->runtime.entry)||s->runtime.entry->initialize.model.occurrence!=3+stamp||
       s->runtime.motion->b.model->motion_owner!=s->runtime.motion||
       s->runtime.motion->b.borrowed_resource_snapshot_known||
       s->runtime.motion->b.resource_bytes!=s->runtime.entry->resource.file_extent||
       s->runtime.motion->b.resource_bytes<0x5e8||p[0x17c3]>1||
       !positive_hp(p)||p[0x17b8]!=1||word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)||
       word(p+0x6e4)||word(p+0x6e8)||word(p+0x6ec)||word(p+0x6f0)||word(p+0x700)||
       word(p+0x704)||word(p+0x70c)||word(p+0x730)||word(p+0x738)||
       gh_enemy_timers_weapon_kind(&s->enemy->timers))return 0;
    const uint8_t *lift=elf_span(s->elf,s->elf_bytes,0x4413cc+4u*stamp,4);
    const uint8_t *land=elf_span(s->elf,s->elf_bytes,0x4415bc+4u*stamp,4);
    const uint8_t *mirror=elf_span(s->elf,s->elf_bytes,0x446f7c+4u*stamp,4);
    return lift&&word(lift)==0x2558e4&&land&&word(land)==0x255ce0&&mirror&&word(mirror)==0x274138;
}

/* Runtime 227 reaches the twins' default 2558E4/255CE0 pair. The former
 * 5E0 fall and the player Take are authoritative only before the lift. */
static int card_air_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const int armed=registered_exchanged_pickup_owner(s,p)&&r102_armed_em27(s->enemy,p);
    if(!armed&&s->runtime.entry->b.work->room==0x102&&!gh_enemy_em27_unarmed_exchange(s->enemy))return 0;
    if((!armed&&!registered_unarmed16_owner(s,p)&&!registered_balcony_unarmed(s,p))||
       invalid_registered_motion_witness(s)||!same_wait_resource(s,s->runtime.entry)||
       s->enemy->timers.held||(!armed&&s->enemy->timers.room_weapon_handle)||
       !gh_actor_motion_registered_card_air(&s->runtime.motion->b))return 0;
    const uint8_t *lift=elf_span(s->elf,s->elf_bytes,0x441418,4);
    const uint8_t *land=elf_span(s->elf,s->elf_bytes,0x441608,4);
    const uint8_t *mirror=elf_span(s->elf,s->elf_bytes,0x446fc8,4);
    return lift&&word(lift)==0x2558e4&&land&&word(land)==0x255ce0&&mirror&&word(mirror)==0x274138;
}

/* 20DA18 restores the child before 2557F8. EM20's lift and landing
 * are not adjacent in its own motion table. Keep the issued 5E0 until
 * the mirror draw and authenticate the new pair on every resumed call. */
static int transform_air_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    /* 20DA18's completed refund and2557F8's lift/landing do not
     * depend on the initial standing/wait appearance flags. The real
     * transform registry already validates the authored request. */
    if(!registered_devil_resource(s)||s->runtime.entry->object.view.bytes!=p||
       word(p+0x1644)!=s->runtime.entry->request.flags||word(p+0x564)!=0x220||
       !s->runtime.hitareas||!s->runtime.bindings||!s->runtime.bindings->canonical_rate||
       !positive_hp(p)||p[0x17c3]>1||s->runtime.motion->b.resource_bytes<0x1d18||
       word(p+0x6e4)||word(p+0x6e8)||word(p+0x6ec)||word(p+0x6f0)||word(p+0x700)||
       word(p+0x704)||word(p+0x70c)||word(p+0x730)||word(p+0x738))return 0;
    const uint8_t *lift=elf_span(s->elf,s->elf_bytes,0x4413fc,4);
    const uint8_t *land=elf_span(s->elf,s->elf_bytes,0x4415ec,4);
    const uint8_t *mirror=elf_span(s->elf,s->elf_bytes,0x446fac,4);
    return lift&&word(lift)==0x255974&&land&&word(land)==0x255d70&&mirror&&word(mirror)==0x274138;
}

static int transform_air_entry(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!transform_air_owner(s,p)||word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a))return 0;
    if(p[0x2f6]){
        const int landed=p[0x2f6]==3;
        return gh_actor_motion_bound_transform_air(s->runtime.motion,landed);
    }
    const gh_title_player_view *source=NULL;
    return !p[0x17c3]&&word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&!p[0x1867]&&
        (p[0x17b8]==1||p[0x17b8]==2)&&half(p+0x3ac)==4&&
        gh_actor_motion_bound_transform_fall(s->runtime.motion)&&
        !gh_hitarea_object_last_hit_actor(&s->runtime.hitareas->units[0],&source)&&source==s->player;
}

/* A subsequent frame must still own the C1 selected by the preceding phase. */
/* 2558BC and 255CC0 dispatch dep203 to the default 5D0/5D8
 * pair. The registered OM361 still occupies the original +6EC even
 * though its native pointer lives in the typed timer slot. */
static int r103_wave_md1_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *enemy = s->enemy;
  const gh_enemy_entry *entry = s->runtime.entry;
  return enemy && entry == &enemy->entry && entry->object.view.bytes == p &&
         s->runtime.motion == &enemy->motion.motion && s->runtime.timers == &enemy->timers &&
         r103_arena_em03(entry) && gh_actor_motion_registered_arena_deflect(&s->runtime.motion->b) &&
         !invalid_registered_motion_witness(s) && same_wait_resource(s, entry) &&
         registered_own_motion_resource(s) && positive_hp(p) && word(p + 0x17ac) == half(p + 0x54a) &&
         word(p + 0x17b4) == 12 && p[0x17c3] <= 1 && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) && !word(p + 0x708) &&
         !word(p + 0x70c) && !word(p + 0x730) && !word(p + 0x738) && !enemy->timers.held &&
         !enemy->timers.loose && !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory;
}
static int attached_air_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r103_wave_md1_air_owner(s,p))return 1;
    if (s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        s->runtime.timers == &s->enemy->timers && s->runtime.entry->object.view.bytes == p &&
        gh_opening_escape_resource(&s->runtime.motion->b))
      return !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
             !s->enemy->timers.room_weapon_factory && !invalid_registered_motion_witness(s) &&
             same_wait_resource(s, s->runtime.entry) && registered_own_motion_resource(s);
    const gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=s->runtime.entry;
    if(!enemy||entry!=&enemy->entry||s->runtime.motion!=&enemy->motion.motion||
       s->runtime.timers!=&enemy->timers||entry->object.view.bytes!=p||
       !entry->b.work||entry->b.work->room!=0x101||entry->request.flags!=1||entry->request.appearance||
       !gh_registered_em03_owner361(entry)||!registered_md1_attached(entry,&enemy->timers)||
       invalid_registered_motion_witness(s)||!same_wait_resource(s,entry)||
       !registered_own_motion_resource(s)||entry->resource.file_extent<0x5f0||
       !positive_hp(p)||p[0x17c3]>1||word(p+0x6f0)||word(p+0x700)||word(p+0x704)||
       word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a))return 0;
    return 1;
}

/*20DA18's real EM11 counter restored saved HP; capture the same
 * registered enemy and source archive through the new lift/land C1s. */
static int r605_em11_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r605_em11_resource(&s->runtime.motion->b) &&
         !invalid_registered_motion_witness(s) && registered_own_motion_resource(s) && positive_hp(p) &&
         word(p + 0x17b4) == 10 && word(p + 0x17ac) == half(p + 0x54a) && word(p + 0x17ac) > 0 &&
         word(p + 0x17ac) <= 10 && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8) &&
         !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704);
}
/* 20DA18 retains the interrupted253DE8 ABC C1 after refunding
 * the real Give12.2557F8's dep250 table uses ownA84/A8C, not5D0. */
static int registered_r104_air_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && positive_hp(p) &&
         gh_actor_motion_r104_wall_resource(&s->runtime.motion->b) &&
         s->runtime.motion->b.resource_bytes >= 0xac8 && !invalid_registered_motion_witness(s) &&
         same_wait_resource(s, s->runtime.entry) && registered_own_motion_resource(s) &&
         !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !s->runtime.timers->room_weapon_stage && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !word(p + 0x700) && !word(p + 0x704);
}
static int registered_r104_air_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  if (half(p + 0x2f4) != 0x0901 || p[0x2f6] > 3 || p[0x2f7] || !registered_r104_air_owner(s, p))
    return 0;
  /* Phase 2 still owns the last airborne sample. The new landing
  * call is issued during this phase and is sampled at phase 3. */
  if (p[0x2f6])
    return gh_actor_motion_bound_em00_air_recovery(s->runtime.motion);
  const gh_actor_motion *m = s->runtime.motion;
  const gh_hitarea_object *body = &s->runtime.hitareas->units[0];
  const gh_title_player_view *source = NULL;
  gh_title_player_view *receiver = NULL;
  if (!s->runtime.hitareas->created[0] || body->fallback || !body->bytes || body->size < 0x64 ||
      gh_hitarea_object_actor(body, &receiver) || receiver != &s->runtime.entry->object.view ||
      gh_hitarea_object_last_hit_actor(body, &source) || source != s->player ||
      half(body->bytes + 0x46) != 0x12 || word(body->bytes + 0x4c) != 12 || word(body->bytes + 0x40) ||
      half(body->bytes + 0x44) != 10 || word(body->bytes + 0x60) != 3 || word(p + 0x17b4) != 12 ||
      word(p + 0x17ac) != half(p + 0x54a) || p[0x1867] || p[0x436] || half(p + 0x3ac) != 4 ||
      !bound_recovery_row(s, 0xabc) || !runtime_motion_invocation(s, 0, 5, 2u * p[0x17c3], 1, 0))
    return 0;
  uint16_t count, flags;
  float next;
  const uint8_t *interval = gh_twin_sample_intervals(m, p, 1, &count, &flags);
  return interval && count == 3 && flags == 4 &&
         gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) == 4 &&
         gh_twin_next_cursor(m, &next) && !memcmp(p + 0x430, &next, 4);
}
static int registered_air_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    if(half(p+0x2f4)!=0x0901||p[0x2f6]>3||p[0x2f7]||!positive_hp(p))return 0;
    if(!s->enemy)return transform_air_entry(s,p);
    if(word(p+0x564)==0x250)return registered_r104_air_entry(s,p);
    if (gh_r605_em11_resource(&s->runtime.motion->b)) {
      if (!r605_em11_air_owner(s, p))
        return 0;
      if (p[0x2f6])
        return same_wait_resource(s, s->runtime.entry) && gh_r605_em11_bound_air(s->runtime.motion);
      return !p[0x1867] && half(p + 0x3ac) == 0x20 && completed_registered_motion_call(s, 0, 10, 0) &&
             gh_r605_em11_attack_pair(s->runtime.motion);
    }
    if(word(p+0x564)==0x203){
        if(!attached_air_owner(s,p))return 0;
        if (!p[0x2f6] && gh_opening_escape_resource(&s->runtime.motion->b)) {
          /* 20DCBC has replaced the action, but the issued clip and
            * its last sampled flags survive until the escape binds. */
          const gh_actor_motion *m = s->runtime.motion;
          const unsigned seq = half(p + 0x3ac);
          if (p[0x436] || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
            return 0;
          if (!seq && (bound_recovery_row(s, 0x3cc) || bound_recovery_row(s, 0x648)))
            return completed_interval_sample(m, p, 0);
          if (!seq && bound_recovery_row(s, 0x7cc))
            return completed_interval_sample(m, p, 2);
          return !(seq & ~0x8d0u) &&
                 ((bound_recovery_row(s, 0x6a4) && completed_interval_sample(m, p, 5)) ||
                  (bound_recovery_row(s, 0x6b0) && completed_interval_sample(m, p, 6)));
        }
        if(p[0x2f6])return gh_actor_motion_bound_em00_air_recovery(s->runtime.motion);
        const gh_actor_motion *m=s->runtime.motion;
        float next;
        return word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&!p[0x1867]&&
            !p[0x436]&&half(p+0x3ac)==4&&m->step_dt==1&&
            bound_recovery_row(s,p[0x17c3]?0x5e8:0x5e0)&&
            completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&
            gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
    }
    if(word(p+0x564)==0x227)
        return card_air_owner(s,p)&&(p[0x2f6]?gh_actor_motion_bound_card_air(s->runtime.motion):
            (word(p+0x16d0)==0x04200002u||
             (word(p+0x16d0)==0x24200002u&&registered_r101_reaction_exchange(s,p))||
             (word(p+0x16d0)==0x04200802u&&
              (r102_armed_em27(s->enemy,p)||registered_balcony_unarmed(s,p))))&&
            gh_enemy_em27_fall_recovery_post(s->enemy,s->player));
    if(word(p+0x564)==0x214||word(p+0x564)==0x215){
        if(!arena_twin_air_owner(s,p))return 0;
        const gh_actor_motion *motion=s->runtime.motion;
        if(p[0x2f6])return gh_actor_motion_bound_em00_air_recovery(motion);
        /* 20DB14 preserves the interrupted fall's mirror. 2558E4
         * draws the successor's mirror only after this entry. */
        const int mirror=p[0x17c3];
        return word(p+0x17c4)==UINT32_MAX&&
            !half(p+0x17c8)&&!p[0x1867]&&gh_enemy_em14_triangle_contact(s->enemy,s->player)&&
            ((gh_actor_motion_twin_retake_sample(motion,p,mirror?0x5e8:0x5e0)&&
              completed_registered_motion_call(s,0,5,mirror?2:0))||
             (gh_actor_motion_twin_formation_sample(motion,p)&&completed_registered_motion_call(s,0,5,mirror?2:0))||
             (gh_twin_flank_exit_air(motion,p)&&registered_motion_invocation(s,0,3,0,1,0))||
             (gh_actor_motion_twin_flank_sample(motion,p)&&completed_registered_motion_call(s,0,0,0)));
    }
    if(word(p+0x564)==0x20a){
        if(!arena_md2_air_owner(s,p))return 0;
        if(p[0x2f6])return gh_actor_motion_bound_em00_air_recovery(s->runtime.motion);
        if (s->runtime.entry->b.work->room == 0x100 &&
            (!completed_fall_sample(s->runtime.motion,p) || !gh_enemy_em0a_triangle_take(s->enemy,p)))
          return 0;
        if(s->runtime.entry->b.work->room==0x102)return p[0x17b8]==1&&gate_md2_retake(s,p,4,0);
        return !p[0x17c3]&&p[0x17b8]==1&&word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)&&
            half(p+0x3ac)==4&&bound_recovery_row(s,0xabc)&&completed_registered_motion_call(s,0,5,0);
    }
    return registered_unarmed_em00_choice_owner(s,p)&&
        gh_enemy_entry_model_is_default_counter(s->runtime.motion->b.model)&&
        gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)&&
        s->runtime.motion->b.resource_bytes>=0x5e0&&!word(p+0x6e4)&&!word(p+0x6e8)&&
        !word(p+0x6f0)&&!word(p+0x700)&&!word(p+0x704)&&
        (!p[0x2f6]||gh_actor_motion_bound_em00_air_recovery(s->runtime.motion));
}

static gh_actor_motion_status advance_air_recovery_002557f8(gh_enemy202_move *s,uint8_t *p)
{
    enum {START=6, CHOOSE, OPEN, VOICE, IMPACT, PRESSURE, PRESSURE_VOICE, CACHE_SOURCE,
          JITTER, RISE, FLOOR, CEILING, AIR_SAMPLE, VELOCITY, AIR_ROTATE, AIR_TRANSLATE,
          BODY_GIVE, DUST, LAND_SAMPLE, CHOOSE_AI, LAND_ROTATE, LAND_TRANSLATE, TURN,
          ATTACK, DONE};
    gh_enemy_entry *entry=s->runtime.entry;
    const int devil=!s->enemy;
    gh_actor_motion *motion=s->runtime.motion;
    gh_title_player_view *actor=&entry->object.view;
    const gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    const int arena=entry->request.dependency_kind==0x20a||word(p+0x564)==0x20a;
    const int twin=r103_arena_boss(entry);
    const int card=word(p+0x564)==0x227||
        (entry->request.dependency_kind==0x200&&entry->request.dependency_flags==1);
    const int attached=!devil&&word(p+0x564)==0x203;
    const int wave_md1=attached&&(r103_wave_md1_air_owner(s,p)||gh_opening_escape_resource(&motion->b));
    const int em11 = r605_em11_air_owner(s, p);
    const int r104 = registered_r104_air_owner(s, p);
    if (gh_enemy203_is_r104_entry(&entry->request, work->room) && !r104)
      return stop(s, 0x2557f8, GH_ACTOR_MOTION_UNSUPPORTED);
    const int checked = r104 || em11 || arena || twin || card || devil || attached;
    const unsigned lift_row = em11 ? 0xec4u : devil ? 0x1d10u : (r104 || arena) ? 0xa84u : 0x5d0u;
    const unsigned land_row = em11 ? 0xeccu : (r104 || arena) ? 0xa8cu : 0x5d8u;
    if(devil&&(!transform_air_owner(s,p)||(s->state1_phase>CHOOSE_AI&&
       (!bound_recovery_row(s,0x5d8)||!runtime_motion_invocation(s,0,0,2u*p[0x17c3],1,1)))))
        return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_r605_em11_resource(&motion->b) && s->state1_phase>START &&
       (!em11 || !same_wait_resource(s,entry)))return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(attached&&s->state1_phase>CHOOSE_AI&&!attached_air_owner(s,p))
        return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if((twin||card)&&s->state1_phase>CHOOSE_AI&&(!same_wait_resource(s,entry)||
       !(card?(registered_unarmed16_owner(s,p)||r102_armed_em27(s->enemy,p)||
           registered_balcony_unarmed(s,p)):registered_arena_boss_owner(s,p))||
       invalid_registered_motion_witness(s)))
        return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
    /* A parked direct cue owns the new C1 before the phase byte advances.
     * A parked dust effect owns A8C or 5D8 while that byte is still 2. */
    if(checked&&s->state1_phase>START&&s->state1_phase<=CHOOSE_AI){
        const int landing=s->state1_phase>=DUST;
        const unsigned phase=p[0x2f6];
        if((!devil&&!(r104?registered_r104_air_owner(s,p):em11?r605_em11_air_owner(s,p):attached?attached_air_owner(s,p):card?card_air_owner(s,p):
             twin?arena_twin_air_owner(s,p):arena_md2_air_owner(s,p)))||
           half(p+0x2f4)!=0x0901||p[0x2f7]||
           (s->state1_phase==OPEN?(phase!=0&&phase!=2):
            s->state1_phase<=JITTER?phase!=0:
            s->state1_phase<DUST?(phase!=1&&phase!=2):
            phase!=(s->state1_phase==DUST?2u:3u))||
           (s->state1_phase>OPEN&&(!bound_recovery_row(s,landing?land_row:lift_row)||
            !runtime_motion_invocation(s,0,landing?0:3,p[0x17c3]?2:0,1,1))))
            return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(s->state1_phase==START){
        float xyz[3];
        if(!registered_air_recovery(s,p)||!position(actor,xyz)||!entry->b.init)
            return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r104||em11||twin||card||devil||attached)s->wait_resource=entry->resource.source;
        memcpy(s->reaction_ray_from,actor->alias_f0,sizeof(s->reaction_ray_from));
        memcpy(s->reaction_ray_to,actor->alias_f0,sizeof(s->reaction_ray_to));
        put(p+0x16d0,word(p+0x16d0)|0x1000u);
        switch(p[0x2f6]){
        case 0:
            put(p+0x1710,0);put(p+0x5c4,0x3e6f9db2u);
            s->state1_phase=CHOOSE;break;
        case 1:s->state1_phase=RISE;break;
        case 2:s->state1_phase=OPEN;break;
        case 3:s->state1_phase=LAND_SAMPLE;break;
        }
    }
    if(s->state1_phase==CHOOSE){
        /* 255884 calls 2740D8 before 255894. An attached room
         * pickup occupies the original +6EC and preserves the hand. */
        /* 2740D8 is true for dep203 with all four held slots empty;
         * unlike the attached361 path it consumes the original mirror roll. */
        if((!attached||wave_md1)&&(!card||!r102_armed_em27(s->enemy,p))){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(draw&1u);
        }
        s->state1_phase=OPEN;
    }
    if(s->state1_phase==OPEN){
        const int landing=p[0x2f6]==2;
        const unsigned row=landing?land_row:lift_row;
        gh_actor_motion_call *call=&s->substate67_motion;
        s->reaction_resource_offset=row;
        if(!call->active){
            const uint8_t *pair=motion->b.resource+row;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(pair),word(pair+4),0,landing?0:3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        if(checked&&(!recovery_call_has_row(s,row)||!call->release_previous||call->start_frame_bits||
           call->blend_frames!=(landing?0u:3u)||call->flags!=(p[0x17c3]?2u:0u)||
           call->next.model!=motion->b.model||call->next.work!=work||
           call->next.resource_bytes!=motion->b.resource_bytes||call->next.borrowed_resource_owner||
           call->next.borrowed_resource_entry||call->next.borrowed_resource_handle||
           call->next.borrowed_resource_pools||call->next.borrowed_resource_snapshot_known))
            return stop(s,0x2557f8,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->state1_phase=landing?DUST:VOICE;
    }
    /* EM20 takes 26ED60 directly to the rank timer. Only the two
     * 2559C4 cues are played. Retry must not replay the increment. */
    while(s->state1_phase>=VOICE&&s->state1_phase<=PRESSURE_VOICE){
        const unsigned phase=s->state1_phase;
        if(devil&&phase==PRESSURE){
            const unsigned rank=heat_category(s);
            if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x16ec,rank>=3?300u:150u);put(p+0x16e8,0);put(p+0x16dc,0);
            s->state1_phase=CACHE_SOURCE;
            break;
        }
        const int local=phase==VOICE||phase==PRESSURE_VOICE;
        const int program=local?(int16_t)(word(p+0x424)+(phase==VOICE?4u:0x14u)):
            (phase==IMPACT?0xf6:0xf7);
        const unsigned rank=phase==PRESSURE_VOICE?heat_category(s):0;
        if(phase==PRESSURE_VOICE&&(!rank||rank>5))return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        s->reaction_sound=(gh_motion_sound_request){.model=motion->b.model,
            .actor=actor,.bank=local,.program=program};
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&s->reaction_sound,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++s->state1_phase;
        if(phase==IMPACT){
            const uint32_t pressure=word(p+0x16e8)+999u;
            put(p+0x54c,0x41200000u);put(p+0x16e8,pressure);
            if((int32_t)pressure<=200)s->state1_phase=CACHE_SOURCE;
        }else if(phase==PRESSURE_VOICE){
            put(p+0x16ec,rank>=3?300u:150u);put(p+0x16e8,0);put(p+0x16dc,0);
        }
    }
    if(s->state1_phase==CACHE_SOURCE){
        const gh_title_player_view *source=NULL;
        float target[3];
        if(gh_hitarea_object_last_hit_actor(&s->runtime.hitareas->units[0],&source)||
            (source&&!position(source,target)))return stop(s,0x255a40,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,source?10u:0u);
        if(source)memcpy(p+0x5d0,target,sizeof(target));
        s->state1_phase=JITTER;
    }
    if(s->state1_phase==JITTER){
        gh_game_mt next=entry->b.init->random;
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&next,&draw))return stop(s,0x31d020,GH_ACTOR_MOTION_UNSUPPORTED);
        const float yaw=number(word(p+0x104));
        fenv_t env;
        if(!isfinite(yaw)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x255a84,GH_ACTOR_MOTION_CALLEE);
        float angle=add(yaw,mul(number(gh_frame_jitter_bits_0031d020_word(draw)),number(0x3f060a92)));
        if(fesetenv(&env)||gh_id_angle_reference_001f7d48(angle,&angle))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        entry->b.init->random=next;
        put(p+0x104,bits(angle));p[0x2f6]=1;s->state1_phase=RISE;
    }
    if(s->state1_phase==RISE){
        const float speed=number(word(p+0x5c4));
        fenv_t env;
        if(!isfinite(speed)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x255ac0,GH_ACTOR_MOTION_CALLEE);
        const float y=add(s->reaction_ray_from[1],speed);
        const float next=sub(speed,number(0x3cd4fdf4u));
        if(fesetenv(&env)||!isfinite(y)||!isfinite(next))return stop(s,0x255ac0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x10000u);
        put(actor->alias_f0+4,bits(y));put(p+0x5c4,bits(next));
        s->state1_phase=next<=0?FLOOR:CEILING;
    }
    if(s->state1_phase==FLOOR||s->state1_phase==CEILING){
        int landed=0;
        gh_actor_motion_status status=enemy_vertical_ray(s,p,s->state1_phase==FLOOR,.1f,0x255b6c,&landed);
        if(status)return status;
        if(landed)p[0x2f6]=2;
        s->state1_phase=AIR_SAMPLE;
    }
    if(s->state1_phase==DUST){
        gh_effect_create_call *call=&s->death_effect_create;
        if(!call->active){
            const gh_effect_create_request request={.actor=actor,.bank=0x58,.index=2,.mode=-1,.selector=-1};
            if(devil?gh_effect_create_transform_part0_00306900(call,&request,motion->b.model):
               gh_effect_create_enemy_death_part0_00306900(call,actor,-1))
                return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if((twin||card||devil)&&(call->request.actor!=actor||call->request.bank!=0x58||call->request.index!=2||
           call->request.mode!=-1||call->request.selector!=-1||call->configuration_death_part_zero!=(devil?3:1)))
            return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=motion->b.model;
        gh_effect_status result=gh_game_effect_create_00306528(call,&bindings);
        if(result||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            result==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
        put(p+0x5f0,10);p[0x2f6]=3;s->state1_phase=LAND_SAMPLE;
    }
    if(s->state1_phase==AIR_SAMPLE||s->state1_phase==LAND_SAMPLE){
        const int air=s->state1_phase==AIR_SAMPLE;
        if(!s->runtime.bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        if(air)put_half(p+0x434,half(p+0x434)|8u);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=air?VELOCITY:ended?CHOOSE_AI:LAND_ROTATE;
    }
    if(s->state1_phase==VELOCITY){
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x255c64,GH_ACTOR_MOTION_CALLEE);
        const float delta=mul(rate,number(0xbe23d70au));
        if(fesetenv(&env)||!isfinite(delta))return stop(s,0x255c64,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x338,bits(delta));s->state1_phase=AIR_ROTATE;
    }
    if(s->state1_phase==CHOOSE_AI){
        if(word(p+0x700))return stop(s,0x274e98,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->state1_phase=LAND_ROTATE;
    }
    if(s->state1_phase==AIR_ROTATE||s->state1_phase==LAND_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=s->state1_phase==AIR_ROTATE?AIR_TRANSLATE:LAND_TRANSLATE;
    }
    if(s->state1_phase==AIR_TRANSLATE||s->state1_phase==LAND_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=s->state1_phase==AIR_TRANSLATE?BODY_GIVE:TURN;
    }
    if(s->state1_phase==BODY_GIVE){
        gh_actor_motion_status status=body_give_00262750(s,p,4);
        if(status)return status;
        s->state1_phase=DONE;
    }
    if(s->state1_phase==TURN){
        gh_actor_motion_status status=turn_formation_target_002a7498(s,p,s->player);
        if(status)return status;
        const uint32_t turns=word(p+0x5f0);
        if(turns)put(p+0x5f0,turns-1);
        s->state1_phase=turns?DONE:ATTACK;
    }
    if(s->state1_phase==ATTACK){
        if(word(p+0x700))return stop(s,0x274e98,GH_ACTOR_MOTION_UNSUPPORTED);
        int chosen;
        gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&chosen):
            attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->state1_phase=DONE;
    }
    if(!s->substate67_stage)s->substate67_stage=5;
    return advance_state0_tail(s,p);
}

/* Original 255EB0, selector 0A at 3BF788. Keep the calls, speed and
 * landing choices separate even when two leaves bind identical rows. */
static gh_actor_motion_status advance_om307_fall_00255eb0(gh_enemy202_move *s,uint8_t *p)
{
    enum { START=6, CHOOSE, OPEN, VOICE, CACHE_SOURCE, TURN, PHYSICS, FLOOR,
           CEILING, SAMPLE, ROTATE, TRANSLATE, DONE, TURN_APPLY, PRE_CUE, LANDING };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=s->runtime.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    uint32_t pc=0;
    gh_enemy_prop_fall plan;
    if(!prop_fall_binding(s,p,&plan))
        return stop(s,0x255eb0,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d0,word(p+0x16d0)|0x10000u);
    if(s->state1_phase==START){
        if(p[0x2f5]!=0x0a||p[0x2f6]>3||p[0x2f7]||
           !position(actor,s->terrain_start))
            return stop(s,0x255eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(s->reaction_ray_from,actor->alias_f0,sizeof(s->reaction_ray_from));
        memcpy(s->reaction_ray_to,actor->alias_f0,sizeof(s->reaction_ray_to));
        if(p[0x2f6]==0){
            /* A held-object 255F40 arm remains an honest independent frontier. */
            if(word(p+0x6ec))return stop(s,0x255f40,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x1710,0);put(p+0x5c4,0xbec7ae15u);
            s->state1_phase=CHOOSE;
        }else if(p[0x2f6]==2){
            put(p+0x1710,0);put(p+0x5c4,0x3e1fbe77u);
            if (plan.speed_pc == 0x2563e0 && (word((const uint8_t *)work + 0x59c) & 0xc000u) &&
                half((const uint8_t *)work + 0x5b0) == 0x45)
              put(p + 0x5c4, 0x3ddfa440u);
            const int boost = plan.speed_pc == 0x2563cc;
            if (boost || (plan.speed_pc != 0x256454 && !enemy->entry.b.init->heat[0x10])) {
              fenv_t env;
              if (!set_round(&env, FE_TOWARDZERO))
                return stop(s, plan.speed_pc, GH_ACTOR_MOTION_CALLEE);
              const float speed = mul(number(word(p + 0x5c4)), number(boost ? 0x3f8ccccdu : 0x3f4ccccdu));
              if (fesetenv(&env))
                return stop(s, plan.speed_pc, GH_ACTOR_MOTION_CALLEE);
              put(p + 0x5c4, bits(speed));
            }
            s->substate67_motion=(gh_actor_motion_call){0};
            s->state1_phase=OPEN;
        }else s->state1_phase=TURN;
    }
    if(s->state1_phase==CHOOSE){
        /* 2740D8 returns one for unarmed dep0203; nonempty slots return zero. */
        if(!word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x700)&&!word(p+0x704)){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(draw&1u);
        }
        s->substate67_motion=(gh_actor_motion_call){0};
        s->state1_phase = plan.first_pc == 0x25604c ? PRE_CUE : OPEN;
    }
    if (s->state1_phase == PRE_CUE) {
      if (!motion->b.sound)
        return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
      s->reaction_sound = (gh_motion_sound_request){
          .model = motion->b.model, .actor = actor, .bank = 1, .program = (int16_t)(half(p + 0x424) + 23u)};
      uint32_t handle;
      const gh_actor_motion_status status =
          motion->b.sound(motion->b.sound_context, &s->reaction_sound, &handle, &pc);
      if (status)
        return stop(s, pc ? pc : 0x2cba48, status);
      s->state1_phase = OPEN;
    }
    if(s->state1_phase==OPEN){
        const unsigned row=p[0x2f6]==2?plan.second:plan.first;
        const gh_object_view *resource=&enemy->entry.resource;
        if(resource->kind!=0x202||!resource->bytes||!resource->file_extent_known||
           resource->file_extent<row+8||resource->file_extent>resource->size||
           motion->b.resource!=resource->bytes)
            return stop(s,0x255eb0,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        s->reaction_resource_offset=row;
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,p[0x2f6]==2?0:3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(p[0x2f6]==2){p[0x2f6]=3;s->state1_phase=TURN;}
        else s->state1_phase=VOICE;
    }
    if(s->state1_phase==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        s->reaction_sound=(gh_motion_sound_request){.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,
            &s->reaction_sound,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=CACHE_SOURCE;
    }
    if(s->state1_phase==CACHE_SOURCE){
        const gh_title_player_view *source=NULL;
        const gh_hitarea_object *body=&enemy->hitareas.units[0];
        float target[3];
        const gh_enemy_paid_contact *contact = &s->damage.paid_contact;
        int has_source;
        if (contact->complete) {
          if (contact->owner != &enemy->entry || contact->actor_bytes != p ||
              !contact->source_position_valid || contact->handle != enemy->entry.handle ||
              !gh_enemy_retains_take(enemy, p, contact->effect, contact->effective_power))
            return stop(s, 0x2561a0, GH_ACTOR_MOTION_UNSUPPORTED);
          memcpy(target, contact->source_xyz, sizeof(target));
          has_source = 1;
        } else {
          if (gh_hitarea_object_last_hit_actor(body, &source) || (source && !position(source, target)))
            return stop(s, 0x2561a0, GH_ACTOR_MOTION_UNSUPPORTED);
          has_source = source != NULL;
        }
        /* Only 5D0/5F0 survive into the following ten turns. */
        put(p + 0x5f0, has_source ? 10u : 0u);
        if (has_source)
          memcpy(p + 0x5d0, target, sizeof(target));
        put(p+0x5f4,0);p[0x2f6]=1;s->state1_phase=TURN;
    }
    if(s->state1_phase==TURN){
        const uint32_t turns=word(p+0x5f0);
        if(turns){
            /* 256200/25658C commits the countdown before 2A7498. */
            put(p+0x5f0,turns-1);
            s->state1_phase=TURN_APPLY;
        }else s->state1_phase=PHYSICS;
    }
    if(s->state1_phase==TURN_APPLY){
            float from[3],target[3],turn;
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float frame_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!position(actor,from)||!isfinite(rate)||!isfinite(frame_rate)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(target,p+0x5d0,sizeof(target));
            const float cap=mul(mul(rate,number(0x3ec90fdb)),frame_rate);
            const gh_player_target_status result=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,target,yaw,cap,&turn,&pc);
            float next=result?0:add(yaw,turn);
            if(fesetenv(&env)||result)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
        s->state1_phase=PHYSICS;
    }
    if(s->state1_phase==PHYSICS){
        if(p[0x2f6]==3&&!(half(p+0x3ac)&4u))s->state1_phase=SAMPLE;
        else{
            const float speed=number(word(p+0x5c4)),rate=number(word(p+0x5a8));
            float position_now[3];fenv_t env;
            if(!position(actor,position_now)||!isfinite(speed)||!isfinite(rate)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x256224,GH_ACTOR_MOTION_UNSUPPORTED);
            const float y=add(position_now[1],mul(speed,rate));
            const uint32_t gravity=p[0x2f6]==3&&speed<=0?0x3bff9725u:0x3c54fdf4u;
            const float next=sub(speed,mul(rate,number(gravity)));
            if(fesetenv(&env)||!isfinite(y)||!isfinite(next))
                return stop(s,0x256224,GH_ACTOR_MOTION_UNSUPPORTED);
            put(actor->alias_f0+4,bits(y));put(p+0x5c4,bits(next));
            s->state1_phase=p[0x2f6]==1||next<=0?FLOOR:CEILING;
        }
    }
    if(s->state1_phase==FLOOR||s->state1_phase==CEILING){
        int landed=0;
        gh_actor_motion_status status=enemy_vertical_ray(s,p,s->state1_phase==FLOOR,.01f,0x2562d0,&landed);
        if(status)return status;
        s->state1_phase=SAMPLE;
        if(landed){
            if(p[0x2f6]==1)put(p+0x5f4,word(p+0x5f4)|2u);
            else{
                enemy_decision(p,1,8,0);p[0x2f6]=2;
                s->state1_phase=LANDING;
            }
        }
    }
    if (s->state1_phase == LANDING) {
      /* 256708 consumes the rank draw even on a lethal hit. Neither
         * the collision ray nor the draw repeats after a sampling yield. */
      unsigned phase;
      const unsigned rank = plan.landing_pc == 0x256708 ? heat_category(s) : 0;
      if (!gh_enemy_prop_landing_phase(plan.landing_pc, rank, (int16_t)half(p + 0x54a),
                                       number(word(p + 0x17cc)), &enemy->entry.b.init->random, &phase))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      p[0x2f6] = (uint8_t)phase;
      s->state1_phase = SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x434,half(p+0x434)|8u);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status){
#ifdef GH_NATIVE_STARTUP_QA
            const gh_actor_model *model=motion->b.model;
            const uintptr_t base=(uintptr_t)motion->b.resource;
            const uintptr_t md=model?(uintptr_t)model->script.bytes:0;
            const int md_in_resource=base&&md>=base&&
                md-base<=motion->b.resource_bytes&&model&&
                model->script.size<=motion->b.resource_bytes-(md-base);
            /* Read-only caller snapshot: keep the approved sampling library,
             * its cursor, original 434 bit 8 and every guest field intact. */
            fprintf(stderr,"QA_R100_A01_SAMPLE_STOP {\"pc\":\"%08X\",\"status\":%u,"
                "\"move_cursor\":%u,\"motion_frontier\":\"%08X\",\"motion_detail\":%u,"
                "\"motion_stage\":%u,\"step_stage\":%u,\"sequence_stage\":%u,"
                "\"sequence_index\":%u,\"sequence_pending\":%u,\"bound\":%u,\"complete\":%u,"
                "\"state\":%u,\"phase\":%u,\"variant\":%u,\"motion_flags\":%u,"
                "\"flags434\":%u,\"flags3ac\":%u,\"mirror17c3\":%u,"
                "\"rate_bits\":%u,\"step_rate_bits\":%u,\"work_phase569\":%u,"
                "\"frame430_bits\":%u,\"remaining438_bits\":%u,\"duration43c_bits\":%u,"
                "\"speed440_bits\":%u,\"speed444_bits\":%u,\"blend27c_bits\":%u,"
                "\"step_dt_bits\":%u,\"step_ratio_bits\":%u,\"start_frame_bits\":%u,"
                "\"blend_frames\":%u,\"resource_row\":%u,\"mtb_offset\":%zu,"
                "\"mtb_size\":%zu,\"mtb_frames\":%u,\"mtb_tracks\":%u,\"mtb_flags\":%u,"
                "\"sequence_offset\":%zu,\"sequence_valid\":%u,"
                "\"resource_matches_owner\":%u,\"mtb_matches_resource\":%u,"
                "\"model_present\":%u,\"model_native_identity\":%u,\"model_root_matches_owner\":%u,"
                "\"model_root_size\":%zu,\"model_kind\":%u,\"model_vtable\":%u,"
                "\"model_ready\":%u,\"model_parts_ready\":%u,\"model_part_count\":%u,"
                "\"model_frontier\":%u,\"model_detail_part_index\":%u,"
                "\"model_md_in_resource\":%u,\"model_md_offset\":%zu,\"model_md_size\":%zu}\n",
                pc,(unsigned)status,s->state1_phase,motion->frontier,motion->detail,
                motion->stage,motion->step_stage,motion->sequence_stage,
                motion->sequence_index,motion->sequence_pending,motion->bound,motion->complete,
                half(p+0x2f4),p[0x2f6],p[0x2f7],motion->flags,
                half(p+0x434),half(p+0x3ac),p[0x17c3],
                bits(*enemy->b.canonical_rate),motion->step_rate_bits,
                motion->b.work?motion->b.work->phase569:0,
                word(p+0x430),word(p+0x438),word(p+0x43c),word(p+0x440),word(p+0x444),word(p+0x27c),
                bits(motion->step_dt),bits(motion->step_ratio),motion->start_frame_bits,
                motion->blend_frames,s->reaction_resource_offset,motion->motion.offset,
                motion->motion.size,motion->motion.frames,motion->motion.count,motion->motion.flags,
                motion->sequence_offset,motion->sequence_valid,
                motion->b.resource==s->runtime.entry->resource.bytes,
                motion->motion.bytes==motion->b.resource,model!=NULL,
                model&&model->native_identity==model,model&&model->root.bytes==p,
                model?model->root.size:0,
                model&&model->root.bytes&&model->root.size>=0x300?half(model->root.bytes+0x2fe):0,
                model?model->root.original_vtable214:0,model?model->ready:0,
                model?model->parts_ready:0,model?model->part_count:0,
                model?model->frontier:0,model?model->detail:0,
                md_in_resource,md_in_resource?(size_t)(md-base):0,model?model->script.size:0);
#endif
            return stop(s,pc?pc:0x157c18,status);
        }
        if(p[0x2f5]==0x0a&&p[0x2f6]==1&&ended)put(p+0x5f4,word(p+0x5f4)|1u);
        s->state1_phase=ROTATE;
    }
    if(s->state1_phase==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE;
    }
    if(s->state1_phase==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f5]==0x0a&&p[0x2f6]==1&&word(p+0x5f4)==3)p[0x2f6]=2;
        s->state1_phase=DONE;
    }
    if(!s->substate67_stage)s->substate67_stage=5;
    return advance_state0_tail(s,p);
}

static int registered_devil_wait(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!gh_enemy_entry_has_registered_transform_resource(entry)||!registered_motion(&s->runtime)||
       !s->runtime.bindings->canonical_rate||motion->b.model->motion_owner!=motion||
       motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
       motion->b.borrowed_resource_snapshot_known||motion->b.resource_bytes!=entry->resource.file_extent||
       entry->resource.file_extent<0x1d50||
       word(p+0x1644)!=entry->request.flags||entry->request.appearance||p[0x1650]||
       entry->request.entry_number!=0xff||entry->request.dependency_flags||
       word(p+0x564)!=entry->request.dependency_kind||half(p+0x2fe)!=0x220||half(p+0x640)!=0xff)return 0;
    const int alternate=entry->request.flags==0x01000000u;
    const int initializer=alternate||entry->request.flags==0x02000000u;
    /* 253DE8/274FE8 can select0E01 after either ordinary or critical
     * paid knockdown. 257E90 then readsSEQ200, not placement flags.
     * An unbound initializer still needs its original constructor domain. */
    const unsigned paid = word(p + 0x17b4);
    const int landed_knockdown = registered_devil_reaction_owner(s, p) && !p[0x2f6] && !p[0x2f7] &&
                                 half(p + 0x2f4) == 0x0e01 && positive_hp(p) &&
                                 (paid == 12 || paid == 24) && gh_enemy_paid_hit(p, paid) &&
                                 gh_actor_motion_bound_transform_fall(motion) && half(p + 0x3ac) == 0x218 &&
                                 completed_fall_sample(motion, p);
    const int issued_wait = registered_devil_reaction_owner(s, p) && positive_hp(p) &&
                            (paid == 12 || paid == 24) && gh_enemy_paid_hit(p, paid) &&
                            gh_actor_motion_bound_transform_wait(motion);
    /* A retained257E90 cursor can be between release and the new bind.
     * The epoch/caller checks immediately below still authenticate it. */
    const int retained_wait =
        s->wait_resource.owner && s->pending_ai_pc == 0x257e90 && s->state1_phase >= 6;
    if (!initializer && !landed_knockdown && !issued_wait && !retained_wait &&
        (!positive_hp(p) || paid != 80))
      return 0;
    if(s->wait_resource.owner){
        const gh_object_source_witness *current=&entry->resource.source;
        if((s->state1_phase<=5&&half(p+0x2f4)!=0x0e01)||
           (s->state1_phase>=6&&s->pending_ai_pc!=0x257e90)||
           (s->substate67_motion.active&&s->substate67_motion.current!=motion))return 0;
        return current->owner==s->wait_resource.owner&&current->owner_identity==s->wait_resource.owner_identity&&
            current->generation==s->wait_resource.generation&&current->kind==s->wait_resource.kind&&
            current->bytes==s->wait_resource.bytes&&current->size==s->wait_resource.size;
    }
    if(half(p+0x2f4)!=0x0e01||p[0x2f7]||p[0x2f6]>3)return 0;
    /* 27518C can reach 0E01 with the recovery C1 still bound. Only
     * the constructor path can enter without an original invocation. */
    if(!p[0x2f6]&&positive_hp(p)&&word(p+0x17b4)==80&&
       (gh_actor_motion_bound_transform_wall(motion,1)||
        gh_actor_motion_bound_transform_recoil(motion,1)))return 1;
    /* 253DE8 may finish 5E0 without the 259A88 flip. 257E90 consumes
     * its final combined 208/10 window before selecting the wait row. */
    if(landed_knockdown)return 1;
    if(!initializer)return gh_actor_motion_bound_transform_wait(motion);
    /* The tested phase-zero entry was bound by this child's own initializer.
     * The initializer has no C1 invocation; 257E90 must still rebind the row. */
    if(p[0x2f6])return 1;
    return alternate?(!(half(p+0x3ac)&0x200u)&&bound_recovery_row(s,0x1cf0)):
        ((half(p+0x3ac)&0x200u)&&bound_recovery_row(s,0x1ce8));
}

/* MIT 257E90, reached through the 3BF738 phase-0E direct descriptor.
 * The pending original bind, MT draws, sample and root calls resume separately. */
static gh_actor_motion_status advance_devil_wait_00257e90(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=6, BIND, DRAW, SAMPLE, CHOOSE, SOUND, ROTATE, TRANSLATE, FADE };
    gh_enemy_entry *entry=s->runtime.entry;
    gh_actor_motion *motion=s->runtime.motion;
    gh_actor_motion_call *call=&s->substate67_motion;
    const gh_enemy_actor_bindings *bindings=s->runtime.bindings;
    const gh_object_view *res=&entry->resource;
    uint32_t pc=0;
    if(s->state1_phase==ENTER){
        const unsigned step=p[0x2f6];
        if(step>3)return stop(s,0x257e90,GH_ACTOR_MOTION_UNSUPPORTED);
        if(step&1u){
            const size_t row=step==1?0x1ce8:0x1d40;
            if(bound_recovery_row(s,row))s->reaction_resource_offset=(uint16_t)row;
            else if(bound_recovery_row(s,row+8))s->reaction_resource_offset=(uint16_t)(row+8);
            else return stop(s,0x257e90,GH_ACTOR_MOTION_UNSUPPORTED);
            s->state1_phase=SAMPLE;
        }else{
            s->reaction_resource_offset=(uint16_t)((step?0x1d40:0x1ce8)+((half(p+0x3ac)&0x200u)?0:8));
            call->flags=p[0x17c3]?2:0;
            s->state1_phase=BIND;
        }
    }
    if(s->state1_phase==BIND){
        if(!call->active){
            gh_actor_motion_bindings b=motion->b;
            b.effect=bindings->effect;b.context=bindings->effect_context;
            const uint8_t *row=res->bytes+s->reaction_resource_offset;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&b,word(row),word(row+4),0,3,call->flags,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!p[0x2f6])s->state1_phase=DRAW;
        else{++p[0x2f6];s->state1_phase=SAMPLE;}
    }
    if(s->state1_phase==DRAW){
        gh_game_mt next=entry->b.init->random;
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&next,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t timer=5;
        if(!(draw&1u)){
            if(gh_game_mt_next_0030f348(&next,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            timer=draw%90u+30u;
        }
        entry->b.init->random=next;
        put(p+0x5f0,timer);++p[0x2f6];s->state1_phase=SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        const gh_actor_motion_invocation *bound=&motion->original_call;
        if(!bound_recovery_row(s,s->reaction_resource_offset)||!bound->complete||!bound->release_previous||
           bound->model!=motion->b.model||bound->work!=entry->b.work||bound->resource!=res->bytes||
           bound->resource_bytes!=res->file_extent||bound->motion_offset!=motion->motion.offset||
           bound->candidate_offset!=motion->sequence_offset||bound->start_frame_bits||
           bound->blend_frames!=3||bound->flags!=motion->flags)
            return stop(s,0x257e90,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended=0;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=ROTATE;
        if(p[0x2f6]==1){
            const int32_t timer=(int32_t)word(p+0x5f0);
            if(timer>0)put(p+0x5f0,(uint32_t)(timer-1));
            else p[0x2f6]=2;
        }else if(ended)s->state1_phase=CHOOSE;
    }
    if(s->state1_phase==CHOOSE){
        if(number(word(p+0x17cc))>0){
            s->reaction_sound=(gh_motion_sound_request){.model=motion->b.model,.actor=&entry->object.view,.bank=0,.program=0x8c};
            s->state1_phase=SOUND;
        }else{
            const unsigned room=entry->b.work->room;
            if((room==0x200||room==0x204)&&!word(p+0x738)&&!(number(word(p+0x16c0))>0))
                return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_actor_motion_status status=choose_devil_002705d8(s,p);
            if(status)return status;
            s->state1_phase=ROTATE;
        }
    }
    if(s->state1_phase==SOUND){
        uint32_t handle;
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&s->reaction_sound,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        enemy_decision(p,1,0x0f,0); /* 270C78: registered 220 takes the ordinary case. */
        s->state1_phase=ROTATE;
    }
    if(s->state1_phase==ROTATE){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE;
    }
    if(s->state1_phase==TRANSLATE){
        if(gh_player_root_translation_0014f928(&entry->object.view,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;s->state1_phase=FADE;
    }
    const gh_actor_motion_status status=advance_fade_opacity(s,p,0);
    return status?status:advance_after_mode_handler(s,p);
}

/* 431244 -> 20B778 selects this flinch even at zero HP. The landed
 * MD2 keeps the 200 side of 259630, with its own new mirror draw. */
#include "game_enemy_move_r702_corpse19.inc"
static int arena_landed_wave(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r702_corpse19_landed(s,p))return 1;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    if(!s->enemy||entry!=&s->enemy->entry||entry->object.view.bytes!=p||
       s->runtime.hitareas!=&s->enemy->hitareas||
       m!=&s->enemy->motion.motion||m->b.model!=&entry->initialize.model.model)return 0;
    const int side=entry->request.appearance==6&&entry->b.work&&entry->b.work->room==0x101&&
        p[0x1650]==6&&gh_actor_motion_registered_md0_wave_counter(&m->b);
    const size_t row=side?0x608:0xb1c;
    const int spent = !side && gh_actor_motion_md2_landed_hit(&m->b);
    if((!side&&((!spent&&!r103_arena_em0a(entry))||
       !gh_effect_registered_em0a_charge_owner(m->b.model,&entry->object.view)))||
       m->b.model->motion_owner!=m||m->b.work!=entry->b.work||
       m->b.resource!=entry->resource.bytes||m->b.resource_bytes!=entry->resource.file_extent||
       m->b.resource_bytes<(side?0x610u:0xb4cu)||m->b.borrowed_resource_snapshot_known||
       invalid_registered_motion_witness(s)||half(p+0x54a)||word(p+0x17ac)||(!spent&&word(p+0x17b4)!=5)||
       half(p+0x2f4)!=0x1301||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||
       word(p+0x6ec)||word(p+0x6f0)||word(p+0x700)||word(p+0x704))return 0;
    if (spent && !p[0x2f6] && s->state1_phase <= 6 && s->damage.effect != 0x2a)
      return s->damage.phase == 12 && s->damage.reacted &&
             gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x1301);
    if(!p[0x2f6]&&s->state1_phase<=6)return side?gh_enemy_md0_exhaustion_reaction(s->enemy,s->player):
        gh_enemy_md2_landed_wave(s->enemy,s->player);
    if(s->state1_phase==7){
        const gh_actor_motion_call *call=&s->substate67_motion;
        if(s->reaction_resource_offset!=row)return 0;
        return !call->active||(recovery_call_has_row(s,row)&&call->next.model==m->b.model&&
            call->next.work==entry->b.work&&call->next.resource_bytes==m->b.resource_bytes&&
            !call->start_frame_bits&&call->blend_frames==3&&call->flags==2u*p[0x17c3]&&call->release_previous);
    }
    return completed_registered_motion_call(s,0,3,2u*p[0x17c3])&&bound_recovery_row(s,row);
}

static gh_actor_motion_status advance_landed_wave_00259548(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=6, BIND, VOICE, DISABLE, SAMPLE, FINISH, TAIL };
    gh_actor_motion *m=s->runtime.motion;
    gh_title_player_view *actor=&s->enemy->entry.object.view;
    uint32_t pc=0;
    if(s->state1_phase<TAIL&&!arena_landed_wave(s,p))return stop(s,0x259548,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->state1_phase==ENTER){
        if(!p[0x2f6]){
          const int corpse = r702_corpse19_landed(s, p);
          /*446F50[224-209] ->274108 returns0: the real EM24 keeps
             * its current mirror. Do not consume the MD0/MD2 mirror draw. */
          if (!corpse) {
            uint32_t draw;
            if (gh_game_mt_next_0030f348(&s->enemy->entry.b.init->random, &draw))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3] = (uint8_t)(draw & 1);
          }
            /* 2595E8 defaults to 608/60C for the MD0 SEQ200 landing.
             * 259630 selects B1C/B20 for the MD2 instead. */
            /*442E30[224-205] ->25973C: original EM24 pair. */
            s->reaction_resource_offset=corpse?((half(p+0x3ac)&0x200u)?0x1798:0x17a0):
                word(p+0x564)==0x200?0x608:0xb1c;
            s->state1_phase=BIND;
        }else s->state1_phase=DISABLE;
    }
    if(s->state1_phase==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const uint8_t *row=m->b.resource+s->reaction_resource_offset;
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,m,&m->b,word(row),word(row+4),0,3,2u*p[0x17c3],1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x1866];
        s->state1_phase=VOICE;
    }
    if(s->state1_phase==VOICE){
        if(!m->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=m->b.model,.actor=actor,.bank=1,.program=(int16_t)word(p+0x424)};
        uint32_t handle;
        const gh_actor_motion_status status=m->b.sound(m->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        p[0x2f6]=1;
        s->state1_phase=DISABLE;
    }
    if(s->state1_phase==DISABLE){
        if(!s->enemy->b.solids||gh_collision_solid_set_enabled_001351d8(s->enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        int ended;
        put_half(p+0x434,half(p+0x434)|8u);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=ended?FINISH:TAIL;
    }
    if(s->state1_phase==FINISH){
        if(word(p+0x1644)&0x800000u)enemy_decision(p,2,3,0);
        else{
          /* 259A48, like 25BF20, ignores the transform result. */
          int selected;
          const gh_actor_motion_status status = registered_transform(s, p, 0x01000000, &selected);
          if (status)
            return status;
          s->pending_transform_resource = 0;
          s->transform_submit_stage = 0;
          enemy_decision(p, 2, 2, 0);
        }
        s->state1_phase=TAIL;
    }
    return state1_recoil_tail(s,p);
}

#include "game_actor_motion_late_take.h"
/* 3BF808 dispatches the last boss to the 1A reaction. R801 reads HP
 * directly, so its event task can take over before the clip finishes. */
static int r801_lethal_reaction(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_actor*e=s->enemy;
 const gh_actor_motion*m=s->runtime.motion;
 if(!e||s->runtime.entry!=&e->entry||m!=&e->motion.motion||s->runtime.timers!=&e->timers||
    e->entry.object.view.bytes!=p||!e->b.canonical_rate||!gh_r801_wait_binding(&m->b)||
    half(p+0x2f4)!=0x1a01||half(p+0x54a)||p[0x17c3]>1||p[0x2f7]>1||
    !word(p+0x17ac)||word(p+0x17ac)>3||word(p+0x17b4)!=3)return 0;
 if(!p[0x2f6])return gh_late_square_post(m);
 return p[0x2f6]==1&&completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
    bound_recovery_row(s,0x3dec+8u*p[0x2f7]);
}

static gh_actor_motion_status advance_r801_reaction_0025b5a8(gh_enemy202_move*s,uint8_t*p)
{
 gh_actor_motion*m=s->runtime.motion;
 gh_game_init_state *init=s->runtime.entry->b.init;
 uint32_t pc=0;
 if(s->state1_phase==6){
  if(p[0x2f6])s->state1_phase=8;
  else{
   uint32_t draw;
   if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   p[0x2f7]=(uint8_t)(draw&1u);
   s->reaction_resource_offset=0x3dec+8u*p[0x2f7];
   put(p+0x16d0,word(p+0x16d0)&~0x01000000u);
   s->state1_phase=7;
  }
 }
 if(s->state1_phase==7){
  gh_actor_motion_call*c=&s->substate67_motion;
  const size_t row=s->reaction_resource_offset;
  if(row+8>m->b.resource_bytes)return stop(s,0x25b614,GH_ACTOR_MOTION_BOUNDS);
  if(!c->active){
   gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
      word(m->b.resource+row),word(m->b.resource+row+4),0,2,(uint16_t)(2u*p[0x17c3]),1);
   if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);
  }
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(c);
  if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);
  s->state1_phase=11;
 }
 if(s->state1_phase==11){
  if(word(p+0x748))return stop(s,0x2814e8,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x2833c0,GH_ACTOR_MOTION_UNSUPPORTED);
  p[0x2f6]=1;s->state1_phase=8;
 }
 if(s->state1_phase==8){
  int ended;
  gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*s->runtime.bindings->canonical_rate,
     GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status)return stop(s,pc?pc:0x157c18,status);
  s->state1_phase=ended?9:10;
 }
 if(s->state1_phase==9){
  int triggered;
  gh_actor_motion_status status=gh_enemy_recovery_0026f120(&s->recovery,&s->runtime.entry->object.view,
    m->b.model,m->b.sound,m->b.sound_context,&init->random,&triggered,&pc);
  if(status)return stop(s,pc?pc:0x26f120,status);
  if(number(word(p+0x17cc))>0)enemy_decision(p,1,0x0f,0);
  else enemy_decision(p,0,(word(p+0x16d0)&0x01000000u)?0xa5:0xa1,0);
  s->state1_phase=10;
 }
 return state1_recoil_tail(s,p);
}

/* Native25B6E8 variant0: no variant-selection MT and no26F120 call.
 * Direction only selects variants2..5; the fixed0 arm owns3DC4. */
static int r801_arm_recoil_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *e = s->enemy;
  const gh_actor_motion *m = s->runtime.motion;
  if (!e || s->runtime.entry != &e->entry || m != &e->motion.motion || s->runtime.timers != &e->timers ||
      s->runtime.hitareas != &e->hitareas || e->entry.object.view.bytes != p || !s->runtime.bindings ||
      !s->runtime.bindings->canonical_rate || !gh_r801_arm_recoil_paid(&m->b) ||
      !same_wait_resource(s, &e->entry) || e->timers.held || e->timers.loose ||
      e->timers.room_weapon_handle || e->timers.room_weapon_factory || e->timers.room_weapon_stage)
    return 0;
  const uint32_t state = word(p + 0x2f4);
  if (s->state1_phase == 67 && (state == 0xa100u || state == 0xa500u || state == 0x2a500u))
    return gh_actor_motion_bound_r801_arm_recoil(m);
  if (half(p + 0x2f4) != 0x1b01 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->state1_phase == 60 && c->active && !c->complete)
    return s->reaction_resource_offset == 0x3dc4 &&
           gh_actor_motion_matches_pending_enemy_call(&e->entry, c, m, 0x3dc4, 0x3dc8, 0, 2, 2u * p[0x17c3],
                                                      1);
  if (p[0x2f6] || s->state1_phase >= 60)
    return gh_actor_motion_bound_r801_arm_recoil(m);
  return gh_late_square_post(m);
}
static gh_actor_motion_status advance_r801_arm_recoil_0025b6e8(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 60, CHILD748, CHILD74C, CHILD750, SAMPLE, CHOOSE, TIMER, BODY };
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r801_arm_recoil_owner(s, p))
    return stop(s, 0x25b6e8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->state1_phase == 6) {
    if (!p[0x2f6]) {
      s->reaction_resource_offset = 0x3dc4;
      s->wait_resource = s->runtime.entry->resource.source;
      s->state1_phase = BIND;
    } else
      s->state1_phase = SAMPLE;
  }
  if (s->state1_phase == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      gh_actor_motion_status x = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + 0x3dc4), word(m->b.resource + 0x3dc8), 0, 2, 2u * p[0x17c3], 1);
      if (x)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    }
    gh_actor_motion_status x = gh_actor_motion_call_step_002a8578(c);
    if (x)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    s->state1_phase = CHILD748;
  }
  if (s->state1_phase == CHILD748) {
    if (word(p + 0x748))
      return stop(s, 0x281458, GH_ACTOR_MOTION_UNSUPPORTED);
    s->state1_phase = CHILD74C;
  }
  if (s->state1_phase == CHILD74C) {
    if (word(p + 0x74c))
      return stop(s, 0x283360, GH_ACTOR_MOTION_UNSUPPORTED);
    s->state1_phase = CHILD750;
  }
  if (s->state1_phase == CHILD750) {
    if (word(p + 0x750))
      return stop(s, 0x283170, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x2f6] = 1;
    s->state1_phase = SAMPLE;
  }
  if (s->state1_phase == SAMPLE) {
    if (!gh_actor_motion_bound_r801_arm_recoil(m))
      return stop(s, 0x25b950, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status x = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    s->state1_phase = ended ? CHOOSE : TIMER;
  }
  if (s->state1_phase == CHOOSE) {
    gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
    s->state1_phase = TIMER;
  }
  if (s->state1_phase == TIMER) {
    const float timer = number(word(p + 0x176c));
    if (!isfinite(timer))
      return stop(s, 0x25b9a4, GH_ACTOR_MOTION_UNSUPPORTED);
    /*25B9A4 is a test only: A5 decrements176C in its own Move. */
    if (timer <= 0) {
      enemy_decision(p, 0, 0xa5, 0);
      p[0x2f6] = 2;
    }
    s->state1_phase = BODY;
  }
  return state1_recoil_tail(s, p);
}

static gh_actor_motion_status advance_state1_0024c0f0(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    const uint32_t dependency=word(p+0x564);
    if(((dependency==0x276&&work->room==0x700)||(dependency==0x275&&work->room==0x401))&&half(p+0x2f4)==0x1901)
        return advance_r700_native19_0025b158(s,p);
    /* An old R102 placement gate must not mask a rejected issued Square
     * certificate. Only the new phase-zero Give7/0101 entry is affected. */
    const gh_hitarea_object *body=s->runtime.hitareas?&s->runtime.hitareas->units[0]:NULL;
    const int square=!s->state1_phase&&s->enemy&&dependency==0x20a&&half(p+0x2f4)==0x0101&&!p[0x2f6]&&
        body&&body->bytes&&body->size>=0x48&&half(body->bytes+0x46)==7;
    if(square&&!registered_md2_square_front(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->enemy&&s->wait_resource.owner&&s->pending_ai_pc==0x2580b8&&r103_arena_boss(entry)){
        const gh_object_source_witness *a=&s->wait_resource,*b=&entry->resource.source;
        if(!registered_boss_stun_owner(s,p)||a->owner!=b->owner||a->owner_identity!=b->owner_identity||
           a->generation!=b->generation||a->bytes!=b->bytes||a->size!=b->size||a->kind!=b->kind)
            return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(s->enemy&&s->wait_resource.owner&&entry->request.dependency_kind==0x20a){
        const gh_object_source_witness *a=&s->wait_resource,*b=&entry->resource.source;
        if((s->pending_ai_pc&&s->pending_ai_pc!=0x253de8&&s->pending_ai_pc!=0x2580b8&&s->pending_ai_pc!=0x24da80)||
           (!gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)&&!arena_md2_hit_reaction(s,p)&&
            !(s->pending_ai_pc==0x253de8&&s->state1_phase>=7&&p[0x17c3]==1&&
              half(p+0x2f4)==0x701&&!half(p+0x54a)&&r103_arena_em0a(entry)&&
              gh_effect_registered_em0a_charge_owner(s->runtime.motion->b.model,&entry->object.view)))||
           !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)||
           invalid_registered_motion_witness(s)||
           a->owner!=b->owner||a->owner_identity!=b->owner_identity||a->generation!=b->generation||
           a->bytes!=b->bytes||a->size!=b->size||a->kind!=b->kind)
            return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    /* Keep the original request distinct from runtime227. The live
     * retained counter-body Take admits1101 only on its registered MD0. */
    const int balcony_body=s->enemy&&work->room==0x103&&entry->request.object_kind==0x204&&
        entry->request.dependency_kind==0x200&&entry->request.dependency_flags==1&&
        (half(p+0x2f4)==0x1101||s->pending_ai_pc==0x258d80);
    if(balcony_body&&!registered_balcony_body_recoil(s,p))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 442A60[220-205] selects 258FF4. A registered child shares
     * the 5F8/600 scenery reaction even after its parent has left. */
    const int scenery_child=!s->enemy&&dependency==0x220&&registered_devil_resource(s)&&
        positive_hp(p)&&!word(p+0x17b4)&&word(p+0x17ac)==half(p+0x54a)&&
        p[0x17c3]<=1&&((half(p+0x2f4)==0x1101&&p[0x2f6]<=1&&!p[0x2f7])||
                       (s->state1_phase>=12&&s->pending_ai_pc==0x258d80));
    const int devil=!s->enemy&&(work->room==0x100||scenery_child)&&dependency==0x220&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff;
    /* A resumed controller owns its source until the terrain tail, even
     * after 2705D8 has replaced the packed state. 257E90 also uses this
     * witness, so distinguish the two by their actual dispatch PC. */
    const int resumed_front=s->wait_resource.owner&&s->state1_phase>=6&&
        (s->pending_ai_pc==0x24c3c8||s->pending_ai_pc==0x24da80);
    const int square_rear=!s->enemy&&registered_devil_square_rear(s,p);
    const int front=!s->enemy&&(square_rear||resumed_front||
        (s->state1_phase<6&&entry->transform_owner&&
         (half(p+0x2f4)==1||half(p+0x2f4)==0x101)&&p[0x2f6]<=1));
    const int wave=!s->enemy&&!front&&(half(p+0x2f4)==0x0301||s->pending_ai_pc==0x24f638);
    if(wave&&!transform_wave_recoil(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int wall=!s->enemy&&!front&&!wave&&(half(p+0x2f4)==0x0401||s->pending_ai_pc==0x2508d8);
    if(wall&&!transform_wall_recoil(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int transform_stun=!s->enemy&&!front&&!wave&&!wall&&
        (s->pending_ai_pc==0x2580b8||(!s->pending_ai_pc&&half(p+0x2f4)==0x0f01));
    if(transform_stun&&(!registered_devil_resource(s)||
       (s->state1_phase<6&&!registered_devil_stun_motion(s,p))))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int fall=!s->enemy&&(s->pending_ai_pc==0x253de8||
        (!s->pending_ai_pc&&half(p+0x2f4)==0x0701));
    if(fall&&!registered_transform_fall(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int flip=!s->enemy&&(s->pending_ai_pc==0x259a88||
        (!s->pending_ai_pc&&half(p+0x2f4)==0x1401));
    if(flip&&!registered_transform_flip(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int rear_strike=!s->enemy&&word(p+0x2f4)==0x30101&&entry->transform_owner&&
        positive_hp(p)&&registered_devil_rear_pair(s,p);
    const int air=!s->enemy&&(s->pending_ai_pc==0x2557f8||
        (!s->pending_ai_pc&&half(p+0x2f4)==0x0901));
    if(air&&(s->state1_phase<6?!registered_air_recovery(s,p):!transform_air_owner(s,p)))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int transformed=air||fall||flip||front||wave||wall||transform_stun||rear_strike;
    const int wait=!s->enemy&&!transformed&&(half(p+0x2f4)==0x0e01||s->wait_resource.owner);
    if(front){
        if(!registered_devil_resource(s)||entry->object.view.bytes!=p||dependency!=entry->request.dependency_kind||
           half(p+0x2fe)!=0x220||half(p+0x640)!=0xff||!positive_hp(p)||
           !s->runtime.bindings->canonical_rate||
           (s->substate67_motion.active&&s->substate67_motion.current!=s->runtime.motion))
            return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!square_rear&&s->state1_phase<=12&&(p[0x2f7]||p[0x2f6]>1||
           (resumed_front&&half(p+0x2f4)!=(s->pending_ai_pc==0x24da80?0x101:1))||
           ((p[0x2f6]==1||s->state1_phase>=8)&&
            !gh_actor_motion_bound_transform_front(s->runtime.motion,p[0x2f5]==1))))
            return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(wait&&!registered_devil_wait(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->enemy&&!wait&&!transformed&&(!devil||(p[0x2f5]!=1&&p[0x2f5]!=0x11)))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(p[0x2f5]==0x1d&&invalid_registered_motion_witness(s))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->state1_phase&&p[0x2f5]==0x1d&&p[0x2f7]==1&&registered_em00_motion_owner(s,p)&&
       !registered_em00_escape_counter_owner(s,p))return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int native_front_take=r700_native_front_take_owner(s,p);
    const int native_rear_take=r700_native_rear_take_owner(s,p);
    if(native_front_take&&!s->state1_phase&&p[0x2f6]==1)
        s->reaction_resource_offset=0x2364;
    const int regular=!s->state1_phase&&!wait&&!transformed;
    const int unarmed_launch=regular&&registered_unarmed_launch(s,p);
    const int stun=regular&&registered_stun_motion(s,p);
    const int wake_recoil=regular&&registered_r103_wake_recoil(s,p);
    const int swing_recoil=regular&&(registered_md1_swing_recoil(s,p)||registered_north_wall_motion(s,p));
    const int card_fall=regular&&p[0x2f5]==7&&registered_card_knockdown(s,p);
    const int combo_fall=regular&&p[0x2f5]==7&&
        (registered_combo_fall(s,p)||registered_unarmed_fall(s,p)||registered_r704_zero_hp_fall(s,p));
    /* A lethal MD0 retake still needs the issued 5E0/5E8. The older
     * zero-HP placement cases below do not authenticate that call. */
    if(regular&&!combo_fall&&entry->request.object_kind==0x202&&
       entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
       (word(p+0x2f4)==0x10701||(word(p+0x2f4)==0x701&&p[0x17c3]))&&
       !half(p+0x54a)&&word(p+0x17b4)==12&&
       !registered_room363_fall(s,p))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    /* A registered 361 can have a zero guest +6EC both before and after
     * 26B1E8. Never let an invalid Take fall through as an unarmed death. */
    if(regular&&!combo_fall&&half(p+0x2f4)==0x0701&&work->room==0x101&&
       dependency==0x203&&entry->request.object_kind==0x202&&
       (s->enemy->timers.held||s->enemy->timers.loose))
        return stop(s,0x24c0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int strike=regular&&half(p+0x2f4)==0x0201&&twin_evade_recoil(s,p);
    const int twin_recovery=regular&&(p[0x2f5]==0x0d||p[0x2f5]==0x14)&&
        registered_twin_recovery(s,p);
    if(regular){
        /* The same original 24C2E8 table reaches 24C3C8 for stamp19's
         * state 01/00. Its dependency 203 takes the ordinary 774/77C rows. */
        const int stamp19=dependency==0x203&&half(p+0x640)==19&&
            (uint16_t)work->room==0x100;
        const int west=r100_at2_enemy(work,p)||r100_at2_formation(work,p)||r100_at3_enemy(work,p)||
            registered_released_triangle_reaction(s,p);
        const int stamp20=dependency==0x200&&half(p+0x640)==20&&
            (uint16_t)work->room==0x100;
        const int stamp8=dependency==0x200&&half(p+0x640)==8&&
            (uint16_t)work->room==0x100;
        const int r102_em00=dependency==0x200&&
            (uint16_t)work->room==0x102;
        const int arena=r103_arena_em00(entry);
        const int r102_em03=r102_em03_stamp8(work,p);
        const int gate_guard_stun=r102_em00&&half(p+0x640)==0x10&&!p[0x1650]&&p[0x2f5]==0x0f;
        /* Dependency 0227 maps to the same original 2581FC stun clip. */
        const int side_stun=p[0x2f5]==0x0f&&
            (((registered_r102_em03_context_owner(s,p)||registered_r102_area11_stun_owner(s,p))&&!p[0x2f7])||
             r101_arena_md0_square_stun_motion(s,p)||
             (r101_arena_airborne(s->enemy)&&dependency==0x200&&half(p+0x640)==0x16)||
             (r101_arena_em27(s->enemy->b.entry.work,p)&&!p[0x2f7]));
        const int arena_em03=r103_arena_em03(entry);
        const int arena_em0a=r103_arena_em0a(entry);
        const int arena_boss=r103_arena_boss(entry)&&
            (p[0x2f5]<=1||strike||p[0x2f5]==3||p[0x2f5]==4||
             (p[0x2f5]==7&&registered_em14_knockdown(s,p))||registered_twin_radial_air(s,p));
        const int gate_em0a_reaction=r102_gate_em0a(work,p)&&p[0x2f5]==1&&
            !p[0x2f7]&&(p[0x2f6]<=1||r102_gate_rear_reaction(s,p));
        const int gate_em0a_blowaway=r102_gate_em0a(work,p)&&p[0x2f5]==8&&p[0x2f7]==2;
        const int r200_catapult=gh_enemy201_is_r200_entry(&entry->request,work->room)&&
            entry->request.entry_number==half(p+0x640)&&entry->request.dependency_kind==dependency&&
       ((dependency==0x21a&&!half(p+0x640))||gh_r200_square_resource(&s->runtime.motion->b))&&
       word(p+0x17b4)==20&&
            ((p[0x2f5]==8&&p[0x2f7]==2)||(p[0x2f5]==0xd&&p[0x2f6]<=1&&!p[0x2f7]));
        const int r101_box=r101_scenery_enemy(work,p)&&p[0x2f5]<=1;
        const int r101_wave=r101_arena_airborne(s->enemy)&&p[0x2f5]<=1&&
            ((dependency==0x200&&(half(p+0x640)==0x16||half(p+0x640)==0x18))||
             (half(p+0x640)==0x27&&dependency==0x202)||(dependency==0x203&&(half(p+0x640)==0x20||half(p+0x640)==0x28))||
             (dependency==0x20f&&!p[0x2f5]&&!p[0x2f7])||
             (r101_arena_em27(s->enemy->b.entry.work,p)&&!p[0x2f7]&&
              (!p[0x2f5]||word(p+0x17b4)==5||
               (word(p+0x17b4)==3&&number(word(p+0x17cc))>0))));
        /* The twins take power ten from 24F638 or power one from 255C98.
         * After the first 258D80 tick the sender can move on. */
        const int twin_collateral=r103_arena_boss(entry)&&positive_hp(p)&&!p[0x2f7]&&
            ((dependency==0x214&&!half(p+0x640)&&word(p+0x17b4)==10)||
             (dependency==0x215&&half(p+0x640)==1&&half(p+0x2f4)==0x1101&&p[0x2f6]<=1&&p[0x17c3]<=1&&
              gh_twin_body_damage(p)&&registered_arena_boss_owner(s,p)&&
              (p[0x2f6]?(completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
                 (bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600))):
               gh_enemy_registered_body_collateral_take(s->enemy))));
        const uint32_t impact_power=word(p+0x17b4);
        const int west_em0a_scenery=work->room==0x100&&dependency==0x20a&&!half(p+0x640)&&
            p[0x1650]==3&&!p[0x2f7]&&(impact_power==0||impact_power==20);
        const int r403_contact=gh_r403_em06_resource(&s->runtime.motion->b,0x208);
        const int crossfire=(work->room==0x105||r403_contact)&&impact_power==20&&!p[0x2f7]&&
            word(p+0x17ac)==half(p+0x54a)+20u&&
            (!p[0x2f6]?gh_enemy_devil_projectile_take(s->enemy):
             (p[0x2f6]==1&&completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
              (r403_contact?(bound_recovery_row(s,0x1778)||bound_recovery_row(s,0x1780)):
               dependency==0x20a?(bound_recovery_row(s,0xaf4)||bound_recovery_row(s,0xafc)):
               (dependency==0x203||dependency==0x200||dependency==0x202)&&(bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600)))));
        const int charge=work->room==0x103&&dependency==0x20a&&impact_power==20&&
            positive_hp(p)&&!p[0x2f7]&&word(p+0x17ac)==half(p+0x54a)+20u&&
            gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,&entry->object.view)&&
            (!p[0x2f6]?gh_enemy_registered_charge_body_take(s->enemy):
             (p[0x2f6]==1&&completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
              (bound_recovery_row(s,0xaf4)||bound_recovery_row(s,0xafc))));
        const int r206_body = p[0x2f5] == 0x11 && gh_r206_body_binding(&s->runtime.motion->b) &&
                              !p[0x2f7] && p[0x2f6] <= 1 &&
                              (!p[0x2f6] ? gh_enemy_registered_body_collateral_take(s->enemy)
                                         : gh_r206_body_pair(s->runtime.motion) != 0);
        /*442A60[244-205] ->258DF8 selects the original5F8/600 rows. */
        const int r803_body =
            work->room == 0x803 && dependency == 0x244 && !half(p + 0x640) && positive_hp(p) &&
            half(p + 0x2f4) == 0x1101 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
            gh_enemy_mixed_is_cem00_entry(&entry->request, 0x803) &&
            gh_enemy_mixed_matches_runtime(&entry->request, 0x803, 0x244) &&
            entry->request.appearance == 35 && entry->object.view.bytes == p &&
            s->runtime.motion == &s->enemy->motion.motion &&
            gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model) &&
            !invalid_registered_motion_witness(s) &&
            (!p[0x2f6] ? gh_enemy_registered_body_collateral_take(s->enemy)
                       : (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          (bound_recovery_row(s, 0x5f8) || bound_recovery_row(s, 0x600))));
        const int r803_em2c_body =
            work->room == 0x803 && dependency == 0x22c && half(p + 0x640) == 1 && positive_hp(p) &&
            half(p + 0x2f4) == 0x1101 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
            gh_r803_em2c_take19_binding(&s->runtime.motion->b) && !invalid_registered_motion_witness(s) &&
            word(p + 0x17b4) == 10 && word(p + 0x17ac) == half(p + 0x54a) + 10u &&
            (!p[0x2f6] ? gh_enemy_registered_body_collateral_take(s->enemy)
                       : (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          (bound_recovery_row(s, 0x1350) || bound_recovery_row(s, 0x1358))));
        const int r802_body =
            dependency == 0x23a && positive_hp(p) && half(p + 0x2f4) == 0x1101 && p[0x2f6] <= 1 &&
            !p[0x2f7] && p[0x17c3] <= 1 && gh_r802_take19_binding(&s->runtime.motion->b) &&
            s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
            word(p + 0x17b4) == 10 && word(p + 0x17ac) == half(p + 0x54a) + 10u &&
            !invalid_registered_motion_witness(s) &&
            (!p[0x2f6] ? gh_enemy_registered_body_collateral_take(s->enemy)
                       : (completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          (bound_recovery_row(s, 0x5f8) || bound_recovery_row(s, 0x600))));
        const int scenery = p[0x2f5] == 0x11 &&
                            (gh_enemy_r700_wave_body_retained(s->enemy) || r802_body || r803_em2c_body ||
                             r803_body || r206_body || r101_slide_reaction(s, p) || balcony_body ||
                             charge || crossfire || twin_collateral || r101_scenery_enemy(work, p) ||
                             r102_east_em27(work, p) || west_em0a_scenery);
        const int boss_getup=twin_recovery||
            (p[0x2f5]==0x0d&&(r103_heavy_recoil_getup(s->enemy,p)||r104_heavy_recoil_getup(s->enemy,p)||registered_em0a_getup(s,p)));
        const int r104=gh_enemy203_is_r104_entry(&entry->request,work->room)&&
            ((p[0x2f5]<=1&&positive_hp(p))||(p[0x2f5]==3&&
              (word(p+0x17b4)==80||registered_r104_critical19_recoil(s,p)))||
             (p[0x2f5]==7&&(r104_knockdown_motion(p)||r104_lethal_kick_fall_entry(s,p))))&&
            p[0x2f6]<=3&&!p[0x2f7];
        const int r200_square_front=gh_r200_em1a_square_live(&s->runtime.motion->b);
        const int r200_triangle=work->room==0x200&&
            ((dependency==0x202&&half(p+0x640)==1)||(dependency==0x21a&&!half(p+0x640)))&&
            !p[0x1650]&&p[0x2f5]==1&&p[0x2f6]<=1&&!p[0x2f7]&&
            (word(p+0x17b4)==24||word(p+0x17b4)==12);
        const int wave4_flip=p[0x2f5]==0x14&&(r101_arena_em27(s->enemy->b.entry.work,p)||
            gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view))&&
            p[0x2f6]<=1&&!p[0x2f7];
        const int r200_shockwave=(((p[0x2f5]==3&&p[0x2f6]<=3&&!p[0x2f7])||
            (p[0x2f5]==4&&p[0x2f6]>=2&&p[0x2f6]<=5&&p[0x2f7]<=1))&&
            r200_shockwave_recoil_actor(entry,p)) ||
            (p[0x2f5]==3&&p[0x2f6]<=3&&!p[0x2f7]&&
             r200_live_shockwave_recoil_actor(entry,p));
        const int west_recoil=r100_west_em00_patrol(work,p)&&!positive_hp(p)&&word(p+0x17b4)==80&&
            ((p[0x2f5]==3&&p[0x2f6]<=3&&!p[0x2f7])||
             (p[0x2f5]==4&&p[0x2f6]>=2&&p[0x2f6]<=5&&p[0x2f7]<2));
        const int om307_fall = p[0x2f5]==0x0a&&p[0x2f6]<=3&&!p[0x2f7]&&prop_fall_binding(s,p,NULL);
        const int om307_landing =
            (default_breakup_reaction(s, p) && half(p + 0x2f4) == 0x801) ||
            registered_em0a_landing(s, p) ||
            (md1_breakup_reaction(entry, p) && half(p + 0x2f4) == 0x0801 &&
             (!half(p + 0x54a) ||
              (word(p + 0x17ac) == half(p + 0x54a) + 10u && p[0x17c3] <= 1 &&
               completed_registered_motion_call(s, 0, p[0x2f6] == 2 ? 0 : 3, 2u * p[0x17c3]) &&
               bound_recovery_row(s, p[0x2f6] == 2 ? 0x630 : 0x5c0))) &&
             (p[0x2f6] == 2 || p[0x2f6] == 3) && !p[0x2f7]);
        const int stamp8_square=r100_stamp8_square_front(s,p);
        if (!((positive_hp(p)&&gh_opening_recoil_resource(&s->runtime.motion->b)) ||
              r301_em71_square4_owner(s,p) || registered_r702_take19_wall(s, p) || registered_r702_lethal19_recoil(s, p) ||
              registered_late19_wall(s, p) || registered_r804_lethal19_recoil(s, p) ||
              r602_front_hurt(s,p) ||
              (dependency == 0x256 &&
               (em56_front_reaction(s, p) || em56_air_owner(s, p) || em56_recovery_owner(s, p))) ||
              (dependency == 0x26a && (r801_lethal_reaction(s, p) || r801_arm_recoil_owner(s, p))) ||
              r302_square_reaction(s, p) || r400_square_reaction(s, p) || r202_square_reaction(s, p) ||
              r203_em0b_square_response(s, p) || registered_air_recovery(s, p) ||
              r603_pair_getup_owner(s,p) ||
              registered_em00_getup_owner(s, p) || registered_r104_air_entry(s,p) || r104_triangle_flip_owner(s,p) ||
              (half(p + 0x2f4) == 0x0d01 && p[0x2f6] <= 1 && r700_wave_getup_owner(s, p)) ||
              registered_em00_escape_counter_owner(s, p) ||
              ((registered_r102_em03_context_owner(s, p) || registered_r102_area11_stun_owner(s, p)) &&
               positive_hp(p) && half(p + 0x2f4) == 0x0101 && p[0x2f6] <= 1 && !p[0x2f7] &&
               word(p + 0x17b4) == 3) ||
              registered_default_standing_reaction(s, p) || registered_default_triangle_rear(s, p) ||
              registered_default_zero_hp_fall(s, p) || registered_room363_fall(s, p) || card_fall ||
              registered_em27_strong_front(s, p) || registered_em27_airborne(s, p) || stun ||
              registered_md2_knockdown(s, p) || registered_default_square_reaction(s, p) ||
              registered_em00_shockwave_recoil(s, p) || registered_em0a_heavy_recoil(s, p) ||
              native_front_take || native_rear_take || registered_em0a_front_reaction(s, p) ||
              registered_md2_strong_contact(s, p) || registered_md2_rear_motion(s, p) ||
              stamp8_square || om307_fall || om307_landing || west_recoil ||
              registered_arena_wall_motion(s, p) || registered_r104_wall_motion(s, p) || devil || r104 ||
              r200_shockwave || r101_box || r101_wave || scenery || gate_guard_stun || gate_em0a_reaction ||
              gate_em0a_blowaway || r200_triangle || r200_square_front ||
              (gh_r200_square_paid(&s->runtime.motion->b, 0) && gh_r200_square_row(s->runtime.motion)) ||
              em27_combo_front(s, p) || r105_rear_square_call(s, p) || registered_rise_flip_owner(s, p) ||
              registered_charge_recoil_entry(s, p) || north_exhaustion_recoil(s, p) || swing_recoil || wake_recoil ||
              combo_fall || registered_md2_wall_motion(s, p) ||
              registered_em00_wall_motion(s, p) || r200_catapult || arena_boss || boss_getup ||
              wave4_flip || (p[0x2f5] == 0x14 && (arena_md2_flip(s, p, 0) || r804_hold_flip(s, p))) ||
              side_stun || r203_partner_air_owner(s,p) || r700_body_air_owner(s, p) || r700_grenade_air_owner(s, p) ||
              r700_em0f_grenade_air_owner(s, p) || r101_grenade_knockdown(s->enemy, p) || unarmed_launch ||
              ((dependency == 0x20a || stamp19 || stamp20 || r102_em00 || r102_em03 || arena ||
                arena_em03 || r102_east_em27(work, p) || r102_area11_em02(work, p)) &&
               p[0x2f5] == 0) ||
              (r102_em00 && half(p + 0x640) == 0x10 && !p[0x1650] && p[0x2f5] == 1 &&
               (p[0x2f6] == 1 || number(word(p + 0x17cc)) > 0)) ||
              (stamp8 && (p[0x2f5] == 1 || (p[0x2f5] == 7 && !positive_hp(p)))) ||
              ((stamp19 || stamp20 || west) && (p[0x2f5] == 1 || (p[0x2f5] == 7 && !positive_hp(p)))) ||
              (r100_west_em03_patrol(work, p) && (p[0x2f5] == 1 || (p[0x2f5] == 7 && !positive_hp(p)))) ||
              (r100_west_em00_patrol(work, p) &&
               ((p[0x2f5] == 1 && p[0x2f6] <= 1 && !p[0x2f7]) ||
                (p[0x2f5] == 7 && !positive_hp(p) && word(p + 0x17b4) == 80))) ||
              ((arena || arena_em03) && p[0x2f5] == 1) || ((arena || arena_em03) && p[0x2f5] == 7) ||
              ((stamp20 || arena) && (p[0x2f5] == 0x1d || p[0x2f5] == 0xd)) ||
              (p[0x2f5] == 0x1d &&
               ((r100_west_short_grab(work, p) && p[0x2f7] == 1 && p[0x2f6] <= 1) ||
                r102_grab_escape_counter(work, p) || (r101_arena_em27(work, p) && p[0x2f7] == 1) ||
                (p[0x2f7] == 1 && p[0x2f6] <= 1 &&
                 gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,
                                                            &entry->object.view)))) ||
              (p[0x2f5] == 0xd && ((r101_arena_em27(work, p) && p[0x2f6] <= 1 && !p[0x2f7]) ||
                                   registered_em00_wall_getup(s, p) || r102_em00_stamp11(work, p) ||
                                   r102_em00_stamp7_grab(work, p) ||
                                   (r102_gate_em0a(work, p) && p[0x2f6] <= 1 && !p[0x2f7]))) ||
              (arena_em0a && (p[0x2f5] == 1 || p[0x2f5] == 7 || p[0x2f5] == 0xd || p[0x2f5] == 0xf)) ||
              (arena_em0a && p[0x2f5] == 8 && gh_enemy_r103_md2_jump_square(s->enemy, s->player, 1)) ||
              (p[0x2f5] == 0x13 && arena_landed_wave(s, p)) ||
              ((dependency == 0x200 || dependency == 0x202 || dependency == 0x203) && p[0x2f5] == 0x11)))
          return stop(s, 0x24c0f0, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(!s->state1_phase){
        if(registered_r702_lethal19_recoil(s,p)||registered_r804_lethal19_recoil(s,p))s->wait_resource=entry->resource.source;
        if (wake_recoil || swing_recoil || wait || transformed ||
            (word(p + 0x17b4) == 5 && registered_em0a_heavy_recoil(s, p)) ||
            registered_room363_fall(s, p) || registered_md2_zero_hp_restart(s, p) ||
            registered_md2_stunned_fall(s, p) || stun || square)
          s->wait_resource = entry->resource.source;
        if(combo_fall||card_fall||(p[0x2f5]==7&&r103_arena_boss(entry)))
            s->wait_resource=entry->resource.source;
        if(twin_recovery||strike||balcony_body||registered_md2_wall_motion(s,p)||registered_r104_wall_motion(s,p)||
           registered_r104_critical19_recoil(s,p))s->wait_resource=entry->resource.source;
        p[0x1864]=0;
        if(p[0x2f6]==0){
            put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|2u);
            s->state1_phase=1;
        }else s->state1_phase=5;
    }
    if(s->state1_phase==1){
        /* 26A938 drops the selected held object only when its slot exists. */
        if(word(p+0x6e4)||word(p+0x6e8)){
          if (!s->enemy ||
              (!r101_arena_em0f(s->enemy) &&
               !(s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
                 s->runtime.entry->object.view.bytes == p &&
                 gh_r700_em0f_throw_binding(&s->runtime.motion->b))))
            return stop(s, 0x26a938, GH_ACTOR_MOTION_UNSUPPORTED);
          /* 24C0F0 drops both hands with the ordinary 150-frame fuse. */
          for (unsigned hand = 0; hand < 2; ++hand) {
            const gh_actor_motion_status result = em0f_release_throw(s, p, hand, 1, 0);
            if (result)
              return result;
          }
        }
        s->state1_phase=2;
    }
    if(s->state1_phase==2){
        if(word(p+0x70c))return stop(s,0x1c2318,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x730))return stop(s,0x1d0108,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 26BB70 only visits held accessories for dependency 211. */
        if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x16d4)&0x20u)return stop(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=3;
    }
    if(s->state1_phase==3){
        /* 24C1E8 clears this byte only for selector 08. */
        if(p[0x2f5]!=1||!r102_gate_em0a(work,p))p[0x1867]=0;
        s->state1_phase=4;
    }
    if(s->state1_phase==4){
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708))return stop(s,0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=5;
    }
    if(s->state1_phase==5){
        uint32_t expected=0x24c3c8;
        if(p[0x2f5]==1)expected=0x24da80;
        if(p[0x2f5]==2)expected=0x24f050;
        if(p[0x2f5]==3)expected=0x24f638;
        if(p[0x2f5]==4)expected=0x2508d8;
        if(p[0x2f5]==7)expected=0x253de8;
        if(p[0x2f5]==8)expected=0x254450;
        if(p[0x2f5]==9)expected=0x2557f8;
        if(p[0x2f5]==0x0a)expected=0x255eb0;
        if(p[0x2f5]==0x11)expected=0x258d80;
        if(p[0x2f5]==0x13)expected=0x259548;
        if(p[0x2f5]==0x1a&&dependency==0x26a)expected=0x25b5a8;
        if(p[0x2f5]==0x1b&&dependency==0x26a)expected=0x25b6e8;
        if(p[0x2f5]==0x1d)expected=0x25bcc0;
        if(p[0x2f5]==0xd)expected=0x257948;
        if(wait&&p[0x2f5]==0xe)expected=0x257e90;
        if(p[0x2f5]==0x14)expected=0x259a88;
        if(p[0x2f5]==0x0f)expected=0x2580b8;
        const uint8_t *descriptor=elf_span(s->elf,s->elf_bytes,0x3bf738+8u*p[0x2f5],8);
        if(!descriptor||half(descriptor)||half(descriptor+2)!=0xffff||word(descriptor+4)!=expected)
            return stop(s,0x24c2e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->pending_ai_pc=word(descriptor+4);
        s->state1_phase=6;
    }
    if(s->pending_ai_pc==0x25b6e8)return advance_r801_arm_recoil_0025b6e8(s,p);
    if(s->pending_ai_pc==0x25b5a8)return advance_r801_reaction_0025b5a8(s,p);
    if(s->pending_ai_pc==0x259548)return advance_landed_wave_00259548(s,p);
    if(wait&&s->pending_ai_pc==0x257e90)return advance_devil_wait_00257e90(s,p);
    if(s->pending_ai_pc==0x24f638)return advance_boss_heavy_recoil_0024f638(s,p);
    if(s->pending_ai_pc==0x2508d8)return advance_wall_recoil_002508d8(s,p);
    if(s->pending_ai_pc==0x258d80)return advance_scenery_reaction_00258d80(s,p);
    if(s->pending_ai_pc==0x253de8)return advance_knockdown_reaction_00253de8(s,p);
    if(s->pending_ai_pc==0x254450)return advance_em0a_blowaway_00254450(s,p);
    if(s->pending_ai_pc==0x2557f8)return advance_air_recovery_002557f8(s,p);
    if(s->pending_ai_pc==0x255eb0)return advance_om307_fall_00255eb0(s,p);
    if(s->pending_ai_pc==0x25bcc0)return advance_em00_escape_counter_0025bcc0(s,p);
    if(s->pending_ai_pc==0x257948||s->pending_ai_pc==0x259a88)return advance_em00_getup_00257948(s,p);
    if(s->pending_ai_pc==0x2580b8)return advance_stun_002580b8(s,p);
    return advance_first_reaction_0024c3c8(s,p);
}
