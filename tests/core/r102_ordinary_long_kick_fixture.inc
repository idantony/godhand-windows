/* Exercise the ordinary R102 branch, not the old stamp2 gate shortcut.
 * The factory receives a separate stamp19 request; published entries are never edited. */
static gh_actor_motion_status r102_long_kick_sample_sound(void *context,
                                                          const gh_motion_sound_request *request,
                                                          uint32_t *handle, uint32_t *pc)
{
  const gh_actor_motion *m = context;
  CHECK(request == &m->pending_sound && request->sequence_owner == m && request->model == m->b.model);
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static int check_r102_ordinary_stamp19_long_kick(const gh_enemy_actor_bindings *bindings,
                                                 const gh_enemy_request *template_request)
{
  gh_enemy_actor *enemy = calloc(1, sizeof(*enemy));
  CHECK(enemy);
  /* Original R102 EMS row17 identifies stamp19: MD2 appearance3,
   * runtime flags0 (the EMS80000000 scheduling bit is not a request flag).
   * Do not carry the unrelated stamp2 gate appearance5 into203918. */
  gh_enemy_request request = {.object_kind = 0x202,
                              .dependency_kind = 0x20a,
                              .entry_number = 19,
                              .appearance = 3,
                              .flags = 0,
                              .dependency_flags = 0,
                              .position_xyz = {0x41770e6cu, 0x3da7a420u, 0xc2ab6895u},
                              .yaw_bits = 0xbc89b258u};
  CHECK(template_request->object_kind == request.object_kind &&
        template_request->dependency_kind == request.dependency_kind);
  gh_game_title_player *actor = NULL;
  CHECK(!gh_enemy_actor_enter_002905d0(enemy, bindings, &request, 0, 0, &actor) &&
        actor == &enemy->entry.object);
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = m->b.model;
  uint8_t *p = actor->view.bytes;
  const size_t n = actor->view.size;
  const gh_object_view resource = enemy->entry.resource;
  const gh_actor_motion original = *m;
  const gh_actor_model original_model = *model;
  const gh_game_mt random = bindings->entry.init->random;
  uint8_t *saved = malloc(n), *sampled = malloc(n), *parts = malloc(model->part_count * 0x220u);
  gh_hitarea_object *give = &enemy->hitareas.units[4];
  uint8_t *packet = malloc(give->size);
  CHECK(saved && sampled && parts && packet && bindings->entry.work->room == 0x102 &&
        request.object_kind == 0x202 && request.dependency_kind == 0x20a && !request.dependency_flags);
  memcpy(saved, p, n);
  memcpy(packet, give->bytes, give->size);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + 0x220 * i, model->parts[i].bytes, 0x220);
  for (unsigned frame = 36; frame <= 45; frame++) {
    memcpy(p, saved, n);
    *m = original;
    *model = original_model;
    enemy->entry.resource = resource;
    for (unsigned i = 0; i < model->part_count; i++)
      memcpy(model->parts[i].bytes, parts + 0x220 * i, 0x220);
    memcpy(p + 0x2f4, &(uint32_t){0x1500}, 4);
    p[0x17c3] = 0;
    memcpy(p + 0x618, &(float){6}, 4);
    memset(p + 0x760, 0, 4);
    m->b.sound = r102_long_kick_sample_sound;
    m->b.sound_context = m;
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0;
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x930),
                                                         word(resource.bytes + 0x934), 0, 10, 0, 1) &&
          !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
    p[0x2f6] = 1;
    const float cursor = (float)frame;
    memcpy(p + 0x430, &cursor, 4);
    memcpy(p + 0x444, &(float){1}, 4);
    memcpy(p + 0x3a8, &(float){1}, 4);
    int ended = 0;
    CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
          m->motion.frames == 105 && m->sequence_time == cursor);
    CHECK((word(p + 0x3ac) & 0xffffu) == (frame == 36 ? 0x900u : frame == 45 ? 0x100u : 0x901u));
    float advanced;
    memcpy(&advanced, p + 0x430, 4);
    CHECK(advanced == cursor + 1);
    memcpy(p + 0x1870, &(uint32_t){12}, 4);
    memcpy(p + 0x1874, &(uint32_t){15}, 4);
    memcpy(p + 0x1878, &(uint32_t){0x37}, 4);
    memcpy(p + 0x187c, &(uint32_t){UINT32_MAX}, 4);
    memset(p + 0x1880, 0, 4);
    memcpy(p + 0x114, &(float){1}, 4);
    memcpy(p + 0x76c, &(float){1}, 4);
    memset(p + 0x16ec, 0, 4);
    memcpy(sampled, p, n);
    const gh_actor_motion active = *m;
    gh_enemy202_move area = {
        .enemy = enemy,
        .pending_ai_pc = 0x21a538,
        .runtime = {&enemy->entry, &enemy->b, &enemy->nodes, &enemy->hitareas, m, &enemy->timers}};
    if (frame == 36) {
      memcpy(give->bytes, packet, give->size);
      CHECK(!gh_enemy_attack_area_00260b30(&area) && !memcmp(give->bytes, packet, give->size));
    } else if (frame == 45) {
      memcpy(give->bytes, packet, give->size);
      CHECK(!gh_enemy_attack_area_00260b30(&area) && !memcmp(give->bytes, packet, give->size));
    } else {
      for (unsigned bad = 0; bad < 6; bad++) {
        memcpy(p, sampled, n);
        *m = active;
        enemy->entry.resource = resource;
        memcpy(give->bytes, packet, give->size);
        if (bad == 0)
          m->original_call.candidate_offset += 4;
        if (bad == 1)
          m->original_call.release_previous = 0;
        if (bad == 2)
          enemy->entry.resource.source.generation++;
        if (bad == 3)
          memcpy(p + 0x6ec, &(uint32_t){1}, 4);
        if (bad == 4)
          m->b.borrowed_resource_handle = 1;
        if (bad == 5) {
          m->sequence_time = 36;
          memcpy(p + 0x41c, &m->sequence_time, 4);
        }
        CHECK(gh_enemy_attack_area_00260b30(&area) && area.frontier == 0x260b30 &&
              !memcmp(give->bytes, packet, give->size) &&
              !memcmp(&random, &bindings->entry.init->random, sizeof(random)));
      }
      memcpy(p, sampled, n);
      *m = active;
      enemy->entry.resource = resource;
      CHECK(!gh_enemy_attack_area_00260b30(&area) && word(give->bytes + 0x4c) == 15 &&
            (word(give->bytes + 0x44) >> 16) == 0x37 &&
            !memcmp(&random, &bindings->entry.init->random, sizeof(random)));
    }
  }
  memcpy(p, saved, n);
  *m = original;
  *model = original_model;
  enemy->entry.resource = resource;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + 0x220 * i, 0x220);
  memcpy(give->bytes, packet, give->size);
  free(packet);
  free(parts);
  free(sampled);
  free(saved);
  CHECK(!gh_enemy_actor_shutdown_native(enemy));
  free(enemy);
  puts(
      "PASS R102 ordinary stamp19 own930/934: real frames37..44 SEQ901 Give15/37, 36/45 no Give, six provenance/sample refusals per active frame, unchanged MT");
  return 0;
}
