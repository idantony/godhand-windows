/* R300 REL0D88 releases the two placed EM0B actors. The first one
 * retains a remapped EM1E appearance. Check the request before the
 * texture exchange and the live dependency after it. */
#include "game_actor_motion_r304_em05.h"
static int r304_em05_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r304_em05_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || s->enemy->timers.held ||
      s->enemy->timers.loose || gh_enemy_timers_room_weapon(&s->enemy->timers) || word(p + 0x6ec) ||
      word(p + 0x6f0))
    return 0;
  return 1;
}
static int r300_street_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r304_em05_owner(s,p))return 1;
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x300 || e->object.view.bytes != p ||
      e->object.view.size < 0x1978 || !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) ||
      (e->request.entry_number > 9 && e->request.entry_number != 12 && e->request.entry_number != 13 &&
       e->request.entry_number != 18) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5366464u || s->runtime.entry != e ||
      s->runtime.motion != &s->enemy->motion.motion || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      (int16_t)half(p + 0x54a) <= 0 || half(p + 0x2fe) != 0x20b ||
      half(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      p[0x1650] !=
          (e->request.entry_number == 13) || /* 1110 clears suspension on the live carrier, retaining the
       * original authored bit on its EMS request. */
      p[0x17c3] ||
      word(p + 0x1644) !=
          (e->request.entry_number ? e->request.flags : (e->request.flags & ~0x10000000u)) ||
      word(p + 0x164c) != e->request.dependency_flags)
    return 0;
  unsigned selection = 0;
  uint32_t runtime = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &selection, &runtime);
  return word(p + 0x564) == runtime;
}

/* The area-5 shield is a separate registered OM366. It does not
 * replace the MD3 home clip with the generic held-weapon pair. */
static int r300_home_equipment(const gh_enemy202_move *s)
{
  const gh_enemy_entry *entry = &s->enemy->entry;
  const gh_enemy_timers *timers = &s->enemy->timers;
  const unsigned kind = gh_enemy_timers_weapon_kind(timers);
  if (!kind)
    return !timers->held;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(timers);
  gh_object_view resource;
  return kind == 0x366 && entry->request.entry_number == 2 && held && held->weapon &&
         gh_enemy_entry_model_requests_weapon(&entry->initialize.model.model, kind) &&
         gh_registered_equipment_owner(entry, held, kind) &&
         gh_registered_equipment_resource(held->weapon, &resource);
}

/* 436690 modes 0,2,6 use 4366E0[dependency-202].
 * 218D5C uses C0/C8, unlike the default C0/C4 pair. */
static unsigned r300_destination_row(unsigned dependency)
{
  switch (dependency) {
  case 0x200:
  case 0x22b:
    return 0xc0;
  case 0x245:
    return 0x840;
  case 0x21e:
  case 0x22f:
    return 0x10c0;
  case 0x205:
    return 0x1578;
  default:
    return 0;
  }
}
static int r300_destination_bound(const gh_enemy202_move *s, unsigned dependency)
{
  const unsigned row = r300_destination_row(dependency);
  if (!row || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (dependency != 0x22b)
    return bound_recovery_row(s, row);
  const gh_actor_motion *motion = s->runtime.motion;
  const gh_object_view *r = &s->runtime.entry->resource;
  return r->bytes && r->file_extent >= 0xcc && motion->motion.offset == word(r->bytes + 0xc0) &&
         motion->sequence_offset == word(r->bytes + 0xc8);
}

/* Appearance1 uses433170[1]->210350,433A00[245-202]
 * ->2103BC: BD8/BDC, zero blend. 210A48 can call the chooser while
 * this 51-frame entry is still sampled; it is not the appearance-zero
 * street/AT2 family and must preserve its original variant2. */
/* R304's original unarmed 205 entrants retain 20FBB8's1560
 * invocation when210A48 calls2705D8. Phase2 need not await clip end. */
static int r408_bridge_follower_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r408_bridge_follower_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->pending_ai_pc == 0x2112f0 && s->substate67_stage == 91 && word(p + 0x16c4) == 15 &&
      half(p + 0x2f4) == 0x300 && p[0x2f6] <= 3 && !p[0x2f7] && !word(p + 0x6ec) &&
      gh_r408_bridge_home_bound(m) && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      completed_interval_sample(m, p, 0))
    return 1;
  if (m->step_stage || m->sequence_stage || m->sequence_pending)
    return 0;
  const size_t off = m->sequence_offset, n = m->b.resource_bytes;
  if (off > n || n - off < 32 || !completed_interval_sample(m, p, half(m->b.resource + off + 18)))
    return 0;
  /* REL388 can lose the runner while the pursuer's original
   * 23F028 call is still live. Preserve the actual seek and mirror. */
  if (s->pending_ai_pc == 0x23f028 && half(p + 0x2f4) == 0x7100 && p[0x2f7] == 1 &&
      (p[0x2f6] == 1 || p[0x2f6] == 3) &&
      (s->state71_phase == 14 || s->state71_phase == 19 ||
       /*The original phase10 calls the chooser while the authored goto
       * timer or pending route remains active, before clip completion. */
       (s->state71_phase == 10 && (number(word(p + 0x16c0)) > 0 || (int32_t)word(p + 0x16ec) > 0)))) {
    const size_t row = p[0x2f6] == 1 ? 0x41c : 0x1430;
    const uint32_t start = p[0x2f6] == 1 ? gh_state71_start_bits(word(p + 0x17d0)) : 0;
    return bound_recovery_row(s, row) && completed_registered_motion_call(s, start, 10, 0);
  }
  if (s->pending_ai_pc == 0x218c48 && s->substate67_stage == 104 && !word(p + 0x16c0) &&
      (word(p + 0x16d4) & 1u) && (word(p + 0x2f4) == 0x11300u || word(p + 0x2f4) == 0x01000800u))
    return completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0xc0);
  if (s->pending_ai_pc == 0x218c48 && s->substate67_stage == 114 && word(p + 0x2f4) == 0xb1300u &&
      !word(p + 0x16c0) && (int16_t)half(p + 0x568) < 0)
    return completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x98);
  return s->pending_ai_pc == 0x214298 && p[0x2f7] <= 1 &&
         (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 60 ||
          s->substate67_stage == 61) &&
         (half(p + 0x2f4) == 0x800 || !word(p + 0x2f4)) && completed_registered_motion_call(s, 0, 5, 0) &&
         (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4));
}
static int r408_em1d_movement_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r408_em1d_movement_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (m->step_stage || m->sequence_stage || m->sequence_pending || !completed_interval_sample(m, p, 0))
    return 0;
  if (s->pending_ai_pc == 0x20fbb8 && !p[0x2f7]) {
    if (s->substate67_stage == 93 && word(p + 0x2f4) == 0x20100u)
      return m->motion.frames == 121 && bound_recovery_row(s, 0x10a8) &&
             completed_registered_motion_call(s, 0, 0, 0);
    if (s->substate67_stage == 77 && word(p + 0x2f4) == 0x30100u)
      return m->motion.frames == 16 && bound_recovery_row(s, 0x1420) &&
             completed_registered_motion_call(s, 0, 10, 0) && card_attack_ended(m, p, 16, 0);
  }
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 &&
      !p[0x2f7])
    return completed_registered_motion_call(s, 0, 10, 0) &&
           (bound_recovery_row(s, 0x10a8) || bound_recovery_row(s, 0x10b0));
  if (s->pending_ai_pc == 0x214298 &&
      (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 60 ||
       s->substate67_stage == 61) &&
      p[0x2f7] <= 1 && (half(p + 0x2f4) == 0x800 || !word(p + 0x2f4)))
    return m->motion.frames == 16 && completed_registered_motion_call(s, 0, 5, 0) &&
           (bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4));
  return 0;
}

static int r304_em05_entry_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x304 || s->pending_ai_pc != 0x20fbb8 ||
      s->substate67_stage != 93 || s->runtime.entry != e || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x304) || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x205 || e->request.dependency_flags || e->request.appearance ||
      e->request.flags || e->initialize.model.occurrence != 1 ||
      e->initialize.model.model.part_count != 30 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5366464u || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      word(p + 0x564) != 0x205 || word(p + 0x1648) != 0x205 || word(p + 0x164c) || word(p + 0x1644) ||
      p[0x1650] || p[0x17c3] || half(p + 0x640) != e->request.entry_number || word(p + 0x2f4) != 0x20100u ||
      s->enemy->timers.held || s->enemy->timers.loose || gh_enemy_timers_room_weapon(&s->enemy->timers) ||
      word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return m->motion.frames == 120 && bound_recovery_row(s, 0x1560) &&
         completed_registered_motion_call(s, 0, 0, 0) && !m->step_stage && !m->sequence_stage &&
         !m->sequence_pending && completed_interval_sample(m, p, 0);
}

static int r300_em45_appearance1_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  if (!e || s->pending_ai_pc != 0x20fbb8 || s->substate67_stage != 93 || !e->b.work ||
      e->b.work->room != 0x300 || s->runtime.entry != e || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || p != e->object.view.bytes ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x245 || e->request.entry_number != 13 || e->request.appearance != 1 ||
      e->request.flags || e->request.dependency_flags || e->initialize.model.occurrence != 2 ||
      e->initialize.model.model.part_count != 31 || e->resource.file_extent != 5366464u ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      word(p + 0x564) != 0x245 || word(p + 0x1648) != 0x245 || word(p + 0x164c) || p[0x1650] != 1 ||
      p[0x1651] != 13 || half(p + 0x640) != 13 || p[0x17c3] || half(p + 0x2f4) != 0x100 || p[0x2f6] != 2 ||
      p[0x2f7] != 2 || !positive_hp(p) || gh_enemy_timers_weapon_kind(&s->enemy->timers) ||
      s->enemy->timers.held || gh_enemy_timers_room_weapon(&s->enemy->timers))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return m->motion.frames == 51 && bound_recovery_row(s, 0xbd8) &&
         completed_registered_motion_call(s, 0, 0, 0) && completed_interval_sample(m, p, 0);
}

/* REL1110: the carrier crosses the ledge using 240604/24096C,
 * the default 104 and 10C rows even after TXE changes 204 to 22B. */
static int r300_carrier_jump(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x240548 || half(p + 0x2f4) != 0x7500 || p[0x2f6] > 3 || p[0x2f7] ||
      !r300_street_owner(s, p) || half(p + 0x640) || word(p + 0x564) != 0x22b || !r300_home_equipment(s) ||
      word(p + 0x6ec))
    return 0;
  if (!p[0x2f6])
    return r300_destination_bound(s, 0x22b);
  return completed_registered_motion_call(s, 0, 3, 0) &&
         bound_recovery_row(s, p[0x2f6] == 3 ? 0x10c : 0x104);
}
static int r300_area2_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p))
    return 0;
  const unsigned stamp = s->enemy->entry.request.entry_number;
  return stamp == 12 || stamp == 18 || stamp == 5 || stamp == 6 || stamp == 9;
}

static int street_turn_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r300_street_owner(s, p) || !r300_home_equipment(s))
    return 0;
  const unsigned dep = word(p + 0x564);
  return dep == 0x200 || dep == 0x22b || dep == 0x205 || dep == 0x21e || dep == 0x22f || dep == 0x245;
}
/* Original2146F0/2147AC: the registered street MD0 keeps its DC/E4
 * turn C1 while both the ended and live-turn calls enter262AA8.
 * 214700 subsequently calls2705D8 only after the same turn has ended.
 * EM0B is the resource owner; runtime200 still selects the default leaf. */
static int r300_default_turn_call(const gh_enemy202_move *s, const uint8_t *p)
{
  gh_enemy_turn_rows rows;
  if (!street_turn_owner(s, p) || enemy_turn_rows(s, p, p[0x2f7], &rows) || s->enemy->timers.loose ||
      gh_enemy_timers_room_weapon(&s->enemy->timers) || word(p + 0x6ec) || s->pending_ai_pc != 0x214298 ||
      (s->substate67_stage != 56 && s->substate67_stage != 59 && s->substate67_stage != 60 &&
       s->substate67_stage != 61) ||
      !completed_registered_motion_call(s, 0, 5, 0) ||
      (!bound_recovery_row(s, rows.negative) && !bound_recovery_row(s, rows.positive)) ||
      !s->runtime.motion->motion.frames || s->runtime.motion->step_stage ||
      s->runtime.motion->sequence_stage || s->runtime.motion->sequence_pending ||
      !completed_interval_sample(s->runtime.motion,p,0))
    return 0;
  return (word(p + 0x2f4) & ~0x01000000u) == 0x10800u ||
         (!word(p + 0x2f4) && r702_issued_attack_ended_sample(s->runtime.motion, p));
}

/* R501 REL21F0 creates the next surviving deck wave with appearance 24.
 * 20FEC8 starts its C1 at 7 - (stamp & 7). Phase 2 can call 2705D8
 * immediately after the timed Goto, before a zero-start idle is bound. */
static int r501_deck_arrival_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x20fbb8 || s->substate67_stage != 93 || !s->enemy ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || word(p + 0x2f4) != 0x20100u || p[0x17c3])
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_enemy_request *r = &e->request;
  if (!e->b.work || e->b.work->room != 0x501 || r->object_kind != 0x21c || r->appearance != 24 ||
      !gh_enemy_stage5_is_cem00_entry(r, 0x501) || p != e->object.view.bytes || p[0x1650] != 24 ||
      half(p + 0x640) != r->entry_number || p[0x1651] != r->entry_number ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !registered_stage6_owner(s,p) ||
      gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  unsigned exchange = 0;
  uint32_t dep = r->dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, r->dependency_flags, &exchange, &dep);
  unsigned row = gh_enemy_timers_weapon_kind(s->runtime.timers)==0x368?0x44c:
                 gh_enemy_appearance24_offset_0020fec8(dep);
  return row && word(p + 0x564) == dep && bound_recovery_row(s, row) &&
         completed_registered_motion_call(s, bits((float)(7u - (r->entry_number & 7u))), 0, 0);
}
/*437980 dispatches202/203/216/229 to6C4,22A to one MT
 * parity choice6C4/700, and24B to724. Keep the issued invocation
 * through221718's shared combo update and2705D8 return. */
static int r501_deck_combo16_pair(const gh_enemy202_move *s)
{
  if (!s || !s->runtime.motion || !gh_r501_deck_native_binding(&s->runtime.motion->b) ||
      !registered_stage6_owner(s, s->runtime.entry->object.view.bytes) ||
      !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const uint32_t dep = word(s->runtime.entry->object.view.bytes + 0x564);
  const unsigned rows[] = {0x6c4, 0x700, 0x724};
  for (unsigned i = 0; i < 3; i++) {
    const unsigned row = rows[i];
    if ((row == 0x700 && dep != 0x22a) || (row == 0x724 && dep != 0x24b) || (row == 0x6c4 && dep == 0x24b))
      continue;
    const uint8_t *r = m->b.resource;
    if (m->motion.offset == word(r + row) &&
        (m->sequence_offset == word(r + row + 4) ||
         m->sequence_offset == word(r + (row == 0x700 ? 0x6cc : row + 8))))
      return 1;
  }
  return 0;
}
static int r501_deck_combo16_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x21fd50 || p[0x17c3] || p[0x2f7] ||
      !gh_r501_deck_native_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s) ||
      gh_enemy_timers_weapon_kind(s->runtime.timers))
    return 0;
  const unsigned dep = word(p + 0x564);
  if (dep != 0x202 && dep != 0x203 && dep != 0x216 && dep != 0x229 && dep != 0x22a && dep != 0x24b)
    return 0;
  const unsigned stage = s->substate67_stage;
  const int active = half(p + 0x2f4) == 0x1600 && p[0x2f6] <= 1;
  if (!active && !((stage >= 203 && stage <= 206) || (stage >= 5 && stage <= 38)))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (active && !p[0x2f6] && stage == 200 && c->active && !c->complete) {
    const unsigned row = s->reaction_resource_offset;
    if ((row != 0x6c4 && row != 0x700 && row != 0x724) || (row == 0x700 && dep != 0x22a) ||
        (row == 0x724 && dep != 0x24b) || (row == 0x6c4 && dep == 0x24b) ||
        (s->substate67_phase != 4 && s->substate67_phase != 8))
      return 0;
    const unsigned seq = row == 0x700 && s->substate67_phase == 8 ? 0x6cc : row + s->substate67_phase;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, seq, 0,
                                                      10, 0, 1);
  }
  if (r501_deck_combo16_pair(s))
    return 1;
  if (!active || p[0x2f6] || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  return bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x660);
}
/*435D60 uses the same66C/674 (or typed right-hand464/46C)
 * invocation already driven by the shared2147D0 handler. */
static int r501_deck_sidestep_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x2147d0 ||
      !gh_r501_deck_native_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s) || p[0x17c3])
    return 0;
  const unsigned stage = s->substate67_stage, dep = word(p + 0x564);
  const int attached = gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x368;
  const unsigned left = gh_enemy_sidestep_row(dep, 0, attached),
                 right = gh_enemy_sidestep_row(dep, 1, attached);
  const int active = half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2;
  if (!active && stage != 106 && stage != 109 && !(stage >= 5 && stage <= 32))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (active && !p[0x2f6] && stage == 103 && c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, left,
                                                      left + 4, 0, 10, 0, 1) ||
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, right,
                                                      right + 4, 0, 10, 0, 1);
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (bound_recovery_row(s, left) || bound_recovery_row(s, right))
    return 1;
  if (!active || p[0x2f6])
    return 0;
  unsigned seq = 0;
  const unsigned walk = gh_r501_deck_walk_row(&s->runtime.motion->b, &seq);
  const gh_actor_motion *m = s->runtime.motion;
  return bound_recovery_row(s, gh_enemy_home_row(dep, 0, 1, attached)) ||
         bound_recovery_row(s, gh_enemy_home_row(dep, 1, 1, attached)) ||
         (walk && m->motion.offset == word(m->b.resource + walk) &&
          (m->sequence_offset == word(m->b.resource + seq) ||
           m->sequence_offset == word(m->b.resource + walk + 4)));
}
/*435500 and213A58 preserve the deck's own dependency walk,
 * with typed368 selecting the original4B8/4BC override. */
