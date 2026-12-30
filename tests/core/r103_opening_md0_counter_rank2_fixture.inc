/* Native EMS R103 opening MD0 factory, native idle C1 and sampler.
 * Give07/power3 and player identity are explicit component Take inputs,
 * using the same ledger probe as r103_md0_guard_retake (not a room replay). */
static int check_r103_opening_md0_counter_rank2(gh_enemy_ems *owner, gh_game_init_state *init,
                                                unsigned stamp)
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
        entry->request.dependency_kind == 0x200 && entry->initialize.model.occurrence == 0 &&
        gh_actor_motion_registered_arena_md0_counter(&m->b));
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
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x2f4, &(uint32_t){0x10b00}, 4);
  /* The same original CD00 selector must also run while a new melee
   * action is pending on the issued idle pair. Keep the true factory and
   * room registration; mode is ordinary actor data, not authorization. */
  for (unsigned pending = 0; pending < 2; pending++)
    for (unsigned outcome = 0; outcome < 3; outcome++)
      for (unsigned fault = 0; fault < 4; fault++) {
        memcpy(e, saved, actor->view.size);
        memcpy(body->bytes, packet, sizeof(packet));
        entry->resource = resource;
        *m = old;
        *live.model = model;
        for (unsigned i = 0; i < model.part_count; i++)
          memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
        memcpy(init->heat, heat, sizeof(heat));
        init->heat[0x10] = 0;
        memcpy(e + 0x2f4, &(uint32_t){0x10000}, 4);
        e[0x17c3] = 0;
        m->b.effect = r103_md2_release;
        m->b.context = entry->b.effects;
        gh_actor_motion_call bind = {0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x98),
                                                             word(resource.bytes + 0x9c), 0, 10, 0, 1) &&
              !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
        float sample = pending ? 10 : 4;
        memcpy(e + 0x430, &sample, 4);
        if (pending) {
          int ended = 0;
          CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
                m->sequence_time == 10 && !(word(e + 0x3ac) & 0xffffu));
        } else {
          CHECK(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc) &&
                !(word(e + 0x3ac) & 0xffffu));
          sample += 1;
          memcpy(e + 0x430, &sample, 4);
        }
        e[0x2f6] = 1;
        if (pending) {
          memcpy(e + 0x2f4, &(uint32_t){0x1500}, 4);
          memcpy(e + 0x16c4, &(uint32_t){1}, 4);
        }
        const unsigned before_hp = pending ? 16 : 71, power = pending ? 4 : 3;
        memcpy(e + 0x548, &(uint32_t){before_hp << 16 | 74u}, 4);
        memset(e + 0x54c, 0, 4);
        memcpy(e + 0x16d0, &(uint32_t){0x04200402}, 4);
        memcpy(e + 0x16d4, &(uint32_t){0x08000000}, 4);
        memset(e + 0x770, 0, 4);
        memset(e + 0x1734, 0, 4);
        memset(e + 0x1740, 0, 4);
        memset(e + 0x17cc, 0, 4);
        memset(e + 0x17ca, 0, 2);
        memset(e + 0x16e8, 0, 8);
        memset(e + 0x17b9, 1, 5);
        e[0x17bf] = outcome == 2 ? 100 : 1;
        e[0x17c1] = 0;
        memcpy(e + 0x760, &(float){0.1f}, 4);
        memcpy(e + 0x5a8, &(float){1}, 4);
        memcpy(body->bytes + 0x46, &(uint16_t){7}, 2);
        memcpy(body->bytes + 0x4c, &power, 4);
        memset(body->bytes + 0x40, 0, 4);
        memcpy(body->bytes + 0x44, &(uint16_t){100}, 2);
        memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
        *source = &player.view;
        gh_game_mt expected;
        uint32_t draw;
        for (unsigned seed = 1;; seed++) {
          CHECK(seed < 1024);
          gh_game_mt_seed_0030f2b0(&init->random, seed);
          expected = init->random;
          CHECK(!gh_game_mt_next_0030f348(&expected, &draw) && !gh_game_mt_next_0030f348(&expected, &draw));
          if (((draw & 31u) == 3u) != (outcome == 1))
            continue;
          if (outcome == 2) {
            /* CD00 declined. Pressure threshold, selection, then the
             * rank-two 27428C timer. No reset draw until the cue returns. */
            CHECK(!gh_game_mt_next_0030f348(&expected, &draw) &&
                  !gh_game_mt_next_0030f348(&expected, &draw));
            if (draw & 3u)
              continue;
            CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
          }
          break;
        }
        r103_md1_retake_sound sound = {init, live.model, expected, 0, 1};
        m->b.sound = r103_md1_retake_cue;
        m->b.sound_context = &sound;
        const gh_game_mt initial = init->random;
        if (fault == 1)
          entry->resource.source.generation++;
        if (fault == 2)
          m->b.resource++;
        if (fault == 3)
          ++m->original_call.candidate_offset;
        gh_enemy202_hit_call call = {0};
        gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc);
        if (fault) {
          CHECK(status && !call.reacted && word(e + 0x2f4) != 0xa00 &&
                !memcmp(&initial, &init->random, sizeof(initial)));
          memcpy(after, e, actor->view.size);
          CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) &&
                !memcmp(after, e, actor->view.size) && !memcmp(&initial, &init->random, sizeof(initial)));
        } else if (outcome == 2) {
          CHECK(status && pc == 0x2cba48 && sound.calls == 1 && enemy->d140_invocation &&
                call.counter.phase == 1 && call.counter.owner == entry && call.counter.rank == 2 &&
                word(e + 0x2f4) == 0x01006900 && (word(e + 0x54a) & 0xffffu) == before_hp &&
                word(e + 0x173c) >= 0x41f00000 && word(e + 0x173c) < 0x42080000 && e[0x17bf] == 100 &&
                !memcmp(&expected, &init->random, sizeof(expected)));
          memcpy(after, e, actor->view.size);
          gh_enemy202_hit_call copy = call;
          CHECK(gh_enemy202_hit_0020a178(&copy, enemy, &player.view, 2, &pc) && pc == 0x20d140);
          CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 3, &pc) && pc == 0x20d140);
          ++entry->resource.source.generation;
          CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && pc == 0x20d140);
          entry->resource = resource;
          ++m->original_call.candidate_offset;
          CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && pc == 0x20d140);
          ++m->sequence_offset;
          CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && pc == 0x20d140);
          --m->sequence_offset;
          --m->original_call.candidate_offset;
          CHECK(sound.calls == 1 && !memcmp(after, e, actor->view.size) &&
                !memcmp(&expected, &init->random, sizeof(expected)));
          sound.blocked = 0;
          const uint32_t timer = word(e + 0x173c);
          CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player.view, 2, &pc) && !pc &&
                !enemy->d140_invocation && call.phase == 5 && sound.calls == 2 &&
                !gh_game_mt_next_0030f348(&expected, &draw) && e[0x17bf] == draw % 3 &&
                word(e + 0x17c4) == UINT32_MAX && !(word(e + 0x17c8) & 0xffffu) &&
                (word(e + 0x54a) & 0xffffu) == before_hp && word(e + 0x173c) == timer &&
                !memcmp(&expected, &init->random, sizeof(expected)));
        } else {
          CHECK(!sound.calls && !enemy->d140_invocation);
          if (!outcome)
            CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
          if (status)
            fprintf(stderr, "MD0 CD00 pending%u stamp%u outcome%u pc%08X phase%u HP%u mode%u state%X\n",
                    pending, stamp, outcome, pc, call.phase, word(e + 0x54a) & 0xffffu, word(e + 0x16c4),
                    word(e + 0x2f4));
          CHECK(!status && !pc && call.phase == 5 && word(e + 0x2f4) == (outcome ? 0xa00u : 1u) &&
                (word(e + 0x54a) & 0xffffu) == (outcome ? before_hp : before_hp - power) &&
                word(e + 0x17ac) == before_hp && word(e + 0x17b4) == power &&
                e[0x17bf] == (outcome ? 1 : 2) && !memcmp(&expected, &init->random, sizeof(expected)));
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
      "PASS registered MD0 rank2 Give07: native98 and mode1 pending15 sample10 power4 HP16, originalCD00 and D140 counter/decline, retained CORE7C, full MT and HP, stale generation/resource/issuedSEQ refusals, stable retries");
  return 0;
}
