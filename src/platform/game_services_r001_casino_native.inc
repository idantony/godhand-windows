#include "../core/game_casino_ticket.h"
#include "../core/game_casino_table_route.h"
#include "../core/game_om3ea.h"
static void room_r001_task_c70(void *, int32_t);
static void room_r001_task_10d8(void *, int32_t);
static void room_r001_task_13b8(void *, int32_t);

static gh_scene_status room_r001_spawn(gh_game_services *s, unsigned index, uint8_t stamp, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_ems_set_002952d0(s->enemies, &s->r001_spawn[index], stamp, &actor, pc))
    return GH_SCENE_CALLEE;
  return GH_SCENE_OK;
}
static gh_scene_status room_r001_table_layers(gh_game_services *s, unsigned layer, unsigned hidden,
                                              unsigned area, int open, uint32_t *pc)
{
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layer, open, pc) ||
      gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, hidden, !open, pc) ||
      room_set_area_enabled(s, (uint8_t)area, open, pc))
    return GH_SCENE_CALLEE;
  return GH_SCENE_OK;
}
static gh_scene_status room_r001_start_task(gh_game_services *s, unsigned index, gh_native_task_entry entry,
                                            uint32_t *pc)
{
  if (s->r001_task_issued & (1u << index))
    return GH_SCENE_OK;
  gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, entry, s, 0, &slot, pc))
    return GH_SCENE_CALLEE;
  s->r001_task_issued |= (uint8_t)(1u << index);
  return GH_SCENE_OK;
}
/* R001 REL01A0, all stages retain real native calls and their retry cursors. */
static gh_scene_status room_r001_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 1 || !s->module.bound || s->module.room != 1 ||
      s->module.init_offset != 0x1a0 || s->module.move_offset != 0x740 || !s->b.assets ||
      !s->b.assets->heap || !s->b.assets->dvd || !s->cockpit || !s->b.id || !s->b.save.bytes ||
      s->b.save.size < 0xa8)
    return GH_SCENE_ARGUMENT;
  if (s->r001_task_frontier) {
    *pc = s->r001_task_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  while (s->r001_init_stage < 2) {
    const unsigned n = s->r001_init_stage;
    gh_object_view resource = {0};
    const gh_object_status status = gh_game_objects_load_wait_001fe8a0(
        &s->r001_load[n], s->objects, n ? 0x3cb : 0x3e9, &s->object_resources, 1, &resource, pc);
    if (status)
      return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    ++s->r001_init_stage;
  }
  if (s->r001_init_stage == 2) {
    *pc = 0x30f550;
    if (gh_heap_allocate(s->b.assets->heap, 0x628, 16, &s->r001_work) != GH_MEM_OK)
      return GH_SCENE_CALLEE;
    ((uint8_t *)s->r001_work.pointer)[0] = 0;
    ((uint8_t *)s->r001_work.pointer)[1] = 0;
    s->r001_init_stage = 3;
  }
  if (s->r001_init_stage == 3) {
    const gh_id_error status = gh_game_cockpit_load_ticket_0013e418(s->cockpit, s->b.id, s->b.assets->dvd,
                                                                    s->b.assets->heap, s->b.work->language);
    if (status) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13e418;
      return status == GH_ID_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    }
    const uint16_t half = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                half < 0x8000u ? (int32_t)half : (int32_t)half - 0x10000))
      return GH_SCENE_CALLEE;
    s->r001_init_stage = 4;
  }
  if (s->r001_init_stage == 4) {
    static const char *const names[] = {"om01", "om2", "om3"};
    while (s->r001_box_cursor < 3) {
      const unsigned i = s->r001_box_cursor;
      gh_r100_om_view found;
      if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, names[i], &found, pc))
        return GH_SCENE_CALLEE;
      gh_om_object *box = found.bytes ? room_registered_om(s, &found) : NULL;
      if (found.bytes && (!box || gh_om3ea_set_get_range_long(box, 1))) {
        *pc = 0x1c25a0;
        return GH_SCENE_UNSUPPORTED;
      }
      s->r001_box[i] = box;
      ++s->r001_box_cursor;
    }
    s->r001_init_stage = 5;
  }
  gh_scene_status status;
  if (s->r001_init_stage == 5) {
    if ((status = room_r001_spawn(s, 0, 0xb, pc)))
      return status;
    s->r001_init_stage = 6;
  }
  if (s->r001_init_stage == 6) {
    if ((status = room_r001_table_layers(s, 0xbe, 0xc8, 6, 1, pc)))
      return status;
    s->r001_init_stage = 7;
  }
  if (s->r001_init_stage == 7) {
    if ((status = room_r001_table_layers(s, 0xbf, 0xc9, 7,
                                         room_r000_clear_count(s) || room_r000_clear_stage(s, 2), pc)))
      return status;
    s->r001_init_stage = 8;
  }
  if (s->r001_init_stage == 8) {
    const int open = room_r000_clear_count(s) || room_r000_clear_stage(s, 4);
    if (open && (status = room_r001_spawn(s, 1, 0xa, pc)))
      return status;
    if ((status = room_r001_table_layers(s, 0xc0, 0xca, 8, open, pc)))
      return status;
    s->r001_init_stage = 9;
  }
  if (s->r001_init_stage == 9) {
    if ((status = room_r001_spawn(s, 2, 4, pc)))
      return status;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0xd2, 1, pc) ||
        room_set_area_enabled(s, 1, 1, pc))
      return GH_SCENE_CALLEE;
    s->r001_init_stage = 10;
  }
  if (s->r001_init_stage == 10) {
    const int open = room_r000_clear_count(s) || room_r000_clear_stage(s, 2);
    if (open && (status = room_r001_spawn(s, 3, 5, pc)))
      return status;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0xd3, open, pc) ||
        room_set_area_enabled(s, 0xa, open, pc))
      return GH_SCENE_CALLEE;
    s->r001_init_stage = 11;
  }
  if (s->r001_init_stage == 11) {
    const int open = room_r000_clear_count(s) || room_r000_clear_stage(s, 4);
    if (open && (status = room_r001_spawn(s, 4, 6, pc)))
      return status;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0xd4, open, pc) ||
        room_set_area_enabled(s, 0xb, open, pc))
      return GH_SCENE_CALLEE;
    s->r001_init_stage = 12;
  }
  if (s->r001_init_stage == 12) {
    if ((status = room_r001_start_task(s, 0, room_r001_task_c70, pc)))
      return status;
    s->r001_init_stage = 13;
  }
  if (s->r001_init_stage == 13) {
    const room_area_callback callback = {3, 0xf48, 0};
    uint8_t cursor = 1;
    if ((status = bind_room_area_callbacks(s, &callback, 1, &cursor, pc)))
      return status;
    s->r001_init_stage = 14;
  }
  if (s->r001_init_stage == 14) {
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, 0xc, &actor)) {
      *pc = 0x290868;
      return GH_SCENE_CALLEE;
    }
    if (actor && gh_collision_solid_set_priority_00135210(&s->collision_solids, &actor->view, 0, pc))
      return GH_SCENE_CALLEE;
    s->r001_init_stage = 15;
  }
  if (s->r001_init_stage == 15) {
    if (room_r000_clear_count(s) || room_r000_clear_stage(s, 1)) {
      if ((status = room_r001_spawn(s, 5, 7, pc)) || (status = room_r001_spawn(s, 6, 8, pc)))
        return status;
    }
    s->r001_init_stage = 16;
  }
  if (s->r001_init_stage == 16) {
    if ((status = room_r001_start_task(s, 1, room_r001_task_10d8, pc)))
      return status;
    s->r001_init_stage = 17;
  }
  if (s->r001_init_stage == 17) {
    if ((status = room_r001_start_task(s, 2, room_r001_task_13b8, pc)))
      return status;
    s->r001_init_stage = 18;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
static int room_r001_area_hit(gh_game_services *s, unsigned id)
{
  gh_at_native_unit unit;
  return !gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes && unit.size == 0x9c &&
         unit.bytes[0x35] == 0 && (unit.bytes[0x34] & 1u) && (u32(unit.bytes + 0x50) & 0x80000000u);
}
static int room_r001_box_near(gh_game_services *s, const gh_om_object *box)
{
  if (!box || !box->initialization || gh_om3ea_registered_owner(&box->initialization->model, NULL) != box ||
      !s->title_player.ready || !s->title_player.view.alias_f0 || !box->view.alias_f0 ||
      (u32(box->view.bytes + 0x600) & 1u))
    return 0;
  float a[3], b[3];
  memcpy(a, s->title_player.view.alias_f0, 12);
  memcpy(b, box->view.alias_f0, 12);
  volatile float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
  volatile float xx = x * x, yy = y * y, zz = z * z, sum = xx + yy;
  sum = sum + zz;
  return sum < 1.0f && gh_core_save_get_casino_tickets_001fc3d0(s->b.save) != 0;
}
static gh_scene_status room_r001_offer(gh_game_services *s, int life, uint32_t callback, void *argument,
                                       uint32_t *pc)
{
  const gh_action_set_request action = {
      .priority = 4, .life = life, .callback_id = callback, .argument = argument, .kind = 0};
  int emitted;
  unsigned index;
  return gh_action_button_set_001f7858(&s->action_buttons, &action, &emitted, &index, pc) ? GH_SCENE_CALLEE
                                                                                          : GH_SCENE_OK;
}
static gh_scene_status room_r001_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 1 || s->r001_init_stage != 18 || !s->r001_work.pointer)
    return GH_SCENE_ARGUMENT;
  if (s->r001_task_frontier) {
    *pc = s->r001_task_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  if (u32((const uint8_t *)s->b.work + 0x58c) & 0x200u) {
    gh_core_save_add_casino_tickets_001fc3e8(s->b.save, 9);
    const uint16_t half = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                half < 0x8000u ? (int32_t)half : (int32_t)half - 0x10000))
      return GH_SCENE_CALLEE;
  }
  static const uint8_t areas[2][4] = {{0, 6, 7, 8}, {9, 1, 0xa, 0xb}};
  for (unsigned game = 0; game < 2; ++game)
    for (unsigned type = 0; type < 4; ++type)
      if (room_r001_area_hit(s, areas[game][type])) {
        ((uint8_t *)s->r001_work.pointer)[game] = (uint8_t)type;
        gh_scene_status status = room_r001_offer(s, game ? 0x1c : 0x19, game ? 0xaf8 : 0xa30, NULL, pc);
        if (status)
          return status;
      }
  for (unsigned i = 0; i < 3; ++i)
    if (room_r001_box_near(s, s->r001_box[i])) {
      gh_scene_status status = room_r001_offer(s, 0, 0x1beb28, s->r001_box[i], pc);
      if (status)
        return status;
    }
  *pc = 0;
  return GH_SCENE_OK;
}
/* Only actual table-area contact plus a native action-button callback reaches this issuer. */
gh_action_step_status gh_game_services_r001_table_action(gh_game_services *s, uint32_t entry,
                                                         void *argument, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 1 || s->r001_init_stage != 18 || !s->r001_work.pointer)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = entry;
  if (entry == 0x1beb28) {
    gh_om_object *box = argument;
    int found = 0;
    for (unsigned i = 0; i < 3; ++i)
      if (s->r001_box[i] && s->r001_box[i] == box)
        found = 1;
    if (!found || (!s->r001_coin_stage && !room_r001_box_near(s, box)) ||
        (s->r001_coin_stage && s->r001_coin_box != box))
      return GH_ACTION_STEP_UNSUPPORTED;
    if (!s->r001_coin_stage) {
      if (gh_scenario_stop_input_0031afa0(s->b.work)) {
        *pc = 0x31afa0;
        return GH_ACTION_STEP_CALLEE;
      }
      s->r001_coin_box = box;
      s->r001_coin_stage = 1;
    }
    if (s->r001_coin_stage == 1) {
      gh_core_save_add_casino_tickets_001fc3e8(s->b.save, -1);
      s->r001_coin_stage = 2;
    }
    if (s->r001_coin_stage == 2) {
      const uint16_t half = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
      if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                  half < 0x8000u ? (int32_t)half : (int32_t)half - 0x10000))
        return GH_ACTION_STEP_CALLEE;
      uint8_t *p = box->view.bytes;
      p[0x2f4] = 1;
      p[0x2f5] = 0;
      w32(p + 0x600, u32(p + 0x600) | 1u);
      s->r001_coin_stage = 3;
    }
    *pc = 0;
    return GH_ACTION_STEP_OK;
  }
  if (argument || (entry != 0xa30 && entry != 0xaf8) || !s->b.begin_event_room_jump ||
      !s->title_player.ready || !s->title_player.view.alias_f0)
    return GH_ACTION_STEP_UNSUPPORTED;
  const unsigned game = entry == 0xaf8;
  const unsigned type = ((const uint8_t *)s->r001_work.pointer)[game];
  /* A30/AF8 consume the table chosen by Move. The previous AT hit is
   * consumed before the callback, so it must not be sampled a second time. */
  if (type > 3)
    return GH_ACTION_STEP_UNSUPPORTED;
  const gh_card_table_entry choice = {game ? GH_CARD_BLACKJACK : GH_CARD_POKER, type};
  float position[3];
  if (!gh_r001_table_destination(choice, position))
    return GH_ACTION_STEP_ARGUMENT;
  if (!s->r001_table_jump_stage) {
    /* Native BC8 saves the room1 source in Scenario, without touching Door.backup. */
    memcpy(s->scenario_scalar, s->title_player.view.alias_f0, 12);
    memcpy(s->scenario_scalar + 0x10, s->title_player.view.bytes + 0x104, 4);
    s->scenario_scalar[0x16] = 1;
    s->scenario_scalar[0x17] = 0;
    s->r001_table_jump_entry = entry;
    s->r001_table_jump_type = (uint8_t)type;
    s->r001_table_jump_stage = 1;
  }
  if (s->r001_table_jump_entry != entry || s->r001_table_jump_type != type)
    return GH_ACTION_STEP_UNSUPPORTED;
  if (s->r001_table_jump_stage == 1) {
    *pc = 0x2c4548;
    if (s->b.begin_event_room_jump(s->b.event_room_context, 7, position, 0.0f, 0, 0x80000002u, 1, pc))
      return GH_ACTION_STEP_CALLEE;
    s->r001_table_jump_stage = 2;
  }
  *pc = 0;
  return GH_ACTION_STEP_OK;
}
gh_scene_at_status gh_game_services_r001_area_dispatch(void *context, uint32_t entry,
                                                       gh_at_native_unit area, uint8_t trigger,
                                                       int *original_return, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !original_return)
    return GH_AT_ARGUMENT;
  *pc = entry;
  (void)area;
  (void)trigger;
  /* AT3 F48 is a real entrance check, not an empty successful callback. */
  return GH_AT_UNSUPPORTED;
}
