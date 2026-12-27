/* Reuse the actual R602 native fixture after its dust has drained.  The
 * old3274 loop must survive a paused original SEQ release; selection must
 * not be repeated while the replacement call is pending. */
if (room_id == 0x602) {
  gh_actor_motion *m = &native_enemy.motion.motion;
  C(late_word(p + 0x2f4) == 0x1500 && !p[0x2f6] && !p[0x2f7]);
  gh_actor_motion_call idle = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle, m, &m->b, late_word(m->b.resource + 0x3274),
                                                   late_word(m->b.resource + 0x3278), 0, 10, 0, 1));
  C(!gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
  C(m->motion.frames == 56 && (m->motion.flags & 1) &&
    m->motion.offset == late_word(m->b.resource + 0x3274) &&
    m->sequence_offset == late_word(m->b.resource + 0x3278));
  gh_enemy202_move base = {0};
  C(!gh_enemy202_move_bind_targets(&base, &target_bind) && !gh_enemy202_move_bind_impact(&base, &fx) &&
    !gh_enemy202_move_bind_navigation(&base, &nav) &&
    !gh_enemy202_move_bind_scene_jump(&base, &at, &bundle) &&
    !gh_enemy202_move_bind_opacity(&base, &opacity) && !gh_enemy202_move_bind_room_state(&base, &room) &&
    !gh_enemy204_move_bind_springs(&base, &cloth, &pivot) &&
    !gh_enemy202_move_bind_player_aux_698(&base, NULL));
  const gh_actor_motion held = *m;
  const gh_game_mt before = init->random;
  const size_t used = gh_heap_used(heap);
  uint8_t *raw = malloc(native_enemy.entry.object.view.size);
  C(raw);
  memcpy(raw, p, native_enemy.entry.object.view.size);
  for (unsigned bad = 0; bad < 4; ++bad) {
    if (bad == 0)
      m->original_call.release_previous = 0;
    if (bad == 1)
      m->original_call.candidate_offset++;
    if (bad == 2)
      m->original_call.blend_frames = 3;
    if (bad == 3)
      m->original_call.start_frame_bits = 0x3f800000u;
    gh_enemy202_move denied = base;
    C(gh_enemy202_move_00208be0(&denied, &native_enemy, &player.view, elf, elf_bytes));
    C(!denied.original_returned && denied.frontier == 0x21a538 &&
      !memcmp(&before, &init->random, sizeof(before)) && gh_heap_used(heap) == used);
    memcpy(p, raw, native_enemy.entry.object.view.size);
    *m = held;
  }
  free(raw);
  gh_game_mt expected = before;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected, &draw));
  const unsigned row = (draw & 1u) ? 0x328c : 0x32b8;
  const gh_actor_motion_bindings original = m->b;
  p[0x570] = 1;
  p[0x571] = 0;
  late_put(p + 0x574, 2);
  em56_death_release_probe probe = {(gh_effect_release_bindings *)&fx.storage, 1, 0};
  m->b.effect = em56_death_release_retry;
  m->b.context = &probe;
  gh_enemy202_move move = base;
  for (unsigned retry = 0; retry < 2; ++retry) {
    C(gh_enemy202_move_00208be0(&move, &native_enemy, &player.view, elf, elf_bytes) ==
      GH_ACTOR_MOTION_UNSUPPORTED);
    C(move.frontier == 0x306200 && move.substate67_stage == 161 && move.reaction_resource_offset == row &&
      move.substate67_motion.active && !move.substate67_motion.complete && !p[0x2f6]);
    C(m->motion.offset == late_word(m->b.resource + 0x3274) && m->motion.frames == 56 &&
      m->sequence_offset == late_word(m->b.resource + 0x3278));
    C(!memcmp(&expected, &init->random, sizeof(expected)));
    C(gh_actor_motion_matches_pending_enemy_call(&native_enemy.entry, &move.substate67_motion, m, row,
                                                 row + move.substate67_phase, 0, 10, 0, 1));
    const int release = move.substate67_motion.release_previous;
    move.substate67_motion.release_previous = 0;
    C(!gh_actor_motion_matches_pending_enemy_call(&native_enemy.entry, &move.substate67_motion, m, row,
                                                  row + move.substate67_phase, 0, 10, 0, 1));
    move.substate67_motion.release_previous = release;
  }
  /* Finish only the genuine pending C1 call: no extra gameplay/FX frame. */
  probe.blocked = 0;
  C(!gh_actor_motion_call_step_002a8578(&move.substate67_motion) && move.substate67_motion.complete &&
    probe.calls >= 3);
  C(m->motion.offset == late_word(m->b.resource + row) &&
    m->sequence_offset == late_word(m->b.resource + row + move.substate67_phase) &&
    m->original_call.complete && m->original_call.release_previous && m->original_call.blend_frames == 10 &&
    !m->original_call.start_frame_bits && !m->original_call.flags &&
    !memcmp(&expected, &init->random, sizeof(expected)));
  m->b.effect = original.effect;
  m->b.context = original.context;
}
