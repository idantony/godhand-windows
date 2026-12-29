/* Native EMS R103 MD1 factory and original5E0 C1/sample.
 * Component probe starts at post-debit phase3 with explicit HP62->50 and
 * Give12 packet/source, following the existing guard-retake probe.
 * This is not an end-to-end collision or room replay test. */
static int check_r103_wave_em03_fall_retake(gh_enemy_ems *owner, gh_game_init_state *init, unsigned stamp)
{
  gh_game_title_player *actor = NULL, player = {0};
  gh_enemy_ems_live live = {0};
  uint32_t handle, pc = 0;
  CHECK(!gh_enemy_manager_get_00290868(init, stamp, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
        !gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  CHECK(entry->b.work->room == 0x103 && entry->request.object_kind == 0x204 &&
        entry->request.dependency_kind == 0x203 && entry->initialize.model.occurrence == 1 &&
        gh_actor_motion_registered_arena_deflect(&m->b));
  const gh_object_view resource = entry->resource;
  const gh_actor_motion old = *m;
  const gh_actor_model model = *live.model;
  const gh_game_mt random = init->random;
  uint8_t packet[0x64], heat[sizeof(init->heat)], raw[GH_TITLE_PLAYER_BYTES] = {0};
  uint8_t *e = actor->view.bytes, *saved = malloc(actor->view.size),
          *parts = malloc(model.part_count * 0x220u), *after = malloc(actor->view.size);
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index], *previous = *source;
  CHECK(saved && parts && after && !gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memcpy(saved, e, actor->view.size);
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(parts + i * 0x220u, model.parts[i].bytes, 0x220);
  memcpy(raw + 0x5e8, &(uint32_t){29}, 4);
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x2f4, &(uint32_t){0x10b00}, 4);
  for (unsigned outcome = 0; outcome < 2; outcome++)
    for (unsigned fault = 0; fault < 3; fault++) {
      memcpy(e, saved, actor->view.size);
      memcpy(body->bytes, packet, sizeof(packet));
      entry->resource = resource;
      *m = old;
      *live.model = model;
      for (unsigned i = 0; i < model.part_count; i++)
        memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
      memcpy(init->heat, heat, sizeof(heat));
      init->heat[0x10] = 0;
      memcpy(e + 0x2f4, &(uint32_t){0x10701}, 4);
      e[0x17c3] = 0;
      m->b.effect = r103_md2_release;
      m->b.context = entry->b.effects;
      gh_actor_motion_call bind = {0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x5e0),
                                                           word(resource.bytes + 0x5e4), 0, 5, 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
      float sample = 2;
      memcpy(e + 0x430, &sample, 4);
      CHECK(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc) &&
            (word(e + 0x3ac) & 0xffffu) == 4);
      sample += 1;
      memcpy(e + 0x430, &sample, 4);
      e[0x2f6] = 1;
      memcpy(e + 0x548, &(uint32_t){0x0032004a}, 4);
      memset(e + 0x54c, 0, 4);
      memcpy(e + 0x16d0, &(uint32_t){0x00201002}, 4);
      memcpy(e + 0x16d4, &(uint32_t){0x08000000}, 4);
      memset(e + 0x770, 0, 4);
      memset(e + 0x1734, 0, 4);
      memset(e + 0x1740, 0, 4);
      memset(e + 0x17cc, 0, 4);
      memset(e + 0x17ca, 0, 2);
      memset(e + 0x16e8, 0, 8);
      e[0x17b9] = 0;
      memset(e + 0x17ba, 1, 4);
      e[0x17b8] = 1;
      memcpy(e + 0x17ac, &(uint32_t){62}, 4);
      memcpy(e + 0x17b4, &(uint32_t){12}, 4);
      e[0x17bf] = 1;
      e[0x17c1] = 0;
      memcpy(e + 0x760, &(float){0.1f}, 4);
      memcpy(e + 0x5a8, &(float){1}, 4);
      memcpy(body->bytes + 0x46, &(uint16_t){0x12}, 2);
      memcpy(body->bytes + 0x4c, &(uint32_t){12}, 4);
      memset(body->bytes + 0x40, 0, 4);
      memcpy(body->bytes + 0x44, &(uint16_t){10}, 2);
      memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
      *source = &player.view;
      gh_game_mt expected;
      uint32_t draw;
      for (unsigned seed = 1;; seed++) {
        CHECK(seed < 1024);
        gh_game_mt_seed_0030f2b0(&init->random, seed);
        expected = init->random;
        CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
        if ((draw % 6u == 0) == outcome)
          break;
      }
      const gh_game_mt initial = init->random;
      if (fault == 1)
        entry->resource.source.generation++;
      if (fault == 2)
        m->b.resource++;
      gh_enemy202_hit_call call = {.phase = 3, .effect = 0x12};
      gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc);
      if (fault) {
        CHECK(status && !call.reacted && word(e + 0x2f4) != 0x901 &&
              !memcmp(&initial, &init->random, sizeof(initial)));
        memcpy(after, e, actor->view.size);
        CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) &&
              !memcmp(after, e, actor->view.size) && !memcmp(&initial, &init->random, sizeof(initial)));
      } else {
        if (status)
          fprintf(stderr, "R103 MD1 fall rank2 stamp%u outcome%u pc%08X phase%u\n", stamp, outcome, pc,
                  call.phase);
        /* 431504 -> 20BA0C compares only the low half of +2F4.
         * SEQ4 jumps to 20CAA0, past the four stores at 20CA90.
         * A failed recovery therefore retains phase 1 of the live fall. */
        CHECK(!status && !pc && call.phase == 5 && word(e + 0x2f4) == (outcome ? 0x901u : 0x10701u) &&
              (word(e + 0x54a) & 0xffffu) == (outcome ? 62u : 50u) && word(e + 0x17ac) == 62 &&
              word(e + 0x17b4) == 12 && call.reacted == !outcome &&
              !memcmp(&expected, &init->random, sizeof(expected)));
        memcpy(after, e, actor->view.size);
        CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && !pc &&
              !memcmp(after, e, actor->view.size) && !memcmp(&expected, &init->random, sizeof(expected)));
      }
    }
  entry->resource = resource;
  *m = old;
  *live.model = model;
  memcpy(e, saved, actor->view.size);
  memcpy(body->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  init->random = random;
  *source = previous;
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
  free(saved);
  free(parts);
  free(after);
  puts(
      "PASS registered R103 MD1 rank2 fall retake: native5E0 sample2 SEQ4, behavior00201002, phase3 HP62/50, DA18 selector1 modulo6 outcomes/fullMT, generation/resource refusals and stable retries");
  return 0;
}
