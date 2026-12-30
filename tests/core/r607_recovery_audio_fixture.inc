/* The existing stage6 rig supplies original R607 EMS actors and all
 * registered MD0/MD1/MD2 data. Only the tested audio output is muted. */
static gh_voice_status r607_test_request(r400_wake_rig *r, const gh_motion_sound_request *q,
                                         uint32_t *handle)
{
  return q->sequence_owner
             ? gh_se_voice_request_attached_sequence_resolved(
                   r->voices, r, q, q->model, -1, (int16_t)r->bank, q->program, q->argument7,
                   (int32_t)q->argument8, r400_wake_env, r, r400_wake_draw, r, handle, q, r->banks)
             : gh_se_voice_request_attached(r->voices, r, q, q->model, -1, (int16_t)r->bank, q->program,
                                            q->argument7, (int32_t)q->argument8, r400_wake_env, r,
                                            r400_wake_draw, r, handle);
}
static gh_actor_motion_status r607_test_voice(void *opaque, const gh_motion_sound_request *q,
                                              uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  if (q->bank != 1)
    return GH_ACTOR_MOTION_OK;
  if (q->program == 17) {
    C(q->sequence_owner && !r607_test_request(r, q, handle) && !*handle);
    return GH_ACTOR_MOTION_OK;
  }
  C(q->program == 4 || q->program == 6 || q->program == 10 || q->program == 11 || q->program == 16);
  gh_actor_motion *m = &r->actor->motion.motion;
  uint8_t *p = r->actor->entry.object.view.bytes;
  const gh_game_mt mt = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  const uint8_t stamp = p[0x1651];
  for (unsigned bad = 0; bad < 2; bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    else
      p[0x1651] ^= 1;
    uint32_t denied = 0;
    C(r607_test_request(r, q, &denied) != GH_VOICE_OK && !denied);
    C(!gh_se_voice_abort_attached_owner(r->voices, r));
    m->original_call.candidate_offset = candidate;
    p[0x1651] = stamp;
    r->actor->entry.b.init->random = mt;
    r->draws = draws;
  }
  const gh_voice_status status = r607_test_request(r, q, handle);
  if (status)
    fprintf(stderr, "R607 voice stamp%u dep%X program%d direct%d pc%X status%d\n", stamp, word(p + 0x564),
            q->program, !q->sequence_owner, gh_se_voice_frontier(r->voices), status);
  C(!status && *handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(r->voices, *handle, &info) && info.pending && info.rate == 11025 && info.frames);
  r->attacks |= 1u << (unsigned)info.program;
  r->actor->entry.resource.source.generation++;
  C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
  r->actor->entry.resource.source.generation--;
  const uint32_t state = word(p + 0x2f4);
  put(p + 0x2f4, 0);
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, *handle, &info) && !info.pending &&
    info.native_voice && info.rate == 11025);
  put(p + 0x2f4, state);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->pcm++;
  /* Pause at the actual direct callee return. No fabricated completed Move. */
  return q->sequence_owner ? GH_ACTOR_MOTION_OK : GH_ACTOR_MOTION_BUSY;
}
static void verify_r607_recovery_audio(gh_disc *disc, gh_enemy_actor *a, const uint8_t *elf,
                                       size_t elf_bytes)
{
  const unsigned dep = word(a->entry.object.view.bytes + 0x564);
  if (dep != 0x201 && dep != 0x228 && dep != 0x21a && dep != 0x22c && dep != 0x24d && dep != 0x242 &&
      dep != 0x243)
    return;
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *p = a->entry.object.view.bytes, *raw = malloc(a->entry.object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, a->entry.object.view.size);
  gh_game_init_state *init = a->entry.b.init;
  const gh_game_mt mt = init->random;
  r400_wake_rig rig = {.actor = a};
  gh_dvd_jobs_init(&rig.dvd, disc);
  C(!gh_audio_registry_create(&rig.audio) && !gh_audio_startup_load(rig.audio, disc) &&
    !gh_sound_control_from_startup(&rig.control, disc, rig.audio));
  int32_t native;
  gh_se_mix mix;
  C(!gh_audio_output_create(&rig.output, &native) && !gh_audio_output_set_gain(rig.output, 0) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(rig.audio, rig.output, &mix, &rig.voices) &&
    !gh_se_voice_bind_pitch_reference(rig.voices, disc));
  gh_enemy_se_bindings sb = {.control = &rig.control,
                             .registry = rig.audio,
                             .disc = disc,
                             .dvd = &rig.dvd,
                             .default_heap = a->entry.b.room_heap,
                             .room_heap = a->entry.b.room_heap,
                             .voices = rig.voices};
  C(!gh_enemy_se_banks_from_startup(&sb, &rig.banks));
  gh_boot_work loading = *a->entry.b.work;
  put((uint8_t *)&loading + 0x5e4, word((uint8_t *)&loading + 0x5e4) & ~0x20000000u);
  int ready = 0;
  C(!gh_enemy_se_request_002cb278(rig.banks, &loading, (int32_t)dep, &rig.bank) && rig.bank > 0);
  for (unsigned poll = 0; poll < 32 && !ready; poll++)
    C(!gh_dvd_pump(&rig.dvd) && !gh_enemy_se_banks_update_002cf440(rig.banks) &&
      !gh_enemy_se_ready_002cb778(rig.banks, rig.bank, &ready));
  C(ready);
  gh_actor_motion *m = &a->motion.motion;
  gh_actor_motion_bindings b = m->b;
  b.sound = r607_test_voice;
  b.sound_context = &rig;
  const int md0 = dep == 0x201 || dep == 0x228, md2 = dep == 0x242 || dep == 0x243;
  unsigned cases = 0;
  static const unsigned default_rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  for (unsigned six_c = 0; six_c < 2; six_c++)
    for (unsigned item = 0; item < (md0 ? 6u : md2 ? 1u : 2u); item++) {
      if (md0 && !six_c && item == 4)
        continue;
      const unsigned row = md0 ? default_rows[item] : md2 ? 0x36b8 : item ? 0x13f0 : 0x13e8;
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      put(p + 0x2f4, six_c ? 0x6c00 : 0x6b00);
      p[0x17c3] = 0;
      gh_actor_motion_call call = {0};
      const size_t motion = word(b.resource + row), seq = word(b.resource + row + 4);
      if (!md0 && !a->timers.held && !a->timers.room_weapon_handle) {
        const int16_t room = a->entry.b.work->room;
        const uint16_t origin = a->entry.entry_room;
        a->entry.b.work->room = 0x5fa;
        a->entry.entry_room = (uint16_t)a->entry.b.work->room;
        C(gh_actor_motion_parameters_supported(&b, motion, seq, 0, 10, 0));
        C(!gh_actor_motion_parameters_supported(&b, motion, seq, 0, 10, 2));
        C(!gh_actor_motion_parameters_supported(&b, motion, seq + 4, 0, 10, 0));
        a->entry.b.work->room = room;
        a->entry.entry_room = origin;
      }
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &b, motion, seq, 0, 10, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&call) && call.complete);
      p[0x2f6] = 1;
      const unsigned before = rig.pcm;
      unsigned frame = 0;
      for (; frame < 100; frame++) {
        int ended = 0;
        uint32_t pc = 0;
        C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
        if ((md0 || row == 0x13f0) && rig.pcm > before)
          break;
        if ((md2 || row == 0x13e8) && (word(p + 0x3ac) & 3u))
          break;
      }
      C(frame < 100);
      if (md2 || row == 0x13e8) {
        put(p + 0x5f0, 1);
        gh_enemy202_move move = {.stage = 10,
                                 .pending_ai_pc = six_c ? 0x23c620 : 0x23b968,
                                 .substate67_stage = 108,
                                 .substate67_phase = six_c ? 0x6c : 0x6b};
        gh_game_title_player player = {0};
        int present = 0;
        C(!gh_game_player_construct_00312f00(&player, a->entry.b.pools, a->entry.b.work, &present) &&
          present);
        const gh_actor_motion_status status =
            gh_enemy202_move_00208be0(&move, a, &player.view, elf, elf_bytes);
        if (status != GH_ACTOR_MOTION_BUSY)
          fprintf(stderr, "R607 direct stamp%u dep%X row%X pc%X stage%u status%d\n",
                  a->entry.request.entry_number, dep, row, move.frontier, move.substate67_stage, status);
        C(status == GH_ACTOR_MOTION_BUSY && move.substate67_stage == 109 && !move.original_returned &&
          !a->entry.reaction_move);
        C(!gh_game_title_player_release(&player));
      }
      C(rig.pcm == before + 1);
      cases++;
    }
  C(cases == (md0 ? 11u : md2 ? 2u : 4u));
  const unsigned jump_row = (md0 || md2) ? 0x104 : 0x110c, base = (md0 || md2) ? 6u : 4u;
  const unsigned expected_mask = (1u << base) | (md2 ? 0u : (1u << (base + 1u)));
  unsigned trials = 0;
  for (; trials < 32 && (rig.attacks & expected_mask) != expected_mask; trials++) {
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    gh_game_mt_seed_0030f2b0(&init->random, trials);
    put(p + 0x2f4, 0x7500);
    p[0x17c3] = 0;
    gh_actor_motion_call jump = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&jump, m, &b, word(b.resource + jump_row),
                                                     word(b.resource + jump_row + 4), 0, 3, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&jump) && jump.complete);
    p[0x2f6] = 1;
    const unsigned before = rig.pcm;
    for (unsigned frame = 0; frame < 23 && rig.pcm == before; frame++) {
      int ended = 0;
      uint32_t pc = 0;
      C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
    }
    C(rig.pcm == before + 1);
  }
  C(trials && trials < 32 && (rig.attacks & expected_mask) == expected_mask);
  if (md2) {
    static const struct {
      unsigned row, state, blend, release, voices;
    } clips[] = {{0x36c4, 0x14b00, 10, 1, 2},
                 {0x3604, 0x11500, 10, 1, 4},
                 {0x365c, 0x11500, 10, 1, 5},
                 {0x3678, 0x11500, 10, 1, 1},
                 {0x36d0, 0x15b00, 0, 0, 2}};
    unsigned combat_cases = 0;
    for (unsigned clip = 0; clip < 5; clip++)
      for (unsigned hot = 0; hot < (clip == 1 || clip == 2 || clip == 3 ? 2u : 1u); hot++) {
        if (clip == 3 && dep != 0x243)
          continue;
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        put(p + 0x2f4, clips[clip].state & 0xffffu);
        p[0x17c3] = 0;
        gh_actor_motion_call call = {0};
        const unsigned row = clips[clip].row;
        C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &b, word(b.resource + row),
                                                         word(b.resource + row + 4 + 4 * hot), 0,
                                                         clips[clip].blend, 0, clips[clip].release) &&
          !gh_actor_motion_call_step_002a8578(&call) && call.complete);
        p[0x2f6] = 1;
        const unsigned before = rig.pcm;
        for (unsigned frame = 0; frame < 160 && rig.pcm - before < clips[clip].voices; frame++) {
          int ended = 0;
          uint32_t pc = 0;
          const gh_actor_motion_status status =
              gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
          if (status)
            fprintf(stderr, "R607 combat dep%X row%X hot%u frame%u pcm%u status%d pc%X\n", dep, row, hot,
                    frame, rig.pcm - before, status, pc);
          C(!status);
        }
        C(rig.pcm - before == clips[clip].voices);
        combat_cases++;
      }
    C(combat_cases == (dep == 0x243 ? 8u : 6u));
    printf("PASS R607 EM42/43 grab4B/5B and normal/Heat 15 real C1/SEQ local voices (%u cases)\n",
           combat_cases);
  }
  C(!gh_enemy_se_banks_destroy(rig.banks));
  gh_se_voice_destroy(rig.voices);
  gh_audio_output_destroy(rig.output);
  gh_audio_registry_destroy(rig.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  init->random = mt;
  free(raw);
  free(old);
  printf(
      "PASS R607 actual EMS%u dep%X %u recovery SEQ/direct native PCM cases, C1/stamp/generation rejection\n",
      a->entry.request.entry_number, dep, cases);
}
