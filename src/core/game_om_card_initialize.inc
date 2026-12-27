/* Original physical cards, not a visual mock or synthetic deck renderer. */
gh_scene_placement_status gh_om_card_construct_001c8f80(void *memory, size_t size,
                                                        gh_title_player_view *view)
{
  if (!memory || !view)
    return GH_PLACE_ARGUMENT;
  if (size != 0x610)
    return GH_PLACE_BOUNDS;
  gh_scene_placement_status e = gh_om_base_construct_001b6e90(memory, size, view);
  if (e)
    return e;
  uint8_t *p = memory;
  put(p, 0x214, 0x429ec8);
  put(p, 0x600, 5);
  put(p, 0x604, 14);
  put(p, 0x608, 0);
  view->original_vtable214 = 0x429ec8;
  return GH_PLACE_OK;
}
int gh_om_card_resource(const gh_om_object *o)
{
  if (!o || !o->r007_card_factory || !o->runtime_created || o->runtime_kind < 0x3e4 ||
      o->runtime_kind > 0x3e8 || o->runtime_resource_id != UINT16_MAX || o->source.bytes ||
      !o->view.bytes || o->view.size != 0x610 || o->view.original_vtable214 != 0x429ec8 || !o->registered ||
      o->stage != 4 || !o->acquired || !o->resource_manager || o->resource.kind != o->runtime_kind ||
      !o->resource.file_extent_known ||
      o->resource.file_extent != (o->runtime_kind == 0x3e4 ? 34240u : 126080u) ||
      o->resource.file_extent > o->resource.size)
    return 0;
  const gh_om_factory *f = o->r007_card_factory;
  void *same = NULL;
  return f->bound && f->bindings.work && f->bindings.work->room == 7 && f->bindings.pools &&
         !gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) && same == o &&
         !gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent);
}
gh_scene_placement_status gh_om_card_initialize_001c8ff0(gh_om_init_state *s, gh_om_object *o,
                                                         const gh_om_initializer_bindings *b, unsigned rank,
                                                         int *out)
{
  if (!s || !o || !b || !out || rank >= 13 || !gh_om_card_resource(o) ||
      w(o->view.bytes + 0x214) != 0x429ec8 || o->r007_card_factory->bindings.initializer != b)
    return GH_PLACE_ARGUMENT;
  if (o->r007_card_initialized) {
    if (o->r007_card_rank != rank)
      return GH_PLACE_BUSY;
    *out = 1;
    return GH_PLACE_OK;
  }
  int result = 0;
  gh_scene_placement_status e = gh_om_common_initialize_001b6fb8(s, o, b, &result);
  if (e)
    return e;
  *out = 0;
  if (!result)
    return GH_PLACE_OK;
  /* Original E4 is the back/joker mesh: texture row zero regardless of rank. */
  e = select_placement_texture(s, &o->resource, o->view.bytes, o->runtime_kind == 0x3e4 ? 0 : rank);
  if (e)
    return e;
  put(o->view.bytes, 0x600, o->runtime_kind == 0x3e4 ? 4 : o->runtime_kind - 0x3e5);
  put(o->view.bytes, 0x604, rank);
  o->r007_card_rank = (uint8_t)rank;
  o->r007_card_initialized = 1;
  *out = 1;
  return GH_PLACE_OK;
}
