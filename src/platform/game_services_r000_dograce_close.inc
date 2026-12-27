/* Native state3/1EB648 and Task1EA090 tail. The cancel controller has
 * already finished the original black fade before entering this state. */
static int room_r000_dograce_close(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *raw = s->r000_work.pointer;
  if (!pc)
    return 1;
  *pc = 0x1eb648;
  if (!raw || s->b.work->room || !r->scheduled || u32(raw + 4) != 3)
    return 1;
  if (u32(raw + 8))
    goto tail;
  if (!r->close_stage) {
    if (gh_bgm_event_fade_002d1768(s->b.bgm_requests, 0x25, 15.f, 0.f, -1.f)) {
      *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
      if (!*pc)
        *pc = 0x2d1768;
      return 1;
    }
    r->close_stage = 1;
  }
  if (r->close_stage == 1) {
    if (gh_bgm_event_fade_002d1768(s->b.bgm_requests, 0x24, 15.f, 0.f, -1.f)) {
      *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
      if (!*pc)
        *pc = 0x2d1768;
      return 1;
    }
    r->close_stage = 2;
  }
  if (r->close_stage == 2) {
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 0, pc))
      return 1;
    r->close_stage = 3;
  }
  if (r->close_stage == 3) {
    if (gh_game_cockpit_refresh_money_00143a90(s->cockpit, s->b.save, s->b.work)) {
      *pc = 0x143a90;
      return 1;
    }
    r->close_stage = 4;
  }
  w32(raw + 0x54, u32(raw + 0x54) | 1u);
  w32(raw + 8, 1);
tail:
  /* Original state3 has no ID Move/Draw; retain only the common door tail. */
  if (u32(raw + 0x54) & 0x7c0u) {
    *pc = 0x1ec088;
    return 1;
  }
  *pc = 0;
  return 0;
}
static int room_r000_dograce_close_task(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *raw = s->r000_work.pointer;
  if (!raw || !r->scheduled || !(u32(raw + 0x54) & 1)) {
    *pc = 0x1e9e40;
    return 1;
  }
  if (r->task_stage == 4) {
    uint8_t *work = (uint8_t *)s->b.work;
    w32(work + 0x5e0, u32(work + 0x5e0) & ~UINT32_C(0xde200000));
    r->task_stage = 5;
  }
  if (r->task_stage == 5) {
    while (r->close_release_cursor < 5) {
      unsigned i = r->close_release_cursor;
      uint8_t *entry = raw + 0x5c + i * 0x40;
      gh_om_object *o = r->dogs[i];
      if (o) {
        const gh_om_factory *factory = NULL;
        if (!o->initialization || u32(entry) != o->handle ||
            gh_om371_registered_owner(&o->initialization->model, &factory) != o ||
            factory != &s->om_factory) {
          *pc = 0x1ee9a0;
          return 1;
        }
        /* Dog::Release only sets cOm state2; its real Move owns1B79B0 and teardown. */
        o->view.bytes[0x2f4] = 2;
      } else if (u32(entry)) {
        *pc = 0x1ee9a0;
        return 1;
      }
      w32(entry, 0);
      w32(entry + 0x30, 0);
      entry[4] = 0;
      w32(entry + 0x2c, 0);
      r->dogs[i] = NULL;
      r->close_release_cursor++;
    }
    r->task_stage = 6;
  }
  if (r->task_stage == 6) {
    if (release_r000_dograce_idd(s)) {
      *pc = s->frontier ? s->frontier : 0x1e9e78;
      return 1;
    }
    r->task_stage = 7;
  }
  if (r->task_stage == 7) {
    if (gh_game_camera_restore_00138d40(s->b.init)) {
      *pc = 0x138d40;
      return 1;
    }
    r->task_stage = 8;
  }
  if (r->task_stage == 8) {
    const uint8_t *p = (const uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(p + 0x564),
                                   u32(p + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000u, 0, 15)) {
      *pc = 0x307208;
      return 1;
    }
    r->task_stage = 9;
  }
  while (r->task_stage == 9) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      r->task_stage = 10;
      break;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1)) {
      *pc = 0x2d5aa0;
      return 1;
    }
  }
  if (r->task_stage == 10) {
    if (gh_bgm_requests_battle_resume_002d14f8(s->b.bgm_requests, 20.f)) {
      *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
      if (!*pc)
        *pc = 0x2d14f8;
      return 1;
    }
    r->task_stage = 11;
  }
  if (r->task_stage == 11) {
    gh_screen_fade_kill_003076e0(s->b.fade);
    uint16_t area;
    memcpy(&area, raw + 0x1b0, 2);
    if (area > 255 || room_set_area_enabled(s, (uint8_t)area, 1, pc))
      return 1;
    r->task_stage = 12;
  }
  if (r->task_stage == 12) {
    if (room_r100_end_live_soft(s, &r->close_soft, pc))
      return 1;
    r->task_stage = 13;
  }
  *r = (gh_r000_dograce_native){0};
  *pc = 0;
  return 0;
}
