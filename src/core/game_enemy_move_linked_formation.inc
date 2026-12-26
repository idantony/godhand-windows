static int registered_linked_motion_owner(const gh_enemy202_move *s, const uint8_t *p, size_t row_end)
{
  const gh_enemy_entry *entry = &s->enemy->entry;
  const gh_actor_motion *motion = &s->enemy->motion.motion;
  const gh_object_view *resource = &entry->resource;
  return s->runtime.entry == entry && s->runtime.motion == motion && entry->object.view.bytes == p &&
         registered_motion(&s->runtime) && motion->b.model == &entry->initialize.model.model &&
         resource->kind == entry->request.object_kind && resource->file_extent_known &&
         resource->file_extent >= row_end && resource->file_extent <= resource->size &&
         motion->b.resource_bytes == resource->file_extent;
}

static int registered_linked_turn_effect(const gh_enemy202_move *s, const uint8_t *p,
                                         const uint8_t **record)
{
  *record = NULL;
  if (!s->enemy || s->pending_ai_pc != 0x230f20 || !registered_linked_motion_owner(s, p, 0x1c0))
    return 0;
  const gh_object_view *resource = &s->enemy->entry.resource;
  const gh_actor_motion *motion = &s->enemy->motion.motion;
  const size_t sequence = word(resource->bytes + 0x1bc);
  if (!motion->bound || !motion->complete || !motion->sequence_valid ||
      motion->motion.offset != word(resource->bytes + 0x1b8) || motion->sequence_offset != sequence ||
      sequence > resource->file_extent || resource->file_extent - sequence < 0x20)
    return 0;
  const uint8_t *seq = resource->bytes + sequence;
  const size_t offset = half(seq + 0x14);
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || half(seq + 0x16) != 1 ||
      offset > resource->file_extent - sequence || resource->file_extent - sequence - offset < 12)
    return 0;
  const uint8_t *source = seq + offset;
  if (word(source) != UINT32_MAX || source[7] != 0x58 || source[8] != 2 || source[9] || source[10] != 1)
    return 0;
  /* 230F9C selects 1B8/1BC for the card carrier too. The 2C8978 queue
     * retains frame 32 in +41C even after +430 has advanced. Only this
     * issued 2A8578 invocation may reach the common part-zero 306900 call. */
  if (half(p + 0x3ae) &&
      gh_effect_registered_r101_em27_short_owner(motion->b.model, &s->runtime.entry->object.view)) {
    const unsigned flags = motion->original_call.flags;
    if (word(p + 0x2f4) != 0x00014200u || half(p + 0x3ae) != 1 || s->death_effect_cursor > 1 ||
        (flags != 0 && flags != 2) || !completed_registered_motion_call(s, 0, 5, flags) ||
        half(source + 4) != 32 || source[6] != 0x80 || source[11] || motion->sequence_stage ||
        !motion->sequence_effect_gate || !(p[0x410] & 0x80) ||
        word(p + 0x41c) != bits(motion->sequence_time) || !isfinite(motion->sequence_window) ||
        !(motion->sequence_time >= 32.0f && motion->sequence_time < 32.0f + motion->sequence_window))
      return 0;
  }
  *record = source;
  return 1;
}

/* Matched cEm00_stepTurnToLinkedObject: ordinary dependencies use 1B8/1BC.
 * 213/217's separate 2F6C/2F70 and fx6 path remains unsupported here. */
