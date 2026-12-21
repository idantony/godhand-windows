/* Reuse the actual five R206 EMS actors after the existing6B regression.
 * This is a local Move-state fixture; no new constructor or fake registry. */
static void verify_r206_creep(gh_enemy_ems_live *live, const gh_enemy_actor_bindings *b,
                              const gh_bundle *room, const void *elf, size_t elf_size,
                              gh_title_player_view *player, gh_scene_nearcheck *nav,
                              gh_scene_at_manager *areas, const gh_object_opacity_environment *opacity)
{
  gh_game_init_state *init = b->entry.init;
  gh_boot_work *work = b->entry.work;
  const gh_effect_release_bindings storage = {b->entry.effects,
                                              b->entry.effects->esp_storage,
                                              b->entry.effects->emitter_storage,
                                              b->entry.effects->esp_storage_bytes,
                                              b->entry.effects->emitter_storage_bytes,
                                              gh_effect_create_actor_match,
                                              b->entry.effects};
  const uint16_t heat = (uint16_t)word(b->entry.save.bytes + 0x1c);
  b->entry.save.bytes[0x1c] = b->entry.save.bytes[0x1d] = 0;
  const uint32_t clock = word((uint8_t *)work + 0x210);
  float player_f0[4];
  uint8_t player_target[12];
  memcpy(player_f0, player->alias_f0, 16);
  memcpy(player_target, player->bytes + 0x630, 12);
  for (unsigned index = 0; index < 5; index++) {
    gh_enemy_actor *a = live[index].enemy202;
    gh_actor_motion *m = &a->motion.motion;
    uint8_t *p = a->entry.object.view.bytes;
    const size_t bytes = a->entry.object.view.size;
    uint8_t *raw = malloc(bytes);
    C(raw);
    memcpy(raw, p, bytes);
    const gh_actor_motion original = *m;
    const gh_game_mt random = init->random;
    unsigned sounds = 0;
    m->b.effect = r206_evade_effect;
    m->b.context = (void *)&storage;
    m->b.sound = r206_evade_sound;
    m->b.sound_context = &sounds;
    const unsigned row = word(p + 0x564) == 0x201 ? 0xb0 : 0x1eb4;
    float close[4];
    memcpy(close, a->entry.object.view.alias_f0, 16);
    close[2] += 1;
    memcpy(player->alias_f0, close, 16);
    memcpy(player->bytes + 0x630, close, 12);
    /* stage10 is the existing post-PREDICT_TARGET seam. Supply its exact
   * static-target prediction from the real one-unit separation above. */
    memcpy(p + 0x16a0, close, 12);
    put(p + 0x618, 0x3f800000u);
    put(p + 0x2f4, 0x500);
    p[0x17c3] = p[0x1864] = 0;
    put(p + 0x16c0, 0);
    put(p + 0x1734, 0);
    put(p + 0x16ec, 0);
    put(p + 0x16d8, 2);
    put(p + 0x16d0, 0x04000000);
    put(p + 0x16d4, 0x08000000);
    gh_game_mt_seed_0030f2b0(&init->random, 31);
    gh_game_mt expected = init->random;
    uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
    gh_enemy202_move move = {.stage = 10, .pending_ai_pc = 0x2130c8};
    C(!gh_enemy202_move_bind_navigation(&move, nav) &&
      !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
      !gh_enemy202_move_bind_opacity(&move, opacity));
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, player, elf, elf_size);
    if (status)
      fprintf(stderr, "R20605 stamp%u pc%X stage%u row%X state%X\n", a->entry.request.entry_number,
              move.frontier, move.substate67_stage, move.reaction_resource_offset, word(p + 0x2f4));
    C(!status && move.original_returned && (word(p + 0x2f4) == 0 || word(p + 0x2f4) == 0x800) &&
      m->motion.offset == word(m->b.resource + row) &&
      m->sequence_offset == word(m->b.resource + row + 4) && m->original_call.complete &&
      m->original_call.blend_frames == 10 && m->original_call.release_previous &&
      word(p + 0x5f4) == 120 + draw % 60u && !memcmp(&expected, &init->random, sizeof(expected)));
    /* Retain the genuine sampled05 C1. A bad caller or source cannot
   * resume the phase1 path or consume another timer/choice draw. */
    const gh_actor_motion bound = *m;
    uint8_t *bound_raw = malloc(bytes);
    C(bound_raw);
    memcpy(bound_raw, p, bytes);
    for (unsigned bad = 0; bad < 4; bad++) {
      put(p + 0x2f4, 0x10500);
      const uint64_t generation = a->entry.resource.source.generation;
      if (!bad)
        m->original_call.candidate_offset++;
      if (bad == 1)
        a->entry.resource.source.generation++;
      if (bad == 2)
        p[0x2f6] = 2;
      if (bad == 3)
        p[0x17c3] = 1;
      gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x2130c8};
      C(gh_enemy202_move_00208be0(&denied, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
        denied.frontier == 0x2130c8 && !denied.substate67_motion.active &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      a->entry.resource.source.generation = generation;
      *m = bound;
      memcpy(p, bound_raw, bytes);
    }
    /* The original positive16EC branch selects06 without another C1 or MT. */
    put(p + 0x2f4, 0x10500);
    put(p + 0x16ec, 1);
    gh_enemy202_move door = {.stage = 10, .pending_ai_pc = 0x2130c8, .substate67_stage = 189};
    C(!gh_enemy202_move_bind_navigation(&door, nav) &&
      !gh_enemy202_move_bind_scene_jump(&door, areas, room) &&
      !gh_enemy202_move_bind_opacity(&door, opacity));
    status = gh_enemy202_move_00208be0(&door, a, player, elf, elf_size);
    /* The timer requests 58:07 on its first positive frame. With no
     * effect provider, pause after selecting 06 and before consuming MT. */
    C(status == GH_ACTOR_MOTION_UNSUPPORTED && door.frontier == 0x306528 &&
      !door.original_returned && word(p + 0x2f4) == 0x600 && (word(p + 0x16d0) & 0x800u) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    /* Start a separate approach with the original untimed actor and clip. */
    *m = bound;
    memcpy(p, bound_raw, bytes);
    put(p + 0x2f4, 0x600);
    gh_enemy202_move approach = {0};
    C(!gh_enemy202_move_bind_player_aux_698(&approach, NULL));
    approach.stage = 10;
    approach.pending_ai_pc = 0x213710;
    C(!gh_enemy202_move_bind_navigation(&approach, nav) &&
      !gh_enemy202_move_bind_scene_jump(&approach, areas, room) &&
      !gh_enemy202_move_bind_opacity(&approach, opacity));
    gh_game_mt after = expected;
    uint32_t timer;
    C(!gh_game_mt_next_0030f348(&after, &timer));
    const size_t advancing = word(p + 0x564) == 0x201 ? 0xc0 : 0x1ec4;
    put(p + 0x16ec, 0);
    /* Exercise both 213C74 and 213E48 with attack selection inhibited.
     * The second call sees the state already chosen by the first. */
    const uint8_t previous_inhibit = init->enemies[0x5b5];
    init->enemies[0x5b5] = 1;
    status = gh_enemy202_move_00208be0(&approach, a, player, elf, elf_size);
    init->enemies[0x5b5] = previous_inhibit;
    if (status)
      fprintf(stderr, "R20606 stamp%u pc%X stage%u state%X\n", a->entry.request.entry_number,
              approach.frontier, approach.substate67_stage, word(p + 0x2f4));
    C(!status && approach.original_returned && m->motion.offset == word(m->b.resource + advancing) &&
      m->sequence_offset == word(m->b.resource + advancing + 4) && m->original_call.blend_frames == 10 &&
      m->original_call.release_previous && word(p + 0x5f4) == 120 + timer % 60u &&
      !memcmp(&after, &init->random, sizeof(after)));
    init->random = expected;
    /* Align the original stagger once and exercise the actual room ray
   * and jump-unit lookup with genuine geometry. Either authored jump
   * selection is valid; no future jump motion is claimed by this test. */
    *m = bound;
    memcpy(p, bound_raw, bytes);
    put(p + 0x2f4, 0x10500);
    put(p + 0x16ec, 0);
    put((uint8_t *)work + 0x210, word(p + 0x17d0));
    door = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x2130c8, .substate67_stage = 189};
    C(!gh_enemy202_move_bind_navigation(&door, nav) &&
      !gh_enemy202_move_bind_scene_jump(&door, areas, room) &&
      !gh_enemy202_move_bind_opacity(&door, opacity));
    status = gh_enemy202_move_00208be0(&door, a, player, elf, elf_size);
    if (status)
      fprintf(stderr, "R20605 realdoor stamp%u pc%X stage%u state%X\n", a->entry.request.entry_number,
              door.frontier, door.substate67_stage, word(p + 0x2f4));
    C(!status && door.original_returned &&
      (word(p + 0x2f4) == 0x10500 || word(p + 0x2f4) == 0x7500 || word(p + 0x2f4) == 0x7400) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    /* With no override, a real schedule-off ray visit still executes the
   * shared door+jump continuation and native frame tail without a redraw. */
    *m = bound;
    memcpy(p, bound_raw, bytes);
    put(p + 0x2f4, 0x10500);
    put(p + 0x16ec, 0);
    put((uint8_t *)work + 0x210, word(p + 0x17d0) ^ 1u);
    door = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x2130c8, .substate67_stage = 189};
    C(!gh_enemy202_move_bind_navigation(&door, nav) &&
      !gh_enemy202_move_bind_scene_jump(&door, areas, room) &&
      !gh_enemy202_move_bind_opacity(&door, opacity));
    C(!gh_enemy202_move_00208be0(&door, a, player, elf, elf_size) && door.original_returned &&
      word(p + 0x2f4) == 0x10500 && !memcmp(&expected, &init->random, sizeof(expected)));
    /* Run both 435D60 directions and the randomized branch against
     * each live unarmed EMS actor. A subsequent frame must keep its
     * original direction and must not advance the generator again. */
    const unsigned dep = word(p + 0x564);
    for (unsigned variant = 0; variant <= 2; ++variant) {
      *m = bound;
      memcpy(p, bound_raw, bytes);
      init->random = expected;
      gh_game_mt sidestep_random = expected;
      uint32_t direction = variant;
      if (variant == 2) {
        C(!gh_game_mt_next_0030f348(&sidestep_random, &direction));
        direction &= 1u;
      }
      const unsigned pair = (dep == 0x201 ? 0xcc : 0x1ed0) + 8 * direction;
      put(p + 0x2f4, 0x900 | (variant << 24));
      put(p + 0x16ec, 0);
      for (unsigned frame = 0; frame < 2; frame++) {
        gh_enemy202_move side = {.stage = 10, .pending_ai_pc = 0x2147d0};
        C(!gh_enemy202_move_bind_navigation(&side, nav) &&
          !gh_enemy202_move_bind_scene_jump(&side, areas, room) &&
          !gh_enemy202_move_bind_opacity(&side, opacity));
        status = gh_enemy202_move_00208be0(&side, a, player, elf, elf_size);
        if (status)
          fprintf(stderr, "R20609 stamp%u variant%u frame%u pc%X stage%u state%X\n",
                  a->entry.request.entry_number, variant, frame, side.frontier, side.substate67_stage,
                  word(p + 0x2f4));
        C(!status && side.original_returned && word(p + 0x2f4) == (0x10900 | (variant << 24)) &&
          m->motion.offset == word(m->b.resource + pair) &&
          m->sequence_offset == word(m->b.resource + pair + 4) &&
          m->original_call.complete && m->original_call.blend_frames == 10 &&
          !memcmp(&sidestep_random, &init->random, sizeof(sidestep_random)));
      }
      m->original_call.candidate_offset++;
      gh_enemy202_move stale = {.stage = 10, .pending_ai_pc = 0x2147d0};
      C(gh_enemy202_move_00208be0(&stale, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
        stale.frontier == 0x2147d0 && !memcmp(&sidestep_random, &init->random, sizeof(sidestep_random)));
    }
    *m = bound;
    memcpy(p, bound_raw, bytes);
    init->random = expected;
    put(p + 0x2f4, 0);
    put(p + 0x16ec, 0);
    gh_enemy202_move idle = {0};
    C(!gh_enemy202_move_bind_player_aux_698(&idle, NULL));
    idle.stage = 10;
    idle.pending_ai_pc = 0x211c08;
    C(!gh_enemy202_move_bind_navigation(&idle, nav) &&
      !gh_enemy202_move_bind_scene_jump(&idle, areas, room) &&
      !gh_enemy202_move_bind_opacity(&idle, opacity));
    status = gh_enemy202_move_00208be0(&idle, a, player, elf, elf_size);
    if (status)
      fprintf(stderr, "R20600 stamp%u pc%X stage%u state%X\n", a->entry.request.entry_number,
              idle.frontier, idle.substate67_stage, word(p + 0x2f4));
    const unsigned resting = dep == 0x201 ? 0x98 : 0x1eac;
    C(!status && idle.original_returned && m->motion.offset == word(m->b.resource + resting) &&
      m->sequence_offset == word(m->b.resource + resting + 4) && m->original_call.complete &&
      m->original_call.blend_frames == 10);
    puts("PASS R206 original idle and both sidesteps, one random direction draw, stale resumption rejected");
    /* Original 23FA88 variant 0. Use the actual five registered actors
     * and explicitly select each of the three motion/sequence pairs. */
    for (unsigned phase = 0; phase <= 4; phase += 2) {
      *m = bound;
      memcpy(p, bound_raw, bytes);
      init->random = expected;
      const unsigned offset = (dep == 0x201 ? 0xf4u : 0x874u) + (phase == 2 ? 8u : phase == 4 ? 24u : 0);
      put(p + 0x2f4, 0x7400u | (phase << 16));
      put(p + 0x16ec, 0);
      memcpy(p + 0x6d0, close, 12);
      put(p + 0x6e0, word(p + 0x104));
      for (unsigned frame = 0; frame < 2; frame++) {
        gh_game_mt effect_rng = expected;
        const gh_effect_create_bindings fx = {.storage = storage,
                                              .work = work,
                                              .random = &effect_rng,
                                              .model = &a->entry.initialize.model.model,
                                              .atan_coeff = b->atan_coeff};
        gh_enemy202_move jump = {.stage = 10, .pending_ai_pc = 0x23fa88, .impact_bindings = fx};
        C(!gh_enemy202_move_bind_navigation(&jump, nav) &&
          !gh_enemy202_move_bind_scene_jump(&jump, areas, room) &&
          !gh_enemy202_move_bind_opacity(&jump, opacity));
        status = gh_enemy202_move_00208be0(&jump, a, player, elf, elf_size);
        if (status)
          fprintf(stderr, "R20674 stamp%u phase%u frame%u pc%X stage%u state%X\n",
                  a->entry.request.entry_number, phase, frame, jump.frontier, jump.substate67_stage,
                  word(p + 0x2f4));
        C(!status && jump.original_returned && word(p + 0x2f4) == (0x17400u + (phase << 16)) &&
          m->original_call.complete && m->original_call.release_previous &&
          m->original_call.blend_frames == 3 && m->motion.offset == word(m->b.resource + offset) &&
          m->sequence_offset == word(m->b.resource + offset + 4) &&
          !memcmp(&expected, &init->random, sizeof(expected)));
      }
      m->original_call.candidate_offset++;
      gh_enemy202_move wrong = {.stage = 10, .pending_ai_pc = 0x23fa88};
      C(gh_enemy202_move_00208be0(&wrong, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
        wrong.frontier == 0x23fa88 && !memcmp(&expected, &init->random, sizeof(expected)));
    }
    puts("PASS R206 jump 74 takeoff, flight and landing pairs, stale sequences rejected");
    /* A jump queues real dust. Advance the room's emitter and particle
     * lifetimes before returning its actors to the retirement fixture. */
    if (dep == 0x201) {
      gh_effects_frame_globals globals = {0};
      gh_game_scene_aux profile = {0};
      uint32_t timer = 0;
      C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_size));
      const gh_effects_frame_bindings frames = {.storage = storage,
                                                .work = work,
                                                .init = init,
                                                .globals = &globals,
                                                .profile = &profile,
                                                .clock = r206_landing_test_clock,
                                                .clock_context = &timer,
                                                .atan_coeff = b->atan_coeff,
                                                .actors = b->actors,
                                                .policy = GH_STATIC_BINARY32_REFERENCE};
      int live_fx = 0;
      C(!gh_effect_create_actor_has_live_refs(storage.effects, &a->entry.object.view, &live_fx) && live_fx);
      for (unsigned tick = 0; tick < 80 && live_fx; tick++) {
        gh_game_effects_frame frame = {0};
        gh_effect_status result = gh_game_effects_frame_update_0030f228(&frame, &frames);
        if (result)
          fprintf(stderr, "R20674 dust tick%u status%d pc%X\n", tick, result, frame.frontier);
        C(!result &&
          !gh_effect_create_actor_has_live_refs(storage.effects, &a->entry.object.view, &live_fx));
      }
      C(!live_fx);
    }
    free(bound_raw);
    memcpy(p, raw, bytes);
    *m = original;
    init->random = random;
    free(raw);
  }
  memcpy(player->alias_f0, player_f0, 16);
  memcpy(player->bytes + 0x630, player_target, 12);
  put((uint8_t *)work + 0x210, clock);
  b->entry.save.bytes[0x1c] = (uint8_t)heat;
  b->entry.save.bytes[0x1d] = (uint8_t)(heat >> 8);
  puts(
      "PASS R206 five actualEMS original2130C8 rows/one timerMT/near2705D8 return/16EC06/door+jump schedule/20 strict resume refusals");
}
