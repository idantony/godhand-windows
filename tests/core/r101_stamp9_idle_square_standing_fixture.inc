/* Actual R101 EMS stamp9/native MD0; published real Sphere Give/Take.
 * Transport probes below accept original SEQ calls, never fake a C1 or mask. */
static void check_r101_stamp9_idle_square_standing(gh_enemy_actor *enemy, gh_game_title_player *actor,
                                                   gh_game_title_player *player, const uint8_t *elf,
                                                   size_t elf_bytes)
{
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = m->b.model;
  gh_game_init_state *init = entry->b.init;
  const gh_actor_motion original = *m;
  const gh_actor_model saved_model = *model;
  const gh_object_view resource = entry->resource;
  const unsigned published = entry->published;
  const gh_game_mt random = init->random;
  const gh_game_title_player saved_player = *player;
  uint8_t *p = actor->view.bytes, *saved = malloc(actor->view.size),
          *parts = malloc(model->part_count * 0x220u);
  uint8_t player_bytes[GH_TITLE_PLAYER_BYTES], heat[sizeof(init->heat)];
  C(saved && parts && entry->request.entry_number == 9 && entry->request.dependency_kind == 0x200 &&
    entry->request.dependency_flags == 1 && entry->request.appearance == 4 && !entry->request.flags);
  memcpy(saved, p, actor->view.size);
  memcpy(player_bytes, player->view.bytes, sizeof(player_bytes));
  memcpy(heat, init->heat, sizeof(heat));
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + 0x220 * i, model->parts[i].bytes, 0x220);
  const gh_hitarea_object original_take = enemy->hitareas.units[0];
  for (unsigned boundary = 0; boundary < 4; boundary++) {
    const unsigned initial = boundary >= 2, idle_row = initial ? 0x40c : 0x98;
    const unsigned idle_blend = initial ? 0 : 10, idle_action = initial ? 0 : 0x20000;
    memcpy(p, saved, actor->view.size);
    *m = original;
    *model = saved_model;
    entry->resource = resource;
    entry->published = published;
    for (unsigned i = 0; i < model->part_count; i++)
      memcpy(model->parts[i].bytes, parts + 0x220 * i, 0x220);
    C(!gh_title_player_construct_00107e40(player->view.bytes, GH_TITLE_PLAYER_BYTES, &player->view));
    /*107E40 constructs the virtual base but does not initialize the
     * gameplay kind or the factory's live position. Supply both fixture
     * inputs before the real collision/occlusion service reads PL00. */
    memcpy(player->view.bytes + 0x2fe, &(uint16_t){0x100}, 2);
    put(player->view.bytes + 0x2f4, 0x10b00);
    put(player->view.bytes + 0x5e8, 0);
    player->view.bytes[0x54a] = 100;
    float contact_position[4];
    memcpy(contact_position, actor->view.alias_f0, sizeof(contact_position));
    contact_position[2] += 1.0f;
    contact_position[3] = 1.0f;
    memcpy(player->view.alias_f0, contact_position, sizeof(contact_position));
    memcpy(player->view.bytes + 0x490, contact_position, sizeof(contact_position));
    memcpy(player->view.bytes + 0x630, contact_position, sizeof(contact_position));
    put(p + 0x2f4, idle_action);
    put(p + 0x16c4, 1);
    put(p + 0x16d0, initial ? 0x04208400 : 0x04000402);
    put(p + 0x16d4, 0x08000000);
    put(p + 0x560, 0x3e3);
    put(p + 0x6ec, 0);
    put(p + 0x17ac, 0);
    put(p + 0x17b4, 0);
    put(p + 0x54c, 0);
    put(p + 0x17cc, 0);
    p[0x17b9] = p[0x17ba] = p[0x17bc] = 2;
    p[0x17bb] = 1;
    p[0x17bd] = 2;
    p[0x17c3] = 0;
    const unsigned hp = (boundary & 1u) ? 3 : 1;
    put(p + 0x548, (hp << 16) | 322);
    memset(p + 0x17ca, 0, 2);
    memset(init->heat, 0, sizeof(heat));
    memcpy(init->heat, &(float){100}, 4);
    turn_release_probe release = {0};
    stamp9_6b_sound_probe sound = {0};
    m->b.effect = turn_release;
    m->b.context = &release;
    m->b.sound = stamp9_6b_record_sound;
    m->b.sound_context = &sound;
    gh_actor_motion_call idle = {0};
    uint32_t pc = 0;
    C(!gh_actor_motion_call_open_parameters_002a8578(&idle, m, &m->b, word(resource.bytes + idle_row),
                                                     word(resource.bytes + idle_row + 4), 0, idle_blend, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
    int ended = 0;
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
    gh_hitarea_object give[5] = {{0}}, take = {0};
    float matrices[2][16];
    gh_hitarea_frame_bindings lb = {0};
    uint32_t pause[2];
    publish_em27_strike(enemy, actor, NULL, &player->view, elf, elf_bytes, 3, give, &take, matrices, &lb,
                        pause);
    enemy->hitareas.units[0] = take;
    C(word(take.bytes + 0x4c) == 3 && (word(take.bytes + 0x44) >> 16) == 7 && word(take.bytes + 0x60) == 3);
    const gh_game_mt before = init->random;
    uint8_t *before_take = malloc(actor->view.size);
    uint8_t before_heat[sizeof(init->heat)];
    C(before_take);
    memcpy(before_take, p, actor->view.size);
    memcpy(before_heat, init->heat, sizeof(before_heat));
    const gh_actor_motion before_motion = *m;
    entry->published = 0;
    C(!gh_effect_registered_r101_em27_short_owner(model, &actor->view));
    gh_enemy202_hit_call denied = {0};
    /* The original Take prefix commits Heat and28FB88 before phase3
     * rejects the missing native owner. Do not require a fictitious
     * rollback at phase0; do require no reaction, selection or MT. */
    C(gh_enemy202_hit_0020a178(&denied, enemy, &player->view, 1, &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
      pc == 0x20a7e0 && denied.phase == 3 && !denied.reacted && word(p + 0x2f4) == idle_action &&
      !(word(p + 0x548) >> 16) && word(p + 0x17ac) == hp && word(p + 0x17b4) == 3 &&
      !memcmp(&before, &init->random, sizeof(before)) && !memcmp(m, &before_motion, sizeof(before_motion)));
    /* Each exclusion starts from the same actual published collision.
     * Restore the committed prefix, including Heat, before another Take. */
    memcpy(p, before_take, actor->view.size);
    memcpy(init->heat, before_heat, sizeof(before_heat));
    *m = before_motion;
    init->random = before;
    entry->published = published;
    const gh_title_player_view *source = NULL;
    C(!gh_hitarea_object_last_hit_actor(&take, &source) && source == &player->view);
    gh_title_player_view foreign = player->view;
    init->hitarea_native->last_hit_actors[take.index] = &foreign;
    denied = (gh_enemy202_hit_call){0};
    C(gh_enemy202_hit_0020a178(&denied, enemy, &player->view, 1, &pc) && !denied.phase &&
      (word(p + 0x548) >> 16) == hp && !memcmp(&before, &init->random, sizeof(before)));
    init->hitarea_native->last_hit_actors[take.index] = &player->view;
    memcpy(p, before_take, actor->view.size);
    memcpy(init->heat, before_heat, sizeof(before_heat));
    *m = before_motion;
    init->random = before;
    if (initial) {
      C(m->motion.frames == 91 && m->motion.flags == 1 && !word(p + 0x3ac));
      /* The real collision cannot authorize a different owned C1 or sample. */
      for (unsigned bad = 0; bad < 2; bad++) {
        if (!bad)
          ++m->original_call.candidate_offset;
        else
          ++m->motion.offset;
        gh_enemy202_hit_call altered = {0};
        C(gh_enemy202_hit_0020a178(&altered, enemy, &player->view, 1, &pc) && !altered.reacted &&
          word(p + 0x2f4) != 2 && !memcmp(&before, &init->random, sizeof(before)));
        memcpy(p, before_take, actor->view.size);
        memcpy(init->heat, before_heat, sizeof(before_heat));
        *m = before_motion;
        init->random = before;
      }
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) && hit.phase == 5 && hit.reacted &&
      !hit.effect && word(p + 0x2f4) == 2 && !(word(p + 0x548) >> 16) && word(p + 0x17ac) == hp &&
      word(p + 0x17b4) == 3 && m->motion.offset == word(resource.bytes + idle_row) &&
      m->sequence_offset == word(resource.bytes + idle_row + 4) && !memcmp(&before, &init->random, sizeof(before)));
    const gh_actor_motion paid = *m;
    for (unsigned row = 0x338; row <= 0x340; row += 8) {
      *m = paid;
      put(p + 0x2f4, 2);
      put(p + 0x3ac, 0);
      p[0x17c3] = 0;
      gh_actor_motion_call death = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&death, m, &m->b, word(resource.bytes + row),
                                                       word(resource.bytes + row + 4), 0, 5, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&death) && death.complete);
      put(p + 0x2f4, 0x10002);
      /*25EC50 loads434,25EC60 ORs8 and25EC68 stores434.
       *3AC is the SEQ interval mask and must not be fabricated here. */
      memcpy(p + 0x434, &(uint16_t){8}, 2);
      put(p + 0x54c, 0x40400000);
      const gh_actor_motion bound = *m;
      memcpy(before_take, p, actor->view.size);
      entry->published = 0;
      C(gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
      entry->published = published;
      memcpy(p, before_take, actor->view.size);
      *m = bound;
      gh_actor_model alien = *model;
      m->b.model = &alien;
      C(gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
      memcpy(p, before_take, actor->view.size);
      *m = bound;
      C(!memcmp(&before, &init->random, sizeof(before)));
      for (unsigned frame = 0; frame < 2; frame++) {
        C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
          m->motion.offset == word(resource.bytes + row) &&
          m->sequence_offset == word(resource.bytes + row + 4) && m->sequence_time == (float)frame &&
          m->original_call.complete && m->original_call.release_previous &&
          m->original_call.blend_frames == 5 && !memcmp(&before, &init->random, sizeof(before)));
      }
    }
    free(before_take);
    enemy->hitareas.units[0] = original_take;
    C(!gh_hitarea_shapes_abort_object(give, &pc) && !gh_hitarea_shapes_abort_object(&take, &pc) &&
      !gh_hitarea_object_release_empty_001fe278(give, &pc) &&
      !gh_hitarea_object_release_empty_001fe278(&take, &pc));
  }
  memcpy(p, saved, actor->view.size);
  *m = original;
  *model = saved_model;
  entry->resource = resource;
  entry->published = published;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + 0x220 * i, 0x220);
  memcpy(player->view.bytes, player_bytes, sizeof(player_bytes));
  *player = saved_player;
  memcpy(init->heat, heat, sizeof(heat));
  init->random = random;
  enemy->hitareas.units[0] = original_take;
  free(parts);
  free(saved);
  puts(
      "PASS R101 actual stamp9 idle98 and authored wait40C C1, altered-motion refusals, real published Square3 HP1/3->0,338/340 original first two Steps, foreign-source/unpublished/model refusals; no claim full fade/drop or pickup");
}
