/* R205 REL5C0/6C8/870, recovered from the user's bound SNR2.
 * These are native scenario entries, independent of the lever task. */
#include "../core/game_om3b5.h"
static int room_r205_area_disable(gh_game_services *s, uint16_t id, uint32_t *pc)
{
  gh_at_native_unit unit = {0};
  int original;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) ||
      gh_scene_at_set_enabled(&s->scene_at, unit, 0, &original)) {
    *pc = 0x2c29f8;
    return 1;
  }
  return 0;
}
static void room_r205_at4_000005c0(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || s->b.work->room != 0x205 || !s->r205_work.pointer) {
    *pc = 0x5c0;
    return;
  }
  for (uint8_t stamp = 0; stamp < 2; stamp++) {
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
      *pc = 0x295978;
      return;
    }
    if (!actor)
      continue;
    /* 295F28 re-fetches the live stamp, compares cEm00, then tests
   * 26ECC0. REL618 skips the order when that active bit is already set. */
    if (!actor->view.bytes || actor->view.size < 0x16d4 || actor->view.original_kind4ac != 0x42c7f0) {
      *pc = 0x295f28;
      return;
    }
    if (u32(actor->view.bytes + 0x16d0) & 2u)
      continue;
    if (!s->title_player.view.bytes || !s->title_player.view.alias_f0) {
      *pc = 0x2db6b0;
      return;
    }
    if (gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp,
                                                   (const float *)s->title_player.view.alias_f0, 0, 0,
                                                   0x41f00000u, pc))
      return;
  }
  if (room_r205_area_disable(s, 4, pc) || room_r205_area_disable(s, 5, pc))
    return;
  *pc = 0;
}
static int room_r205_machine_active(gh_game_services *s, int active, uint32_t *pc)
{
  static const char *const names[] = {"ar_01", "ar_03", "ar_05"};
  /* Search all three first, just as the original callbacks do before
  * their three setActive calls. Missing placed objects are a real null. */
  gh_r100_om_view views[3] = {{0}};
  for (unsigned i = 0; i < 3; i++)
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, names[i], views + i, pc))
      return 1;
  for (unsigned i = 0; i < 3; i++) {
    if (!views[i].bytes)
      continue;
    gh_om_object *o = room_registered_om(s, views + i);
    if (!o || o->runtime_created || o->source.type != 0x3b5 || !o->initialization ||
        gh_om3b5_registered_owner(&o->initialization->model, NULL) != o) {
      *pc = 0x1b6680;
      return 1;
    }
    uint8_t *p = o->view.bytes;
    const uint32_t flags = u32(p + 0x5b8);
    w32(p + 0x5b8, active ? flags | 1u : flags & ~1u);
  }
  return 0;
}
static void room_r205_at0_000006c8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || s->b.work->room != 0x205 || !s->r205_work.pointer) {
    *pc = 0x6c8;
    return;
  }
  if (room_r205_machine_active(s, 1, pc) || room_r205_area_disable(s, 0, pc))
    return;
  *pc = 0;
}
static void room_r205_at3_00000870(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || s->b.work->room != 0x205 || !s->r205_work.pointer) {
    *pc = 0x870;
    return;
  }
  if (room_r205_machine_active(s, 0, pc) || room_r205_area_disable(s, 3, pc))
    return;
  *pc = 0;
}
gh_scene_at_status gh_game_services_r205_area_dispatch(void *context, uint32_t entry,
                                                       gh_at_native_unit area, uint8_t trigger,
                                                       int *original_return, uint32_t *frontier)
{
  gh_game_services *s = context;
  if (!s || !original_return || !frontier)
    return GH_AT_ARGUMENT;
  *frontier = 0x2c2138;
  if (s->b.work->room != 0x205 || !s->module.bound || s->module.room != 0x205 || !s->r205_work.pointer ||
      s->r205_init_stage != 9 || entry != 0x2c2138 || !area.bytes || area.size != 0x9c ||
      area.bytes[0x37] || area.bytes[0x44] != 0xff || u32(area.bytes + 0x40))
    return GH_AT_UNSUPPORTED;
  const unsigned id = area.bytes[0x36];
  const unsigned rel = id == 4 ? 0x5c0 : id == 0 ? 0x6c8 : id == 3 ? 0x870 : 0;
  gh_at_native_unit canonical;
  if (!rel || u32(area.bytes + 0x3c) != rel || gh_scene_at_find_id_002c3118(&s->scene_at, id, &canonical) ||
      canonical.handle != area.handle || canonical.bytes != area.bytes || canonical.size != area.size)
    return GH_AT_UNSUPPORTED;
  const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1,
                                id == 4   ? room_r205_at4_000005c0
                                : id == 0 ? room_r205_at0_000006c8
                                          : room_r205_at3_00000870,
                                s, 0, &slot, frontier))
    return GH_AT_UNSUPPORTED;
  if (slot >= 0)
    w32(scene.bytes + 0x58 + (size_t)slot * 8, trigger);
  *original_return = 1;
  *frontier = 0;
  return GH_AT_OK;
}