static int r501_deck_approach_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || (s->pending_ai_pc != 0x213710 && s->pending_ai_pc != 0x2130c8) ||
      !gh_r501_deck_native_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s) || p[0x17c3] || p[0x2f7])
    return 0;
  const int creep = s->pending_ai_pc == 0x2130c8;
  const int attached = gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x368;
  unsigned seq = 0, row = gh_r501_deck_walk_row(&s->runtime.motion->b, &seq);
  if (creep)
    row = gh_enemy_home_row(word(p + 0x564), 1, 0, attached);
  if (!row)
    return 0;
  seq = row + 4; /*213794 usesC4; only218D5C usesC8.*/
  const int active = half(p + 0x2f4) == (creep ? 0x500 : 0x600) && p[0x2f6] <= 1;
  const unsigned stage = s->substate67_stage;
  const int choosing = creep ? (stage >= 187 && stage <= 191) : (stage >= 78 && stage <= 81);
  if (!active && !(choosing || (stage >= 5 && stage <= 32)))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (active && !p[0x2f6] && c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, seq, 0,
                                                      10, 0, 1);
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (m->motion.offset == word(m->b.resource + row) && m->sequence_offset == word(m->b.resource + seq))
    return 1;
  return active && !p[0x2f6] &&
         (bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 1, attached)) ||
          bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 1, 1, attached)));
}

/*21262C calls262AA8 while the issued deck idle/turn still owns C1.
 * Native368 represents +6EC;366 stays in original +6F0. */
/*21262C calls262AA8 throughout the original idle/turn phase cycle,
 * including the far home-range arm. No proximity substitute is used. */
/* Retain the real released approach C1 through the common near and door tails. */
/* REL05xx GotoSwitch uses mode2, not the generic mode6 home return.
 * Its arrival219F20 and moving-ray219F20 share this exact sampled C1. */
static int r500_em0e_follow_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->pending_ai_pc != 0x218c48 || s->substate67_stage < 95 || s->substate67_stage > 104 ||
      s->runtime.entry != e || m != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      e->object.view.bytes != p || !gh_r500_em0e_resource(&m->b) || !positive_hp(p) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      (word(p + 0x16c4) != 2 && word(p + 0x16c4) != 6) || p[0x17c3] > 1 || p[0x2f7] ||
      (half(p + 0x2f4) != 0x1300 && half(p + 0x2f4) && half(p + 0x2f4) != 0x800 &&
       half(p + 0x2f4) != 0x6c00 && half(p + 0x2f4) != 0x8900) ||
      p[0x2f6] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x738) || s->runtime.timers->held ||
      s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers) ||
      !gh_r500_em0e_approach_row(m) || m->step_stage || m->sequence_stage || m->sequence_pending)
    return 0;
  const size_t seq = m->sequence_offset;
  return seq <= e->resource.file_extent && e->resource.file_extent - seq >= 0x20 &&
         completed_interval_sample(m, p, half(e->resource.bytes + seq + 0x12));
}
static int r500_em0e_approach_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->pending_ai_pc != 0x213710 || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_r500_em0e_resource(&m->b) || !positive_hp(p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || p[0x17c3] > 1 || p[0x2f7] || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x738) || s->runtime.timers->held || s->runtime.timers->loose ||
      gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  const unsigned mode = half(p + 0x2f4), dep = word(p + 0x564),
                 row = gh_enemy_stride_row(dep,0x600);
  if (mode == 0x600 && !p[0x2f6]) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return s->substate67_stage == 72 &&
             gh_actor_motion_matches_pending_enemy_call(e, c, m, row, row + 4, 0, 10, 2u * p[0x17c3], 1);
    return 1;
  }
  return ((mode == 0x600 && p[0x2f6] == 1) ||
          ((!mode||mode==0x800||mode==0x1300||mode==0x6c00||mode==0x8900)&&
    s->substate67_stage>=78&&s->substate67_stage<=81)) &&
         gh_r500_em0e_approach_row(m) != 0;
}
static int r500_em0e_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_r500_em0e_resource(&m->b) || !positive_hp(p) || s->pending_ai_pc != 0x211c08 ||
      s->substate67_stage != 46 || half(p + 0x2f4) || p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] > 1 ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x738) || s->runtime.timers->held ||
      s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || m->step_stage || m->sequence_stage ||
      m->sequence_pending)
    return 0;
  const int turning = p[0x2f6] != 1 && p[0x2f6] != 2;
  const unsigned row = gh_enemy_home_row(word(p + 0x564), turning, 1, 0);
  const size_t seq = m->sequence_offset;
  return row && bound_recovery_row(s, row) && seq <= e->resource.file_extent &&
         e->resource.file_extent - seq >= 0x20 &&
         completed_interval_sample(m, p, half(e->resource.bytes + seq + 0x12));
}
static int r501_deck_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 || half(p + 0x2f4) ||
      p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] || !gh_r501_deck_native_binding(&s->runtime.motion->b) ||
      !registered_stage6_owner(s, p) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const unsigned kind = gh_enemy_timers_weapon_kind(s->runtime.timers);
  const int attached = kind == 0x368;
  return (bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 1, attached)) ||
          bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 1, 1, attached))) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending;
}
/*435940[0F] ->214428 and435B40[0F] ->2145D4 choose
 * D48/D40 for native MD3 variant1, independently of home mode7.
 * 2146F0's false attack choice then reaches2705D8 at stage60. */
static int r101_em0f_locomotion_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *enemy = s->enemy;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (!enemy || e != &enemy->entry || m != &enemy->motion.motion || !e->b.work ||
      e->b.work->room != 0x101 || !r101_arena_em0f(enemy) || e->request.flags ||
      e->request.dependency_flags || e->request.dependency_kind != 0x20f || e->request.appearance != 6 ||
      e->initialize.model.occurrence != 3 || e->object.view.bytes != p ||
      m->b.model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] > 1 ||
 m->step_stage || m->sequence_stage || m->sequence_pending || !m->motion.frames)
    return 0;
  /* After 213EA8 translation, a clear SEQ bit 20 permits the far
  * decision mid-stride. The paired D40/D48 turn must reach its end. */
  if (s->pending_ai_pc == 0x213ea8) {
    /* CHOOSE_ENDED may clear all four mode bytes before root translation
   * triggers CHOOSE_FAR on the same wrapped sample. */
    const int wrapped_far = !word(p + 0x2f4) && !p[0x1864] && s->substate67_stage == 207 &&
                            !(half(p + 0x3ac) & 0x20u) && number(word(p + 0x618)) > 9.0f;
    if ((!wrapped_far && (half(p + 0x2f4) != 0x700 || p[0x2f6] != 1 || p[0x2f7] > 1)) || word(p + 0x6ec) ||
        !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
        !bound_recovery_row(s, gh_enemy_chase_motion_row_00213ea8(0x20f)))
      return 0;
    /* The D08 loop also selects a new action on wrap, before the
   * translation and distance gates, including the grenade escape. */
    if (s->substate67_stage == 203 || wrapped_far)
      return (word(p + 0x16c4) == 0 || word(p + 0x16c4) == 7) && p[0x436] == 1 && (m->motion.flags & 1u) &&
             m->motion.frames == 40 && m->step_dt > 0 && m->sequence_time > 39.0f - m->step_dt &&
             m->sequence_time <= 39.0f && number(word(p + 0x430)) > 0 &&
             number(word(p + 0x430)) <= m->step_dt;
    return (word(p + 0x16c4) == 0 || word(p + 0x16c4) == 7) && !p[0x2f7] && s->substate67_stage == 207 &&
           !(half(p + 0x3ac) & 0x20u) && number(word(p + 0x618)) > 9.0f;
  }
  if (word(p + 0x16c4))
    return 0;
  if (word(p + 0x2f4) != 0x01010800u || s->pending_ai_pc != 0x214298 || s->substate67_stage != 60 ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) ||
      (!bound_recovery_row(s, 0xd40) && !bound_recovery_row(s, 0xd48)))
    return 0;
  return card_attack_ended(m, p, m->motion.frames, 0);
}

/* 219EAC/219F2C: a clear player ray may choose before the looping
 * D10 ends. Prove that issued walk sample; do not invent a terminal frame. */
static int r201_solo_goto_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r201_solo_resource(&s->runtime.motion->b) || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      s->pending_ai_pc != 0x218c48 || (s->substate67_stage != 102 && s->substate67_stage != 104) ||
      word(p + 0x2f4) != 0x11300u || word(p + 0x16c4) != 2 || word(p + 0x16c0) ||
      !(word(p + 0x16d4) & 1u) || p[0x17c3] > 1 || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x708) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_stage || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
      !bound_recovery_row(s, 0xd10) || s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending)
    return 0;
  return completed_interval_sample(s->runtime.motion, p, 0);
}

/* 4352E0[20F] ->213310: the five real EM08 MD3 units creep on
 * D00/D04. Preserve the old idle until the pending native bind commits. */
static int r201_solo_creep_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r201_solo_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      half(p + 0x2f4) != 0x500 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 || word(p + 0x6e4) ||
      word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708) || s->enemy->timers.held ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage == 180 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0xd00,
                                                      0xd04, 0, 10, 2u * p[0x17c3], 1);
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !completed_interval_sample(m, p, 0))
    return 0;
  return bound_recovery_row(s, 0xd00) ||
         (!s->substate67_stage &&
          (bound_recovery_row(s, 0xcf8) || bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20)));
}

/*246C90 returns while its real C1 is still running when no live
 * cEma2 remains, or when the existing escape/override fields demand it. */
static int r500_appearance1a_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || e->b.work->room != 0x500 || s->pending_ai_pc != 0x246698 ||
      (s->substate67_stage != 124 && s->substate67_stage != 107) || s->runtime.entry != e ||
      m != &s->enemy->motion.motion || e->object.view.bytes != p ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x500) || e->request.appearance != 0x1a ||
      half(p + 0x2fe) != 0x20e || half(p + 0x2f4) != 0x9000 || p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] > 1 ||
      !positive_hp(p) || word(p + 0x6ec) || s->enemy->timers.held ||
      gh_enemy_timers_weapon_kind(&s->enemy->timers) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || e->resource.file_extent != 4921664u ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || m->step_stage || m->sequence_stage ||
      m->sequence_pending)
    return 0;
  const unsigned dep = word(p + 0x564), active = p[0x2f6] >= 2;
  if (dep != 0x203 && dep != 0x24b && dep != 0x20a)
    return 0;
  const size_t row = active ? (dep == 0x20a ? 0xc54 : 0x504) : (dep == 0x20a ? 0xbf8 : 0x43c);
  static const uint32_t samples[] = {0,          0x41f00000, 0x41700000, 0x42340000,
                                     0x41200000, 0x42200000, 0x40a00000, 0x41c80000};
  const uint32_t start = active ? 0 : samples[e->request.entry_number & 7u];
  return m->bound && m->complete && m->sequence_valid && m->start_frame_bits == start &&
         m->blend_frames == 10 && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(e, m, 2, active ? 0 : 1, start) &&
         m->motion.offset == word(e->resource.bytes + row) &&
         m->sequence_offset == word(e->resource.bytes + row + 4);
}
/* 20FBB8/210A48 can leave the original waiting entry before its
 * waiting C1 ends. This is the actual93 caller, not an attack/end gate.
 * The exact initial EMS MD0/MD4/MD3 registration supplies each own row;
 * no REL13C8 or later reinforcement is admitted here. */
static int r600_initial_entry_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || !e->b.work || e->b.work->room != 0x600 || e->request.object_kind != 0x20d ||
      e->request.appearance || !gh_r600_initial_resource_state(&m->b,0) ||
      e->resource.kind != 0x20d || !e->resource.file_extent_known || e->resource.file_extent != 5121344u ||
      e->resource.file_extent > e->resource.size || m->b.model != &e->initialize.model.model ||
      m->b.model->part_count != 30 || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || s->pending_ai_pc != 0x20fbb8 ||
      s->substate67_stage != 93 || half(p + 0x2f4) != 0x100 || p[0x2f6] != 2 || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->loose ||
      gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  /*21058C tests the right-hand6EC, not the separately registered left366.
   * The initial EMS certificate fixes which native rows request that shield. */
  if (s->runtime.timers->held) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(s->runtime.timers);
    gh_object_view resource;
    if (gh_enemy_timers_weapon_kind(s->runtime.timers) != 0x366 ||
        !gh_enemy_entry_model_requests_weapon(m->b.model, 0x366) ||
        !gh_registered_equipment_owner(e, held, 0x366) ||
        !gh_registered_equipment_resource(held->weapon, &resource))
      return 0;
  } else if (gh_enemy_timers_weapon_kind(s->runtime.timers))
    return 0;
  /*4331E0: default201/228→20FCA8(98),21A/22C→20FCE8(10A8),
   *210 without00200000→20FDF8(CF8). All are the actual sampled
   *zero-blend entry call, not an ended-attack approximation. */
  const unsigned dep = word(p + 0x564), row = dep == 0x201 || dep == 0x228                      ? 0x98
                                              : dep == 0x21a || dep == 0x22c                    ? 0x10a8
                                              : dep == 0x210 && !(word(p + 0x1644) & 0x200000u) ? 0xcf8
                                                                                                : 0;
  return row && completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) && bound_recovery_row(s, row) &&
         m->motion.frames == (row == 0x98     ? 101u
                              : row == 0x10a8 ? 121u
                                              : 41u) &&
         !m->step_stage && !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
}

/* REL4A0's real FF Zippo holder reaches436F00[2]->219F20 with
 * its supplied-hand4F4 C1 (or original C0 after losing the hand).
 * 219434 may already have selected0800/side before this same call. */
static int r607_lighter_goto_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_r607_lighter_resource(&m->b) || !registered_stage6_owner(s, p) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      s->pending_ai_pc != 0x218c48 || word(p + 0x16c4) != 2 ||
      (s->substate67_stage != 102 && s->substate67_stage != 104) ||
      !((half(p + 0x2f4) == 0x1300 && p[0x2f6] == 1 && !p[0x2f7]) ||
        (half(p + 0x2f4) == 0x800 && !p[0x2f6] && p[0x2f7] <= 1)) ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->loose ||
      gh_enemy_timers_room_weapon(s->runtime.timers) || !completed_registered_motion_call(s, 0, 10, 0) ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->step_stage || m->sequence_stage ||
      m->sequence_pending)
    return 0;
  const unsigned held = gh_enemy_timers_weapon_kind(s->runtime.timers);
  if (held && held != 0x3b7)
    return 0;
  return bound_recovery_row(s, held == 0x3b7 ? 0x4f4 : 0xc0);
}

static gh_actor_motion_status evade_player_clear_00273960(gh_enemy202_move *, uint8_t *, int *);
static void enemy_decision(uint8_t *, uint8_t, uint8_t, uint8_t);

/* 2709B0 indexes by active dependency, independently of room and model.
 * Selecting from the user's table also covers out-of-range dependencies
 * via the original unsigned default. Never execute a guest address. */
