/* This is the first real R804 EntryEm invocation, stopped immediately
 * before solid allocation. Never rewind an initialized actor or synthesize
 * a stage3 owner: the only retry below is the real completed stage4 call. */
static void check_r804_initial_solids(gh_enemy_actor *a, const gh_enemy_actor_bindings *bindings,
                                      const gh_enemy_request *request)
{
  gh_enemy_actor_bindings paused = *bindings;
  paused.default_heap = NULL;
  gh_game_title_player *returned = NULL;
  const gh_actor_motion_status entered =
      gh_enemy_actor_enter_002905d0(a, &paused, request, 0, 0, &returned);
  C(entered == GH_ACTOR_MOTION_UNSUPPORTED && !returned && a->bound && a->stage == 7 &&
    a->frontier == 0x1346f8 && !a->solids.stage && a->shadow.stage == 1);
  gh_enemy_entry *e = &a->entry;
  uint8_t *p = e->object.view.bytes;
  C(request->object_kind == 0x279 && request->dependency_kind == 0x279 && !request->entry_number &&
    request->appearance == 32 && request->flags == 0x40080000u && !request->dependency_flags &&
    e->b.work->room == 0x804 && e->published &&
    gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) &&
    e->initialize.model.model.ready && !e->initialize.model.occurrence &&
    e->initialize.model.model.root.bytes == p && e->resource.kind == 0x279 &&
    late_word(p + 0x564) == 0x279 && late_word(p + 0x1648) == 0x279);
  const uint32_t flags = late_word(p + 0x16d0);
  C(!(flags & 0x200u)); /* No test writes to this permit, before or after EntryEm. */
  const gh_game_mt before = e->b.init->random;
  const uint8_t counter = e->b.init->enemies[0x53f];
  const size_t used = gh_heap_used(bindings->default_heap);
  const unsigned units = bindings->solids->unit_count;
  C(gh_enemy_solids_initialize_00204b4c(&a->solids, &a->shadow, NULL, bindings->default_heap) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    a->solids.frontier == 0x1346f8 && !a->solids.stage &&
    !memcmp(&before, &e->b.init->random, sizeof(before)) && e->b.init->enemies[0x53f] == counter &&
    gh_heap_used(bindings->default_heap) == used && bindings->solids->unit_count == units &&
    late_word(p + 0x16d0) == flags);
  C(gh_enemy_solids_initialize_00204b4c(&a->solids, &a->shadow, bindings->solids, bindings->default_heap) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    a->solids.frontier == 0x14b730 && a->solids.stage == 4 && a->solids.unit && a->solids.sphere &&
    bindings->solids->unit_count == units + 1 && a->solids.unit->object == &e->object.view &&
    a->solids.unit->type == 5 && a->solids.unit->bound_radius_bits == 0x3e4ccccdu &&
    a->solids.sphere->matrix == p + 0x80 && a->solids.sphere->radius_bits == 0x3f000000u && p[0x531] == 6 &&
    !p[0x1868] && late_word(p + 0x16f0) == 0x3f800000u && late_word(p + 0x16d0) == flags &&
    !memcmp(&before, &e->b.init->random, sizeof(before)) && e->b.init->enemies[0x53f] == counter);
  /* The generic2949E8 path consumes exactly two words, so this full-state
  * oracle detects its accidental reintroduction even if bit200 stays clear. */
  gh_game_mt two_draws = before;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&two_draws, &draw) && !gh_game_mt_next_0030f348(&two_draws, &draw) &&
    memcmp(&two_draws, &before, sizeof(before)));
  const size_t allocated = gh_heap_used(bindings->default_heap);
  C(gh_enemy_solids_initialize_00204b4c(&a->solids, &a->shadow, bindings->solids, bindings->default_heap) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    a->solids.stage == 4 && a->solids.frontier == 0x14b730 && bindings->solids->unit_count == units + 1 &&
    gh_heap_used(bindings->default_heap) == allocated && p[0x531] == 6 && !p[0x1868] &&
    late_word(p + 0x16d0) == flags && !memcmp(&before, &e->b.init->random, sizeof(before)) &&
    e->b.init->enemies[0x53f] == counter);
  fprintf(
      stderr,
      "PASS R804 actualEM79 firstEntry solids priority6/no permit200/no2949E8 two-draws/completed retry\n");
}
