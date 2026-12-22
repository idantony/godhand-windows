/* REL 210..3C0 creates fifteen projectiles and the ship control object.
 * Preserve the original null result per slot. Native handles never encode host pointers. */
static int room_r501_spawn(gh_game_services *s, uint32_t *pc)
{
  uint8_t *work = s->r501_work.pointer;
  while (s->r501_cursor < 16) {
    const unsigned i = s->r501_cursor;
    const uint16_t kind = i == 15 ? 0x427 : 0x3b2;
    gh_om_object *o = NULL;
    if (gh_om_factory_create_0030fa98(&s->om_factory, &s->r501_spawn[i], kind, 0xffff, &o)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return 1;
    }
    w32(work + (i == 15 ? 0x388 : 0x344 + 4 * i), o ? o->handle : 0);
    if (o) {
      gh_scene_placement_status status =
          i == 15 ? gh_om_factory_initialize_runtime_427_001b6fb8(&s->om_factory, o)
                  : gh_om_factory_initialize_runtime_3b2_001b37d0(&s->om_factory, o);
      if (status) {
        *pc = s->om_factory.frontier ? s->om_factory.frontier : (i == 15 ? 0x1b6fb8 : 0x1b37d0);
        return 1;
      }
      /* 1B7E50, V0001. Both vtables write xyz and invalidate the world transform. */
      uint8_t *p = o->view.bytes;
      uintptr_t base = (uintptr_t)p, alias = (uintptr_t)o->view.alias_f0;
      if (!p || o->view.size < 0x5bc || alias < base || alias - base > o->view.size - 12) {
        *pc = 0x1b7e50;
        return 1;
      }
      memset(p + 0x490, 0, 12);
      memmove(o->view.alias_f0, p + 0x490, 12);
      w32(p + 0x5b8, u32(p + 0x5b8) | 0x10u);
      const uint16_t distance = 5000;
      memcpy(p + 0x2ae, &distance, 2);
      if (i == 15)
        w32(p + 0x250, u32(p + 0x250) | 2u);
    }
    ++s->r501_cursor;
  }
  w32(work + 0x380, 0);
  return 0;
}
static gh_scene_status room_r501_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x501 || s->module.init_offset != 0x1a0 ||
      !s->b.work || s->b.work->room != 0x501 || !s->b.init || !s->b.assets || !s->b.assets->heap ||
      !s->room_state.active || s->room_state.size < 8 || !s->cockpit || !s->b.id)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r501_work.pointer) {
    if (gh_heap_allocate(s->b.assets->heap, 0x3a0, 16, &s->r501_work)) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    uint8_t *raw = s->r501_work.pointer;
    memset(raw, 0, 0x3a0);
    w32(raw + 0x340, (u32(s->room_state.active + 4) & 0x40000000u) ? 3 : 0);
    const uint16_t none = 0xffff;
    memcpy(raw + 0x2e0, &none, 2);
  }
  if (s->r501_stage == 0) {
    if (room_r501_spawn(s, pc))
      return GH_SCENE_CALLEE;
    ++s->r501_stage;
  }
  if (s->r501_stage == 1) {
    if (room_r501_cannon_id(s, pc))
      return GH_SCENE_CALLEE;
    ++s->r501_stage;
  }
  if (s->r501_stage == 2) {
    if (room_r501_scroll(s, pc))
      return GH_SCENE_CALLEE;
    ++s->r501_stage;
  }
  if (s->r501_stage == 3) {
    const uint8_t *raw = s->r501_work.pointer;
    if (!(u32(raw + 0x340) == 3 ? r501_revisit(s, pc) : room_r501_first(s, pc))) {
      s->frontier_module_code = *pc < 0x100000 ? 66 : 0;
      return GH_SCENE_CALLEE;
    }
    ++s->r501_stage;
  }
  if (s->r501_stage == 4) {
    if (gh_game_cockpit_load_middle_boss_0013f330(s->cockpit, s->b.id, s->b.assets->dvd,
                                                  s->b.assets->heap)) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13f330;
      return GH_SCENE_CALLEE;
    }
    ++s->r501_stage;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
