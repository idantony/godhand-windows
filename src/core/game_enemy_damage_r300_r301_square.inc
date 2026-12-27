static int r300_md4_square_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                   int debit)
{
  if (!enemy || !player)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_actor_model *model = &e->initialize.model.model;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  if (!e->b.work || e->b.work->room != 0x300 || e->request.object_kind != 0x20b ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.entry_number ||
      e->request.appearance || e->request.dependency_kind != 0x204 || e->request.dependency_flags != 1 ||
      e->request.flags != 0x10000000u || e->initialize.model.occurrence != 4 || model->part_count != 30 ||
      e->resource.kind != 0x20b || e->resource.file_extent != 5366464u ||
      !gh_enemy_entry_model_has_registered_resource(model) || !p || e->object.view.size < 0x1978 ||
      !registered_player_take(enemy, body, player, 0x20b) || !square_combo_packet(body) ||
      !owned_reaction_invocation(enemy) || m->b.model != model || m->b.work != e->b.work ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || m->step_stage ||
      m->sequence_pending || m->sequence_stage || word(p + 0x564) != 0x22b || word(p + 0x1648) != 0x204 ||
      word(p + 0x164c) != 1 || !gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) ||
      half(p + 0x640) || p[0x1650] || p[0x1651] || p[0x17c3] || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory || word(p + 0x6e4) ||
      word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  static const uint8_t selectors[6] = {2, 2, 2, 1, 2, 2};
  /* In 21A654 the MD4 carrier can be hit during its 1AC strike.
   * The authored SEQ mask 0x800 at frames 10..30 grants no immunity
   * at 20A314. At 20BB40 zero HP skips all live counter probes. Keep
   * the issued motion and its sample through debit and impact. */
  const int attack = gh_r300_carrier_attack_bound(m) && gh_r300_carrier_attack_row(m) == 0x1ac &&
                     arena_motion_sample_pair(m, p, 0x1ac, 0x1b0, 10, 0, 4, 0x800);
  const int landed = m->motion.frames == 16 && m->sequence_time >= 15 &&
                     arena_motion_sample_pair(m, p, 0x10c, 0x110, 3, 0, 0, 0);
  if (memcmp(p + 0x17b8, selectors, 6) || (!attack && !landed) || half(p + 0x17ca) != (debit ? 10u : 0u))
    return 0;
  const unsigned power = word(body->bytes + 0x4c), hp = half(p + 0x54a), before = word(p + 0x17ac);
  /* Neither sampled motion has a SEQ100 multiplier. Keep the published
  * Give, the real HP snapshot, and the committed full debit separate. */
  if (debit == 2)
    return word(p + 0x2f4) == 2 && !hp && before && before <= power && before <= half(p + 0x548) &&
           word(p + 0x17b4) == power;
  return word(p + 0x2f4) == (attack ? 0x11500u : 0x1300u) && hp && hp <= power && hp <= half(p + 0x548) &&
         (!debit || before == hp) && word(p + 0x16d0) == 0x04200000u &&
         word(p + 0x16d4) == (attack ? 0x08000400u : 0x08000000u);
}

/* 20A178 lethal Square against the registered EM70 team. Both
 * encounters use the same MD0/MD1 split and four TXE variants. */
/* Original20A314 tests SEQ8 only for Give2B; C0 is not immunity.
 *20A524 saves current HP,20A5DC uses4479C8+A8/AC => delta0/28FB88.
 *Authenticate only the observed unboosted, positive-HP EM71 DB0 contact.
 *stage0 precedes the timer write;1 precedes debit;2 is its exact paid receipt. */
