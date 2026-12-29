static int registered_twin_recovery(const gh_enemy202_move *, const uint8_t *);

static int r103_heavy_recoil_getup(const gh_enemy_actor *enemy, const uint8_t *p)
{
  const uint32_t power = word(p + 0x17b4);
  return r103_arena_boss(&enemy->entry) && positive_hp(p) && (power == 25 || power == 80) && !p[0x2f7];
}

static int r104_heavy_recoil_getup(const gh_enemy_actor *enemy, const uint8_t *p)
{
  const uint32_t power = word(p + 0x17b4);
  return enemy && gh_enemy203_is_r104_entry(&enemy->entry.request, enemy->b.entry.work->room) &&
         /* 257948 uses the same selector even after a hit during the fall. */
         positive_hp(p) && !p[0x2f7] && p[0x2f6] <= 1 &&
         (power == 80 || power == 24 || power == 12 ||
          gh_r104_skill37_recovery(&enemy->motion.motion));
}

/* After a second kick, the saved HP is zero even when the original
 * knockdown was lethal. Keep the registered fall or death C1 as proof. */
static int r104_spent_fall_death(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!m || !s->enemy || m != &s->enemy->motion.motion || s->runtime.entry != &s->enemy->entry ||
      !gh_actor_motion_r104_wall_resource(&m->b) || m->b.model->root.bytes != p || half(p + 0x54a) ||
      word(p + 0x17ac) || word(p + 0x17b4) != 12 ||
      (half(p + 0x2f4) != 0x102 && half(p + 0x2f4) != 0x202) || p[0x2f7] || p[0x17c3] > 1 ||
      !gh_actor_motion_matches_enemy_call(&s->enemy->entry, m, 2, 0, 0) ||
      m->flags != 2u * p[0x17c3] || m->blend_frames != 5)
    return 0;
  return (bound_recovery_row(s, p[0x17c3] ? 0xac4 : 0xabc) && m->motion.frames == 55 && half(p + 0x3ac) == 0x218) ||
         (bound_recovery_row(s, 0xb44) && m->motion.frames == 61);
}

/* The first 253DE8 call still sees the paid front-recoil Take. */
static int r104_lethal_kick_fall_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
         (gh_enemy_r104_fatal_kick(s->enemy, s->player) ||
          gh_enemy_r104_corpse_rekick(s->enemy, s->player) ||
          (word(p + 0x2f4) == 0x701u && half(p + 0x54a) && word(p + 0x17ac) == half(p + 0x54a) + 12u &&
           word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == 12 && half(p + 0x17ca) == 9 &&
           word(p + 0x16d0) == 0x24200002u && word(p + 0x16d4) == 0x08001000u &&
           gh_actor_motion_r104_wall_resource(&s->runtime.motion->b) && p[0x17c3] <= 1 &&
           gh_actor_motion_matches_enemy_call(&s->enemy->entry, s->runtime.motion, 2, 0, 0) &&
           s->runtime.motion->flags == 2u * p[0x17c3] &&
           s->runtime.motion->blend_frames == 5 && s->runtime.motion->motion.frames == 55 &&
           bound_recovery_row(s, p[0x17c3] ? 0xac4 : 0xabc) && half(p + 0x3ac) == 0x218));
}

static int r104_knockdown_motion(const uint8_t *p)
{
  /* A repeat Take can overwrite the last power while 253DE8's original
     * clip is already bound. Only power24 can start this recovered fall. */
  const uint32_t power = word(p + 0x17b4);
  return (power == 24 || (power == 12 && p[0x2f6] == 1)) && !p[0x2f7];
}

static int registered_em0a_charge_followup(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.entry->object.view.bytes != p ||
      s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.motion->b.model != &s->enemy->entry.initialize.model.model)
    return 0;
  const gh_enemy_entry *entry = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  /* 224090 can also select variant 1 for the R100 formation when
   * the charge loop ends. 23AA20 reads C20/C24 without a new draw.
   * Keep variant 2 on its independent C20/C28 path. */
  const int opening = entry->b.work->room == 0x100 && word(p + 0x564) == 0x20a && !half(p + 0x640) &&
                      p[0x1650] == 3 && !entry->request.entry_number && entry->request.appearance == 3;
  if (opening || entry->b.work->room == 0x103) {
    const gh_object_view *r = &entry->resource;
    if (!gh_effect_registered_em0a_charge_owner(m->b.model, &entry->object.view) ||
        m->b.model->motion_owner != m || m->b.work != entry->b.work || m->b.resource != r->bytes ||
        m->b.resource_bytes != r->file_extent || r->file_extent < 0xc2c ||
        m->motion.size != r->file_extent || !m->complete || word(p + 0x6ec) || p[0x17c3] || !positive_hp(p))
      return 0;
    if (word(p + 0x2f4) == 0x01006600u)
      return (
          m->motion.offset == word(r->bytes + 0x95c) && m->motion.bytes == r->bytes && m->bound &&
          m->sequence_valid &&
          (m->sequence_offset == word(r->bytes + 0x960) || m->sequence_offset == word(r->bytes + 0x964)));
    return word(p + 0x2f4) == 0x01016600u && bound_recovery_row(s, 0xc20);
  }
  return entry->b.work->room == 0x102 && half(p + 0x640) == 2 && p[0x1650] == 5 &&
         gh_actor_motion_registered_em0a_resource(&m->b);
}

static int bound_em0a_charge_followup(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x23a950 || word(p + 0x2f4) != 0x01016600u ||
      !registered_em0a_charge_followup(s, p))
    return 0;
  const gh_actor_motion *motion = s->runtime.motion;
  return motion->b.model->motion_owner == motion && motion->bound && motion->complete &&
         motion->sequence_valid && motion->motion.bytes == motion->b.resource &&
         motion->motion.size == motion->b.resource_bytes && motion->b.resource_bytes >= 0xc28 &&
         motion->motion.offset == word(motion->b.resource + 0xc20) &&
         motion->sequence_offset == word(motion->b.resource + 0xc24);
}

/* 23A950 is shared, including R104's registered EM03, not an MD2
 * method. Authenticate its own resource before selecting or resuming C1. */
static int registered_r104_substate66(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_object_view *r = &e->resource;
  return e->b.work && gh_enemy203_is_r104_entry(&e->request, e->b.work->room) &&
         e->object.view.bytes == p && word(p + 0x564) == 0x250 && half(p + 0x2fe) == 0x203 &&
         p[0x17c3] <= 1 && !word(p + 0x6ec) && !gh_enemy_timers_weapon_kind(&s->enemy->timers) &&
         m->b.model == &e->initialize.model.model && m->b.model->motion_owner == m &&
         gh_enemy_entry_model_has_registered_resource(m->b.model) &&
         !invalid_registered_motion_witness(s) && m->b.work == e->b.work && r->bytes &&
         r->file_extent_known && r->file_extent >= 0xc2c && r->file_extent <= r->size &&
         m->b.resource == r->bytes && m->b.resource_bytes == r->file_extent &&
         !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_handle && !m->b.borrowed_resource_snapshot_known;
}