gh_actor_motion_status gh_enemy_pending_choice_002709a4(const void *elf, size_t bytes, uint32_t dependency,
                                                        uint16_t player_mode, float distance_squared,
                                                        gh_game_mt *random, gh_enemy_pending_choice *out,
                                                        uint32_t *frontier)
{
  if (!out || !frontier || !random)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0;
  uint32_t target;
  if (!dependency_target(elf, bytes, dependency, 0x205, 0x7a, 0x445e20, 0x2709e0, &target)) {
    *frontier = 0x2709d4;
    return GH_ACTOR_MOTION_BOUNDS;
  }
  const int busy = player_mode == 0x501 || player_mode == 0x601; /* 12C4F0 */
  const gh_enemy_pending_choice face = {0}, follow = {0x6c, 0, 0}, step = {0xa, 1, 0};
  gh_enemy_pending_choice result = face;
  uint32_t draw;
  switch (target) {
  case 0x2709e0:
    if (!busy)
      result = follow;
    break;
  case 0x270a04:
    /* 270A24 draws before calling 12C4F0. On a clear ray the
         * caller uses 273960's destination instead of the fallback. */
    result = follow;
    if (distance_squared < 9.0f) {
      if (gh_game_mt_next_0030f348(random, &draw))
        goto rng_failed;
      result.try_evade = (draw & 1u) || busy;
    }
    break;
  case 0x270a74:
  case 0x270b40:
    if (busy)
      break;
    if (target == 0x270a74)
      result = follow;
    if (distance_squared < 9.0f) {
      if (gh_game_mt_next_0030f348(random, &draw))
        goto rng_failed;
      if (draw & 1u)
        result = step;
    }
    break;
  case 0x270ae0:
    if (!busy)
      result = (gh_enemy_pending_choice){0x12, 1, 0};
    break;
  case 0x270b08:
    result = busy ? (gh_enemy_pending_choice){0x4b, 0, 0} : follow;
    break;
  case 0x270b98:
    result = follow;
    if (distance_squared < 25.0f) {
      if (gh_game_mt_next_0030f348(random, &draw))
        goto rng_failed;
      if (draw & 1u)
        result = (gh_enemy_pending_choice){9, 2, 0};
    }
    break;
  default:
    *frontier = 0x2709d8;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  *out = result;
  return GH_ACTOR_MOTION_OK;
rng_failed:
  *frontier = 0x31cfe0;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_actor_motion_status attack_choice_00262aa8(gh_enemy202_move *, uint8_t *, int *);
static gh_actor_motion_status scene_item_count_002dddf8(gh_enemy202_move *, unsigned *);

/* 2706F4 runs before the dependency checks, even for a selector which
 * later ignores the pending bit. The random read precedes both vetoes. */
static gh_actor_motion_status filter_pending_002706f4(gh_enemy202_move *s, uint8_t *p)
{
  if (!p[0x1864])
    return GH_ACTOR_MOTION_OK;
  const unsigned heat = heat_category(s);
  if (!heat)
    return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
  if (heat >= 3) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&s->runtime.entry->b.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (draw & 1u)
      p[0x1864] = 0;
  }
  if (word(p + 0x16ec) || number(word(p + 0x760)) > number(0x3fc90fdb))
    p[0x1864] = 0;
  return GH_ACTOR_MOTION_OK;
}

/* 270758 branches before 445E20. A direct decision here returns before
 * 2709C0 clears the pending bit. 2919C0 counts the entire linked list. */
static gh_actor_motion_status choose_special_00270758(gh_enemy202_move *s, uint8_t *p, int *chosen)
{
  const uint32_t dependency = word(p + 0x564);
  gh_game_init_state *init = s->runtime.entry->b.init;
  uint8_t action = 0;
  *chosen = 0;
  if (dependency == 0x211) {
    if (word(p + 0x16d4) & 0x20u)
      action = 0x7f;
    else {
      static const uint16_t families[] = {0x200, 0x203, 0x227, 0x22a};
      uint32_t total = 0;
      for (size_t i = 0; i < sizeof families / sizeof *families; i++) {
        uint32_t count;
        if (gh_enemy_manager_count_dependency_002919c0(init, families[i], &count))
          return stop(s, 0x2919c0, GH_ACTOR_MOTION_UNSUPPORTED);
        total += count;
      }
      if (total < 2) {
        unsigned count;
        gh_actor_motion_status status = scene_item_count_002dddf8(s, &count);
        if (status)
          return status;
        if (count < 10)
          action = 0x84;
      }
    }
  } else if (dependency == 0x21f && number(word(p + 0x618)) > 9.0f && number(word(p + 0x16e4)) <= 0.0f) {
    uint32_t count;
    if (gh_enemy_manager_count_dependency_002919c0(init, dependency, &count))
      return stop(s, 0x2919c0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (count < 2)
      action = 0x8b;
  } else if (dependency == 0x265 && (word(p + 0x16d4) & 0x20000000u)) {
    if (!s->player || !s->player->bytes || s->player->size < 0x2f6)
      return stop(s, 0x12c4f0, GH_ACTOR_MOTION_BOUNDS);
    const uint16_t mode = half(s->player->bytes + 0x2f4);
    if (mode == 0x501 || mode == 0x601) {
      gh_actor_motion_status status = attack_choice_00262aa8(s, p, chosen);
      if (status || *chosen)
        return status;
    }
    if (p[0x1864]) {
      p[0x1864] = 0;
      action = 0x6c;
    } else if (number(word(p + 0x618)) < 12.25f) {
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
      action = 0x9e;
    } else
      action = 0x9c;
  }
  if (action) {
    enemy_decision(p, 0, action, 0);
    *chosen = 1;
  }
  return GH_ACTOR_MOTION_OK;
}

/* 21F878 -> 21F8B8 reaches the same chooser after every ordinary
 * unarmed melee sample. The selector already owns gameplay eligibility.
 * Recheck its live resource and completed call instead of inferring the
 * attack a second time from a room, placement or current difficulty. */
static int issued_melee_end_0021f8b8(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  const gh_melee_directory key = m->original_call.melee;
  const size_t row = key.motion_row, seq = key.sequence_row;
  if (!s->enemy || s->runtime.timers != &s->enemy->timers || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p || !s->state71_exit || word(p + 0x2f4) != 0x11500u ||
      p[0x17c3] > 1 || p[0x1864] > 1 || !positive_hp(p) || !registered_empty_hand(s,p) ||
      gh_enemy_timers_weapon_kind(s->runtime.timers) || !row ||
      key.dependency != word(p + 0x564) || (seq != row + 4 && seq != row + 8) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || !registered_own_motion_resource(s))
    return 0;
  const gh_object_view *r = &s->runtime.entry->resource;
  return r->bytes && seq + 4 <= r->file_extent && m->motion.offset == word(r->bytes + row) &&
         m->sequence_offset == word(r->bytes + seq) && r702_issued_attack_ended_sample(m, p);
}

static gh_actor_motion_status choose_action_00270668(gh_enemy202_move *, uint8_t *, int);

static gh_actor_motion_status choose_after_motion_002705d8(gh_enemy202_move *s, uint8_t *p,
                                                          int default_wait)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_boot_work *work=enemy->b.entry.work;
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t dependency=word(p+0x564);
    /* Original270628 handles EM6A before escape/hazard/angle selection. */
    if(dependency==0x26a)return r801_choose_002705d8(s,p);
    const int r200=gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)||
        gh_enemy205_is_r204_entry(&enemy->entry.request,work->room);
    /* The ordinary 6B/6C caller has authenticated its dispatch, model
     * and pair. End of binding alone does not mean end of playback. */
    if (default_wait) {
      if (p[0x2f6] != 1 || p[0x436] != 1 || !gh_actor_motion_ended_sample(s->runtime.motion))
        return stop(s, 0x2705d8, GH_ACTOR_MOTION_UNSUPPORTED);
      return choose_action_00270668(s, p, r200);
    }
    if (s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 110) {
      if (gh_sidestep_after_root(s->elf, s->elf_bytes, dependency) != GH_STEP_TIMED ||
          !unarmed_sidestep(s, p, 1))
        return stop(s, 0x214db8, GH_ACTOR_MOTION_UNSUPPORTED);
      return choose_action_00270668(s, p, r200);
    }
    if (s->substate67_stage == 106 && sidestep_choice_owner(s, p))
      return choose_action_00270668(s, p, r200);
    const int melee = s->pending_ai_pc == 0x21a538;
    const int melee_return = melee && s->substate67_stage == 166;
    const int ended_melee = melee_return && s->state71_exit && word(p + 0x2f4) == 0x11500u;
    const gh_melee_directory *issued =
        melee_return && s->runtime.motion ? &s->runtime.motion->original_call.melee : NULL;
    if (issued && (issued->motion_row || issued->sequence_row || issued->dependency)) {
      if (!issued_melee_end_0021f8b8(s, p))
        return stop(s, 0x2705d8, GH_ACTOR_MOTION_UNSUPPORTED);
      return choose_action_00270668(s, p, r200);
    }
    /* Other callers can enter without a 21F658 directory (including
     * shield, wide and reverse attacks). Retain their own proofs. */
    const int r101_box=r101_scenery_enemy(work,p)&&
        ((p[0x2f4]==1&&(p[0x2f5]==0x11||(!p[0x2f5]&&p[0x2f6]==1)))||(p[0x2f4]==0&&
        ((p[0x2f5]==1&&p[0x2f6]==2)||(p[0x2f5]==9&&p[0x2f6]==1)||
         p[0x2f5]==5||p[0x2f5]==6)));
    const int r101_scenery_6b=registered_scenery_6b_recovery(s,p,
        gh_enemy_timers_held_weapon(&enemy->timers),gh_enemy_timers_room_weapon(&enemy->timers));
    const int r101_gate_guard=r101_gate_exchanged_enemy(work,p)&&
        !p[0x2f4]&&((p[0x2f5]==1&&p[0x2f6]==2)||
        ((p[0x2f5]==6||p[0x2f5]==0x6b)&&p[0x2f6]==1));
    const uint16_t mode=half(p+0x2f4);
    const int r101_em0f_return=r101_arena_em0f(enemy)&&
        ((!p[0x2f7]&&((mode==0x7500&&p[0x2f6]==3)||
          ((mode==0x0500||mode==0x0600||mode==0x0900||mode==0x1500||mode==0x4b00||mode==0x6c00||mode==0x0001)&&p[0x2f6]==1)||
          (mode==0x6300&&p[0x2f6]==7)))||
         (mode==0x0800&&!p[0x2f6]&&p[0x2f7]==1&&
          s->pending_ai_pc==0x218c48&&word(p+0x16c4)==7)||
         (mode==0x0800&&p[0x2f6]==1&&(!p[0x2f7]||
          (p[0x2f7]==1&&word(p+0x16c4)==7)))||
 ((!mode||mode==0x700||mode==0x800)&&r101_em0f_locomotion_return(s,p))||
         ((mode==0x0900||mode==0x0a00)&&p[0x2f6]==1&&p[0x2f7]==1)||
         (mode==0x3400&&p[0x2f6]==1&&p[0x2f7]<=1)||
         (mode==0x1300&&p[0x2f6]==1&&p[0x2f7]<=1&&word(p+0x16c4)==7));
    const int r101_em27_return=r101_arena_em27(work,p)&&
        ((mode==0x7500&&p[0x2f6]==3)||
         ((mode==0x0500||mode==0x0600||mode==0x0700||mode==0x0800||mode==0x0900||
           mode==0x1500||mode==0x1600||mode==0x4b00||mode==0x4d00||mode==0x6c00||mode==0x0001||mode==0x0d01||mode==0x1401||
           (mode==0x0101&&word(p+0x17b4)==5))&&p[0x2f6]==1))&&
         (!p[0x2f7]||((mode==0x0700||mode==0x0800||mode==0x0900)&&p[0x2f7]==1));
    /* Original214298 calls this common selector for runtime227 as well.
     * Its zero-pending default branch is already implemented below; retain
     * unsupported pending reactions and auxiliary-object release boundaries. */
    const int registered_turn_return=dependency==0x227&&
        s->pending_ai_pc==0x214298&&mode==0x0800&&p[0x2f6]==1&&p[0x2f7]<=1&&
        registered_motion(&s->runtime)&&!p[0x1864];
    const gh_actor_motion *return_motion=s->runtime.motion;
    const int balcony_return=s->pending_ai_pc==0x240fa0&&word(p+0x2f4)==0x37600&&
        r103_balcony_actor(&enemy->entry,p)&&p[0x17c3]<=1&&
        registered_motion_invocation(s,0,3,2u*p[0x17c3],1,0)&&bound_recovery_row(s,0x10c)&&
        card_attack_ended(return_motion,p,16,0);
    const gh_object_view *return_resource=&enemy->entry.resource;
    /* 218C48 can publish the alignment turn and arrive in the same
     * update. Its 2193B4 warning clip still owns the sample. */
    const int r700_warning_turn =
        s->pending_ai_pc == 0x218c48 && s->substate67_stage == 104 && word(p + 0x2f4) == 0x01000800u &&
        (word(p+0x16d4)&1u)&&r700_warning_issued_sample(s,p);
    /* Original219F2C reaches2705D8 when the warning timer expires,
     * including an interrupted (not necessarily final-frame) row114.
     * Keep that exact released own C1 through the selector's turn handoff. */
    const int r101_warning_return =
        s->pending_ai_pc == 0x218c48 && s->substate67_stage == 104 &&
        ((mode == 0x1300 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
         (word(p + 0x2f4) == 0x01000800u && (word(p + 0x16d4) & 1u))) &&
        word(p + 0x16c4) == 7 && gh_enemy_entry_model_is_r101_wave4(return_motion->b.model) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        bound_recovery_row(s, 0x114) && return_motion->motion.frames == 33 &&
        completed_registered_motion_call(s, 0, 10, 0) && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending &&
        completed_interval_sample(return_motion, p, 0);
    const int r700_warning_return =
        s->pending_ai_pc == 0x218c48 && s->substate67_stage == 104 && mode == 0x1300 && p[0x2f6] == 1 &&
        p[0x2f7] <= 1 && word(p + 0x16c4) == 7 && r700_warning_owner(s, p) &&
        gh_r700_warning_parameters(&return_motion->b, return_motion->motion.offset,
                                   return_motion->sequence_offset, return_motion->start_frame_bits,
                                   return_motion->blend_frames, return_motion->flags) &&
        gh_actor_motion_matches_enemy_call(&enemy->entry, return_motion, 2, 1, 0) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;

    /*22ACE0 completed its exact ownC1 before2705D8. Original
     *6E4/6E8 may be empty after26A838, or still carry the certified
     *held364; the dedicated binding checks both without granting walk. */
    const int r700_throw34_return =
        s->pending_ai_pc == 0x22ace0 && s->substate67_stage == 205 && mode == 0x3400 && p[0x2f6] == 1 &&
        p[0x2f7] <= 1 && gh_r700_em0f_throw_binding(&return_motion->b) &&
        return_motion->blend_frames == 3 && !return_motion->start_frame_bits &&
        return_motion->flags == 2u * p[0x17c3] &&
        gh_actor_motion_matches_enemy_call(&enemy->entry, return_motion, 2, 1, 0) &&
        return_motion->motion.offset == word(return_resource->bytes + (p[0x2f7] ? 0xdd0 : 0xdc4)) &&
        return_motion->sequence_offset ==
            word(return_resource->bytes + (p[0x2f7]                ? 0xdd4
                                           : heat_category(s) == 5 ? 0xdcc
                                                                   : 0xdc8)) &&
        return_motion->motion.frames && !(return_motion->motion.flags & 1u) && p[0x436] &&
        number(word(p + 0x430)) == (float)(return_motion->motion.frames - 1) &&
        isfinite(return_motion->sequence_time) &&
        return_motion->sequence_time == (float)(return_motion->motion.frames - 1) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    /* 25915C's ended37-frame scenery recoil calls2705D8 at2591AC.
     * The sender/Take may already have expired; the issued C1 and its
     * committed10-point ledger authenticate this registered MD0 return. */
    /*The real non-player10-power receipt completed258D80's own
     *5F8/600 front recoil.2705D8 retains its original decision order. */
    /*2591AC follows the actual ended1778/1780 call. The transient
     *projectile Take may be gone; retain the paid20 ledger and own C1. */
    const int r403_contact_recoil_return =
        s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 && word(p + 0x2f4) == 0x11101u &&
        gh_r403_em08_contact_recoil_parameters(
            &return_motion->b, return_motion->motion.offset, return_motion->sequence_offset,
            return_motion->start_frame_bits, return_motion->blend_frames, return_motion->flags) &&
        !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, 0x1778) || bound_recovery_row(s, 0x1780)) &&
        card_attack_ended(return_motion, p, bound_recovery_row(s, 0x1778) ? 39u : 43u, 0) &&
        completed_interval_sample(return_motion, p, 0);
    const int r802_body_recoil_return =
        s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 && word(p + 0x2f4) == 0x11101u &&
        positive_hp(p) && dependency == 0x23a &&
        gh_r802_body_recoil_parameters(&return_motion->b, return_motion->motion.offset,
                                       return_motion->sequence_offset, return_motion->start_frame_bits,
                                       return_motion->blend_frames, return_motion->flags) &&
        !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int registered_counter_body_return=s->pending_ai_pc==0x258d80&&s->state1_phase==12&&
        word(p+0x2f4)==0x11101u&&!p[0x1864]&&!p[0x17c3]&&positive_hp(p)&&
        registered_balcony_unarmed(s,p)&&!invalid_registered_motion_witness(s)&&
        !return_motion->b.borrowed_resource_snapshot_known&&s->wait_resource.owner&&
        same_wait_resource(s,&enemy->entry)&&word(p+0x17b4)==10&&
        word(p+0x17ac)==half(p+0x54a)+10u&&word(p+0x17ac)<=half(p+0x548)&&
        (word(p+0x16d0)&~0x800u)==0x04200002u&&word(p+0x16d4)==0x08000000u&&
        word(p+0x16e8)<=200u&&word(p+0x16ec)<=300u&&
        completed_registered_motion_call(s,0,3,0)&&
        (bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600))&&
        card_attack_ended(return_motion,p,37,0);
    int registered_short_return=0;
    if(melee&&word(p+0x2f4)==0x00011500u&&p[0x1864]<=1&&
       (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
        gh_enemy_entry_model_is_placed_em27(&enemy->entry.initialize.model.model)||
        registered_gate_unarmed(s,p)||r103_balcony_actor(&enemy->entry,p))){
        const uint8_t *record=NULL;
        /* 21F8B8 consumes the ended 6B8/6C0 call, independently of its frame-one EST. */
        if(return_motion&&return_resource->file_extent>=0x6c4&&
           return_motion->motion.offset==word(return_resource->bytes+0x6b8))
            registered_short_return=s->substate67_stage==166&&s->state71_exit&&
                return_motion==&enemy->motion.motion&&return_motion->b.model==&enemy->entry.initialize.model.model&&
                return_motion->b.model->motion_owner==return_motion&&card_attack_ended(return_motion,p,176,0xd0)&&
                gh_effect_registered_em27_long_source(return_motion->b.model,&enemy->entry.object.view);
        else if(return_motion&&(r103_balcony_actor(&enemy->entry,p)||registered_gate_unarmed(s,p)||
                gh_effect_r101_em27_attack_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view))){
            const gh_em27_short_attack *r=gh_em27_short_pair(return_motion->b.resource,
                return_motion->b.resource_bytes,return_motion->motion.offset,return_motion->sequence_offset,NULL);
            registered_short_return=r&&s->substate67_stage==166&&s->state71_exit&&
                registered_em27_attack_sample(s,p)&&card_attack_ended(return_motion,p,r->frames,r->end_flags);
        }
        else registered_short_return=registered_attack_sequence(s,&record);
    }
    /* 2310AC follows only a nonzero 157C18 return. Runtime 227 uses the
     * default 1B8/1BC pair and the 445E20 selector table's 2709E0 path. */
    const int linked_turn_return=s->pending_ai_pc==0x230f20&&s->substate67_stage==233&&
        word(p+0x2f4)==0x00014200u&&p[0x1864]<=1&&
        (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
         ((registered_gate_unarmed(s,p)||registered_balcony_unarmed(s,p)||
           (gh_enemy_entry_model_is_r101_wave4(return_motion->b.model)&&registered_unarmed16_owner(s,p)&&
            !invalid_registered_motion_witness(s)))&&positive_hp(p)&&p[0x17c3]<=1&&
          return_motion->b.model->motion_owner==return_motion&&completed_interval_sample(return_motion,p,6)))&&
        completed_registered_motion_call(s,0,5,p[0x17c3]?2u:0u)&&bound_recovery_row(s,0x1b8)&&
        card_attack_ended(return_motion,p,61,0x10);
    /* Retain the actual completed original invocation across frame resets. */
    const int balcony_square_return=s->pending_ai_pc==0x24c3c8&&mode==1&&s->state1_phase==13&&
        registered_balcony_unarmed(s,p)&&(word(p+0x17b4)==3||word(p+0x17b4)==4||word(p+0x17b4)==6)&&
        word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&
        (bound_recovery_row(s,0x2d0)||bound_recovery_row(s,0x2d8))&&card_attack_ended(return_motion,p,11,0);
    /* 254450's fast recovery (phase 5) chooses immediately after the
     * final 5C8/5CC sample. Ordinary phase 3 takes 274FE8 instead. */
    const int em27_roll_return=s->pending_ai_pc==0x254450&&s->dispatch_pc==0x24c0f0&&
        dependency==0x227&&mode==0x801&&p[0x2f6]==5&&p[0x1864]<=1&&
        registered_em27_airborne(s,p)&&card_attack_ended(return_motion,p,25,0x10)&&
        completed_interval_sample(return_motion,p,1);
    const int registered_reaction_return=(balcony_square_return||
        (s->pending_ai_pc==0x24da80&&mode==0x0101&&s->state1_phase==13))&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&
        completed_registered_motion_call(s,0,2,p[0x17c3]?2u:0u);
    const int registered_counter_return=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        mode==0x6900&&p[0x2f6]==3&&p[0x2f7]<=1&&p[0x1864]<=1&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u);
    /*215800 may already publish16 or0A/variant1 before215C60.
     * Authenticate the outgoing10DC C1 from its issued invocation, rather
     * than reinterpreting the new variant as its original start frame. */
    const gh_actor_motion_invocation *rear_call = &return_motion->original_call;
    const int r803_rear_evade_return =
        s->pending_ai_pc == 0x214de0 && s->substate67_stage == 245 && work->room == 0x803 &&
        dependency == 0x21c && p[0x1864] <= 1 && positive_hp(p) &&
        (mode == 0xa00 || mode == 0x1600 || mode == 0x1500) && r203_held_shield(s, p) &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && bound_recovery_row(s, 0x10dc) &&
        (rear_call->start_frame_bits == 0 || rear_call->start_frame_bits == 0x40400000u) &&
        rear_call->flags == (0x40u | 2u * p[0x17c3]) &&
        completed_registered_motion_call(s, rear_call->start_frame_bits, 3, rear_call->flags) &&
        return_motion->motion.frames && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending &&
        (card_attack_ended(return_motion, p, return_motion->motion.frames, 0x20) ||
         return_motion->sequence_time >= return_motion->motion.frames ||
         ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
    const int r805_rear_evade_return =
        s->pending_ai_pc == 0x214de0 && s->substate67_stage == 245 && mode == 0xa00 && p[0x2f6] == 1 &&
        p[0x2f7] <= 1 && p[0x1864] <= 1 && gh_r805_em4f_attack_binding(&return_motion->b) &&
        registered_stage6_owner(s, p) && bound_recovery_row(s, 0x1ebc) &&
        completed_registered_motion_call(s, p[0x2f7] ? 0 : 0x40e00000u, 3,
                                         (uint16_t)(0x40u | 2u * p[0x17c3])) &&
        return_motion->motion.frames && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending &&
        (return_motion->sequence_time >= return_motion->motion.frames ||
         ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
    /*231AC0 ended its own EM44-resource reverse kick. The original
     *2705D8 return retains1200/1204 or1208 and the completedC1 receipt. */
    const int r803_reverse44_return =
        s->pending_ai_pc == 0x231ac0 && s->substate67_stage == 167 && word(p + 0x2f4) == 0x14400u &&
        !p[0x17c3] && p[0x1864] <= 1 && positive_hp(p) && work->room == 0x803 &&
        gh_enemy_mixed_matches_runtime(&enemy->entry.request, 0x803, 0x21c) && dependency == 0x21c &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && return_resource->file_extent == 5387008u &&
        gh_enemy_entry_model_has_registered_resource(return_motion->b.model) &&
        bound_attack_pair(s, (const uint16_t[]){0x1200}, 1) &&
        completed_registered_motion_call(s, 0, 3, 0) && return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int registered_evade_return =
        s->pending_ai_pc == 0x214de0 && s->substate67_stage == 245 && p[0x1864] <= 1 &&
        (r701_em2a_evade_call(s, p) || r702_armed_evade_call(s, p) || r702_plain_evade_call(s,p) || r702_md2_evade_return(s, p) ||
         registered_md1_evade_exit(s, p) ||
         (dependency == 0x227 &&
          ((enemy->entry.request.object_kind == 0x202 && return_resource->kind == 0x202) ||
           registered_balcony_unarmed(s, p)) &&
          completed_default_evade(s)));
    /* Original2357D4 returns the ended default4B call to this same selector. */
    const int paired_grab_attempt_return =
        s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
        p[0x2f7] <= 1 &&
        ((dependency == 0x252 && registered_r302_em52_owner(&s->runtime)) || r400_grab_owner(s, p) ||
         r803_em2c_grab_owner(s, p) || r702_em25_grab_owner(s, p)) &&
        completed_registered_motion_call(s, 0, 10, r803_em2c_grab_owner(s, p) ? 2u : 0u) &&
        ((bound_paired_grab_row(s, 0x1460) && completed_interval_sample(return_motion, p, 4)) ||
         (bound_paired_grab_row(s, 0x1494) && completed_interval_sample(return_motion, p, 5)));
    /*439DC0's logical20E C5C attempt returns through2357D4, not
     *the >=20F escape leaf. Retain both normal/Heat108-frame receipts. */
    const int r506_md2_grab_attempt_return =
        s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
        !p[0x2f7] && p[0x1864] <= 1 && s->state71_exit && positive_hp(p) &&
        s->runtime.entry == &enemy->entry && return_motion == &enemy->motion.motion &&
        s->runtime.timers == &enemy->timers && registered_own_motion_resource(s) &&
        gh_r506_md2_grab_parameters(&return_motion->b, return_motion->motion.offset,
                                    return_motion->sequence_offset, return_motion->start_frame_bits,
                                    return_motion->blend_frames, return_motion->flags) &&
        !invalid_registered_motion_witness(s) && completed_registered_motion_call(s, 0, 10, 0) &&
        card_attack_ended(return_motion, p, 108, 0x10) && completed_interval_sample(return_motion, p, 4);
    const int r402_grab_attempt_return = s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 &&
                                         mode == 0x4b00 && p[0x2f6] == 1 && !p[0x2f7] && s->state71_exit &&
                                         r402_md0_default_grab_owner(s, p) &&
                                         registered_default_grab_motion(s);
    const int r702_em24_grab_end = s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 &&
                                   mode == 0x4b00 && p[0x2f6] == 1 && !p[0x2f7] && s->state71_exit &&
                                   gh_r702_em24_binding(&return_motion->b) &&
                                   registered_default_grab_motion(s) && return_motion->motion.frames &&
                                   card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int em65_grab_attempt_return =
        s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
        !p[0x2f7] && s->state71_exit && r704_em65_grab_owner(s, p) &&
        completed_registered_motion_call(s, 0, 10, 0) &&
        bound_attack_pair(s, (const uint16_t[]){0x39d0}, 1) && return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int em79_grab_attempt_return = s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 &&
                                         mode == 0x4b00 && p[0x2f6] == 1 && !p[0x2f7] && s->state71_exit &&
                                         r804_em79_grab_owner(s, p);
    /*2357D4: registered R701 EM03/EM16 retains its own7CC C1
     *after the no-capture attempt ends. Use the same native return,
     *without admitting a borrowed player or a still-running approach. */
    const int r701_em03_family_grab_end =
        s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
        !p[0x2f7] && p[0x1864] <= 1 && s->state71_exit && r701_em03_family_grab_owner(s, p) &&
        registered_default_grab_motion(s) && completed_registered_motion_call(s, 0, 10, 0) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int r702_plain_grab_end =
        s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
        !p[0x2f7] && s->state71_exit && (gh_r702_plain_binding(&return_motion->b) || em17_grab_binding(&return_motion->b) ||
         gh_r301_cannon_grab_resource(&return_motion->b)) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, 0x7cc) && r702_issued_attack_ended_sample(return_motion, p);
    const int registered_grab_attempt_return =
        (s->pending_ai_pc==0x234d30&&s->substate67_stage==174&&mode==0x4b00&&p[0x2f6]==1&&
         !p[0x2f7]&&s->state71_exit&&gh_r301_em0c_grab_bound(return_motion)&&
         r702_issued_attack_ended_sample(return_motion,p)) ||
        (s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
         r700_native_grab_owner(s, p) && completed_registered_motion_call(s, 0, 10, 0)) ||
        (s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && mode == 0x4b00 && p[0x2f6] == 1 &&
         !p[0x2f7] && p[0x1864] <= 1 && dependency == 0x227 &&
         ((enemy->entry.request.object_kind == 0x202 && return_resource->kind == 0x202 &&
           completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2u : 0u)) ||
          (r103_balcony_actor(&enemy->entry, p) && registered_exchanged_grab_owner(s, p) &&
           registered_default_grab_motion(s))));
    const int r805_em4f_hold_escape_return =
        s->pending_ai_pc == 0x235db8 && s->substate67_stage == 239 && word(p + 0x2f4) == 0x54c00u &&
        !p[0x17c3] && p[0x1864] <= 1 && positive_hp(p) && (gh_r805_em4f_attack_binding(&return_motion->b) ||
          gh_r702_md2_bound_hold(return_motion,5)) &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && bound_recovery_row(s, 0xc78) &&
        completed_registered_motion_call(s, 0, 3, 0) && return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames,
          gh_r702_md2_binding(&return_motion->b)?0u:0x10u) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int registered_hold_return=s->pending_ai_pc==0x236190&&mode==0x4d00&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&registered_motion(&s->runtime)&&
        (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
         registered_exchanged_grab_owner(s,p)||r402_md0_default_grab_owner(s,p)||
         (gh_stage7_em24_short_binding(&return_motion->b)&&registered_stage6_owner(s,p)&&completed_registered_motion_call(s,0,0,0)))&&
        return_resource->file_extent>=0x520&&
        return_motion->motion.offset==word(return_resource->bytes+0x518)&&
        return_motion->sequence_valid&&return_motion->sequence_offset==word(return_resource->bytes+0x51c);
    /* 24DA14 ->2705D8 follows the sampled eleven-frame short reaction.
     * 43DB40 selects 2D0/2D8 for228 and774/77C for229; both have zero
     * interval records. Keep the actual paid3 and real held368 witness. */
    const int r205_paid_square_return =
        s->pending_ai_pc == 0x24c3c8 && mode == 1 && p[0x2f6] == 1 && !p[0x2f7] && s->state1_phase == 13 &&
        p[0x1864] <= 1 && registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) &&
        ((gh_r205_carrier_small_bound(return_motion) && completed_registered_motion_call(s, 0, 2, 0) &&
          card_attack_ended(return_motion, p, 11, 0)) ||
         (gh_r205_em1a_shield_square_resource(&return_motion->b) &&
          gh_r200_em1a_square_front_bound(return_motion) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0))) &&
        completed_interval_sample(return_motion, p, 0) && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int registered_rear_return=s->pending_ai_pc==0x24c3c8&&mode==1&&
        p[0x2f6]==3&&!p[0x2f7]&&p[0x1864]<=1&&word(p+0x17b4)==3&&
        registered_motion(&s->runtime)&&gh_effect_registered_r101_em27_short_owner(
            &enemy->entry.initialize.model.model,&enemy->entry.object.view)&&
        return_resource->file_extent>=0x548&&
        return_motion->motion.offset==word(return_resource->bytes+0x540)&&
        return_motion->sequence_valid&&return_motion->sequence_offset==word(return_resource->bytes+0x544);
    const int registered_triangle_rear_return=s->state1_phase==34&&p[0x1864]<=1&&
        registered_em27_triangle_rear_call(s,p);
    const int r301_armed_wait_return = ((s->pending_ai_pc == 0x23b968 && mode == 0x6b00) ||
                                        (s->pending_ai_pc == 0x23c620 && mode == 0x6c00)) &&
                                       s->substate67_stage == 105 && p[0x2f6] == 1 && !p[0x2f7] &&
                                       (gh_r301_cannon_armed_resource(&return_motion->b)||
                                        gh_r607_3b7_row(return_motion)==0x3e4) &&
                                       registered_stage6_owner(s, p) && bound_recovery_row(s, 0x3e4) &&
                                       completed_registered_motion_call(s, 0, 10, 0);
    const int registered_loop_wait_return =
        (r301_armed_wait_return ||
         (((s->pending_ai_pc == 0x23b968 && mode == 0x6b00) ||
           (s->pending_ai_pc == 0x23c620 && mode == 0x6c00)) &&
          s->substate67_stage == 105 && p[0x2f6] == 1 && !p[0x2f7] && !word(p + 0x744) &&
          gh_enemy_r704_model(return_motion->b.model) && registered_motion(&s->runtime) &&
          registered_own_motion_resource(s) &&
          ((word(p + 0x16d4) & 0x20000000u)
               ? bound_recovery_row(s, 0x3770)
               : (bound_recovery_row(s, 0x372c) || (mode == 0x6c00 && bound_recovery_row(s, 0x3768)))) &&
          registered_motion_invocation(s, 0, 10, 0, 1, 1))) &&
        return_motion->motion.frames &&
        /*23C3A8 tests157C18's ended result. Looping MOTs have already
         * wrapped430 to1;41C retains the sampled last frame. */
        ((return_motion->motion.flags & 1u)
             ? (p[0x436] == 1 && !return_motion->step_stage && !return_motion->sequence_stage &&
                !return_motion->sequence_pending && !half(p + 0x3ac) && return_motion->step_dt == 1 &&
                return_motion->sequence_window == 1 &&
                return_motion->sequence_time == (float)(return_motion->motion.frames - 1) &&
                word(p + 0x41c) == bits(return_motion->sequence_time) && word(p + 0x430) == 0x3f800000u)
             : card_attack_ended(return_motion, p, return_motion->motion.frames, 0));
    const int em1f_combo_return=s->pending_ai_pc==0x21fd50&&s->substate67_stage==205&&mode==0x1600&&
        p[0x2f6]==1&&!p[0x2f7]&&s->state71_exit&&r703_em1f_combo_owner(s,p);
    const int r504_charge1a_end =
        s->pending_ai_pc == 0x224090 && s->substate67_stage == 247 && mode == 0x1a00 && p[0x2f6] == 5 &&
        !p[0x2f7] && gh_em60_charge1a_row(return_motion) == 0x3114 && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && completed_interval_sample(return_motion, p, 0) &&
        card_attack_ended(return_motion, p, 33, 0);
    const int r504_combo16_end =
        s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 246 && mode == 0x1600 && p[0x2f6] == 7 &&
        !p[0x2f7] && !p[0x17c3] && s->state71_exit &&
        gh_em08_em60_melee_family(&return_motion->b) == 0x260 && registered_own_motion_resource(s) &&
        completed_registered_motion_call(s, 0, 2, 0) && bound_recovery_row(s, 0x30fc) &&
        completed_interval_sample(return_motion, p, 1) &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0);
    const int r804_combo16_end = s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 205 &&
                                 mode == 0x1600 && p[0x2f6] == 1 && !p[0x2f7] && s->state71_exit &&
                                 gh_r804_combo16_pair(return_motion);
    const int r804_side4a_end = s->pending_ai_pc == 0x2349f8 && s->substate67_stage == 216 &&
                                mode == 0x4a00 && p[0x2f6] == 1 && !p[0x2f7] && s->state71_exit &&
                                gh_r804_side4a_pair(return_motion);
    const int registered_unarmed_return =
        s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 205 && mode == 0x1600 && p[0x2f6] == 1 &&
        registered_unarmed16_owner(s, p) && p[0x1864] <= 1 &&
        (gh_r702_plain_combo_pair(&return_motion->b, return_motion->motion.offset,
                                  return_motion->sequence_offset) ||
         (!gh_r702_plain_binding(&return_motion->b) &&
          return_motion->motion.offset == word(return_resource->bytes + 0x138) &&
          (return_motion->sequence_offset == word(return_resource->bytes + 0x13c) ||
           return_motion->sequence_offset == word(return_resource->bytes + 0x140)))) &&
        (return_motion->original_call.flags == 0 || return_motion->original_call.flags == 2) &&
        completed_registered_motion_call(s, 0, 10, return_motion->original_call.flags);
    const int r702_armed_sweep_return = s->pending_ai_pc == 0x233738 && s->substate67_stage == 186 &&
                                        s->state71_exit && mode == 0x4700 && p[0x2f6] == 1 && !p[0x2f7] &&
                                        (r702_armed_owner(s, p)||gh_r301_armed47_bound(return_motion)||
                                         ((gh_r607_3b7_row(return_motion)==0x474||gh_r607_3b7_row(return_motion)==0x4a4))) &&
                                        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                                        (bound_recovery_row(s, 0x474) || bound_recovery_row(s, 0x4a4)||
                                         gh_r301_armed47_bound(return_motion)) &&
                                        r702_issued_attack_ended_sample(return_motion, p);
    const int r702_armed_combo_return =
        s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 186 && s->state71_exit && mode == 0x1600 &&
        p[0x2f6] == 7 && !p[0x2f7] && (r702_armed_owner(s, p)||gh_r301_armed16_row(return_motion)==0x4e0||gh_r607_3b7_row(return_motion)==0x4e0) &&
        completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) && bound_recovery_row(s, 0x4e0) &&
        r702_issued_attack_ended_sample(return_motion, p);
    const int r702_plain_long_return =
        s->pending_ai_pc == 0x2363e8 && s->substate67_stage == 215 && s->state71_exit && mode == 0x4e00 &&
        p[0x2f6] == 7 && !p[0x2f7] &&
        (gh_r702_plain_binding(&return_motion->b) || gh_r701_em16_long_binding(&return_motion->b) ||
         (gh_r501_em17_binding(&return_motion->b) && registered_own_motion_resource(s) &&
          !invalid_registered_motion_witness(s) && !enemy->timers.held && !enemy->timers.loose &&
          !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
          !enemy->timers.room_weapon_stage)) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 3, 0) &&
        bound_recovery_row(s, 0x7e0) && r702_issued_attack_ended_sample(return_motion, p);
    const int registered_armed_return=s->pending_ai_pc==0x21fd50&&s->substate67_stage==186&&
        mode==0x1600&&p[0x2f6]==7&&!p[0x2f7]&&p[0x1864]<=1&&s->state71_exit&&
        gh_enemy_armed_give_model(enemy,0x3b,half(p+0x1894))==&enemy->entry.initialize.model.model;
    /* 2141EC can choose after the same frame's ended-motion choice has
     * committed idle. Retain the original B8/BC owner across both calls. */
    /* 2141EC also chooses during the actual R702 dependency's chase C1.
     * Keep that issued pair across a second choice after the first wrote idle. */
    const int r702_armed_chase_return =
        s->pending_ai_pc == 0x213ea8 && (r702_armed_owner(s, p)||
        (gh_r607_3b7_row(return_motion)==0x45c)) && p[0x17c3] <= 1 && p[0x1864] <= 1 &&
        em02_locomotion_call(s, 1) && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending &&
        ((mode == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
          ((s->substate67_stage == 203 && stride_wrapped(return_motion, p, return_motion->motion.frames)) ||
           (s->substate67_stage == 207 && !p[0x2f7] && number(word(p + 0x618)) > 9.0f))) ||
         (!word(p + 0x2f4) && s->substate67_stage == 207 &&
          stride_wrapped(return_motion, p, return_motion->motion.frames)));
    /* Original 213EA8 returns to 2705D8 after a wrapped 1FC0 stride. */
    /*213F90 returns to the original chooser when the real stride wraps. */
    const int r805_chase_return =
        s->pending_ai_pc == 0x213ea8 && gh_r805_em4f_attack_binding(&return_motion->b) &&
        registered_stage6_owner(s, p) &&
        ((mode == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 && s->substate67_stage == 203) ||
         (!word(p + 0x2f4) && s->substate67_stage == 207)) &&
        p[0x17c3] <= 1 && p[0x1864] <= 1 && !s->runtime.timers->held && !s->runtime.timers->loose &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1ebc) &&
        (stride_wrapped(return_motion, p, return_motion->motion.frames) ||
         ((return_motion->motion.flags & 1u) && return_motion->motion.frames == 31 && p[0x436] == 1 &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending && return_motion->sequence_time <= 30.0f &&
          return_motion->sequence_time > 30.0f - return_motion->step_dt && number(word(p + 0x430)) > 0 &&
          number(word(p + 0x430)) <= return_motion->step_dt &&
          word(p + 0x41c) == bits(return_motion->sequence_time) && half(p + 0x3ac) == 0x10 &&
          completed_interval_sample(return_motion, p, 1)));
    const int r804_chase_return =
        s->pending_ai_pc == 0x213ea8 && gh_r804_entry_binding(&return_motion->b) &&
        s->runtime.entry == &enemy->entry && return_motion == &enemy->motion.motion &&
        ((mode == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 && s->substate67_stage == 203) ||
         (!word(p + 0x2f4) && s->substate67_stage == 207)) &&
        p[0x17c3] <= 1 && p[0x1864] <= 1 && positive_hp(p) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
        !s->runtime.timers->held && !s->runtime.timers->loose &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1fc0) &&
        stride_wrapped(return_motion, p, return_motion->motion.frames);
    const int r702_chase_return =
        s->pending_ai_pc == 0x213ea8 &&
        (gh_r702_native_binding(&return_motion->b) || gh_r702_em09_binding(&return_motion->b) ||
         gh_r701_walk_binding(&return_motion->b) || gh_r301_em0c_jump_resource(&return_motion->b) ||
         (gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, work->room) &&
          gh_enemy_mixed_matches_runtime(&enemy->entry.request, work->room, dependency) &&
          gh_enemy_entry_model_has_registered_resource(return_motion->b.model))) &&
        registered_stage6_owner(s, p) && !(enemy->entry.request.flags & 1u) && positive_hp(p) &&
        p[0x17c3] <= 1 && p[0x1864] <= 1 && !s->runtime.timers->held && !s->runtime.timers->loose &&
        !word(p + 0x6ec) && !word(p + 0x6f0) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, gh_enemy_chase_motion_row_00213ea8(dependency)) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending &&
        ((mode == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
          ((s->substate67_stage == 203 && stride_wrapped(return_motion, p, return_motion->motion.frames)) ||
           (s->substate67_stage == 207 && !p[0x2f7] && number(word(p + 0x618)) > 9.0f))) ||
         (!word(p + 0x2f4) && s->substate67_stage == 207 &&
          stride_wrapped(return_motion, p, return_motion->motion.frames)));
    const int r803_shield_chase_return =
        s->pending_ai_pc == 0x213ea8 && work->room == 0x803 && dependency == 0x21c &&
        r203_held_shield(s, p) && registered_own_motion_resource(s) && positive_hp(p) && mode == 0x700 &&
        p[0x2f6] == 1 && p[0x2f7] <= 1 && p[0x1864] <= 1 &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x10b8) &&
        ((s->substate67_stage == 203 && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) ||
         (s->substate67_stage == 207 && !p[0x2f7] && number(word(p + 0x618)) > 9.0f));
    /* The variant-one D08 chase loops. 214184 calls 2705D8 before
     * translating the root. 41C retains the final sample while 430
     * already names the next stride. */
    const int deck_chase_end =
        s->pending_ai_pc == 0x213ea8 &&
        ((s->substate67_stage == 203 && word(p + 0x2f4) == 0x01010700u && p[0x1864] <= 1) ||
         /* A first call can clear the mode. The distance test then
          * calls 2705D8 again on that same issued stride. */
         (s->substate67_stage == 207 && !word(p + 0x2f4) && !p[0x1864] && !(half(p + 0x3ac) & 0x20u) &&
          number(word(p + 0x618)) > 9.0f)) &&
        gh_r301_em71_escape_paid(&return_motion->b) && registered_stage6_owner_mirror(s, p, p[0x17c3]) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd08) &&
        stride_wrapped(return_motion, p, 40);
    const int registered_chase_return=s->pending_ai_pc==0x213ea8&&
        ((mode==0x0700&&p[0x2f6]==1&&p[0x1864]<=1&&
          (p[0x2f7]==1||(!p[0x2f7]&&
           (s->substate67_stage==203||(s->substate67_stage==207&&number(word(p+0x618))>9.0f))&&
           completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u))))||
         (!word(p+0x2f4)&&!p[0x1864]&&s->substate67_stage==207))&&registered_motion(&s->runtime)&&
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)&&
        return_resource->file_extent>=0xc0&&return_motion->sequence_valid&&
        return_motion->motion.offset==word(return_resource->bytes+0xb8)&&
        return_motion->sequence_offset==word(return_resource->bytes+0xbc);
    const int r700_body_return = s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 &&
                                 gh_enemy_r700_wave_body_retained(enemy) && p[0x436] &&
                                 completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      (word(p+0x564)==0x20d?(bound_recovery_row(s,0xaf4)||bound_recovery_row(s,0xafc)):
       (bound_recovery_row(s,0xf24)||bound_recovery_row(s,0xf2c)));
    const int registered_getup_return =
        s->pending_ai_pc == 0x257948 && mode == 0x0d01 && p[0x2f6] == 1 && p[0x1864] <= 1 &&
        (((dependency == 0x227 || dependency == 0x203) && registered_em00_getup_owner(s, p)) ||
         r700_wave_getup_owner(s, p) || r100_om307_getup_call(s, p, 0) ||
         (em56_recovery_owner(s, p) && gh_em56_recover_row(return_motion) &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))));
    const int em56_flip_return =
        s->pending_ai_pc == 0x259a88 && mode == 0x1401 && p[0x2f6] == 1 && em56_recovery_owner(s, p) &&
        gh_em56_recover_row(return_motion) &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac));
    const int r603_getup_end=(s->pending_ai_pc==0x257948||s->pending_ai_pc==0x259a88)&&
      s->substate67_stage==233&&r603_pair_getup_owner(s,p)&&gh_r603_pair_getup_row(return_motion)&&
      return_motion->motion.frames&&card_attack_ended(return_motion,p,return_motion->motion.frames,half(p+0x3ac));
    const int registered_flip_return =
        em56_flip_return ||
        (mode == 0x1401 && p[0x2f6] == 1 && !p[0x2f7] && p[0x1864] <= 1 &&
         r100_om307_getup_call(s, p, 1)) ||
        (s->pending_ai_pc == 0x259a88 && mode == 0x1401 && p[0x2f6] == 1 && !p[0x2f7] && p[0x1864] <= 1 &&
         dependency == 0x227 &&
         ((enemy->entry.request.object_kind == 0x202 && return_resource->kind == 0x202) ||
          (registered_balcony_unarmed(s, p) && registered_rise_flip_owner(s, p))) &&
         completed_registered_motion_call(s, 0, 3, p[0x17c3] ? 2u : 0u));
    /* 219EAC/219F20 return the issued destination walk; this does not
     * require an animation end because arrival/ray can interrupt it. */
    const unsigned r600_walk_row = gh_r600_initial_resource_state(&return_motion->b,0)&&registered_stage6_owner(s,p)&&
      (word(p+0x16c4)==2||word(p+0x16c4)==6)?0xc0:
      gh_r501_em17_binding(&return_motion->b)&&registered_stage6_owner(s,p)&&
      (word(p+0x16c4)==2||word(p+0x16c4)==6)?0x660:r600_reinforcement_walk_row(s,p);
    const gh_actor_motion_call *r600_walk_call = &s->substate67_motion;
    const int r600_walk_return =
        r600_walk_row && s->pending_ai_pc == 0x218c48 &&
        /* 218C48's facing test may already select 0800/phase0/side
         * before the same walk C1 reaches the arrival chooser. */
        ((mode == 0x1300 && p[0x2f6] == 1 && !p[0x2f7]) || (mode == 0x800 && !p[0x2f6] && p[0x2f7] <= 1)) &&
        word(p + 0x16c4) == 2 && (s->substate67_stage == 102 || s->substate67_stage == 104) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, r600_walk_row) &&
        ((r600_walk_call->active && r600_walk_call->complete && r600_walk_call->current == return_motion &&
          r600_walk_call->next.resource == return_resource->bytes &&
          r600_walk_call->motion_offset == return_motion->motion.offset &&
          r600_walk_call->candidate_offset == return_motion->sequence_offset) ||
         /* A later218C48 frame retains the actual completed original_call
          * but has no new Bind invocation. The canonical motion/resource,
          * exact660 pair, parameters and102/104 ray/arrival receipts above
          * still prove this return. Never require an invented second Bind. */
         ((gh_r501_em17_binding(&return_motion->b)||gh_r600_initial_resource_state(&return_motion->b,0)) &&
          !r600_walk_call->active && !r600_walk_call->complete &&
          !r600_walk_call->current && !r600_walk_call->next.resource && !r600_walk_call->motion_offset &&
          !r600_walk_call->candidate_offset && !r600_walk_call->start_frame_bits &&
          !r600_walk_call->blend_frames && !r600_walk_call->flags && !r600_walk_call->release_previous));
    /* Both exchanged and ordinary walkers can finish the same 488
     * pickup. The call, not the room, identifies a valid continuation. */
    const int registered_pickup_return =
        p[0x2f6] == 1 && !p[0x2f7] && p[0x1864] <= 1 && return_resource->file_extent >= 0x490 &&
        ((s->pending_ai_pc == 0x218c48 && mode == 0x1300 && registered_exchanged_pickup_owner(s, p) &&
          completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2u : 0u) &&
          return_motion->motion.offset == word(return_resource->bytes + 0xc0) &&
          return_motion->sequence_offset == word(return_resource->bytes + 0xc8)) ||
         (s->pending_ai_pc == 0x23f970 && mode == 0x7300 &&
          gh_registered_pickup_clip(s->runtime.entry, return_motion) &&
          completed_registered_motion_call(s, 0, 3, p[0x17c3] ? 2u : 0u)));
    /* 2141EC may choose again after 214184 already returned the actor to idle. */
    const int r101_em27_run_tail=r101_arena_em27(work,p)&&s->pending_ai_pc==0x213ea8&&
        !mode&&!p[0x2f6]&&!p[0x2f7]&&number(word(p+0x618))>9.0f;
    /* 20FBB8 resolves the appearance-zero draw before calling 2705D8.
     * At stage 93 the entry 98/9C still owns the actor. Retrying here
     * must not repeat the draw or substitute the later 414 exit. */
    const int escort_0d_end =
        s->pending_ai_pc == 0x216760 && s->substate67_stage == 213 && word(p + 0x2f4) == 0x70d00 &&
        (em05_locomotion_owner(s, p) || gh_r700_em24_0c_owner(&s->runtime.motion->b)) &&
        completed_registered_motion_call(
            s, 0, 3, gh_r700_em24_0c_owner(&s->runtime.motion->b) ? (uint16_t)(2u * p[0x17c3]) : 0) &&
        bound_recovery_row(s, 0x15c4);
    const int escort_0c_end =
        s->pending_ai_pc == 0x216078 && s->substate67_stage == 224 && word(p + 0x2f4) == 0x50c00 &&
        (r202_escort_owner(s, p) || gh_r700_em24_0c_owner(&s->runtime.motion->b)) &&
        completed_registered_motion_call(
            s, 0, 3, gh_r700_em24_0c_owner(&s->runtime.motion->b) ? (uint16_t)(2u * p[0x17c3]) : 0) &&
        bound_recovery_row(s, 0x162c);
    const int em08_guard_end=s->pending_ai_pc==0x229268&&s->substate67_stage==215&&
        r203_em08_guard_clip(s,p)&&card_attack_ended(return_motion,p,36,0);
    const int em08_rush_end=s->pending_ai_pc==0x2284c8&&s->substate67_stage==183&&
        word(p+0x2f4)==0x52a00u&&r203_em08_rush_clip(s,p);
    const int escort_combo_end=s->pending_ai_pc==0x2289b8&&s->substate67_stage==233&&
        half(p+0x2f4)==0x2b00&&(p[0x2f6]==1||p[0x2f6]==3)&&escort_combo_clip(s,p,p[0x2f6]==3);
    const gh_late_boss *late=gh_late_boss_placement(&enemy->entry.request,work->room);
    const int late_home=late&&late->state==1&&late->dependency==dependency&&
        s->runtime.entry==&enemy->entry&&return_motion==&enemy->motion.motion&&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
        half(p+0x640)==late->stamp&&!p[0x1650]&&p[0x1651]==late->stamp&&
        word(p+0x1644)==late->flags&&word(p+0x1648)==dependency&&!word(p+0x164c)&&
        bound_recovery_row(s,dependency==0x250?0x1a48:late->first);
    const int r702_far59_end =
        s->pending_ai_pc == 0x2380d0 && s->substate67_stage == 205 && half(p + 0x2f4) == 0x5900 &&
        p[0x2f6] == 3 && !p[0x2f7] && gh_stage7_em25_paired_binding(&return_motion->b) &&
        registered_stage6_owner(s, p) && registered_motion_invocation(s, 0, 0, 0, 1, 1) &&
        bound_recovery_row(s, 0x14a8) && r702_issued_attack_ended_sample(return_motion, p);
    const int deck_return=s->pending_ai_pc==0x218c48&&(s->substate67_stage==102||s->substate67_stage==104)&&
        word(p+0x2f4)==0x11300u&&r501_deck_walk_bound(s,p);
    /* The recovery clip is selected once at 23B968/23C620. The
     * completed C1 must still own that exact row at 2705D8. */
    int street_pair = 0;
    if (work->room == 0x300 && s->substate67_stage == 105 && (mode == 0x6b00 || mode == 0x6c00)) {
      const int six_c = mode == 0x6c00;
      if (dependency == 0x245) {
        for (unsigned row = 0xb84; row < (six_c ? 0xbb4u : 0xbccu); row += 8)
          if (bound_recovery_row(s, row))
            street_pair = 1;
      } else if (dependency == 0x200 || dependency == 0x22b) {
        street_pair = bound_default_wait(s, six_c);
      }
    }
    const int street_wait_end = (work->room == 0x300 || r304_em05_owner(s,p)) && s->substate67_stage == 105 &&
                                ((s->pending_ai_pc == 0x23b968 && mode == 0x6b00) ||
                                 (s->pending_ai_pc == 0x23c620 && mode == 0x6c00)) &&
                                p[0x2f6] == 1 && !p[0x2f7] && r300_street_owner(s, p) &&
                                r300_home_equipment(s) && completed_registered_motion_call(s, 0, 10, 0) &&
                                ((dependency == 0x205 && bound_recovery_row(s, 0x17f8)) ||
                                 ((dependency == 0x21e || dependency == 0x22f) &&
                                  (bound_recovery_row(s, 0x13e8) || bound_recovery_row(s, 0x13f0))) ||
                                 street_pair) &&
                                r702_issued_attack_ended_sample(return_motion, p);
    /* 2112F0 publishes phase 2 before its periodic 2705D8. The
     * completed idle clip still precedes the turn at this call. */
    const int street_home_end =
        s->pending_ai_pc == 0x2112f0 && s->substate67_stage == 91 && mode == 0x300 && p[0x2f6] <= 3 &&
        !p[0x2f7] && r300_street_owner(s, p) && r300_home_equipment(s) &&
        completed_registered_motion_call(s, 0, 10, 0) &&
        bound_recovery_row(s, gh_enemy_home_row(dependency, p[0x2f6] == 0 || p[0x2f6] == 3, 1, 0));
    const int street_goto_return =
        s->pending_ai_pc == 0x218c48 && (s->substate67_stage == 102 || s->substate67_stage == 104) &&
        /* 218C48 can publish turn variant 1 before checking
                                    * arrival, while the original C0/C8 is still bound. */
        (word(p + 0x2f4) == 0x11300u ||
         (dependency == 0x22b && !half(p + 0x640) && s->substate67_stage == 104 &&
          word(p + 0x2f4) == 0x01000800u && (word(p + 0x16d4) & 1u) && !word(p + 0x16c0) &&
          completed_interval_sample(return_motion, p, 0))) &&
        r300_street_owner(s, p) && r300_home_equipment(s) && r300_destination_bound(s, dependency);
    /* 214C40 is called only after the real CC/D4 end sample. */
    const int r300_md4_step_end =
        s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 106 && mode == 0x900 && p[0x2f6] == 1 &&
        p[0x2f7] < 2 && r300_street_owner(s, p) && gh_r300_md4_sidestep_bound(return_motion) &&
        p[0x436] == 1 && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending && return_motion->sequence_time >= 82 &&
        completed_interval_sample(return_motion, p, 0);
    const int r302_reinforcement_attack_end =
        melee_return &&
        r302_reinforcement_attack_owner(s, p) && gh_r302_reinforcement_attack_row(return_motion) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac));
    const int r403_follow_return =
        s->pending_ai_pc == 0x218c48 && (s->substate67_stage == 102 || s->substate67_stage == 104) &&
        r403_em06_follow_owner(s, p) && gh_r403_em06_follow_row(return_motion) && !word(p + 0x16c0) &&
        (word(p + 0x16d4) & 1u) && (word(p + 0x2f4) == 0x11300u || word(p + 0x2f4) == 0x01000800u) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending &&
        completed_interval_sample(return_motion, p, 0);
    const int exchanged_entry =
        (s->substate67_stage == 70 && r300_carrier_jump(s, p)) || r300_md4_step_end || street_wait_end ||
        street_home_end ||
        (s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
         r302_reinforcement_approach_owner(s, p, 1) && !return_motion->step_stage &&
         !return_motion->sequence_stage && !return_motion->sequence_pending &&
         completed_interval_sample(return_motion, p, 0)) ||
        (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 190 &&
         r302_reinforcement_creep_owner(s, p, 1) && !return_motion->step_stage &&
         !return_motion->sequence_stage && !return_motion->sequence_pending &&
         completed_interval_sample(return_motion, p, 0)) ||
        (s->substate67_stage == 106 && r302_reinforcement_step_owner(s, p, 1) &&
         !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending &&
         completed_interval_sample(return_motion, p, 0)) ||
        (s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
         r408_bridge_approach_owner(s, p, 1) && !return_motion->step_stage &&
         !return_motion->sequence_stage && !return_motion->sequence_pending &&
         completed_interval_sample(return_motion, p, 0)) ||
        r408_bridge_follower_return(s, p) || r408_em1d_movement_return(s, p) ||
        r304_em05_entry_return(s, p) || r300_em45_appearance1_return(s, p) || street_goto_return ||
        r300_default_turn_call(s, p) || r205_paid_square_return || r205_carrier_step_end(s, p) ||
        r205_em1a_motion_return(s, p) || r205_carrier_combo_return(s, p) ||
        r205_carrier_attack_return(s, p) || r201_guard_attack_return(s, p) ||
        r501_deck_combo16_owner(s, p) || r501_deck_approach_owner(s, p) || deck_return ||
        r501_deck_arrival_return(s, p) || r302_walk05_return(s, p) || escort11_return(s, p) ||
        escort29_return(s, p) || r202_charge_return(s, p) || em08_guard_end || em08_rush_end ||
        escort_combo_end || escort_0c_end || escort_0d_end ||
        (s->substate67_stage == 245 && (r603_d08_evade_owner(s, p) || r700_em0f_d08_evade_owner(s, p))) ||
        r202_escort_evade_end(s, p) || r202_escort_attack_end(s, p) || r202_escort_turn_end(s, p) ||
        r202_escort_locomotion_end(s, p) || r202_escort_wait_return(s, p) || r202_escort_escape_end(s, p) ||
        r202_escort_entry_return(s, p) || r206_approach_sample(s, p) || registered_creep_return(s, p) ||
        r206_jump74_return(s, p) || registered_r206_entry_return(s, p) ||
        (s->pending_ai_pc == 0x20fbb8 && s->substate67_stage == 93 &&
         word(p + 0x2f4) == (dependency == 0x252 ? 0x01020100u : 0x20100u) &&
         completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) &&
         (late_home ||
          /* R507 REL328/5C8 release the real EM1A MD0 ambush pair.
           * 4331E0[242-202]->20FCC8 issues35CC/35D0;210A48 reaches
           * this chooser with the original blend-zero C1 still live. */
          (work->room == 0x507 && enemy->entry.request.object_kind == 0x21a &&
           !enemy->entry.request.appearance && dependency == 0x242 &&
           gh_enemy_stage5_is_cem00_entry(&enemy->entry.request, 0x507) &&
           s->runtime.entry == &enemy->entry && s->runtime.motion == &enemy->motion.motion &&
           s->runtime.timers == &enemy->timers && enemy->entry.object.view.bytes == p &&
           half(p + 0x640) == enemy->entry.request.entry_number &&
           p[0x1651] == enemy->entry.request.entry_number && !p[0x1650] &&
           word(p + 0x1644) == enemy->entry.request.flags &&
           word(p + 0x1648) == enemy->entry.request.dependency_kind &&
           word(p + 0x164c) == enemy->entry.request.dependency_flags &&
           return_motion->b.model == &enemy->entry.initialize.model.model &&
           enemy->entry.initialize.model.occurrence == 0 && return_motion->b.model->part_count == 40 &&
           enemy->entry.resource.file_extent_known && enemy->entry.resource.file_extent == 5870656u &&
           registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
           gh_enemy_entry_model_has_registered_resource(return_motion->b.model) &&
           !invalid_registered_motion_witness(s) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
           !gh_enemy_timers_weapon_kind(&enemy->timers) && !enemy->timers.held && !enemy->timers.loose &&
           !enemy->timers.room_weapon_handle && bound_recovery_row(s, 0x35cc)) ||
          (r300_street_owner(s, p) && r300_home_equipment(s) &&
           bound_recovery_row(s, gh_enemy_home_row(dependency, 0, 1, 0))) ||
          (gh_r201_solo_resource(&return_motion->b) && registered_stage6_owner(s, p) &&
           bound_recovery_row(s, 0x98)) ||
          /* Original4331E0 sends all four EM17 dependencies to20FCB8,
           * MOT648 / SEQ9C. 648/64C is the Init/home pair, not this call. */
          (gh_r501_em17_binding(&return_motion->b) && registered_stage6_owner(s, p) &&
           return_resource->file_extent >= 0x64c &&
           return_motion->motion.offset == word(return_resource->bytes + 0x648) &&
           return_motion->sequence_offset == word(return_resource->bytes + 0x9c)) ||
          ((gh_enemy_stage7_is_cem00_entry(&enemy->entry.request, work->room) ||
            gh_r201_wave456_resource(&return_motion->b) ||
            /* R600 REL13C8's actual six appearance-zero reinforcements
             * reach210A48 from20FBB8 while retaining the original home C1.
             * The surrounding completed invocation and row checks still apply. */
            (work->room == 0x600 && enemy->entry.request.object_kind == 0x20d &&
             enemy->entry.request.entry_number >= 0x14 && enemy->entry.request.entry_number <= 0x19 &&
             enemy->entry.request.flags == 0x44020000u &&
             (dependency == 0x201 || dependency == 0x21a ||
              /* Stamp16's original MD0/TXE maps authored21A to runtime22C.
               * registered_stage6_owner below rederives the exact exchange. */
              (dependency == 0x22c && enemy->entry.request.entry_number == 0x16 &&
               enemy->entry.request.dependency_kind == 0x21a)) &&
             gh_enemy_stage6_is_cem00_entry(&enemy->entry.request, work->room)) ||
            (work->room == 0x608 && dependency == 0x247 &&
             gh_enemy_stage6_is_cem00_entry(&enemy->entry.request, work->room))) &&
           !enemy->entry.request.appearance && registered_stage6_owner(s, p) &&
           bound_recovery_row(
               s, gh_enemy_home_row(dependency, 0, 1, gh_enemy_timers_weapon_kind(&enemy->timers) != 0))) ||
          (enemy->entry.request.object_kind == 0x20a && !enemy->entry.request.appearance &&
           gh_enemy_stage4_is_cem00_entry(&enemy->entry.request, work->room) &&
           gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model) &&
           ((dependency == 0x240 &&
             (bound_recovery_row(s, 0x98) ||
              (gh_enemy_entry_model_requests_weapon(&enemy->entry.initialize.model.model, 0x379) &&
               gh_registered_equipment_owner(&enemy->entry, gh_enemy_timers_held_weapon(&enemy->timers),
                                             0x379) &&
               bound_recovery_row(s, 0x44c)))) ||
            ((dependency == 0x249 || dependency == 0x24e) && bound_recovery_row(s, 0x10a8)))) ||
          (dependency == 0x252 && registered_r302_em52_owner(&s->runtime) &&
           bound_recovery_row(s, 0x24ec)) ||
          (dependency == 0x227 && registered_em27_default_placement(s, p) && bound_recovery_row(s, 0x98)) ||
          (dependency == 0x20b && work->room == 0x203 &&
           gh_enemy_stage2_is_cem00_entry(&enemy->entry.request, work->room) &&
           bound_recovery_row(s, 0x828))));
    /* 2112F0 can reach 2705D8 after the periodic path check and
     * its single draw. The 98/9C home idle is still bound here. */
    const int street_home=dependency==0x227&&s->pending_ai_pc==0x2112f0&&
        s->substate67_stage==91&&word(p+0x2f4)==0x10300&&
        (registered_north_exchange(s,p)||registered_gate_unarmed(s,p))&&registered_home_002112f0(s,p);
    const int stage6_home=s->pending_ai_pc==0x2112f0&&s->substate67_stage==91&&
        half(p+0x2f4)==0x300&&(p[0x2f6]==1||p[0x2f6]==3)&&!p[0x2f7]&&
        (registered_stage6_owner(s,p)||r300_street_owner(s,p)||
         (work->room==0x406&&word(p+0x16c4)==6&&gh_r406_ranged_binding(&return_motion->b)))&&
        registered_home_002112f0(s,p);
    const int em52_turn_end=dependency==0x252&&s->pending_ai_pc==0x214298&&
        s->substate67_stage==60&&registered_r302_em52_owner(&s->runtime)&&
        (bound_recovery_row(s,0x10cc)||bound_recovery_row(s,0x10d4));
    const int em52_wait_end=dependency==0x252&&registered_r302_em52_owner(&s->runtime)&&
        ((s->pending_ai_pc==0x23b968&&mode==0x6b00)||(s->pending_ai_pc==0x23c620&&mode==0x6c00))&&
        p[0x2f6]==1&&!p[0x2f7]&&bound_recovery_row(s,0x24f4);
    const int r203_run_end=dependency==0x20b&&p[0x2f7]<=1&&
        gh_actor_motion_r203_em0b_owner(&return_motion->b)&&
        /* After 2141C0 a second 2705D8 can see the idle selector
         * written by the first decision. The issued chase pair is intact. */
        (((s->pending_ai_pc==0x213ea8&&bound_recovery_row(s,0x838)&&
           ((mode==0x700&&p[0x2f6]==1&&(s->substate67_stage==203||s->substate67_stage==207))||
            (s->substate67_stage==207&&!word(p+0x2f4)&&p[0x436]==1&&!return_motion->step_stage&&
             !return_motion->sequence_stage&&!return_motion->sequence_pending)))||
          (s->pending_ai_pc==0x2130c8&&mode==0x500&&p[0x2f6]==1&&!p[0x2f7]&&
           s->substate67_stage==190&&bound_recovery_row(s,0x830)))&&
          completed_registered_motion_call(s,0,10,p[0x17c3]?2:0));
    /*21358C/21364C choose while the issued OM361 creep454/458
     * is still live. Reuse the exact equipment/resource/C1 proof used
     * by the native walk and sidestep returns; no new attack selector. */
    const int r702_armed_creep_return =
        s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 190 && mode == 0x500 && p[0x2f6] == 1 &&
        !p[0x2f7] && r702_armed_owner(s, p) && em02_locomotion_call(s, 1) && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending;
    /*213C80 chooses while the issued OM361 walk is still live. */
    const int r702_armed_walk_return =
        s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
        (r702_armed_owner(s, p) || gh_r607_3b7_row(return_motion) == 0x4f4) &&
        mode == 0x600 && p[0x2f6] == 1 && !p[0x2f7] &&
        em02_locomotion_call(s, 1) && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending;
    const int r702_armed_step_return =
        s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 106 && mode == 0x900 && p[0x2f6] == 1 &&
        p[0x2f7] <= 2 && (r702_armed_owner(s, p)||gh_r607_3b7_row(return_motion)==0x464||
                         gh_r607_3b7_row(return_motion)==0x46c) && em02_locomotion_call(s, 1) && p[0x436] == 1 &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending;
    /*213C74 chooses inside the live840/844 walk, not after clip end.
     *24CD10/24CD5C choose after the actual paid frontal reaction. */
    const int r203_walk_end =
        dependency == 0x20b && s->pending_ai_pc == 0x213710 &&
        (s->substate67_stage == 78 || s->substate67_stage == 79) && mode == 0x600 && p[0x2f6] == 1 &&
        !p[0x2f7] && p[0x17c3] <= 1 && gh_actor_motion_r203_em0b_owner(&return_motion->b) &&
        registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && !enemy->timers.held && !enemy->timers.loose &&
        !enemy->timers.room_weapon_handle && !word(p + 0x6ec) && bound_recovery_row(s, 0x840) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending;
    const int r203_square_end =
        dependency == 0x20b && s->pending_ai_pc == 0x24c3c8 && s->state1_phase == 13 && mode == 1 &&
        p[0x2f6] == 1 && !p[0x2f7] && p[0x1864] <= 1 && r203_em0b_square_response(s, p) &&
        registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) &&
        (bound_recovery_row(s, 0x9b0) || bound_recovery_row(s, 0x9b8) || bound_recovery_row(s, 0x9c0)) &&
        completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) && return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int r203_miss_end=dependency==0x20b&&s->pending_ai_pc==0x224a28&&
        s->substate67_stage==87&&word(p+0x2f4)==0x51b00&&gh_actor_motion_r203_em0b_owner(&return_motion->b)&&
        completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&bound_recovery_row(s,0x96c);
    const int mixed_walk_end =
        work->room == 0x803 && dependency == 0x244 && mode == 0x1300 && s->pending_ai_pc == 0x218c48 &&
        (s->substate67_stage == 102 || s->substate67_stage == 104) && p[0x2f6] == 1 && !p[0x2f7] &&
        !p[0x17c3] && word(p + 0x16c4) == 3 &&
        gh_enemy_mixed_matches_runtime(&enemy->entry.request, 0x803, dependency) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 0) &&
        bound_recovery_row(s, 0x35d4);
    /*214700 returns an ended turn to the same2705D8 selector.
     * The issued C1, native owner and end sample survive until that call. */
    const int r203_turn_end =
        dependency == 0x20b && s->pending_ai_pc == 0x214298 && s->substate67_stage == 60 && mode == 0x800 &&
        p[0x2f6] == 1 && p[0x2f7] <= 1 && gh_actor_motion_r203_em0b_owner(&return_motion->b) &&
        registered_motion(&s->runtime) && registered_own_motion_resource(s) && !word(p + 0x6ec) &&
        !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
        p[0x17c3] <= 1 && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864)) &&
        return_motion->motion.frames == 31 && p[0x436] == 1 && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending &&
        return_motion->sequence_time >= return_motion->motion.frames - 1;
    const int r203_step_end=dependency==0x20b&&s->pending_ai_pc==0x2147d0&&
        s->substate67_stage==106&&mode==0x900&&p[0x2f6]==1&&p[0x2f7]<2&&
        gh_actor_motion_r203_em0b_owner(&return_motion->b)&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&
        bound_recovery_row(s,gh_enemy_sidestep_row(0x20b,p[0x2f7]^(p[0x17c3]!=0),0));
    const int r702_armed_wait_end =
        ((s->pending_ai_pc == 0x23c620 && half(p + 0x2f4) == 0x6c00) ||
         (s->pending_ai_pc == 0x23b968 && half(p + 0x2f4) == 0x6b00)) &&
        s->substate67_stage == 105 && p[0x2f6] == 1 && !p[0x2f7] && r702_armed_owner(s, p) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x3e4) &&
        p[0x436] == 1 && !return_motion->step_stage && !return_motion->sequence_stage &&
        !return_motion->sequence_pending && return_motion->motion.frames &&
        return_motion->sequence_time >= return_motion->motion.frames - 1;
    int r702_md2_wait_end = 0;
    if ((s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) && s->substate67_stage == 105 &&
        p[0x2f6] == 1 && !p[0x2f7] &&
        (gh_r702_md2_binding(&return_motion->b)||gh_r700_em0d25_owner(&return_motion->b)) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        r702_issued_attack_ended_sample(return_motion, p))
      for (unsigned row = 0xb84; row < (s->pending_ai_pc == 0x23c620 ? 0xbb4u : 0xbccu); row += 8)
        if (bound_recovery_row(s, row))
          r702_md2_wait_end = 1;
    const int r202_wait_end=dependency==0x251&&s->substate67_stage==105&&
        ((s->pending_ai_pc==0x23b968&&mode==0x6b00)||(s->pending_ai_pc==0x23c620&&mode==0x6c00))&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&gh_actor_motion_bound_r202_recovery(return_motion);
    const int r203_wait_end=(gh_r403_em06_resource(&return_motion->b,0)||work->room==0x203||(work->room==0x803&&dependency==0x21c&&
        gh_enemy_mixed_matches_runtime(&enemy->entry.request,0x803,dependency)))&&
        ((s->pending_ai_pc==0x23b968&&mode==0x6b00)||(s->pending_ai_pc==0x23c620&&mode==0x6c00))&&
        p[0x2f6]==1&&!p[0x2f7]&&s->substate67_stage==105&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&
        ((dependency==0x20b&&gh_actor_motion_r203_em0b_owner(&return_motion->b)&&
          (bound_recovery_row(s,0x1e4c)||bound_recovery_row(s,0x1e54)))||
         (dependency==0x208&&gh_actor_motion_r203_em08_owner(&return_motion->b)&&bound_recovery_row(s,0x1ea0))||
         (dependency==0x21c&&r203_held_shield(s,p)&&
          (bound_recovery_row(s,0x13e8)||bound_recovery_row(s,0x13f0))));
    const int em25_pickup_end =
        gh_r702_em25_binding(&return_motion->b) && registered_own_motion_resource(s) &&
        word(p + 0x16c4) == 8 && p[0x17c3] <= 1 && !p[0x2f7] && !return_motion->step_stage &&
        !return_motion->sequence_stage && !return_motion->sequence_pending &&
        ((s->pending_ai_pc == 0x218c48 && mode == 0x1300 && p[0x2f6] == 1 &&
          (s->substate67_stage == 102 || s->substate67_stage == 104) && bound_recovery_row(s, 0x3ca0) &&
          completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) ||
         (s->pending_ai_pc == 0x23f970 && mode == 0x7300 && p[0x2f6] == 1 && s->substate67_stage == 112 &&
          p[0x436] && bound_recovery_row(s, 0x488) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])));
    const int later_wait_end=(mode==0x6b00||mode==0x6c00)&&p[0x2f6]==1&&s->substate67_stage==105&&
        p[0x436]==1&&later_recovery_owner(s,p)&&!return_motion->step_stage&&
        !return_motion->sequence_stage&&!return_motion->sequence_pending;
    const int r206_wait_end=mode==0x6b00&&p[0x2f6]==1&&s->substate67_stage==105&&p[0x436]==1&&
        registered_r206_6b_recovery(s,p)&&!return_motion->step_stage&&
        !return_motion->sequence_stage&&!return_motion->sequence_pending;
    const int r203_far_end=s->pending_ai_pc==0x225e30&&mode==0x1f00&&p[0x2f6]==1&&
        !p[0x2f7]&&s->state71_exit&&registered_r203_far_pair(s,p)&&
        !return_motion->step_stage&&!return_motion->sequence_stage&&!return_motion->sequence_pending;
    const int em0b_attack_end=dependency==0x20b && ended_melee&&r203_melee_pair(s,p);
    /* 21F8B8 returns the completed fixed EM08 punch to 2705D8.
     * Retain its actual C1 and final SEQ10 sample, including both mirrors. */
    const int em08_attack_end = dependency == 0x208 && ended_melee && em08_em60_attack_owner(s, p, 1) == 0x208 &&
                                bound_recovery_row(s, 0x15dc) &&
                                card_attack_ended(return_motion, p, 37, 0x10);
    /* Original21F878 checks the actual ended call before21F8B8 ->2705D8.
     * Check the completed EM1F or EM79 motion and its sequence. */
    const int late_attack_end =
        (dependency == 0x21f || dependency == 0x279) && ended_melee &&
        (dependency == 0x21f ? r703_em1f_attack_owner(s, p, 1) : em42_attack_owner(s, p)) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    /*21F878 ->21F8B8 returns every ended native201 default melee row.
     * Reuse the same R600 resource/call owner as21A538, not a stamp list. */
    const int r600_melee_end =
        ended_melee && r600_em01_attack_owner(s, p) && return_motion->motion.frames &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac));
    /*21F8B8 returns the actual ended EM1E/MD4 attack to2705D8. */
    /*2330B4 returns this real51-frame wide C1 to2705D8 after root
     * rotation/translation. It is independent of the21A538 attack selector. */
    const int em24_wide_end=s->pending_ai_pc==0x232500 && s->substate67_stage==166 &&
       s->state71_exit && r700_em24_wide_owner(s,p) && return_motion->motion.frames==37 &&
       p[0x436]==1 && card_attack_ended(return_motion,p,37,0x10);
    const int r702_md2_wide_end = s->pending_ai_pc == 0x232500 && s->substate67_stage == 166 &&
                                  s->state71_exit && r702_md2_wide_owner(s, p) &&
                                  return_motion->motion.frames == 51 && p[0x436] == 1 &&
                                  card_attack_ended(return_motion, p, 51, 0x10);
    const int r702_md2_attack_end =
        dependency == 0x20d && ended_melee &&
        gh_r702_md2_binding(&return_motion->b) && registered_stage6_owner(s, p) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        gh_r702_native_parameters(&return_motion->b, return_motion->motion.offset,
                                  return_motion->sequence_offset, 0, 10, (uint16_t)(2u * p[0x17c3])) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int r701_melee_end = ended_melee &&
                               r701_em2a_attack_owner(s, p, 1) &&
                               r702_issued_attack_ended_sample(return_motion, p);
    const int r701_em26_attack_end = ended_melee &&
                                     (gh_r701_em26_attack_pair(return_motion) ||
                                      r700_em0f_attack_owner(s,p)) &&
                                     r702_issued_attack_ended_sample(return_motion, p);
    const int r805_em4f_attack_end =
        ended_melee &&
        (gh_r805_em4f_attack_pair(return_motion)||gh_r301_em0c_attack_row(return_motion)) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int r702_em24_attack_end =
        s->substate67_stage == 166 && s->state71_exit && mode == 0x1500 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
        r702_em24_attack_ended_sample(s,p);
    const int r702_em25_attack_end =
        melee_return && s->state71_exit && mode == 0x1500 &&
        p[0x2f6] == 1 && p[0x2f7] <= 1 && gh_r702_em25_pair(return_motion) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10);
    const int r702_md2_locomotion_return =
        gh_r702_md2_binding(&return_motion->b) && registered_stage6_owner(s, p) && positive_hp(p) &&
        !s->runtime.timers->held && !s->runtime.timers->loose && p[0x17c3] <= 1 &&
        completed_registered_motion_call(s, 0, s->pending_ai_pc == 0x214298 ? 5 : 10, 2u * p[0x17c3]) &&
        !return_motion->step_stage && !return_motion->sequence_stage && !return_motion->sequence_pending &&
        ((s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 190 && mode == 0x500 && p[0x2f6] == 1 &&
          !p[0x2f7] && bound_recovery_row(s, 0x830)) ||
         (s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
          mode == 0x600 && p[0x2f6] == 1 && !p[0x2f7] && bound_recovery_row(s, 0x840)) ||
         /* 213F90 also returns MD2's issued 838 chase to 2705D8. */
         (s->pending_ai_pc == 0x213ea8 && p[0x1864] <= 1 && bound_recovery_row(s, 0x838) &&
          ((mode == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
            ((s->substate67_stage == 203 &&
              stride_wrapped(return_motion, p, return_motion->motion.frames)) ||
             (s->substate67_stage == 207 && !p[0x2f7] && number(word(p + 0x618)) > 9.0f))) ||
           (!word(p + 0x2f4) && s->substate67_stage == 207 &&
            stride_wrapped(return_motion, p, return_motion->motion.frames)))) ||
         (s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 106 && mode == 0x900 && p[0x2f6] == 1 &&
          p[0x2f7] <= 2 && p[0x436] == 1 &&
          (bound_recovery_row(s, 0x84c) || bound_recovery_row(s, 0x854))) ||
         (s->pending_ai_pc == 0x214298 && s->substate67_stage == 56 && mode == 0x800 && p[0x2f6] == 1 &&
          p[0x2f7] <= 1 && (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864))));
    /* 21F878 only asks whether C1 ended. Its real final flags can be50,
     * not just10. Verify the actual resource's interval sample instead. */
    const int r702_plain_attack_end =
        ended_melee && gh_r702_plain_binding(&return_motion->b) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        gh_r702_native_parameters(&return_motion->b, return_motion->motion.offset,
                                  return_motion->sequence_offset, 0, 10, 2u * p[0x17c3]) &&
        r702_issued_attack_ended_sample(return_motion,p);
    const int em52_attack_end=dependency==0x252&&melee_return&&s->state71_exit&&registered_r302_em52_attack_pair(s,p);
    /* Actual21F8B8 returns an ended EM56 table4374C0 attack to2705D8.
     * The same six own C1 pairs were already authenticated at Take/SEQ;
     * retain their complete native invocation and original ended result. */
    const int em56_attack_end =
        dependency == 0x256 && ended_melee &&
        return_motion == &enemy->motion.motion &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        gh_r806_melee_parameters(&return_motion->b, return_motion->motion.offset,
                                 return_motion->sequence_offset, return_motion->start_frame_bits,
                                 return_motion->blend_frames, return_motion->flags);
    /* EM06 MD2 landing88C retains authored interval16 on[66,75),
     * including its terminal sample. MD1/MD0 landings have no intervals.
     * The common stage2 lane's mask0 cannot describe the MD2 caller. */
    const unsigned r403_landing_dep = dependency;
    const unsigned r403_landing_row = gh_r403_em06_jump_base(&return_motion->b) + 8;
    const unsigned r403_landing_frames = r403_landing_dep == 0x20b   ? 75u
                                         : r403_landing_dep == 0x208 ? 16u
                                                                     : 34u;
    const int r403_landed =
        s->pending_ai_pc == 0x240548 && s->substate67_stage == 70 && s->enemy &&
        s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        word(p + 0x2f4) == 0x37500u && gh_r403_em06_resource(&return_motion->b, 0) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
        bound_recovery_row(s, r403_landing_row) &&
        card_attack_ended(return_motion, p, r403_landing_frames, r403_landing_dep == 0x20b ? 0x10u : 0) &&
        completed_interval_sample(return_motion, p, r403_landing_dep == 0x20b ? 1u : 0u) &&
        number(word(p + 0x16e4)) >= 150 && number(word(p + 0x16e4)) < 300;
    const int stage2_landed =
        s->substate67_stage == 70 && word(p + 0x2f4) == 0x37500u &&
        ((s->pending_ai_pc == 0x240548 &&
          gh_r302_reinforcement_jump_row(return_motion) ==
              (enemy->entry.request.entry_number == 2 ? 0x1114u : 0x10cu) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])) ||
         (s->pending_ai_pc == 0x240548 && gh_r301_em0c_jump_row(return_motion) == 0xd68 &&
          registered_stage6_owner(s, p)) ||
         (r301_em0c_step_owner(s, p, 1) && s->substate67_stage == 106 &&
          r702_issued_attack_ended_sample(return_motion, p)) ||
         wall_jump75_owner(s, p) || r203_jump75_owner(s, p) || r202_jump75_owner(s, p) ||
         (s->pending_ai_pc == 0x240548 && r600_mount_passenger(enemy) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
          bound_recovery_row(s, dependency == 0x21a ? 0x1114 : 0x10c))) &&
        return_motion->motion.frames &&
        card_attack_ended(return_motion, p, return_motion->motion.frames, 0) &&
        number(word(p + 0x16e4)) >= 150 && number(word(p + 0x16e4)) < 300;
    if (!(s->pending_ai_pc == 0x22fae0 && s->substate67_stage == 204 &&
          gh_enemy_r704_model(s->runtime.motion->b.model) && completed_registered_motion_call(s, 0, 3, 0) &&
          !p[0x17c3] && bound_attack_pair(s, (const uint16_t[]){0x3908, 0x380c}, 2)) &&
        !(s->pending_ai_pc == 0x22fae0 && s->substate67_stage == 204 &&
          gh_r804_entry_binding(&s->runtime.motion->b) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
          bound_attack_pair(s, (const uint16_t[]){0x203c, 0x2048, 0x2054}, 3)) &&
        !(s->pending_ai_pc == 0x22fae0 && s->substate67_stage == 204 &&
          gh_r406_ranged_binding(&s->runtime.motion->b) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
          (bound_recovery_row(s, 0x2670) ||
           (s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0x2a30) &&
            s->runtime.motion->sequence_offset == word(s->runtime.entry->resource.bytes + 0x2a30 +
                                                       ((word(p + 0x16d4) & 0x04000000u) ? 8 : 4))) ||
           (s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0x2a3c) &&
            s->runtime.motion->sequence_offset == word(s->runtime.entry->resource.bytes + 0x2a3c +
                                                       ((word(p + 0x16d4) & 0x04000000u) ? 8 : 4))))) &&
        !(s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 &&
          gh_r406_ranged_binding(&s->runtime.motion->b) && bound_recovery_row(s, 0x2bd8) &&
          completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) &&
        !(s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 245 &&
          gh_r406_ranged_binding(&s->runtime.motion->b)) &&
        !r806_phase8d_return(s, p) && !r602_hold5d_choice(s, p) && !r602_turn_choice(s, p) &&
        !r806_turn_choice(s, p) && !r804_turn_choice(s, p) && !r806_guard_choice(s, p) &&
        !late_boss_ranged_return(s, p) && !late_boss_sidestep_return(s, p) &&
        !late_boss_approach_return(s, p) &&
        !((s->substate67_stage == 203 || s->substate67_stage == 207) && r700_native_chase_sample(s, p)) &&
        !r302_recovery_return(s, p) && !r303_em78_idle_choice(s, p) && !r303_em78_wait_return(s, p) &&
        !late_boss_wait_return(s, p) &&
        !(r507_em42_owner(s, p) && s->pending_ai_pc == 0x218c48 &&
          (s->substate67_stage == 102 || s->substate67_stage == 104) && half(p + 0x2f4) == 0x1300 &&
          p[0x2f6] == 1 && !p[0x2f7] && !word(p + 0x16c0) && (word(p + 0x16d4) & 1u) &&
          (word(p + 0x16c4) == 0 || word(p + 0x16c4) == 2) &&
          completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x35e4) &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending && completed_interval_sample(return_motion, p, 4)) &&
        !(r507_em42_owner(s, p) && s->pending_ai_pc == 0x218c48 && s->substate67_stage == 114 &&
          word(p + 0x2f4) == 0xb1300u && word(p + 0x16c4) == 4 && (int16_t)half(p + 0x568) < 0 &&
          !word(p + 0x16c0) && completed_registered_motion_call(s, 0, 10, 0) &&
          bound_recovery_row(s, 0x35cc) && !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending) &&
        !r202_ai_return(s, p) && !r202_square_reaction(s, p) && !r202_melee_return(s, p) && !r203_run_end &&
        !r203_miss_end && !r203_walk_end && !r203_square_end && !r403_landed && !stage2_landed &&
        !(s->substate67_stage == 166 && registered_wide_002326a0(s, p) && p[0x436] &&
          return_motion->sequence_time >= return_motion->motion.frames - 1) &&
        !registered_r400_return(s, p) &&
        !(s->substate67_stage == 166 &&
          (mixed_attack_selector(s, p) || em42_attack_owner(s, p) || r402_md0_attack_owner(s, p)) &&
          p[0x436] && s->runtime.motion->sequence_time >= s->runtime.motion->motion.frames - 1) &&
        !(s->substate67_stage == 106 && stage4_md0_step(s, p)) &&
        !(s->substate67_stage == 60 && stage_turn_sample(s, p)) && dependency != 0x200 &&
        dependency != 0x202 && dependency != 0x203 && dependency != 0x20a &&
        !r604_entry_goto_return(s, p) && !r604_jump_goto_return(s, p) && !r604_arrival_return(s, p) &&
        !r604_near_return(s, p) && !r604_turn_return(s, p) && !r101_em0f_return && !r101_warning_return &&
        !r700_warning_return && !r700_warning_turn && !r700_throw34_return &&
        !(s->pending_ai_pc == 0x239b88 && s->substate67_stage == 210 && mode == 0x6300 && p[0x2f6] == 7 &&
          r700_em0f63_owner(s, p) && card_attack_ended(return_motion, p, 36, half(p + 0x3ac))) &&
        !r702_md2_wait_end &&
        !(s->pending_ai_pc == 0x214de0 && s->substate67_stage == 245 && mode == 0xa00 && p[0x2f6] == 1 &&
          p[0x2f7] == 1 && gh_r605_em11_resource(&s->runtime.motion->b) &&
          completed_registered_motion_call(s, 0, 3, 0x40u | 2u * p[0x17c3]) &&
          bound_recovery_row(s, 0xd08) && !s->runtime.motion->step_stage &&
          !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending) &&
        !(s->pending_ai_pc == 0x2464e0 && s->substate67_stage == 240 && mode == 0x8f00 && p[0x2f6] == 3 &&
          !p[0x2f7] && (word(p + 0x16d0) & 0x20000000u) && gh_r302_signal8f_row(return_motion) == 0x24ec &&
          completed_interval_sample(return_motion, p, 0)) &&
        !((s->substate67_stage == 78 || s->substate67_stage == 79) && r500_em0e_approach_owner(s, p)) &&
        !((s->substate67_stage == 102 || s->substate67_stage == 104) && r500_em0e_follow_sample(s, p)) &&
        !(ended_melee && gh_r500_em0e_attack_row(return_motion) && positive_hp(p) &&
          !s->runtime.timers->held && !s->runtime.timers->loose &&
          r702_issued_attack_ended_sample(return_motion, p)) &&
        !(s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620
              ? (s->substate67_stage == 105 && gh_r500_em0e_wait_row(return_motion) && positive_hp(p) &&
                 !s->runtime.timers->held && !s->runtime.timers->loose &&
                 r702_issued_attack_ended_sample(return_motion, p))
              : 0) &&
        !r500_appearance1a_return(s, p) && !em25_pickup_end && !em52_wait_end &&
        !(s->pending_ai_pc == 0x259a88 && s->substate67_stage == 233 && word(p + 0x2f4) == 0x11401u &&
          r804_hold_flip(s, p) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10u) &&
          completed_interval_sample(return_motion, p, 2)) &&
        !em52_turn_end && !em52_attack_end && !late_attack_end && !r702_em25_attack_end &&
        !r702_md2_attack_end && !em24_wide_end && !r702_md2_wide_end && !r701_melee_end &&
        !r701_em26_attack_end && !r805_em4f_attack_end && !r702_em24_attack_end &&
        !r702_md2_locomotion_return && !r702_plain_attack_end && !em56_attack_end &&
        !(s->state1_phase == 37 && em56_short_rear_reaction(s, p) &&
          gh_em56_short_rear_call(return_motion) && p[0x436] == 1 &&
          card_attack_ended(return_motion, p, 51, half(p + 0x3ac)) && !return_motion->step_stage &&
          !return_motion->sequence_stage && !return_motion->sequence_pending) &&
        !em56_front_reaction(s, p) && !r602_front_hurt(s, p) && !r302_square_reaction(s, p) &&
        !r400_square_reaction(s, p) && !r203_far_end &&
        !(s->pending_ai_pc == 0x22b790 && mode == 0x3700 && p[0x2f6] == 1 && !p[0x2f7] &&
          s->substate67_stage == 234 && s->state71_exit && registered_stage6_owner(s, p) &&
          completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
          bound_attack_pair(s, (const uint16_t[]){0x21f4}, 1) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0)) &&
        !r702_armed_wait_end && !r202_wait_end && !r203_wait_end &&
        !(s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 && gh_r206_body_pair(return_motion) &&
          p[0x436] == 1 && return_motion->sequence_time >= return_motion->motion.frames - 1 &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3])) &&
        !r206_wait_end &&
        !r702_armed_creep_return && !r702_armed_step_return && !r702_armed_walk_return && !r203_step_end &&
        !r203_turn_end && !mixed_walk_end &&
        !(s->substate67_stage == 106 && (r206_initial_step(s, p) || r203_shield_step(s, p))) &&
        !later_wait_end && !em08_attack_end && !em0b_attack_end && !r101_em27_run_tail && !r702_far59_end &&
        !r302_reinforcement_attack_end && !r403_follow_return && !exchanged_entry && !street_home &&
        !(s->pending_ai_pc == 0x238f10 && s->substate67_stage == 235 && p[0x2f6] == 3 &&
          gh_r704_hold_bound(s->runtime.motion, 0x39e4) && s->runtime.motion->motion.frames &&
          card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0) &&
          !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
          !s->runtime.motion->sequence_pending) &&
        !(s->pending_ai_pc == 0x247588 && s->substate67_stage == 223 && p[0x2f6] == 1 &&
          gh_r506_entry_bound(s->runtime.motion) && s->runtime.motion->motion.frames &&
          r702_issued_attack_ended_sample(s->runtime.motion, p)) &&
        !(s->pending_ai_pc == 0x247708 && s->substate67_stage == 112 && p[0x2f6] == 1 &&
          gh_actor_motion_bound_r804_entry(s->runtime.motion)) &&
        !(s->substate67_stage == 190 && r700_native05_owner(s, p)) && !r700_native39_return(s, p) &&
        !(s->substate67_stage == 205 && s->state71_exit && p[0x436] && r700_native16_owner(s, p)) &&
        !r700_native3a_return(s, p) && !r700_native08_return(s, p) && !r700_native17_return(s, p) &&
        !r700_native_rear_take_return(s, p) && !r700_native_front_take_return(s, p) &&
        !r700_native_buff_return(s, p) && !r701_em26_appearance_end(s, p) &&
        !r701_wait_return_owner(s, p) && !r701_state71_return_owner(s, p) && !stage6_home &&
        !r201_solo_turn_return(s, p) && !r205_paid_square_return && !r205_carrier_step_end(s, p) &&
        !r205_em1a_motion_return(s, p) && !r601_shield93_choose_return(s, p) &&
        !r805_arrival_choose_return(s, p) && !mixed_app35_choose_return(s, p) && !linked_turn_return &&
        !em27_roll_return &&
        !(s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 && word(p + 0x2f4) == 0x11101u &&
          positive_hp(p) && p[0x17c3] <= 1 && word(p + 0x17b4) == 10 && work->room == 0x803 &&
          ((dependency == 0x244 && !half(p + 0x640) &&
            gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, 0x803) &&
            gh_enemy_mixed_matches_runtime(&enemy->entry.request, 0x803, 0x244)) ||
           (dependency == 0x22c && half(p + 0x640) == 1 &&
            gh_r803_em2c_take19_binding(&return_motion->b))) &&
          gh_enemy_entry_model_has_registered_resource(return_motion->b.model) &&
          !invalid_registered_motion_witness(s) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
          (dependency == 0x22c ? (bound_recovery_row(s, 0x1350) || bound_recovery_row(s, 0x1358))
                               : (bound_recovery_row(s, 0x5f8) || bound_recovery_row(s, 0x600))) &&
          return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0) &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending) &&
        !(s->pending_ai_pc == 0x24da80 &&
          ((s->state1_phase == 13 && p[0x2f6] == 1) || (s->state1_phase == 34 && p[0x2f6] == 3)) &&
          registered_r700_em0d_hurt_call(s) && return_motion->motion.frames && p[0x436] &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending &&
          return_motion->sequence_time == (float)(return_motion->motion.frames - 1)) &&
        !(s->pending_ai_pc == 0x24da80 && s->state1_phase == 13 && p[0x2f6] == 1 &&
          registered_r803_surviving19_front(s, p) && !return_motion->step_stage &&
          !return_motion->sequence_stage && !return_motion->sequence_pending &&
          return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0)) &&
        !(s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 && p[0x2f6] == 3 &&
          registered_r700_em0d_counter_call(s) && p[0x436] && return_motion->motion.frames &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending &&
          return_motion->sequence_time == (float)(return_motion->motion.frames - 1)) &&
        !r403_contact_recoil_return && !r802_body_recoil_return && !registered_counter_body_return &&
        !(dependency == 0x227 && s->pending_ai_pc == 0x2311a8 && s->substate67_stage == PARTNER_CHOOSE &&
          word(p + 0x2f4) == 0x16500 && registered_linked_partner(s, p, 0)) &&
        !(s->pending_ai_pc == 0x2580b8 && s->state1_phase == 11 && mode == 0xf01 && p[0x2f6] == 9 &&
          !p[0x2f7] && gh_em26_stun_row(return_motion) == 0xcf8 && number(word(p + 0x600)) <= 0 &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending && !invalid_registered_motion_witness(s)) &&
        !(s->pending_ai_pc == 0x2580b8 && s->state1_phase == 11 && mode == 0xf01 && p[0x2f6] == 9 &&
          !p[0x2f7] && number(word(p + 0x600)) <= 0 && gh_r700_native_stun_row(return_motion) == 0x2274 &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending && !invalid_registered_motion_witness(s)) &&
        !(s->pending_ai_pc == 0x2580b8 && s->state1_phase == 11 && mode == 0xf01 && p[0x2f6] == 9 &&
          !p[0x2f7] && number(word(p + 0x600)) <= 0 &&
          (registered_r103_md1_stun_motion(s, p) ||
           (gh_actor_motion_registered_arena_md0_counter(&return_motion->b) &&
            r101_arena_md0_square_stun_motion(s, p))) &&
          !return_motion->step_stage && !return_motion->sequence_stage &&
          !return_motion->sequence_pending) &&
        !(s->pending_ai_pc == 0x2580b8 && p[0x2f6] == 9 && registered_card_stun_motion(s, p)) &&
        !(s->pending_ai_pc == 0x2557f8 && p[0x2f6] == 3 && p[0x436] == 1 && p[0x1864] <= 1 &&
          gh_actor_motion_bound_card_air(return_motion) && !return_motion->step_stage &&
          !return_motion->sequence_stage && !return_motion->sequence_pending) &&
        !(s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 186 && mode == 0x1600 && p[0x2f6] == 7 &&
          !p[0x2f7] && p[0x1864] <= 1 && gh_r501_deck_native_binding(&return_motion->b) &&
          gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x368 && registered_stage6_owner(s, p) &&
          completed_registered_motion_call(s, 0, 2, 0) && bound_recovery_row(s, 0x4e0) &&
          return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) &&
        !(s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 190 && r201_solo_creep_owner(s, p)) &&
        !r201_solo_goto_choice(s, p) && !r101_em27_return && !registered_armed_return &&
        !r702_armed_combo_return && !r702_armed_sweep_return && !r702_plain_long_return &&
        !registered_turn_return &&
        !(s->pending_ai_pc == 0x229d08 && s->substate67_stage == 233 && mode == 0x3000 &&
          (p[0x2f6] == 9 || p[0x2f6] == 11) && gh_enemy_r704_model(return_motion->b.model) &&
          bound_recovery_row(s, p[0x2f6] == 9 ? 0x37c8 : 0x3760) &&
          registered_motion_invocation(s, 0, 3, 0, 1, 1)) &&
        !(s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
          (r303_em78_approach_owner(s, p, 1) || r301_em0c_approach_owner(s, p, 1))) &&
        !((s->pending_ai_pc == 0x2130c8 &&
           (s->substate67_stage == 186 || s->substate67_stage == 187 || s->substate67_stage == 190) &&
           r301_em0c_creep_turn_owner(s, p, 0x500, 1)) ||
          (s->pending_ai_pc == 0x214298 &&
           (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 61) &&
           r301_em0c_creep_turn_owner(s, p, 0x800, 1))) &&
        /*2146F0's real262AA8 may return zero at the ended turn.
         * The following214700 calls2705D8 at persistent stage60. */
        !(s->pending_ai_pc == 0x214298 && s->substate67_stage == 60 && mode == 0x800 && p[0x2f6] == 1 &&
          p[0x2f7] <= 1 && r301_em0c_creep_turn_owner(s, p, 0x800, 1) &&
          card_attack_ended(return_motion, p, 31, 0) && completed_interval_sample(return_motion, p, 0)) &&
        !registered_walk_return_owner(s, p) &&
        !((original_em65_attack_owner(s, p, 1) ||
           (word(p + 0x2f4) == 0x11500u && r700_native15_owner(s, p, 1))) &&
          s->substate67_stage == 166 && s->state71_exit && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) &&
        !r703_em1f_choice_owner(s, p) && !r704_approach_choice_owner(s, p) &&
        !r704_sidestep_choice_owner(s, p) && !r704_turn_choice_owner(s, p) &&
        !r704_retreat9e_return_owner(s, p) && !r704_throw31_return_owner(s, p) &&
        !r704_return9f_choice_owner(s, p) && !registered_loop_wait_return && !em1f_combo_return &&
        !r504_charge1a_end && !r504_combo16_end && !r804_combo16_end && !r804_side4a_end &&
        !registered_unarmed_return && !registered_short_return && !registered_rear_return &&
        !(s->pending_ai_pc == 0x24c3c8 && p[0x2f6] == 3 && p[0x1864] <= 1 && r105_rear_square_call(s, p)) &&
        !registered_triangle_rear_return && !r805_em4f_hold_escape_return && !registered_hold_return &&
        !(melee_return &&
          (gh_r300_245_attack_bound(return_motion) || gh_r300_carrier_attack_bound(return_motion)) &&
          return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) &&
        !(melee_return &&
          gh_r300_md3_attack_bound(return_motion) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) &&
        !(s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 205 &&
          gh_r300_md3_combo_bound(return_motion) &&
          card_attack_ended(return_motion, p, 89, half(p + 0x3ac))) &&
        !r600_initial_entry_return(s, p) && !r607_lighter_goto_return(s, p) && !r600_melee_end &&
        !r600_walk_return && !r700_body_return &&
        !(s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && r700_wave_idle_call(s, p)) &&
        !r603_getup_end && !registered_flip_return && !registered_getup_return &&
        !deck_chase_end && !registered_chase_return && !r402_md0_chase_return(s, p) && !r803_shield_chase_return &&
        !r804_chase_return && !r702_chase_return && !r702_armed_chase_return &&
        !registered_reaction_return && !paired_grab_attempt_return && !registered_counter_return &&
        !(s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 && s->state71_exit &&
          gh_r602_em64_grab_row(return_motion) && r702_issued_attack_ended_sample(return_motion, p)) &&
        !(melee_return &&
          (r303_em78_attack_owner(s, p, 1) || r602_em64_attack_owner(s, p, 1) ||
           r605_em11_attack_owner(s, p, 1) || r501_em16_attack_owner(s, p, 1)) &&
          return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, half(p + 0x3ac))) &&
        !(s->pending_ai_pc == 0x231ac0 && s->substate67_stage == 167 && r602_reverse44_owner(s, p, 1) &&
          s->state71_exit && gh_r602_em64_reverse_row(return_motion) &&
          card_attack_ended(return_motion, p, 61, half(p + 0x3ac))) &&
        !r803_reverse44_return && !r700_em0f_reverse44_return(s, p) && !r805_chase_return &&
        !r702_em25_rear_end(s, p) &&
        !(s->substate67_stage == 245 && s->pending_ai_pc == 0x214de0 &&
          gh_em56_rear_parameters(&return_motion->b, return_motion->motion.offset,
                                  return_motion->sequence_offset, return_motion->start_frame_bits,
                                  return_motion->blend_frames, return_motion->flags) &&
          registered_own_motion_resource(s) &&
          completed_registered_motion_call(s, return_motion->start_frame_bits, 3,
                                           0x40u | 2u * p[0x17c3])) &&
        !(s->substate67_stage == 245 && r700_em76_rear_owner(s, p)) && !r805_rear_evade_return &&
        !r803_rear_evade_return && !registered_evade_return && !r702_em24_grab_end &&
        !r701_em03_family_grab_end && !r702_plain_grab_end && !registered_grab_attempt_return &&
        !em65_grab_attempt_return && !em79_grab_attempt_return && !r506_md2_grab_attempt_return &&
        !r402_grab_attempt_return && !r203_shield_approach_return(s, p) && !r203_shield_grab_return(s, p) &&
        !r203_shield_guard_return(s, p) && !r203_shield_combo_return(s, p) && !r203_shield48_return(s, p) &&
        !(melee_return && word(p + 0x2f4) == 0x11500u &&
          r203_held_shield(s, p) && gh_r203_shield15_pair(return_motion) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0x10)) &&
        !registered_pickup_return &&
        !(s->pending_ai_pc == 0x23c620 && mode == 0x6c00 && p[0x2f6] == 1 &&
          registered_unarmed16_owner(s, p) && p[0x1864] <= 1) &&
        !(r101_arena_em27(work, p) && s->pending_ai_pc == 0x214de0 && !p[0x2f4]) && !balcony_return &&
        !exchanged_stride_return(s, p) && !r103_arena_boss(&enemy->entry) && !r101_box &&
        !r101_scenery_6b && !r101_gate_guard &&
        !(s->pending_ai_pc == 0x258d80 && s->state1_phase == 12 && p[0x2f6] == 1 &&
          r101_slide_reaction(s, p) && return_motion->motion.frames &&
          card_attack_ended(return_motion, p, return_motion->motion.frames, 0)) &&
        !r102_route_runner(work, p) && !r105_exchanged_enemy(work, p) && !r102_east_em27(work, p) &&
        !gh_enemy203_is_r104_entry(&enemy->entry.request, work->room) && !r200)
      return stop(s, 0x2705d8, GH_ACTOR_MOTION_UNSUPPORTED);
    return choose_action_00270668(s, p, r200);
}

