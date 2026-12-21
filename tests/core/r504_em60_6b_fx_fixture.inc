/* Isolated original23BFB0/23CE38 selected31DC caller. The actor and
 * bank are the real registered R504 EM60 from this fixture; native C1
 * and sampling publish the queue. No synthetic SEQ/EST/actor factory. */
if (room_id == 0x504) {
  gh_enemy_actor *a = &native_enemy;
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *wait_saved = malloc(actor->view.size);
  C(wait_saved);
  memcpy(wait_saved, p, actor->view.size);
  const gh_actor_motion old_motion = *m;
  const gh_game_mt old_mt = init->random;
  const gh_enemy202_move *old_reaction = a->entry.reaction_move;
  for (unsigned six_c = 0; six_c < 2; six_c++) {
    late_put(p + 0x2f4, six_c ? 0x16c00 : 0x16b00);
    p[0x17c3] = 0;
    const unsigned rows[] = {0x31c4, 0x31cc, 0x31d4, 0x31dc};
    for (unsigned i = 0; i < 4; i++) {
      const size_t seq = late_word(m->b.resource + rows[i] + 4);
      C(seq + 32 < m->b.resource_bytes && m->b.resource[seq + 0x16] == (i == 3) &&
        !m->b.resource[seq + 0x17]);
    }
    C(late_word(m->b.resource + 0x31dc) == 0x30b540 && late_word(m->b.resource + 0x31e0) == 0x30e380);
    gh_actor_motion_call open = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&open, m, &m->b, late_word(m->b.resource + 0x31dc),
                                                     late_word(m->b.resource + 0x31e0), 0, 10, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&open));
    uint32_t wait_pc = 0;
    int ended = 0;
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &wait_pc));
    C(!ended && gh_late_boss_part_motion(m->b.model) == 5 && gh_late_part_half(p + 0x3ae) == 1);
    const uint8_t *literal = gh_late_boss_part_record(m->b.model);
    C(literal && !memcmp(literal, (const uint8_t[]){0, 0, 0, 0, 0, 0, 0, 0xb8, 0x14, 0xff, 7, 0}, 12));
    const gh_game_mt sampled = init->random;
    a->entry.resource.source.generation++;
    C(!gh_late_boss_part_record(m->b.model));
    a->entry.resource.source.generation--;
    m->original_call.release_previous = 0;
    C(!gh_late_boss_part_record(m->b.model));
    m->original_call.release_previous = 1;
    p[0x3b9] ^= 2;
    C(!gh_late_boss_part_record(m->b.model));
    p[0x3b9] ^= 2;
    uint8_t *raw_literal = (uint8_t *)literal;
    raw_literal[8] ^= 1;
    C(!gh_late_boss_part_record(m->b.model));
    raw_literal[8] ^= 1;
    C(!memcmp(&sampled, &init->random, sizeof(sampled)) && gh_late_boss_part_record(m->b.model) == literal);
    gh_enemy202_move consume = {
        .enemy = a,
        .pending_ai_pc = six_c ? 0x23c620 : 0x23b968,
        .runtime = {.entry = &a->entry, .bindings = &a->b, .motion = m, .timers = &a->timers}};
    C(!gh_enemy202_move_bind_impact(&consume, &fx));
    C(!gh_enemy_sequence_effects_0014fb48(&consume) && consume.death_effect_cursor == 1 &&
      consume.death_effect_create.complete);
    const gh_game_mt emitted = init->random;
    const unsigned slot = consume.death_effect_create.slot;
    gh_effect_emitter_view emitter = {0};
    C(!gh_effect_create_emitter_at(effects, slot, &emitter) &&
      late_word(emitter.payload + 0x18c) == 0x001400b8 && emitter.record.bytes[0x133] == 7 &&
      gh_effect_registered_object_emitter_is_bound(effects, &emitter));
    C(!gh_enemy_sequence_effects_0014fb48(&consume) && !memcmp(&emitted, &init->random, sizeof(emitted)));
    /* The captured resource/part owns this finite cue after a later AI or HP
   * change. An old generation remains refused independently of that change. */
    late_put(p + 0x2f4, 0);
    memset(p + 0x54a, 0, 2);
    C(gh_effect_registered_object_emitter_is_bound(effects, &emitter));
    a->entry.resource.source.generation++;
    C(!gh_effect_registered_object_emitter_is_bound(effects, &emitter));
    a->entry.resource.source.generation--;
    unsigned saw_esp = 0, age = 0;
    int refs = 1;
    gh_game_effects_frame wait_frame = {0};
    for (; age < 180 && refs; age++) {
      const gh_effect_status status = gh_game_effects_frame_update_0030f228(&wait_frame, &frame_bind);
      if (status)
        fprintf(stderr, "EM60 6B FX age%u status%d pc%X\n", age, status, wait_frame.frontier);
      C(!status);
      for (unsigned i = 0; i < 1024; i++) {
        gh_effect_esp_view v = {0};
        if (!gh_effect_create_esp_at(effects, i, &v) && late_word(v.payload + 0x23a) == 0x001400b8) {
          C(v.initialized && v.type == 7 && gh_effect_registered_object_esp_is_bound(effects, &v));
          saw_esp = 1;
        }
      }
      C(!gh_effect_create_actor_has_live_refs(effects, &a->entry.object.view, &refs));
    }
    C(saw_esp && !refs);
    fprintf(stderr, "PASS R504 EM60 %s actual31DC/B8:14/ESP07 natural drain%u; source+cue negatives\n",
            six_c ? "6C" : "6B", age);
    memcpy(p, wait_saved, actor->view.size);
    *m = old_motion;
    init->random = old_mt;
  }
  a->entry.reaction_move = (gh_enemy202_move *)old_reaction;
  free(wait_saved);
}
