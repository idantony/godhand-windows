#include "../core/game_om3b3.h"
/* Original REL0B68 only marks the matched box's persistent room flag. */
static void room_r300_ticket_watcher(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r300_task_frontier;
  if (argument || !s->r300_work.pointer) {
    *pc = 0xb68;
    return;
  }
  const unsigned slots[4] = {0x20, 0x70, 0xc0, 0x110};
  const uint32_t flags[4] = {0x20000000u, 0x10000000u, 0x08000000u, 0x04000000u};
  for (;;) {
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
    const gh_room_vector *all = NULL;
    if (gh_room_registry_view(&s->pools, 0x754c30, &all)) {
      *pc = 0x3129d0;
      return;
    }
    for (unsigned j = 0; j < all->count; j++) {
      const uint32_t handle = u32((const uint8_t *)all->allocation.pointer + 4 * j);
      for (unsigned i = 0; i < 4; i++) {
        uint8_t *slot = (uint8_t *)s->r300_work.pointer + slots[i];
        if (!handle || u32(slot) != handle)
          continue;
        gh_title_player_view view;
        if (gh_om_factory_object_view(&s->om_factory, handle, &view) || !view.bytes || view.size != 0x970 ||
            (u32(view.bytes + 0x2fc) >> 16) != 0x3b3 || view.original_vtable214 != 0x428778) {
          *pc = 0xbec;
          return;
        }
        if (u32(view.bytes + 0x250) & 0x80000000u) {
          w32(slot, 0);
          w32(s->room_state.active + 4, u32(s->room_state.active + 4) | flags[i]);
        }
      }
    }
  }
}
static int room_r300_tickets_00000700(gh_game_services *s)
{
  uint32_t *pc = &s->r300_task_frontier;
  if (!s->r300_work.pointer || !s->module.bound || s->module.room != 0x300 || s->b.work->room != 0x300 ||
      !s->room_state.active || s->room_state.size < 8) {
    *pc = 0x700;
    return 1;
  }
  static const struct {
    uint16_t points, slot;
    uint8_t first, count;
    uint32_t flag;
  } rows[] = {{0, 0x20, 8, 2, 0x20000000u},
              {0x30, 0x70, 10, 4, 0x10000000u},
              {0x80, 0xc0, 14, 4, 0x08000000u},
              {0xd0, 0x110, 18, 4, 0x04000000u}};
  for (unsigned i = 0; i < 4; i++) {
    if (u32(s->room_state.active + 4) & rows[i].flag)
      continue;
    gh_om_runtime_create create = {0};
    gh_om_object *object = NULL;
    gh_scene_placement_status status =
        gh_om_factory_create_0030fa98(&s->om_factory, &create, 0x3b3, 0xffff, &object);
    if (status) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return 1;
    }
    w32((uint8_t *)s->r300_work.pointer + rows[i].slot, object ? object->handle : 0);
    if (!object)
      continue;
    if (gh_om_factory_initialize_runtime_3b3_001b3ab8(&s->om_factory, object)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1b3ab8;
      return 1;
    }
    float (*points)[4] = (float (*)[4])((uint8_t *)s->r300_work.pointer + rows[i].points);
    for (unsigned j = 0; j < rows[i].count; j++) {
      gh_at_native_unit unit;
      if (gh_scene_at_find_id_002c3118(&s->scene_at, rows[i].first + j, &unit) || !unit.bytes ||
          gh_scene_at_center_002c0e78(unit, points[j])) {
        *pc = 0x2c0e78;
        return 1;
      }
      w32((uint8_t *)points[j] + 12, 0x3f800000);
    }
    if (gh_om3b3_set_point_table_001b5180(object, (const float (*)[4])points, rows[i].count)) {
      *pc = 0x1b5180;
      return 1;
    }
    memcpy(object->view.alias_f0, points[0], 12);
    memcpy(object->view.bytes + 0x490, points[0], 12);
    w32(object->view.bytes + 0x5b8, u32(object->view.bytes + 0x5b8) | 0x10u);
    if (gh_om3b3_set_next_point_001b5190(object, 1)) {
      *pc = 0x1b5190;
      return 1;
    }
    w32(object->view.bytes + 0x600, u32(object->view.bytes + 0x600) | 2u);
    w32(object->view.bytes + 0x560, 0x9c1);
  }
  gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r300_ticket_watcher, s, 0, &slot,
                                pc)) {
    if (!*pc)
      *pc = 0x2c3890;
    return 1;
  }
  return 0;
}
