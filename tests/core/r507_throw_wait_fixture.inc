#include "frame_state.h"
/* R507 actual EMS stamp9: original7C timer/turn/idle, before throw range.
 * Real model, active camera, AT/navigation, public Move and native retirement. */
static void verify_r507_throw_wait(gh_enemy_actor *enemy, const gh_enemy_actor_bindings *b,
                                   const gh_bundle *bundle, gh_room_state *room, const uint8_t *elf,
                                   size_t elf_bytes)
{
  gh_enemy_entry *entry = &enemy->entry;
  gh_game_init_state *init = b->entry.init;
  uint8_t *p = entry->object.view.bytes;
  gh_actor_motion *motion = &enemy->motion.motion;
  C(b->entry.work->room == 0x507 && entry->request.object_kind == 0x21a &&
    entry->request.dependency_kind == 0x205 && entry->request.entry_number == 9 &&
    entry->request.appearance == 14 && word(p + 0x2f4) == 0x7c00 &&
    entry->initialize.model.occurrence == 1 && !gh_enemy_timers_weapon_kind(&enemy->timers));
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, b->entry.pools, b->entry.work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  put(player.view.bytes + 0x574, 2);
  float xyz[3];
  memcpy(xyz, entry->object.view.alias_f0, 12);
  xyz[2] += 32;
  memcpy(player.view.alias_f0, xyz, 12);
  memcpy(player.view.bytes + 0x630, xyz, 12);
  gh_bundle_entry pfd = {0};
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager areas = {0};
  gh_bundle_error found = gh_bundle_find(bundle, "PFD", 0, &pfd);
  C((!found || found == GH_BUNDLE_NOT_FOUND) &&
    !gh_scene_nearcheck_bind_0031c1d0(&nav, pfd.bytes ? &pfd : NULL) &&
    !gh_scene_at_initialize_units_002c0f90(&areas, bundle, b->entry.room_heap, 0x507, 1));
  gh_game_pl_camera camera = {0};
  gh_game_camera *prior = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  memcpy(camera.fields + 0x200, entry->object.view.alias_f0, 12);
  memcpy(camera.fields + 0x210, xyz, 12);
  gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
  const gh_game_mt before = init->random;
  const gh_enemy_request original_request = entry->request;
  const uint64_t generation = entry->resource.source.generation;
  for (unsigned bad = 0; bad < 6; ++bad) {
    if (bad == 0)
      entry->request.flags ^= 1;
    if (bad == 1)
      put(p + 0x564, 0x206);
    if (bad == 2)
      entry->resource.source.generation++;
    if (bad == 3)
      motion->b.borrowed_resource_handle = 1;
    if (bad == 4)
      p[0x17c3] = 1;
    if (bad == 5)
      p[0x2f6] = 4;
    gh_enemy202_move refused = {.stage = 10, .pending_ai_pc = 0x242388};
    const gh_actor_motion_status status =
        gh_enemy202_move_00208be0(&refused, enemy, &player.view, elf, elf_bytes);
    C(status == GH_ACTOR_MOTION_UNSUPPORTED && refused.frontier == 0x242388 &&
      !refused.substate67_motion.active && !word(p + 0x600) &&
      !memcmp(&before, &init->random, sizeof(before)));
    entry->request = original_request;
    put(p + 0x564, 0x205);
    entry->resource.source.generation = generation;
    motion->b.borrowed_resource_handle = 0;
    p[0x17c3] = 0;
    p[0x2f6] = 0;
  }
  const uint32_t old_tick = word((const uint8_t *)b->entry.work + 0x210);
  uint8_t old_rate[16];
  memcpy(old_rate, (const uint8_t *)b->entry.work + 0x55c, sizeof(old_rate));
  C(!gh_frame_rate_policy(b->entry.work) && word((const uint8_t *)b->entry.work + 0x55c) == 0x3f800000u);
  for (unsigned tick = 0; tick < 160; ++tick) {
    C(!gh_frame_counter_advance(b->entry.work));
    float previous;
    memcpy(&previous, p + 0x104, 4);
    gh_enemy202_move move = {0};
    C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
      !gh_enemy202_move_bind_scene_jump(&move, &areas, bundle) &&
      !gh_enemy202_move_bind_opacity(&move, &opacity) && !gh_enemy202_move_bind_room_state(&move, room));
    const gh_actor_motion_status status =
        gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_bytes);
    if (status)
      fprintf(stderr, "R507 7C tick%u status%d pc%X stage%u C1%X timer%g\n", tick, status, move.frontier,
              move.substate67_stage, word(p + 0x2f4), field(p + 0x600));
    const float timer = tick < 150 ? (float)(149 - tick) : 0;
    float yaw;
    memcpy(&yaw, p + 0x104, 4);
    float turn = yaw - previous;
    if (turn > 3.1415928f)
      turn -= 6.2831855f;
    if (turn < -3.1415928f)
      turn += 6.2831855f;
    if (!tick)
      C(fabsf(turn) > 0.1963f); /* Real authored yaw1.5 is clamped by pi/16, not a zero-rate no-op. */
    C(!status && move.original_returned && word(p + 0x2f4) == 0x17c00 && field(p + 0x600) == timer &&
      isfinite(yaw) && fabsf(turn) <= 0.19636f && word(p + 0x5f8) == 1 && word(p + 0x5fc) == 1 &&
      motion->motion.offset == word(entry->resource.bytes + 0x1560) &&
      motion->sequence_offset == word(entry->resource.bytes + 0x1564) && motion->original_call.complete &&
      motion->original_call.release_previous && !motion->original_call.start_frame_bits &&
      !motion->original_call.blend_frames && !motion->original_call.flags &&
      !memcmp(&before, &init->random, sizeof(before)));
  }
  put((uint8_t *)b->entry.work + 0x210, old_tick);
  memcpy((uint8_t *)b->entry.work + 0x55c, old_rate, sizeof(old_rate));
  init->active_camera = prior;
  C(!gh_scene_at_units_release(&areas));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
  puts(
      "PASS R507 genuine stamp9/MD1 app14:160 full7C Moves/150actor-time countdown/far retention/pi16 turn/real camera+AT/6 owner-C1 negatives/zeroMT; native shutdown follows");
}
