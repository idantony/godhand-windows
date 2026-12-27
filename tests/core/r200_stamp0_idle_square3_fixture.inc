/* Same full R200 SetEm stamp0/201/21A fixture; real PL00 Give producer,
 * collision pairs and HitArea ledger before20A178 ->28FB88/20A5DC. */
static void verify_r200_stamp0_idle_square3(gh_enemy_ems_live *live, const gh_enemy_actor_bindings *b,
                                            const uint8_t *elf, size_t elfbytes)
{
  gh_enemy_actor *enemy = live->enemy202;
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_model *model = live->model;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_game_init_state *init = e->b.init;
  uint8_t *p = e->object.view.bytes;
  C(live->actor == &e->object && e->request.entry_number == 0 && e->request.object_kind == 0x201 &&
    e->request.dependency_kind == 0x21a && gh_enemy_entry_model_has_registered_resource(model) &&
    model == &e->initialize.model.model && (word(p + 0x548) & 65535u) == 96 &&
    (word(p + 0x548) >> 16) == 96);
  const size_t n = e->object.view.size;
  uint8_t *saved = malloc(n), *base = malloc(n), *parts = malloc(model->part_count * 0x220);
  C(saved && base && parts);
  memcpy(saved, p, n);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + i * 0x220, model->parts[i].bytes, 0x220);
  const gh_actor_motion original = *m;
  const gh_actor_motion *old_owner = model->motion_owner;
  const gh_motion_ik_globals *old_blend = model->blend_globals;
  const gh_object_view resource = e->resource;
  uint8_t heat[24];
  memcpy(heat, init->heat, 24);
  init->heat[0x10] = 0;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  uint8_t packet[0x70];
  C(body->size <= sizeof(packet));
  memcpy(packet, body->bytes, body->size);
  gh_title_player_view *old_source = init->hitarea_native->last_hit_actors[body->index];
  const uint8_t *node, *center;
  gh_collision_pair_shape shape;
  C(!gh_hitarea_node_at(body, 0, &node, &shape) && !gh_collision_pair_shape_position(&shape, &center));
  uint8_t shape_saved[GH_COLLISION_RECORD_BYTES];
  memcpy(shape_saved, shape.record, sizeof(shape_saved));
  float matrix[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
  memcpy(matrix + 12, center, 12);
  gh_game_title_player player = {0};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  put(raw + 0x2fc, 0x01000000);
  put(raw + 0x548, 0x00640064);
  put(raw + 0x2f4, 0x00010b00);
  put(raw + 0x5e8, 0);
  put(raw + 0x5a8, 0x3f800000);
  put(raw + 0x1610, 0x3f800000);
  raw[0x3ac] = 2;
  memcpy(raw + 0x80, matrix, 64);
  memcpy(player.view.alias_f0, matrix + 12, 12);
  put(raw + 0x250, word(raw + 0x250) & ~0x8000u);
  put(p + 0x250, word(p + 0x250) & ~0x8000u);
  const size_t params = 0x3bc7d0 - 0xff000;
  C(params + 20 <= elfbytes && word(elf + params) == 3);
  for (unsigned i = 0; i < 2; i++) {
    put(raw + 0x1660 + 4 * i, 1);
    put(raw + 0x1668 + 4 * i, word(elf + params));
    put(raw + 0x1670 + 4 * i, 7);
    put(raw + 0x1678 + 4 * i, 0);
    memcpy(raw + 0x1680 + 2 * i, &(uint16_t){100}, 2);
  }
  gh_hitarea_object give[5];
  uint32_t pc = 0;
  int created, index;
  /* Match107F58's real Give group/mode and shape VTs. Group2 is a
   * receiver and spheres cannot satisfy10A438's four-cylinder/one-box contract. */
  static const uint32_t radius[4] = {0x3f800000, 0x3f000000, 0x3f000000, 0x40a00000};
  static const uint32_t height[4] = {0x3f800000, 0x3e4ccccd, 0x3e4ccccd, 0x3e99999a};
  static const uint32_t offset[5][3] = {{0, 0x3f000000, 0},
                                        {0, 0x3fa66666, 0x3e4ccccd},
                                        {0, 0x3f4ccccd, 0x3e4ccccd},
                                        {0, 0x3f800000, 0xbe4ccccd},
                                        {0, 0x3fa66666, 0}};
  static const uint32_t rotation[5][3] = {
      {0, 0, 0}, {0x3fc90fdb, 0, 0}, {0x3fc90fdb, 0, 0}, {0xbfc90fdb, 0, 0}, {0, 0, 0}};
  for (unsigned i = 0; i < 5; i++) {
    C(!gh_hitarea_object_create_001fe0e8(init, &player.view, 0, give + i, &created, &pc) && created);
    if (i < 4)
      C(!gh_hitarea_add_cylinder_001fdc00(give + i, &b->shapes, (const uint8_t *)matrix, offset[i],
                                          rotation[i], radius[i], height[i], &index, &pc));
    else {
      const uint32_t size[3] = {0x3f800000, 0x3f000000, 0x3f800000};
      C(!gh_hitarea_add_box_001fd9d8(give + i, &b->shapes, (const uint8_t *)matrix, offset[i], rotation[i],
                                     size, &index, &pc));
    }
    put(raw + 0x5b4 + i * 8, (uint32_t)index);
    C(give[i].group == 1 && !gh_hitarea_object_set_active_001fd668(give + i, 0, &pc));
  }
  /* REL1578 really assigns3D9 to stamp0. Only current HP is reduced,
  * preserving the authored96 maximum and the original empty Take ledger. */
  put(p + 0x2f4, 0x00010100);
  put(p + 0x548, 0x00010060);
  put(p + 0x560, 0x3d9);
  put(p + 0x16d0, 0x04008400);
  put(p + 0x16d4, 0);
  put(p + 0x54c, 0);
  put(p + 0x17ac, 0);
  put(p + 0x17b4, 0);
  p[0x17c3] = 0;
  C(p[0x17b9] == 1 && !p[0x17ba] && p[0x17bb] == 1 && !p[0x17bc] && p[0x17bd] == 1);
  gh_actor_motion_call idle = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle, m, &m->b, word(resource.bytes + 0x10a8),
                                                   word(resource.bytes + 0x10ac), 0, 0, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
  put(p + 0x430, 0x40800000);
  put(p + 0x3a8, 0x3f800000);
  put(p + 0x444, 0x3f800000);
  int ended = 0;
  C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
    m->motion.frames == 121 && !(word(p + 0x3ac) & 65535u));
  uint32_t pause[2];
  C(!gh_hitarea_pause_words_from_elf(elf, elfbytes, pause));
  gh_hitarea_frame ledger = {0};
  const gh_hitarea_frame_bindings lb = {.tables = b->actors,
                                        .boot_elf = elf,
                                        .boot_elf_size = elfbytes,
                                        .current_player = &player.view,
                                        .player_pause_words = pause};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init, e->b.work, 1, GH_STATIC_BINARY32_REFERENCE, &ledger, &lb,
                                            &pc) &&
    !gh_hitarea_object_set_active_001fd668(body, 1, &pc) &&
    !gh_player_attack_hitarea_0010a438(&player.view, give, &pc) &&
    !gh_collision_pairs_step_002b9d58(b->shapes.pairs, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    !gh_hitarea_frame_resume_bound_001fdfd8(init, e->b.work, 1, GH_STATIC_BINARY32_REFERENCE, &ledger, &lb,
                                            &pc));
  const gh_title_player_view *source = NULL;
  C(!gh_hitarea_object_last_hit_actor(body, &source) && source == &player.view &&
    word(body->bytes + 0x4c) == 3 && (word(body->bytes + 0x44) & 65535u) == 100 &&
    (word(body->bytes + 0x44) >> 16) == 7 && word(body->bytes + 0x60) == 3);
  const gh_actor_motion issued = *m;
  const gh_game_mt random = init->random;
  memcpy(base, p, n);
  for (unsigned bad = 1; bad <= 8; bad++) {
    memcpy(p, base, n);
    *m = issued;
    e->resource = resource;
    if (bad <= 5) {
      const unsigned offsets[5] = {0x17b9, 0x17ba, 0x17bb, 0x17bc, 0x17bd};
      p[offsets[bad - 1]] ^= 1;
    }
    if (bad == 6)
      m->b.resource_bytes--;
    if (bad == 7)
      m->original_call.candidate_offset += 4;
    if (bad == 8)
      m->original_call.release_previous = 0;
    uint8_t *before = malloc(n);
    C(before);
    memcpy(before, p, n);
    uint8_t before_heat[24];
    memcpy(before_heat, init->heat, 24);
    gh_enemy202_hit_call wrong = {0};
    C(gh_enemy202_hit_0020a178(&wrong, enemy, &player.view, 1, &pc) && pc == 0x20a178 && !wrong.phase &&
      !memcmp(before, p, n) && !memcmp(before_heat, init->heat, 24) &&
      !memcmp(&random, &init->random, sizeof(random)));
    free(before);
  }
  memcpy(p, base, n);
  *m = issued;
  e->resource = resource;
  gh_enemy202_hit_call hit = {0};
  C(!gh_enemy202_hit_0020a178(&hit, enemy, &player.view, 1, &pc) && !pc && hit.phase == 5 && hit.reacted &&
    word(p + 0x2f4) == 2 && (word(p + 0x548) & 65535u) == 96 && !(word(p + 0x548) >> 16) &&
    word(p + 0x17ac) == 1 && word(p + 0x17b4) == 3 && !memcmp(&random, &init->random, sizeof(random)));
  memcpy(base, p, n);
  uint8_t after_heat[24];
  memcpy(after_heat, init->heat, 24);
  C(!gh_enemy202_hit_0020a178(&hit, enemy, &player.view, 1, &pc) && !memcmp(base, p, n) &&
    !memcmp(after_heat, init->heat, 24) && !memcmp(&random, &init->random, sizeof(random)));
  for (unsigned i = 0; i < 5; i++)
    C(!gh_hitarea_shapes_abort_object(give + i, &pc) &&
      !gh_hitarea_object_release_empty_001fe278(give + i, &pc));
  memcpy(p, saved, n);
  *m = original;
  e->resource = resource;
  model->motion_owner = old_owner;
  model->blend_globals = old_blend;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + i * 0x220, 0x220);
  memcpy(shape.record, shape_saved, sizeof(shape_saved));
  memcpy(body->bytes, packet, body->size);
  init->hitarea_native->last_hit_actors[body->index] = old_source;
  memcpy(init->heat, heat, 24);
  init->random = random;
  free(parts);
  free(base);
  free(saved);
  puts(
      "PASS real R200 stamp0/21A max96 HP1 idle10A8 native PL00 Square3 collision Take; selectors/resource/C1 refusals and one debit");
}