static int r301_em71_square_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                    unsigned stage)
{
  if (!enemy || !player || stage > 2)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = enemy->hitareas.units;
  if (!p || !e->b.work || e->b.work->room != 0x301 || e->request.entry_number != 2 ||
      e->request.object_kind != 0x270 || word(p + 0x564) != 0x271 ||
      !registered_player_take(enemy, body, player, 0x270) || word(body->bytes + 0x44) != 0x00070064u ||
      word(body->bytes + 0x4c) != 3 || word(player->bytes + 0x2f4) != 0x00010b00u ||
      word(player->bytes + 0x5e8) || word(p + 0x2f4) != 0x00011500u || word(p + 0x16d0) != 0x24200002u ||
      word(p + 0x16d4) != 0x08001400u || p[0x17c3] || e->object.view.original_vtable214 != 0x4479c8 ||
      word(p + 0x214) != 0x4479c8 || !owned_reaction_invocation(enemy) || !gh_r603_attack_owner(&m->b) ||
      !gh_r603_short_strike_record(&e->initialize.model.model, &e->object.view) || m->step_stage ||
      m->sequence_stage || m->sequence_pending || !motion_sample_data(m, p, 0xdb0, 0xdb4, 10, 0, 6, 0xc0) ||
      half(p + 0x17ca) != (stage ? 10 : 0) || !half(p + 0x54a) || half(p + 0x54a) > half(p + 0x548))
    return 0;
  if (stage == 2)
    return word(p + 0x17ac) == half(p + 0x54a) + 3u && word(p + 0x17ac) <= half(p + 0x548) &&
           word(p + 0x17b4) == 3;
  return half(p + 0x54a) > 3 && (!stage || word(p + 0x17ac) == half(p + 0x54a));
}
static int em70_team_square(const gh_enemy_actor *enemy, const gh_title_player_view *player, int debit)
{
  if (!enemy || !player || !enemy->entry.b.work)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const unsigned room = e->b.work->room;
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = enemy->hitareas.units;
  if ((room != 0x301 && room != 0x603) || !p || e->object.view.size < 0x1978 ||
      e->request.entry_number > 4 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5085312u || e->resource.kind != 0x270 ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !registered_player_take(enemy, body, player, 0x270) || !square_combo_packet(body))
    return 0;
  const unsigned dep = word(p + 0x564);
  /* Original EM70 D08 is shared by213EA8 pursuit and214DE0 rear evade.
  * SEQ20 is authored at0..28, not an unknown alternate resource. Keep
  * its complete own C1/start/blend/release and actual interval sample;
  * only the existing real lethal Square path below consumes this proof. */
  const unsigned d08_state = word(p + 0x2f4), d08_flags = half(p + 0x3ac);
  const int d08_chase = (d08_state & 0xffffu) == 0x700u;
  /* Post271CF8 still sees the paid D08 C1 after20B9F0 selected0801v1.
   * This permits only that same-frame immutable source, not a new air clip. */
  const int d08_dead = debit == 2 && (d08_state == 2u || d08_state == 0x01000801u);
  const int r301_d08 = room == 0x301 && !p[0x17c3] && (d08_flags & ~0x21u) == 0 &&
                       (d08_dead || (p[0x2f4] == 0 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
                                     (d08_chase || (d08_state & 0xffffu) == 0xa00u))) &&
                       m->b.model == &e->initialize.model.model && m->b.work == e->b.work &&
                       !m->b.borrowed_resource_pools && !m->b.borrowed_resource_handle &&
                       !m->b.borrowed_resource_snapshot_known &&
                       ((d08_chase && m->blend_frames == 10 && !m->flags && !m->start_frame_bits) ||
                        (!d08_chase && m->blend_frames == 3 && m->flags == 0x40u &&
                         (d08_dead ? (m->start_frame_bits == 0 || m->start_frame_bits == 0x40c00000u)
                                   : m->start_frame_bits == (p[0x2f7] ? 0u : 0x40c00000u))) ||
                        (d08_dead && m->blend_frames == 10 && !m->flags && !m->start_frame_bits)) &&
                       gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, m->start_frame_bits) &&
                       issued_motion_interval(m, p, 0xd08, 0xd0c, m->blend_frames, m->flags, 2, d08_flags);
  if (dep < 0x270 || dep > 0x274 || !gh_enemy_mixed_matches_runtime(&e->request, room, dep) ||
      e->initialize.model.occurrence != (dep == 0x274) || half(p + 0x640) != e->request.entry_number ||
      word(p + 0x1648) != e->request.dependency_kind || word(p + 0x164c) != e->request.dependency_flags ||
      word(p + 0x1644) || p[0x1650] || p[0x17c3] > 1 || word(p + 0x6ec) || !m->bound || !m->complete ||
      !m->sequence_valid || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->step_stage || m->sequence_pending || m->sequence_stage ||
      !(owned_reaction_invocation(enemy) || registered_reaction_call(e, m, 2, 0) || r301_d08))
    return 0;
  const unsigned power = word(body->bytes + 0x4c) * ((half(p + 0x3ac) & 0x100u) ? 2u : 1u);
  const unsigned hp = half(p + 0x54a);
  if (debit == 2 || debit == 3) {
    /*3 is the paid pre-reaction D08;2 is the resulting native death or
     * zero-HP0801v1 post. Both must retain the actual clamped debit. */
    const int paid_state =
        debit == 3 ? r301_d08 : (word(p + 0x2f4) == 2u || (r301_d08 && word(p + 0x2f4) == 0x01000801u));
    if (hp || !paid_state || !word(p + 0x17ac) || word(p + 0x17ac) > power ||
        word(p + 0x17ac) > half(p + 0x548) || word(p + 0x17b4) != power)
      return 0;
  } else if (p[0x2f4] || !hp || hp > power || hp > half(p + 0x548))
    return 0;
  return !(half(p + 0x3ac) & (r301_d08 ? 0x0cu : 0x2cu)) && half(p + 0x17ca) == (debit ? 10 : 0) &&
         p[0x17bd] == 1;
}
/* The two AT6 entrants keep EM70's body but do not use the crew's
 * MD0 motion set. Check the registered MD2 call both before 20A178
 * charges HP and after the death selector has replaced the state. */
