#include "../core/game_casino_ticket.h"
static int room_scroll_by_name(gh_game_services *, const char[8], uint8_t **, uint32_t *);
static unsigned room_r000_clear_count(const gh_game_services *s)
{
  const uint8_t *p = s->b.save.bytes;
  unsigned n = p[0x10] | (unsigned)p[0x11] << 8;
  return (u32((const uint8_t *)s->b.work + 0x59c) & 0x40000u) && n ? 1u : n;
}
static int room_r000_clear_stage(const gh_game_services *s, unsigned stage)
{
  return (u32((const uint8_t *)s->b.work + 0x59c) & 0x80000u) ||
         (stage < 9 && (u32(s->b.save.bytes + 0xa4) & (1u << stage)));
}
static gh_scene_status room_r000_bind_area(gh_game_services *s, uint8_t id, uint16_t relative, uint32_t *pc)
{
  const room_area_callback row = {id, relative, 0};
  uint8_t cursor = 1;
  return bind_room_area_callbacks(s, &row, 1, &cursor, pc);
}
static gh_scene_status room_r000_spawn(gh_game_services *s, unsigned index, uint8_t stamp, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_ems_set_002952d0(s->enemies, &s->r000_spawn[index], stamp, &actor, pc)) {
    if (!*pc)
      *pc = 0x2952d0;
    return GH_SCENE_CALLEE;
  }
  return GH_SCENE_OK;
}
static gh_scene_status room_r000_dograce_initialize(gh_game_services *s, uint32_t *pc)
{
  static const char names[15][9] = {"poly1",    "poly2",    "poly3",    "poly4",    "poly5",
                                    "_5door_r", "_5door_l", "_4door_r", "_4door_l", "_3door_r",
                                    "_3door_l", "_2door_r", "_2door_l", "_1door_r", "_1door_l"};
  if (!s->r000_scroll_cursor) {
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 0, pc))
      return GH_SCENE_CALLEE;
    s->r000_scroll_cursor = 1;
  }
  while (s->r000_scroll_cursor <= 15) {
    const unsigned i = s->r000_scroll_cursor - 1;
    if (room_scroll_by_name(s, names[i], &s->r000_scroll[i], pc))
      return GH_SCENE_CALLEE;
    ++s->r000_scroll_cursor;
  }
  /* REL1AD8 follows the complete1E91F8 call. The guest pointer fields
  * stay zero: typed room companions retain the original nullable scrolls. */
  uint8_t *p = s->r000_work.pointer;
  p[0x1b0] = p[0x1b1] = 0;
  return GH_SCENE_OK;
}
static gh_scene_status room_r000_initialize_tail(gh_game_services *s, uint32_t *pc)
{
  gh_scene_status e;
  if (!s->b.save.bytes || s->b.save.size < 0xa8) {
    *pc = 0x1fa6c0;
    return GH_SCENE_ARGUMENT;
  }
  if (s->r000_init_stage == 6) {
    const int open = room_r000_clear_count(s) || room_r000_clear_stage(s, 2);
    if (open && (e = room_r000_spawn(s, 0, 1, pc)))
      return e;
    if (room_set_area_enabled(s, 0, open, pc) || room_set_area_enabled(s, 5, 1, pc))
      return GH_SCENE_CALLEE;
    s->r000_init_stage = 7;
  }
  if (s->r000_init_stage == 7) {
    /* Original warm-up return additionally restores SaveManager's saved
   * player pose and schedules2B28. Its producer is deliberately separate. */
    if (u32(s->b.save.bytes + 0x14) & 0x04000000u) {
      *pc = 0x1b68;
      return GH_SCENE_UNSUPPORTED;
    }
    s->casino_half10 = s->casino_half12 = 0;
    const uint16_t relative = room_r000_clear_count(s) || room_r000_clear_stage(s, 1) ||
                                      (u32((const uint8_t *)s->b.work + 0x58c) & 0x200u)
                                  ? 0x24b0
                                  : 0x2468;
    if ((e = room_r000_bind_area(s, 5, relative, pc)))
      return e;
    s->r000_init_stage = 8;
  }
  if (s->r000_init_stage == 8) {
    if (gh_core_save_get_casino_tickets_001fc3d0(s->b.save)) {
      if ((e = room_r000_bind_area(s, 4, 0x2358, pc)) || (e = room_r000_bind_area(s, 6, 0x2358, pc)))
        return e;
    }
    if ((e = room_r000_bind_area(s, 9, 0x25a8, pc)))
      return e;
    if (room_set_area_enabled(s, 13, 0, pc) || room_set_area_enabled(s, 1, 1, pc))
      return GH_SCENE_CALLEE;
    if ((e = room_r000_bind_area(s, 1, 0x2d00, pc)))
      return e;
    s->r000_init_stage = 9;
  }
  if (s->r000_init_stage == 9) {
    const int ordinary = !(u32((const uint8_t *)s->b.work + 0x5ec) & 0x80000000u);
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 12, ordinary, pc) ||
        gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 13, !ordinary, pc) ||
        room_set_area_enabled(s, 10, 1, pc))
      return GH_SCENE_CALLEE;
    if ((e = room_r000_bind_area(s, 10, 0x31e8, pc)))
      return e;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 10, 1, pc) ||
        gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 11, 0, pc) ||
        room_set_area_enabled(s, 11, 1, pc))
      return GH_SCENE_CALLEE;
    if ((e = room_r000_bind_area(s, 11, 0x32d8, pc)))
      return e;
    s->r000_init_stage = 10;
  }
  if (s->r000_init_stage == 10) {
    const uint32_t flags = u32((const uint8_t *)s->b.work + 0x5ec);
    const uint16_t reward = (flags & 0x80000000u) && !(flags & 0x08000000u)   ? 0x3ca
                            : (flags & 0x20000000u) && !(flags & 0x02000000u) ? 0x3cc
                            : (flags & 0x10000000u) && !(flags & 0x01000000u) ? 0x3cd
                                                                              : 0;
    if (reward) {
      gh_object_view view = {0};
      gh_object_status status = gh_game_objects_load_wait_001fe8a0(&s->r000_reward_load, s->objects, reward,
                                                                   &s->object_resources, 1, &view, pc);
      if (status)
        return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
      /* The very next calls Create3DC/3DA/3DD require their own authored
    * award certificates. Never bypass these for the ordinary hall path. */
      *pc = 0x30fa98;
      return GH_SCENE_UNSUPPORTED;
    }
    if (flags & 0x80000000u) {
      if ((e = room_r000_spawn(s, 1, 5, pc)))
        return e;
      if (room_set_area_enabled(s, 12, 1, pc))
        return GH_SCENE_CALLEE;
      if ((e = room_r000_bind_area(s, 12, 0x33a8, pc)))
        return e;
    } else if (room_set_area_enabled(s, 12, 0, pc))
      return GH_SCENE_CALLEE;
    s->r000_init_stage = 11;
  }
  if (s->r000_init_stage == 11) {
    if (room_r000_clear_count(s) || s->b.save.bytes[0x1f] == 2)
      s->r000_init_stage = 15;
    else {
      gh_tutorial_bindings b = {.cockpit = s->cockpit,
                                .dvd = s->b.assets->dvd,
                                .room_heap = s->b.assets->heap,
                                .id = s->b.id,
                                .fonts = s->b.font,
                                .packed = s->b.packed,
                                .language = s->b.language,
                                .work = s->b.work};
      if (gh_cockpit_tutorial_room_init_00147028(&s->tutorial, &b)) {
        *pc = s->tutorial.frontier ? s->tutorial.frontier : 0x147028;
        return GH_SCENE_CALLEE;
      }
      s->r000_init_stage = 12;
    }
  }
  if (s->r000_init_stage == 12) {
    gh_object_view view = {0};
    gh_object_status status = gh_game_objects_load_wait_001fe8a0(&s->tutorial_load, s->objects, 0x3eb,
                                                                 &s->object_resources, 1, &view, pc);
    if (status)
      return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    s->r000_init_stage = 13;
  }
  if (s->r000_init_stage == 13) {
    gh_scene_placement_status status = gh_om_factory_create_0030fa98(
        &s->om_factory, &s->tutorial_create[0], 0x3eb, 0xffff, &s->tutorial_objects[0]);
    if (status) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = s->tutorial_objects[0] ? 14 : 15;
  }
  if (s->r000_init_stage == 14) {
    gh_om_object *o = s->tutorial_objects[0];
    int original = 0;
    if (gh_om_factory_initialize_runtime_3eb(&s->om_factory, o, &original)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1bf4e0;
      return GH_SCENE_CALLEE;
    }
    static const uint32_t bits[4] = {0x40a80000, 0x3fb33333, 0xc2246666, 0x3f800000};
    float position[4];
    memcpy(position, bits, 16);
    if (gh_om3eb_set_position_001b7e50(o, position)) {
      *pc = 0x1b7e50;
      return GH_SCENE_CALLEE;
    }
    o->view.bytes[0x600] = 5;
    s->r000_init_stage = 15;
  }
  return GH_SCENE_OK;
}

