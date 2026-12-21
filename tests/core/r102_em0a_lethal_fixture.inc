/* Native factory R102 entry2/appearance5; amplified_profile has published
 * the real PL Give12 through collision. HP, rank and C1 poses are explicit
 * fixture inputs, not a recorded gameplay replay. Release transport is
 * the existing component probe; resource parsing/binding and Take are native. */
static int check_r102_em0a_rank2_lethal(gh_enemy_actor *enemy, gh_game_title_player *player,
                                          const uint8_t *elf, size_t elf_size)
{
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_model *model = &entry->initialize.model.model;
  gh_actor_motion *motion = &enemy->motion.motion;
  gh_game_init_state *init = entry->b.init;
  uint8_t *e = entry->object.view.bytes, *p = player->view.bytes;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  CHECK(entry->b.work->room == 0x102 && entry->request.entry_number == 2 &&
        entry->request.appearance == 5 && entry->request.object_kind == 0x202 &&
        entry->request.dependency_kind == 0x20a && model->motion_owner == motion &&
        !gh_hitarea_object_last_hit_actor(body, &source) && source == &player->view &&
        death_half(body->bytes + 0x46) == 0x12 && word(body->bytes + 0x4c) == 12 &&
        word(body->bytes + 0x60) == 3 && !word(body->bytes + 0x40) && death_half(body->bytes + 0x44) == 10);
  const size_t n = entry->object.view.size, pn = player->view.size;
  uint8_t *saved = malloc(n), *pl = malloc(pn), *after = malloc(n),
          *parts = malloc(model->part_count * 0x220u);
  CHECK(saved && pl && after && parts);
  memcpy(saved, e, n);
  memcpy(pl, p, pn);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + i * 0x220u, model->parts[i].bytes, 0x220);
  uint8_t packet[0x64], heat[sizeof(init->heat)], score[4];
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  memcpy(score, entry->b.save.bytes + 0x1c, 4);
  const gh_actor_motion original = *motion;
  const gh_actor_model original_model = *model;
  const gh_object_view resource = entry->resource;
  const gh_game_mt random = init->random;
  unsigned positives = 0, negatives = 0;
  registered_md2_getup_release release_probe = {.actor = &model->root};
  for (unsigned pose = 0; pose < 2; pose++)
    for (unsigned hp_case = 0; hp_case < 2; hp_case++)
      for (unsigned bad = 0; bad < 4; bad++) {
        *model = original_model;
        *motion = original;
        entry->resource = resource;
        model->motion_owner = motion;
        memcpy(e, saved, n);
        memcpy(p, pl, pn);
        memcpy(body->bytes, packet, sizeof(packet));
        memcpy(init->heat, heat, sizeof(heat));
        init->heat[0x10] = 0;
        init->random = random;
        for (unsigned i = 0; i < model->part_count; i++)
          memcpy(model->parts[i].bytes, parts + i * 0x220u, 0x220);
        memcpy(entry->b.save.bytes + 0x1c, &(uint32_t){1000}, 4);
        unsigned rank = 0;
        CHECK(!gh_core_save_game_level_001fa010(entry->b.save, elf, elf_size, &rank) && rank == 2);
        const unsigned mirror = pose ? 1u : 0u, hp = hp_case ? 4u : 1u;
        const size_t row = pose ? 0x93c : 0xbe0;
        const uint32_t state = pose ? 0x00011500u : 0x03030100u;
        CHECK(word(resource.bytes + row) == (pose ? 0x314340u : 0x395180u) &&
              word(resource.bytes + row + 4) == (pose ? 0x315d00u : 0x397380u));
        memcpy(e + 0x2f4, &state, 4);
        e[0x17c3] = (uint8_t)mirror;
        memset(e + 0x3ac, 0, 2);
        motion->b.effect = registered_md2_getup_release_probe;
        motion->b.context = &release_probe;
        gh_actor_motion_call bind = {0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(
                  &bind, motion, &motion->b, word(resource.bytes + row), word(resource.bytes + row + 4), 0,
                  10, 2u * mirror, 1) &&
              !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
        CHECK(motion->bound && motion->complete && motion->sequence_valid &&
              motion->original_call.complete && motion->original_call.release_previous &&
              motion->motion.offset == word(resource.bytes + row) &&
              motion->sequence_offset == word(resource.bytes + row + 4) && !death_half(e + 0x3ac));
        memcpy(e + 0x2f4, &state, 4);
        memcpy(e + 0x54a, &(uint16_t){(uint16_t)hp}, 2);
        memset(e + 0x54c, 0, 4);
        memcpy(e + 0x16d0, &(uint32_t){pose ? 0x04200002u : 0x04220402u}, 4);
        memcpy(e + 0x16d4, &(uint32_t){pose ? 0x08000400u : 0x08000000u}, 4);
        memset(e + 0x17ac, 0, 4);
        memset(e + 0x17b4, 0, 4);
        e[0x622] = 0;
        p[0x622] = 0;
        memset(p + 0x5fc, 0, 4);
        e[0x17b9] = e[0x17ba] = e[0x17bc] = 0;
        e[0x17bb] = e[0x17bd] = 1;
        if (bad == 1)
          entry->resource.source.generation++;
        if (bad == 2)
          motion->original_call.candidate_offset++;
        if (bad == 3)
          memcpy(body->bytes + 0x4c, &(uint32_t){11}, 4);
        const gh_game_mt before_random = init->random;
        gh_enemy202_hit_call call = {0};
        uint32_t pc = 0;
        const gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, &player->view, 2, &pc);
        CHECK(!memcmp(&before_random, &init->random, sizeof(before_random)));
        if (bad) {
          CHECK(!call.reacted && word(e + 0x2f4) != 0x701u);
          negatives++;
        } else {
          CHECK(!status && !pc && call.reacted && call.phase == 5 && call.effect == 0x12 &&
                word(e + 0x2f4) == 0x701u && !death_half(e + 0x54a) && word(e + 0x17ac) == hp &&
                word(e + 0x17b4) == 12);
          memcpy(after, e, n);
          for (unsigned retry = 0; retry < 2; retry++)
            CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, 2, &pc) && !pc &&
                  !memcmp(after, e, n) && !memcmp(&before_random, &init->random, sizeof(before_random)));
          positives++;
        }
      }
  entry->resource = resource;
  *model = original_model;
  model->motion_owner = motion;
  gh_actor_motion_call release = {0};
  CHECK(!gh_actor_motion_call_open_release_002a84a8(&release, motion, registered_md2_getup_release_probe,
                                                    &release_probe) &&
        !gh_actor_motion_call_release_step_002a84a8(&release));
  *model = original_model;
  *motion = original;
  memcpy(e, saved, n);
  memcpy(p, pl, pn);
  memcpy(body->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  memcpy(entry->b.save.bytes + 0x1c, score, 4);
  init->random = random;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + i * 0x220u, 0x220);
  free(saved);
  free(pl);
  free(after);
  free(parts);
  CHECK(positives == 4 && negatives == 12);
  puts(
      "PASS real R102 stamp2 MD2 rank2 Give12 HP1/4 idleBE0 and mirroredattack93C -> HP0/0701, no Take MT, retry once; source-generation/C1-candidate/Take-power negatives");
  return 0;
}
