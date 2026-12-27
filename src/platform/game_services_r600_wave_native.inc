/* R600 REL0D18..130C. Native task stacks retain wrappers, timers and
 * voice handles across Sleep; no replay cursors or replacement actors. */
static int room_r600_active(gh_game_services *, uint8_t, int *, uint32_t *);
static int room_r600_escaping(gh_game_services *, unsigned *, uint32_t *);
static int room_r600_wave_inside4(gh_game_services *s, const float point[3], int *inside, uint32_t *pc)
{
  gh_at_native_unit unit = {0};
  *inside = 0;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 4, &unit)) {
    *pc = 0x2c3118;
    return 1;
  }
  if (!unit.bytes)
    return 0;
  /*2C2F20 resolves the original unit before1F83E8, independently of the
  * player hit flags and the area's enable bit. Positive attachments stay
  * at the real2C1D68 boundary, never tested as a world-space substitute.*/
  if (unit.size < 0x4c || u32(unit.bytes + 0x48)) {
    *pc = 0x2c1d68;
    return 1;
  }
  if (gh_scene_at_region_contains_001f83e8(unit.bytes + 4, point, inside)) {
    *pc = 0x1f83e8;
    return 1;
  }
  return 0;
}
static void room_r600_wave_last_1060(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r600_frontier;
  if (arg != -1 || !s->r600_work.pointer) {
    *pc = 0x1060;
    return;
  }
  if (room_script_sleep(s, 1, pc))
    return;
  for (;;) {
    int active;
    if (room_r600_active(s, 0x11, &active, pc))
      return;
    if (active)
      return;
    int hit = 0;
    if (!(u32((uint8_t *)s->b.work + 0x5ec) & 0x80000000u) && room_script_area_hit(s, 3, &hit, pc))
      return;
    if ((u32((uint8_t *)s->b.work + 0x5ec) & 0x80000000u) || hit)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  int active;
  if (room_r600_active(s, 0x11, &active, pc))
    return;
  if (!active) {
    if (gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, 0x11, pc))
      return;
    if (!s->title_player.view.alias_f0) {
      *pc = 0x2db6b0;
      return;
    }
    float target[3];
    memcpy(target, s->title_player.view.alias_f0, 12);
    if (gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, 0x11, target, 2, 0, 0x497423fe,
                                                   pc))
      return;
  }
}
static void room_r600_wave_reward_1158(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r600_frontier;
  if (arg != -1 || !s->r600_work.pointer) {
    *pc = 0x1158;
    return;
  }
  static const uint8_t stamps[5] = {7, 8, 0xb, 0xc, 0x11};
  /*REL1CD8: all five isDead wrappers, then original global614 escape count.*/
  for (;;) {
    unsigned dead = 0, escaping = 0;
    for (unsigned i = 0; i < 5; ++i) {
      int value;
      if (room_enemy_stamp_dead(s, stamps[i], &value, pc))
        return;
      dead += !!value;
    }
    if (dead == 5) {
      if (room_r600_escaping(s, &escaping, pc))
        return;
      if (!escaping)
        break;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
  uint32_t sound = 0;
  if (room_program_se_handle(s, 0xbe, &sound, pc) != GH_R100_SCRIPT_OK)
    return;
  if (sound)
    for (;;) {
      gh_se_voice_info info;
      const gh_voice_status x = gh_se_voice_query(s->b.voices, sound, &info);
      if (x == GH_VOICE_BOUNDS)
        break;
      if (x != GH_VOICE_OK) {
        *pc = 0x1208;
        return;
      }
      if (room_script_sleep(s, 1, pc))
        return;
    }
  if (room_script_spawn_stamp(s, 0x12, pc))
    return;
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 0x12, &actor)) {
    *pc = 0x295e38;
    return;
  }
  if (actor) {
    uint32_t handle = 0;
    if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle || !actor->view.bytes ||
        actor->view.size < 0x564) {
      *pc = 0x295e38;
      return;
    }
    w32(actor->view.bytes + 0x560, 0x3c2);
  }
  if (room_r100_program_se(s, 0xc0, pc) || room_r100_program_se(s, 0xc1, pc) ||
      room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 0x12, 0, pc))
    return;
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A00", pc) || room_script_wait_camera(s, pc))
    return;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  for (;;) {
    int dead;
    if (room_enemy_stamp_dead(s, 0x12, &dead, pc))
      return;
    if (dead)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  (void)room_r600_gate(s, 0, pc);
}
static void room_r600_wave(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r600_frontier;
  if (arg != -1 || !s->r600_work.pointer || !s->b.work || s->b.work->room != 0x600) {
    *pc = 0xd18;
    return;
  }
  *pc = 0;
  static const uint8_t initial[8] = {0, 1, 2, 3, 4, 6, 0xf, 0x10};
  for (unsigned i = 0; i < 8; ++i) {
    float point[3];
    int inside;
    if (room_stamp_pose(s, initial[i], point, NULL, pc) || room_r600_wave_inside4(s, point, &inside, pc))
      return;
    if (!inside && room_script_release_stamp(s, initial[i], pc))
      return;
  }
  static const uint8_t stamps[5] = {7, 8, 0xb, 0xc, 0x11};
  for (unsigned i = 0; i < 5; ++i) {
    if (room_script_spawn_stamp(s, stamps[i], pc) ||
        gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamps[i], 0, pc))
      return;
    if (i < 4 && gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init, stamps[i], 1, pc))
      return;
  }
  w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) & 0x7fffffffu);
  if (room_schedule_minus_one(s, room_r600_wave_last_1060, pc) ||
      room_schedule_minus_one(s, room_r600_wave_reward_1158, pc) || room_script_sleep(s, 60, pc))
    return;
  uint32_t timer = 0;
  for (unsigned current = 0; current < 4; ++current) {
    for (;;) {
      --timer;
      unsigned active = 0;
      for (unsigned i = 0; i < 4; ++i) {
        int value;
        if (room_r600_active(s, stamps[i], &value, pc))
          return;
        active += !!value;
      }
      if ((!active && (int32_t)timer < 300) || (active < 2 && (int32_t)timer < 0))
        break;
      if (room_script_sleep(s, 1, pc))
        return;
    }
    int active, dead;
    if (room_r600_active(s, stamps[current], &active, pc))
      return;
    if (!active) {
      if (room_enemy_stamp_dead(s, stamps[current], &dead, pc))
        return;
      if (!dead) {
        float point[3];
        if (room_stamp_pose(s, stamps[current], point, NULL, pc) ||
            gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamps[current], point, 2, 0,
                                                       0x497423fe, pc) ||
            gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init, stamps[current], 0, pc))
          return;
      }
    }
    unsigned level;
    if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
      *pc = 0x1fa010;
      return;
    }
    /*All five authored2740 entries and the default land on0FA0. The
   *0FA8 delay-slot sets390 even on the fourth/final iteration.*/
    (void)level;
    timer = 390;
    if (current < 3 && room_script_sleep(s, 1, pc))
      return;
  }
  for (;;) {
    unsigned dead = 0;
    for (unsigned i = 0; i < 4; ++i) {
      int value;
      if (room_enemy_stamp_dead(s, stamps[i], &value, pc))
        return;
      dead += !!value;
    }
    if (dead == 4)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) | 0x80000000u);
}