static int bound_r104_substate66(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x23a950 || !registered_r104_substate66(s, p) ||
      !completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const uint8_t *r = s->runtime.entry->resource.bytes;
  const int random_row = bound_recovery_row(s, 0xc00) || bound_recovery_row(s, 0xc18);
  const int common = m->motion.offset == word(r + 0xc20) && m->sequence_offset == word(r + 0xc24);
  const int alternate = m->motion.offset == word(r + 0xc20) && m->sequence_offset == word(r + 0xc28);
  /* 2705D8 can replace the destination before Move's effects/terrain
     * tail. Keep the completed original invocation through that tail. */
  if (half(p + 0x2f4) != 0x6600)
    return random_row || common || alternate;
  return p[0x2f7] == 0 ? (random_row || common) : p[0x2f7] == 1 ? common : p[0x2f7] == 2 ? alternate : 0;
}

static int r700_wave_getup_owner(const gh_enemy202_move *, const uint8_t *);
static gh_actor_motion_status ground_sequence_0014fb48(gh_enemy202_move *s, const uint8_t *p)
{
  if(s->pending_ai_pc==0x257948&&half(p+0x3ae)&&
     (gh_r603_pair_getup_row(s->runtime.motion)==0xf34||gh_r603_pair_getup_row(s->runtime.motion)==0xf3c))
    return gh_enemy_sequence_effects_0014fb48(s);
  /*25E790's first sampled3988 C2 reaches the ground-effect dispatcher.
     *Its own BD2B queue is not the ordinary CORE58:02 landing packet. */
  if (s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 &&
      gh_r704_hold_death_effect_record(s->runtime.motion->b.model))
    return advance_r704_attack_effect(s);
  if (s->dispatch_pc == 0x25e600 && gh_late_boss_part_motion(s->runtime.motion->b.model) && half(p + 0x3ae))
    return advance_late_boss_part_effect(s);
  /* A transformed actor owns a registered entry but no ordinary enemy.
     * The fall can queue its root effect after switching to the flip. */
  if (!s->enemy)
    return gh_enemy_sequence_effects_0014fb48(s);
  const unsigned count = half(p + 0x3ae);
  if (count > 8)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_BOUNDS);
  const int em0a_formation = s->pending_ai_pc == 0x23a950 && word(p + 0x564) == 0x20a && !half(p + 0x640) &&
                             p[0x1650] == 3 && s->enemy->b.entry.work->room == 0x100;
  const gh_boot_work *work = s->enemy->b.entry.work;
  const int opening_getup = work->room == 0x100 && word(p + 0x564) == 0x200 && half(p + 0x640) == 20;
  /* Original EM02 row 368 has the part-zero CORE 58:02 at frame 28. */
  const int wave4_getup =
      r101_arena_em27(work, p) && half(p + 0x2f4) == 0x0d01 && p[0x2f6] == 1 && !p[0x2f7];
  const int getup =
      s->pending_ai_pc == 0x257948 &&
      (registered_em00_getup_part0(s, p) || opening_getup || wave4_getup || r102_em00_stamp11(work, p) ||
       r102_em00_stamp7_grab(work, p) || r103_heavy_recoil_getup(s->enemy, p) ||
       registered_twin_recovery(s, p) || registered_em0a_recovery_tail(s, p));
  const int r200_landing =
      work->room == 0x200 && word(p + 0x564) == 0x21a && !half(p + 0x640) && word(p + 0x2f4) == 0x02030801u;
  const unsigned em0f_blast_row =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->runtime.entry == &s->enemy->entry &&
              s->runtime.motion == &s->enemy->motion.motion && gh_enemy_r700_grenade_retained(s->enemy)
          ? gh_r700_em0f_grenade_air_row(s->runtime.motion)
          : 0;
  const int grenade =
      s->pending_ai_pc == 0x254450 && (r101_grenade_knockdown(s->enemy, p) || em0f_blast_row == 0xeac);
  const int em56_floor_dust =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && word(p + 0x2f4) == 0x01030801u &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_em56_air_paid(&s->runtime.motion->b) && !invalid_registered_motion_witness(s) &&
      bound_recovery_row(s, 0x5c0) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
  const int em71_floor_dust=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450&&
      word(p+0x2f4)==0x04030801u&&r301_em71_paid_landing_sample(s,p);
  const int blowaway = s->pending_ai_pc == 0x254450 &&
                       (em71_floor_dust || em56_floor_dust || gh_r301_em70_square_air_row(s->runtime.motion) == 0xebc ||
                        gh_r101_md3_square_air_row(s->runtime.motion) == 0xebc || r102_gate_em0a(work, p) ||
                        r200_landing || grenade || em0f_blast_row || r100_om307_landing_sequence(s, p) ||
                        r200_em02_catapult_landing(s, p) || registered_twin_radial_landing(s, p) ||
                        registered_em27_landing_sequence(s, p) || registered_em0a_recovery_tail(s, p));
  const int wall_tail = s->pending_ai_pc == 0x2508d8 && gh_late19_bound_wall_tail(s->runtime.motion) &&
                        gh_enemy_late_boss_19_retained(s->enemy, s->player);
  const int late_recoil = s->pending_ai_pc == 0x24f638 &&
                          ((p[0x2f6] == 3 && gh_late19_bound_recoil(s->runtime.motion)) ||
                           gh_late19_bound_landing_tail(s->runtime.motion)) &&
                          gh_enemy_late_boss_19_retained(s->enemy, s->player);
  const int r702_wall =
      s->pending_ai_pc == 0x2508d8 &&
      (gh_r702_19_bound_wall(s->runtime.motion) || gh_r702_19_wall_tail(s->runtime.motion)) &&
      gh_enemy_late_boss_19_retained(s->enemy, s->player);
  const int r702_recoil = s->pending_ai_pc == 0x24f638 &&
                          ((p[0x2f6] == 3 && gh_r702_19_bound_recoil(s->runtime.motion)) ||
                           gh_r702_19_landing_tail(s->runtime.motion)) &&
                          gh_enemy_late_boss_19_retained(s->enemy, s->player);
  const int body_landing =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && word(p + 0x2f4) == 0x01030801u &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_r700_wave_walk_binding(&s->runtime.motion->b) && gh_enemy_r700_wave_body_retained(s->enemy) &&
      bound_recovery_row(s, 0xebc) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
  const int em24_blast_landing =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && word(p + 0x2f4) == 0x02030801u &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_r700_em24_recovery_binding(&s->runtime.motion->b) && gh_enemy_r700_grenade_retained(s->enemy) &&
      bound_recovery_row(s, 0x1718) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
  /* 254450 lands on the MD1 5C0 clip, with one part-zero 58:02
   * record at frame 1. The original 14FB48 queue still owns emission. */
  const int opening_landing = s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && p[0x2f6] == 3 &&
                              count == 1 && gh_opening_air_bound(s->runtime.motion);
  if (!(opening_landing || em24_blast_landing || body_landing || r702_wall || r702_recoil || wall_tail ||
        late_recoil || blowaway || em0a_formation || bound_em0a_charge_followup(s, p) ||
        bound_r104_substate66(s, p) ||
        (s->dispatch_pc == 0x25e600 && (s->pending_ai_pc == 0x25e790 || s->pending_ai_pc == 0x25ed00)) ||
        (s->dispatch_pc == 0x24c0f0 &&
         (s->pending_ai_pc == 0x253de8 || getup ||
          (s->pending_ai_pc == 0x257948 &&
           (r103_arena_em00(&s->enemy->entry) || r700_wave_getup_owner(s, p)))))) ||
      !s->impact_bindings.storage.effects)
    return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_effect_create_bindings bindings = s->impact_bindings;
  bindings.model = &s->enemy->entry.initialize.model.model;
  for (; s->death_effect_cursor < count; ++s->death_effect_cursor) {
    const uint8_t *record = p + 0x3b0 + s->death_effect_cursor * 12;
    if ((record[9] & 4u) && p[0x436])
      continue;
    const int trail = grenade && record[0] == 0x58 && record[1] == 0x48 && record[8] == 0xff &&
                      record[9] == 7 && !word(record + 4);
    if (!trail && (record[0] != 0x58 || record[1] != 2 || record[8] || record[9] != 1 ||
                   word(record + 4) != UINT32_MAX))
      return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_effect_create_call *call = &s->death_effect_create;
    if (!call->active || call->complete) {
      const gh_effect_create_request attached = {
          .bank = 0x58, .index = 0x48, .mode = 0, .selector = -1, .actor = &s->enemy->entry.object.view};
      gh_effect_status status =
          trail ? gh_effect_create_actor_sequence_0014fb48(call, &attached, word(p + 0x114))
                : gh_effect_create_enemy_death_part0_00306900(call, &s->enemy->entry.object.view, -1);
      if (status)
        return stop(s, 0x306900, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    gh_effect_status status = gh_game_effect_create_00306528(call, &bindings);
    if (status || !call->complete)
      return stop(s, call->frontier ? call->frontier : 0x306528,
                  status == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
  }
  return GH_ACTOR_MOTION_OK;
}

static int registered_devil_wait(const gh_enemy202_move *, const uint8_t *);
static int registered_transform_fade(const gh_enemy202_move *, const uint8_t *);
static int registered_devil_front_motion(const gh_enemy202_move *);
static int registered_devil_counter_motion(const gh_enemy202_move *);
static int card_attack_ended(const gh_actor_motion *, const uint8_t *, unsigned, unsigned);

/* 24C378 resumes Move at 2097E0 after both 24F638 and 2508D8.
 * SEQ8 belongs to the clip just sampled. Landing or flipping can
 * already have changed the actor's destination and mirror. */
static int recoil_ground_sample(const gh_enemy202_move *s)
{
  if (s->dispatch_pc != 0x24c0f0 || (s->pending_ai_pc != 0x24f638 && s->pending_ai_pc != 0x2508d8) ||
      !s->enemy || (s->substate67_stage != 9 && s->substate67_stage != 11))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_enemy_entry *e = s->runtime.entry;
  if (!m || !e || m->b.model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || invalid_registered_motion_witness(s) ||
      (m->flags != 0 && m->flags != 2))
    return 0;
  /* 250770 can transform a key carrier before 26EB20 samples
     * the ground. Keep the very same landing through 25F1F0. */
  const uint8_t *landing = e->object.view.bytes;
  if (s->pending_ai_pc==0x2508d8 && (landing[0x2f6]==3||landing[0x2f6]==5)&&
      e==&s->enemy->entry&&m==&s->enemy->motion.motion&&gh_opening_recoil_resource(&m->b)&&
      gh_actor_motion_bound_md1_wall(m))return 1;
  if (s->pending_ai_pc == 0x24f638 && landing && word(landing + 0x2f4) == 0x202u &&
      !half(landing + 0x54a) && word(landing + 0x560) == 0x3e3 && !(word(landing + 0x16d0) & 0x200u) &&
      !(word(landing + 0x16d4) & 0x101000u) && gh_r701_take19_owner(&m->b) &&
      gh_enemy_late_boss_19_retained(s->enemy, s->player) &&
      (!s->wait_resource.owner || same_wait_resource(s, e)) &&
      completed_registered_motion_call(s, 0, 5, 2u * landing[0x17c3]) && r701_transform_sample(m, landing))
    return 1;
  /*25FE30 success publishes0202 before the original24F638
     * terrain tail. Keep EM11's actual completed E54/E5C landing,
     * rather than requiring its old0301 selector after transformation. */
  if (s->pending_ai_pc == 0x24f638 && word(e->object.view.bytes + 0x2f4) == 0x202u &&
      gh_r605_em11_resource(&m->b) && gh_enemy_late_boss_19_retained(s->enemy, s->player) &&
      same_wait_resource(s, e) &&
      completed_registered_motion_call(s, 0, 5, 2u * e->object.view.bytes[0x17c3]) &&
      (bound_recovery_row(s, 0xe54) || bound_recovery_row(s, 0xe5c)) &&
      completed_interval_sample(m, e->object.view.bytes, 2) && (half(e->object.view.bytes + 0x3ac) & 0x10u))
    return 1;
  if (s->pending_ai_pc == 0x2508d8 && (gh_r702_19_bound_wall(m) || gh_r702_19_wall_tail(m)) &&
      gh_enemy_late_boss_19_retained(s->enemy, s->player))
    return 1;
  /*274FE8 selected0D01 before this same24F638 terrain tail.
     *26EB20 still owns the terminal16C0/16C8 SEQ8, not the unissued get-up. */
  if (s->pending_ai_pc == 0x24f638 && word(e->object.view.bytes + 0x2f4) == 0xd01u &&
      gh_r700_em24_recovery_binding(&m->b) && gh_enemy_late_boss_19_retained(s->enemy, s->player) &&
      same_wait_resource(s, e) &&
      completed_registered_motion_call(s, 0, 5, 2u * e->object.view.bytes[0x17c3]) &&
      (bound_recovery_row(s, 0x16c0) || bound_recovery_row(s, 0x16c8)) &&
      card_attack_ended(m, e->object.view.bytes, m->motion.frames, half(e->object.view.bytes + 0x3ac)) &&
      completed_interval_sample(m, e->object.view.bytes, bound_recovery_row(s, 0x16c0) ? 2 : 3) &&
      (half(e->object.view.bytes + 0x3ac) & 8u))
    return 1;
  if (s->pending_ai_pc == 0x24f638 &&
      ((m->b.model->root.bytes[0x2f6] == 3 && gh_r702_19_bound_recoil(m)) || gh_r702_19_landing_tail(m)) &&
      gh_enemy_late_boss_19_retained(s->enemy, s->player))
    return 1;
  if (s->pending_ai_pc == 0x24f638 &&
      ((m->b.model->root.bytes[0x2f6] == 3 && gh_late19_bound_recoil(m)) ||
       gh_late19_bound_landing_tail(m)) &&
      gh_enemy_late_boss_19_retained(s->enemy, s->player))
    return 1;
  if (s->pending_ai_pc == 0x2508d8)
    return completed_registered_motion_call(s, 0, 3, m->flags) &&
           (gh_actor_motion_bound_md2_wall(m) || gh_actor_motion_md2_wall_landing(m) ||
            gh_late19_bound_wall(m) ||
            (gh_late19_bound_wall_tail(m) && gh_enemy_late_boss_19_retained(s->enemy, s->player)) ||
            bound_recovery_row(s, 0x584) || bound_recovery_row(s, 0x5a8) || bound_recovery_row(s, 0x578) ||
            bound_recovery_row(s, 0x59c) ||
            (gh_actor_motion_r104_wall_call(m, 3) && gh_actor_motion_r104_wall_ledger(&m->b, 10) &&
             (bound_recovery_row(s, 0xa30) || bound_recovery_row(s, 0xa38) ||
              bound_recovery_row(s, 0xa50) || bound_recovery_row(s, 0xa58))));
  if (!completed_registered_motion_call(s, 0, 5, m->flags))
    return 0;
  return bound_recovery_row(s, 0x560) || bound_recovery_row(s, 0x568) || bound_recovery_row(s, 0xa10) ||
         bound_recovery_row(s, 0xa18) || bound_recovery_row(s, 0xa20);
}

/* Shared recovery authenticates the retained own call after the original
 * chooser has already published a different AI selector. */
static int registered_stage6_owner_mirror(const gh_enemy202_move *, const uint8_t *, unsigned);
static int r700_wave_idle_call(const gh_enemy202_move *, const uint8_t *);
static int r700_wave_idle_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_wave_recovery_source(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
         gh_r700_wave_walk_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
         !p[0x17c3] && !p[0x2f7] && !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !s->runtime.timers->room_weapon_factory;
}
/*23513C keeps the same FEC/FF0 C1 throughout4B. Every completed
 * sample with interval bit8 reaches209B28->26EB20, not just157C18's
 * terminal sample. The next AI selector may already have been published. */
static int r700_wave_fec_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_wave_recovery_source(s, p) || !completed_registered_motion_call(s, 0, 10, 0) ||
      !bound_recovery_row(s, 0xfec))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (m->motion.frames != 102 || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= 102 || !completed_interval_sample(m, p, 5))
    return 0;
  uint16_t count, observed;
  const uint8_t *intervals = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  /* Original FF0 five gates: 4B/100/800/20/8. In-frame58:2 at
  * frame80 overlaps the final flag8 interval through frame101. */
  static const uint32_t gates[10] = {0x004d003au, 1u,          0x004d0029u, 0x100u,      0x004d0024u,
                                     0x800u,      0x00500037u, 0x20u,       0x00660050u, 8u};
  return intervals && count == 5 && !memcmp(intervals, gates, sizeof(gates));
}
/* A paid native EM26 Take19 survives its E54/E5C landing and the
 *following257948. Keep the live registry and captured source epoch,
 *not the old0301 selector, across274FE8's original0D handoff. */
