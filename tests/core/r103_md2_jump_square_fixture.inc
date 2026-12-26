/* Actual native EM04/MD2 row998 jump takeoff, not ordinary15. */
static int check_r103_md2_jump_square(gh_enemy_actor *enemy, gh_game_title_player *player, gh_disc *disc,
                                      const void *elf, size_t elf_size)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_game_init_state *init = e->b.init;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = &e->initialize.model.model;
  uint8_t *p = e->object.view.bytes;
  const size_t n = e->object.view.size;
  const gh_object_view resource = e->resource;
  const gh_actor_motion saved_motion = *m;
  const gh_game_mt saved_rng = init->random;
  uint8_t *saved = malloc(n), *sample = malloc(n), *parts = malloc(model->part_count * 0x220u);
  uint8_t heat[sizeof(init->heat)], packet[0x64], player_raw[GH_TITLE_PLAYER_BYTES];
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index], *previous = *source;
  CHECK(saved && sample && parts && e->request.object_kind == 0x204 &&
        e->request.dependency_kind == 0x20a && e->initialize.model.occurrence == 2 &&
        gh_enemy_entry_model_has_registered_resource(model));
  memcpy(saved, p, n);
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  memcpy(player_raw, player->view.bytes, sizeof(player_raw));
  for (unsigned i = 0; i < model->part_count; ++i)
    memcpy(parts + i * 0x220u, model->parts[i].bytes, 0x220);
  for (unsigned mirror = 0; mirror < 2; ++mirror) {
    memcpy(p, saved, n);
    *m = saved_motion;
    e->resource = resource;
    init->random = saved_rng;
    memset(init->heat, 0, sizeof(init->heat));
    memcpy(init->heat, &(float){100}, 4);
    memcpy(body->bytes, packet, sizeof(packet));
    memset(body->bytes + 0x40, 0, 4);
    memcpy(body->bytes + 0x44, &(uint16_t){100}, 2);
    memcpy(body->bytes + 0x46, &(uint16_t){7}, 2);
    memcpy(body->bytes + 0x4c, &(uint32_t){3}, 4);
    memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
    *source = &player->view;
    memset(player->view.bytes + 0x5fc, 0, 4);
    memcpy(p + 0x2f4, &(uint32_t){0x00021900}, 4); /*223AC0 before the increment at223B6C. */
    p[0x17c3] = (uint8_t)mirror;
    m->b.effect = r103_md2_release;
    m->b.context = e->b.effects;
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0;
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x998),
                                                         word(resource.bytes + 0x99c), 0, 2,
                                                         (uint16_t)(2 * mirror), 1) &&
          !gh_actor_motion_call_step_002a8578(&bind));
    memcpy(p + 0x430, &(float){2}, 4);
    memcpy(p + 0x444, &(float){1}, 4);
    memcpy(p + 0x3a8, &(float){1}, 4);
    int ended = 0;
    CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
    memcpy(p + 0x2f4, &(uint32_t){0x00031900}, 4);
    memcpy(p + 0x548, &(uint32_t){0x00940094}, 4);
    memcpy(p + 0x16d0, &(uint32_t){0x04301002}, 4);
    memcpy(p + 0x16d4, &(uint32_t){0x08000000}, 4);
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
    CHECK((word(p + 0x3ac) & 0xffffu) == 0x921 && m->sequence_time == 2 && word(p + 0x430) == 0x40400000 &&
          gh_enemy_r103_md2_jump_square(enemy, &player->view, 0));
    memcpy(sample, p, n);
    const gh_actor_motion incoming = *m;
    const gh_game_mt before = init->random;
    for (unsigned bad = 0; bad < 12; ++bad) {
      memcpy(p, sample, n);
      *m = incoming;
      e->resource = resource;
      *source = &player->view;
      if (bad == 0)
        m->original_call.release_previous = 0;
      if (bad == 1)
        m->original_call.blend_frames = m->blend_frames = 3;
      if (bad == 2)
        m->sequence_offset = ++m->original_call.candidate_offset;
      if (bad == 3)
        e->resource.source.generation++;
      if (bad == 4)
        p[0x17c3] ^= 1;
      if (bad == 5)
        p[0x2f6] = 1;
      if (bad == 6)
        memcpy(p + 0x3ac, &(uint16_t){0x920}, 2);
      if (bad == 7)
        m->sequence_time++;
      if (bad == 8)
        m->b.borrowed_resource_handle = 1;
      if (bad == 9)
        *source = NULL;
      if (bad == 10)
        body->bytes[0x60] = 1;
      if (bad == 11)
        body->bytes[0x44] = 10;
      CHECK(!gh_enemy_r103_md2_jump_square(enemy, &player->view, 0) &&
            !memcmp(&before, &init->random, sizeof(before)));
      memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
      memcpy(body->bytes + 0x44, &(uint16_t){100}, 2);
    }
    memcpy(p, sample, n);
    *m = incoming;
    e->resource = resource;
    *source = &player->view;
    gh_enemy202_hit_call take = {0};
    CHECK(!gh_enemy202_hit_0020a178(&take, enemy, &player->view, 1, &pc) && take.phase == 5 &&
          take.reacted && word(p + 0x2f4) == 0x01000801 && word(p + 0x17ac) == 148 &&
          word(p + 0x17b4) == 6 && (word(p + 0x548) >> 16) == 142 &&
          !memcmp(&before, &init->random, sizeof(before)) &&
          gh_enemy_r103_md2_jump_square(enemy, &player->view, 1));
    const unsigned paid = word(p + 0x17b4);
    memcpy(p + 0x17b4, &(uint32_t){3}, 4);
    CHECK(!gh_enemy_r103_md2_jump_square(enemy, &player->view, 1) &&
          !gh_enemy_md2_jump_critical_post(model));
    CHECK(gh_enemy202_hit_stun_0028ed28(enemy, &pc) == GH_ACTOR_MOTION_UNSUPPORTED && pc == 0x208f34 &&
          !word(p + 0x5b4) && !word(p + 0x5b8) && !memcmp(&before, &init->random, sizeof(before)));
    memcpy(p + 0x17b4, &paid, 4);
    CHECK(gh_enemy_md2_jump_critical_post(model) && !gh_enemy202_hit_stun_0028ed28(enemy, &pc) &&
          word(p + 0x5b4) == 30 && word(p + 0x5b8) == 0x42b40000 &&
          !memcmp(&before, &init->random, sizeof(before)));
    gh_game_mt impact_rng = before;
    uint32_t impact_draw;
    for (unsigned i = 0; i < 3; i++)
      CHECK(!gh_game_mt_next_0030f348(&impact_rng, &impact_draw));
    take.phase = 9;
    CHECK(!gh_enemy202_impact_00271810(&take, enemy, &player->view, &pc) && take.phase == 10 &&
          take.impact.bank == 0x58 && take.impact.index == 0x12 && take.impact.heat_after_critical &&
          !gh_enemy202_impact_00271810(&take, enemy, &player->view, &pc) &&
          !memcmp(&impact_rng, &init->random, sizeof(impact_rng)));
    amp_front_probe probe = {e, 0};
    m->b.sound = amp_front_sound;
    m->b.sound_context = &probe;
    take.phase = 12;
    gh_enemy202_move move = {.stage = 8, .damage = take, .player_aux_698_known = 1};
    gh_game_mt expected = impact_rng;
    uint32_t draw;
    CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, enemy, &player->view, elf, elf_size);
    if (status != GH_ACTOR_MOTION_CALLEE || move.frontier != 0x2cba48)
      fprintf(stderr, "MD2_JUMP_BIND mirror%u status%u pc%X phase%u\n", mirror, status, move.frontier,
              move.state1_phase);
    CHECK(!gh_enemy_md2_jump_critical_post(model));
    CHECK(status == GH_ACTOR_MOTION_CALLEE && move.frontier == 0x2cba48 && probe.calls == 1 &&
          move.pending_ai_pc == 0x254450 && m->motion.offset == word(resource.bytes + 0xa68) &&
          m->sequence_offset == word(resource.bytes + 0xa6c) && m->original_call.complete &&
          m->original_call.release_previous && !m->original_call.start_frame_bits && m->blend_frames == 3 &&
          m->flags == 2u * (draw & 1u) && !memcmp(&expected, &init->random, sizeof(expected)) &&
          word(p + 0x17ac) == 148 && word(p + 0x17b4) == 6 && (word(p + 0x548) >> 16) == 142);
    CHECK(!check_r103_md2_jump_voice(&move, enemy, player, disc, elf, elf_size));
  }
  memcpy(p, saved, n);
  *m = saved_motion;
  e->resource = resource;
  init->random = saved_rng;
  memcpy(body->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  *source = previous;
  memcpy(player->view.bytes, player_raw, sizeof(player_raw));
  for (unsigned i = 0; i < model->part_count; ++i)
    memcpy(model->parts[i].bytes, parts + i * 0x220u, 0x220);
  free(parts);
  free(sample);
  free(saved);
  puts(
      "PASS native MD2 19phase3 998 both mirrors: original Square3->6/148->142, 20DA18 noMT, 0801v1->254450/A68 exact mirror draw, 12 pre and paid-ledger refusals");
  return 0;
}
