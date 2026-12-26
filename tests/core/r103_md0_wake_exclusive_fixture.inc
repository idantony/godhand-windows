/* Component Take inputs on the existing registered R103 MD0 EMS actor.
 * This tests native C1/SEQ and damage; it is not a gameplay/collision replay. */
static int check_r103_md0_wake_exclusive(gh_enemy_ems *owner, gh_game_init_state *init)
{
  gh_game_title_player *actor = NULL, player = {0};
  gh_enemy_ems_live live = {0};
  uint32_t handle, pc = 0;
  CHECK(!gh_enemy_manager_get_00290868(init, 3, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
        !gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  CHECK(entry->b.work->room == 0x103 && entry->request.object_kind == 0x204 &&
        entry->request.dependency_kind == 0x200 && !entry->initialize.model.occurrence);
  const size_t n = actor->view.size;
  uint8_t *e = actor->view.bytes, *saved = malloc(n), *before = malloc(n),
          *parts = malloc(live.model->part_count * 0x220u);
  const gh_actor_motion old = *m;
  const gh_actor_model model = *live.model;
  const gh_object_view resource = entry->resource;
  const gh_game_mt random = init->random;
  uint8_t packet[0x64], heat[sizeof(init->heat)], raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index], *previous = *source;
  CHECK(saved && before && parts && !gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memcpy(saved, e, n);
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(parts + i * 0x220u, model.parts[i].bytes, 0x220);
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x2f4, &(uint32_t){0x01010401}, 4);
  memcpy(raw + 0x15f4, &(uint32_t){0x20}, 4);
  for (unsigned side = 0; side < 2; side++) {
    memcpy(raw + 0x1660 + 4 * side, &(uint32_t){0x17}, 4);
    memcpy(raw + 0x1668 + 4 * side, &(uint32_t){10}, 4);
    memcpy(raw + 0x1670 + 4 * side, &(uint32_t){0x2a}, 4);
    memcpy(raw + 0x1680 + 2 * side, &(uint16_t){10}, 2);
  }
  for (unsigned attack = 0; attack < 2; attack++)
    for (unsigned fault = 0; fault < 7; fault++) {
      memcpy(e, saved, n);
      memcpy(body->bytes, packet, sizeof(packet));
      entry->resource = resource;
      *m = old;
      *live.model = model;
      memcpy(init->heat, heat, sizeof(heat));
      init->heat[0x10] = 0;
      for (unsigned i = 0; i < model.part_count; i++)
        memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
      const size_t row = attack ? 0x150 : 0xd4;
      memcpy(e + 0x2f4, &(uint32_t){attack ? 0x1500u : 0x01000900u}, 4);
      e[0x17c3] = 0;
      memcpy(e + 0x16d0, &(uint32_t){attack ? 0x04200002u : 0x04200402u}, 4);
      memcpy(e + 0x16d4, &(uint32_t){attack ? 0x08000400u : 0x08000000u}, 4);
      m->b.effect = r103_md2_release;
      m->b.context = entry->b.effects;
      gh_actor_motion_call bind = {0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + row),
                                                           word(resource.bytes + row + 4), 0, 10, 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
      float sample = attack ? 31.0f : 0.0f;
      memcpy(e + 0x430, &sample, 4);
      CHECK(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc) &&
            (word(e + 0x3ac) & 0xffffu) == (attack ? 0x90u : 0u));
      sample += 1;
      memcpy(e + 0x430, &sample, 4);
      e[0x2f6] = 1;
      memcpy(e + 0x548, &(uint32_t){0x004a004a}, 4);
      memset(e + 0x54c, 0, 4);
      memset(e + 0x17ac, 0, 12);
      memset(e + 0x5b4, 0, 8);
      memset(e + 0x770, 0, 4);
      memset(e + 0x16e8, 0, 8);
      memset(e + 0x1734, 0, 4);
      memset(e + 0x1740, 0, 4);
      memset(e + 0x17cc, 0, 4);
      memset(e + 0x17ca, 0, 2);
      memset(e + 0x17b9, 1, 5);
      memcpy(body->bytes + 0x40, &(uint32_t){0}, 4);
      memcpy(body->bytes + 0x44, &(uint32_t){0x002a000a}, 4);
      memcpy(body->bytes + 0x4c, &(uint32_t){10}, 4);
      memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
      *source = &player.view;
      if (fault == 1)
        memcpy(e + 0x16d4, &(uint32_t){attack ? 0x08000000u : 0x08000400u}, 4);
      if (fault == 2)
        memcpy(e + 0x2f4, &(uint32_t){attack ? 0x01010900u : 0x11500u}, 4);
      if (fault == 3)
        e[0x3ac] ^= 0x10;
      if (fault == 4)
        entry->resource.source.generation++;
      if (fault == 5)
        m->original_call.release_previous = 0;
      if (fault == 6)
        memcpy(e + 0x16d4, &(uint32_t){attack ? 0x08001400u : 0x08001000u}, 4);
      gh_game_mt_seed_0030f2b0(&init->random, 123);
      gh_game_mt expected = init->random;
      memcpy(before, e, n);
      gh_enemy202_hit_call call = {0};
      pc = 0;
      const gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc);
      if (fault) {
        CHECK(status && pc == 0x20a178 && !call.phase && !memcmp(e, before, n) &&
              !memcmp(&expected, &init->random, sizeof(expected)));
        continue;
      }
      uint32_t draw;
      CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
      if (status)
        fprintf(stderr, "R103 wake family%u pc%08x phase%u\n", attack, pc, call.phase);
      CHECK(!status && !pc && call.phase == 5 && call.reacted && call.effect == 0x2a &&
            (word(e + 0x54a) & 0xffffu) == 64 && word(e + 0x17ac) == 74 && word(e + 0x17b4) == 10 &&
            word(e + 0x2f4) == 0x101 && !memcmp(&expected, &init->random, sizeof(expected)));
      memcpy(before, e, n);
      CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && !memcmp(e, before, n) &&
            !memcmp(&expected, &init->random, sizeof(expected)));
    }
  entry->resource = resource;
  *m = old;
  *live.model = model;
  memcpy(e, saved, n);
  memcpy(body->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  init->random = random;
  *source = previous;
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
  free(parts);
  free(before);
  free(saved);
  puts(
      "PASS R103 MD0 wake2A: native0900/1500 samples, fixed10 and stable retry; crossed status/state, forgedSEQ, stale epoch, missing release and unrelated status refused");
  return 0;
}