static int r700_em26_heavy_recovery_source(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r700_em26_take19_resource(&s->runtime.motion->b) ||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      !same_wait_resource(s, s->runtime.entry) || !gh_enemy_late_boss_19_retained(s->enemy, s->player))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  return !t->held && !t->loose && !t->room_weapon_handle && !t->room_weapon_factory;
}
static int r700_em26_heavy_landing_getup(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_em26_heavy_recovery_source(s, p) || word(p + 0x2f4) != 0xd01u || !p[0x436] ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
    return 0;
  const unsigned row = bound_recovery_row(s, 0xe54) ? 0xe54 : bound_recovery_row(s, 0xe5c) ? 0xe5c : 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned frames = row == 0xe54 ? 21u : 37u;
  if (!row || m->motion.frames != frames || m->sequence_time != (float)(frames - 1) ||
      word(p + 0x430) != bits((float)(frames - 1)))
    return 0;
  uint16_t count, observed;
  const uint8_t *track = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  const uint32_t gates[4] = {frames << 16, 0x208u, ((frames << 16) | (row == 0xe54 ? 11u : 30u)), 0x10u};
  return track && count == 2 && observed == 0x218u && !memcmp(track, gates, sizeof(gates)) &&
         gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) == observed;
}
static int r700_wave_wall_getup_source(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
         gh_r700_em26_take19_resource(&s->runtime.motion->b) &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && positive_hp(p) && p[0x17c3] <= 1 && !p[0x2f7] &&
         s->enemy->r700_wall19.valid && gh_enemy_late_boss_19_retained(s->enemy, s->player) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held && !s->runtime.timers->loose &&
         !s->runtime.timers->room_weapon_handle && !s->runtime.timers->room_weapon_factory;
}
/* The real paid body collision survives0801 ->0D01. EBC is the
 * released landing C1 until257948 actually binds the get-up row. */
