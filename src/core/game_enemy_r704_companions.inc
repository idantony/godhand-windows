/* Actual207EE0 ->208004:266@3718,37E@371C in SAME5864E0 room manager.
 * Complete both real pinned records before the spawn counter changes. */
if (gh_enemy_r704_is_265_entry(&e->request, e->b.work->room)) {
  static const unsigned kinds[] = {0x266, 0x37e}, directories[] = {0x3718, 0x371c};
  gh_bundle_entry member[2];
  if (e->resource.kind != 0x265 || !e->resource.source.owner ||
      gh_game_objects_validate_source(e->resource.source.owner, &e->resource.source, e->resource.bytes,
                                      e->resource.file_extent)) {
    s->frontier = 0x208004;
    return GH_ACTOR_MODEL_UNSUPPORTED;
  }
  for (unsigned i = 0; i < 2; i++)
    if (gh_enemy_resource_directory_entry(&e->resource, directories[i], "DAT", member + i)) {
      s->frontier = 0x208004;
      return GH_ACTOR_MODEL_BOUNDS;
    }
  /* Preflight existing sources before any original1FECE0 replacement. */
  for (unsigned i = 0; i < 2; i++) {
    gh_object_view prior = {0};
    const gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &prior);
    if (found != GH_OBJECT_MISSING &&
        (found || prior.bytes != member[i].bytes || prior.size != member[i].size ||
         (prior.file_extent_known && prior.file_extent != member[i].size))) {
      s->frontier = 0x1fece0;
      return GH_ACTOR_MODEL_BUSY;
    }
  }
  for (unsigned i = 0; i < 2; i++) {
    gh_object_view prior = {0};
    const gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &prior);
    if (found == GH_OBJECT_MISSING) {
      int added = 0;
      if (gh_game_objects_add_pinned_001fece0(e->b.room_objects, kinds[i], member[i].bytes, member[i].size,
                                              &added) ||
          !added) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
    } else if (found) {
      s->frontier = 0x1fece0;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    if (gh_game_objects_set_file_extent(e->b.room_objects, kinds[i], member[i].bytes, member[i].size)) {
      s->frontier = 0x1fece0;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
  }
}