static gh_actor_motion_status advance_formation_00230f20(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 230, TRACK, STEP, CHOOSE, ROTATE, TRANSLATE, MARKERS, SOLID, GIVE };
  gh_enemy_actor *enemy = s->enemy;
  const gh_boot_work *work = enemy->entry.b.work;
  gh_title_player_view *actor = &enemy->entry.object.view;
  gh_actor_motion *motion = &enemy->motion.motion;
  uint32_t pc = 0;
  const int opening_actor = work && work->room == 0x100 && half(p + 0x2fe) == 0x202 &&
                            word(p + 0x564) == 0x200 && half(p + 0x640) == 20 && !p[0x1650] &&
                            !word(p + 0x16c4) && half(p + 0x2f4) == 0x4200 && p[0x2f6] <= 1 && !p[0x2f7];
  int opening_pair = 0;
  if (opening_actor) {
    const uint32_t partner = word(p + 0x17a0);
    gh_title_player_view peer = {0};
    uint32_t target_pc = 0;
    const int resolved = partner && s->targets.resolve &&
                         !s->targets.resolve(s->targets.context, partner, &peer, &target_pc);
    const int peer_match = resolved && peer.bytes && peer.size >= 0x642 &&
                           peer.original_vtable214 == 0x4479c8 && half(peer.bytes + 0x2fe) == 0x202 &&
                           word(peer.bytes + 0x564) == 0x203 && half(peer.bytes + 0x640) == 19;
    /* This marker clears the partner after it starts the paired response. */
    opening_pair = peer_match || (!partner && p[0x2f6] == 1 && word(p + 0x5f4) == 1);
  }
  const uint32_t dependency = word(p + 0x564);
  const int registered_ordinary =
      dependency != 0x213 && dependency != 0x217 && registered_linked_motion_owner(s, p, 0x1c0);
  if ((!registered_ordinary && (dependency != 0x200 || (!r100_at2_formation(work, p) && !opening_pair))) ||
      p[0x2f7])
    return stop(s, 0x230f20, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    gh_actor_motion_status status = enemy_attack_record_contact_00262a10(s, p);
    if (status)
      return status;
    s->substate67_stage = p[0x2f6] == 0 ? BIND : p[0x2f6] == 1 ? TRACK : MARKERS;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    const gh_object_view *resource = &enemy->entry.resource;
    if (!call->active) {
      if (!resource->bytes || !resource->file_extent_known || resource->file_extent < 0x1c0 ||
          resource->file_extent > resource->size || motion->b.resource != resource->bytes)
        return stop(s, 0x230fb8, GH_ACTOR_MOTION_BOUNDS);
      p[0x1864] = 0;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, motion, &motion->b, word(resource->bytes + 0x1b8), word(resource->bytes + 0x1bc), 0, 5,
          p[0x17c3] ? 2 : 0, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    put(p + 0x5f0, 22);
    put(p + 0x5f8, 15);
    put(p + 0x5f4, 0);
    put(p + 0x5fc, 0);
    ++p[0x2f6];
    s->substate67_stage = TRACK;
  }
  if (s->substate67_stage == TRACK) {
    const uint32_t delay = word(p + 0x5f8), tracking = word(p + 0x5f0);
    const uint32_t handle = word(p + 0x17a0);
    if (tracking && (handle || delay <= 1)) {
      const gh_title_player_view *target_actor = s->player;
      gh_title_player_view peer;
      if (handle) {
        gh_actor_motion_status status = formation_attack_peer(s, handle, &peer, 0x231060);
        if (status)
          return status;
        target_actor = &peer;
      }
      gh_actor_motion_status status = turn_formation_target_002a7498(s, p, target_actor);
      if (status)
        return status;
    }
    if (delay)
      put(p + 0x5f8, delay - 1);
    if (tracking)
      put(p + 0x5f0, tracking - 1);
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    if (!enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(
        motion, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status status = choose_after_substate_002705d8(s, p);
    if (status)
      return status;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = MARKERS;
  }
  if (s->substate67_stage == MARKERS) {
    if ((half(p + 0x3ac) & 2u) && !word(p + 0x5f4)) {
      const uint32_t handle = word(p + 0x17a0);
      if (handle) {
        gh_title_player_view peer;
        gh_actor_motion_status status = formation_attack_peer(s, handle, &peer, 0x26ec60);
        if (status)
          return status;
        uint8_t *chosen = peer.bytes;
        if (half(chosen + 0x2fe) == half(p + 0x2fe) && !chosen[0x2f4] &&
            number(word(chosen + 0x54c)) <= 0) {
          chosen[0x2f4] = chosen[0x2f6] = chosen[0x2f7] = 0;
          chosen[0x2f5] = 0x65;
        }
      }
      put(p + 0x5f4, 1);
      put(p + 0x17a0, 0);
    }
    s->substate67_stage = SOLID;
  }
  if (s->substate67_stage == SOLID) {
    if ((half(p + 0x3ac) & 0x20u) &&
        (!enemy->b.solids || gh_collision_solid_set_enabled_001351d8(enemy->b.solids, actor, 0, &pc)))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = GIVE;
  }
  if (s->substate67_stage == GIVE) {
    const unsigned flags = half(p + 0x3ac);
    if (flags & 1u) {
      stamp19_attack_parameters(p, 30, 2, 0x3e);
      const gh_actor_motion_status status = gh_enemy_attack_area_00260b30(s);
      if (status)
        return status;
    }
    if (flags & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

/* 26EC60 replaces only the action bytes. Authenticate the interrupted
 * call before 231254 clears its receipt. 221F1C, 222090/C8 and both
 * final combo calls at 2227C0/22285C pass T1=0, so 2A85B8 releases. */
static int linked_partner_predecessor(const gh_enemy202_move *s, const uint8_t *p, uint16_t flags)
{
  if (s->runtime.entry->request.dependency_kind == 0x203) {
    /* 26EC60 can also take this partner during phase 5. Its phase 4
         * bind uses 4CC/4D0 with the same two-frame release as phase 6. */
    if (bound_recovery_row(s, 0x4cc) || bound_recovery_row(s, 0x4e0))
      return !word(p + 0x6ec) && completed_registered_motion_call(s, 0, 2, flags);
    /* Both ordinary 233738 choices (2338DC/233A80) issue a releasing
         * blend 3. Neither 26EC60 nor 2311A8 tests the outgoing SEQ mask. */
    if (bound_recovery_row(s, 0x474) || bound_recovery_row(s, 0x4a4))
      return !word(p + 0x6ec) && completed_registered_motion_call(s, 0, 3, flags);
    /* 26EC60 may interrupt a live 21F658 attack. Its alternate
         * SEQ is still bound when 231254 releases the outgoing call. */
    if (!flags && !word(p + 0x6ec) && bound_unarmed_melee_pair(s))
      return 1;
    return bound_recovery_row(s, 0x4b8) && completed_registered_motion_call(s, 0, 10, flags);
  }
  if (!completed_registered_motion_call(s, 0, 10, flags))
    return 0;
  /* 26EC60 can interrupt an arena chase before 231254 releases C0/C4.
     * The previous sequence sample belongs to this actor's own MD0. */
  if (s->runtime.entry->request.appearance == 6) {
    const gh_actor_motion *m = s->runtime.motion;
    const int chase = bound_recovery_row(s, 0xb0);
    const int grab = bound_attack_pair(s, (const uint16_t[]){0x50c}, 1);
    if (chase || grab)
      return registered_unarmed_em00_choice_owner(s, p) && m->sequence_time >= 0 &&
             m->sequence_time < m->motion.frames && (!grab || m->motion.frames == 61) &&
             completed_interval_sample(m, p, grab ? 4 : 0);
  }
  if (s->runtime.entry->request.appearance == 6 && bound_attack_pair(s, (const uint16_t[]){0x138}, 1)) {
    /* 26EC60 can also select this actor during the 138 swing.
         * Its two SEQs retain the eight intervals until 231254. */
    const gh_actor_motion *m = s->runtime.motion;
    return registered_unarmed_em00_choice_owner(s, p) && m->motion.frames == 96 && m->sequence_time >= 0 &&
           m->sequence_time < 96 && completed_interval_sample(m, p, 8);
  }
  if (bound_recovery_row(s, 0xc0)) {
    const gh_actor_motion *m = s->runtime.motion;
    return s->runtime.entry->request.appearance == 6 && registered_unarmed_em00_choice_owner(s, p) &&
           m->motion.frames == 36 && m->sequence_time >= 0 && m->sequence_time < 36 &&
           completed_interval_sample(m, p, 0);
  }
  for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
    if (bound_recovery_row(s, default_6c_rows[i]))
      return 1;
  return registered_unarmed_em00_choice_owner(s, p) && bound_em00_attack_pair(s);
}

static int registered_linked_partner(const gh_enemy202_move *s, const uint8_t *p, int binding)
{
  const gh_enemy_entry *entry = &s->enemy->entry;
  const gh_actor_motion *motion = &s->enemy->motion.motion;
  const gh_actor_motion_call *call = &s->substate67_motion;
  const gh_enemy_request *request = &entry->request;
  const int em03 = request->dependency_kind == 0x203;
  const int balcony = word(p + 0x564) == 0x227;
  const int opening_partner = em03 && entry->b.work && r101_em03_stamp0(entry->b.work->room, p);
  const int arena = request->dependency_kind == 0x200 && request->appearance == 6;
  if (balcony) {
    /* EM00 equipped by the fourth-wave EMS entry dispatches through
         * runtime EM27 as well. The partner still owns its own MD0. */
    const int side = gh_enemy_entry_model_is_r101_wave4(motion->b.model) &&
                     registered_unarmed16_owner(s, p) && !invalid_registered_motion_witness(s);
    if ((!side && !registered_balcony_unarmed(s, p)) || p[0x1864] > 1)
      return 0;
  } else if (!entry->b.work || entry->b.work->room != 0x101 || request->dependency_flags ||
             request->flags != (em03 && !opening_partner ? 1u : 0u) ||
             (!arena && request->appearance != (opening_partner ? 1
                                                : em03          ? 0
                                                                : 4)) ||
             half(p + 0x640) != request->entry_number || p[0x1650] != request->appearance ||
             !gh_enemy202_is_room_supported_profile(request, entry->b.work->room))
    return 0;
  if (!registered_linked_motion_owner(s, p, 0x1c8) || !own_motion_resource(&motion->b) ||
      !gh_enemy_entry_model_has_registered_resource(motion->b.model))
    return 0;
  const uint16_t flags = p[0x17c3] ? 2 : 0;
  if (!binding)
    return bound_recovery_row(s, 0x1c0) && completed_registered_motion_call(s, 0, 10, flags);
  if (!call->active) {
    if (!balcony)
      return linked_partner_predecessor(s, p, flags);
    /* 439090[227-20A] targets 231214. The leader has already
         * written 6500. Authenticate the interrupted C1 until 231254
         * releases it, including chase and the exit from 23AFD8. */
    const uint8_t *r = entry->resource.bytes;
    if (p[0x17c3] > 1)
      return 0;
    /* 26EC60 can select a partner during 23AFD8's looping guard. The
         * new action is already 6500 while 39C still owns the last sample. */
    if (registered_balcony_unarmed(s, p) && bound_recovery_row(s, 0x39c))
      return completed_registered_motion_call(s, 0, 3, flags) && motion->motion.frames == 31 &&
             motion->sequence_time >= 0 && motion->sequence_time < motion->motion.frames &&
             completed_interval_sample(motion, p, 1);
    /* 23E784 selects 3B4 at high rank. Its C1 seeks to frame
         * two before 26EC60 can reassign the dodging partner. */
    if (registered_balcony_unarmed(s, p) && bound_recovery_row(s, 0x3b4))
      return completed_registered_motion_call(s, 0x40000000u, 2, flags) && motion->motion.frames == 41 &&
             motion->sequence_time >= 2 && motion->sequence_time < motion->motion.frames &&
             completed_interval_sample(motion, p, 3);
    /* A second leader can select the first before its 230F20
         * windup has ended. 1B8 uses five blend frames, not ten. */
    if (gh_enemy_entry_model_is_r101_wave4(motion->b.model) && bound_recovery_row(s, 0x1b8))
      return completed_registered_motion_call(s, 0, 5, flags) && motion->motion.frames == 61 &&
             completed_interval_sample(motion, p, 6);
    if (!completed_registered_motion_call(s, 0, 10, flags))
      return 0;
    /* 26EC60 can interrupt the B0 walk or the faster B8 run. */
    if (gh_enemy_entry_model_is_r101_wave4(motion->b.model)) {
      const unsigned frames = bound_recovery_row(s, 0xb0) ? 61 : bound_recovery_row(s, 0xb8) ? 70 : 0;
      if (frames)
        return motion->motion.frames == frames && motion->sequence_time >= 0 &&
               motion->sequence_time < frames && completed_interval_sample(motion, p, 0);
    }
    const int chase = bound_recovery_row(s, 0xc0);
    if (chase || bound_recovery_row(s, 0x3a4))
      return motion->motion.frames == (chase ? 36u : 16u) && motion->sequence_time >= 0 &&
             motion->sequence_time < motion->motion.frames && completed_interval_sample(motion, p, 0);
    for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
      if (bound_recovery_row(s, default_6c_rows[i]))
        return completed_interval_sample(motion, p, 0);
    const gh_em27_short_attack *short_pair = gh_em27_short_pair(
        r, entry->resource.file_extent, motion->motion.offset, motion->sequence_offset, NULL);
    if (short_pair)
      return motion->motion.frames == short_pair->frames &&
             completed_interval_sample(motion, p, short_pair->intervals);
    if (entry->resource.file_extent >= 0x144 && motion->motion.offset == word(r + 0x138))
      return (motion->sequence_offset == word(r + 0x13c) || motion->sequence_offset == word(r + 0x140)) &&
             motion->motion.frames == 96 && completed_interval_sample(motion, p, 8);
    return entry->resource.file_extent >= 0x6c4 && motion->motion.offset == word(r + 0x6b8) &&
           motion->sequence_offset == word(r + 0x6c0) && motion->motion.frames == 176 &&
           completed_interval_sample(motion, p, 6);
  }
  if (balcony && registered_balcony_unarmed(s, p))
    return gh_actor_motion_matches_pending_enemy_call(entry, call, motion, 0x1c0, 0x1c4, 0, 10, flags, 1);
  return recovery_call_has_row(s, 0x1c0) && !call->complete && call->release_previous &&
         call->next.model == motion->b.model && call->next.work == entry->b.work &&
         own_motion_resource(&call->next) && call->next.resource_bytes == entry->resource.file_extent &&
         !call->start_frame_bits && call->blend_frames == 10 && call->flags == flags;
}

/* 26EC60's selected cEm00 partner uses the original 1C0/1C4 response. */
/* The partner executes from its own 6500 state. 230F20 can already have
 * released the link. Check the recipient's model and C1, not the sender's. */
static int registered_formation_recipient(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion_bindings *b = &s->runtime.motion->b;
  if (!gh_enemy_entry_model_has_registered_resource(b->model) ||
      b->model->motion_owner != s->runtime.motion || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known || word(p + 0x6ec))
    return 0;
  const unsigned md = s->runtime.entry->initialize.model.occurrence;
  switch (word(p + 0x564)) {
  case 0x200:
    return registered_unarmed_em00_choice_owner(s, p) || arena_em00_unarmed(s, p);
  case 0x202:
    return md == 4 && registered_canonical_em02_grab_owner(s, p);
  case 0x203:
    return md == 1 && registered_canonical_em02_grab_owner(s, p);
  case 0x20a:
    return md == 2 && registered_em0a_locomotion_owner(s, p);
  default:
    return 0;
  }
}

static gh_actor_motion_status advance_formation_partner_002311a8(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 239, VOICE, STEP, CHOOSE = PARTNER_CHOOSE, ROTATE, TRANSLATE };
  gh_enemy_actor *enemy = s->enemy;
  const gh_boot_work *work = enemy->entry.b.work;
  const gh_title_player_view *actor = &enemy->entry.object.view;
  gh_actor_motion *motion = &enemy->motion.motion;
  uint32_t pc = 0;
  const int opening_partner = work && work->room == 0x100 && actor->original_vtable214 == 0x4479c8 &&
                              half(p + 0x2fe) == 0x202 && word(p + 0x564) == 0x203 &&
                              half(p + 0x640) == 19 && !p[0x1650] && !word(p + 0x16c4) &&
                              half(p + 0x2f4) == 0x6500 && p[0x2f6] <= 1 && !p[0x2f7];
  /* 2705D8 may have committed a new state before a paused root update. */
  const uint32_t dependency = word(p + 0x564);
  const unsigned row = gh_enemy_partner_row(dependency);
  const int registered = registered_linked_motion_owner(s, p, row + 8);
  const int recipient = registered && registered_formation_recipient(s, p);
  const int response = recipient && bound_recovery_row(s, row) && !(motion->original_call.flags & ~2u) &&
                       completed_registered_motion_call(s, 0, 10, motion->original_call.flags);
  const int resumed = response && s->substate67_stage >= CHOOSE && s->substate67_stage <= TRANSLATE;
  const unsigned stage = s->substate67_stage ? s->substate67_stage : (p[0x2f6] ? STEP : BIND);
  const int linked =
      (work && work->room == 0x101 && (dependency == 0x200 || dependency == 0x203)) || dependency == 0x227;
  const int registered_partner = linked ? (stage < BIND || stage > CHOOSE ||
                                           word(p + 0x2f4) == (stage <= VOICE ? 0x6500u : 0x16500u)) &&
                                              registered_linked_partner(s, p, stage == BIND)
                                        : (registered && (dependency == 0x214 || dependency == 0x215)) ||
                                              (recipient && half(p + 0x2f4) == 0x6500 &&
                                               ((!p[0x2f6] && (s->substate67_stage != VOICE || response)) ||
                                                (p[0x2f6] == 1 && response)));
  if (!resumed && ((!registered_partner && !r100_at2_formation(work, p) && !opening_partner) || p[0x2f7]))
    return stop(s, 0x2311a8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage)
    s->substate67_stage = p[0x2f6] == 0 ? BIND : p[0x2f6] == 1 ? STEP : 5;
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    const gh_object_view *resource = &enemy->entry.resource;
    if (!call->active) {
      if (!resource->bytes || !resource->file_extent_known || resource->file_extent < row + 8 ||
          resource->file_extent > resource->size || motion->b.resource != resource->bytes)
        return stop(s, 0x231268, GH_ACTOR_MOTION_BOUNDS);
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, motion, &motion->b, word(resource->bytes + row), word(resource->bytes + row + 4), 0, 10,
          p[0x17c3] ? 2 : 0, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    s->substate67_stage = VOICE;
  }
  if (s->substate67_stage == VOICE) {
    if (!motion->b.sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_motion_sound_request cue = {
        .model = motion->b.model, .actor = actor, .bank = 1, .program = (int16_t)half(p + 0x424)};
    uint32_t handle;
    gh_actor_motion_status status = motion->b.sound(motion->b.sound_context, &cue, &handle, &pc);
    if (status)
      return stop(s, pc ? pc : 0x2cba48, status);
    put(p + 0x54c, 0x40000000u);
    ++p[0x2f6];
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    if (!enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(
        motion, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status status = choose_after_substate_002705d8(s, p);
    if (status)
      return status;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