static int r700_wave_body_getup_source(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && p == s->runtime.entry->object.view.bytes &&
         gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && positive_hp(p) && !p[0x2f7] && p[0x17c3] <= 1 &&
         (gh_enemy_r700_wave_body_retained(s->enemy) ||
          (gh_r700_em0f_grenade_resource(&s->runtime.motion->b, 0) &&
           gh_enemy_r700_grenade_retained(s->enemy))) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) &&
         !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle &&
         !s->runtime.timers->room_weapon_factory;
}
/* Original442430[20D-205] ->257AC4. The real wall debit receipt
 * survives the A38/A58 terminal sample until the new C1 is installed. */
static int r700_em0d_wall_getup_source(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && p == s->runtime.entry->object.view.bytes &&
         gh_r700_em0d25_owner(&s->runtime.motion->b) && registered_stage6_owner_mirror(s, p, p[0x17c3]) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
         p[0x17c3] <= 1 && s->enemy->r700_wall19.valid &&
         gh_enemy_late_boss_19_retained(s->enemy, s->player) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !word(p + 0x700) && !word(p + 0x704) && !s->runtime.timers->held && !s->runtime.timers->loose &&
         !s->runtime.timers->room_weapon_handle && !s->runtime.timers->room_weapon_factory;
}
static int r700_em0d_wall_getup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_em0d_wall_getup_source(s, p))
    return 0;
  const int entry = s->dispatch_pc == 0x24c0f0 && !s->pending_ai_pc && half(p + 0x2f4) == 0xd01 &&
                    p[0x2f6] <= 1 && !p[0x2f7];
  if (s->pending_ai_pc != 0x257948 && !entry)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0xb04) || bound_recovery_row(s, 0xb0c) || bound_recovery_row(s, 0xb14)))
    return 1;
  if (half(p + 0x2f4) != 0xd01 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const unsigned row = s->reaction_resource_offset;
    return (row == 0xb04 || row == 0xb0c || row == 0xb14) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 10, 2u * p[0x17c3], 1);
  }
  return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xa38) || bound_recovery_row(s, 0xa58)) && p[0x436] &&
         m->sequence_time == (float)(m->motion.frames - 1) && word(p + 0x430) == bits(m->sequence_time);
}
static int r700_em24_getup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r700_em24_recovery_binding(&s->runtime.motion->b) ||
      !gh_r700_em24_getup_paid(&s->runtime.motion->b) ||
      (!gh_enemy_late_boss_19_retained(s->enemy, s->player) && !gh_enemy_r700_grenade_retained(s->enemy)) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s) || s->enemy->timers.held ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage)
    return 0;
  const int entry =
      s->dispatch_pc == 0x24c0f0 && !s->pending_ai_pc && half(p + 0x2f4) == 0xd01 && p[0x2f6] <= 1;
  if (s->pending_ai_pc != 0x257948 && !entry)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r700_em24_getup_row(m))
    return 1;
  if (half(p + 0x2f4) != 0xd01 || p[0x2f6] || p[0x2f7])
    return 0;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const unsigned row = (half(p + 0x3ac) & 0x200u) ? 0x1788u : 0x1790u;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 10, 2u * p[0x17c3], 1);
  }
  if (gh_enemy_r700_grenade_retained(s->enemy))
    return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1718) &&
           card_attack_ended(m, p, m->motion.frames, half(p + 0x3ac));
  return completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x16c0) || bound_recovery_row(s, 0x16c8)) &&
         card_attack_ended(m, p, m->motion.frames, half(p + 0x3ac));
}
int gh_enemy_r700_em24_getup_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->substate67_stage == 231 && s->pending_ai_pc == 0x257948 &&
         r700_em24_getup_owner(s, m->root.bytes) && gh_r700_em24_getup_row(m->motion_owner) &&
         q == &s->recovery.sound && q->model == m && q->actor == &e->object.view && !q->bank &&
         q->program == 0x8c && !q->other_actor && !q->part && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
