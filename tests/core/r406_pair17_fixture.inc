/* Native EM56 selected by this fixture's real R406 EMS constructor.
 * Only rank/MT/mirror/offSunglass inputs are controlled; no copied actor. */
C(room_id == 0x406 && kind == 0x256);
static const unsigned members[] = {2, 4, 5, 9, 10, 15}, counts[] = {18, 17, 13, 10, 21, 21};
for (unsigned k = 0; k < 6; k++) {
  gh_effect_view est;
  C(!gh_effect_est_at_00306030(effects, 0xae, members[k], &est) && est.bytes && est.size >= 16);
  C(late_word(est.bytes + 4) == counts[k] && gh_r406_attack_est_count(members[k]) == counts[k]);
  C(gh_r406_attack_est_extent(members[k], late_word(est.bytes + 4), est.size));
  C(!gh_r406_attack_est_extent(members[k], 21 + (counts[k] == 21), est.size));
  C(!gh_r406_attack_est_extent(members[k], counts[k], 16 + counts[k] * 0x2f0u - 1));
  /* This is the exact shared production batch/row gate, against a real EST. */
  uint8_t *header = (uint8_t *)est.bytes;
  late_put(header + 4, 21 + (counts[k] == 21));
  C(!gh_r406_attack_est_extent(members[k], late_word(est.bytes + 4), est.size));
  late_put(header + 4, counts[k]);
}
C(!gh_r406_attack_est_count(3) && !gh_r406_attack_est_count(8) && !gh_r406_attack_est_count(16));
unsigned mutations = 0, selections = 0, groups = 0;
const unsigned mirror = (r406_pair17_case - 1) >> 1, alt = (r406_pair17_case - 1) & 1;
for (unsigned choice = 0; choice < 3; choice++) {
  unsigned seed = 0;
  gh_game_mt expected;
  for (;; seed++) {
    gh_game_mt_seed_0030f2b0(&expected, seed);
    uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
    if (draw % 3u == choice)
      break;
    C(seed < 1000);
  }
  gh_game_mt_seed_0030f2b0(&init->random, seed);
  late_put(p + 0x2f4, 0x1700);
  p[0x17c3] = (uint8_t)mirror;
  late_put(p + 0x16d4, (late_word(p + 0x16d4) & ~0x04000000u) | (alt ? 0x04000000u : 0));
  gh_enemy202_move a = {0};
  C(!gh_enemy202_move_bind_navigation(&a, &nav) && !gh_enemy202_move_bind_scene_jump(&a, &at, &bundle) &&
    !gh_enemy202_move_bind_opacity(&a, &opacity) && !gh_enemy202_move_bind_room_state(&a, &room) &&
    !gh_enemy204_move_bind_springs(&a, &cloth, &pivot) && !gh_enemy202_move_bind_player_aux_698(&a, NULL));
  a.pending_ai_pc = 0x22fae0;
  late_put((uint8_t *)&work + 0x210, 3000 + selections);
  gh_actor_motion_status result =
      gh_enemy202_move_00208be0(&a, &native_enemy, &player.view, elf, elf_bytes);
  static const size_t rows[] = {0x2a3c, 0x2a30, 0x2670};
  const size_t row = rows[choice];
  const unsigned delta = choice == 2 ? 4 : alt ? 8 : 4;
  gh_actor_motion *m = &native_enemy.motion.motion;
  C(m->bound && m->complete && m->sequence_valid && m->original_call.complete &&
    m->original_call.release_previous && m->original_call.blend_frames == 3 &&
    !m->original_call.start_frame_bits && m->original_call.flags == 2u * mirror &&
    m->motion.offset == late_word(native_enemy.entry.resource.bytes + row) &&
    m->sequence_offset == late_word(native_enemy.entry.resource.bytes + row + delta));
  C(a.reaction_resource_offset == row && p[0x2f6] == 1 &&
    late_word(p + 0x1874) == (choice == 0   ? 40u
                              : choice == 1 ? 30u
                                            : 60u) &&
    late_word(p + 0x1870) == (choice == 2 ? 10u : 0u) && late_word(p + 0x1878) == 0x3e &&
    late_word(p + 0x187c) == UINT32_MAX);
  if (choice == 2) {
    C(result && a.frontier == 0x306528 && !memcmp(&expected, &init->random, sizeof(expected)));
    C(!gh_enemy202_move_bind_impact(&a, &fx));
    gh_effect_view est;
    C(!gh_effect_est_at_00306030(effects, 0xae, 2, &est) && late_word(est.bytes + 4) == 18);
    if (!groups) {
      const gh_game_mt held = init->random;
      const uint32_t sample = late_word(p + 0x430);
      uint8_t queue[12];
      memcpy(queue, p + 0x3b0, 12);
      late_put((uint8_t *)est.bytes + 4, 21);
      C(gh_enemy202_move_00208be0(&a, &native_enemy, &player.view, elf, elf_bytes) &&
        a.frontier == 0x3066d0);
      late_put((uint8_t *)est.bytes + 4, 18);
      for (unsigned i = 0; i < 18; i++) {
        uint8_t *r = (uint8_t *)est.bytes + 16 + i * 0x2f0;
        r[0x2ef] ^= 1;
        C(gh_enemy202_move_00208be0(&a, &native_enemy, &player.view, elf, elf_bytes) &&
          a.frontier == 0x3066d0);
        C(!memcmp(&held, &init->random, sizeof(held)) && sample == late_word(p + 0x430) &&
          !memcmp(queue, p + 0x3b0, 12));
        r[0x2ef] ^= 1;
        mutations++;
      }
    }
    C(!gh_enemy202_move_00208be0(&a, &native_enemy, &player.view, elf, elf_bytes) && a.original_returned &&
      a.death_effect_create.complete && a.death_effect_create.count == 18 &&
      a.death_effect_create.row == 18);
    groups++;
  } else {
    uint32_t spring;
    C(!result && a.original_returned && !gh_game_mt_next_0030f348(&expected, &spring) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
  }
  /* Re-run actual public C1 admission at its original pre-call phase. */
  const uint32_t state = late_word(p + 0x2f4);
  p[0x2f6] = 0;
  C(gh_actor_motion_parameters_supported(&m->b, m->motion.offset, m->sequence_offset, 0, 3, 2u * mirror));
  C(!gh_actor_motion_parameters_supported(&m->b, m->motion.offset, m->sequence_offset + 1, 0, 3,
                                          2u * mirror) &&
    !gh_actor_motion_parameters_supported(&m->b, m->motion.offset, m->sequence_offset, 0, 10,
                                          2u * mirror) &&
    !gh_actor_motion_parameters_supported(&m->b, m->motion.offset, m->sequence_offset, 0, 3,
                                          2u * (mirror ^ 1)));
  late_put(p + 0x2f4, state);
  selections++;
}
C(selections == 3 && groups == 1 && mutations == 18);
gh_effect_view est2;
C(!gh_effect_est_at_00306030(effects, 0xae, 2, &est2));
for (unsigned row = 0; row < 18; row++) {
  gh_effect_emitter_view view = {0};
  int found = 0;
  for (unsigned slot = 0; slot < 256; slot++)
    if (late_word(emit + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))) {
      gh_effect_emitter_view v;
      C(!gh_effect_create_emitter_at(effects, slot, &v));
      if (late_word(v.payload + 0x18c) == 0x200ae && v.record.bytes == est2.bytes + 16 + row * 0x2f0) {
        view = v;
        found = 1;
        break;
      }
    }
  C(found && gh_effect_registered_object_emitter_is_bound(effects, &view));
  uint8_t *r = (uint8_t *)view.record.bytes;
  r[0x2ef] ^= 1;
  C(!gh_effect_registered_object_emitter_is_bound(effects, &view));
  r[0x2ef] ^= 1;
  C(gh_effect_registered_object_emitter_is_bound(effects, &view));
  gh_effect_emitter_view wrong = view;
  wrong.serial++;
  C(!gh_effect_registered_object_emitter_is_bound(effects, &wrong));
  const uint64_t generation = native_enemy.entry.resource.source.generation;
  native_enemy.entry.resource.source.generation++;
  C(!gh_effect_registered_object_emitter_is_bound(effects, &view));
  native_enemy.entry.resource.source.generation = generation;
}
/* Native test-owner destruction; this does not claim an original Kill or drain. */
C(!gh_effect_create_begin_native_shutdown(effects));
gh_effect_create_forget_on_owner_destroy(effects);
fprintf(
    stderr,
    "PASS real EM56 3 pair17 choices, AE2/9 shared raw EST count+extent, 18 creation mutations+18 live row mutations, serial/generation rejection\n");
