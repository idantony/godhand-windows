/* Original1E4BE8..1E4D14, resumed on the same Scenario fiber. */
static int room_slot2_exit_task(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  if (s->r005_task_stage == 12)
    s->r005_task_stage = 13;
  if (s->r005_task_stage == 13) {
    if (gh_bgm_event_fade_002d1768(s->b.bgm_requests, 0x31, 15.f, 0.f, -1.f)) {
      *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
      if (!*pc)
        *pc = 0x2d1768;
      return 1;
    }
    s->r005_task_stage = 14;
  }
  if (s->r005_task_stage == 14) {
    const uint8_t *p = (const uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(p + 0x564),
                                   u32(p + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000u, 15)) {
      *pc = 0x307208;
      return 1;
    }
    s->r005_task_stage = 15;
  }
  while (s->r005_task_stage == 15) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      s->r005_task_stage = 16;
      break;
    }
    if (room_r005_ui_frame(s, pc))
      return 1;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      *pc = 0x2d5aa0;
      return 1;
    }
  }
  if (s->r005_task_stage == 16) {
    ((uint8_t *)s->b.work)[0x569] = 2;
    if (gh_bgm_requests_battle_resume_002d14f8(s->b.bgm_requests, 20.f)) {
      *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
      if (!*pc)
        *pc = 0x2d14f8;
      return 1;
    }
    s->r005_task_stage = 17;
  }
  if (s->r005_task_stage == 17) {
    if (release_r005_slot_ui(s)) {
      *pc = s->frontier ? s->frontier : 0x1e7368;
      return 1;
    }
    s->r005_task_stage = 18;
  }
  if (s->r005_task_stage == 18) {
    if (!s->b.save.bytes || s->b.save.size < 0x28) {
      *pc = 0x1fa820;
      return 1;
    }
    w32(s->b.save.bytes + 0x24, 0);
    s->r005_start_cursor = 0;
    s->r005_task_stage = 19;
  }
  if (s->r005_task_stage == 19) {
    while (s->r005_start_cursor < 13) {
      unsigned i = s->r005_start_cursor;
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, slot->layer[i < 12 ? i : 1], i == 12, pc))
        return 1;
      s->r005_start_cursor++;
    }
    s->r005_task_stage = 20;
  }
  if (s->r005_task_stage == 20) {
    if (gh_game_camera_restore_00138d40(s->b.init)) {
      *pc = 0x138d40;
      return 1;
    }
    s->r005_task_stage = 21;
  }
  if (s->r005_task_stage == 21) {
    const uint8_t *p = (const uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(p + 0x564),
                                   u32(p + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000u, 0, 15)) {
      *pc = 0x307208;
      return 1;
    }
    s->r005_task_stage = 22;
  }
  if (s->r005_task_stage == 22) {
    s->r005_task_stage = 23;
    if (gh_task_threads_sleep(s->scenario_threads, 15) != GH_THREAD_OK) {
      *pc = 0x2d5aa0;
      return 1;
    }
  }
  if (s->r005_task_stage == 23) {
    gh_screen_fade_kill_003076e0(s->b.fade);
    if (room_set_area_enabled(s, (uint8_t)slot->area, 1, pc))
      return 1;
    s->r005_task_stage = 24;
  }
  if (s->r005_task_stage == 24) {
    if (room_r100_end_live_soft(s, &s->r005_soft_end, pc))
      return 1;
    s->r005_task_stage = 25;
  }
  /* Returning is the native task-exit handshake; no room/progress mutation. */
  s->r005_action_stage = s->r005_task_stage = s->r005_start_cursor = 0;
  s->r005_task_frontier = 0;
  s->r005_task_owner = NULL;
  s->r005_soft_start = (gh_soft_event_start){0};
  s->r005_soft_end = (gh_soft_event_end){0};
  s->slot2_play = (gh_slot2_play_state){0};
  *pc = 0;
  return 0;
}
