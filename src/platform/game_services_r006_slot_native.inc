/* Actual R006 REL1A0/340. Both native members are constructed before
 * the original Work56C switch; the nonzero branch reuses Slot2's core. */
static gh_scene_status room_r006_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 6 || !s->module.bound || s->module.room != 6 ||
      s->module.init_offset != 0x1a0 || s->module.move_offset != 0x340 || !s->b.assets ||
      !s->b.assets->heap || !s->b.assets->dvd || !s->cockpit || !s->b.id || !s->b.save.bytes ||
      s->b.save.size < 0xa8)
    return GH_SCENE_ARGUMENT;
  const uint8_t *rel = s->module.input.allocation.pointer;
  if (!rel || s->module.input.file_bytes != 10031) {
    *pc = 0x1a0;
    return GH_SCENE_ARGUMENT;
  }
  if (!s->r006_stage) {
    if (gh_heap_allocate(s->b.assets->heap, 0x1690, 16, &s->r006_work)) {
      *pc = 0x100;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 1;
  }
  if (s->r006_stage == 1) {
    if (!gh_slot1_construct_001dfb98(&s->r006_slot1, s->r006_work.pointer, 0xb60)) {
      *pc = 0x1dfb98;
      return GH_SCENE_CALLEE;
    }
    if (!gh_slot2_construct_001e4730(&s->r006_slot2, (uint8_t *)s->r006_work.pointer + 0xb60, 0xa90)) {
      *pc = 0x1e4730;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 2;
  }
  if (s->r006_stage == 2) {
    gh_id_error e = gh_game_cockpit_load_ticket_0013e418(s->cockpit, s->b.id, s->b.assets->dvd,
                                                         s->b.assets->heap, s->b.work->language);
    if (e) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13e418;
      return e == GH_ID_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    }
    const uint16_t n = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                n < 0x8000 ? (int32_t)n : (int32_t)n - 0x10000)) {
      *pc = 0x13e6b0;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 3;
    s->r006_cursor = 0;
  }
  if (s->r006_stage == 3) {
    /* REL10E8 hides34 main-Slot1 and22 Slot2 layers in this order. */
    while (s->r006_cursor < 56) {
      unsigned i = s->r006_cursor;
      uint32_t layer = u32(rel + (i < 34 ? 0x18e0 + i * 4 : 0x1968 + (i - 34) * 4));
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layer, 0, pc))
        return GH_SCENE_CALLEE;
      ++s->r006_cursor;
    }
    s->r006_stage = 4;
  }
  if (s->r006_stage == 4) {
    if (!u32((const uint8_t *)s->b.work + 0x56c)) {
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0xdc, 0, pc))
        return GH_SCENE_CALLEE;
      gh_game_title_player *actor = NULL;
      if (gh_enemy_ems_set_002952d0(s->enemies, &s->r006_spawn, 0, &actor, pc))
        return GH_SCENE_CALLEE;
      /* Original zero56C Slot1 branch next invokes SetVitalMax10000,
    * SetVital10000, priority0 and real dynamic AT4 around the NPC.
    * Retain this exact unrecovered call, never run the other machine. */
      *pc = 0x295d88;
      return GH_SCENE_UNSUPPORTED;
    }
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 2, 0, pc))
      return GH_SCENE_CALLEE;
    /* REL0318 SetDisable(2): the authored R006 SCA contains only AT0/1.
     * Native 2C29A0 returns zero for a null lookup; this is not an error. */
    gh_at_native_unit unit = {0};
    int applied = 0;
    if (gh_scene_at_find_id_002c3118(&s->scene_at, 2, &unit) ||
        (unit.bytes && (gh_scene_at_set_enabled(&s->scene_at, unit, 0, &applied) || !applied))) {
      *pc = 0x2c29a0;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 5;
  }
  if (s->r006_stage == 5) {
    if (!gh_slot2_set_layers_001e6780(&s->r006_slot2, rel + 0x1890, 48)) {
      *pc = 0x1e6780;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 6;
    s->r006_cursor = 0;
  }
  if (s->r006_stage == 6) {
    while (s->r006_cursor < 4) {
      const uint8_t *name = rel + 0x18c0 + s->r006_cursor * 8;
      uint64_t key = 0;
      for (unsigned i = 0; i < 8 && name[i]; ++i)
        key |= (uint64_t)name[i] << (i * 8);
      if (gh_scene_search_scroll_002c5420(&s->pools, &s->meshes, key, &s->r006_scroll[s->r006_cursor])) {
        *pc = 0x2c5420;
        return GH_SCENE_CALLEE;
      }
      if (!s->r006_scroll[s->r006_cursor]) {
        *pc = 0x1e47c0;
        return GH_SCENE_UNSUPPORTED;
      }
      ++s->r006_cursor;
    }
    const void *scroll[3] = {0};
    const gh_scene_mesh_object *stick = NULL;
    for (unsigned i = 0; i < 4; ++i) {
      const gh_scene_mesh_object *o = NULL;
      gh_title_player_view view;
      if (gh_scene_meshes_registered_root(&s->meshes, s->r006_scroll[i], &o, &view)) {
        *pc = 0x1e47c0;
        return GH_SCENE_CALLEE;
      }
      if (i < 3)
        scroll[i] = o;
      else
        stick = o;
    }
    const uint8_t *rows[] = {rel + 0x1788, rel + 0x17e0, rel + 0x1838};
    const size_t bytes[] = {84, 84, 84};
    if (!gh_slot2_bind_001e47c0(&s->r006_slot2, 0, scroll, rows, bytes, 21, stick)) {
      *pc = 0x1e47c0;
      return GH_SCENE_CALLEE;
    }
    s->r006_stage = 7;
    s->r006_cursor = 0;
  }
  if (s->r006_stage == 7) {
    while (s->r006_cursor < 12) {
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, s->r006_slot2.layer[s->r006_cursor], 0, pc))
        return GH_SCENE_CALLEE;
      ++s->r006_cursor;
    }
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, s->r006_slot2.layer[1], 1, pc))
      return GH_SCENE_CALLEE;
    s->r006_stage = 8;
  }
  if (s->r006_stage == 8) {
    /* REL102C..10DC VIP settings at+B60+368, preserving shared Slot2. */
    const uint32_t values[] = {300, 30000, 15000, 2100, 2100, 2100, 2100, 60, 80, 80, 4, 4, 4, 4};
    for (unsigned i = 0; i < 14; ++i)
      w32(s->r006_slot2.bytes + 0x368 + i * 4, values[i]);
    s->r006_stage = 9;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
/* Shared Slot2 Task/UI may borrow this member only after the real VIP Init. */
static gh_slot2_native *room_r006_vip_slot2_owner(gh_game_services *s)
{
  if (!s || !s->b.work || s->b.work->room != 6 || !s->module.bound || s->module.room != 6 ||
      s->module.init_offset != 0x1a0 || s->module.move_offset != 0x340 ||
      s->module.input.file_bytes != 10031 || !s->module.input.allocation.pointer || s->r006_stage != 9 ||
      !u32((const uint8_t *)s->b.work + 0x56c) || !s->r006_work.pointer || !s->r006_slot2.constructed ||
      !s->r006_slot2.bound || s->r006_slot2.size != 0xa90 ||
      s->r006_slot2.bytes != (uint8_t *)s->r006_work.pointer + 0xb60)
    return NULL;
  return &s->r006_slot2;
}
static gh_scene_status room_r006_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 6 || !s->module.bound || s->module.room != 6 ||
      s->r006_stage != 9 || !s->r006_work.pointer || !s->r006_slot2.bound)
    return GH_SCENE_ARGUMENT;
  if (!u32((const uint8_t *)s->b.work + 0x56c)) {
    *pc = 0x295b80;
    return GH_SCENE_UNSUPPORTED;
  }
  if (s->r005_task_frontier) {
    *pc = s->r005_task_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  /* R006 REL 3E8 reads area +F30 and passes the member at +B60. */
  if (room_r001_area_hit(s, s->r006_slot2.area))
    return gh_game_services_slot2_offer(s, s->r006_slot2.bytes, pc);
  *pc = 0;
  return GH_SCENE_OK;
}
