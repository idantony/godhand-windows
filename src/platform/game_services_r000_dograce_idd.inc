/* DogRace ID slot14. Work+210 -> group0/45; +1840 -> group2/6;
 * +1B90 -> group1/29. Each native companion is the original embedded Base. */
static void room_r000_dograce_panel_defaults(gh_game_services *s, unsigned panel)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (!panel) {
    gh_custom_id_work *c = r->custom;
    c[29].entry->message = c[43].entry->message = 0x101a;
    c[30].entry->message = c[44].entry->message = 0x101b;
    gh_custom_id_display_002d6490(c + 8, 0);
    for (unsigned i = 0; i < 45; i++)
      if (i != 8)
        gh_custom_id_display_002d6490(c + i, 0);
    gh_custom_id_integer_002d6548(c + 37, 0);
  } else if (panel == 1) {
    gh_custom_id_work *c = r->custom + 45;
    for (unsigned i = 0; i < 4; i++)
      gh_custom_id_display_002d6490(c + i, 0);
    w32(p + 0x1840 + 0x348, 0);
    w32(p + 0x1840, u32(p + 0x1840) & ~1u);
    gh_custom_id_color_reset_002d6948(c + 4);
    (void)gh_custom_id_offset_x_002d66d0(c + 4, -400);
    gh_custom_id_display_002d6490(c + 4, 0);
    for (unsigned i = 0; i < 6; i++)
      gh_custom_id_display_002d6490(c + i, 0);
  } else {
    gh_custom_id_work *c = r->custom + 51;
    gh_custom_id_integer_002d6548(c + 18, 0);
    gh_custom_id_integer_002d6548(c + 20, 0);
    gh_custom_id_display_002d6490(c, 0);
    for (unsigned i = 1; i < 29; i++)
      gh_custom_id_display_002d6490(c + i, 0);
  }
}
static int room_r000_dograce_id_initialize(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  if (!pc || !s->b.init || !s->b.runtime || !*s->b.runtime || !s->r000_hall.constructed ||
      s->r000_hall.bytes != s->r000_work.pointer || s->r000_hall.size != 0x6280) {
    if (pc)
      *pc = 0x1ecaf0;
    return 1;
  }
  if (room_casino_idd_load(s, 0x14, "id/iddograce.idd", "id/local/us/iddograce_us.idd", &r->id_stage,
                           &r->job, &r->idd, &r->image, &r->pair, pc))
    return 1;
  static const unsigned groups[3] = {0, 2, 1}, counts[3] = {45, 6, 29}, first[3] = {0, 45, 51};
  static const uint32_t entry[3] = {0x1ecaf0, 0x1ed5b8, 0x1edea8};
  while (r->panel < 3) {
    unsigned n = r->panel;
    gh_id_base *b = &s->r000_hall.id[n];
    if (!r->panel_stage[n]) {
      int original = 0;
      if (b->entries || b->owns_run) {
        *pc = b->first_unported ? b->first_unported : entry[n];
        return 1;
      }
      if (gh_id_base_initialize_002a9ea0(*s->b.runtime, b, 0x14, (int32_t)groups[n], room_results_random,
                                         &s->b.init->random, &original) ||
          original != 1) {
        *pc = b->first_unported ? b->first_unported : 0x2a9ea0;
        return 1;
      }
      r->panel_stage[n] = 1;
    }
    if (r->panel_stage[n] == 1) {
      if (b->entry_count != counts[n]) {
        *pc = entry[n];
        return 1;
      }
      if (gh_id_base_restart_anim(b, room_results_random, &s->b.init->random)) {
        *pc = b->first_unported ? b->first_unported : 0x2abbe8;
        return 1;
      }
      r->panel_stage[n] = 2;
    }
    while (r->panel_stage[n] == 2 && r->panel_cursor[n] < counts[n]) {
      unsigned i = r->panel_cursor[n], at = first[n] + i;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, b, (int32_t)i, &r->entries[at], &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return 1;
      }
      gh_custom_id_construct_002d5d60(&r->custom[at]);
      if (!gh_custom_id_initialize_002d5da8(&r->custom[at], r->entries[at])) {
        *pc = 0x2d5da8;
        return 1;
      }
      ++r->panel_cursor[n];
    }
    if (r->panel_stage[n] == 2) {
      room_r000_dograce_panel_defaults(s, n);
      r->panel_stage[n] = 3;
    }
    ++r->panel;
  }
  *pc = 0;
  return 0;
}
/* Original1E9E78..1E9EB4: after five Dog::Release calls, reverse three
 * runs, then unbind ID14, forget cached source, and free the one IDD image.
 * This helper never substitutes for the preceding real dog retirement. */
static gh_game_services_status release_r000_dograce_idd(gh_game_services *s)
{
  gh_r000_dograce_native *r = &s->r000_race;
  if (r->job && (!s->b.assets || !s->b.assets->dvd || gh_dvd_check(s->b.assets->dvd, r->job)))
    return fail(s, GH_SERVICES_BUSY, 0x201160, 0);
  if (r->id_stage >= 2) {
    if (!s->b.id)
      return fail(s, GH_SERVICES_BUSY, 0x2accf8, 0);
    const gh_id_pair *p = &s->b.id->pair[0x14];
    if (!p->bound || p->data.bytes != r->pair.data.bytes || p->data.size != r->pair.data.size ||
        p->texture_data.bytes != r->pair.texture_data.bytes ||
        p->texture_data.size != r->pair.texture_data.size)
      return fail(s, GH_SERVICES_BUSY, 0x2accf8, 0);
  }
  for (int n = 2; n >= 0; n--) {
    gh_id_base *b = &s->r000_hall.id[n];
    if (b->owns_run || b->entries) {
      int original = 0, reclaimed = 0;
      if (!s->b.runtime || !*s->b.runtime ||
          gh_id_base_release_002aa078(*s->b.runtime, b, &original, &reclaimed) || !original || !reclaimed)
        return fail(s, GH_SERVICES_BUSY, 0x2aa078, 0);
    }
    unsigned first = n == 0 ? 0 : n == 1 ? 45 : 51, count = n == 0 ? 45 : n == 1 ? 6 : 29;
    memset(r->custom + first, 0, count * sizeof(*r->custom));
    memset(r->entries + first, 0, count * sizeof(*r->entries));
    r->panel_stage[n] = r->panel_cursor[n] = 0;
  }
  if (r->id_stage >= 2) {
    s->b.id->pair[0x14] = (gh_id_pair){0};
    r->id_stage = 0;
    r->pair = (gh_id_pair){0};
  }
  if (r->idd.pointer) {
    if (!s->b.stage || !s->b.stage->textures)
      return fail(s, GH_SERVICES_ASSET, 0x2a9680, 0);
    gh_stage_status e =
        gh_stage_texture_forget_source_range(s->b.stage->textures, r->idd.pointer, r->image.size);
    if (e)
      return fail(s, GH_SERVICES_ASSET, 0x2a9680, e);
    if (gh_heap_release(s->b.assets->heap, r->idd))
      return fail(s, GH_SERVICES_MEMORY, 0x2a9680, 0);
    r->idd = (gh_r207_allocation){0};
  }
  r->job = 0;
  r->id_stage = 0;
  r->panel = 0;
  r->image = (gh_bundle_entry){0};
  return GH_SERVICES_OK;
}
