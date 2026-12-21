/* Reuse the EMS fixture's real stamp6/EM04 MD1. Test the selected7000
 * boundary from the observed mirrored78C sample, not a second factory. */
static int check_r103_md1_front_wave_counter(gh_enemy_ems *owner, const gh_enemy_actor_bindings *bindings,
                                             const uint8_t *elf, size_t elf_size)
{
  gh_game_init_state *init = bindings->entry.init;
  gh_game_title_player *actor = NULL;
  uint32_t handle, pc = 0;
  gh_enemy_ems_live live = {0};
  CHECK(!gh_enemy_manager_get_00290868(init, 6, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
        !gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  CHECK(entry->request.dependency_kind == 0x203 && entry->initialize.model.occurrence == 1 &&
        gh_enemy_entry_model_has_registered_resource(live.model));
  const size_t n = actor->view.size;
  uint8_t *saved = malloc(n), *sample_bytes = malloc(n), *parts = malloc(live.model->part_count * 0x220);
  CHECK(saved && sample_bytes && parts);
  memcpy(saved, actor->view.bytes, n);
  for (unsigned i = 0; i < live.model->part_count; i++)
    memcpy(parts + i * 0x220, live.model->parts[i].bytes, 0x220);
  const gh_actor_motion old = *m;
  const gh_game_mt random = init->random;
  const gh_object_view resource = entry->resource;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  uint8_t packet[0x64];
  memcpy(packet, body->bytes, sizeof(packet));
  gh_title_player_view *old_source = init->hitarea_native->last_hit_actors[body->index];
  gh_game_title_player player = {0};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  CHECK(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x54a, &(uint16_t){1}, 2);
  memcpy(player.view.alias_f0, (float[]){0, 0, 1}, 12);
  uint8_t *p = actor->view.bytes;
  memcpy(p + 0x2f4, &(uint32_t){0x101}, 4);
  memcpy(p + 0x54a, &(uint16_t){50}, 2);
  memcpy(p + 0x17ac, &(uint32_t){50}, 4);
  memcpy(p + 0x17b4, &(uint32_t){12}, 4);
  p[0x17c3] = 1;
  memcpy(p + 0x16d0, &(uint32_t){0x04000002}, 4);
  memcpy(p + 0x16d4, &(uint32_t){0x08000000}, 4);
  memcpy(p + 0x5a8, &(uint32_t){0x3f800000}, 4);
  memcpy(p + 0x3a8, &(uint32_t){0x3f800000}, 4);
  memcpy(p + 0x444, &(uint32_t){0x3f800000}, 4);
  memset(p + 0x6ec, 0, 8);
  memset(p + 0x700, 0, 16);
  memset(p + 0x730, 0, 4);
  memset(p + 0x738, 0, 4);
  gh_actor_motion_call recoil = {0};
  int ended = 0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&recoil, m, &m->b, word(resource.bytes + 0x78c),
                                                       word(resource.bytes + 0x790), 0, 2, 2, 1) &&
        !gh_actor_motion_call_step_002a8578(&recoil) && recoil.complete);
  /* The exact completed sample in s109: next51, last50, SEQ10. */
  memcpy(p + 0x430, &(uint32_t){1112014848u}, 4);
  CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
        (word(p + 0x3ac) & 0xffffu) == 0x10);
  memcpy(p + 0x2f4, &(uint32_t){0x7000}, 4);
  /* Retarget deliberately pauses on an unavailable linked-target contract,
  * after the real3AC C1, so no independent geometry/Give setup is invented. */
  memcpy(p + 0x698, &(uint32_t){1}, 4);
  init->hitarea_native->last_hit_actors[body->index] = &player.view;
  memcpy(sample_bytes, p, n);
  const gh_actor_motion sample = *m;
  const gh_game_mt before = init->random;
  for (unsigned bad = 0; bad < 2; bad++) {
    memcpy(p, sample_bytes, n);
    *m = sample;
    gh_enemy202_move move = {.stage = 10, .pending_ai_pc = 0x23e6b0};
    if (!bad)
      m->original_call.candidate_offset++;
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size);
    if (!bad)
      CHECK(status && move.frontier == 0x23e6b0 && !move.substate67_stage && !memcmp(sample_bytes, p, n) &&
            !memcmp(&before, &init->random, sizeof(before)));
    else {
      CHECK(status && move.frontier == 0x23ed28 && move.substate67_stage == 111 &&
            move.reaction_resource_offset == 0x3ac && m->motion.offset == word(resource.bytes + 0x3ac) &&
            m->sequence_offset == word(resource.bytes + 0x3b0) && m->original_call.complete &&
            m->original_call.release_previous && m->original_call.start_frame_bits == 0x40000000u &&
            m->original_call.blend_frames == 2 && m->original_call.flags == 2 &&
            !memcmp(&before, &init->random, sizeof(before)));
      uint8_t *paused = malloc(n);
      CHECK(paused);
      memcpy(paused, p, n);
      const gh_actor_motion bound = *m;
      CHECK(gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size) &&
            move.frontier == 0x23ed28 && !memcmp(paused, p, n) && !memcmp(&bound, m, sizeof(bound)) &&
            !memcmp(&before, &init->random, sizeof(before)));
      free(paused);
    }
  }
  memcpy(p, saved, n);
  *m = old;
  entry->resource = resource;
  init->random = random;
  for (unsigned i = 0; i < live.model->part_count; i++)
    memcpy(live.model->parts[i].bytes, parts + i * 0x220, 0x220);
  memcpy(body->bytes, packet, sizeof(packet));
  init->hitarea_native->last_hit_actors[body->index] = old_source;
  free(parts);
  free(sample_bytes);
  free(saved);
  puts(
      "PASS genuine R103 MD1 mirrored78C SEQ10 ->23E7F0 fixed3AC start2/blend2/release1 with zeroMT; altered producer rejects and retarget pause retries unchanged");
  return 0;
}