/* R000 REL1A10: authored preload, ticket ID and aggregate constructors
 * precede the native nullable-scroll initialization and gated hall setup. */
static gh_scene_status room_r000_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room || s->module.init_offset != 0x1a10 || !s->b.work ||
      s->b.work->room || !s->b.assets || !s->b.assets->heap || !s->b.assets->dvd || !s->cockpit || !s->b.id)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r000_init_stage) {
    gh_object_view resource = {0};
    gh_object_status status = gh_game_objects_load_wait_001fe8a0(&s->r000_load, s->objects, 0x371,
                                                                 &s->object_resources, 1, &resource, pc);
    if (status)
      return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    s->r000_init_stage = 1;
  }
  if (s->r000_init_stage == 1) {
    gh_id_error status = gh_game_cockpit_load_ticket_0013e418(s->cockpit, s->b.id, s->b.assets->dvd,
                                                              s->b.assets->heap, s->b.work->language);
    if (status) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13e418;
      return status == GH_ID_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 2;
  }
  if (s->r000_init_stage == 2) {
    /* REL1A90/1A94 sign-extends the original low half, rather than
   * displaying an unsigned ticket balance above32767. */
    const uint16_t half = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    const int32_t count = half < 0x8000u ? (int32_t)half : (int32_t)half - 0x10000;
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit, count)) {
      *pc = 0x1aa0;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 3;
  }
  if (s->r000_init_stage == 3) {
    if (gh_heap_allocate(s->b.assets->heap, 0x6280, 16, &s->r000_work) != GH_MEM_OK) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 4;
  }
  if (s->r000_init_stage == 4) {
    size_t bytes = 0;
    if (gh_heap_allocation_bytes(s->b.assets->heap, s->r000_work, &bytes) != GH_MEM_OK ||
        gh_casino_hall_construct(&s->r000_hall, s->r000_work.pointer, bytes)) {
      *pc = 0x1aa8;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 5;
  }
  if (s->r000_init_stage == 5) {
    gh_scene_status status = room_r000_dograce_initialize(s, pc);
    if (status)
      return status;
    s->r000_init_stage = 6;
  }
  return room_r000_initialize_tail(s, pc);
}
static gh_scene_status room_r000_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room || s->module.move_offset != 0x21d8 || !s->b.work ||
      s->b.work->room)
    return GH_SCENE_ARGUMENT;
  if (s->r000_init_stage != 15 || !s->r000_hall.constructed) {
    *pc = 0x21d8;
    return GH_SCENE_UNSUPPORTED;
  }
  *pc = 0;
  if (!(u32(s->b.save.bytes + 0x14) & 0x04000000u) && (s->casino_flags & 1u)) {
    *pc = 0x2238;
    return GH_SCENE_UNSUPPORTED; /* actual AddGodItem loop */
  }
  gh_at_native_unit area;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 0, &area)) {
    *pc = 0x2c3118;
    return GH_SCENE_CALLEE;
  }
  if (area.bytes && area.size < 0x54) {
    *pc = 0x2c0ed0;
    return GH_SCENE_CALLEE;
  }
  if (area.bytes && (u32(area.bytes + 0x50) & 0x80000000u)) {
    /* Original DogRace::SetActBtn 001E9ED8: retain the real AT0 contact,
     * register its original callback, and leave the race task to that callback. */
    const gh_action_set_request action = {
        .priority = 4, .life = 0x18, .callback_id = 0x1e9f18, .argument = s->r000_work.pointer, .kind = 0};
    int emitted;
    unsigned index;
    if (gh_action_button_set_001f7858(&s->action_buttons, &action, &emitted, &index, pc))
      return GH_SCENE_CALLEE;
  }
  if (u32((const uint8_t *)s->b.work + 0x5e4) & 0x200000u)
    return GH_SCENE_OK;
  if (!s->title_player.ready || !s->title_player.view.bytes) {
    *pc = 0x12bab8;
    return GH_SCENE_ARGUMENT;
  }
  const uint8_t *player = s->title_player.view.bytes;
  if (player[0x2f4] || player[0x2f5] >= 4)
    return GH_SCENE_OK;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 3, &area)) {
    *pc = 0x2c3118;
    return GH_SCENE_CALLEE;
  }
  if (!area.bytes)
    return GH_SCENE_OK;
  if (area.size < 0x54) {
    *pc = 0x2c0ed0;
    return GH_SCENE_CALLEE;
  }
  if (!(u32(area.bytes + 0x50) & 0x80000000u))
    return GH_SCENE_OK;
  const gh_action_set_request action = {.priority = 4, .life = 0x1d, .kind = 0};
  int emitted;
  unsigned index;
  if (gh_action_button_set_001f7858(&s->action_buttons, &action, &emitted, &index, pc))
    return GH_SCENE_CALLEE;
  if (u32((const uint8_t *)s->b.work + 8) & 0x20u) {
    *pc = 0x160020;
    return GH_SCENE_UNSUPPORTED;
  }
  return GH_SCENE_OK;
}
