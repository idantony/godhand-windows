/* The actual stamp5 ordinary death observations: 830 phase3 with
 * SEQ0 and the8CC early8800 interval. Bit8000 alone never doubles damage. */
static int check_r103_md2_stamp5_ordinary_receipts(gh_enemy_actor *enemy, gh_game_title_player *player)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_game_init_state *init = e->b.init;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = &e->initialize.model.model;
  gh_hitarea_object *area = &enemy->hitareas.units[0];
  uint8_t *p = e->object.view.bytes;
  const size_t n = e->object.view.size;
  const gh_actor_motion old = *m;
  const gh_actor_model saved_model = *model;
  const gh_object_view resource = e->resource;
  const gh_game_mt random = init->random;
  uint8_t *saved = malloc(n), *sample = malloc(n), *parts = malloc(model->part_count * 0x220u);
  uint8_t packet[0x64], heat[sizeof(init->heat)], pl[GH_TITLE_PLAYER_BYTES];
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[area->index],
                       *prior_source = *source;
  CHECK(saved && sample && parts && e->request.entry_number == 5 && e->request.object_kind == 0x204 &&
        e->request.dependency_kind == 0x20a && e->initialize.model.occurrence == 2 &&
        gh_enemy_entry_model_has_registered_resource(model));
  memcpy(saved, p, n);
  memcpy(packet, area->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  memcpy(pl, player->view.bytes, sizeof(pl));
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + i * 0x220u, model->parts[i].bytes, 0x220);
  CHECK(word(resource.bytes + 0x830) == 0x321180 && word(resource.bytes + 0x834) == 0x323240 &&
        word(resource.bytes + 0x8cc) == 0x33e680 && word(resource.bytes + 0x8d0) == 0x340140);
  const uint8_t *seq = resource.bytes + word(resource.bytes + 0x8d0);
  const unsigned offset = word(seq + 0x10) & 0xffffu, count = word(seq + 0x12) & 0xffffu;
  CHECK(count == 5 && offset + count * 8u <= resource.file_extent - word(resource.bytes + 0x8d0) &&
        gh_actor_sequence_interval_mask(seq + offset, count, 5, 0) == 0x800 &&
        gh_actor_sequence_interval_mask(seq + offset, count, 6, 0) == 0x8800 &&
        gh_actor_sequence_interval_mask(seq + offset, count, 16, 0) == 0x8800 &&
        gh_actor_sequence_interval_mask(seq + offset, count, 17, 0) == 0x8900);
  for (unsigned attack = 0; attack < 2; attack++)
    for (unsigned edge = 0; edge < 2; edge++) {
      const unsigned row = attack ? 0x8cc : 0x830, before = edge ? 3 : 1;
      const float time = attack ? (edge ? 16.0f : 6.0f) : (float)edge;
      const unsigned mask = attack ? 0x8800u : 0u;
      memcpy(p, saved, n);
      *m = old;
      *model = saved_model;
      e->resource = resource;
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
      memcpy(p + 0x2f4, &(uint32_t){attack ? 0x1500 : 0x20000}, 4);
      p[0x17c3] = 0;
      memcpy(p + 0x16d0, &(uint32_t){attack ? 0x04200002 : 0x04000402}, 4);
      memcpy(p + 0x16d4, &(uint32_t){attack ? 0x08000400 : 0}, 4);
      m->b.effect = r103_md2_release;
      m->b.context = e->b.effects;
      m->b.sound = md2_early_death_sequence_sound;
      m->b.sound_context = model;
      gh_actor_motion_call bind = {0};
      uint32_t pc = 0;
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + row),
                                                           word(resource.bytes + row + 4), 0, 10, 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
      p[0x2f6] = attack ? 1 : 3;
      memcpy(p + 0x430, &time, 4);
      memcpy(p + 0x444, &(float){1}, 4);
      memcpy(p + 0x3a8, &(float){1}, 4);
      int ended = 0;
      CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
            m->motion.frames == (attack ? 61u : 79u) && m->sequence_time == time &&
            (word(p + 0x3ac) & 0xffffu) == mask);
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
      const gh_game_mt before_take = init->random;
      uint8_t before_heat[sizeof(heat)];
      memcpy(before_heat, init->heat, sizeof(heat));
      for (unsigned bad = 0; bad < 8; bad++) {
        memcpy(p, sample, n);
        *m = incoming;
        e->resource = resource;
        init->random = before_take;
        memcpy(init->heat, before_heat, sizeof(heat));
        *source = &player->view;
        if (!bad)
          m->original_call.release_previous = 0;
        if (bad == 1)
          e->resource.source.generation++;
        if (bad == 2)
          m->b.borrowed_resource_handle = 1;
        if (bad == 3)
          m->sequence_offset = m->original_call.candidate_offset =
              word(resource.bytes + (attack ? 0x834 : 0x8d0));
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
              word(p + 0x2f4) != 2 && !memcmp(&before_take, &init->random, sizeof(before_take)));
        memcpy(area->bytes + 0x60, &(uint32_t){3}, 4);
      }
      memcpy(p, sample, n);
      *m = incoming;
      e->resource = resource;
      init->random = before_take;
      memcpy(init->heat, before_heat, sizeof(heat));
      *source = &player->view;
      gh_enemy202_hit_call take = {0};
      CHECK(!gh_enemy202_hit_0020a178(&take, enemy, &player->view, 1, &pc) && take.reacted &&
            take.phase == 5 && word(p + 0x2f4) == 2 && !(word(p + 0x548) >> 16) &&
            word(p + 0x17ac) == before && word(p + 0x17b4) == 3 && gh_enemy_r103_md2_lethal_attack(enemy) &&
            !memcmp(&before_take, &init->random, sizeof(before_take)));
      /*1FDFD8 may consume the body record before25E8D4. The issued C1 and
   * saturated debit remain authoritative; do not re-require the old packet. */
      *source = NULL;
      memset(area->bytes + 0x44, 0, 4);
      memcpy(sample, p, n);
      CHECK(gh_enemy_r103_md2_lethal_attack(enemy));
      const gh_actor_motion lethal = *m;
      for (unsigned bad = 0; bad < 14; bad++) {
        memcpy(p, sample, n);
        *m = lethal;
        e->resource = resource;
        e->initialize.model.occurrence = 2;
        if (!bad)
          memset(p + 0x17ac, 0, 4);
        if (bad == 1)
          memcpy(p + 0x17ac, &(uint32_t){4}, 4);
        if (bad == 2)
          memcpy(p + 0x17b4, &(uint32_t){6}, 4);
        if (bad == 3)
          p[0x54a] = 1;
        if (bad == 4)
          e->resource.source.generation++;
        if (bad == 5)
          m->original_call.release_previous = 0;
        if (bad == 6)
          m->sequence_offset = m->original_call.candidate_offset =
              word(resource.bytes + (attack ? 0x834 : 0x8d0));
        if (bad == 7)
          m->b.borrowed_resource_handle = 1;
        if (bad == 8)
          p[0x17c3] = 1;
        if (bad == 9)
          m->sequence_time++;
        if (bad == 10)
          m->sequence_pending = 1;
        if (bad == 11)
          memcpy(p + 0x3ac, &(uint16_t){attack ? 0x8900 : 1}, 2);
        if (bad == 12)
          e->initialize.model.occurrence = 1;
        if (bad == 13)
          m->b.resource_bytes--;
        CHECK(!gh_enemy_r103_md2_lethal_attack(enemy) &&
              !memcmp(&before_take, &init->random, sizeof(before_take)));
      }
    }
  memcpy(p, saved, n);
  *m = old;
  *model = saved_model;
  e->resource = resource;
  e->initialize.model.occurrence = 2;
  memcpy(area->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  memcpy(player->view.bytes, pl, sizeof(pl));
  *source = prior_source;
  init->random = random;
  for (unsigned i = 0; i < saved_model.part_count; i++)
    memcpy(saved_model.parts[i].bytes, parts + i * 0x220u, 0x220);
  free(parts);
  free(sample);
  free(saved);
  puts(
      "PASS R103 stamp5 830/8CC real ordinary Square3 HP1/3->0; 8800 is not amplification, consumed packet retains C1 receipt; 32 Take and 56 retained refusals");
  return 0;
}