static gh_actor_motion_status choose_after_substate_002705d8(gh_enemy202_move *s, uint8_t *p)
{
  return choose_after_motion_002705d8(s, p, 0);
}

static gh_actor_motion_status choose_action_00270668(gh_enemy202_move *s, uint8_t *p, int r200)
{
  gh_enemy_actor *enemy = s->enemy;
  gh_boot_work *work = enemy->b.entry.work;
  const uint32_t dependency = word(p + 0x564);
  float escape = number(word(p + 0x16c0)), override = number(word(p + 0x1734));
  if (!isfinite(escape) || !isfinite(override))
    return stop(s, 0x27069c, GH_ACTOR_MOTION_UNSUPPORTED);
  unsigned next;
  if (escape > 0)
    next = 0x13;
  else {
    if (r200) {
      gh_actor_motion_status status = r200_enemy_hazard_00274150(s, p, &override);
      if (status)
        return status;
    } else if (work->room == 0x200 || work->room == 0x204)
      return stop(s, 0x274150, GH_ACTOR_MOTION_UNSUPPORTED);
    if (override > 0)
      next = 0x89;
    else {
      /* Original274E98: only dependencies220..223 bypass the R700
             * type12 query. A real containing region supplies580/598 and
             * changes the native action to88; no region falls through. */
      if (work->room == 0x700 && (dependency < 0x220 || dependency >= 0x224)) {
        gh_scene_at_manager *at = s->scene_jump_at;
        float point[3];
        if (!at || !at->ready || !position(&enemy->entry.object.view, point))
          return stop(s, 0x2c2638, GH_ACTOR_MOTION_UNSUPPORTED);
        gh_at_native_unit unit;
        if (gh_scene_at_first_unit_002c30c0(at, &unit))
          return stop(s, 0x2c30c0, GH_ACTOR_MOTION_UNSUPPORTED);
        size_t remaining = gh_scene_at_native_unit_count(at);
        while (unit.bytes) {
          const uint8_t *region = unit.bytes;
          if (!remaining-- || unit.size != 0x9c)
            return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
          if ((region[0x34] & 1u) && region[0x35] == 12) {
            int inside = 0;
            if (word(region + 0x48))
              return stop(s, 0x2c1d68, GH_ACTOR_MOTION_UNSUPPORTED);
            if (gh_scene_at_region_contains_001f83e8(region + 4, point, &inside))
              return stop(s, 0x1f83e8, GH_ACTOR_MOTION_UNSUPPORTED);
            if (inside) {
              float center[3];
              if (gh_scene_at_center_002c0e78(unit, center))
                return stop(s, 0x2c0e78, GH_ACTOR_MOTION_UNSUPPORTED);
              memcpy(p + 0x580, center, sizeof(center));
              memcpy(p + 0x598, region + 0x10, 4);
              p[0x2f4] = p[0x2f6] = p[0x2f7] = 0;
              p[0x2f5] = 0x88;
              return GH_ACTOR_MOTION_OK;
            }
          }
          if (gh_scene_at_next_unit_002c30c8(at, unit, &unit))
            return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
        }
      }
      int chosen = 0;
      gh_actor_motion_status filtered = filter_pending_002706f4(s, p);
      if (filtered)
        return filtered;
      filtered = choose_special_00270758(s, p, &chosen);
      if (filtered || chosen)
        return filtered;
      const int pending = p[0x1864];
      p[0x1864] = 0;
      if (pending) {
        if (!s->player || !s->player->bytes || s->player->size < 0x2f6)
          return stop(s, 0x12c4f0, GH_ACTOR_MOTION_BOUNDS);
        gh_enemy_pending_choice selected;
        uint32_t pc = 0;
        gh_actor_motion_status status = gh_enemy_pending_choice_002709a4(
            s->elf, s->elf_bytes, dependency, half(s->player->bytes + 0x2f4), number(word(p + 0x618)),
            &enemy->b.entry.init->random, &selected, &pc);
        if (status)
          return stop(s, pc ? pc : 0x2709a4, status);
        if (selected.try_evade) {
          status = evade_player_clear_00273960(s, p, &chosen);
          if (status || chosen)
            return status;
        }
        if (selected.action) {
          enemy_decision(p, 0, selected.action, selected.variant);
          return GH_ACTOR_MOTION_OK;
        }
      }
      {
        float actor[3], target[3], turn;
        uint32_t pc = 0;
        memcpy(target, p + 0x16a0, 12);
        if (!position(&enemy->entry.object.view, actor) ||
            gh_player_target_angle_002da038(s->elf, s->elf_bytes, actor, target, number(word(p + 0x104)),
                                            number(0x40490fdb), &turn, &pc))
          return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
        next = turn > number(0x3fc90fdb) ? 8 : 0;
        if (next == 8)
          put(p + 0x16d4, word(p + 0x16d4) | 1u);
      }
    }
  }
  p[0x2f4] = 0;
  p[0x2f5] = (uint8_t)next;
  p[0x2f6] = 0;
  p[0x2f7] = 0;
  return GH_ACTOR_MOTION_OK;
}
