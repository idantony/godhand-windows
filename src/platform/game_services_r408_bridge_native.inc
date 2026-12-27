#include <math.h>
/* R408 REL7D8..A70. Include after room_r408_goto and the ordinary
 * script camera/death helpers. This runs on the calling scenario fiber;
 * its local originalSub transaction survives every native sleep. */
static int room_scroll_by_name(gh_game_services *, const char[8], uint8_t **, uint32_t *);
static int room_r408_bridge(gh_game_services *s, int rescued_stamp, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 0x408 || !s->b.init ||
      (rescued_stamp != -1 && (rescued_stamp < 1 || rescued_stamp > 255))) {
    if (pc)
      *pc = 0x7d8;
    return 1;
  }
  uint8_t *root = NULL;
  if (room_scroll_by_name(s, "brdge", &root, pc))
    return 1;
  if (!root) {
    *pc = 0x1c6898;
    return 1;
  }
  uint32_t handle = 0;
  for (size_t i = 0; i < s->meshes.constructed_count; i++) {
    const gh_scene_mesh_object *mesh = NULL;
    if (gh_scene_meshes_object_at(&s->meshes, i, &mesh)) {
      *pc = 0x2c5420;
      return 1;
    }
    if (mesh && mesh->allocation.pointer == root) {
      handle = mesh->handle;
      break;
    }
  }
  if (!handle) {
    *pc = 0x2c5420;
    return 1;
  }
  uint8_t record[GH_OM_SUB_BYTES] = {0};
  gh_om_sub_scroll_binding sub = {0};
  const float offset[3] = {0, -3, 0};
  if (gh_om_sub_scroll_init_position_001c6898(&sub, record, sizeof(record), &s->meshes, handle, 60, offset,
                                              .2f, .2f, pc)) {
    if (!*pc)
      *pc = 0x1c6898;
    return 1;
  }
  if (gh_om_sub_vibration_001c7d50(record, sizeof(record), 8, 8, 2, .5f, 2, pc)) {
    if (!*pc)
      *pc = 0x1c7d50;
    return 1;
  }
  for (;;) {
    int moving = 0;
    if (gh_om_sub_scroll_move_001c3f38(&sub, s->b.work->canonical_rate574, &s->b.init->random, &moving,
                                       pc)) {
      if (!*pc)
        *pc = 0x1c3f38;
      return 1;
    }
    if (moving != 1)
      break;
    if (room_script_sleep(s, 1, pc))
      return 1;
  }
  if (room_script_wait_camera(s, pc) || room_r100_end_soft(s, pc))
    return 1;
  if (rescued_stamp >= 1 && room_r408_goto(s, (uint8_t)rescued_stamp, 0, pc))
    return 1;
  int dead = 0;
  if (room_enemy_stamp_dead(s, 0, &dead, pc))
    return 1;
  if (dead) {
    *pc = 0;
    return 0;
  }
  for (;;) {
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, 0, &actor)) {
      *pc = 0x290868;
      return 1;
    }
    if (actor) {
      uint32_t actor_handle = 0;
      gh_enemy_ems_live live = {0};
      if (actor->view.size < 0x15b2 || !actor->view.bytes ||
          gh_enemy_ems_handle_for_actor(s->enemies, actor, &actor_handle) || !actor_handle ||
          gh_enemy_ems_live_at(s->enemies, actor_handle, &live) || live.actor != actor || !live.enemy2a2 ||
          !live.model || live.model->work != s->b.work || live.model->pools != &s->pools ||
          live.model->root.bytes != actor->view.bytes) {
        *pc = 0x2896a0;
        return 1;
      }
      /* Supplied SLUS2896A0: lbu15B1; andi1. This is the actor's
    * real kiss completion, not HP/death, position or a private flag. */
      if (actor->view.bytes[0x15b1] & 1u)
        break;
    }
    if (room_script_sleep(s, 1, pc))
      return 1;
  }
  if (room_script_sleep(s, 30, pc))
    return 1;
  float maximum, current;
  memcpy(&maximum, s->b.init->heat, 4);
  memcpy(&current, s->b.init->heat + 4, 4);
  if (!isfinite(maximum) || !isfinite(current)) {
    *pc = 0x2a9978;
    return 1;
  }
  if (current < maximum) {
    uint32_t child = 0;
    if (gh_game_heat_gain_parameters_002a9978(s->b.init, s->b.work, s->b.save, 1, 120.0f,
                                              &s->title_player.view, &child)) {
      *pc = child ? child : 0x2a9978;
      return 1;
    }
    if (room_script_sleep(s, 60, pc))
      return 1;
  } else {
    /* RELA08..A2C calls getClearNum then addGold(false), precisely
   * the1000-price1C2408 helper (including its1000/2000 ledger).
   * RELA64's CockGetPointG::setData at13E2F8 is jrra in this ELF:
   * it has no HUD, money, random or lifetime side effects to invent. */
    if (gh_om_item_gold_001c2408(s->b.save, s->b.work, 1000)) {
      *pc = 0x1fa750;
      return 1;
    }
  }
  *pc = 0;
  return 0;
}
