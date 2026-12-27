/* R403 checkBattle REL3BC..654, after the real EV4A/checkpoint.
 * This runs in the original sleep-capable scenario task. Stack locals
 * retain the authored alpha and sequential cEmWrap transactions. */
static void room_r403_arena(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return;
  *pc = 0x3bc;
  if (!s->b.work || s->b.work->room != 0x403 || !s->module.bound || s->module.room != 0x403 || !s->b.init ||
      !s->enemies || !s->room_state.active || s->room_state.size < 8 ||
      !(u32(s->room_state.active + 4) & 0x80000000u))
    return;
  gh_at_native_unit jump = {0};
  int applied = 0;
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &jump) || !jump.bytes) {
    *pc = 0x2c2ae0;
    return;
  }
  if (gh_scene_at_set_enabled(&s->scene_at, jump, 0, &applied) || !applied) {
    *pc = s->scene_at.frontier ? s->scene_at.frontier : 0x2c28a8;
    return;
  }
  if (gh_game_cockpit_show_middle_boss(s->cockpit)) {
    *pc = 0x3f4;
    return;
  }
  if (!s->b.sound_control) {
    *pc = 0x2d0ab8;
    return;
  }
  s->b.sound_control->bgm_state_13c = 1;
  /* The original makes all three SetEm calls before assigning any drop. */
  for (uint8_t stamp = 0; stamp < 3; stamp++)
    if (room_script_spawn_stamp(s, stamp, pc))
      return;
  for (uint8_t stamp = 0; stamp < 3; stamp++) {
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
      *pc = 0x295e38;
      return;
    }
    if (actor) {
      uint32_t handle = 0;
      if (!actor->view.bytes || actor->view.size < 0x644 ||
          gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
          (u32(actor->view.bytes + 0x640) & 0xffffu) != stamp) {
        *pc = 0x295e38;
        return;
      }
      w32(actor->view.bytes + 0x560, 0x3c4u - stamp);
    }
  }
  /* cEmWrap obtains the current player's VT+80 position for each call.
  * Stamp2 deliberately retains its authored initial behavior. */
  for (uint8_t stamp = 0; stamp < 2; stamp++) {
    if (!s->title_player.view.alias_f0) {
      *pc = 0x12ce88;
      return;
    }
    float destination[3];
    memcpy(destination, s->title_player.view.alias_f0, sizeof(destination));
    if (gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, destination, 3, 0,
                                                   0x497423feu, pc))
      return;
  }
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 3, 1, pc)) {
    if (!*pc)
      *pc = 0x2db2b0;
    return;
  }
  float alpha = 0.1f;
  do {
    const volatile float next = alpha + 0.04f;
    alpha = next;
    if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 3, alpha, pc)) {
      if (!*pc)
        *pc = 0x2db318;
      return;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  } while (alpha < 1.0f);
  if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 3, 1.0f, pc)) {
    if (!*pc)
      *pc = 0x2db318;
    return;
  }
  for (;;) {
    int dead0, dead1, dead2;
    if (room_enemy_stamp_dead(s, 0, &dead0, pc))
      return;
    if (dead0 == 1) {
      if (room_enemy_stamp_dead(s, 1, &dead1, pc))
        return;
      if (dead1 == 1) {
        if (room_enemy_stamp_dead(s, 2, &dead2, pc))
          return;
        if (dead2 == 1)
          break;
      }
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  /* Original5A0 sets the room completion bit before EV4B, not on spawn. */
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x40000000u);
  s->b.sound_control->bgm_state_13c = 0;
  if (room_play_event_wait(s, 0x4b, pc))
    return;
  alpha = 1.0f;
  do {
    const volatile float next = alpha - 0.02f;
    alpha = next;
    if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 3, alpha, pc)) {
      if (!*pc)
        *pc = 0x2db318;
      return;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  } while (alpha > 0.1f);
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 3, 0, pc)) {
    if (!*pc)
      *pc = 0x2db2b0;
    return;
  }
  /* Re-resolve the canonical JMP unit after EV4B's real lifetime. */
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &jump) || !jump.bytes) {
    *pc = 0x2c2ae0;
    return;
  }
  if (gh_scene_at_set_enabled(&s->scene_at, jump, 1, &applied) || !applied) {
    *pc = s->scene_at.frontier ? s->scene_at.frontier : 0x2c28f8;
    return;
  }
  *pc = 0; /* REL64C task exit: the caller returns from this task. */
}
