/* R604 REL1800 holds the scripted camera for duration-1 task sleeps. */
static int room_r604_lever_camera(gh_game_services *s, unsigned index, uint32_t *pc)
{
  gh_soft_event_start start = {0};
  gh_soft_event_end end = {0};
  gh_room_camera_start camera = {0};
  return room_r100_start_soft(s, &start, 0, pc) ||
         room_r100_set_camera(s, &camera, index == 3 ? "A04" : "A07", pc) || room_script_sleep(s, 89, pc) ||
         room_r100_end_live_soft(s, &end, pc);
}

/* 1A4DA8 after the other lever moves. REL428 disabled the automatic
 * soft event so 1A4BD0 returns immediately. */
static int room_r604_close_lever(gh_om_object *lever, uint32_t *pc)
{
  if (!lever)
    return 0;
  int open = 0;
  if (gh_om34f_set_lock_001a4f28(lever, 0, pc) || gh_om34f_is_open_001a4f10(lever, &open, pc))
    return 1;
  if (open == 1) {
    uint8_t *p = lever->view.bytes;
    p[0x760] = 1;
    if (p[0x763]) {
      *pc = 0x1a4bd0;
      return 1;
    }
    w32(p + 0x2f4, 2);
  }
  return 0;
}

/* REL10E0. Reacquire objects by their placement names after each sleep. */
static void room_r604_levers(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r604_frontier;
  if (arg != -1 || !s->r604_work.pointer) {
    *pc = 0x10e0;
    return;
  }
  uint8_t *sys = (uint8_t *)s->b.work + 0x5ec;
  for (;;) {
    if (!(u32(sys) & 0x10000000u)) {
      gh_om_object *zippo = NULL;
      int started = 0;
      if (room_r206_find(s, "Zippo", 0x42c, &zippo, pc) ||
          (zippo && gh_ol2c_fire_flag(zippo, 1, &started, pc)))
        return;
      if (started) {
        w32(sys, u32(sys) | 0x10000000u);
        if (room_wait_event_start_ok_002c3e88(s, pc) || room_r604_lever_camera(s, 3, pc))
          return;
      }
    }
    gh_om_object *lever[2] = {0}, *arm = NULL;
    if (room_r206_find(s, "arm", 0x42b, &arm, pc))
      return;
    int active = 0, state = 1;
    if (arm && gh_ol2b_is_active_00180690(arm, &active, pc))
      return;
    for (unsigned i = 0; i < 2; i++) {
      if (room_r206_find(s, i ? "Lever02" : "Lever01", 0x34f, &lever[i], pc))
        return;
      if (lever[i] && (active || !(u32(sys) & (0x80000000u >> i))) &&
          gh_om34f_set_lock_001a4f28(lever[i], active != 0, pc))
        return;
    }
    if (active) {
      if (room_script_sleep(s, 1, pc))
        return;
      continue;
    }
    if (arm && gh_ol2b_get_state_00180688(arm, &state, pc))
      return;
    unsigned index = 0;
    for (; index < 2; index++) {
      if ((u32(sys) & (0x80000000u >> index)) || state == (int)index + 1 || !lever[index])
        continue;
      int open = 0;
      if (gh_om34f_is_open_001a4f10(lever[index], &open, pc))
        return;
      if (open)
        break;
    }
    if (index < 2) {
      w32(sys, u32(sys) | (0x80000000u >> index));
      if (gh_om34f_set_lock_001a4f28(lever[index], 1, pc) || room_r604_close_lever(lever[1 - index], pc) ||
          room_wait_event_start_ok_002c3e88(s, pc))
        return;
      if (room_r206_find(s, "arm", 0x42b, &arm, pc))
        return;
      if (arm) {
        uint32_t changed;
        if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "EX_WAL02",
                                                     !index, &changed)) {
          *pc = 0x1332d0;
          return;
        }
        if (gh_ol2b_control(arm, index ? 0x180338 : 0x180310, pc))
          return;
      }
      if (room_r604_lever_camera(s, index, pc))
        return;
      w32(sys, u32(sys) & ~(0x80000000u >> (1 - index)));
      if (room_script_sleep(s, 30, pc))
        return;
      continue;
    }
    if (((u32(sys) & 0x20000000u) && state == 2) || (u32(s->room_state.active + 4) & 0x80000000u)) {
      for (unsigned i = 0; i < 2; i++)
        if (lever[i] && gh_om34f_set_lock_001a4f28(lever[i], 1, pc))
          return;
      return;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
