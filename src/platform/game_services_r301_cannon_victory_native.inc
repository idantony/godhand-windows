static int room_r301_victory_mast_live(const gh_game_services *s, gh_om_object **out)
{
  void *same = NULL;
  gh_actor_model *model = NULL;
  if (out)
    *out = NULL;
  if (!s || !out || !s->r301_cannon.mast ||
      gh_room_object_lookup(&s->pools, s->r301_cannon.mast, GH_ROOM_OBJECT_OM, &s->om_factory, &same) ||
      !same)
    return 0;
  gh_om_object *o = same;
  if (o->runtime_created || !o->registered || o->source.type != 0x416 || !o->source.bytes ||
      o->source.size < 64 || o->source.version < 2 || memcmp(o->source.bytes + 0x30, "mast\0\0\0\0", 8) ||
      !o->view.bytes || o->view.size < 0x5b4 || !o->view.alias_f0 || o->view.bytes[0x2f4] > 2 ||
      gh_om_factory_model_at(&s->om_factory, o->handle, &model) || !model || !o->initialization ||
      &o->initialization->model != model || model->native_identity != model || !model->ready ||
      !model->parts_ready || model->work != s->b.work || model->pools != &s->pools ||
      model->root.bytes != o->view.bytes || !o->acquired || !o->resource_manager ||
      o->resource.kind != 0x416 || !o->resource.file_extent_known || o->resource.file_extent != 126816u ||
      o->resource.size < 126816u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 126816u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 126816u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0x0ad46d71ad653662))
    return 0;
  *out = o;
  return 1;
}
/* Original table4C00 modes3/4; caller retains one invocation per game tick.
 * Flags10/20/1 are the original1018/DB0 handshake, never a shortcut. */
static int room_r301_victory_fade(gh_game_services *s, unsigned state, uint32_t from, uint32_t to,
                                  uint32_t *pc)
{
  if (!s->b.fade || !s->b.display || !s->b.work) {
    *pc = 0x307208;
    return 1;
  }
  const gh_screen_fade_context c = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                    u32((const uint8_t *)s->b.work + 0x564),
                                    u32((const uint8_t *)s->b.work + 0x5e0)};
  if (gh_screen_fade_start_00307208(s->b.fade, &c, 0, (uint8_t)state, 0, from, to, 15)) {
    *pc = 0x307208;
    return 1;
  }
  return 0;
}
int room_r301_game_32d8(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  *pc = 0x32d8;
  if (!s->b.work || s->b.work->room != 0x301 || !s->r301_cannon.constructed || s->r301_cannon.mode != 3)
    return 1;
  if (s->r301_cannon.step == 0) {
    gh_om_object *mast = NULL;
    if (!room_r301_victory_mast_live(s, &mast) || !mast || mast->view.size <= 0x2f4)
      return 1;
    if (!s->r301_game.victory_stage) {
      s->r301_cannon.flags |= 0x10u;
      if (!mast->view.bytes[0x2f4])
        mast->view.bytes[0x2f4] = 1;
      s->r301_game.victory_stage = 1;
    }
    s->r301_game.sound_call_pc = 0x3358;
    int e = room_r301_cannon_mast_sound(s, pc);
    s->r301_game.sound_call_pc = 0;
    if (e)
      return 1;
    s->r301_cannon.mast_break_timer = 30;
    s->r301_cannon.step = 1;
    s->r301_game.victory_stage = 0;
    *pc = 0;
    return 0;
  }
  if (s->r301_cannon.step == 1) {
    if (!(s->r301_cannon.flags & 0x20u)) {
      *pc = 0;
      return 0;
    }
    if (room_r301_victory_fade(s, 10, 0, 0xff000000u, pc))
      return 1;
    s->r301_cannon.step = 2;
    *pc = 0;
    return 0;
  }
  if (s->r301_cannon.step == 2) {
    if (!s->b.fade) {
      *pc = 0x307718;
      return 1;
    }
    if (!s->r301_game.victory_stage) {
      if (!(gh_screen_fade_status_00307718(s->b.fade) & 4u)) {
        *pc = 0;
        return 0;
      }
      gh_om_object *mast = NULL;
      if (!room_r301_victory_mast_live(s, &mast) || !mast || mast->view.size <= 0x2f4)
        return 1;
      mast->view.bytes[0x2f4] = 2;
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 0, pc) ||
          gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 2, 1, pc))
        return 1;
      uint32_t changed = 0;
      if (gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 1, 0,
                                                         &changed) ||
          gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 2, 1,
                                                         &changed)) {
        *pc = 0x133330;
        return 1;
      }
      s->r301_cannon.flags |= 1u;
      s->r301_game.victory_stage = 1;
    }
    if (s->r301_game.victory_stage == 1) {
      if (room_r301_camera_40b0(s, pc))
        return 1;
      s->r301_game.victory_stage = 2;
    }
    if (s->r301_game.victory_stage == 2) {
      if (room_r301_cannon_id_4378(s, pc))
        return 1;
      s->r301_game.victory_stage = 3;
    }
    if (s->r301_game.victory_stage == 3) {
      if (room_r301_victory_fade(s, 8, 0xff000000u, 0, pc))
        return 1;
      s->r301_game.victory_stage = 0;
      s->r301_cannon.step = 3;
    }
    *pc = 0;
    return 0;
  }
  if (s->r301_cannon.step == 3) {
    s->r301_cannon.flags = 0;
    s->r301_cannon.mode = 4;
    s->r301_cannon.step = 0;
  }
  *pc = 0;
  return 0;
}
int room_r301_game_3480(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  *pc = 0x3480;
  if (!s->b.work || s->b.work->room != 0x301 || !s->r301_cannon.constructed || s->r301_cannon.mode != 4)
    return 1;
  if (!s->r301_cannon.step) {
    s->r301_cannon.step = 1;
    *pc = 0;
    return 0;
  }
  if (s->r301_cannon.step == 1) {
    /* Original GetGameLevel result is computed and discarded by34C8. */
    if (!s->b.sound_control) {
      *pc = 0x34d4;
      return 1;
    }
    s->b.sound_control->bgm_state_13c = 0;
    if (room_r301_cannon_player(s, 0, pc))
      return 1;
    s->r301_cannon.step = 2;
  }
  *pc = 0;
  return 0;
}