/* Native R101 D68 EM0F keeps its own FEC until the completed4B
 * selector0D handoff, then442430[20F-202] selects257C8C F34/F3C. */
static int r101_native_em0f_getup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r101_em0f_getup_resource(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      half(p + 0x2f4) != 0x0d01 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_factory || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const int entering = s->dispatch_pc == 0x24c0f0 && !s->pending_ai_pc;
  if (!entering && s->pending_ai_pc != 0x257948)
    return 0;
  if (gh_r101_em0f_getup_bound(s->runtime.motion))
    return 1;
  if (p[0x2f6])
    return 0;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (call->active && !call->complete) {
    const unsigned row = (half(p + 0x3ac) & 0x200u) ? 0xf34 : 0xf3c;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, s->runtime.motion, row,
                                                      row + 4, 0, 10, 2u * p[0x17c3], 1);
  }
  const gh_actor_motion *m = s->runtime.motion;
  static const uint32_t gates[10] = {0x004d003au, 1u,          0x004d0029u, 0x100u,      0x004d0024u,
                                     0x800u,      0x00500037u, 0x20u,       0x00660050u, 8u};
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || !bound_recovery_row(s, 0xfec) ||
      m->motion.frames != 102 || !completed_interval_sample(m, p, 5) || !p[0x436] ||
      m->sequence_time != 101.0f || word(p + 0x430) != bits(m->sequence_time) ||
      !card_attack_ended(m, p, 102, half(p + 0x3ac)))
    return 0;
  uint16_t count, observed;
  const uint8_t *intervals = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return intervals && count == 5 && !memcmp(intervals, gates, sizeof(gates));
}

static int r700_wave_getup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (r101_native_em0f_getup_owner(s, p))
    return 1;
  if (r700_em0d_wall_getup_owner(s, p))
    return 1;
  if (r700_em24_getup_owner(s, p))
    return 1;
  /* 442430 maps both MD2 (226) and MD3 (20F) to 257C8C.
   * The same terminal FEC interval selects F34 or F3C from bit 9. */
  if (!r700_wave_recovery_source(s, p) && !r700_em26_heavy_recovery_source(s, p) &&
      !r700_wave_wall_getup_source(s, p) && !r700_wave_body_getup_source(s, p))
    return 0;
  /*3BF738 selector0D dispatches24C0F0->257948. Its outer receipt
  * is checked before state1_phase5 publishes pending_ai_pc. */
  const int entry =
      s->dispatch_pc == 0x24c0f0 && !s->pending_ai_pc && half(p + 0x2f4) == 0x0d01 && p[0x2f6] <= 1;
  if (s->pending_ai_pc != 0x257948 && !entry)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0xf34) || bound_recovery_row(s, 0xf3c)))
    return 1;
  if (half(p + 0x2f4) == 0x0d01 && !p[0x2f6]) {
    if (s->substate67_motion.active && !s->substate67_motion.complete)
      return gh_actor_motion_matches_pending_enemy_call(
          s->runtime.entry, &s->substate67_motion, m, (half(p + 0x3ac) & 0x200u) ? 0xf34 : 0xf3c,
          (half(p + 0x3ac) & 0x200u) ? 0xf38 : 0xf40, 0, 10, 2u * p[0x17c3], 1);
    return (r700_wave_wall_getup_source(s, p) && gh_r702_19_wall_tail(m) &&
            completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && p[0x436] &&
            m->sequence_time == (float)(m->motion.frames - 1) &&
            word(p + 0x430) == bits(m->sequence_time)) ||
           (r700_wave_body_getup_source(s, p) && bound_recovery_row(s, 0xebc) &&
            completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && p[0x436] &&
            m->sequence_time == (float)(m->motion.frames - 1) &&
            word(p + 0x430) == bits(m->sequence_time)) ||
           r700_em26_heavy_landing_getup(s, p) ||
           (r700_wave_fec_sample(s, p) && card_attack_ended(m, p, 102, half(p + 0x3ac)));
  }
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xf34) || bound_recovery_row(s, 0xf3c));
}
static int r702_corpse19_landed(const gh_enemy202_move *, const uint8_t *);
static int r701_em26_grab_owner(const gh_enemy202_move *, const uint8_t *);
/* Only the original completed EM0D25 samples carrying bit8 enter
 *26EB20. Authenticate the full authored intervals, including overlap. */
