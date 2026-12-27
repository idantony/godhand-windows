/* R007 REL1A0/408, original BlackJack Init1D0FD8. Card objects and
 * IDD19 are genuine factory/runtime owners. Unrecovered CustomID operations
 * retain their exact original frontier; this never substitutes a mock view. */
static int room_r007_card_position(gh_om_object *o, const float position[4], uint32_t *pc)
{
  if (!gh_om_card_resource(o) || !o->r007_card_initialized || !position ||
      o->view.alias_f0 != o->view.bytes + 0xb0) {
    *pc = 0x1b7e50;
    return 1;
  }
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(position[i])) {
      *pc = 0x1b7e50;
      return 1;
    }
  memcpy(o->view.bytes + 0x490, position, 12);
  memcpy(o->view.alias_f0, position, 12);
  w32(o->view.bytes + 0x5b8, u32(o->view.bytes + 0x5b8) | 0x10u);
  return 0;
}
#include "game_services_r007_blackjack_native_view.inc"
static gh_scene_status room_r007_id_initialize(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (!s->b.id || !s->b.runtime || !*s->b.runtime || !s->b.assets || !s->b.assets->dvd || !s->b.init) {
    *pc = 0x1d4df0;
    return GH_SCENE_ARGUMENT;
  }
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!r->id_stage) {
    /* 2ACFA8 uses the original language directory. No invented fallback file. */
    const char *path = s->b.work->language == 0   ? "id/idblackjack.idd"
                       : s->b.work->language == 1 ? "id/local/us/idblackjack_us.idd"
                                                  : NULL;
    if (!path) {
      *pc = 0x2acfa8;
      return GH_SCENE_UNSUPPORTED;
    }
    if (s->b.id->pair[0x13].bound) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(dvd->disc, path, &index) || gh_disc_entry_at(dvd->disc, index, &file) ||
        file.size > SIZE_MAX) {
      *pc = 0x2acfa8;
      return GH_SCENE_CALLEE;
    }
    r->image.size = (size_t)file.size;
    r->job = gh_dvd_read_alloc(dvd, path, &r->idd, s->b.assets->heap, 0, 0, 0, 0);
    if (!r->job) {
      *pc = 0x200cb0;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 1;
  }
  if (r->id_stage == 1) {
    while (gh_dvd_check(dvd, r->job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return GH_SCENE_CALLEE;
      }
    if (dvd->failed_id == r->job || !r->idd.pointer) {
      *pc = 0x201160;
      return GH_SCENE_CALLEE;
    }
    r->image.bytes = r->idd.pointer;
    if (gh_id_set_data_002accf8(s->b.id, 0x13, &r->image)) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    r->pair = s->b.id->pair[0x13];
    r->id_stage = 2;
  }
  if (r->id_stage >= 2) {
    const gh_id_pair *p = &s->b.id->pair[0x13];
    if (!p->bound || p->data.bytes != r->pair.data.bytes || p->data.size != r->pair.data.size ||
        p->texture_data.bytes != r->pair.texture_data.bytes ||
        p->texture_data.size != r->pair.texture_data.size) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
  }
  if (r->id_stage == 2) {
    int original = 0;
    if (r->base.entries || r->base.owns_run) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    if (gh_id_base_initialize_002a9ea0(*s->b.runtime, &r->base, 0x13, 0, room_results_random,
                                       &s->b.init->random, &original) ||
        original != 1) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 3;
  }
  if (r->id_stage == 3) {
    if (gh_id_base_restart_anim(&r->base, room_results_random, &s->b.init->random)) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2abbe8;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 4;
  }
  if (r->id_stage == 4) {
    while (r->entry_cursor < 45) {
      unsigned i = r->entry_cursor;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &r->base, (int32_t)i, &r->entries[i], &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return GH_SCENE_CALLEE;
      }
      gh_custom_id_construct_002d5d60(&r->custom[i]);
      if (!gh_custom_id_initialize_002d5da8(&r->custom[i], r->entries[i])) {
        *pc = 0x2d5da8;
        return GH_SCENE_CALLEE;
      }
      ++r->entry_cursor;
    }
    gh_custom_id_display_002d6490(&r->custom[0], 0);
    room_r007_default_display(r);
    gh_custom_id_integer_002d6548(&r->custom[2], 0);
    gh_custom_id_integer_002d6548(&r->custom[4], 0);
    gh_custom_id_integer_002d6548(&r->custom[27], 0);
    gh_custom_id_integer_002d6548(&r->custom[29], 0);
    room_r007_default_display(r);
    gh_custom_id_integer_002d6548(&r->custom[2], 0);
    gh_custom_id_integer_002d6548(&r->custom[4],
                                  (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    r->id_stage = 5;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
#include "game_services_r007_poker_native.inc"
static gh_scene_status room_r007_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 7 || !s->module.bound || s->module.room != 7 ||
      s->module.init_offset != 0x1a0 || !s->b.assets || !s->b.assets->heap)
    return GH_SCENE_ARGUMENT;
  gh_r007_native_state *r = &s->r007;
  *pc = 0;
  if (!r->init_stage) {
    if (!s->title_player.view.alias_f0) {
      *pc = 0x2db6b0;
      return GH_SCENE_CALLEE;
    }
    float x, z;
    memcpy(&x, s->title_player.view.alias_f0, 4);
    memcpy(&z, s->title_player.view.alias_f0 + 8, 4);
    int selected = gh_r007_card_entry_000001a0(x, z, &r->entry);
    if (selected < 0) {
      *pc = 0x1a0;
      return GH_SCENE_ARGUMENT;
    }
    if (gh_heap_allocate(s->b.assets->heap, 0x48a0, 16, &r->work)) {
      *pc = 0x100;
      return GH_SCENE_CALLEE;
    }
    memset(r->work.pointer, 0, 0x48a0);
    r->wager = (gh_card_table_wager){r->entry.game, r->entry.type, 0};
    r->init_stage = 1;
    if (!selected) {
      *pc = r->entry.game == GH_CARD_BLACKJACK ? 0x770 : 0x468;
      return GH_SCENE_UNSUPPORTED;
    }
  }
  if (r->entry.game == GH_CARD_POKER)
    return room_r007_poker_initialize(s, pc);
  if (r->entry.game != GH_CARD_BLACKJACK) {
    *pc = 0x22c;
    return GH_SCENE_UNSUPPORTED;
  }
  if (r->entry.type > 3) {
    *pc = 0x770;
    return GH_SCENE_UNSUPPORTED;
  }
  if (r->init_stage == 1) {
    if (bind_scene_om_factory(s)) {
      *pc = s->frontier ? s->frontier : 0x30fa98;
      return GH_SCENE_CALLEE;
    }
    r->init_stage = 2;
  }
  while (r->init_stage == 2 && r->attempt < 52) {
    const unsigned suit = r->attempt / 13, rank = r->attempt % 13;
    gh_om_object *o = NULL;
    gh_scene_placement_status e =
        gh_om_factory_create_0030fa98(&s->om_factory, &r->create, (uint16_t)(0x3e5 + suit), UINT16_MAX, &o);
    if (e) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return GH_SCENE_CALLEE;
    }
    if (o) {
      int result = 0;
      e = gh_om_factory_initialize_runtime_card_001c8ff0(&s->om_factory, o, rank, &result);
      if (e || !result) {
        *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1c8ff0;
        return GH_SCENE_CALLEE;
      }
      const float position[4] = {0, 0, 0, 1};
      if (room_r007_card_position(o, position, pc))
        return GH_SCENE_CALLEE;
      const uint32_t scale = 0x3fb1eb85;
      for (unsigned k = 0; k < 3; k++)
        memcpy(o->view.bytes + 0x110 + 4 * k, &scale, 4);
      w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
      r->cards[r->count++] = (gh_blackjack_card_slot){o, 1};
    }
    ++r->attempt;
    r->create = (gh_om_runtime_create){0};
  }
  if (r->init_stage == 2)
    r->init_stage = 3;
  if (r->init_stage == 3) {
    gh_scene_status e = room_r007_id_initialize(s, pc);
    if (e)
      return e;
    r->init_stage = 4;
  }
  if (r->init_stage == 4) {
    if (room_r206_schedule(s, room_r007_task, -1, pc))
      return GH_SCENE_CALLEE;
    r->init_stage = 5;
  }
  if (!s->b.screen_state_5cae40) {
    *pc = 0x3f8;
    return GH_SCENE_ARGUMENT;
  }
  *s->b.screen_state_5cae40 = 15;
  *pc = 0;
  return GH_SCENE_OK;
}
static gh_scene_status room_r007_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 7)
    return GH_SCENE_ARGUMENT;
  if (!s->b.screen_state_5cae40) {
    *pc = 0x458;
    return GH_SCENE_ARGUMENT;
  }
  *s->b.screen_state_5cae40 = 15;
  *pc = s->r007.frontier;
  return *pc ? GH_SCENE_UNSUPPORTED : GH_SCENE_OK;
}
static gh_game_services_status release_r007_room_init(gh_game_services *s)
{
  gh_r007_native_state *r = &s->r007;
  if (r->job && gh_dvd_check(s->b.assets->dvd, r->job))
    return fail(s, GH_SERVICES_BUSY, 0x201160, 0);
  if (r->poker.help.owns_run) {
    int original = 0, reclaimed = 0;
    if (!s->b.runtime || !*s->b.runtime ||
        gh_id_base_release_002aa078(*s->b.runtime, &r->poker.help, &original, &reclaimed) || !reclaimed)
      return fail(s, GH_SERVICES_BUSY, 0x2aa078, 0);
  }
  if (r->base.owns_run) {
    int original, reclaimed;
    if (!s->b.runtime || !*s->b.runtime ||
        gh_id_base_release_002aa078(*s->b.runtime, &r->base, &original, &reclaimed) || !reclaimed)
      return fail(s, GH_SERVICES_BUSY, 0x2aa078, 0);
  }
  if (r->id_stage >= 2) {
    gh_id_pair *p = &s->b.id->pair[r->entry.game == GH_CARD_POKER ? 0x12 : 0x13];
    if (p->data.bytes != r->pair.data.bytes || p->data.size != r->pair.data.size ||
        p->texture_data.bytes != r->pair.texture_data.bytes ||
        p->texture_data.size != r->pair.texture_data.size)
      return fail(s, GH_SERVICES_BUSY, 0x2accf8, 0);
    *p = (gh_id_pair){0};
    r->id_stage = 0;
  }
  if (r->idd.pointer) {
    if (!s->b.stage || !s->b.stage->textures)
      return fail(s, GH_SERVICES_ASSET, 0x2a94f0, 0);
    gh_stage_status status =
        gh_stage_texture_forget_source_range(s->b.stage->textures, r->idd.pointer, r->image.size);
    if (status)
      return fail(s, GH_SERVICES_ASSET, 0x2a94f0, status);
    if (gh_heap_release(s->b.assets->heap, r->idd))
      return fail(s, GH_SERVICES_MEMORY, 0x2a94f0, 0);
  }
  if (r->work.pointer && gh_heap_release(s->b.assets->heap, r->work))
    return fail(s, GH_SERVICES_MEMORY, 0x2a94f0, 0);
  *r = (gh_r007_native_state){0};
  return GH_SERVICES_OK;
}
