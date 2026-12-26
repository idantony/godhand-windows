/* Real own-resource 232FA0 C1: quiet endpoints of the original SEQ100 window.
 * No fabricated masks, paid receipt, or imported asset bytes. */
static int check_r103_md2_forward45_square(gh_enemy_actor *enemy, gh_game_title_player *player)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_game_init_state *init = e->b.init;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = m->b.model;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  uint8_t *p = e->object.view.bytes;
  const gh_object_view resource = e->resource;
  const gh_actor_motion original = *m;
  const gh_actor_model original_model = *model;
  const gh_game_mt random = init->random;
  const unsigned published = e->published;
  const uint8_t old538 = init->enemies[0x538];
  uint8_t *saved = malloc(e->object.view.size), *ready = malloc(e->object.view.size);
  uint8_t *parts = malloc(model->part_count * 0x220u), player_raw[GH_TITLE_PLAYER_BYTES];
  uint8_t packet[0x64], heat[sizeof(init->heat)];
  uint32_t pc = 0;
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index],
                       *old_source = *source;
  CHECK(saved && ready && parts && resource.file_extent > 0x8fc);
  memcpy(saved, p, e->object.view.size);
  memcpy(player_raw, player->view.bytes, sizeof(player_raw));
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + 0x220 * i, model->parts[i].bytes, 0x220);
  for (unsigned mirror = 0; mirror < 2; mirror++)
    for (unsigned endpoint = 0; endpoint < 2; endpoint++)
      for (unsigned boundary = 0; boundary < 2; boundary++) {
        memcpy(p, saved, e->object.view.size);
        *m = original;
        *model = original_model;
        e->resource = resource;
        e->published = published;
        memcpy(player->view.bytes, player_raw, sizeof(player_raw));
        memcpy(player->view.bytes + 0x5e8, &(uint32_t){0}, 4);
        memcpy(p + 0x2f4, &(uint32_t){0x4500}, 4);
        p[0x17c3] = (uint8_t)mirror;
        memcpy(p + 0x618, &(float){6}, 4);
        memset(p + 0x760, 0, 4);
        m->b.effect = r103_md2_release;
        m->b.context = e->b.effects;
        gh_actor_motion_call bind = {0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x8f0),
                                                             word(resource.bytes + 0x8f4), 0, 10,
                                                             (uint16_t)(2 * mirror), 1) &&
              !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
        p[0x2f6] = 1;
        const float sample = endpoint ? 22 : 17;
        memcpy(p + 0x430, &sample, 4);
        memcpy(p + 0x444, &(float){1}, 4);
        memcpy(p + 0x3a8, &(float){1}, 4);
        int ended = 0;
        CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
              m->motion.frames == 51 && m->sequence_time == sample &&
              (word(p + 0x3ac) & 0xffffu) == (endpoint ? 0x901u : 0x900u));
        const unsigned hp = boundary ? 6 : 1;
        memcpy(p + 0x548, &(uint32_t){(hp << 16) | 148}, 4);
        memset(p + 0x54c, 0, 4);
        memset(p + 0x17a4, 0, 16);
        memset(p + 0x17b4, 0, 4);
        memset(p + 0x17ca, 0, 6);
        memset(p + 0x1734, 0, 4);
        memset(p + 0x1740, 0, 4);
        memset(p + 0x6ec, 0, 4);
        memset(p + 0x5b4, 0, 8);
        memcpy(p + 0x16d0, &(uint32_t){0x04200002}, 4);
        memcpy(p + 0x16d4, &(uint32_t){0x08000400}, 4);
        p[0x17b9] = p[0x17ba] = p[0x17bc] = 0;
        p[0x17bb] = p[0x17bd] = 1;
        memcpy(body->bytes, packet, sizeof(packet));
        memset(body->bytes + 0x40, 0, 4);
        memcpy(body->bytes + 0x44, &(uint16_t){100}, 2);
        memcpy(body->bytes + 0x46, &(uint16_t){7}, 2);
        memcpy(body->bytes + 0x4c, &(uint32_t){3}, 4);
        memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
        *source = &player->view;
        memcpy(ready, p, e->object.view.size);
        const gh_actor_motion bound = *m;
        /* Corrupt independent provenance fields before the debit; never weaken a CHECK. */
        for (unsigned bad = 0; bad < 5; bad++) {
          memcpy(p, ready, e->object.view.size);
          *m = bound;
          e->resource = resource;
          e->published = published;
          memcpy(init->heat, heat, sizeof(heat));
          init->random = random;
          if (bad == 0)
            e->published = 0;
          if (bad == 1)
            e->resource.source.generation++;
          if (bad == 2)
            m->original_call.release_previous = 0;
          if (bad == 3)
            m->original_call.complete = 0;
          if (bad == 4)
            m->b.borrowed_resource_handle = 1;
          gh_enemy202_hit_call denied = {0};
          CHECK(gh_enemy202_hit_0020a178(&denied, enemy, &player->view, 1, &pc) && !denied.phase &&
                !denied.reacted && (word(p + 0x548) >> 16) == hp && !word(p + 0x17b4) &&
                !(word(p + 0x17ca) & 0xffffu) && !memcmp(init->heat, heat, sizeof(heat)) &&
                !memcmp(&init->random, &random, sizeof(random)));
        }
        memcpy(p, ready, e->object.view.size);
        *m = bound;
        e->resource = resource;
        e->published = published;
        memset(init->heat, 0, sizeof(heat));
        memcpy(init->heat, &(float){100}, 4);
        init->random = random;
        gh_enemy202_hit_call hit = {0};
        CHECK(!gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) && hit.phase == 5 &&
              hit.reacted && !hit.effect && word(p + 0x2f4) == 2 && !(word(p + 0x548) >> 16) &&
              word(p + 0x17ac) == hp && word(p + 0x17b4) == 6 && word(p + 0x17a4) == 6 &&
              word(p + 0x17a8) == 6 && (word(p + 0x17ca) & 0xffffu) == 10 &&
              word(p + 0x54c) == 0x40400000 &&
              gh_enemy_r103_md2_forward45_square_critical(enemy, &player->view) &&
              !memcmp(m, &bound, sizeof(bound)) && !memcmp(&init->random, &random, sizeof(random)));
        /* A saturated debit is not a license to invent a previous HP or power. */
        memcpy(p + 0x17ac, &(uint32_t){7}, 4);
        CHECK(!gh_enemy_r103_md2_forward45_square_critical(enemy, &player->view));
        memcpy(p + 0x17ac, &hp, 4);
        memcpy(p + 0x17b4, &(uint32_t){3}, 4);
        CHECK(!gh_enemy_r103_md2_forward45_square_critical(enemy, &player->view));
        memcpy(p + 0x17b4, &(uint32_t){6}, 4);
        CHECK(!gh_enemy202_hit_stun_0028ed28(enemy, &pc) && word(p + 0x5b4) == 30 &&
              word(p + 0x5b8) == 0x42b40000 && !memcmp(&init->random, &random, sizeof(random)));
        gh_game_mt expected = random;
        uint32_t draw = 0;
        for (unsigned i = 0; i < 3; i++)
          CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
        init->enemies[0x538] = 0;
        hit.phase = 9;
        CHECK(!gh_enemy202_impact_00271810(&hit, enemy, &player->view, &pc) && hit.phase == 10 &&
              hit.impact.bank == 0x58 && hit.impact.index == 0x12 && hit.impact.heat_after_critical &&
              !memcmp(&init->random, &expected, sizeof(expected)));
        CHECK(!gh_enemy202_impact_00271810(&hit, enemy, &player->view, &pc) &&
              !memcmp(&init->random, &expected, sizeof(expected)));
      }
  *source = old_source;
  memcpy(body->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  memcpy(player->view.bytes, player_raw, sizeof(player_raw));
  memcpy(p, saved, e->object.view.size);
  *m = original;
  *model = original_model;
  e->resource = resource;
  e->published = published;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + 0x220 * i, 0x220);
  init->random = random;
  init->enemies[0x538] = old538;
  free(parts);
  free(ready);
  free(saved);
  puts(
      "PASS R103 own8F0 mirrors/endpoints Square3->6 saturated HP1/6, provenance refusals, stun and critical impact");
  return 0;
}