static int r700_em0d25_ground_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x2276b0 || s->substate67_stage != 11 ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.entry->object.view.bytes != p || !registered_stage6_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r700_em0d25_issued_row(m);
  if ((row != 0x1f10 && row != 0x1f18 && row != 0x1f24) || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames || !completed_interval_sample(m, p, 2))
    return 0;
  uint16_t count, observed;
  const uint8_t *intervals = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  static const uint32_t gates[3][4] = {
      {0, 0, 0x002c0021u, 8u},              /*1F10: zero gate;33..44 ground pitch. */
      {0x00090008u, 1u, 0x00270000u, 8u},   /*1F18: throw marker overlaps pitch. */
      {0x000b0000u, 8u, 0x0028001eu, 16u}}; /*1F24: early pitch, later choice. */
  return intervals && count == 2 && (observed & 8u) &&
         !memcmp(intervals,
                 gates[row == 0x1f10   ? 0
                       : row == 0x1f18 ? 1
                                       : 2],
                 sizeof(gates[0]));
}
static int em56_recovery_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_em56_air_paid(&s->runtime.motion->b) || p[0x2f6] > 1 || p[0x2f7] ||
      invalid_registered_motion_witness(s))
    return 0;
  const unsigned mode = half(p + 0x2f4);
  if (mode != 0xd01 && mode != 0x1401)
    return 0;
  if (!p[0x2f6] && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      bound_recovery_row(s, 0x5c0))
    return 1;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned rows[] = {0x360, 0x2b98, 0x2ba0, 0x262c, 0x618, 0x620};
    for (unsigned i = 0; i < 6; i++)
      if ((i < 4) == (mode == 0xd01) &&
          gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, rows[i],
                                                     rows[i] + 4, 0, i < 4 ? 10 : 3, 2u * p[0x17c3], 1))
        return 1;
  }
  const unsigned row = gh_em56_recover_row(s->runtime.motion);
  return mode == 0xd01 ? (row == 0x360 || row == 0x2b98 || row == 0x2ba0 || row == 0x262c)
                       : (row == 0x618 || row == 0x620);
}
static int em71_escape_follow_owner(const gh_enemy202_move *,const uint8_t *);
static int ground_pitch_caller(const gh_enemy202_move *s, const uint8_t *p)
{
  /* Extra actors have their own published entry and scene bindings. Only
     * the ordinary actor path owns the gh_enemy_actor used by its profiles. */
  /* 209B28 also evaluates the released C1's retained flags after 25F1F0. */
  if (!s->enemy && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25f1f0)
    return s->wait_resource.owner && registered_transform_fade(s, p);
  if (!s->enemy)
    return s->dispatch_pc == 0x24c0f0 && s->wait_resource.owner &&
           ((s->pending_ai_pc == 0x257e90 && registered_devil_wait(s, p) &&
             bound_recovery_row(s, s->reaction_resource_offset)) ||
            registered_devil_front_motion(s) || registered_devil_recoil_motion(s) ||
            (s->pending_ai_pc == 0x259a88 && registered_transform_flip(s, p)));
  const gh_boot_work *work = s->runtime.entry->b.work;
  if (s->dispatch_pc == 0x24c0f0 && (s->pending_ai_pc == 0x257948 || s->pending_ai_pc == 0x259a88) &&
      s->substate67_stage == 11 && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      gh_em56_recover_row(s->runtime.motion))
    return 1;
  /* 259A88's B2C/B34 get-up calls 26EB20 only while grounded.
   * The mirror is fixed at bind, the current SEQ interval is sampled. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x259a88 && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && p[0x2f6] == 1 && (half(p + 0x3ac) & 8u) &&
      gh_r104_triangle_flip_resource(&s->runtime.motion->b) &&
      gh_actor_motion_r104_wall_call(s->runtime.motion, 3) &&
      (bound_recovery_row(s, 0xb2c) || bound_recovery_row(s, 0xb34)) &&
      completed_interval_sample(s->runtime.motion, p, 2))
    return 1;
  /* Original EM71 EBC uses the same two-ray26EB20 tail at209B28.
   * Its immutable paid C1 survives the native0801v4 ->0D01 choice. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 &&
      (word(p + 0x2f4) == 0x04030801u || word(p + 0x2f4) == 0xd01u) &&
      r301_em71_paid_landing_sample(s, p) && (half(p + 0x3ac) & 8u))
    return 1;
  /* 254450 ->209B28 retains the issued floor C1 even when274FE8
     * has already committed0D01/1401. Its SEQ8 owns this tail. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && gh_em56_air_paid(&s->runtime.motion->b) &&
      !invalid_registered_motion_witness(s) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      ((bound_recovery_row(s, 0x5c0) &&
        (word(p + 0x2f4) == 0x01030801u || word(p + 0x2f4) == 0xd01u || word(p + 0x2f4) == 0x1401u)) ||
       (bound_recovery_row(s, 0x5c8) && word(p + 0x2f4) == 0x01050801u)))
    return 1;
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      p[0x17c3] <= 1 && gh_enemy_r700_grenade_retained(s->enemy) &&
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      ((bound_recovery_row(s, 0x1718) &&
        (word(p + 0x2f4) == 0x02030801u || word(p + 0x2f4) == 0xd01 || word(p + 0x2f4) == 0x1401)) ||
       (bound_recovery_row(s, 0x1720) && word(p + 0x2f4) == 0x02050801u)))
    return 1;
  /* The original20F EBC landing carries the same SEQ8 ground tail
     *after the paid50 explosion, including274FE8's newly stored action. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && gh_enemy_r700_grenade_retained(s->enemy) &&
      gh_r700_em0f_grenade_air_row(s->runtime.motion) == 0xebc &&
      (word(p + 0x2f4) == 0x02030801u || word(p + 0x2f4) == 0xd01 || word(p + 0x2f4) == 0x1401))
    return 1;
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 && s->enemy &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_r101_md3_square_air_row(s->runtime.motion) == 0xebc)
    return 1;
  /* The landing SEQ still requests terrain pitch on the sample
     * that commits recovery, before the next AI dispatch. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      p[0x17c3] <= 1 && positive_hp(p) && gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
      gh_enemy_r700_wave_body_retained(s->enemy) && bound_recovery_row(s, 0xebc) &&
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      (word(p + 0x2f4) == 0x01030801u || word(p + 0x2f4) == 0xd01 || word(p + 0x2f4) == 0x1401))
    return 1;
  /* 209B28's SEQ8 terrain tail is also reached by21A538's
     * EM26 attack. Retain all four original own MOT/SEQ pairs and both
     * Heat columns after a chooser can replace the action byte. The
     * immutable C1 owns its mirror;26EB20 does not read the next selector. */
  if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == 11 && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
      gh_r701_em26_attack_pair(s->runtime.motion) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
      (half(p + 0x3ac) & 8u) &&
      /* completed_interval_sample takes the authored record COUNT;
        * it separately compares the full sampled flag mask to raw3AC. */
      completed_interval_sample(
          s->runtime.motion, p,
          s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0xe24)   ? 1u
          : s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0xe30) ? 2u
          : s->runtime.motion->motion.offset == word(s->runtime.entry->resource.bytes + 0xe00) ? 4u
                                                                                               : 7u))
    return 1;
  if (r700_em0d25_ground_sample(s, p))
    return 1;
  if (r100_om307_getup_call(s, p, 0) || r100_om307_getup_call(s, p, 1))
    return 1;
  /* The close attack leaves its last clip bound while the chooser
     * commits a new selector before the common terrain-alignment tail. */
  if (s->pending_ai_pc == 0x22b790 && s->runtime.motion && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && gh_r603_attack_owner(&s->runtime.motion->b) &&
      completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3])) {
    const uint8_t *row = s->runtime.entry->resource.bytes + 0x21f4;
    const gh_actor_motion *m = s->runtime.motion;
    return m->motion.offset == word(row) &&
           (m->sequence_offset == word(row + 4) || m->sequence_offset == word(row + 8));
  }
  /*22DF68 and the assisting3E sample the same66-frame2184 landing before209B28.
   *Its sole native interval[15,66) is SEQ8. The final chooser may have
   *replaced3D/3E with0D/14; the completed own C1 still owns this frame. */
  if ((s->pending_ai_pc == 0x22d938 || s->pending_ai_pc == 0x22dff0) && s->substate67_stage == 11 &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && registered_own_motion_resource(s) &&
      !invalid_registered_motion_witness(s) &&
      (s->pending_ai_pc == 0x22d938 ? gh_r603_pair3d_row(s->runtime.motion)
                                    : gh_r603_pair3e_row(s->runtime.motion)) == 0x2184 &&
      (half(p + 0x3ac) & 8u) && completed_interval_sample(s->runtime.motion, p, 1))
    return 1;
  if ((s->pending_ai_pc == 0x257948 || s->pending_ai_pc == 0x259a88) && s->substate67_stage == 11 &&
      gh_r603_pair_getup_row(s->runtime.motion) && (half(p + 0x3ac) & 8u) &&
      completed_interval_sample(s->runtime.motion, p,
                                gh_r603_pair_getup_row(s->runtime.motion) == 0xf34 ? 2u : 1u))
    return 1;
  const int counter_motion = s->pending_ai_pc == 0x25bcc0 || s->pending_ai_pc == 0x257948;
  const int opening_counter =
      work && counter_motion && work->room == 0x100 && word(p + 0x564) == 0x200 && half(p + 0x640) == 20;
  const int arena_counter = counter_motion && r103_arena_em00(s->runtime.entry);
  /* The final counter sample commits the fall or getup before the terrain tail. */
  const unsigned state = half(p + 0x2f4);
  const int counter_tail =
      s->pending_ai_pc == 0x25bcc0 &&
      (p[0x2f7] == 1 ||
       (!p[0x2f7] && (state == 0x0d01 || state == 0x1401 || (state == 0x0202 && !positive_hp(p)))));
  /* Original shared26EB20 receives the completed25BCC0 caller even
     * after its sample changed the live AI state. Authenticate the acquired
     * own-resource528/530 C1, not a room/stamp or later mutable selector. */
  const gh_object_view *counter_resource = s->runtime.entry ? &s->runtime.entry->resource : NULL;
  const int canonical_counter =
      counter_tail && (registered_em00_escape_counter_motion(s) || exchanged_escape_motion(s)) &&
      counter_resource->source.owner &&
      !gh_game_objects_validate_source(counter_resource->source.owner, &counter_resource->source,
                                       counter_resource->bytes, counter_resource->file_extent);
  const int story_counter =
      (r102_em00_stamp11(work, p) || r102_em00_stamp3(work, p) || r102_em00_stamp7_grab(work, p)) &&
      (counter_tail || s->pending_ai_pc == 0x257948);
  const int getup_pitch = s->enemy && s->pending_ai_pc == 0x257948 &&
                          (registered_em00_getup_motion(s) || r103_heavy_recoil_getup(s->enemy, p) ||
                           r104_heavy_recoil_getup(s->enemy, p) || registered_em0a_recovery_tail(s, p) ||
                           registered_em00_wall_getup(s, p));
  const int wave4_getup = ((s->pending_ai_pc == 0x257948 && state == 0x0d01) ||
                           (s->pending_ai_pc == 0x259a88 && state == 0x1401)) &&
                          p[0x2f6] == 1 && !p[0x2f7];
  const int wave4_counter = (counter_tail || wave4_getup) && r101_arena_em27(work, p);
  const int west_counter = counter_tail && r100_west_short_grab(work, p);
  const int card_counter = (counter_tail || wave4_getup) &&
                           gh_effect_registered_r101_em27_short_owner(
                               &s->runtime.entry->initialize.model.model, &s->runtime.entry->object.view);
  const int twin =
      (s->pending_ai_pc == 0x259a88 || s->pending_ai_pc == 0x257948) && registered_twin_recovery(s, p);
  const int arena_flip =
      s->pending_ai_pc == 0x259a88 && (arena_md2_flip(s, p, 1) || registered_rise_flip_owner(s, p));
  const int counter = s->dispatch_pc == 0x24c0f0 &&
                      (opening_counter || arena_counter || story_counter || wave4_counter || west_counter ||
                       card_counter || getup_pitch || canonical_counter || arena_flip);
  const int em0a_formation = s->pending_ai_pc == 0x23a950 && word(p + 0x564) == 0x20a && !half(p + 0x640) &&
                             p[0x1650] == 3 && work->room == 0x100;
  /* The FEC grab also requests 26EB20 from its ordinary stage 11
     * tail when the active sequence interval carries the pitch bit. */
  /* The escape's own FFC sequence requests this stage-11 ground
   * alignment from its pitch interval before the rank debit. */
  if (s->pending_ai_pc == 0x2367c0 && s->substate67_stage == 11 && s->enemy &&
      s->runtime.entry == &s->enemy->entry && s->runtime.entry->object.view.bytes == p &&
      s->runtime.motion == &s->enemy->motion.motion && word(p + 0x2f4) == 0x74f00u &&
      half(p + 0x3ac) == 0x208 && gh_r301_em71_pair_lender(s->runtime.entry, work) &&
      bound_recovery_row(s, 0xffc))
    return 1;
  /* 236C18 has selected 0D01 but the final FFC interval still
   * owns the pitch bit until the next motion call. */
  if (s->substate67_stage == 11 && word(p + 0x2f4) == 0x0d01u && half(p + 0x3ac) == 0x208 &&
      em71_escape_follow_owner(s, p))
    return 1;
  const int em0f_grab_pitch =
      s->pending_ai_pc == 0x234d30 && s->enemy &&
      (r101_arena_em0f(s->enemy) || (s->substate67_stage == 11 && r700_wave_fec_sample(s, p)));
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x24f638 && s->substate67_stage == 11 &&
      r700_em26_heavy_landing_getup(s, p))
    return 1;
  /* 209B28 consumes the current EBC interval bit8, before its bit10
     * lethal landing. Keep the paid D08 ->0801 actor and full own C1. */
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->substate67_stage == 11 && s->enemy &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p &&
      ((half(p + 0x2f4) == 0x801 && p[0x2f6] == 3 && p[0x2f7] == 1 &&
        gh_r301_em70_square_air_row(s->runtime.motion) == 0xebc) ||
       /* 254F6C..7C writes0102 before209B28 in this same update.
          * The sampled EBC (bit8|10) remains the caller until the next Move;
          * do not require an unissued F0C/F14 standing-death clip here. */
       (word(p + 0x2f4) == 0x102u && s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x301 &&
        gh_em70_paid_death(&s->runtime.motion->b) &&
        (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4 || word(p + 0x17b4) == 6) &&
        (half(p + 0x3ac) & 0x10u) && s->runtime.motion->motion.frames == 19 &&
        bound_recovery_row(s, 0xebc) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))) &&
      !invalid_registered_motion_witness(s) && completed_interval_sample(s->runtime.motion, p, 2) &&
      (half(p + 0x3ac) & 8u))
    return 1;
  if (r700_wave_getup_owner(s, p))
    return 1;
  const int blast_fall =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && s->enemy &&
      (r101_grenade_knockdown(s->enemy, p) || (r101_arena_em0f(s->enemy) && state == 0x0102 && !p[0x2f6] &&
                                               !p[0x2f7] && !positive_hp(p) && word(p + 0x17b4) == 50));
  const int em0a_fall = s->dispatch_pc == 0x24c0f0 &&
                        (r102_gate_em0a(work, p) || registered_em0a_recovery_tail(s, p)) &&
                        (s->pending_ai_pc == 0x254450 || s->pending_ai_pc == 0x257948);
  const int arena_slide =
      (s->pending_ai_pc == 0x2236e8 || (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x257948)) &&
      r103_arena_em0a(s->runtime.entry);
  const uint8_t *slide_record = NULL;
  const int bound_slide = em0a_slide_sequence(s, p, &slide_record);
  const int catapult_landing =
      s->dispatch_pc == 0x24c0f0 && work && work->room == 0x200 && word(p + 0x564) == 0x21a &&
      !half(p + 0x640) &&
      ((s->pending_ai_pc == 0x254450 && ((state == 0x0801 && p[0x2f6] == 3 && p[0x2f7] == 2) ||
                                         (state == 0x0d01 && !p[0x2f6] && !p[0x2f7]))) ||
       (s->pending_ai_pc == 0x257948 && state == 0x0d01 && p[0x2f6] == 1 && !p[0x2f7]));
  const int north_wall = s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x2508d8 && p[0x2f6] == 5 &&
                         registered_north_wall_motion(s, p);
  /* 209B28's flag-8 terrain tail also consumes 22FAE0 ->22FEC0.
     * Authenticate all three original EM79 pairs, including their heat SEQs;
     * the final sample can already have published the following selector. */
  if (s->pending_ai_pc == 0x22fae0 && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && gh_r804_entry_binding(&s->runtime.motion->b) &&
      p[0x17c3] <= 1 && registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
      bound_attack_pair(s, (const uint16_t[]){0x203c, 0x2048, 0x2054}, 3))
    return 1;
  if (s->pending_ai_pc == 0x259a88 && r804_hold_flip(s, p))
    return 1;
  /* 237AB0 reuses 26EB20 on both throw clips. The last sample
     * may already have selected the next action. */
  if (s->pending_ai_pc == 0x2373b0 && r804_hold54_owner(s, p) &&
      completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x20d8))
    return 1;
  if (s->pending_ai_pc == 0x237ab0 && r804_hold56_owner(s, p) &&
      completed_registered_motion_call(s, 0, 0, 0) &&
      (bound_recovery_row(s, 0x2118) || bound_recovery_row(s, 0x2120)))
    return 1;
  if (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x259548 && half(p + 0x3ac) == 8 && p[0x2f6] == 1 &&
      r702_corpse19_landed(s, p))
    return 1;
  const int landed_wave = s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x259548 &&
                          half(p + 0x3ac) == 0x208 && gh_actor_motion_bound_landed_wave(s->runtime.motion);
  return (s->pending_ai_pc == 0x2282b8 &&
          gh_r202_escort29_clip(s->runtime.motion->b.model, &s->runtime.entry->object.view)) ||
         r200_em02_catapult_landing(s, p) || registered_twin_radial_landing(s, p) || landed_wave ||
         (s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450&&
          (p[0x2f6]==3||p[0x2f6]==5)&&gh_opening_air_bound(s->runtime.motion))||
         north_wall || recoil_ground_sample(s) || r100_om307_landing_sequence(s, p) ||
         registered_em27_landing_sequence(s, p) || catapult_landing || counter || twin || em0a_formation ||
         bound_em0a_charge_followup(s, p) || bound_r104_substate66(s, p) || em0a_fall || blast_fall ||
         em0f_grab_pitch || arena_slide || bound_slide ||
         (s->dispatch_pc == 0x25e600 &&
          (s->pending_ai_pc == 0x25e790 || s->pending_ai_pc == 0x25ed00 || s->pending_ai_pc == 0x25f1f0)) ||
         (s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x253de8);
}

