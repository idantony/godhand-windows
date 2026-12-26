/* Real third-wave EM04 MD2. The 93C interval starts at5 and overlaps
 * SEQ100 at19: its unamplified early portion is5..18 inclusive.
 * ACC/AD4 are the same native56/61-frame standing-death C1 pairs. */
static gh_actor_motion_status md2_early_death_sequence_sound(void *context,
                                                             const gh_motion_sound_request *q,
                                                             uint32_t *handle, uint32_t *pc)
{
  gh_actor_model *model = context;
  CHECK(q->sequence_owner && q->model == model && q->actor == &model->root &&
        q->sequence_owner == model->motion_owner);
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

static int check_r103_md2_early93c_and_standing_death(gh_enemy_actor *enemy, gh_game_title_player *player)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_game_init_state *init = e->b.init;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = &e->initialize.model.model;
  gh_hitarea_object *area = &enemy->hitareas.units[0];
  uint8_t *p = e->object.view.bytes;
  const size_t n = e->object.view.size;
  const gh_object_view resource = e->resource;
  const gh_actor_motion original = *m;
  const gh_actor_model original_model = *model;
  const gh_game_mt random = init->random;
  const uint8_t published = e->published;
  uint8_t *saved = malloc(n), *sample = malloc(n), *parts = malloc(model->part_count * 0x220u);
  uint8_t packet[0x64], heat[sizeof(init->heat)], pl[GH_TITLE_PLAYER_BYTES];
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[area->index],
                       *prior_source = *source;
  CHECK(saved && sample && parts && e->request.object_kind == 0x204 &&
        e->request.dependency_kind == 0x20a && e->initialize.model.occurrence == 2 &&
        gh_enemy_entry_model_has_registered_resource(model) && resource.file_extent >= 0xb3c);
  memcpy(saved, p, n);
  memcpy(packet, area->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  memcpy(pl, player->view.bytes, sizeof(pl));
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + 0x220u * i, model->parts[i].bytes, 0x220);
  /* These are the actual DAT pairs, not synthesized MOT/SEQ data. */
  CHECK(word(resource.bytes + 0x93c) == 0x350480 && word(resource.bytes + 0x940) == 0x351e40 &&
        word(resource.bytes + 0xacc) == 0x389580 && word(resource.bytes + 0xad0) == 0x38b000 &&
        word(resource.bytes + 0xad4) == 0x38b040 && word(resource.bytes + 0xad8) == 0x38ce80);
  const uint8_t *early_seq = resource.bytes + word(resource.bytes + 0x940);
  const unsigned interval_offset = word(early_seq + 0x10) & 0xffffu;
  const unsigned interval_count = word(early_seq + 0x12) & 0xffffu;
  CHECK(interval_count == 4 && interval_offset <= resource.file_extent - word(resource.bytes + 0x940) &&
        interval_count * 8u <= resource.file_extent - word(resource.bytes + 0x940) - interval_offset);
  const uint8_t *intervals = early_seq + interval_offset;
  CHECK(!gh_actor_sequence_interval_mask(intervals, interval_count, 4, 0) &&
        gh_actor_sequence_interval_mask(intervals, interval_count, 5, 0) == 0x800 &&
        gh_actor_sequence_interval_mask(intervals, interval_count, 18, 0) == 0x800 &&
        gh_actor_sequence_interval_mask(intervals, interval_count, 19, 0) == 0x900 &&
        gh_actor_sequence_interval_mask(intervals, interval_count, 30, 0) == 0x900 &&
        !gh_actor_sequence_interval_mask(intervals, interval_count, 31, 0));
  for (unsigned edge = 0; edge < 2; edge++) {
    memcpy(p, saved, n);
    *m = original;
    *model = original_model;
    e->resource = resource;
    e->published = published;
    init->random = random;
    memset(init->heat, 0, sizeof(heat));
    memcpy(init->heat, &(float){100}, 4);
    memcpy(area->bytes, packet, sizeof(packet));
    memset(area->bytes + 0x40, 0, 4);
    memcpy(area->bytes + 0x44, &(uint16_t){100}, 2);
    memcpy(area->bytes + 0x46, &(uint16_t){7}, 2);
    memcpy(area->bytes + 0x4c, &(uint32_t){3}, 4);
    memcpy(area->bytes + 0x60, &(uint32_t){3}, 4);
    *source = &player->view;
    memset(player->view.bytes + 0x5e8, 0, 4);
    memset(player->view.bytes + 0x5fc, 0, 4);
    memcpy(p + 0x2f4, &(uint32_t){0x1500}, 4);
    p[0x17c3] = 0;
    memcpy(p + 0x16d0, &(uint32_t){0x04200002}, 4);
    memcpy(p + 0x16d4, &(uint32_t){0x08000400}, 4);
    m->b.effect = r103_md2_release;
    m->b.context = e->b.effects;
    m->b.sound = md2_early_death_sequence_sound;
    m->b.sound_context = model;
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0;
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x93c),
                                                         word(resource.bytes + 0x940), 0, 10, 0, 1) &&
          !gh_actor_motion_call_step_002a8578(&bind) && bind.complete && m->motion.frames == 58);
    p[0x2f6] = 1;
    memcpy(p + 0x430, &(float){edge ? 18 : 5}, 4);
    memcpy(p + 0x444, &(float){1}, 4);
    memcpy(p + 0x3a8, &(float){1}, 4);
    int ended = 0;
    CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
          m->sequence_time == (edge ? 18.0f : 5.0f) && (word(p + 0x3ac) & 0xffffu) == 0x800);
    const unsigned before = edge ? 3 : 1;
    memcpy(p + 0x548, &(uint32_t){(before << 16) | 148}, 4);
    memset(p + 0x54c, 0, 4);
    memset(p + 0x17cc, 0, 4);
    memset(p + 0x1734, 0, 4);
    memset(p + 0x1740, 0, 4);
    memset(p + 0x17ca, 0, 2);
    memset(p + 0x17ac, 0, 4);
    memset(p + 0x17b4, 0, 4);
    memset(p + 0x5b4, 0, 8);
    p[0x17b9] = p[0x17ba] = p[0x17bc] = 0;
    p[0x17bb] = p[0x17bd] = 1;
    memcpy(sample, p, n);
    const gh_actor_motion incoming = *m;
    const gh_game_mt before_rng = init->random;
    uint8_t before_heat[sizeof(heat)];
    memcpy(before_heat, init->heat, sizeof(heat));
    for (unsigned bad = 0; bad < 8; bad++) {
      memcpy(p, sample, n);
      *m = incoming;
      e->resource = resource;
      init->random = before_rng;
      memcpy(init->heat, before_heat, sizeof(heat));
      *source = &player->view;
      if (bad == 0)
        m->original_call.release_previous = 0;
      if (bad == 1)
        e->resource.source.generation++;
      if (bad == 2)
        m->b.borrowed_resource_handle = 1;
      if (bad == 3)
        m->sequence_offset = m->original_call.candidate_offset = word(resource.bytes + 0x934);
      if (bad == 4)
        p[0x41c] ^= 1;
      if (bad == 5)
        m->sequence_pending = 1;
      if (bad == 6)
        *source = NULL;
      if (bad == 7)
        area->bytes[0x60] = 1;
      gh_enemy202_hit_call denied = {0};
      CHECK(gh_enemy202_hit_0020a178(&denied, enemy, &player->view, 1, &pc) && !denied.reacted &&
            word(p + 0x2f4) != 2 && !memcmp(&before_rng, &init->random, sizeof(before_rng)));
      memcpy(area->bytes + 0x60, &(uint32_t){3}, 4);
    }
    memcpy(p, sample, n);
    *m = incoming;
    e->resource = resource;
    init->random = before_rng;
    memcpy(init->heat, before_heat, sizeof(heat));
    *source = &player->view;
    gh_enemy202_hit_call take = {0};
    CHECK(!gh_enemy202_hit_0020a178(&take, enemy, &player->view, 1, &pc) && take.reacted &&
          take.phase == 5 && !take.effect && word(p + 0x2f4) == 2 && !(word(p + 0x548) >> 16) &&
          word(p + 0x17ac) == before && word(p + 0x17b4) == 3 &&
          gh_actor_motion_arena_md2_standing_death(&m->b) &&
          !memcmp(&before_rng, &init->random, sizeof(before_rng)));
    memcpy(sample, p, n);
    uint8_t paid_heat[sizeof(heat)];
    memcpy(paid_heat, init->heat, sizeof(heat));
    CHECK(!gh_enemy202_hit_0020a178(&take, enemy, &player->view, 1, &pc) && !memcmp(sample, p, n) &&
          !memcmp(paid_heat, init->heat, sizeof(heat)) &&
          !memcmp(&before_rng, &init->random, sizeof(before_rng)));
  }
  /* Receipt-boundary coverage retains the real registered MD2 and DAT.
  * Three comes from the real early Take above; four is the existing flip
  * receipt, six the already-tested amplified Square nominal debit. */
  const unsigned powers[] = {3, 4, 6};
  for (unsigned pi = 0; pi < 3; pi++)
    for (unsigned edge = 0; edge < 2; edge++)
      for (unsigned mirror = 0; mirror < 2; mirror++)
        for (unsigned which = 0; which < 2; which++) {
          const unsigned power = powers[pi], before = edge ? power : 1, row = which ? 0xad4 : 0xacc;
          memcpy(p, saved, n);
          *m = original;
          *model = original_model;
          e->resource = resource;
          e->published = published;
          init->random = random;
          memcpy(p + 0x548, &(uint32_t){148}, 4);
          memcpy(p + 0x17ac, &before, 4);
          memcpy(p + 0x17b4, &power, 4);
          memcpy(p + 0x2f4, &(uint32_t){2}, 4);
          p[0x17c3] = (uint8_t)mirror;
          CHECK(gh_actor_motion_arena_md2_standing_death(&m->b));
          memcpy(sample, p, n);
          const gh_actor_motion incoming = *m;
          const unsigned weapon_offsets[] = {0x6e4, 0x6e8, 0x6ec, 0x6f0, 0x700,
                                             0x704, 0x708, 0x70c, 0x730, 0x738};
          for (unsigned bad = 0; bad < 23; bad++) {
            memcpy(p, sample, n);
            *m = incoming;
            e->resource = resource;
            e->initialize.model.occurrence = 2;
            if (bad == 0)
              memset(p + 0x17ac, 0, 4);
            if (bad == 1)
              memcpy(p + 0x17ac, &(uint32_t){power + 1}, 4);
            if (bad == 2)
              memcpy(p + 0x548, &(uint16_t){before - 1}, 2);
            if (bad == 3)
              memcpy(p + 0x17b4, &(uint32_t){2}, 4);
            if (bad == 4)
              memcpy(p + 0x17b4, &(uint32_t){5}, 4);
            if (bad == 5)
              p[0x54a] = 1;
            if (bad >= 6 && bad < 16)
              memcpy(p + weapon_offsets[bad - 6], &(uint32_t){1}, 4);
            if (bad == 16)
              p[0x17c3] = 2;
            if (bad == 17)
              p[0x2f6] = 2;
            if (bad == 18)
              p[0x2f7] = 1;
            if (bad == 19)
              e->resource.source.generation++;
            if (bad == 20)
              m->b.borrowed_resource_handle = 1;
            if (bad == 21)
              e->initialize.model.occurrence = 1;
            if (bad == 22)
              m->b.resource_bytes--;
            CHECK(!gh_actor_motion_arena_md2_standing_death(&m->b) &&
                  !memcmp(&random, &init->random, sizeof(random)));
          }
          memcpy(p, sample, n);
          *m = incoming;
          e->resource = resource;
          e->initialize.model.occurrence = 2;
          m->b.effect = r103_md2_release;
          m->b.context = e->b.effects;
          m->b.sound = md2_early_death_sequence_sound;
          m->b.sound_context = model;
          CHECK(gh_actor_motion_parameters_supported(&m->b, word(resource.bytes + row),
                                                     word(resource.bytes + row + 4), 0, 5,
                                                     (uint16_t)(2 * mirror)));
          CHECK(!gh_actor_motion_parameters_supported(&m->b, word(resource.bytes + row),
                                                      word(resource.bytes + (which ? 0xad0 : 0xad8)), 0, 5,
                                                      (uint16_t)(2 * mirror)));
          gh_actor_motion_call bind = {0};
          uint32_t pc = 0;
          CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + row),
                                                               word(resource.bytes + row + 4), 0, 5,
                                                               (uint16_t)(2 * mirror), 1) &&
                !gh_actor_motion_call_step_002a8578(&bind) && bind.complete &&
                gh_actor_motion_bound_em0a_standing_death(m) && m->motion.frames == (which ? 61u : 56u) &&
                gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0));
          const gh_actor_motion bound = *m;
          m->flags ^= 2;
          CHECK(!gh_actor_motion_bound_em0a_standing_death(m));
          *m = bound;
          m->sequence_offset = word(resource.bytes + (which ? 0xad0 : 0xad8));
          CHECK(!gh_actor_motion_bound_em0a_standing_death(m));
          *m = bound;
          m->blend_frames = 3;
          CHECK(!gh_actor_motion_bound_em0a_standing_death(m));
          *m = bound;
          m->start_frame_bits = 0x3f800000;
          CHECK(!gh_actor_motion_bound_em0a_standing_death(m));
          *m = bound;
          m->original_call.release_previous = 0;
          CHECK(!gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0));
          *m = bound;
          p[0x2f6] = 1;
          memcpy(p + 0x434, &(uint16_t){8}, 2);
          memcpy(p + 0x444, &(float){1}, 4);
          memcpy(p + 0x3a8, &(float){1}, 4);
          for (unsigned frame = 0; frame < 2; frame++) {
            int ended = 0;
            CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) &&
                  !ended && m->sequence_time == (float)frame &&
                  word(p + 0x430) == (frame ? 0x40000000u : 0x3f800000u) &&
                  gh_actor_motion_bound_em0a_standing_death(m) &&
                  !memcmp(&random, &init->random, sizeof(random)));
          }
        }
  memcpy(p, saved, n);
  *m = original;
  *model = original_model;
  e->resource = resource;
  e->published = published;
  e->initialize.model.occurrence = 2;
  init->random = random;
  *source = prior_source;
  memcpy(area->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  memcpy(player->view.bytes, pl, sizeof(pl));
  for (unsigned i = 0; i < original_model.part_count; i++)
    memcpy(original_model.parts[i].bytes, parts + 0x220u * i, 0x220);
  free(parts);
  free(sample);
  free(saved);
  puts(
      "PASS R103 MD2 93C real early5/18 Square3 saturated1/3, 16 Take refusals; standing3/4/6 both mirrors ACC/AD4 24 C1 binds and first samples, receipt/weapon/source/paired-row refusals");
  return 0;
}