static int r301_pair_square_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                    int debit)
{
  if (!enemy || !player || !enemy->entry.b.work || enemy->entry.b.work->room != 0x301)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = enemy->hitareas.units;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!registered_player_take(enemy, body, player, 0x270) || !square_combo_packet(body) ||
      !gh_r301_em0c_jump_resource(&m->b) || m->b.model->motion_owner != m || !m->bound || !m->complete ||
      !m->sequence_valid || m->step_stage || m->sequence_pending || m->sequence_stage ||
      m->start_frame_bits || word(p + 0x6ec) ||
      /* These two MD2 entrants have no 20CAC8 probe draw. Their
      * 17BD threshold is 2, so rank 1 never adds pressure here. */
      p[0x17b8] != 2 || p[0x17b9] != 2 || p[0x17ba] || p[0x17bb] != 1 || p[0x17bc] || p[0x17bd] != 2 ||
      (half(p + 0x3ac) & 0x2cu) || half(p + 0x17ca) != (debit ? 10 : 0))
    return 0;
  unsigned row = gh_r301_em0c_walk_row(m);
  if (!row)
    row = gh_r301_em0c_creep_turn_row(m);
  if (!row)
    row = gh_r301_em0c_step_row(m);
  if (!row && gh_r301_em0c_reverse44_clip(m)) {
    unsigned seq = m->sequence_offset == word(m->b.resource + 0x900) ? 0x900 : 0x904;
    const unsigned interval = half(p + 0x3ac);
    if ((interval != 0 && interval != 0x800) ||
        !motion_sample_data(m, p, 0x8fc, seq, 3, m->flags, 4, interval))
      return 0;
    row = 0x8fc;
  }
  if (!row)
    return 0;
  const unsigned hp = half(p + 0x54a),
                 power = word(body->bytes + 0x4c) * ((half(p + 0x3ac) & 0x100u) ? 2u : 1u);
  if (debit == 2)
    return word(p + 0x2f4) == 2 && !hp && word(p + 0x17ac) && word(p + 0x17ac) <= power &&
           word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == power;
  unsigned state = row == 0x1ec4                  ? 0x600
                   : row == 0x1eb4                ? 0x500
                   : row == 0x85c || row == 0x864 ? 0x800
                                                  : 0x900;
  if (row == 0x8fc)
    state = 0x4400;
  /* A Take can arrive in the frame in which 262AA8 has selected
   * 44, before 231BCC installs its 8FC. The actor still owns 1EC4. */
  const int opening44 = word(p + 0x2f4) == 0x4400u && row == 0x1ec4 &&
                        gh_r301_em0c_reverse44_resource(&m->b) &&
                        motion_sample_data(m, p, 0x1ec4, 0x1ec8, 10, m->flags, 0, 0);
  return (opening44 || (half(p + 0x2f4) == state && p[0x2f6] == 1 &&
                        p[0x2f7] <= (state == 0x900   ? 2
                                     : state == 0x800 ? 1
                                                      : 0))) &&
         hp && hp <= power && hp <= half(p + 0x548);
}
static int r300_street_square_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                      int debit)
{
  if (r301_pair_square_contact(enemy, player, debit))
    return 1;
  if (em70_team_square(enemy, player, debit) || r300_md4_square_contact(enemy, player, debit))
    return 1;
  if (!enemy || !player || !enemy->entry.b.work || enemy->entry.b.work->room != 0x300)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const uint8_t *p = e->object.view.bytes;
  if (!p || e->object.view.size < 0x1978 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5366464u || e->resource.kind != 0x20b || e->request.appearance ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !registered_player_take(enemy, body, player, 0x20b) || !square_combo_packet(body) ||
      !owned_reaction_invocation(enemy) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->step_stage ||
      m->sequence_pending || m->sequence_stage || half(p + 0x640) != e->request.entry_number ||
      word(p + 0x1648) != e->request.dependency_kind || word(p + 0x164c) != e->request.dependency_flags ||
      p[0x1650] || p[0x17c3] || word(p + 0x6ec) ||
      (debit == 2 ? (word(p + 0x2f4) != 2 || half(p + 0x54a) != 0)
                  : (p[0x2f4] || !half(p + 0x54a) || half(p + 0x54a) > half(p + 0x548))))
    return 0;
  const unsigned stamp = e->request.entry_number;
  const uint32_t dep = word(p + 0x564);
  if (!((stamp == 1 && dep == 0x245 && e->initialize.model.occurrence == 2) ||
        (stamp == 2 && dep == 0x21e && e->initialize.model.occurrence == 3) ||
        (stamp == 0 && dep == 0x22b && e->initialize.model.occurrence == 4) ||
        (stamp == 12 && dep == 0x22f && e->initialize.model.occurrence == 3)))
    return 0;
  const unsigned power = word(body->bytes + 0x4c) * ((half(p + 0x3ac) & 0x100u) ? 2u : 1u);
  if (debit == 2 && (!word(p + 0x17ac) || word(p + 0x17ac) > power || word(p + 0x17ac) > half(p + 0x548) ||
                     word(p + 0x17b4) != power))
    return 0;
  return half(p + 0x54a) <= power && !(half(p + 0x3ac) & 0x2cu) &&
         /* 20A178 sets the ten-tick timer before the damage virtual. */
         half(p + 0x17ca) == (debit ? 10 : 0) && p[0x17bd] == 1;
}
static int r300_native_md0_square_debit(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                        int32_t power)
{
  if (!enemy || !enemy->entry.b.work || enemy->entry.b.work->room != 0x300 ||
      enemy->entry.request.object_kind != 0x20b ||
      !gh_enemy_entry_model_is_default_counter(&enemy->entry.initialize.model.model) ||
      !registered_player_take(enemy, &enemy->hitareas.units[0], player, 0x20b) ||
      !owned_reaction_invocation(enemy))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const unsigned amplified = !!(half(p + 0x3ac) & 0x100u);
  return m->bound && m->complete && m->sequence_valid && square_combo_packet(body) &&
         registered_default_contact_profile(enemy, p, 7, amplified) &&
         word(p + 0x17ac) == half(p + 0x54a) && half(p + 0x54a) > 0 && half(p + 0x54a) <= half(p + 0x548) &&
         power == (int32_t)(word(body->bytes + 0x4c) * (1u + amplified));
}