static gh_actor_motion_status death_ground_pitch_0026eb20(gh_enemy202_move *s, uint8_t *p)
{
  if (!ground_pitch_caller(s, p))
    return stop(s, 0x26eb20, GH_ACTOR_MOTION_UNSUPPORTED);
  float matrix[16];
  memcpy(matrix, p + 0x80, sizeof(matrix));
  for (; s->death_ground_cursor < 2; ++s->death_ground_cursor) {
    const unsigned i = s->death_ground_cursor;
    const float local[3] = {0, 0, i ? -.25f : .25f};
    float *point = s->death_ground[i];
    if (gh_scene_at_apply_world_001508d8(matrix, local, point))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    float hit_point[4] = {0, 0, 0, 1};
    /* Actual 2DB6D0 initializes both endpoints to VF0. It never copies
         * the input position into either endpoint; only a miss reads its Y. */
    gh_scene_ray_request ray = {
        .from = {0, -49, 0, 1}, .to = {0, 0, 0, 1}, .mask = 2, .segmented = 1, .hit_position = hit_point};
    int hit = 0;
    uint32_t pc = 0;
    if (gh_scene_ray_query_00131e10(s->runtime.bindings->actors, &ray, &hit, &pc))
      return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
    if (hit == 1)
      point[1] = hit_point[1];
  }
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x26eb20, GH_ACTOR_MOTION_CALLEE);
  const float dx = sub(s->death_ground[0][0], s->death_ground[1][0]);
  const float dz = sub(s->death_ground[0][2], s->death_ground[1][2]);
  const float dy = sub(s->death_ground[0][1], s->death_ground[1][1]);
  volatile float distance = sqrtf(add(mul(dx, dx), mul(dz, dz)));
  if (fesetenv(&env) || !isfinite(distance) || !isfinite(dy))
    return stop(s, 0x1f7e80, GH_ACTOR_MOTION_UNSUPPORTED);
  float angle;
  uint32_t pc = 0;
  if (gh_game_angle_001f8180(dy, distance, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x1f8180, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x26eb20, GH_ACTOR_MOTION_CALLEE);
  const float pitch = mul(mul(number(word(p + 0x1708)), .9f), mul(-angle, .1f));
  if (fesetenv(&env) || !isfinite(pitch))
    return stop(s, 0x26eb20, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x1708, ordered_abs(pitch) < .01f ? 0 : bits(pitch));
  if (ordered_abs(pitch) >= .01f)
    put(p + 0x100, bits(pitch));
  return GH_ACTOR_MOTION_OK;
}
